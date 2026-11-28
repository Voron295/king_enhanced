#include "game/effects/blasts/WetReflectionEffect.h"

#include "game/effects/AEffects.h"
#include "game/effects/shadows/BlockReflection.h"

WetReflectionEffect::WetReflectionEffect(const Vector3* pos, float vBase, float width, const Vector3* dir, int32 texColumn, BlockContainer* root, const ColPoint* hint)
    : mPos(*pos), mVBase(vBase), mWidth(width), mDir(*dir), mTexColumn(texColumn), mRoot(root) {
    if (hint) {
        mHint    = *hint;
        mHasHint = 1;
    } else {
        mHasHint = 0;
    }
    mKind = kDelayedReflection;
}

void WetReflectionEffect::Queue(const Vector3* pos, float vBase, float width, const Vector3* dir, int32 texColumn, BlockContainer* root, const ColPoint* hint) {
    if (!gTaskDelayEff) {
        return;
    }
    Push(new WetReflectionEffect(pos, vBase, width, dir, texColumn, root, hint));
}

void WetReflectionEffect::Execute() {
    DrawWetRoadLightReflection(&mPos, mVBase, mWidth, &mDir, mTexColumn, mRoot, mHasHint ? &mHint : nullptr);
}
