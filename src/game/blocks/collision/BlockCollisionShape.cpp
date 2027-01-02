#include "game/blocks/collision/BlockCollisionShape.h"

#include "core/Log.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockLod.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/BlockStaticContainer.h"
#include "game/blocks/ModelInstanceState.h"
#include "game/blocks/collision/ColPoint.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <cmath>
#include <cstdio>
#include <cstring>

BlockCollisionShape::BlockCollisionShape(const char* name, int32 shapeType)
    : BlockBase(name, BlockType::CollisionShape) {
    mShape.mType = shapeType;
}

// 0x5C8740 - своя часть: payload формы по типу и blob параметров
BlockCollisionShape::~BlockCollisionShape() {
    mShape.Destroy();
    delete[] mParams.mValues;
}

// 0x5F9290
// Порядок чтения зависит от mShape.mType:
// 6: mParams -> mShape (без позиции)
// 7: позиция (Vector4) -> mShape.mCount -> mParams -> mShape
// 0-5: позиция (Vector4) -> mShape -> mParams
int BlockCollisionShape::ReadFromFile(FILE* f, void* data1, void* data2) {
    if (mShape.mType == ShapeData::kShapeFaces) {
        mParams.ReadFromFile(f);
        mShape.ReadFromFile(f);
        return 1;
    }
    if (mShape.mType == ShapeData::kShapePolyline) {
        ReadVector4FromFile(mPos, f);
        mShape.mCount = ReadIntFromFile(f);
        mParams.ReadFromFile(f);
        mShape.ReadFromFile(f);
        return 1;
    }
    ReadVector4FromFile(mPos, f);
    mShape.ReadFromFile(f);
    mParams.ReadFromFile(f);
    return 1;
}

// 0x5F9360 - лист коллизии: сегмент запроса переводится текущей матрицей
// ColPoint, тестируется против формы; при попадании в ColPoint пишутся
// точка/нормаль контакта, ссылки на mParams/mShape и код грани
int BlockCollisionShape::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    if (!(colFlags & kColQueryInProxy) || !(colFlags & kColQueryGeometry)) {
        return 0;
    }

    Vector3 p0 = point.mMatrix.TransformPoint(point.mSegStart);
    Vector3 p1 = point.mMatrix.TransformPoint(point.mSegEnd);

    if (mShape.mType == ShapeData::kShapeFaces) {
        // Статистика convex-граней - безусловно, не только при попадании
        point.mConvexFaceCount += mShape.mCount;
    }

    int r = mShape.TestSegment(colFlags, p0, p1, point.mRadius);
    if (!r) {
        return 0;
    }
    point.mHitShapeData   = &mShape;
    point.mHitShapeParams = &mParams;
    point.mHitFaceId      = r;
    point.mHitPoint       = p0;
    point.mHitNormal      = p1;
    // Код грани (index+1 для типов 6/7) остаётся только в mHitFaceId; результат - ровно 1 (битовая семантика)
    return 1;
}

// ===== Точечный запрос по дереву блоков =====

// Состояние обхода; колбэки получают всё через аргументы
static Vector3 gShapeQueryPoint;
static ShapeQueryCallback gShapeQueryCallback;
static void* gShapeQueryArg;

static void VisitShapesAtPointNode(BlockBase* block, const ModelInstanceState* state);

// Спуск по списку детей id
static void VisitChildList(BlockBase* block, int id, const ModelInstanceState* state) {
    for (BlockBase* child = block->GetSubBlockAt(id); child;
         child            = static_cast<BlockBase*>(child->mNext)) {
        VisitShapesAtPointNode(child, state);
    }
}

// 0x5DBE80 - один узел дерева. Точка сохраняется и восстанавливается вокруг спуска в узлы со своим
// пространством (сохранение - всегда, даже без пространства). Флаг Hidden обход не проверяет
static void VisitShapesAtPointNode(BlockBase* block, const ModelInstanceState* state) {
    if (!block) {
        return;
    }

    switch (block->mType) {
        case BlockType::ContainerStatic: {
            BlockStaticContainer* c = static_cast<BlockStaticContainer*>(block);
            Vector3 saved           = gShapeQueryPoint;
            if (c->mAttachSpace) {
                Matrix m = kIdentityMatrix;
                c->mAttachSpace->GetMatrix(m, state);
                Matrix inv = m.GetInverse();
                inv.OffsetPoint(gShapeQueryPoint);
            }
            VisitChildList(block, 0, state);
            gShapeQueryPoint = saved;
            break;
        }

        case BlockType::Container5:
        case BlockType::Room:
        case BlockType::Lamp:
            VisitChildList(block, 0, state);
            break;

        case BlockType::Container2:
            VisitChildList(block, 0, state);
            VisitChildList(block, 1, state);
            break;

        case BlockType::Lod: {
            // Точка внутри объема - детальный список [0], снаружи - дальний [1]
            BlockLod* lod = static_cast<BlockLod*>(block);
            VisitChildList(block, lod->mShape.ContainsPoint(gShapeQueryPoint) ? 0 : 1, state);
            break;
        }

        case BlockType::CollisionShape: {
            BlockCollisionShape* shape = static_cast<BlockCollisionShape*>(block);
            if (shape->mShape.ContainsPoint(gShapeQueryPoint)) {
                gShapeQueryCallback(&shape->mParams, gShapeQueryArg);
            }
            break;
        }

        case BlockType::AnmObj: {
            BlockAnmObj* anm = static_cast<BlockAnmObj*>(block);
            if (anm->IsFlagSet(BlockFlag::SkipPointQuery)) {
                break;
            }
            Vector3 saved = gShapeQueryPoint;
            if (anm->mSpace) {
                Matrix m = kIdentityMatrix;
                anm->mSpace->GetMatrix(m, state);
                Matrix inv = m.GetInverse();
                inv.OffsetPoint(gShapeQueryPoint);
            }
            // Одиночный спуск в модель (без обхода mNext - это ссылка, не список)
            VisitShapesAtPointNode(anm->mModel, anm->GetModelState() ? anm->GetModelState() : state);
            gShapeQueryPoint = saved;
            break;
        }

        case BlockType::Ref: {
            // Без клампа GetEffectiveList: границы проверяет сам GetSubBlockAt
            BlockRef* ref          = static_cast<BlockRef*>(block);
            BlockRef* const source = ref->mRefTarget ? ref->mRefTarget : ref;
            const int32 own        = state ? state->FindList(source) : -1;
            VisitChildList(block, own >= 0 ? own : source->mActiveList, state);
            break;
        }

        default:
            break;
    }
}

// 0x5DBE40
void VisitShapesAtPoint(BlockBase* root, float x, float y, float z, ShapeQueryCallback callback, void* arg) {
    gShapeQueryPoint.x  = x;
    gShapeQueryPoint.y  = y;
    gShapeQueryPoint.z  = z;
    gShapeQueryCallback = callback;
    gShapeQueryArg      = arg;
    VisitShapesAtPointNode(root, nullptr);
}
