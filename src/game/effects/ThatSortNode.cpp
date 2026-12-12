#include "game/effects/ThatSortNode.h"

#include "graphics/Renderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "math/Matrix.h"

#include <algorithm>
#include <cmath>
#include <limits>

ThatSortNode::ThatSortNode(const char* name)
    : BlockContainer(name, BlockType::Glow, 1) {}

int ThatSortNode::AddBlock(int /*id*/, BlockBase* block) {
    return BlockContainer::AddBlock(0, block);
}

void ThatSortNode::SyncViewBlocks() {
    const uint32 serial = gFrameRenderer.GetViewSerial();
    if (mViewSerial != serial) {
        mViewSerial = serial;
        mViewBlocks.clear();
    }
}

void ThatSortNode::AddViewBlock(BlockBase* block) {
    SyncViewBlocks();
    block->mModule = mModule;
    mViewBlocks.push_back(block);
}

// Дальние (меньшая глубина) рисуются первыми. При равной глубине - порядок
// постановки: дети списка (AddBlock вешает в голову, поэтому обход от хвоста),
// за ними блоки вида. NaN-глубина считается самой дальней
int ThatSortNode::Render(int renderFlags, Renderer* renderer) {
    if ((renderFlags & (kDrawDepthOnly | kDrawNoEffects)) || !BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }
    return VisitSorted(renderFlags, renderer->GetFullMatrix(), [&](BlockBase* block) { block->Render(renderFlags, renderer); }) ? 1 : 0;
}

void ThatSortNode::Collect(int renderFlags, RenderCollector& collector) {
    if ((renderFlags & (kDrawDepthOnly | kDrawNoEffects)) || !BeginCollect(collector)) {
        return;
    }
    VisitSorted(renderFlags, collector.GetFullMatrix(), [&](BlockBase* block) { block->Collect(renderFlags, collector); });
}

template <class Visit>
bool ThatSortNode::VisitSorted(int renderFlags, const Matrix& view, Visit visit) {
    SyncViewBlocks();
    mSortBuffer.clear();
    const auto addEntry = [&](BlockBase* block) {
        Vector3 pos {};
        block->GetPos(pos);
        view.OffsetPoint(pos);
        const float depth = std::isnan(pos.y) ? -std::numeric_limits<float>::infinity() : pos.y;
        mSortBuffer.push_back({block, depth});
    };

    BlockBase* tail = GetChildListHead(0);
    if (tail) {
        while (tail->mNext) {
            tail = static_cast<BlockBase*>(tail->mNext);
        }
    }
    for (BlockBase* block = tail; block; block = static_cast<BlockBase*>(block->mPrev)) {
        addEntry(block);
    }
    for (BlockBase* block : mViewBlocks) {
        addEntry(block);
    }
    if (mSortBuffer.empty()) {
        return false;
    }

    std::stable_sort(mSortBuffer.begin(), mSortBuffer.end(), [](const ThatSortEntry& a, const ThatSortEntry& b) {
        return a.mDepth < b.mDepth;
    });

    if (renderFlags & kDrawReverse) {
        for (auto it = mSortBuffer.rbegin(); it != mSortBuffer.rend(); ++it) {
            visit(it->mBlock);
        }
    } else {
        for (const ThatSortEntry& entry : mSortBuffer) {
            visit(entry.mBlock);
        }
    }
    return true;
}
