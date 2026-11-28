#include "game/effects/particles/FlameParticle.h"

#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

NodePool* gFlamePool = nullptr; // 0x6F6AA8

FlameParticle::FlameParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, Material** frames, int32 frameCount, float size, float lifetime)
    : ScaledParticle(game, pos, size, size * 5.0f, frames, frameCount, static_cast<float>(lifetime / static_cast<double>(static_cast<uint32>(frameCount))), lifetime, 100) {
    mFlags |= 1;
    mEmitPos       = *pos;
    mVelocity      = *velocity;
    const float r1 = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    mUvSpin        = static_cast<float>((r1 - VisualRand() * static_cast<double>(kKingRandScale)) * kParticleSpinPi * 2.0);

    mSwirlOffset        = velocity->Cross(gWorldUp);
    const double length = mSwirlOffset.Length();
    // Вертикальная скорость и NaN дают ось X
    if (!(length >= 0.01)) {
        mSwirlOffset = gWorldRight;
    } else {
        mSwirlOffset /= static_cast<float>(length);
    }
    mSwirlOffset *= 0.01f;

    const float r3 = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    mSwirlSpin     = static_cast<float>((VisualRand() * static_cast<double>(kKingRandScale) - r3) * 10.995574f);
    // 0.005f / 32767
    mSwirlGrow = static_cast<float>(VisualRand() * static_cast<double>(1.5259255e-7f));
}

void FlameParticle::Update() {
    if (mTickCounter == 0) {
        ScaledParticle::Update();
        return;
    }
    // NaN-дистанция тормоз не взводит
    if ((mEmitPos - mPosition).Length() > 15.0f) {
        mDrag = 20.0f;
    }
    // NaN-замедление не тормозит
    if (mDrag < 0.0f || mDrag > 0.0f) {
        const float dt     = static_cast<float>(mGame->mGlobalRate);
        const Vector3 step = -mVelocity.Normalized() * mDrag * dt;
        mVelocity += step;
        // Скорость развернулась - язык встаёт
        if (mVelocity.DotD(step) > 0.0) {
            mDrag     = 0.0f;
            mVelocity = gZeroVector;
        }
    }

    const float dt = static_cast<float>(mGame->mGlobalRate);
    Matrix rot     = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, mVelocity, dt * mSwirlSpin);
    rot.OffsetPoint(mSwirlOffset);
    mSwirlOffset *= static_cast<float>(static_cast<double>(dt) * mSwirlGrow + 1.0f);
    mPosition += mSwirlOffset;

    if (TaskWeatherAndTime* const weather = gWeatherTask) {
        mPosition += (mVelocity + gWorldFront * weather->mWindStrength * 0.05f) * dt;
    } else {
        mPosition += mVelocity * dt;
    }
    mPos.center = mPosition;
    ScaledParticle::Update();
    SpinQuadUv(mUvSpin, mUvAngle, mUvRadiusU, mUvRadiusV);
}

int FlameParticle::Render(int renderFlags, Renderer* renderer) {
    double alpha = (1.0f - (static_cast<double>(mLifetime) - mAge) / mLifetime) * 0.3f + 0.2f;
    // NaN остаётся как есть
    if (alpha > 0.8f) {
        alpha = 0.8f;
    }
    EffectMaterialOverride effect;
    effect.mClearFlags = MATERIAL_USE_COL;
    effect.SetTransparency(static_cast<float>(alpha));
    effect.mEmissive = true;
    return RenderParticle(renderFlags, renderer, &effect);
}
