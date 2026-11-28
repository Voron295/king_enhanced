#include "io/FfbOffRoad.h"

#include "core/Log.h"
#include "io/FfbEffectInternal.h"
#include "io/FfbEffectList.h"

FfbOffRoad::FfbOffRoad() {
    if (!DeviceReady()) {
        return;
    }
    WriteLogLine("\nJOYSTICK: cFFBEF_offRoad: enumerate (DIEFT_PERIODIC)");
    if (!platform::FfbQueryEffects(platform::FfbEffectFamily::Periodic)) {
        WriteLogLine("\nJOYSTICK: cFFBEF_offRoad: enumerate (DIEFT_PERIODIC) failed\n");
        return;
    }
    platform::FfbEffectDesc desc = MakeEffectDesc(platform::FfbEffectType::Sine, 1000000, platform::kFfbNominalMax);
    desc.mPeriodic.mMagnitude    = 2000;
    desc.mPeriodic.mOffset       = 0;
    desc.mPeriodic.mPhase        = 0;
    desc.mPeriodic.mPeriodUs     = 1000000;
    const int32 hr               = platform::FfbCreateEffect(desc, &mEffect);
    if (hr < 0) {
        LogCreateEffectFailure("\nCreateEffect(offRoad) failed - %08Xh\n", hr);
        return;
    }
    gFfbEffectList.PushBack(this);
    mLastValue  = static_cast<int32>(desc.mGain);
    mLastPeriod = static_cast<int32>(desc.mPeriodic.mPeriodUs);
}

void FfbOffRoad::SetVibration(float magnitude, float offset, float frequency) {
    if (!mEffect) {
        return;
    }
    platform::FfbPeriodic periodic {};
    periodic.mMagnitude = static_cast<int32>(static_cast<double>(magnitude) * 5000.0f);
    periodic.mOffset    = static_cast<int32>(static_cast<double>(offset) * 5000.0f);
    periodic.mPhase     = 0;
    periodic.mPeriodUs  = static_cast<int32>(1000000.0f / static_cast<double>(frequency));

    const uint32 period = periodic.mPeriodUs;
    const uint32 larger = static_cast<uint32>(mLastPeriod) > period ? static_cast<uint32>(mLastPeriod) : period;
    // Перезаливка только при упорядоченном >
    if (static_cast<double>(AbsDiff(mLastPeriod, static_cast<int32>(period))) > static_cast<double>(larger) * 0.1) {
        mLastPeriod = static_cast<int32>(period);
        platform::FfbSetPeriodic(mEffect, periodic);
    }
    StartIfStopped();
}
