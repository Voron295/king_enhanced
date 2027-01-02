#include "io/GamepadRumble.h"

#include "core/GameClock.h"
#include "input/FeedbackSettings.h"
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
// Увод руля ниже порога - обычная езда, вибрируют только занос и сильные кочки
constexpr float kSteerThreshold = 0.35f;
constexpr MotorMix kSteerMix {0.5f, 0.15f};
// Амплитуда offRoad 0..0.5 - вклад удваивается
constexpr MotorMix kOffRoadMix {1.2f, 2.0f};
constexpr MotorMix kImpactMix {1.0f, 0.6f};

// Моторы держатся столько без нового значения: при остановке кадров вибрация
// гаснет сама
constexpr uint32 kHoldMs     = 250;
constexpr double kResendMs   = 100.0;
constexpr float kResendDelta = 0.02f;

float AboveSteerThreshold(float force) {
    return std::max(std::fabs(force) - kSteerThreshold, 0.0f) / (1.0f - kSteerThreshold);
}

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
        const float slipGain = static_cast<float>(gFeedbackSettings.slip);
        const float roadGain = static_cast<float>(gFeedbackSettings.road);
        const float strength = static_cast<float>(gFeedbackSettings.strength);
        const float steer    = AboveSteerThreshold(mSlip) * slipGain + AboveSteerThreshold(mBump) * roadGain;
        const float offRoad  = mOffRoad * roadGain;
        low += steer * kSteerMix.mLow + offRoad * kOffRoadMix.mLow;
        high += steer * kSteerMix.mHigh + offRoad * kOffRoadMix.mHigh;
        if (GameTimeMs() < mImpactEndMs) {
            const float impact = mImpact * static_cast<float>(gFeedbackSettings.impacts);
            low += impact * kImpactMix.mLow;
            high += impact * kImpactMix.mHigh;
        }
        low  = std::min(low, 1.0f) * strength;
        high = std::min(high, 1.0f) * strength;
    }
    mSlip    = 0.0f;
    mBump    = 0.0f;
    mOffRoad = 0.0f;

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
