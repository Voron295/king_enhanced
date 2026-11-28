#pragma once
#include "core/common.h"

// Цвет 2D-рисования на GfxSurface: индекс палитры, значение пикселя или ARGB.
// Рисователь переводит его в то, что нужно ветке: программная пишет значение
// пикселя поверхности, аппаратная - ARGB
class SurfaceColor {
public:
    enum class Kind : uint8 {
        Index,
        Pixel,
        Argb,
    };

    // Индекс палитры корневой поверхности
    static constexpr SurfaceColor Index(uint8 index) { return SurfaceColor(Kind::Index, index); }
    // Значение пикселя в формате кадра: 8 бит - индекс, 16 бит - 565 или 555 по
    // режиму, 32 бита - BGRX
    static constexpr SurfaceColor Pixel(uint32 pixel) { return SurfaceColor(Kind::Pixel, pixel); }
    static constexpr SurfaceColor Argb(uint32 argb) { return SurfaceColor(Kind::Argb, argb); }

    constexpr Kind GetKind() const { return mKind; }
    constexpr uint32 GetValue() const { return mValue; }

private:
    constexpr SurfaceColor(Kind kind, uint32 value)
        : mKind(kind), mValue(value) {}

    Kind mKind;
    uint32 mValue;
};
