#include "io/FfbResistOnMove.h"

#include "core/Log.h"
#include "io/FfbEffectInternal.h"
#include "io/FfbEffectList.h"

FfbResistOnMove::FfbResistOnMove() {
    if (!DeviceReady()) {
        return;
    }
    WriteLogLine("\nJOYSTICK: cFFBEF_ResistOnMove: enumerate (DIEFT_CONDITION) ");
    if (!platform::FfbQueryEffects(platform::FfbEffectFamily::Condition)) {
        WriteLogLine("\nJOYSTICK: cFFBEF_ResistOnMove: enumerate (DIEFT_CONDITION) failed\n");
        return;
    }
    platform::FfbEffectDesc desc         = MakeEffectDesc(platform::FfbEffectType::Damper, 1000000, platform::kFfbNominalMax);
    desc.mCondition.mOffset              = 0;
    desc.mCondition.mPositiveCoefficient = 5000;
    desc.mCondition.mNegativeCoefficient = 5000;
    desc.mCondition.mPositiveSaturation  = platform::kFfbNominalMax;
    desc.mCondition.mNegativeSaturation  = platform::kFfbNominalMax;
    desc.mCondition.mDeadBand            = 500;
    mLastValue                           = platform::kFfbNominalMax;
    const int32 hr                       = platform::FfbCreateEffect(desc, &mEffect);
    if (hr < 0) {
        LogCreateEffectFailure("CreateEffect(GUID_Damper) failed - %08Xh\n", hr);
        return;
    }
    gFfbEffectList.PushBack(this);
}

void FfbResistOnMove::SetGain(float gain) {
    if (!mEffect) {
        return;
    }
    const int32 gainValue = static_cast<int32>(static_cast<double>(gain) * 10000.0f);
    if (AbsValue(mLastValue) * 0.05 < AbsDiff(gainValue, mLastValue)) {
        mLastValue = gainValue;
        platform::FfbSetGain(mEffect, static_cast<uint32>(gainValue));
    }
    StartIfStopped();
}
