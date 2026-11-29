#pragma once
#include "core/common.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/PoseInterpolation.h"
#include "game/effects/blasts/DelayedEffect.h"
#include "math/Vector3.h"

class BlockContainer;

// 0x64C240 - блик фары на мокрой дороге
class WetReflectionEffect : public DelayedEffect {
public:
    // 0x4B83A0 - hint копируется в запись целиком
    static void Queue(const Vector3* pos, float vBase, float width, const Vector3* dir, int32 texColumn, BlockContainer* root, const ColPoint* hint, const PoseInterpolation::Anchor& anchor);

    // 0x4B84C0 - DrawWetRoadLightReflection по сохранённым аргументам
    void Execute() override;

private:
    WetReflectionEffect(const Vector3* pos, float vBase, float width, const Vector3* dir, int32 texColumn, BlockContainer* root, const ColPoint* hint, const PoseInterpolation::Anchor& anchor);

    Vector3 mPos;
    float mVBase;
    float mWidth;
    Vector3 mDir;
    int32 mTexColumn;
    BlockContainer* mRoot;
    ColPoint mHint;
    int32 mHasHint;
    PoseInterpolation::Anchor mAnchor;
};
