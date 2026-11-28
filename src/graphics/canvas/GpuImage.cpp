#include "graphics/canvas/GpuImage.h"

#include "graphics/canvas/Canvas.h"

#include <algorithm>

bool GpuImage::Create(rhi::Device& device, const rhi::TextureDesc& desc) {
    mTexture = device.CreateTexture(desc);
    if (mTexture.IsValid() && (desc.mFlags & rhi::kTextureSrgbView) && device.SupportsSrgbViews()) {
        mSrgbView = device.CreateSrgbView(mTexture);
    }
    InvalidateAll();
    return mTexture.IsValid();
}

void GpuImage::Destroy(rhi::Device& device) {
    gCanvas.BeforeImageChange(*this);
    if (mSrgbView.IsValid()) {
        device.DestroyTexture(mSrgbView);
    }
    device.DestroyTexture(mTexture);
    mTexture  = {};
    mSrgbView = {};
    InvalidateAll();
}

void GpuImage::Invalidate(const Rect& rect) {
    if (rect.right <= rect.left || rect.bottom <= rect.top) {
        return;
    }
    gCanvas.BeforeImageChange(*this);
    if (mDirty.right <= mDirty.left) {
        mDirty = rect;
        return;
    }
    mDirty.left   = std::min(mDirty.left, rect.left);
    mDirty.top    = std::min(mDirty.top, rect.top);
    mDirty.right  = std::max(mDirty.right, rect.right);
    mDirty.bottom = std::max(mDirty.bottom, rect.bottom);
}

void GpuImage::InvalidateAll() {
    gCanvas.BeforeImageChange(*this);
    mDirtyAll = true;
}

Rect GpuImage::GetDirtyRect(uint32 width, uint32 height) const {
    const int32 w = static_cast<int32>(width);
    const int32 h = static_cast<int32>(height);
    if (mDirtyAll) {
        return {0, 0, w, h};
    }
    Rect out;
    out.left   = std::clamp(mDirty.left, 0, w);
    out.top    = std::clamp(mDirty.top, 0, h);
    out.right  = std::clamp(mDirty.right, out.left, w);
    out.bottom = std::clamp(mDirty.bottom, out.top, h);
    return out;
}

void GpuImage::ClearDirty() {
    mDirty    = {};
    mDirtyAll = false;
}
