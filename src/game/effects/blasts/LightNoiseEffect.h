#pragma once
#include "core/common.h"
#include "game/effects/blasts/DelayedEffect.h"
#include "math/Vector3.h"

class Vehicle;

// 0x64C248 - пылинки в луче фары
class LightNoiseEffect : public DelayedEffect {
public:
    // 0x4B8500
    static void Queue(Vehicle* owner, const Vector3* pos, const Vector3* dir, int32 lightId, int32 kind);

    // 0x4B85B0 - EmitLightNoise по сохранённым аргументам
    void Execute() override;

private:
    LightNoiseEffect(Vehicle* owner, const Vector3* pos, const Vector3* dir, int32 lightId, int32 kind);

    Vehicle* mOwner;
    Vector3 mPos;
    Vector3 mDir;
    int32 mLightId;
    int32 mLampKind;
};
