#include "game/effects/blasts/LightNoiseEffect.h"

#include "game/effects/AEffects.h"
#include "game/effects/particles/LightNoiseParticle.h"

LightNoiseEffect::LightNoiseEffect(Vehicle* owner, const Vector3* pos, const Vector3* dir, int32 lightId, int32 kind, const PoseInterpolation::Anchor& anchor)
    : mOwner(owner), mPos(*pos), mDir(*dir), mLightId(lightId), mLampKind(kind), mAnchor(anchor) {
    mKind = kDelayedNoise;
}

void LightNoiseEffect::Queue(Vehicle* owner, const Vector3* pos, const Vector3* dir, int32 lightId, int32 kind, const PoseInterpolation::Anchor& anchor) {
    if (!gTaskDelayEff) {
        return;
    }
    Push(new LightNoiseEffect(owner, pos, dir, lightId, kind, anchor));
}

void LightNoiseEffect::Execute() {
    EmitLightNoise(mOwner, &mPos, &mDir, mLightId, mLampKind, mAnchor);
}
