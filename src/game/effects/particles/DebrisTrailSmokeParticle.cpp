#include "game/effects/particles/DebrisTrailSmokeParticle.h"

#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/particles/NodePool.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "math/EngineAxes.h"

#include <new>

NodePool* gDebrisTrailPool = nullptr; // 0x6F6AA4

DebrisTrailSmokeParticle::DebrisTrailSmokeParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float sizeStart, float sizeEnd, Material** frames, int32 frameCount)
    : SmokeParticle(game, pos, sizeStart, sizeEnd, frames, frameCount, 0.05f, 0.75f, 100) {
    mFlags |= 1;
    mEmitPos  = *pos;
    mVelocity = *velocity;
}

void DebrisTrailSmokeParticle::Update() {
    // NaN-замедление не тормозит
    if (mDrag < 0.0f || mDrag > 0.0f) {
        const float dt     = static_cast<float>(mGame->mGlobalRate);
        const Vector3 step = -mVelocity.Normalized() * mDrag * dt;
        mVelocity += step;
        // Скорость развернулась - звено встаёт
        if (mVelocity.DotD(step) > 0.0) {
            mDrag     = 0.0f;
            mVelocity = gZeroVector;
        }
    }
    const float rate = static_cast<float>(mGame->mGlobalRate);
    if (TaskWeatherAndTime* const weather = gWeatherTask) {
        mPosition += (mVelocity + gWorldFront * weather->mWindStrength * 0.21f) * rate;
    } else {
        mPosition += mVelocity * rate;
    }
    mPos.center = mPosition;
    ScaledParticle::Update();
}

void EmitDebrisTrailSmoke(const Vector3* pos, const Vector3* velocity, float sizeStart, float sizeEnd) {
    if (PoolNode* const node = PoolAlloc(0xB0, gDebrisTrailPool)) {
        new (node) DebrisTrailSmokeParticle(gTheGamePtr, pos, velocity, sizeStart, sizeEnd, gMsmokeMaterials, gMsmokeMaterialsCount);
    }
}
