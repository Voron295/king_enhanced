#include "input/GamepadLayout.h"

#include "input/InputCodes.h"
#include "input/InputManager.h"
#include "platform/Joystick.h"

#include <algorithm>
#include <cmath>

namespace {

using namespace input;

// Доли хода. Внутренняя зона гасит дрейф стика у центра, внешняя добирает
// полный ход у стиков, не доходящих до упора; между ними ход растягивается.
constexpr float kStickDeadZone      = 0.08f;
constexpr float kStickOuterDeadZone = 0.03f;
// Кривая отклика стика: 1 - линейная, больше 1 - мягче у центра. Руль игра
// дополнительно пропускает через свою кубическую кривую.
constexpr float kStickResponseExponent = 1.0f;
constexpr float kTriggerDeadZone       = 0.03f;
constexpr float kTriggerOuterDeadZone  = 0.03f;
constexpr float kDigitalThreshold      = 0.5f;

float Stretch(float magnitude, float inner, float outer) {
    if (magnitude <= inner) {
        return 0.0f;
    }
    return std::min((magnitude - inner) / (1.0f - inner - outer), 1.0f);
}

struct DefaultBinding {
    GameAction mAction;
    int32 mCode;
};

// Раскладка по умолчанию. Действия 0..3 принимают оси: газ и тормоз на разных
// курках дают раздельные педали, руль - половины одной оси.
constexpr DefaultBinding kDefaultLayout[] = {
    {kActionSteerLeft, AxisCode(kSlotPadLeftX, kAxisMinus)},
    {kActionSteerRight, AxisCode(kSlotPadLeftX, kAxisPlus)},
    {kActionAccel, AxisCode(kSlotPadRightTrigger, kAxisPlusFull)},
    {kActionBrake, AxisCode(kSlotPadLeftTrigger, kAxisPlusFull)},
    {kActionGearUp, PadButtonCode(platform::kPadButtonRightShoulder)},
    {kActionGearDown, PadButtonCode(platform::kPadButtonLeftShoulder)},
    {kActionHandbrake, PadButtonCode(platform::kPadButtonSouth)},
    {kActionHorn, PadButtonCode(platform::kPadButtonEast)},
    {kActionStartEngine, PadButtonCode(platform::kPadButtonWest)},
    {kActionOutsideView, PadButtonCode(platform::kPadButtonNorth)},
    {kActionBeams, PadButtonCode(platform::kPadButtonDpadUp)},
    {kActionWiper, PadButtonCode(platform::kPadButtonDpadDown)},
    {kActionPagerNext, PadButtonCode(platform::kPadButtonDpadLeft)},
    {kActionAttachTrailer, PadButtonCode(platform::kPadButtonDpadRight)},
    {kActionMap, PadButtonCode(platform::kPadButtonBack)},
    {kActionTv, PadButtonCode(platform::kPadButtonStart)},
    {kActionBuy, PadButtonCode(platform::kPadButtonRightStick)},
    {kActionSell, PadButtonCode(platform::kPadButtonLeftStick)},
    {kActionCamLeft, PadStickCode(1, kStickLeft)},
    {kActionCamRight, PadStickCode(1, kStickRight)},
    {kActionCamNear, PadStickCode(1, kStickUp)},
    {kActionCamFar, PadStickCode(1, kStickDown)},
};

} // namespace

float ApplyStickResponse(float value) {
    const float shaped = std::pow(Stretch(std::fabs(value), kStickDeadZone, kStickOuterDeadZone), kStickResponseExponent);
    return value < 0.0f ? -shaped : shaped;
}

float ApplyTriggerResponse(float value) {
    return Stretch(std::max(value, 0.0f), kTriggerDeadZone, kTriggerOuterDeadZone);
}

bool IsPadAxisPressed(float response) {
    return response > kDigitalThreshold;
}

void FillGamepadDefaultBindings(int32* bindingsAlt, int32 count) {
    std::fill(bindingsAlt, bindingsAlt + count, kCodeUnbound);
    for (const DefaultBinding& binding : kDefaultLayout) {
        if (binding.mAction < count) {
            bindingsAlt[binding.mAction] = binding.mCode;
        }
    }
}
