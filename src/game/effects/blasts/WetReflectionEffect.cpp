#include "game/effects/blasts/WetReflectionEffect.h"

#include "game/effects/AEffects.h"
#include "game/effects/shadows/BlockReflection.h"

WetReflectionEffect::WetReflectionEffect(const Vector3* pos, float vBase, float width, const Vector3* dir, int32 texColumn, BlockContainer* root, const ColPoint* hint, const PoseInterpolation::Anchor& anchor)
    : mPos(*pos), mVBase(vBase), mWidth(width), mDir(*dir), mTexColumn(texColumn), mRoot(root), mAnchor(anchor) {
    if (hint) {
        mHint    = *hint;
        mHasHint = 1;
    } else {
        mHasHint = 0;
    }
    mKind = kDelayedReflection;
}

void WetReflectionEffect::Queue(const Vector3* pos, float vBase, float width, const Vector3* dir, int32 texColumn, BlockContainer* root, const ColPoint* hint, const PoseInterpolation::Anchor& anchor) {
    if (!gTaskDelayEff) {
        return;
    }
    Push(new WetReflectionEffect(pos, vBase, width, dir, texColumn, root, hint, anchor));
}

void WetReflectionEffect::Execute() {
    DrawWetRoadLightReflection(&mPos, mVBase, mWidth, &mDir, mTexColumn, mRoot, mHasHint ? &mHint : nullptr, mAnchor);
}
