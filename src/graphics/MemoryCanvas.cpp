#include "graphics/MemoryCanvas.h"

#include "graphics/GfxRowBlit.h"
#include "graphics/GfxSurface.h"

#include <cstring>

// Значение пикселя поверхности глубины bpp; false - без палитры не перевести
static bool ToSurfacePixel(SurfaceColor color, GraphicsPalette* palette, uint32 bpp, uint32* pixel) {
    const uint32 value = color.GetValue();
    switch (color.GetKind()) {
        case SurfaceColor::Kind::Index:
            if (bpp == 1) {
                *pixel = value;
                return true;
            }
            if (!palette) {
                return false;
            }
            *pixel = palette->IndexToColor(value);
            return true;
        case SurfaceColor::Kind::Pixel:
            *pixel = value;
            return true;
        case SurfaceColor::Kind::Argb: {
            const uint8 r = (uint8)(value >> 16);
            const uint8 g = (uint8)(value >> 8);
            const uint8 b = (uint8)value;
            if (bpp == 1) {
                if (!palette) {
                    return false;
                }
                *pixel = palette->FindNearestColor(r, g, b);
            } else if (bpp == 2) {
                *pixel = ConvertRGB(r, g, b);
            } else {
                *pixel = value;
            }
            return true;
        }
    }
    return false;
}

// abs(INT_MIN) == INT_MIN
static int32 Abs32(int32 v) {
    const uint32 sign = (uint32)(v >> 31);
    return (int32)(((uint32)v ^ sign) - sign);
}

// Умножение с 32-битным переполнением, затем деление
static int32 MulDiv32(int32 a, int32 b, int32 divisor) {
    return (int32)((uint32)a * (uint32)b) / divisor;
}

// Край отсечения ClipLineEdge
enum : int32 {
    kEdgeLeft   = 0, // x >= bound
    kEdgeTop    = 1, // y >= bound
    kEdgeRight  = 2, // x <= bound
    kEdgeBottom = 3, // y <= bound
};

// 0x5B7A80 - отсечь отрезок по одному краю edge. Возвращает 1, если отрезок целиком снаружи.
// Внутренний конец переезжает в (x1, y1), отсечённый ложится в (x2, y2).
static int32 ClipLineEdge(int32 edge, int32 bound, int* x1, int* y1, int* x2, int* y2) {
    switch (edge) {
        case kEdgeLeft:
        case kEdgeRight: {
            const int32 c = *x1;
            if (edge == kEdgeLeft) {
                if (c >= bound && *x2 >= bound) {
                    return 0;
                }
                if (c < bound && *x2 < bound) {
                    return 1;
                }
            } else {
                if (c <= bound && *x2 <= bound) {
                    return 0;
                }
                if (c > bound && *x2 > bound) {
                    return 1;
                }
            }
            const int32 e = *x2;
            int32 outX;
            int32 outY;
            if (edge == kEdgeLeft ? c < e : c > e) {
                outX = c;
                outY = *y1;
                *x1  = e;
                *y1  = *y2;
            } else {
                outX = e;
                outY = *y2;
            }
            *x2             = bound;
            const int32 inX = *x1;
            if (outX == inX) {
                *y2 = *y1;
                return 0;
            }
            const int32 inY = *y1;
            *y2             = MulDiv32(outY - inY, bound - inX, outX - inX) + inY;
            return 0;
        }
        case kEdgeTop:
        case kEdgeBottom: {
            const int32 c = *y1;
            if (edge == kEdgeTop) {
                if (c >= bound && *y2 >= bound) {
                    return 0;
                }
                if (c < bound && *y2 < bound) {
                    return 1;
                }
            } else {
                if (c <= bound && *y2 <= bound) {
                    return 0;
                }
                if (c > bound && *y2 > bound) {
                    return 1;
                }
            }
            const int32 e = *y2;
            int32 outX;
            int32 outY;
            if (edge == kEdgeTop ? c < e : c > e) {
                outY = c;
                outX = *x1;
                *x1  = *x2;
                *y1  = *y2;
            } else {
                outY = e;
                outX = *x2;
            }
            *y2             = bound;
            const int32 inY = *y1;
            if (outY == inY) {
                *x2 = *x1;
                return 0;
            }
            const int32 inX = *x1;
            *x2             = MulDiv32(bound - inY, outX - inX, outY - inY) + inX;
            return 0;
        }
        default:
            return 1;
    }
}

// 0x5B6F20, программная ветка
void MemoryCanvas::FillRect(GfxSurface* surface, int32 left, int32 top, int32 right, int32 bottom, SurfaceColor color, GraphicsPalette* palette) {
    const uint16 bpp  = surface->mBytesPerPixel;
    uint8* const bits = (uint8*)surface->BufferSlot(surface->mActiveBuffer);
    if (!bits) {
        return;
    }
    uint8* row        = bits + left * bpp + top * surface->mPitch;
    const int32 count = right - left;
    const int32 rows  = bottom - top;
    uint32 pixel      = 0;
    if (!ToSurfacePixel(color, palette, bpp, &pixel)) {
        return;
    }

    if (bpp == 1) {
        for (int32 i = 0; i < rows; ++i) {
            memset(row, (uint8)pixel, count);
            row += surface->mPitch;
        }
    } else if (bpp == 2) {
        for (int32 i = 0; i < rows; ++i) {
            FillRow16(row, pixel, count);
            row += surface->mPitch;
        }
    } else if (bpp == 4) {
        for (int32 i = 0; i < rows; ++i) {
            FillRow32(row, pixel, count);
            row += surface->mPitch;
        }
    }
}

// 0x5B7330, программная ветка: клип по краям поверхности и пошаговая развёртка
void MemoryCanvas::Line(GfxSurface* surface, int x1, int y1, int x2, int y2, SurfaceColor color, GraphicsPalette* palette) {
    uint32 pixel = 0;
    if (!ToSurfacePixel(color, palette, surface->mBytesPerPixel, &pixel)) {
        return;
    }

    if (ClipLineEdge(kEdgeLeft, 0, &x1, &y1, &x2, &y2)) {
        return;
    }
    if (ClipLineEdge(kEdgeTop, 0, &x1, &y1, &x2, &y2)) {
        return;
    }
    if (ClipLineEdge(kEdgeRight, surface->mWidth - 1, &x1, &y1, &x2, &y2)) {
        return;
    }
    if (ClipLineEdge(kEdgeBottom, surface->mHeight - 1, &x1, &y1, &x2, &y2)) {
        return;
    }

    if (x1 > x2) {
        const int tx = x1;
        const int ty = y1;
        x1           = x2;
        y1           = y2;
        x2           = tx;
        y2           = ty;
    }

    const int32 dyAbs = Abs32(y2 - y1);
    const int32 dx    = x2 - x1;
    const int32 bpp   = surface->mBytesPerPixel;
    const int32 pitch = surface->mPitch;

    // шаг A при |errA| < |errB|, иначе шаг B; ошибки стартуют с step и diag
    const int32 diag = dx - dyAbs;
    int32 step;
    int32 stepAX;
    int32 stepAY;
    int32 stepAPtr;
    int32 stepBY;
    int32 stepBPtr;
    if (y2 > y1) {
        stepBY   = 1;
        stepBPtr = pitch + bpp;
        if (dyAbs < dx) {
            step     = -dyAbs;
            stepAX   = 1;
            stepAY   = 0;
            stepAPtr = bpp;
        } else {
            step     = dx;
            stepAX   = 0;
            stepAY   = 1;
            stepAPtr = pitch;
        }
    } else {
        stepBY   = -1;
        stepBPtr = bpp - pitch;
        if (dyAbs < dx) {
            step     = -dyAbs;
            stepAX   = 1;
            stepAY   = 0;
            stepAPtr = bpp;
        } else {
            step     = dx;
            stepAX   = 0;
            stepAY   = -1;
            stepAPtr = -pitch;
        }
    }

    // Буфер на null не проверяется
    uint8* dst = (uint8*)surface->BufferSlot(surface->mActiveBuffer) + pitch * y1 + bpp * x1;
    int32 x    = x1;
    int32 y    = y1;
    int32 errA = step;
    int32 errB = diag;
    while (x <= x2) {
        if (Abs32(y - y1) > dyAbs) {
            return;
        }
        if (bpp == 1) {
            *dst = (uint8)pixel;
        } else if (bpp == 2) {
            *(uint16*)dst = (uint16)pixel;
        } else if (bpp == 4) {
            *(uint32*)dst = pixel;
        }
        if (Abs32(errA) < Abs32(errB)) {
            errB += step;
            x += stepAX;
            errA += step;
            y += stepAY;
            dst += stepAPtr;
        } else {
            errB += diag;
            errA += diag;
            x += 1;
            y += stepBY;
            dst += stepBPtr;
        }
    }
}
