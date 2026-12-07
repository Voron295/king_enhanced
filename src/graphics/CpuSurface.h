#pragma once
#include "core/common.h"
#include "graphics/RenderTypes.h"
#include "graphics/canvas/GpuImage.h"
#include "graphics/rhi/RhiTypes.h"

#include <vector>

// Раскладка пикселя поверхности. 4-байтная поверхность прочих форматов - пиксель кадра BGRX,
// ключевой цвет сравнивается по RGB
enum SurfaceFormat : uint32 {
    SURFACE_565,
    SURFACE_555,
    SURFACE_4444,
    SURFACE_BUMP,
    // 32 бита BGRA, цвет уже умножен на альфу
    SURFACE_ARGB,
    // 32 бита BGRA, альфа не умножена; ключевой цвет не действует
    SURFACE_BGRA,
    // 32 бита BGRX текстуры; ключевой цвет в 565 сравнивается с пикселем, приведённым к 565
    SURFACE_BGRX,
};

// Альфа текселя - своя и не умножена на цвет
inline bool HasStraightAlpha(uint32 format) {
    return format == SURFACE_4444 || format == SURFACE_BGRA;
}

// Поверхность в памяти процесса: спрайт, маска, атлас шрифта или кадр.
// Текстура заводится при первом рисовании и обновляется после записи.
struct CpuSurface : RenderSurface {
    uint32 mWidth {};
    uint32 mHeight {};
    uint32 mBytesPerPixel {};
    uint32 mFormat {SURFACE_565};
    uint32 mColorKey {};
    bool mHasColorKey {};
    bool mMipmapped {};
    // В текстуре вместо цвета - наклон альфы: красный и зелёный каналы держат
    // перепад альфы на тексель по x и y (байт 128 + 8 * разность соседей в
    // шестнадцатых), адрес с повтором
    bool mAlphaSlope {};
    // Текстура читается процессором: в ней копия кадра
    bool mReadback {};
    // Копия кадра ещё не перенесена в пиксели текстуры игры
    bool mFrameCopyUnread {};
    std::vector<uint8> mPixels;
    GpuImage mImage;
};

uint32 Expand565(uint32 p);
uint32 Expand555(uint32 p);
uint32 Expand4444(uint32 p);
uint16 Pack565(uint32 bgra);

// Пиксель поверхности в BGRA; ключевой цвет становится прозрачным
uint32 ConvertPixel(const CpuSurface& surface, const uint8* pixel, const uint32* palette);
void ConvertPixels(const CpuSurface& surface, uint8* dst, uint32 dstPitch, const uint32* palette);
// Прямоугольник rect поверхности в BGRA, строки по dstPitch байт
void ConvertPixels(const CpuSurface& surface, const Rect& rect, uint8* dst, uint32 dstPitch, const uint32* palette);
