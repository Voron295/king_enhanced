#pragma once

#include "core/IntTypes.h"

// Джойстик, руль или геймпад: перечисление подключённых устройств при старте
// (горячего подключения нет), одно выбранное устройство и его опрос раз в кадр.
// Имя экземпляра служит ключом профиля водителя ($dev_NNN) и секции kmjin.ini,
// индекс в порядке перечисления хранит truck.ini [EFFECTS] control.
namespace platform {

constexpr int32 kJoyMaxDevices  = 10;
constexpr int32 kJoyNameLength  = 260;
constexpr int32 kJoyAxisCount   = 8;
constexpr int32 kJoyButtonCount = 32;
constexpr int32 kJoyPovCount    = 4;

// Слоты осей фиксированы и не зависят от того, какие оси есть у устройства:
// на номер слота опираются коды привязок 300 + 4*ось + вариант.
enum JoyAxis : int32 {
    kJoyAxisX       = 0,
    kJoyAxisY       = 1,
    kJoyAxisZ       = 2,
    kJoyAxisRx      = 3,
    kJoyAxisRy      = 4,
    kJoyAxisRz      = 5,
    kJoyAxisSlider0 = 6,
    kJoyAxisSlider1 = 7,
};

// Результат операции: >= 0 - успех, < 0 - код ошибки бэкенда (в лог уходит
// числом). Общие коды ниже бэкенд обязан отдавать именно такими.
constexpr int32 kJoyResultOk             = 0;
constexpr int32 kJoyResultFail           = static_cast<int32>(0x80004005);
constexpr int32 kJoyResultNotInitialized = static_cast<int32>(0x80070015);
constexpr int32 kJoyResultInvalidParam   = static_cast<int32>(0x80070057);

// Разбор кода результата для лога
enum class JoyResultKind {
    Ok,
    False,
    InvalidParam,
    OtherAppHasPriority,
    NotInitialized,
    NotFound,
    Unsupported,
    Other,
};
JoyResultKind ClassifyJoystickResult(int32 result);

// Род устройства. Геймпад отдаёт только свой снимок (стики, курки, именованные
// кнопки) и вибрацию двумя моторами; слоты JoyAxis, кнопки и POV у него пустые.
// Остальные устройства - наоборот, их force feedback - platform/ForceFeedback.h.
enum class JoyDeviceKind {
    Unknown,
    Joystick,
    Wheel,
    Gamepad,
};

// Оси геймпада: стики в +-mAxisRange (вправо и вниз - плюс), курки в
// 0..mAxisRange, без мёртвой зоны
enum GamepadAxis : int32 {
    kPadAxisLeftX,
    kPadAxisLeftY,
    kPadAxisRightX,
    kPadAxisRightY,
    kPadAxisLeftTrigger,
    kPadAxisRightTrigger,
    kPadAxisCount,
};

// Кнопки геймпада по расположению (South - нижняя из четырёх правых, у Xbox это A)
enum GamepadButton : int32 {
    kPadButtonSouth,
    kPadButtonEast,
    kPadButtonWest,
    kPadButtonNorth,
    kPadButtonBack,
    kPadButtonGuide,
    kPadButtonStart,
    kPadButtonLeftStick,
    kPadButtonRightStick,
    kPadButtonLeftShoulder,
    kPadButtonRightShoulder,
    kPadButtonDpadUp,
    kPadButtonDpadDown,
    kPadButtonDpadLeft,
    kPadButtonDpadRight,
    kPadButtonMisc1,
    kPadButtonRightPaddle1,
    kPadButtonLeftPaddle1,
    kPadButtonRightPaddle2,
    kPadButtonLeftPaddle2,
    kPadButtonTouchpad,
    kPadButtonMisc2,
    kPadButtonMisc3,
    kPadButtonMisc4,
    kPadButtonMisc5,
    kPadButtonMisc6,
    kPadButtonCount,
};

struct JoystickInfo {
    JoyDeviceKind mKind;
    char mProductName[kJoyNameLength];
    char mInstanceName[kJoyNameLength];
    // Устройство сообщило свой подтип (руль, геймпад, джойстик...): такое
    // выбирается первым
    bool mHasKnownSubtype;
    bool mHasForceFeedback;
    bool mHasRumble; // только у геймпада
    bool mAxisPresent[kJoyAxisCount];
    uint16 mNumAxes;
    uint16 mNumButtons;
    uint16 mNumPovs;
    uint16 mNumSliders; // не больше двух
};

// Снимок устройства. Оси - в диапазоне выбора (+-mAxisRange) с уже применённой
// мёртвой зоной; POV - сотые доли градуса по часовой от "вверх", в центре младшее
// слово kPovCentered. mPadAxis и mPadButtons заполняет только геймпад.
struct JoystickState {
    static constexpr uint8 kButtonDown   = 0x80;
    static constexpr uint16 kPovCentered = 0xFFFF;
    int32 mAxis[6]; // X Y Z Rx Ry Rz
    int32 mSlider[2];
    uint32 mPov[kJoyPovCount];
    uint8 mButtons[kJoyButtonCount];
    int32 mPadAxis[kPadAxisCount];
    uint8 mPadButtons[kPadButtonCount];
};

struct JoystickSelectParams {
    int32 mAxisRange;
    // Мёртвая зона по слотам в долях 1/10000 хода: внутри неё ось в центре,
    // остаток хода растягивается до полного диапазона
    int32 mDeadZone[kJoyAxisCount];
};

struct JoystickSelectResult {
    // Диапазон и мёртвая зона оси приняты; непринятая ось игрой не читается
    bool mAxisUsable[kJoyAxisCount];
    // Автоцентровка устройства до выбора - её возвращают при выходе
    bool mAutoCenter;
};

// Поднять бэкенд и перечислить подключённые устройства
int32 JoystickInit();
// Освободить все устройства и бэкенд
void JoystickShutdown();

int32 JoystickGetCount();
const JoystickInfo& JoystickGetInfo(int32 index);

// Есть выбранное устройство
bool JoystickIsSelected();
// Сделать устройство index текущим: открыть его (повторный выбор того же
// устройства его не переоткрывает), задать диапазон и мёртвую зону осей. Если
// устройство не открылось, текущего нет и result не заполняется.
int32 JoystickSelect(int32 index, const JoystickSelectParams& params, JoystickSelectResult* result);
// Захватить или отпустить текущее устройство
int32 JoystickAcquire(bool acquire);
// Опросить текущее устройство; потерянный захват восстанавливается
int32 JoystickPoll(JoystickState* state);
// Вибрация текущего геймпада: low - низкочастотный (тяжёлый) мотор, high -
// высокочастотный, 0..1. Без нового вызова моторы гаснут через durationMs.
int32 JoystickRumble(float low, float high, uint32 durationMs);

// Эффект адаптивного курка (DualSense) от зоны mZone до конца хода; ход делится на kZones зон
struct TriggerEffect {
    enum class Mode : uint8 {
        Off,
        Resistance,
        Vibration,
    };
    static constexpr int32 kZones    = 10;
    static constexpr int32 kMaxForce = 8;

    Mode mMode {Mode::Off};
    int32 mZone {};
    int32 mForce {};       // 1..kMaxForce
    int32 mFrequencyHz {}; // только Vibration, 1..255

    bool operator==(const TriggerEffect&) const = default;
};
// Текущий геймпад - DualSense, и он принимает команды курков
bool JoystickHasAdaptiveTriggers();
// Эффекты держатся до следующего вызова; повтор тех же в устройство не уходит
void JoystickSetTriggerEffects(const TriggerEffect& left, const TriggerEffect& right);

} // namespace platform
