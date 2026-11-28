#include "game/blocks/collision/BlockCollisionShape.h"

#include "core/Log.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockLod.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/BlockStaticContainer.h"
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

// 0x5F9310 - рисуется только mShape.mType == ShapeData::kShapeNone: mParams ставится в очередь рендера через
// Renderer::NotifyEvent (указатель как событие; у GameRenderer -> TheGame::PushEvent); при kDrawSkipShapes
// не рисуется
int BlockCollisionShape::Render(int renderFlags, Renderer* renderer) {
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    if (renderFlags & kDrawSkipShapes) {
        return 0;
    }
    if (mShape.mType != ShapeData::kShapeNone) {
        return 0;
    }

    renderer->NotifyEvent(reinterpret_cast<intptr_t>(&mParams));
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

static void VisitShapesAtPointNode(BlockBase* block);

// Спуск по списку детей id
static void VisitChildList(BlockBase* block, int id) {
    for (BlockBase* child = block->GetSubBlockAt(id); child;
         child            = static_cast<BlockBase*>(child->mNext)) {
        VisitShapesAtPointNode(child);
    }
}

// 0x5DBE80 - один узел дерева. Точка сохраняется и восстанавливается вокруг спуска в узлы со своим
// пространством (сохранение - всегда, даже без пространства). Флаг Hidden обход не проверяет
static void VisitShapesAtPointNode(BlockBase* block) {
    if (!block) {
        return;
    }

    switch (block->mType) {
        case BlockType::ContainerStatic: {
            BlockStaticContainer* c = static_cast<BlockStaticContainer*>(block);
            Vector3 saved           = gShapeQueryPoint;
            if (c->mAttachSpace) {
                Matrix m = kIdentityMatrix;
                c->mAttachSpace->GetMatrix(m);
                Matrix inv = m.GetInverse();
                inv.OffsetPoint(gShapeQueryPoint);
            }
            VisitChildList(block, 0);
            gShapeQueryPoint = saved;
            break;
        }

        case BlockType::Container5:
        case BlockType::Room:
        case BlockType::Lamp:
            VisitChildList(block, 0);
            break;

        case BlockType::Container2:
            VisitChildList(block, 0);
            VisitChildList(block, 1);
            break;

        case BlockType::Lod: {
            // Точка внутри объема - детальный список [0], снаружи - дальний [1]
            BlockLod* lod = static_cast<BlockLod*>(block);
            VisitChildList(block, lod->mShape.ContainsPoint(gShapeQueryPoint) ? 0 : 1);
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
                anm->mSpace->GetMatrix(m);
                Matrix inv = m.GetInverse();
                inv.OffsetPoint(gShapeQueryPoint);
            }
            // Одиночный спуск в модель (без обхода mNext - это ссылка, не список)
            VisitShapesAtPointNode(anm->mModel);
            gShapeQueryPoint = saved;
            break;
        }

        case BlockType::Ref: {
            // Без клампа GetEffectiveList: границы проверяет сам GetSubBlockAt
            BlockRef* ref = static_cast<BlockRef*>(block);
            VisitChildList(block, ref->mRefTarget ? ref->mRefTarget->mActiveList : ref->mActiveList);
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
    VisitShapesAtPointNode(root);
}
