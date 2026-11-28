#include "game/effects/traces/TraceNode.h"

#include "game/blocks/collision/BlockTraceGroup.h"

// Часть, которую делает конструктор; снятие Hidden, зануление сферы и аллокацию буферов
// после публикации узла в дерево делает TraceManager::AddPoint
TraceNode::TraceNode()
    : BlockGenerator("TraceNode") {}

// 0x4BD920
TraceNode::~TraceNode() {
    for (int32 layer = 0; layer < kLayerCount; ++layer) {
        delete[] mVerts[layer];
    }
}

// 0x4BD870 - слой с нулевым счётчиком батч не тратит; публикация идёт до и независимо от
// frustum-теста в базе. Узел в кольце менеджера всегда один, поэтому mBatchCount не превышает 1.
// Индексация батчей плоская: layer * kMaxBatches + batch
int TraceNode::Render(int renderFlags, Renderer* renderer) {
    BlockTraceGroup* const group = static_cast<BlockTraceGroup*>(mParentBlock);

    for (int32 layer = 0; layer < kLayerCount; ++layer) {
        const uint32 count = mVertCount[layer];
        if (count == 0) {
            continue;
        }
        if (group->mBatchCount[layer] > 9) {
            continue;
        }

        group->mBatchVertices[layer][group->mBatchCount[layer]] = mVerts[layer];
        group->mBatchVertexCounts[layer][group->mBatchCount[layer]] =
            count >= (uint32)kVertRing ? kVertRing : (int32)count;
        ++group->mBatchCount[layer];
    }

    return BlockGenerator::Render(renderFlags, renderer);
}
