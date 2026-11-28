#include "io/FfbEffect.h"

#include "io/Joystick.h"
#include "platform/Joystick.h"

bool FfbEffect::DeviceReady() {
    return platform::JoystickIsSelected() && gJoystickFFBReady;
}

void FfbEffect::StartIfStopped() {
    if (!mStarted) {
        mStarted = 1;
        platform::FfbStart(mEffect, platform::kFfbInfinite);
    }
}

void FfbEffect::Stop() {
    if (mEffect) {
        platform::FfbStop(mEffect);
        mStarted = 0;
    }
}

int32 FfbEffect::GetReport(platform::FfbEffectReport* report) {
    return platform::FfbGetReport(mEffect, report);
}

int32 FfbEffect::GetStatus(uint32* status) {
    return platform::FfbGetStatus(mEffect, status);
}
