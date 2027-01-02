#include "graphics/OpaqueQueue.h"

#include "graphics/Material.h"
#include "graphics/scene3d/StaticMeshArena.h"

#include <algorithm>
#include <numeric>
#include <tuple>

namespace {

// Видеокарты телефонов обрабатывают все вершины между наименьшим и наибольшим индексом отрисовки.
// Кусок за разрывом длиннее этого начинает новую группу: лишние вершины дороже вызова
constexpr uint32 kMaxVertexGap = 512;

uint32 PackState(const ModelPiece& piece) {
    return static_cast<uint32>(piece.mRange->mLayout) | (static_cast<uint32>(piece.mUvCount) << 4) | (static_cast<uint32>(piece.mShowFace) << 8) | (piece.mVertexSpecular ? 1u << 12 : 0u) | (piece.mAnimated ? 1u << 13 : 0u) |
           (piece.mFaceAnimation ? 1u << 14 : 0u) | (piece.mReverseCull ? 1u << 15 : 0u);
}

} // namespace

void OpaqueQueue::Clear() {
    mItems.clear();
    mBlockCount = 0;
    mOrder.clear();
    mGroups.clear();
    mBlockBegin.clear();
    mIndices.clear();
}

void OpaqueQueue::AppendIndices(const ModelPiece& piece, Group& group) {
    const StaticMeshRange& range = *piece.mRange;
    const uint32 base            = range.mBaseVertex - group.mBaseVertex;
    const uint32 count           = piece.mIndexCount != 0 ? piece.mIndexCount : range.mVertexCount;
    const size_t begin           = mIndices.size();
    mIndices.resize(begin + count);
    uint32* const out = mIndices.data() + begin;
    if (piece.mIndexCount != 0) {
        const uint16* const indices = range.mArena->GetIndices(range.mChunk) + piece.mFirstIndex;
        for (uint32 i = 0; i < count; ++i) {
            out[i] = base + indices[i];
        }
    } else {
        std::iota(out, out + count, base);
    }
    group.mIndexCount += count;
}

void OpaqueQueue::Build(const std::vector<uint32>& sameContext) {
    const auto key = [&](uint32 index) {
        const Item& item             = mItems[index];
        const StaticMeshRange& range = *item.mPiece.mRange;
        return std::make_tuple(item.mBlock, sameContext[item.mContext], item.mPiece.mPainted, item.mPiece.mMaterial, range.mArena, range.mChunk, PackState(item.mPiece));
    };
    mOrder.resize(mItems.size());
    std::iota(mOrder.begin(), mOrder.end(), 0u);
    std::sort(mOrder.begin(), mOrder.end(), [&](uint32 a, uint32 b) {
        const auto keyA = key(a);
        const auto keyB = key(b);
        if (keyA != keyB) {
            return keyA < keyB;
        }
        const uint32 baseA = mItems[a].mPiece.mRange->mBaseVertex;
        const uint32 baseB = mItems[b].mPiece.mRange->mBaseVertex;
        return std::tie(baseA, a) < std::tie(baseB, b);
    });
    for (uint32 i = 0; i < mOrder.size(); ++i) {
        const StaticMeshRange& range = *mItems[mOrder[i]].mPiece.mRange;
        if (i == 0 || key(mOrder[i - 1]) != key(mOrder[i]) || range.mBaseVertex > mGroups.back().mBaseVertex + mGroups.back().mVertexSpan + kMaxVertexGap) {
            Group& added      = mGroups.emplace_back();
            added.mBegin      = i;
            added.mFirstItem  = mOrder[i];
            added.mBaseVertex = range.mBaseVertex;
        }
        Group& group      = mGroups.back();
        group.mFirstItem  = std::min(group.mFirstItem, mOrder[i]);
        group.mVertexSpan = std::max(group.mVertexSpan, range.mBaseVertex + range.mVertexCount - group.mBaseVertex);
        ++group.mCount;
    }
    // Из граней в одной плоскости видна нарисованная последней, поэтому порядок материалов не зависит
    // от набора видимых кусков. Дерево рисуется с конца, и материалы идут так же
    const auto place = [&](const Group& group) {
        const Item& item  = mItems[group.mFirstItem];
        const uint32 rank = item.mPiece.IsDepthOnly() ? 0 : ~item.mPiece.mMaterial->mDrawRank;
        return std::make_tuple(item.mBlock, sameContext[item.mContext], rank, group.mFirstItem);
    };
    std::sort(mGroups.begin(), mGroups.end(), [&](const Group& a, const Group& b) { return place(a) < place(b); });
    mBlockBegin.assign(mBlockCount + 1, 0);
    for (Group& group : mGroups) {
        ++mBlockBegin[GetItem(group, 0).mBlock + 1];
        if (group.mCount == 1) {
            continue;
        }
        group.mFirstIndex = static_cast<uint32>(mIndices.size());
        for (uint32 i = 0; i < group.mCount; ++i) {
            AppendIndices(GetItem(group, i).mPiece, group);
        }
    }
    std::partial_sum(mBlockBegin.begin(), mBlockBegin.end(), mBlockBegin.begin());
}
