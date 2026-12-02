#pragma once

#include <algorithm>

// Плавный переход 0..1 между edge0 и edge1 (smoothstep шейдера); при равных краях - ступенька
inline float SmoothStep(float edge0, float edge1, float x) {
    if (edge0 == edge1) {
        return x < edge0 ? 0.0f : 1.0f;
    }
    const float t = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}
