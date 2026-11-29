#include "game/effects/blasts/LightGlowEffect.h"

#include "game/effects/AEffects.h"
#include "game/effects/particles/LightGlowParticle.h"

LightGlowEffect::LightGlowEffect(const Vector3* pos, const Vector3* dir, float size, const ColPoint* contact, int32 kind, const PoseInterpolation::Anchor& anchor)
    : mPos(*pos), mDir(*dir), mSize(size), mLampKind(kind), mAnchor(anchor) {
    if (contact) {
        mContactCopy = *contact;
        mContact     = &mContactCopy;
        mHasContact  = 1;
    } else {
        mContact    = nullptr;
        mHasContact = 0;
    }
    mKind = kDelayedGlow;
}

void LightGlowEffect::Queue(const Vector3* pos, const Vector3* dir, float size, const ColPoint* contact, int32 kind, const PoseInterpolation::Anchor& anchor) {
    if (!gTaskDelayEff) {
        return;
    }
    Push(new LightGlowEffect(pos, dir, size, contact, kind, anchor));
}

void LightGlowEffect::Execute() {
    EmitLightGlow(&mPos, &mDir, mSize, mHasContact ? mContact : nullptr, mLampKind, mAnchor);
}
