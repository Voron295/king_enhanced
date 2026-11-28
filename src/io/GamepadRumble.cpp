#include "io/GamepadRumble.h"

#include "core/GameClock.h"
#include "input/InputPoll.h"
#include "platform/Joystick.h"

#include <algorithm>
#include <cmath>

GamepadRumble gGamepadRumble;

namespace {

// Вклад каждого сигнала в моторы: low - тяжёлый низкочастотный, high - лёгкий
// высокочастотный. Сумма по мотору обрезается до 1.
struct MotorMix {
    float mLow;
    float mHigh;
};
// Увод ниже порога - обычное прохождение поворота, вибрирует только занос
constexpr float kSlipThreshold = 0.35f;
constexpr MotorMix kSlipMix {0.5f, 0.15f};
constexpr MotorMix kRoughnessMix {0.15f, 0.3f};
// Амплитуда offRoad 0..0.5 - вклад удваивается
constexpr MotorMix kOffRoadMix {1.2f, 2.0f};
constexpr MotorMix kImpactMix {1.0f, 0.6f};
constexpr float kMasterGain = 1.0f;

// Моторы держатся столько без нового значения: при остановке кадров вибрация
// гаснет сама
constexpr uint32 kHoldMs     = 250;
constexpr double kResendMs   = 100.0;
constexpr float kResendDelta = 0.02f;

} // namespace

bool GamepadRumble::IsAvailable() {
    return gJoyDeviceCaps && gJoyDeviceCaps->mKind == platform::JoyDeviceKind::Gamepad && gJoyDeviceCaps->mHasRumble;
}

void GamepadRumble::Impact(float force, float durationSec) {
    const float strength = std::min(std::fabs(force), 1.0f);
    const double now     = GameTimeMs();
    if (now >= mImpactEndMs || strength > mImpact) {
        mImpact = strength;
    }
    mImpactEndMs = std::max(mImpactEndMs, now + durationSec * 1000.0);
}

void GamepadRumble::SetPaused(bool paused) {
    if (paused == mPaused) {
        return;
    }
    mPaused = paused;
    if (paused && IsAvailable()) {
        Send(0.0f, 0.0f);
    }
}

void GamepadRumble::Update(int32 active) {
    float low  = 0.0f;
    float high = 0.0f;
    if (active && !mPaused) {
        const float slip = std::max(std::fabs(mSlip) - kSlipThreshold, 0.0f) / (1.0f - kSlipThreshold);
        low += slip * kSlipMix.mLow + mRoughness * kRoughnessMix.mLow + mOffRoad * kOffRoadMix.mLow;
        high += slip * kSlipMix.mHigh + mRoughness * kRoughnessMix.mHigh + mOffRoad * kOffRoadMix.mHigh;
        if (GameTimeMs() < mImpactEndMs) {
            low += mImpact * kImpactMix.mLow;
            high += mImpact * kImpactMix.mHigh;
        }
        low  = std::min(low * kMasterGain, 1.0f);
        high = std::min(high * kMasterGain, 1.0f);
    }
    mSlip      = 0.0f;
    mRoughness = 0.0f;
    mOffRoad   = 0.0f;

    if (!IsAvailable()) {
        return;
    }
    const bool silent  = low == 0.0f && high == 0.0f;
    const bool changed = std::fabs(low - mSentLow) > kResendDelta || std::fabs(high - mSentHigh) > kResendDelta || (silent && (mSentLow != 0.0f || mSentHigh != 0.0f));
    if (changed || (!silent && GameTimeMs() - mSentAtMs > kResendMs)) {
        Send(low, high);
    }
}

void GamepadRumble::Send(float low, float high) {
    platform::JoystickRumble(low, high, low == 0.0f && high == 0.0f ? 0 : kHoldMs);
    mSentLow  = low;
    mSentHigh = high;
    mSentAtMs = GameTimeMs();
}
