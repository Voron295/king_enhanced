#include "game/effects/blasts/LightNoiseEffect.h"

#include "game/effects/AEffects.h"
#include "game/effects/particles/LightNoiseParticle.h"

LightNoiseEffect::LightNoiseEffect(Vehicle* owner, const Vector3* pos, const Vector3* dir, int32 lightId, int32 kind)
    : mOwner(owner), mPos(*pos), mDir(*dir), mLightId(lightId), mLampKind(kind) {
    mKind = kDelayedNoise;
}

void LightNoiseEffect::Queue(Vehicle* owner, const Vector3* pos, const Vector3* dir, int32 lightId, int32 kind) {
    if (!gTaskDelayEff) {
        return;
    }
    Push(new LightNoiseEffect(owner, pos, dir, lightId, kind));
}

void LightNoiseEffect::Execute() {
    EmitLightNoise(mOwner, &mPos, &mDir, mLightId, mLampKind);
}
