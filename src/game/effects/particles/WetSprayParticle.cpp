#include "game/effects/particles/WetSprayParticle.h"

#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectColor.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/GfxSurface.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"

#include <stddef.h>

WetSprayParticle::WetSprayParticle(TheGame* game, const Vector3* pos, float sizeStart, float sizeEnd, Material** frames, int32 frameCount, float frameDuration, float lifetime)
    : ScaledParticle(game, pos, sizeStart, sizeEnd, frames, frameCount, frameDuration, lifetime, 100) {

    mFlags |= 1;
    mEmitPos = *pos;
}

void WetSprayParticle::Update() {
    if (mTickCounter == 0) {
        ScaledParticle::Update();
        return;
    }
    // Ноль и NaN - без торможения
    if (mDrag < 0.0f || mDrag > 0.0f) {
        const float dt     = static_cast<float>(mGame->mGlobalRate);
        const Vector3 step = -mVelocity.Normalized() * mDrag * dt;
        mVelocity += step;
        // Скорость развернулась - брызги встают
        if (mVelocity.DotD(step) > 0.0) {
            mDrag     = 0.0f;
            mVelocity = gZeroVector;
        }
    }
    mPosition += mVelocity * static_cast<float>(mGame->mGlobalRate);
    mPos.center = mPosition;
    ScaledParticle::Update();
    SpinQuadUv(mUvSpin, mUvAngle, mUvRadiusU, mUvRadiusV);
}

void WetSprayParticle::GetWaterHsl(float& hue, float& lightness, float& saturation) {
    const RGB& src = gTheGamePtr->pGraphicsData->GetPalette()->mColors[8];
    const float r  = src.r * (1.0f / 255.0f);
    const float g  = src.g * (1.0f / 255.0f);
    const float b  = src.b * (1.0f / 255.0f);
    RgbToHsl(r, g, b, &hue, &lightness, &saturation);
    saturation *= 0.5f;
    lightness += 0.375f;
    // NaN уходит в 0
    if (lightness > 1.0f) {
        lightness = 1.0f;
    } else if (!(lightness >= 0.0f)) {
        lightness = 0.0f;
    }
}

RGB WetSprayParticle::HslToPaletteRgb(float hue, float lightness, float saturation) {
    float r, g, b;
    HslToRgb(hue, lightness, saturation, &r, &g, &b);
    RGB c;
    c.r = static_cast<uint8>(static_cast<int32>(static_cast<double>(r) * 255.0f));
    c.g = static_cast<uint8>(static_cast<int32>(static_cast<double>(g) * 255.0f));
    c.b = static_cast<uint8>(static_cast<int32>(static_cast<double>(b) * 255.0f));
    return c;
}

int WetSprayParticle::RenderWater(int renderFlags, Renderer* renderer, float transparency) {
    float hue, lightness, saturation;
    GetWaterHsl(hue, lightness, saturation);

    EffectMaterialOverride effect;
    effect.mSetFlags = MATERIAL_USE_COL;
    effect.SetTransparency(transparency);
    effect.SetColor(HslToPaletteRgb(hue, lightness, saturation));
    return RenderParticle(renderFlags, renderer, &effect);
}
