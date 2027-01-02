#include "game/world/SharpNodeQuery.h"

#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/BlockStaticContainer.h"
#include "game/blocks/ModelInstanceState.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <cstring>

// Общий scratch запроса sharp-узлов
static BlockCollisionShape* gSharpBlocks[30] = {};                 // 0x6F2E78
static BlockSpace* gSharpSpaces[30]          = {};                 // 0x6F328C
static Vector3 gQueryPos                     = {0.0f, 0.0f, 0.0f}; // 0x6F3268
static float gQueryRadius                    = 0.0f;               // 0x6F3274
static int32 gSharpCount                     = 0;                  // 0x6F34E0
// Контекст пространства-аниматора на время спуска в поддерево BlockAnmObj (тип 17):
// sharp-узлы внутри него позиционируются его матрицей
static BlockSpace* gSpaceCtx = nullptr; // 0x6F34E4
// Состояние экземпляра, чья модель обходится
static const ModelInstanceState* gStateCtx = nullptr;

// 0x56F3E0 - визитор TraverseTree: собирает sharp-узлы, проходящие фильтр расстояния,
// в gSharpBlocks/gSharpSpaces (лимит 30). -1 - спуск во все списки детей; для BlockRef - номер
// единственного активного списка
static int SharpNodeCollectCallback(BlockBase* block, void*) {
    if (block->IsFlagSet(BlockFlag::Hidden) || gSharpCount >= 30) {
        return -1;
    }
    if (block->mType == BlockType::CollisionShape && block->mName != nullptr &&
        strncmp(block->mName, "sharp", 5) == 0) {
        BlockCollisionShape* shape = static_cast<BlockCollisionShape*>(block);
        if (shape->mShape.mType != ShapeData::kShapePolyline) {
            return -1;
        }
        // Матрица мира узла: пространство родителя-ContainerStatic либо контекст объемлющего
        // BlockAnmObj; без обоих - identity
        Matrix m               = gIdentityMatrix;
        BlockSpace* space      = nullptr;
        BlockContainer* parent = block->mParentBlock;
        if (parent->mType == BlockType::ContainerStatic) {
            space = static_cast<BlockStaticContainer*>(parent)->mAttachSpace;
            if (space != nullptr) {
                space->GetMatrix(m);
            }
        } else if (gSpaceCtx != nullptr) {
            space = gSpaceCtx;
            space->GetMatrix(m);
        }
        // Допуск узла = mValues[0] (float; для way-полилиний - ширина дороги)
        const double tol = FloatFromBits(shape->mParams.mValues[0]);
        const float* pt  = static_cast<const float*>(shape->mShape.mData); // первая вершина
        // Мировая позиция первой вершины, порядок сложений: x-член + z-член, затем y-член, затем pos.
        // X до вычитания запроса не округляется до float, Y и Z - округляются
        const double wx = (double)m.right.x * pt[0] + (double)m.up.x * pt[2] + (double)m.front.x * pt[1] + m.pos.x;
        const float wy  = (float)((double)m.right.y * pt[0] + (double)m.up.y * pt[2] + (double)m.front.y * pt[1] + m.pos.y);
        const float wz  = (float)((double)m.right.z * pt[0] + (double)m.up.z * pt[2] + (double)m.front.z * pt[1] + m.pos.z);
        Vector3 d;
        d.x = (float)(wx - gQueryPos.x);
        d.y = wy - gQueryPos.y;
        d.z = wz - gQueryPos.z;
        // Сбор при len <= R+tol, NaN тоже собирает
        if (!(d.Length() > (double)gQueryRadius + tol)) {
            gSharpBlocks[gSharpCount] = shape;
            gSharpSpaces[gSharpCount] = space;
            ++gSharpCount;
        }
        return -1;
    }
    if (block->mType == BlockType::AnmObj) {
        if (block->IsFlagSet(BlockFlag::SkipPointQuery)) {
            return -1;
        }
        BlockAnmObj* anm = static_cast<BlockAnmObj*>(block);
        gSpaceCtx        = anm->mSpace;
        gStateCtx        = anm->GetModelState();
        anm->mModel->TraverseTree(SharpNodeCollectCallback, nullptr);
        gSpaceCtx = nullptr;
        gStateCtx = nullptr;
        return -1;
    }
    if (block->mType == BlockType::Ref) {
        BlockRef* ref          = static_cast<BlockRef*>(block);
        BlockRef* const source = ref->mRefTarget ? ref->mRefTarget : ref;
        const int32 own        = gStateCtx ? gStateCtx->FindList(source) : -1;
        const int32 sel        = own >= 0 ? own : source->mActiveList;
        if (sel < block->GetSubBlocksCount()) {
            return sel;
        }
        // GetSubBlocksCount зовётся второй раз
        return block->GetSubBlocksCount() - 1;
    }
    return -1;
}

// 0x56F380
BlockCollisionShape** QuerySharpNodesNear(BlockContainer* room, float x, float y, float z, float radius, int32* outCount) {
    gQueryPos.x  = x;
    gQueryPos.y  = y;
    gQueryPos.z  = z;
    gQueryRadius = radius;
    gSharpCount  = 0;
    room->TraverseTree(SharpNodeCollectCallback, nullptr);
    *outCount = gSharpCount;
    return gSharpBlocks;
}

// 0x56F5E0
int32 DecodeSharpNode(int32 idx, Vector3** outPoints, int32* outFlags, double* outRadius, int32** outValuesTail, int32* outValueCount, BlockSpace** outSpace) {
    BlockCollisionShape* b = gSharpBlocks[idx];
    if (b->mType != BlockType::CollisionShape) {
        return -1;
    }
    if (b->mShape.mType != ShapeData::kShapePolyline) {
        return -1;
    }
    *outSpace      = gSharpSpaces[idx];
    *outPoints     = static_cast<Vector3*>(b->mShape.mData);
    *outFlags      = b->mParams.mFlags;
    *outRadius     = (double)b->mParams.mParam * 0.01;
    *outValuesTail = b->mParams.mValues + 1;
    *outValueCount = b->mParams.mValueCount - 1;
    return b->mShape.mCount;
}
