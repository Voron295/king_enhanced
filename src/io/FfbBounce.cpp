#include "io/FfbBounce.h"

#include "core/Log.h"
#include "io/FfbEffectInternal.h"
#include "io/FfbEffectList.h"

#include <cstdio>

FfbBounce::FfbBounce(int32 force) {
    if (!DeviceReady()) {
        return;
    }
    WriteLogLine("\nJOYSTICK: cFFBEF_bounce: enumerate (DIEFT_CONSTANT)");
    if (!platform::FfbQueryEffects(platform::FfbEffectFamily::ConstantForce)) {
        WriteLogLine("\nJOYSTICK: cFFBEF_bounce: enumerate (DIEFT_CONSTANT) failed\n");
        return;
    }
    // Создаётся периодический Square, хотя запрашивались постоянные силы;
    // текст ошибки общий с cFFBEF_Constant.
    platform::FfbEffectDesc desc = MakeEffectDesc(platform::FfbEffectType::Square, 100000, static_cast<uint32>(force));
    desc.mPeriodic.mMagnitude    = static_cast<uint32>(force);
    desc.mPeriodic.mOffset       = 0;
    desc.mPeriodic.mPhase        = 0;
    desc.mPeriodic.mPeriodUs     = 1000000;
    mLastValue                   = force;
    const int32 hr               = platform::FfbCreateEffect(desc, &mEffect);
    if (hr < 0) {
        LogCreateEffectFailure("CreateEffect(cFFBEF_Constant) failed - %08Xh\n", hr);
        return;
    }
    gFfbEffectList.PushBack(this);
}

void FfbBounce::Play(float force, float duration) {
    if (!mEffect) {
        return;
    }
    platform::FfbStop(mEffect);
    platform::FfbPeriodic periodic;
    periodic.mPeriodUs  = static_cast<int32>(static_cast<double>(duration) * 1000000.0f);
    periodic.mPhase     = 0;
    periodic.mOffset    = 0;
    periodic.mMagnitude = static_cast<int32>(static_cast<double>(force) * 10000.0f);

    // mStarted не трогается: толчок разовый
    const int32 hr = platform::FfbSetPeriodic(mEffect, periodic);
    if (hr < 0) {
        char buf[200];
        std::sprintf(buf,
            "\nJOYSTICK:cFFBEF_bounce::play setParameters hRes=0x%08X dwMagnitude=%d dwPeriod=%d",
            hr,
            periodic.mMagnitude,
            periodic.mPeriodUs);
        WriteLogLine(buf);
    }
    platform::FfbStart(mEffect, 1);
}
