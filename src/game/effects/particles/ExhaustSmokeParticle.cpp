#include "game/effects/particles/ExhaustSmokeParticle.h"

#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/particles/NodePool.h"
#include "math/EngineAxes.h"

#include <new>

NodePool* gExhaustSmokePool = nullptr; // 0x6F6AAC

ExhaustSmokeParticle::ExhaustSmokeParticle(TheGame* game, const Vector3* pos, const Vector3* dir, float scale, Material** frames, int32 frameCount)
    : SmokeParticle(game, pos, scale * 0.5f, scale * 4.0f, frames, frameCount, static_cast<float>(0.75f / static_cast<double>(static_cast<uint32>(frameCount))), 0.75f, 100) {
    mFlags |= 1;
    mEmitPos  = *pos;
    mVelocity = *dir;
}

void ExhaustSmokeParticle::Update() {
    // NaN-замедление не тормозит
    if (mDrag < 0.0f || mDrag > 0.0f) {
        const float dt     = static_cast<float>(mGame->mGlobalRate);
        const Vector3 step = -mVelocity.Normalized() * mDrag * dt;
        mVelocity += step;
        // Скорость развернулась - клуб встаёт
        if (mVelocity.Dot(step) > 0.0f) {
            mDrag     = 0.0f;
            mVelocity = gZeroVector;
        }
    }
    // NaN считается нулём
    if (!(mVelocity.x < 0.0f || mVelocity.x > 0.0f) && !(mVelocity.y < 0.0f || mVelocity.y > 0.0f)) {
        mVelocity.z = 0.5f;
    }
    mPosition += mVelocity * static_cast<float>(mGame->mGlobalRate);
    mPos.center = mPosition;
    ScaledParticle::Update();
}

void EmitExhaustSmoke(Vector3* pos, Vector3* dir, int32 unused1, int32 unused2) {
    (void)unused1;
    (void)unused2;
    if (PoolNode* const node = PoolAlloc(0xB0, gExhaustSmokePool)) {
        new (node) ExhaustSmokeParticle(gTheGamePtr, pos, dir, 1.0f, gMsmokeMaterials, gMsmokeMaterialsCount);
    }
}
