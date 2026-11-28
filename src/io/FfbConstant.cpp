#include "io/FfbConstant.h"

#include "core/Log.h"
#include "io/FfbEffectInternal.h"
#include "io/FfbEffectList.h"

FfbConstant::FfbConstant(int32 force) {
    if (!DeviceReady()) {
        return;
    }
    WriteLogLine("\nJOYSTICK: cFFBEF_Constant: enumerate (DIEFT_CONSTANT)");
    if (!platform::FfbQueryEffects(platform::FfbEffectFamily::ConstantForce)) {
        WriteLogLine("\nJOYSTICK: cFFBEF_Constant: enumerate (DIEFT_CONSTANT) failed\n");
        return;
    }
    platform::FfbEffectDesc desc = MakeEffectDesc(platform::FfbEffectType::ConstantForce, 1000000, static_cast<uint32>(force));
    desc.mConstantMagnitude      = force;
    mLastValue                   = force;
    const int32 hr               = platform::FfbCreateEffect(desc, &mEffect);
    if (hr < 0) {
        LogCreateEffectFailure("CreateEffect(cFFBEF_Constant) failed - %08Xh\n", hr);
        return;
    }
    gFfbEffectList.PushBack(this);
}

void FfbConstant::SetForce(float force) {
    if (!mEffect) {
        return;
    }
    const int32 magnitude = static_cast<int32>(static_cast<double>(force) * 10000.0f);
    if (AbsValue(mLastValue) * 0.02 < AbsDiff(magnitude, mLastValue)) {
        mLastValue = magnitude;
        platform::FfbSetConstantForce(mEffect, magnitude);
    }
    StartIfStopped();
}
