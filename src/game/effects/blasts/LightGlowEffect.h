#pragma once
#include "core/common.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/PoseInterpolation.h"
#include "game/effects/blasts/DelayedEffect.h"
#include "math/Vector3.h"

// 0x64C24C - ореол фары
class LightGlowEffect : public DelayedEffect {
public:
    // 0x4B85D0
    static void Queue(const Vector3* pos, const Vector3* dir, float size, const ColPoint* contact, int32 kind, const PoseInterpolation::Anchor& anchor, int32 lamp);

    // 0x4B86A0 - EmitLightGlow по сохранённым аргументам
    void Execute() override;

private:
    LightGlowEffect(const Vector3* pos, const Vector3* dir, float size, const ColPoint* contact, int32 kind, const PoseInterpolation::Anchor& anchor, int32 lamp);

    Vector3 mPos;
    Vector3 mDir;
    float mSize;
    const ColPoint* mContact;
    int32 mHasContact;
    int32 mLampKind;
    int32 mLamp; // огонь машины, ореол которого эта запись заменяет
    PoseInterpolation::Anchor mAnchor;
    ColPoint mContactCopy;
};
