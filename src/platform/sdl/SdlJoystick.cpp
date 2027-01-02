#include "core/Log.h"
#include "platform/Joystick.h"
#include "platform/sdl/SdlJoystickInternal.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace platform {

static_assert(kPadAxisCount == SDL_GAMEPAD_AXIS_COUNT);
static_assert(kPadButtonCount == SDL_GAMEPAD_BUTTON_COUNT);
static_assert(kPadButtonSouth == SDL_GAMEPAD_BUTTON_SOUTH && kPadButtonDpadUp == SDL_GAMEPAD_BUTTON_DPAD_UP);
static_assert(kPadButtonTouchpad == SDL_GAMEPAD_BUTTON_TOUCHPAD && kPadButtonMisc6 == SDL_GAMEPAD_BUTTON_MISC6);
static_assert(kPadAxisLeftTrigger == SDL_GAMEPAD_AXIS_LEFT_TRIGGER && kPadAxisRightTrigger == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);

namespace {

struct SdlDevice {
    SDL_JoystickID mId;
    JoystickInfo mInfo;
    int32 mAxisCount;
};

bool sInitialized = false;
SdlDevice sDevices[kJoyMaxDevices];
int32 sDeviceCount = 0;

int32 sSelected          = -1;
SDL_Joystick* sJoystick  = nullptr;
SDL_Gamepad* sGamepad    = nullptr;
SDL_Haptic* sHaptic      = nullptr;
uint32 sHapticGeneration = 0;
JoystickSelectParams sParams {};
bool sAdaptiveTriggers = false;
TriggerEffect sLeftTrigger;
TriggerEffect sRightTrigger;

// Отчёт эффектов DualSense (DS5EffectsState_t в SDL): биты разрешения, затем блоки курков
constexpr int32 kDualSenseReportSize    = 47;
constexpr int32 kDualSenseRightTrigger  = 10;
constexpr int32 kDualSenseLeftTrigger   = 21;
constexpr uint8 kDualSenseEnableRight   = 0x04;
constexpr uint8 kDualSenseEnableLeft    = 0x08;
constexpr uint8 kDualSenseModeOff       = 0x05;
constexpr uint8 kDualSenseModeFeedback  = 0x21;
constexpr uint8 kDualSenseModeVibration = 0x26;

void LogSdlError(const char* what) {
    char text[300];
    std::snprintf(text, sizeof(text), "\nJOYSTICK(SDL): %s failed - %s", what, SDL_GetError());
    WriteLogLine(text);
}

void CopyName(char* dest, const char* source) {
    std::strncpy(dest, source ? source : "", kJoyNameLength - 1);
    dest[kJoyNameLength - 1] = '\0';
}

// Бэкенды джойстиков SDL - по умолчанию: геймпады идут через XInput, RawInput и
// HIDAPI (именованные кнопки, вибрация), рули и прочее - через DirectInput с его
// force feedback. HIDAPI-драйвер рулей Logitech на Windows SDL сам держит
// выключенным: hid.dll не шлёт их короткие отчёты и FFB ломается.
void SetJoystickHints() {
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
}

JoyDeviceKind KindFromSdlType(SDL_JoystickType type) {
    switch (type) {
        case SDL_JOYSTICK_TYPE_WHEEL:
            return JoyDeviceKind::Wheel;
        case SDL_JOYSTICK_TYPE_GAMEPAD:
            return JoyDeviceKind::Gamepad;
        case SDL_JOYSTICK_TYPE_UNKNOWN:
            return JoyDeviceKind::Unknown;
        default:
            return JoyDeviceKind::Joystick;
    }
}

// Раскладка SDL_Gamepad годится всему, кроме рулей и авиа-устройств: у них
// педали и рычаги - отдельные оси, которые раскладка геймпада сливает в курки
bool OpensAsGamepad(SDL_JoystickID id) {
    if (!SDL_IsGamepad(id)) {
        return false;
    }
    const SDL_JoystickType type = SDL_GetJoystickTypeForID(id);
    return type != SDL_JOYSTICK_TYPE_WHEEL && type != SDL_JOYSTICK_TYPE_FLIGHT_STICK && type != SDL_JOYSTICK_TYPE_THROTTLE;
}

void DescribeGamepad(SdlDevice& device, SDL_Gamepad* gamepad) {
    JoystickInfo& info = device.mInfo;
    info.mKind         = JoyDeviceKind::Gamepad;
    info.mHasRumble    = SDL_GetBooleanProperty(SDL_GetGamepadProperties(gamepad), SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN, false);
    int32 buttons      = 0;
    for (int32 button = 0; button < kPadButtonCount; ++button) {
        buttons += SDL_GamepadHasButton(gamepad, static_cast<SDL_GamepadButton>(button)) ? 1 : 0;
    }
    info.mNumAxes     = static_cast<uint16>(kPadAxisCount);
    info.mNumButtons  = static_cast<uint16>(buttons);
    device.mAxisCount = 0;
}

// Ось SDL i занимает слот i; слоты за восьмым игре не видны
void DescribeJoystick(SdlDevice& device, SDL_Joystick* joystick) {
    JoystickInfo& info = device.mInfo;
    const int32 axes   = std::max(SDL_GetNumJoystickAxes(joystick), 0);
    const int32 hats   = std::max(SDL_GetNumJoystickHats(joystick), 0);
    info.mKind         = KindFromSdlType(SDL_GetJoystickType(joystick));
    if (info.mKind == JoyDeviceKind::Gamepad) {
        info.mKind = JoyDeviceKind::Joystick;
    }
    device.mAxisCount = std::min(axes, kJoyAxisCount);
    for (int32 slot = 0; slot < device.mAxisCount; ++slot) {
        info.mAxisPresent[slot] = true;
    }
    info.mNumAxes          = static_cast<uint16>(device.mAxisCount);
    info.mNumButtons       = static_cast<uint16>(std::max(SDL_GetNumJoystickButtons(joystick), 0));
    info.mNumPovs          = static_cast<uint16>(std::min(hats, kJoyPovCount));
    info.mNumSliders       = static_cast<uint16>(std::clamp(device.mAxisCount - 6, 0, 2));
    info.mHasForceFeedback = SDL_IsJoystickHaptic(joystick);
    if (axes > kJoyAxisCount) {
        char text[200];
        std::snprintf(text, sizeof(text), "\nJOYSTICK(SDL): %d axes, only the first %d can be bound", axes, kJoyAxisCount);
        WriteLogLine(text);
    }
}

bool DescribeDevice(SdlDevice& device) {
    JoystickInfo& info = device.mInfo;
    info               = JoystickInfo {};
    CopyName(info.mProductName, SDL_GetJoystickNameForID(device.mId));
    CopyName(info.mInstanceName, info.mProductName);
    info.mHasKnownSubtype = SDL_GetJoystickTypeForID(device.mId) != SDL_JOYSTICK_TYPE_UNKNOWN;

    if (OpensAsGamepad(device.mId)) {
        SDL_Gamepad* const gamepad = SDL_OpenGamepad(device.mId);
        if (!gamepad) {
            LogSdlError("SDL_OpenGamepad");
            return false;
        }
        DescribeGamepad(device, gamepad);
        SDL_CloseGamepad(gamepad);
        return true;
    }
    SDL_Joystick* const joystick = SDL_OpenJoystick(device.mId);
    if (!joystick) {
        LogSdlError("SDL_OpenJoystick");
        return false;
    }
    DescribeJoystick(device, joystick);
    SDL_CloseJoystick(joystick);
    return true;
}

const char* KindName(JoyDeviceKind kind) {
    switch (kind) {
        case JoyDeviceKind::Joystick:
            return "joystick";
        case JoyDeviceKind::Wheel:
            return "wheel";
        case JoyDeviceKind::Gamepad:
            return "gamepad";
        default:
            return "unknown";
    }
}

// Блок курка: режим, маска зон (16 бит), сила зон (по 3 бита), частота в байте 9
void WriteTriggerBlock(const TriggerEffect& effect, uint8* block) {
    if (effect.mMode == TriggerEffect::Mode::Off) {
        block[0] = kDualSenseModeOff;
        return;
    }
    const uint32 force = static_cast<uint32>(std::clamp(effect.mForce, 1, TriggerEffect::kMaxForce) - 1);
    uint32 zones       = 0;
    uint32 forces      = 0;
    for (int32 zone = std::max(effect.mZone, 0); zone < TriggerEffect::kZones; ++zone) {
        zones |= 1u << zone;
        forces |= force << (3 * zone);
    }
    const bool vibration = effect.mMode == TriggerEffect::Mode::Vibration;
    block[0]             = vibration ? kDualSenseModeVibration : kDualSenseModeFeedback;
    block[1]             = static_cast<uint8>(zones);
    block[2]             = static_cast<uint8>(zones >> 8);
    for (int32 i = 0; i < 4; ++i) {
        block[3 + i] = static_cast<uint8>(forces >> (8 * i));
    }
    if (vibration) {
        block[9] = static_cast<uint8>(std::clamp(effect.mFrequencyHz, 1, 255));
    }
}

void CloseSelected() {
    JoystickSetTriggerEffects({}, {});
    sAdaptiveTriggers = false;
    sLeftTrigger      = {};
    sRightTrigger     = {};
    if (sHaptic) {
        SDL_CloseHaptic(sHaptic);
        sHaptic = nullptr;
        ++sHapticGeneration;
    }
    if (sGamepad) {
        SDL_RumbleGamepad(sGamepad, 0, 0, 0);
        SDL_CloseGamepad(sGamepad);
        sGamepad = nullptr;
    } else if (sJoystick) {
        SDL_CloseJoystick(sJoystick);
    }
    sJoystick = nullptr;
    sSelected = -1;
}

bool OpenSelected(int32 index) {
    const SdlDevice& device = sDevices[index];
    if (device.mInfo.mKind == JoyDeviceKind::Gamepad) {
        sGamepad = SDL_OpenGamepad(device.mId);
        if (!sGamepad) {
            LogSdlError("SDL_OpenGamepad");
            return false;
        }
        sJoystick         = SDL_GetGamepadJoystick(sGamepad);
        sAdaptiveTriggers = SDL_GetRealGamepadType(sGamepad) == SDL_GAMEPAD_TYPE_PS5;
        return true;
    }

    sJoystick = SDL_OpenJoystick(device.mId);
    if (!sJoystick) {
        LogSdlError("SDL_OpenJoystick");
        return false;
    }
    if (!SDL_IsJoystickHaptic(sJoystick)) {
        return true;
    }
    sHaptic = SDL_OpenHapticFromJoystick(sJoystick);
    if (!sHaptic) {
        LogSdlError("SDL_OpenHapticFromJoystick");
        return true;
    }
    const uint32 features = SDL_GetHapticFeatures(sHaptic);
    if (features & SDL_HAPTIC_GAIN) {
        SDL_SetHapticGain(sHaptic, 100);
    }
    char text[200];
    std::snprintf(text,
        sizeof(text),
        "\nJOYSTICK(SDL): haptic features=%08X effects=%d playing=%d axes=%d",
        features,
        SDL_GetMaxHapticEffects(sHaptic),
        SDL_GetMaxHapticEffectsPlaying(sHaptic),
        SDL_GetNumHapticAxes(sHaptic));
    WriteLogLine(text);
    return true;
}

// Ход оси DirectInput: внутри мёртвой зоны центр, остаток растягивается до
// полного диапазона
int32 ScaleAxis(int16 raw, int32 deadZone, int32 range) {
    const float value     = (static_cast<float>(raw) + 0.5f) / 32767.5f;
    const float magnitude = std::fabs(value);
    const float zone      = static_cast<float>(std::clamp(deadZone, 0, 10000)) / 10000.0f;
    if (magnitude <= zone || zone >= 1.0f) {
        return 0;
    }
    const float stretched = std::min((magnitude - zone) / (1.0f - zone), 1.0f);
    const int32 result    = static_cast<int32>(std::lround(stretched * static_cast<float>(range)));
    return value < 0.0f ? -result : result;
}

int32 ScaleGamepadAxis(int16 raw, int32 range) {
    const float value = std::clamp(static_cast<float>(raw) / 32767.0f, -1.0f, 1.0f);
    return static_cast<int32>(std::lround(value * static_cast<float>(range)));
}

// Сотые доли градуса по часовой от "вверх"
uint32 HatToPov(uint8 hat) {
    switch (hat) {
        case SDL_HAT_UP:
            return 0;
        case SDL_HAT_RIGHTUP:
            return 4500;
        case SDL_HAT_RIGHT:
            return 9000;
        case SDL_HAT_RIGHTDOWN:
            return 13500;
        case SDL_HAT_DOWN:
            return 18000;
        case SDL_HAT_LEFTDOWN:
            return 22500;
        case SDL_HAT_LEFT:
            return 27000;
        case SDL_HAT_LEFTUP:
            return 31500;
        default:
            return 0xFFFFFFFF;
    }
}

void PollGamepad(JoystickState* state) {
    for (int32 i = 0; i < kJoyPovCount; ++i) {
        state->mPov[i] = 0xFFFFFFFF;
    }
    for (int32 axis = 0; axis < kPadAxisCount; ++axis) {
        state->mPadAxis[axis] = ScaleGamepadAxis(SDL_GetGamepadAxis(sGamepad, static_cast<SDL_GamepadAxis>(axis)), sParams.mAxisRange);
    }
    for (int32 button = 0; button < kPadButtonCount; ++button) {
        state->mPadButtons[button] = SDL_GetGamepadButton(sGamepad, static_cast<SDL_GamepadButton>(button)) ? JoystickState::kButtonDown : 0;
    }
}

void PollJoystick(JoystickState* state) {
    const SdlDevice& device = sDevices[sSelected];
    int32 axes[kJoyAxisCount];
    for (int32 slot = 0; slot < kJoyAxisCount; ++slot) {
        axes[slot] = slot < device.mAxisCount ? ScaleAxis(SDL_GetJoystickAxis(sJoystick, slot), sParams.mDeadZone[slot], sParams.mAxisRange) : 0;
    }
    for (int32 i = 0; i < 6; ++i) {
        state->mAxis[i] = axes[i];
    }
    state->mSlider[0] = axes[kJoyAxisSlider0];
    state->mSlider[1] = axes[kJoyAxisSlider1];

    const int32 hats = SDL_GetNumJoystickHats(sJoystick);
    for (int32 i = 0; i < kJoyPovCount; ++i) {
        state->mPov[i] = i < hats ? HatToPov(SDL_GetJoystickHat(sJoystick, i)) : 0xFFFFFFFF;
    }
    const int32 buttons = SDL_GetNumJoystickButtons(sJoystick);
    for (int32 i = 0; i < kJoyButtonCount; ++i) {
        state->mButtons[i] = i < buttons && SDL_GetJoystickButton(sJoystick, i) ? JoystickState::kButtonDown : 0;
    }
}

} // namespace

SDL_Haptic* SdlJoystickHaptic() {
    return sHaptic;
}

uint32 SdlJoystickHapticGeneration() {
    return sHapticGeneration;
}

JoyResultKind ClassifyJoystickResult(int32 result) {
    switch (result) {
        case kJoyResultOk:
            return JoyResultKind::Ok;
        case kSdlResultFalse:
            return JoyResultKind::False;
        case kJoyResultInvalidParam:
            return JoyResultKind::InvalidParam;
        case kJoyResultNotInitialized:
            return JoyResultKind::NotInitialized;
        case kSdlResultNotFound:
            return JoyResultKind::NotFound;
        case kSdlResultUnsupported:
            return JoyResultKind::Unsupported;
        default:
            return JoyResultKind::Other;
    }
}

int32 JoystickInit() {
    JoystickShutdown();

    WriteLogLine("\nSDL_InitSubSystem(GAMEPAD|HAPTIC)...");
    SetJoystickHints();
    if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD | SDL_INIT_HAPTIC)) {
        LogSdlError("SDL_InitSubSystem");
        return kJoyResultFail;
    }
    sInitialized = true;
    // Опрос - только SDL_UpdateJoysticks из JoystickPoll: события джойстика
    // никто не разбирает, очередь SDL ими не забивается
    SDL_SetJoystickEventsEnabled(false);
    SDL_SetGamepadEventsEnabled(false);
    WriteLogLine("OK");

    int32 count               = 0;
    SDL_JoystickID* const ids = SDL_GetJoysticks(&count);
    if (!ids) {
        LogSdlError("SDL_GetJoysticks");
        return kJoyResultOk;
    }
    for (int32 i = 0; i < count && sDeviceCount < kJoyMaxDevices; ++i) {
        SdlDevice& device = sDevices[sDeviceCount];
        device.mId        = ids[i];
        if (!DescribeDevice(device)) {
            continue;
        }
        const char* const path = SDL_GetJoystickPathForID(device.mId);
        char text[700];
        std::snprintf(text,
            sizeof(text),
            "\nJOYSTICK(SDL): #%d \"%s\" %s path=\"%s\" vid=%04X pid=%04X axes=%d buttons=%d povs=%d ffb=%d rumble=%d",
            sDeviceCount,
            device.mInfo.mInstanceName,
            KindName(device.mInfo.mKind),
            path ? path : "",
            SDL_GetJoystickVendorForID(device.mId),
            SDL_GetJoystickProductForID(device.mId),
            device.mInfo.mNumAxes,
            device.mInfo.mNumButtons,
            device.mInfo.mNumPovs,
            device.mInfo.mHasForceFeedback ? 1 : 0,
            device.mInfo.mHasRumble ? 1 : 0);
        WriteLogLine(text);
        ++sDeviceCount;
    }
    SDL_free(ids);
    return kJoyResultOk;
}

void JoystickShutdown() {
    CloseSelected();
    sDeviceCount = 0;
    if (sInitialized) {
        SDL_QuitSubSystem(SDL_INIT_GAMEPAD | SDL_INIT_HAPTIC);
        sInitialized = false;
    }
}

int32 JoystickGetCount() {
    return sDeviceCount;
}

const JoystickInfo& JoystickGetInfo(int32 index) {
    return sDevices[index].mInfo;
}

bool JoystickIsSelected() {
    return sSelected >= 0;
}

int32 JoystickSelect(int32 index, const JoystickSelectParams& params, JoystickSelectResult* result) {
    if (index < 0 || index >= sDeviceCount) {
        return kJoyResultInvalidParam;
    }
    // Повторный выбор того же устройства не закрывает его: эффекты остаются живыми
    if (index != sSelected) {
        CloseSelected();
        if (!OpenSelected(index)) {
            CloseSelected();
            return kJoyResultFail;
        }
        sSelected = index;
    }

    sParams = params;
    for (int32 slot = 0; slot < kJoyAxisCount; ++slot) {
        result->mAxisUsable[slot] = slot < sDevices[index].mAxisCount;
    }
    // Исходную автоцентровку SDL прочитать не даёт; у DirectInput она по
    // умолчанию включена, её и возвращают на выходе
    result->mAutoCenter = true;
    return kJoyResultOk;
}

int32 JoystickAcquire(bool acquire) {
    if (sSelected < 0) {
        return kJoyResultNotInitialized;
    }
    if (!acquire) {
        if (sHaptic) {
            SDL_StopHapticEffects(sHaptic);
        }
        JoystickSetTriggerEffects({}, {});
        if (sGamepad) {
            SDL_RumbleGamepad(sGamepad, 0, 0, 0);
        }
    }
    return kJoyResultOk;
}

int32 JoystickPoll(JoystickState* state) {
    if (sSelected < 0) {
        return kJoyResultNotInitialized;
    }
    SDL_UpdateJoysticks();
    if (!SDL_JoystickConnected(sJoystick)) {
        return kJoyResultFail;
    }
    if (sGamepad) {
        PollGamepad(state);
    } else {
        PollJoystick(state);
    }
    return kJoyResultOk;
}

int32 JoystickRumble(float low, float high, uint32 durationMs) {
    if (!sGamepad) {
        return kJoyResultNotInitialized;
    }
    const auto toMotor = [](float value) {
        return static_cast<Uint16>(std::lround(std::clamp(value, 0.0f, 1.0f) * 65535.0f));
    };
    if (!SDL_RumbleGamepad(sGamepad, toMotor(low), toMotor(high), durationMs)) {
        return kSdlResultUnsupported;
    }
    return kJoyResultOk;
}

bool JoystickHasAdaptiveTriggers() {
    return sAdaptiveTriggers;
}

void JoystickSetTriggerEffects(const TriggerEffect& left, const TriggerEffect& right) {
    if (!sAdaptiveTriggers || (left == sLeftTrigger && right == sRightTrigger)) {
        return;
    }
    uint8 report[kDualSenseReportSize] {};
    report[0] = kDualSenseEnableRight | kDualSenseEnableLeft;
    WriteTriggerBlock(right, report + kDualSenseRightTrigger);
    WriteTriggerBlock(left, report + kDualSenseLeftTrigger);
    // Без драйвера HIDAPI команды не проходят, и каждая попытка задерживает кадр
    if (!SDL_SendGamepadEffect(sGamepad, report, sizeof(report))) {
        LogSdlError("SDL_SendGamepadEffect");
        sAdaptiveTriggers = false;
    }
    sLeftTrigger  = left;
    sRightTrigger = right;
}

} // namespace platform
