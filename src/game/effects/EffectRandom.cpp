#include "EffectRandom.h"

#include "core/KingRand.h"
#include "math/Vector3.h"

// 0x4B86D0 - случайная точка треугольника abc в барицентрических координатах
Vector3 RandomPointInTriangle(const Vector3* a, const Vector3* b, const Vector3* c) {
    float u  = static_cast<float>(static_cast<double>(VisualRand()) * kKingRandScale);
    double v = static_cast<double>(VisualRand()) * kKingRandScale;

    // Отражение только при строгом "больше"; NaN уходит мимо отражения
    if (v + u > 1.0) {
        u = static_cast<float>(1.0 - u);
        v = 1.0 - v;
    }

    // w считается заново из уже отражённого u
    const double w = (1.0 - u) - v;

    return *a * u + *b * static_cast<float>(v) + *c * static_cast<float>(w);
}
