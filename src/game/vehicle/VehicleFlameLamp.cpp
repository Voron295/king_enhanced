#include "game/vehicle/VehicleFlameLamp.h"

#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockLamp.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/vehicle/VehicleGlobals.h"

VehicleFlameLamp::VehicleFlameLamp(const Vector3& pos, float intensity) {
    mFlickerTime = static_cast<float>(gViewProvider->mTimePassed);
    mIntensity   = intensity;
    mLamp        = new BlockLamp("_FlameLamp");

    mLamp->mEmitsLight          = 1;
    mLamp->mHidden              = 1;
    mLamp->mLight.mType         = LightData::kTypePoint;
    mLamp->mLight.mColorR       = 1.0f;
    mLamp->mLight.mColorG       = 0.941175997f;
    mLamp->mLight.mColorB       = 0.745097995f;
    mLamp->mLight.mAttenuation0 = 1.0f;
    mLamp->mLight.mAttenuation1 = 0.0f;
    mLamp->mLight.mAttenuation2 = 0.08f;
    if (gViewProvider->mBackgroundObject) {
        gViewProvider->mBackgroundObject->AddBlock(0, mLamp);
    }
    SetPosition(pos);
    Flicker(intensity);
}

VehicleFlameLamp::~VehicleFlameLamp() {
    BlockLamp::Retire(mLamp);
}

void VehicleFlameLamp::SetPosition(const Vector3& pos) {
    mLamp->mLight.mPosition = pos;
}

void VehicleFlameLamp::Flicker(float intensity) {
    const double now = gViewProvider->mTimePassed;
    // NaN-интервал тоже сменяет кадр
    if (!(0.1f >= now - mFlickerTime)) {
        mFlickerTime = static_cast<float>(now);
        if (++mFlickerFrame >= 32) {
            mFlickerFrame = 0;
        }
    }
    // NaN - яркость по умолчанию
    mLamp->mLight.mIntensity = !(intensity >= 0.0f) ? mIntensity : intensity;
    mLamp->mLight.mColorR    = gFireLightColorR[mFlickerFrame];
    mLamp->mLight.mColorG    = gFireLightColorG[mFlickerFrame];
    mLamp->mLight.mColorB    = gFireLightColorB[mFlickerFrame];
}

void VehicleFlameLamp::Update(const Vector3& pos, float intensity) {
    SetPosition(pos);
    Flicker(intensity);
}
