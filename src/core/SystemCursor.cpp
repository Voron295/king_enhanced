#include "core/SystemCursor.h"

#include "graphics/DisplayState.h"
#include "graphics/Mask.h"
#include "graphics/SurfaceStore.h"
#include "platform/Window.h"

#include <algorithm>

SystemCursor gSystemCursor;

namespace {

// Цвет поверхностей ARGB умножен на альфу, у курсора системы - нет
uint32 Unpremultiply(uint32 argb) {
    const uint32 alpha = argb >> 24;
    if (alpha == 0) {
        return 0;
    }
    if (alpha == 0xFF) {
        return argb;
    }
    uint32 result = alpha << 24;
    for (uint32 shift = 0; shift < 24; shift += 8) {
        const uint32 channel = std::min<uint32>(0xFF, ((argb >> shift) & 0xFF) * 0xFF / alpha);
        result |= channel << shift;
    }
    return result;
}

int32 ScaleSize(uint32 size, int32 view, int32 frame) {
    return std::max<int32>(1, static_cast<int32>((static_cast<int64>(size) * view + frame / 2) / frame));
}

} // namespace

bool SystemCursor::Show(Mask* mask, int32 hotX, int32 hotY) {
    if (!mask || !(mask->mFlags & MASK_LOADED) || !(mask->mFlags & MASK_SURFACE) || !mask->mSurface) {
        return false;
    }
    const int32 frameWidth  = gDWidth;
    const int32 frameHeight = gDHeight;
    if (frameWidth <= 0 || frameHeight <= 0) {
        return false;
    }
    const int32 viewWidth  = gFrameViewWidth > 0 ? gFrameViewWidth : frameWidth;
    const int32 viewHeight = gFrameViewHeight > 0 ? gFrameViewHeight : frameHeight;
    uint32 width           = 0;
    uint32 height          = 0;
    if (!gSurfaces.ReadPixels(mask->mSurface, mScratch, width, height) || width == 0 || height == 0) {
        return false;
    }
    const bool cached = mBuilt && width == mSourceWidth && height == mSourceHeight && hotX == mHotX && hotY == mHotY && viewWidth == mViewWidth &&
                        viewHeight == mViewHeight && frameWidth == mFrameWidth && frameHeight == mFrameHeight && mScratch == mSource;
    if (!cached) {
        platform::DestroyCursorImage(mImage);
        mImage = nullptr;
        mSource.swap(mScratch);
        mSourceWidth  = width;
        mSourceHeight = height;
        mHotX         = hotX;
        mHotY         = hotY;
        mViewWidth    = viewWidth;
        mViewHeight   = viewHeight;
        mFrameWidth   = frameWidth;
        mFrameHeight  = frameHeight;
        mBuilt        = true;

        const int32 outWidth  = ScaleSize(width, viewWidth, frameWidth);
        const int32 outHeight = ScaleSize(height, viewHeight, frameHeight);
        mScratch.resize(static_cast<size_t>(outWidth) * outHeight);
        // Ближайший пиксель: пиксельная графика маски не размывается
        for (int32 y = 0; y < outHeight; ++y) {
            const uint32 sourceY       = std::min<uint32>(height - 1, static_cast<uint32>((2 * static_cast<int64>(y) + 1) * height / (2 * outHeight)));
            const uint32* const source = mSource.data() + static_cast<size_t>(sourceY) * width;
            uint32* const row          = mScratch.data() + static_cast<size_t>(y) * outWidth;
            for (int32 x = 0; x < outWidth; ++x) {
                const uint32 sourceX = std::min<uint32>(width - 1, static_cast<uint32>((2 * static_cast<int64>(x) + 1) * width / (2 * outWidth)));
                row[x]               = Unpremultiply(source[sourceX]);
            }
        }
        const int32 outHotX = static_cast<int32>(static_cast<int64>(hotX) * viewWidth / frameWidth);
        const int32 outHotY = static_cast<int32>(static_cast<int64>(hotY) * viewHeight / frameHeight);
        mImage              = platform::CreateCursorImage(mScratch.data(), outWidth, outHeight, outHotX, outHotY);
    }
    return platform::ShowCursorImage(mImage);
}

void SystemCursor::Release() {
    platform::DestroyCursorImage(mImage);
    mImage = nullptr;
    mBuilt = false;
    mSource.clear();
    mScratch.clear();
}
