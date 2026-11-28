#include "game/effects/particles/ScaledParticle.h"

#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"

#include <cmath>

namespace {

// Фазы вершин квада
const float kQuadUvPhases[4] = {kParticleSpinPi * 1.25f, kParticleSpinPi * 1.75f, kParticleSpinPi * 0.25f, kParticleSpinPi * 0.75f};

} // namespace

// 0x59AB40
ScaledParticle::ScaledParticle(TheGame* game, const Vector3* position, float widthStart, float widthEnd, float heightStart, float heightEnd, Material** frames, int32 frameCount, float frameDuration, float lifetime, int32 unused)
    : AnimParticleNode(game, gThatSortNodeAlias, *position, widthStart, heightStart, frames, frameCount, frameDuration, lifetime) {
    (void)unused; // одиннадцатый аргумент не используется

    mWidthStart  = widthStart;
    mHeightEnd   = heightEnd;
    mWidthEnd    = widthEnd;
    mHeightStart = heightStart;
}

ScaledParticle::ScaledParticle(TheGame* game, const Vector3* position, float sizeStart, float sizeEnd, Material** frames, int32 frameCount, float frameDuration, float lifetime, int32 unused)
    : AnimParticleNode(game, gThatSortNodeAlias, *position, sizeStart, sizeStart, frames, frameCount, frameDuration, lifetime) {
    (void)unused;
    mHeightStart = sizeStart;
    mHeightEnd   = sizeEnd;
    mWidthStart  = sizeStart;
    mWidthEnd    = sizeEnd;
}

void ScaledParticle::Update() {
    double t = (static_cast<double>(mLifetime) - mAge) / mLifetime;
    // Отрицательная и NaN-доля - 0
    if (!(t >= 0.0)) {
        t = 0.0;
    } else if (t > 1.0) {
        t = 1.0;
    }
    const double u           = 1.0 - t;
    const double width       = mWidthEnd * u + mWidthStart * t;
    const double height      = mHeightEnd * u + mHeightStart * t;
    mElements[0].mPointsX[0] = static_cast<float>(width * -0.5);
    mElements[0].mPointsX[1] = static_cast<float>(width * 0.5);
    mElements[0].mPointsX[2] = static_cast<float>(width * 0.5);
    mElements[0].mPointsX[3] = static_cast<float>(width * -0.5);
    mElements[0].mPointsY[0] = static_cast<float>(height * -0.5);
    mElements[0].mPointsY[1] = static_cast<float>(height * -0.5);
    mElements[0].mPointsY[2] = static_cast<float>(height * 0.5);
    mElements[0].mPointsY[3] = static_cast<float>(height * 0.5);
    AnimParticleNode::Update();
}

// 0x59ABD0 - прозрачность 0.8 * (1 - (life - age) / life), кламп сверху 0.8;
// NaN остаётся как есть. MATERIAL_IS_TRANSPARENT не ставится: у dust-материалов он из .res
int ScaledParticle::Render(int renderFlags, Renderer* renderer) {
    return RenderScaled(renderFlags, renderer, EffectMaterialOverride {});
}

int ScaledParticle::RenderScaled(int renderFlags, Renderer* renderer, const EffectMaterialOverride& base) {
    double alpha =
        (1.0f - (static_cast<double>(mLifetime) - mAge) / mLifetime) * 0.8f;
    if (alpha > 0.8f) {
        alpha = 0.8f;
    }

    EffectMaterialOverride effect = base;
    effect.SetTransparency(static_cast<float>(alpha));
    return RenderParticle(renderFlags, renderer, &effect);
}

void ScaledParticle::SpinQuadUv(float spin, float& angle, float radiusU, float radiusV) {
    double t = (static_cast<double>(mLifetime) - mAge) / mLifetime;
    // Отрицательная и NaN-доля - 0
    if (!(t >= 0.0)) {
        t = 0.0;
    } else if (t > 1.0) {
        t = 1.0;
    }
    angle = static_cast<float>(spin * t * t * mGame->mGlobalRate + angle);
    RotateQuadUv(angle, radiusU, radiusV);
}

void ScaledParticle::RotateQuadUv(float angle, float radiusU, float radiusV) {
    BlockGlowElement& quad = mElements[0];
    for (int32 i = 0; i < 4; ++i) {
        quad.mRingU[i] = static_cast<float>(std::cos(static_cast<double>(angle) + kQuadUvPhases[i]) * radiusU + 0.5f);
        quad.mRingV[i] = static_cast<float>(std::sin(static_cast<double>(angle) + kQuadUvPhases[i]) * radiusV + 0.5f);
    }
}
