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

bool ThatSortNode::HasCurrentViewBlocks() const {
    return mViewSerial == gFrameRenderer.GetViewSerial();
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
    return VisitSorted(renderer->GetSortBuffer(), renderFlags, renderer->GetFullMatrix(), [&](BlockBase* block) { block->Render(renderFlags, renderer); }) ? 1 : 0;
}

void ThatSortNode::Collect(int renderFlags, RenderCollector& collector) {
    if ((renderFlags & (kDrawDepthOnly | kDrawNoEffects)) || !BeginCollect(collector)) {
        return;
    }
    VisitSorted(collector.GetSortBuffer(), renderFlags, collector.GetFullMatrix(), [&](BlockBase* block) { block->Collect(renderFlags, collector); });
}

template <class Visit>
bool ThatSortNode::VisitSorted(RenderCollector::SortBuffer& buffer, int renderFlags, const Matrix& view, Visit visit) {
    const size_t begin = buffer.size();
    uint32 order       = 0;
    const auto add     = [&](BlockBase* block) {
        Vector3 pos {};
        block->GetPos(pos);
        view.OffsetPoint(pos);
        const float depth = std::isnan(pos.y) ? -std::numeric_limits<float>::infinity() : pos.y;
        buffer.push_back({depth, order++, block});
    };

    BlockBase* tail = GetChildListHead(0);
    if (tail) {
        while (tail->mNext) {
            tail = static_cast<BlockBase*>(tail->mNext);
        }
    }
    for (BlockBase* block = tail; block; block = static_cast<BlockBase*>(block->mPrev)) {
        add(block);
    }
    if (HasCurrentViewBlocks()) {
        for (BlockBase* block : mViewBlocks) {
            add(block);
        }
    }
    if (buffer.size() == begin) {
        return false;
    }
    RenderCollector::VisitSorted(buffer, begin, (renderFlags & kDrawReverse) != 0, visit);
    return true;
}
