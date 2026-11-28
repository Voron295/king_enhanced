#include "game/vehicle/copter/CopterPilot.h"

#include "core/GameClock.h"
#include "math/EngineAxes.h"

// 0x561320
void CopterPilot::Reset() {
    mLiftKeyPlus   = 0;
    mLiftKeyMinus  = 0;
    mTurnKeyMinus  = 0;
    mTurnKeyPlus   = 0;
    mSpeedKeyMinus = 0;
    mSpeedKeyPlus  = 0;
    mLiftDir       = 0;
    mSpeedDir      = 0;
    mTurnDir       = 0;
    mPrevLiftDir   = 0;
    mPrevSpeedDir  = 0;
    mPrevTurnDir   = 0;
    mLiftDirTime   = 0.0f;
    mSpeedDirTime  = 0.0f;
    mTurnDirTime   = 0.0f;
    mLift          = 0.0f;
    mSpeed         = 0.0f;
    mTurn          = 0.0f;
    mContactLatch  = 0;
}

// 0x561360
void CopterPilot::UpdateControls() {
    constexpr float kRampRate = 5.0f / 3.0f;

    const float dt   = static_cast<float>(GetClampedFrameDt());
    const double now = GetGameTickCount();

    // Нажатые вместе "клавиши" оси гасят друг друга; плюс главнее минуса.
    auto axisDir = [](int32& plus, int32& minus) {
        if (minus == plus) {
            plus  = 0;
            minus = 0;
        }
        if (plus != 0) {
            return 1;
        }
        return minus != 0 ? -1 : 0;
    };
    // Кламп только упорядоченного > 1
    auto ramp = [&](float dirTime) {
        const double value = ((now - dirTime) + dt * 3.0) * kRampRate;
        return value > 1.0 ? 1.0 : value;
    };

    if (mLiftEnabled != 0) {
        const int32 dir = axisDir(mLiftKeyPlus, mLiftKeyMinus);
        mLiftDir        = dir;
        if (dir != mPrevLiftDir) {
            mLiftDirTime = static_cast<float>(now);
        }
        const double value = ramp(mLiftDirTime);
        mPrevLiftDir       = dir;
        mLift              = static_cast<float>(value * dir);
    }
    if (mSpeedEnabled != 0) {
        const int32 dir = axisDir(mSpeedKeyPlus, mSpeedKeyMinus);
        mSpeedDir       = dir;
        if (dir != mPrevSpeedDir) {
            mSpeedDirTime = static_cast<float>(now);
        }
        const double value = ramp(mSpeedDirTime);
        mPrevSpeedDir      = dir;
        mSpeed             = static_cast<float>(value * dir);
    }
    if (mTurnEnabled != 0) {
        const int32 dir = axisDir(mTurnKeyPlus, mTurnKeyMinus);
        mTurnDir        = dir;
        if (dir != mPrevTurnDir) {
            mTurnDirTime = static_cast<float>(now);
        }
        mPrevTurnDir = dir;
        mTurn        = static_cast<float>(dir);
    }
}
