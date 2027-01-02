#include "graphics/SurfaceStore.h"

#include "graphics/DisplayState.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "platform/Platform.h"

#include <algorithm>
#include <cstring>
#include <vector>

SurfaceStore gSurfaces;

namespace {

CpuSurface* FromHandle(RenderSurface* surface) {
    return static_cast<CpuSurface*>(surface);
}

// Прозрачным текселям - цвет ближайших непрозрачных по пирамиде средних (pull-push), альфа
// остаётся нулевой: видеокарта усредняет уровни мипов вместе с цветом под нулевой альфой, и
// без заливки края листвы и решёток на дальних уровнях темнеют
void FillTransparentTexels(uint32* pixels, uint32 width, uint32 height) {
    struct Sum {
        uint64 r, g, b;
        uint32 n;
    };
    std::vector<std::vector<Sum>> levels;
    std::vector<uint32> widths, heights;
    levels.emplace_back(static_cast<size_t>(width) * height);
    widths.push_back(width);
    heights.push_back(height);
    bool anyTransparent = false;
    bool anyOpaque      = false;
    for (size_t i = 0; i < levels[0].size(); ++i) {
        const uint32 p = pixels[i];
        if ((p >> 24) == 0) {
            levels[0][i]   = {};
            anyTransparent = true;
            continue;
        }
        levels[0][i] = {(p >> 16) & 0xFF, (p >> 8) & 0xFF, p & 0xFF, 1};
        anyOpaque    = true;
    }
    if (!anyTransparent || !anyOpaque) {
        return;
    }
    while (widths.back() > 1 || heights.back() > 1) {
        const uint32 w  = widths.back();
        const uint32 h  = heights.back();
        const uint32 nw = (w + 1) / 2;
        const uint32 nh = (h + 1) / 2;
        std::vector<Sum> next(static_cast<size_t>(nw) * nh, Sum {});
        const std::vector<Sum>& cur = levels.back();
        for (uint32 y = 0; y < h; ++y) {
            for (uint32 x = 0; x < w; ++x) {
                const Sum& s = cur[static_cast<size_t>(y) * w + x];
                Sum& d       = next[static_cast<size_t>(y / 2) * nw + x / 2];
                d.r += s.r;
                d.g += s.g;
                d.b += s.b;
                d.n += s.n;
            }
        }
        levels.push_back(std::move(next));
        widths.push_back(nw);
        heights.push_back(nh);
    }
    for (uint32 y = 0; y < height; ++y) {
        for (uint32 x = 0; x < width; ++x) {
            uint32& p = pixels[static_cast<size_t>(y) * width + x];
            if ((p >> 24) != 0) {
                continue;
            }
            for (size_t k = 1; k < levels.size(); ++k) {
                const Sum& s = levels[k][static_cast<size_t>(y >> k) * widths[k] + (x >> k)];
                if (s.n != 0) {
                    p = static_cast<uint32>(((s.r / s.n) << 16) | ((s.g / s.n) << 8) | (s.b / s.n));
                    break;
                }
            }
        }
    }
}

uint32 TextureSurfaceFormat(const Texture* tex) {
    if (tex->mTextureFormat == TextureBump) {
        return SURFACE_BUMP;
    }
    if (tex->mDepth == 4) {
        return tex->HasAlpha() ? SURFACE_BGRA : SURFACE_BGRX;
    }
    if (tex->mTextureFormat == Texture555) {
        return SURFACE_555;
    }
    return tex->mTextureFormat == Texture4444 ? SURFACE_4444 : SURFACE_565;
}

} // namespace

void SurfaceStore::Init(rhi::Device* device, const uint32* palette) {
    mDevice       = device;
    mPalette      = palette;
    mDeviceThread = platform::CurrentThreadId();
}

void SurfaceStore::Shutdown() {
    ReleaseDeferred();
    mDevice = nullptr;
}

void SurfaceStore::ReleaseDeferred() {
    std::vector<CpuSurface*> surfaces;
    {
        const std::lock_guard<std::mutex> lock(mDeferredMutex);
        surfaces.swap(mDeferredSurfaces);
    }
    for (CpuSurface* const surface : surfaces) {
        DestroySurface(surface);
    }
}

bool SurfaceStore::PrepareCanvasImage(CpuSurface& surface) {
    return gFrameRenderer.HasScene() && PrepareSurfaceTexture(&surface);
}

// --- поверхности ---

RenderSurface* SurfaceStore::CreateSurface(uint32 width, uint32 height) {
    return NewSurface(width, height, static_cast<uint32>(gDepthMode));
}

void SurfaceStore::SetSurfaceColorKey(RenderSurface* surface, uint32 key) {
    CpuSurface* const target = FromHandle(surface);
    target->mColorKey        = key;
    target->mHasColorKey     = true;
    target->mImage.InvalidateAll();
}

bool SurfaceStore::LockSurface(RenderSurface* surface, SurfaceLock* lock) {
    CpuSurface* const target = FromHandle(surface);
    if (target->mPixels.empty()) {
        *lock = {};
        return false;
    }
    lock->mData          = target->mPixels.data();
    lock->mPitch         = static_cast<int32>(target->mWidth * target->mBytesPerPixel);
    lock->mWidth         = target->mWidth;
    lock->mHeight        = target->mHeight;
    lock->mBytesPerPixel = target->mBytesPerPixel;
    return true;
}

void SurfaceStore::UnlockSurface(RenderSurface* surface) {
    FromHandle(surface)->mImage.InvalidateAll();
}

void SurfaceStore::ReleaseSurface(RenderSurface* surface) {
    CpuSurface* const target = FromHandle(surface);
    if (!target) {
        return;
    }
    if (mDevice && platform::CurrentThreadId() != mDeviceThread) {
        const std::lock_guard<std::mutex> lock(mDeferredMutex);
        mDeferredSurfaces.push_back(target);
        return;
    }
    DestroySurface(target);
}

RenderSurface* SurfaceStore::CreateSurfaceFromImage(int width, int height, const void* imageData) {
    if (!imageData || width <= 0 || height <= 0 || gDWidth <= 0) {
        return nullptr;
    }
    const uint32 bpp          = static_cast<uint32>(gDepthMode);
    const int cols            = width / gDWidth + ((width % gDWidth) != 0 ? 1 : 0);
    CpuSurface* const surface = NewSurface(static_cast<uint32>(gDWidth), static_cast<uint32>(height * cols), bpp);
    const size_t pitch        = static_cast<size_t>(gDWidth) * bpp;
    const size_t bandStride   = static_cast<size_t>(height) * pitch;
    uint8* rowBase            = surface->mPixels.data();
    const uint8* src          = static_cast<const uint8*>(imageData);
    for (int r = 0; r < height; ++r) {
        uint8* dst     = rowBase;
        const uint8* s = src;
        for (int col = 0; col < width; col += gDWidth) {
            const int pixels = (gDWidth + col >= width) ? (width - col) : gDWidth;
            memcpy(dst, s, static_cast<size_t>(pixels) * bpp);
            s += static_cast<size_t>(pixels) * bpp;
            dst += bandStride;
        }
        rowBase += pitch;
        src += static_cast<size_t>(width) * bpp;
    }
    return surface;
}

RenderSurface* SurfaceStore::CreateArgbSurface(uint32 width, uint32 height, const uint32* pixels) {
    if (!pixels || width == 0 || height == 0) {
        return nullptr;
    }
    CpuSurface* const surface = NewSurface(width, height, 4);
    surface->mFormat          = SURFACE_ARGB;
    memcpy(surface->mPixels.data(), pixels, static_cast<size_t>(width) * height * 4);
    return surface;
}

void SurfaceStore::CopySurface16(RenderSurface* dst, RenderSurface* src, uint32 flags) {
    rhi::DeviceTimeScope timeScope;
    CpuSurface* const to         = FromHandle(dst);
    const CpuSurface* const from = FromHandle(src);
    if (!to || !from || to->mBytesPerPixel != from->mBytesPerPixel || from->mPixels.empty() || to->mPixels.empty()) {
        return;
    }
    uint32 step = 1;
    if (flags & COPY_STEP2) {
        step = 2;
    } else if (flags & COPY_STEP3) {
        step = 3;
    } else if (flags & COPY_STEP4) {
        step = 4;
    }
    const uint32 bpp = from->mBytesPerPixel;
    for (uint32 row = 0, srcRow = 0; row < to->mHeight && srcRow < from->mHeight; ++row, srcRow += step) {
        const uint32 srcY       = (flags & COPY_FLIP_VERTICAL) ? from->mHeight - 1 - srcRow : srcRow;
        const uint8* const line = from->mPixels.data() + static_cast<size_t>(srcY) * from->mWidth * bpp;
        uint8* out              = to->mPixels.data() + static_cast<size_t>(row) * to->mWidth * bpp;
        for (uint32 x = 0, srcX = 0; x < to->mWidth && srcX < from->mWidth; ++x, srcX += step) {
            const uint32 column = (flags & COPY_MIRROR) ? from->mWidth - 1 - srcX : srcX;
            memcpy(out, line + static_cast<size_t>(column) * bpp, bpp);
            out += bpp;
        }
    }
    to->mImage.InvalidateAll();
}

bool SurfaceStore::ReadPixels(RenderSurface* surface, std::vector<uint32>& pixels, uint32& width, uint32& height) const {
    const CpuSurface* const source = FromHandle(surface);
    if (!source || source->mPixels.empty() || (source->mBytesPerPixel == 1 && !mPalette)) {
        return false;
    }
    width  = source->mWidth;
    height = source->mHeight;
    pixels.resize(static_cast<size_t>(width) * height);
    ConvertPixels(*source, reinterpret_cast<uint8*>(pixels.data()), width * 4, mPalette);
    return true;
}

// --- поверхности текстур и масок ---

int SurfaceStore::AllocTextureSurface(Texture* tex, int flags) {
    rhi::DeviceTimeScope timeScope;
    if (tex->mFlags & TEXTURE_HAS_SURFACE) {
        return 1;
    }
    tex->mSurface = nullptr;
    // Bump-уровень генерируется в 2 байтах при любой глубине источника
    const bool trueColor = tex->mDepth == 4 && tex->mTextureFormat != TextureBump;
    if ((flags & kTextureAllocPlainSurface) == 0 && (tex->mMaxMipLevels != 0 || (tex->mWidth == 1 && tex->mHeight == 1))) {
        CpuSurface* const surface = NewSurface(tex->mWidth, tex->mHeight, trueColor ? 4 : 2);
        surface->mMipmapped       = tex->mMaxMipLevels != 0;
        surface->mFormat          = TextureSurfaceFormat(tex);
        if (tex->mFlags & TEXTURE_COLOR_KEY) {
            surface->mHasColorKey = true;
        }
        tex->mDDSurface = surface;
        FillTextureSurface(tex, flags & kTextureAllocFromStream, nullptr, 1.0);
        tex->mSurface = tex->mDDSurface;
        tex->mFlags |= TEXTURE_HAS_SURFACE;
        return 1;
    }
    // Немипованная 16-битная поверхность - в формате кадра; 4-байтной полосы шириной кадра не нужны
    if ((flags & kTextureAllocPlainSurface) || trueColor) {
        CpuSurface* const surface = NewSurface(tex->mWidth, tex->mHeight, trueColor ? 4 : static_cast<uint32>(GetCurrentDepthMode()));
        if (trueColor) {
            surface->mFormat = TextureSurfaceFormat(tex);
        }
        tex->mDDSurface = surface;
        FillTextureSurface(tex, flags & kTextureAllocFromStream, nullptr, 1.0);
        tex->mFlags |= TEXTURE_HAS_SURFACE;
        return 1;
    }
    if (tex->mImageDataSurface) {
        ReleaseSurface(tex->mImageDataSurface);
        tex->mImageDataSurface = nullptr;
    }
    tex->mImageDataSurface = CreateSurfaceFromImage(tex->mWidth, tex->mHeight, tex->mImageData);
    if (!tex->mImageDataSurface) {
        tex->mDDSurface = nullptr;
        return 0;
    }
    tex->mDDSurface = tex->mImageDataSurface;
    tex->mFlags |= TEXTURE_HAS_SURFACE;
    return 1;
}

void SurfaceStore::FillTextureSurface(Texture* tex, int32 streamFlag, const TextureSubImage* region, double brightness) {
    rhi::DeviceTimeScope timeScope;
    if (!tex->mDDSurface) {
        return;
    }
    CpuSurface* const surface = FromHandle(tex->mDDSurface);
    const int32 bytesPerPixel = static_cast<int32>(surface->mBytesPerPixel);
    const int32 streamed      = streamFlag & 1;

    char* src      = streamed ? tex->sectionStart : tex->mImageData;
    int32 srcPitch = (tex->mSourceBytesPerPixel ? tex->mSourceBytesPerPixel : bytesPerPixel) * tex->mWidth;
    int32 height   = tex->mHeight;
    int32 width    = tex->mWidth;
    int32 dstX     = 0;
    int32 dstY     = 0;
    if (region) {
        srcPitch = region->mSrcPitch;
        height   = region->mHeight;
        src      = region->mSrcData;
        width    = region->mWidth;
        dstX     = region->mDstX;
        dstY     = region->mDstY;
    }
    if (streamed) {
        tex->mStreamManager->Skip(static_cast<int32>(reinterpret_cast<intptr_t>(src + tex->mOffset)), srcPitch * height);
    }
    const int32 dstPitch = static_cast<int32>(surface->mWidth) * bytesPerPixel;
    char* const dst      = reinterpret_cast<char*>(surface->mPixels.data()) + dstY * dstPitch + dstX * bytesPerPixel;
    // Текстуру капель на стекле перезаливают из памяти каждый кадр: при тех же
    // пикселях (простое копирование без правки яркости) заливать нечего
    const bool plainCopy = !streamed && tex->mTextureFormat != TextureBump && brightness > 0.99 && srcPitch == dstPitch && dstPitch == tex->mDepth * width;
    if (plainCopy && memcmp(dst, src, static_cast<size_t>(dstPitch) * height) == 0) {
        return;
    }
    tex->LoadLevelPixels(dst, dstPitch, src, srcPitch, height, width, brightness, streamFlag);
    surface->mImage.Invalidate({dstX, dstY, dstX + width, dstY + height});
}

void SurfaceStore::ReleaseTextureSurface(Texture* tex) {
    if ((tex->mFlags & TEXTURE_HAS_SURFACE) == 0) {
        return;
    }
    if (tex->mImageDataSurface) {
        ReleaseSurface(tex->mImageDataSurface);
    } else if (tex->mDDSurface) {
        ReleaseSurface(tex->mDDSurface);
    }
    tex->mSurface          = nullptr;
    tex->mDDSurface        = nullptr;
    tex->mImageDataSurface = nullptr;
    tex->mFlags &= ~TEXTURE_HAS_SURFACE;
}

void SurfaceStore::SetTextureColorKey(Texture* tex, uint32 key) {
    if (tex->mDDSurface) {
        SetSurfaceColorKey(tex->mDDSurface, key);
    }
}

int SurfaceStore::InitMaskSurface(Mask* mask) {
    rhi::DeviceTimeScope timeScope;
    if ((mask->mFlags & MASK_SURFACE) != 0) {
        return 1;
    }
    const uint32 width        = static_cast<uint32>(mask->mWidth);
    const uint32 height       = static_cast<uint32>(mask->mHeight);
    const uint32 depth        = static_cast<uint32>(mask->mDepth);
    CpuSurface* const surface = NewSurface(width, height, depth);
    surface->mHasColorKey     = true;

    const uint8* src = static_cast<const uint8*>(mask->mDataOffset);
    uint8* row       = surface->mPixels.data();
    for (uint32 y = 0; y < height; ++y) {
        uint8* dst = row;
        for (uint32 x = 0; x < width;) {
            const uint8 run    = *src++;
            const uint32 count = run & kMaskRleLengthMask;
            const uint32 bytes = depth * count;
            if (count == 0 || x + count > width) {
                break;
            }
            if ((run & kMaskRleSkip) != 0) {
                memset(dst, 0, bytes);
            } else {
                memcpy(dst, src, bytes);
                src += bytes;
            }
            dst += bytes;
            x += count;
        }
        row += static_cast<size_t>(width) * depth;
    }
    delete[] static_cast<char*>(mask->mDataOffset);
    mask->mDataOffset = nullptr;
    mask->mSurface    = surface;
    mask->mFlags |= MASK_SURFACE;
    return 1;
}

// --- копии кадра ---

bool SurfaceStore::CopyFrameToTexture(Texture* tex) {
    rhi::DeviceTimeScope timeScope;
    gFrameRenderer.FlushQueues();
    if (!gFrameRenderer.HasScene() || !tex->mDDSurface) {
        return false;
    }
    CpuSurface* const surface = FromHandle(tex->mDDSurface);
    if (surface->mWidth != gFrameRenderer.GetWidth() || surface->mHeight != gFrameRenderer.GetHeight() || surface->mMipmapped) {
        return false;
    }
    if (!surface->mReadback) {
        surface->mReadback = true;
        surface->mImage.Destroy(*mDevice);
    }
    if (!PrepareSurfaceTexture(surface)) {
        return false;
    }
    gFrameRenderer.CopyFrame(surface->mImage.GetTexture());
    surface->mFrameCopyUnread = true;
    return true;
}

void SurfaceStore::ReadFrameCopy(Texture* tex) {
    rhi::DeviceTimeScope timeScope;
    if (!mDevice || !tex->mDDSurface || !tex->mImageData) {
        return;
    }
    CpuSurface* const surface  = FromHandle(tex->mDDSurface);
    const rhi::Texture texture = surface->mImage.GetTexture();
    if (!surface->mFrameCopyUnread || !texture.IsValid()) {
        return;
    }
    rhi::MappedData mapped;
    if (!mDevice->MapReadback(texture, &mapped)) {
        return;
    }
    const uint32 width  = std::min<uint32>(surface->mWidth, static_cast<uint32>(tex->mWidth));
    const uint32 height = std::min<uint32>(surface->mHeight, static_cast<uint32>(tex->mHeight));
    for (uint32 y = 0; y < height; ++y) {
        const uint32* const row = reinterpret_cast<const uint32*>(static_cast<const uint8*>(mapped.mData) + static_cast<size_t>(y) * mapped.mPitch);
        uint16* const out       = reinterpret_cast<uint16*>(tex->mImageData) + static_cast<size_t>(y) * tex->mWidth;
        for (uint32 x = 0; x < width; ++x) {
            out[x] = Pack565(row[x]);
        }
    }
    mDevice->UnmapReadback(texture);
    surface->mFrameCopyUnread = false;
}

void SurfaceStore::SetAlphaSlope(Texture* tex, bool enabled) {
    if (!tex->mDDSurface) {
        return;
    }
    CpuSurface* const surface = FromHandle(tex->mDDSurface);
    if (surface->mAlphaSlope != enabled) {
        surface->mAlphaSlope = enabled;
        surface->mImage.Invalidate({0, 0, static_cast<int32>(surface->mWidth), static_cast<int32>(surface->mHeight)});
    }
}

// --- внутреннее ---

namespace {

// Цвет пикселей BGRA целой текстуры заменяется наклоном её альфы
void EncodeAlphaSlope(uint32* pixels, uint32 width, uint32 height) {
    std::vector<uint8> alpha(static_cast<size_t>(width) * height);
    for (size_t i = 0; i < alpha.size(); ++i) {
        alpha[i] = static_cast<uint8>(pixels[i] >> 24);
    }
    const auto slope = [](uint8 next, uint8 prev) {
        // Альфа 4444 в байте - шестнадцатые, умноженные на 17
        const int32 value = 128 + 8 * (static_cast<int32>(next) - static_cast<int32>(prev)) / 17;
        return static_cast<uint32>(value < 0 ? 0 : (value > 255 ? 255 : value));
    };
    for (uint32 y = 0; y < height; ++y) {
        const uint8* const row   = &alpha[static_cast<size_t>(y) * width];
        const uint8* const above = &alpha[static_cast<size_t>((y + height - 1) % height) * width];
        const uint8* const below = &alpha[static_cast<size_t>((y + 1) % height) * width];
        for (uint32 x = 0; x < width; ++x) {
            const uint32 dx                            = slope(row[(x + 1) % width], row[(x + width - 1) % width]);
            const uint32 dy                            = slope(below[x], above[x]);
            pixels[static_cast<size_t>(y) * width + x] = (static_cast<uint32>(row[x]) << 24) | (dx << 16) | (dy << 8);
        }
    }
}

} // namespace

CpuSurface* SurfaceStore::NewSurface(uint32 width, uint32 height, uint32 bytesPerPixel) {
    CpuSurface* const surface = new CpuSurface;
    surface->mWidth           = width;
    surface->mHeight          = height;
    surface->mBytesPerPixel   = bytesPerPixel;
    surface->mPixels.assign(static_cast<size_t>(width) * height * bytesPerPixel, 0);
    return surface;
}

// Текстура поверхности: создать при первом обращении, после записи залить
// изменённый прямоугольник
bool SurfaceStore::PrepareSurfaceTexture(CpuSurface* surface) {
    if (surface->mWidth == 0 || surface->mHeight == 0) {
        return false;
    }
    GpuImage& image = surface->mImage;
    if (!image.GetTexture().IsValid()) {
        uint32 maxLevels = 1;
        for (uint32 size = surface->mWidth > surface->mHeight ? surface->mWidth : surface->mHeight; size > 1; size >>= 1) {
            ++maxLevels;
        }
        rhi::TextureDesc desc;
        desc.mWidth     = surface->mWidth;
        desc.mHeight    = surface->mHeight;
        desc.mMipLevels = surface->mMipmapped ? maxLevels : 1;
        desc.mFormat    = rhi::Format::BGRA8;
        desc.mFlags     = rhi::kTextureSampled;
        if (surface->mMipmapped) {
            desc.mFlags |= rhi::kTextureGenerateMips;
        }
        if (surface->mReadback) {
            desc.mFlags |= rhi::kTextureReadback;
        }
        if (mSrgbViews && !surface->mReadback) {
            desc.mFlags |= rhi::kTextureSrgbView;
        }
        if (!image.Create(*mDevice, desc)) {
            return false;
        }
    }
    if (image.IsDirty()) {
        // Наклон зависит от соседних текселей: заливается вся текстура
        const Rect dirty = surface->mAlphaSlope ? Rect {0, 0, static_cast<int32>(surface->mWidth), static_cast<int32>(surface->mHeight)} : image.GetDirtyRect(surface->mWidth, surface->mHeight);
        if (dirty.right > dirty.left && dirty.bottom > dirty.top) {
            const uint32 width  = static_cast<uint32>(dirty.Width());
            const uint32 height = static_cast<uint32>(dirty.Height());
            const uint32 pitch  = width * 4;
            mConvertBuffer.resize(static_cast<size_t>(pitch) * height);
            ConvertPixels(*surface, dirty, mConvertBuffer.data(), pitch, mPalette);
            if (surface->mAlphaSlope) {
                EncodeAlphaSlope(reinterpret_cast<uint32*>(mConvertBuffer.data()), width, height);
            }
            if (surface->mMipmapped && (surface->mHasColorKey || surface->mFormat == SURFACE_BGRA) && width == surface->mWidth && height == surface->mHeight) {
                FillTransparentTexels(reinterpret_cast<uint32*>(mConvertBuffer.data()), width, height);
            }
            if (width == surface->mWidth && height == surface->mHeight) {
                mDevice->UpdateTexture(image.GetTexture(), mConvertBuffer.data(), pitch);
            } else {
                mDevice->UpdateTextureRegion(image.GetTexture(), static_cast<uint32>(dirty.left), static_cast<uint32>(dirty.top), width, height, mConvertBuffer.data(), pitch);
            }
            if (surface->mMipmapped) {
                mDevice->GenerateMips(image.GetTexture());
            }
        }
        image.ClearDirty();
    }
    return true;
}

void SurfaceStore::DestroySurface(CpuSurface* surface) {
    if (mDevice) {
        surface->mImage.Destroy(*mDevice);
    }
    delete surface;
}
