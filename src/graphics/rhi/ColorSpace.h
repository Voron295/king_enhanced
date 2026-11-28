#pragma once

#include <cmath>

namespace rhi {

// Цвет данных (в гамме) в линейный: выше 1 - та же кривая, меньше нуля -
// зеркально (отрицательный свет D3D7 затемняет)
inline float SrgbToLinear(float value) {
    const float size   = std::fabs(value);
    const float linear = size <= 0.04045f ? size / 12.92f : std::pow((size + 0.055f) / 1.055f, 2.4f);
    return value < 0.0f ? -linear : linear;
}

inline float LinearToSrgb(float value) {
    return value <= 0.0031308f ? value * 12.92f : 1.055f * std::pow(value, 1.0f / 2.4f) - 0.055f;
}

} // namespace rhi
