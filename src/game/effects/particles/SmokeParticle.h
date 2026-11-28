#pragma once
#include "game/effects/particles/ScaledParticle.h"

// Квадратная частица дыма и пара: выхлоп, пар у колёс, дым пожара
class SmokeParticle : public ScaledParticle {
public:
    using ScaledParticle::ScaledParticle;

    // 0x59C3B0 - ScaledParticle::Render без MATERIAL_USE_COL
    int Render(int renderFlags, Renderer* renderer) override;
};
