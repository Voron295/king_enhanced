#pragma once
#include "graphics/rhi/RhiTypes.h"

// Сравнение описаний конвейеров для кэшей бэкендов
namespace rhi {

inline bool SameLayout(const VertexLayout& a, const VertexLayout& b) {
    if (a.mStride != b.mStride || a.mCount != b.mCount) {
        return false;
    }
    for (uint32 i = 0; i < a.mCount; ++i) {
        const VertexAttrib& x = a.mAttribs[i];
        const VertexAttrib& y = b.mAttribs[i];
        if (x.mSemantic != y.mSemantic || x.mSemanticIndex != y.mSemanticIndex || x.mFormat != y.mFormat || x.mOffset != y.mOffset) {
            return false;
        }
    }
    return true;
}

inline uint32 BlendKey(const BlendState& blend) {
    return (blend.mEnable ? 1u : 0u) | (static_cast<uint32>(blend.mSrcColor) << 1) | (static_cast<uint32>(blend.mDstColor) << 4) |
           (static_cast<uint32>(blend.mSrcAlpha) << 7) | (static_cast<uint32>(blend.mDstAlpha) << 10) | (static_cast<uint32>(blend.mWriteMask) << 13);
}

inline uint32 DepthKey(const DepthState& depth) {
    return (depth.mTest ? 1u : 0u) | (depth.mWrite ? 2u : 0u) | (static_cast<uint32>(depth.mFunc) << 2);
}

inline bool SameRaster(const RasterState& a, const RasterState& b) {
    return a.mCull == b.mCull && a.mDepthBias == b.mDepthBias && a.mSlopeBias == b.mSlopeBias && a.mDepthClip == b.mDepthClip;
}

inline bool SameDesc(const PipelineDesc& a, const PipelineDesc& b) {
    return a.mProgram.mId == b.mProgram.mId && SameLayout(a.mLayout, b.mLayout) && BlendKey(a.mBlend) == BlendKey(b.mBlend) &&
           DepthKey(a.mDepth) == DepthKey(b.mDepth) && SameRaster(a.mRaster, b.mRaster) && a.mTopology == b.mTopology;
}

} // namespace rhi
