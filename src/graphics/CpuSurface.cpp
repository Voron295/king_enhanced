#include "graphics/CpuSurface.h"

uint32 Expand565(uint32 p) {
    const uint32 r = (p >> 11) & 0x1F;
    const uint32 g = (p >> 5) & 0x3F;
    const uint32 b = p & 0x1F;
    return ((r << 3 | r >> 2) << 16) | ((g << 2 | g >> 4) << 8) | (b << 3 | b >> 2);
}

uint32 Expand555(uint32 p) {
    const uint32 r = (p >> 10) & 0x1F;
    const uint32 g = (p >> 5) & 0x1F;
    const uint32 b = p & 0x1F;
    return ((r << 3 | r >> 2) << 16) | ((g << 3 | g >> 2) << 8) | (b << 3 | b >> 2);
}

uint32 Expand4444(uint32 p) {
    const uint32 a = (p >> 12) & 0xF;
    const uint32 r = (p >> 8) & 0xF;
    const uint32 g = (p >> 4) & 0xF;
    const uint32 b = p & 0xF;
    return (a * 17 << 24) | (r * 17 << 16) | (g * 17 << 8) | (b * 17);
}

uint16 Pack565(uint32 bgra) {
    const uint32 r = (bgra >> 16) & 0xFF;
    const uint32 g = (bgra >> 8) & 0xFF;
    const uint32 b = bgra & 0xFF;
    return static_cast<uint16>(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
}

uint32 ConvertPixel(const CpuSurface& surface, const uint8* pixel, const uint32* palette) {
    if (surface.mBytesPerPixel == 1) {
        return palette[*pixel];
    }
    if (surface.mBytesPerPixel == 2) {
        const uint32 p = *reinterpret_cast<const uint16*>(pixel);
        if (surface.mFormat == SURFACE_4444) {
            return Expand4444(p);
        }
        if (surface.mFormat == SURFACE_BUMP) {
            // Знаковые смещения по u и v ложатся в красный и зелёный каналы со сдвигом на 128
            const uint32 du = (p + 128) & 0xFF;
            const uint32 dv = ((p >> 8) + 128) & 0xFF;
            return 0xFF000000u | (du << 16) | (dv << 8);
        }
        if (surface.mHasColorKey && p == surface.mColorKey) {
            return 0;
        }
        return 0xFF000000u | (surface.mFormat == SURFACE_555 ? Expand555(p) : Expand565(p));
    }
    const uint32 p = *reinterpret_cast<const uint32*>(pixel);
    if (surface.mFormat == SURFACE_ARGB || surface.mFormat == SURFACE_BGRA) {
        return p;
    }
    if (surface.mFormat == SURFACE_BGRX) {
        if (surface.mHasColorKey && Pack565(p) == surface.mColorKey) {
            return 0;
        }
        return p | 0xFF000000u;
    }
    if (surface.mHasColorKey && (p & 0xFFFFFF) == (surface.mColorKey & 0xFFFFFF)) {
        return 0;
    }
    return p | 0xFF000000u;
}

void ConvertPixels(const CpuSurface& surface, uint8* dst, uint32 dstPitch, const uint32* palette) {
    const Rect whole = {0, 0, static_cast<int32>(surface.mWidth), static_cast<int32>(surface.mHeight)};
    ConvertPixels(surface, whole, dst, dstPitch, palette);
}

namespace {

// Строки прямоугольника через convert: формат выбран до цикла, цикл по пикселям
// без ветвлений по формату
template <typename Convert>
void ConvertRows(const CpuSurface& surface, const Rect& rect, uint8* dst, uint32 dstPitch, Convert convert) {
    const uint32 bpp      = surface.mBytesPerPixel;
    const size_t srcPitch = static_cast<size_t>(surface.mWidth) * bpp;
    const int32 width     = rect.right - rect.left;
    for (int32 y = rect.top; y < rect.bottom; ++y) {
        const uint8* src  = surface.mPixels.data() + static_cast<size_t>(y) * srcPitch + static_cast<size_t>(rect.left) * bpp;
        uint32* const row = reinterpret_cast<uint32*>(dst + static_cast<size_t>(y - rect.top) * dstPitch);
        for (int32 x = 0; x < width; ++x) {
            row[x] = convert(src);
            src += bpp;
        }
    }
}

uint32 Read16(const uint8* pixel) {
    return *reinterpret_cast<const uint16*>(pixel);
}

} // namespace

void ConvertPixels(const CpuSurface& surface, const Rect& rect, uint8* dst, uint32 dstPitch, const uint32* palette) {
    if (surface.mBytesPerPixel != 2) {
        ConvertRows(surface, rect, dst, dstPitch, [&](const uint8* pixel) { return ConvertPixel(surface, pixel, palette); });
        return;
    }
    const uint32 key = surface.mColorKey;
    switch (surface.mFormat) {
        case SURFACE_4444:
            ConvertRows(surface, rect, dst, dstPitch, [](const uint8* pixel) { return Expand4444(Read16(pixel)); });
            break;
        case SURFACE_BUMP:
            ConvertRows(surface, rect, dst, dstPitch, [&](const uint8* pixel) { return ConvertPixel(surface, pixel, palette); });
            break;
        case SURFACE_555:
            if (surface.mHasColorKey) {
                ConvertRows(surface, rect, dst, dstPitch, [key](const uint8* pixel) {
                    const uint32 p = Read16(pixel);
                    return p == key ? 0u : 0xFF000000u | Expand555(p);
                });
            } else {
                ConvertRows(surface, rect, dst, dstPitch, [](const uint8* pixel) { return 0xFF000000u | Expand555(Read16(pixel)); });
            }
            break;
        default:
            if (surface.mHasColorKey) {
                ConvertRows(surface, rect, dst, dstPitch, [key](const uint8* pixel) {
                    const uint32 p = Read16(pixel);
                    return p == key ? 0u : 0xFF000000u | Expand565(p);
                });
            } else {
                ConvertRows(surface, rect, dst, dstPitch, [](const uint8* pixel) { return 0xFF000000u | Expand565(Read16(pixel)); });
            }
            break;
    }
}
