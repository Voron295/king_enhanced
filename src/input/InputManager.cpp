#include "InputManager.h"

#include "core/GameApp.h"
#include "input/InputDevices.h"
#include "input/TouchControls.h"
#include "io/FfbBounce.h"
#include "io/FfbConstant.h"
#include "io/FfbOffRoad.h"
#include "io/FfbResistOnMove.h"
#include "io/FfbToCenter.h"

#include <cstddef>
#include <cstring>

InputDeviceRecord gInputDeviceRecords[kInputDeviceRecordCount];                                                                                                                     // 0x6CF4F8
InputDeviceRecord gCurrentInputDevice;                                                                                                                                              // 0x6D1DD8
int32 gActionMarkUsed[48]       = {1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0}; // 0x6D1C30
const char* gShifterWheelPrefix = "ACT LABS Force RS";                                                                                                                              // 0x678740
const char* gShifterWheelName   = "ACT LABS Force RS + SHIFTER";                                                                                                                    // 0x678744

char gActionNames[kActionCount][30]       = {};                                                                                                                                     // 0x6EF2F4
char gInputCodeNames[kInputCodeCount][40] = {};                                                                                                                                     // 0x6EF878

// 0x6D1968 - единый блок: клавиши и кнопки, затем оси (две мыши и все слоты
// устройства)
namespace {
struct InputEntries {
    // Действие без клавиши привязано к gKeyEntries[-1]: запись перед таблицей
    // читается как клавиша и обязана быть нулевой
    KeyEntry mUnbound[2];
    KeyEntry mKeys[input::kKeyEntryCount];
    AxisEntry mAxes[2 + input::kAxisSlotCount];
};
constexpr InputEntries MakeInputEntries() {
    InputEntries entries {};
    for (AxisEntry& axis : entries.mAxes) {
        axis.mScale = 1.0f;
    }
    return entries;
}
constinit InputEntries sInputEntries = MakeInputEntries();
} // namespace

KeyEntry* const gKeyEntries   = sInputEntries.mKeys;
AxisEntry* const gMouseAxes   = sInputEntries.mAxes;
AxisEntry* const gAxisEntries = sInputEntries.mAxes + 2;

// Поля gCurrentInputDevice; инициализация после неё в этой же единице трансляции.
KeyEntry** const gKeyBindPtrs    = gCurrentInputDevice.mKeyBind;
KeyEntry** const gKeyBindAltPtrs = gCurrentInputDevice.mKeyBindAlt;

AxisEntry*& gAxisPtr2058 = gCurrentInputDevice.mAxisBind[0];
AxisEntry*& gAxisPtr205C = gCurrentInputDevice.mAxisBind[1];
AxisEntry*& gAxisPtr2060 = gCurrentInputDevice.mAxisBind[2];
AxisEntry*& gAxisPtr2064 = gCurrentInputDevice.mAxisBindAlt[0];

int& gInputFromDevice1 = gCurrentInputDevice.mInputFromDevice1;
int& gInputFromDevice2 = gCurrentInputDevice.mInputFromDevice2;
int& gSteerAxesDiffer  = gCurrentInputDevice.mSteerAxesDiffer;
int& gInputDeviceType  = gCurrentInputDevice.mDeviceType;
int gInputDeviceCount  = 0; // 0x6D209C

void InputManager::SetupCallbacks(JoyAcquireCallback before, JoyAcquireCallback after) {
    gJoyBeforeAcquire = before;
    gJoyAfterAcquire  = after;
}

// Эффект без интерфейса устройства в списке созданных не числится
template <class T>
static void DeleteDetachedEffect(T* effect) {
    if (effect && !effect->GetEffect()) {
        delete effect;
    }
}

void InputManager::DropJoystickEffects(int32 /*acquire*/) {
    DeleteDetachedEffect(gFfbOffRoad);
    DeleteDetachedEffect(gFfbToCenter);
    DeleteDetachedEffect(gFfbResistOnMove);
    DeleteDetachedEffect(gFfbDriftage);
    DeleteDetachedEffect(gFfbSteerDamage);
    DeleteDetachedEffect(gFfbBounce);
    ReleaseJoystickEffects();
    gFfbOffRoad      = nullptr;
    gFfbToCenter     = nullptr;
    gFfbResistOnMove = nullptr;
    gFfbDriftage     = nullptr;
    gFfbSteerDamage  = nullptr;
    gFfbBounce       = nullptr;
}

void InputManager::CreateJoystickEffects(int32 acquire) {
    if (!acquire) {
        return;
    }
    gFfbOffRoad      = new FfbOffRoad();
    gFfbToCenter     = new FfbToCenter(9000);
    gFfbResistOnMove = new FfbResistOnMove();
    gFfbDriftage     = new FfbConstant(10000);
    gFfbSteerDamage  = new FfbConstant(10000);
    gFfbBounce       = new FfbBounce(10000);
}

// 0x530010. Сперва основная таблица, при пустом указателе или нулевом байте - альтернативная, затем экранные кнопки
int32 GetActionKeyState(int32 action) {
    const KeyEntry* entry = gKeyBindPtrs[action];
    if (entry && entry->pressed) {
        return entry->pressed;
    }
    entry = gKeyBindAltPtrs[action];
    if (entry && entry->pressed) {
        return entry->pressed;
    }
    return gTouchControls.IsActionPressed(action) ? 1 : 0;
}
