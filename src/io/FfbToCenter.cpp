#include "io/FfbToCenter.h"

#include "core/Log.h"
#include "io/FfbEffectInternal.h"
#include "io/FfbEffectList.h"

FfbToCenter::FfbToCenter(int32 coefficient) {
    if (!DeviceReady()) {
        return;
    }
    WriteLogLine("\nJOYSTICK: cFFBEF_ToCenter: enumerate (DIEFT_CONDITION)");
    if (!platform::FfbQueryEffects(platform::FfbEffectFamily::Condition)) {
        WriteLogLine("\nJOYSTICK: cFFBEF_ToCenter: enumerate (DIEFT_CONDITION) failed\n");
        return;
    }
    platform::FfbEffectDesc desc         = MakeEffectDesc(platform::FfbEffectType::Spring, 1000000, platform::kFfbNominalMax);
    desc.mCondition.mOffset              = 0;
    desc.mCondition.mPositiveCoefficient = coefficient;
    desc.mCondition.mNegativeCoefficient = coefficient;
    desc.mCondition.mPositiveSaturation  = platform::kFfbNominalMax;
    desc.mCondition.mNegativeSaturation  = platform::kFfbNominalMax;
    desc.mCondition.mDeadBand            = 0;
    mLastValue                           = platform::kFfbNominalMax;
    mLastOffset                          = 0;
    const int32 hr                       = platform::FfbCreateEffect(desc, &mEffect);
    if (hr < 0) {
        LogCreateEffectFailure("CreateEffect(offRoad) failed - %08Xh\n", hr);
        return;
    }
    gFfbEffectList.PushBack(this);
}

void FfbToCenter::SetCentering(float gain, float offset) {
    if (!mEffect) {
        return;
    }
    const int32 offsetValue = static_cast<int32>(static_cast<double>(offset) * 10000.0f);
    const int32 gainValue   = static_cast<int32>(static_cast<double>(gain) * 10000.0f);

    // Порог берётся от последнего значения со знаком (у SetGain/SetForce - по модулю).
    // Заливается только гейн: смещение в устройство не уходит.
    if (static_cast<double>(mLastValue) * 0.05 < AbsDiff(gainValue, mLastValue) || static_cast<double>(mLastOffset) * 0.05 < AbsDiff(offsetValue, mLastOffset)) {
        mLastValue  = gainValue;
        mLastOffset = offsetValue;
        platform::FfbSetGain(mEffect, static_cast<uint32>(gainValue));
    }
    StartIfStopped();
}
