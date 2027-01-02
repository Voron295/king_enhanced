#include "io/AdaptiveTriggers.h"

#include "core/GameClock.h"
#include "input/FeedbackSettings.h"
#include "input/GamepadLayout.h"
#include "input/InputCodes.h"
#include "input/InputManager.h"
#include "input/TriggerSettings.h"

#include <algorithm>
#include <cmath>

AdaptiveTriggers gAdaptiveTriggers;

namespace {

using platform::TriggerEffect;

constexpr double kDriveHoldMs = 250.0;
// ABS отпускает и снова держит колёса через кадр: дрожь не должна рваться
constexpr double kAbsHoldMs = 100.0;

// Оси педалей в InputDeviceRecord::mAxisBind
constexpr int32 kAxisBrake = 1;
constexpr int32 kAxisGas   = 2;

int32 GasWallZone() {
    return std::clamp(static_cast<int32>(std::lround(gFeedbackSettings.gasWall * TriggerEffect::kZones)), 0, TriggerEffect::kZones - 1);
}

int32 GasWallForce() {
    return static_cast<int32>(std::lround(gFeedbackSettings.gasWallForce * TriggerEffect::kMaxForce));
}

int32 BrakeForce() {
    return static_cast<int32>(std::lround(gFeedbackSettings.brakeResistance * TriggerEffect::kMaxForce));
}

// Педаль стоит на курке slot одна, без второй привязки
bool IsPedalOnTrigger(int32 pedal, int32 slot) {
    return gSteerAxesDiffer && gCurrentInputDevice.mAxisBind[pedal] == &gAxisEntries[slot] && !gCurrentInputDevice.mAxisBindAlt[pedal];
}

int32 ScaledForce(int32 force) {
    return static_cast<int32>(std::lround(force * gFeedbackSettings.strength));
}

TriggerEffect MakeEffect(TriggerEffect::Mode mode, int32 zone, int32 force, int32 frequencyHz = 0) {
    const int32 scaled = ScaledForce(force);
    return scaled > 0 ? TriggerEffect {mode, zone, scaled, frequencyHz} : TriggerEffect {};
}

TriggerEffect PedalEffect(int32 slot, bool absActive) {
    const TriggerSettings& s = gTriggerSettings;
    if (IsPedalOnTrigger(kAxisGas, slot)) {
        return MakeEffect(TriggerEffect::Mode::Resistance, GasWallZone(), GasWallForce());
    }
    if (IsPedalOnTrigger(kAxisBrake, slot)) {
        return absActive ? MakeEffect(TriggerEffect::Mode::Vibration, s.brakeZone, s.absForce, s.absFrequency)
                         : MakeEffect(TriggerEffect::Mode::Resistance, s.brakeZone, BrakeForce());
    }
    return {};
}

} // namespace

void AdaptiveTriggers::Drive(bool absActive) {
    const double now = GameTimeMs();
    mDriveEndMs      = now + kDriveHoldMs;
    if (absActive) {
        mAbsEndMs = now + kAbsHoldMs;
    }
}

void AdaptiveTriggers::Update() {
    const double now = GameTimeMs();
    TriggerEffect left;
    TriggerEffect right;
    if (gFeedbackSettings.adaptiveTriggers && now < mDriveEndMs) {
        const bool absActive = now < mAbsEndMs;
        left                 = PedalEffect(input::kSlotPadLeftTrigger, absActive);
        right                = PedalEffect(input::kSlotPadRightTrigger, absActive);
    }
    platform::JoystickSetTriggerEffects(left, right);
}

bool AdaptiveTriggers::HasGasWall() const {
    return gFeedbackSettings.adaptiveTriggers && platform::JoystickHasAdaptiveTriggers() && ScaledForce(GasWallForce()) > 0 &&
           (IsPedalOnTrigger(kAxisGas, input::kSlotPadLeftTrigger) || IsPedalOnTrigger(kAxisGas, input::kSlotPadRightTrigger));
}

float AdaptiveTriggers::GasFreeTravel() const {
    return ApplyTriggerResponse(static_cast<float>(GasWallZone()) / TriggerEffect::kZones + gTriggerSettings.gasPush);
}
