#pragma once
#include "core/common.h"

#include <cmath>

// 0x4E7929 - корни a*t^2 + b*t + c = 0; возврат - их число.
// Дискриминант и корни считаются в double и роняются во float один раз.
inline int32 SolveQuadratic(float a, float b, float c, float* rootA, float* rootB) {
    const float disc = static_cast<float>(static_cast<double>(b) * b - 4.0 * a * c);
    // NaN-дискриминант - корней нет
    if (!(disc >= 0.0f)) {
        *rootB = 0.0f;
        *rootA = 0.0f;
        return 0;
    }
    if (disc == 0.0f) {
        *rootA = static_cast<float>(-static_cast<double>(b) / (2.0 * a));
        *rootB = *rootA;
        return 1;
    }
    const float root = static_cast<float>(std::sqrt(static_cast<double>(disc)));
    *rootA           = static_cast<float>((static_cast<double>(root) - b) / (2.0 * a));
    *rootB           = static_cast<float>((-static_cast<double>(b) - root) / (2.0 * a));
    return 2;
}
