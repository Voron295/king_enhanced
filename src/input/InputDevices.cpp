#include "input/InputDevices.h"

#include "core/StringCompare.h"
#include "core/TruckConfig.h"
#include "input/InputManager.h"
#include "input/InputPoll.h"
#include "input/JoyProfile.h"
#include "io/Joystick.h"
#include "platform/Joystick.h"
#include "ui/menu/ingame/InGameMenu.h"

#include <cstdio>
#include <cstring>

// Ввод поднят: (InitJoysticks() == 0) ? 1 : 0; все читатели работают при не нуле
int32 gInputDevicesReady = 0; // 0x696CC4

// Длина gShifterWheelPrefix (пишет и читает только InitInputData)
static uint32 gShifterPrefixLength = 0; // 0x6D2094

// 0x530CF0 - записи устройств ввода за клавиатурной (gInputDeviceRecords[0]): по одной на джойстик, раскладка -
// из подходящего профиля kmjin.ini. Рулю с КПП (имя с префиксом gShifterWheelPrefix) заводится вторая запись под
// именем gShifterWheelName с кнопками КПП в альтернативных привязках 7..14. Геймпаду профиль kmjin.ini не подходит:
// его запись - клавиатурная, а привязки геймпада по умолчанию ставит экран управления
void InitInputData() {
    gInputDeviceCount    = 1;
    gShifterPrefixLength = static_cast<uint32>(strlen(gShifterWheelPrefix));

    // Число записей без вторых записей рулей: вторую получает только первый руль с КПП
    int32 expected = 1;
    for (int32 i = 0; i < gJoyDeviceCount; ++i, ++expected) {
        const JoyDeviceCaps& caps = gJoyDeviceTable[i];
        InputDeviceRecord& record = gInputDeviceRecords[gInputDeviceCount];
        if (caps.mKind == platform::JoyDeviceKind::Gamepad) {
            record.SetDefaults();
            strcpy(record.mName, caps.mInstanceName);
        } else {
            JoyProfile* profile = nullptr;
            JoyProfile::Find(caps.mInstanceName, caps.mNumAxes, caps.mNumButtons, caps.mNumPovs, caps.mNumSliders, &profile);
            if (profile) {
                record = profile->GetRecord();
                strcpy(record.mName, caps.mInstanceName);
            }
        }
        record.mJoyIndex = i;

        if (CompareNoCaseN(caps.mInstanceName, gShifterWheelPrefix, gShifterPrefixLength) == 0) {
            snprintf(gInputDeviceRecords[gInputDeviceCount].mName, sizeof(gInputDeviceRecords[gInputDeviceCount].mName), "%s", caps.mInstanceName);
            if (gInputDeviceCount == expected) {
                // Тот же джойстик ещё раз - уже под вторую запись
                ++gInputDeviceCount;
                --i;
                --expected;
                continue;
            }
            InputDeviceRecord& shifter = gInputDeviceRecords[gInputDeviceCount];
            strcpy(shifter.mName, gShifterWheelName);
            shifter.mKeyBindAlt[kActionGearReverse] = &gKeyEntries[294];
            shifter.mKeyBindAlt[kActionGear1]       = &gKeyEntries[264];
            shifter.mKeyBindAlt[kActionGear2]       = &gKeyEntries[265];
            shifter.mKeyBindAlt[kActionGear3]       = &gKeyEntries[259];
            shifter.mKeyBindAlt[kActionGear4]       = &gKeyEntries[260];
            shifter.mKeyBindAlt[kActionGear5]       = &gKeyEntries[291];
            shifter.mKeyBindAlt[kActionGear6]       = &gKeyEntries[292];
            shifter.mKeyBindAlt[kActionGear7]       = &gKeyEntries[293];
        }
        ++gInputDeviceCount;
    }
}

// 0x530FB0
int32 SelectInputDevice(int32 id) {
    if (id < 0 || id >= gInputDeviceCount) {
        return 1;
    }
    gCurrentInputDevice = gInputDeviceRecords[id];

    for (int32 i = 0; i < input::kKeyEntryCount; ++i) {
        gKeyEntries[i].used = 0;
    }
    // Оси мыши и все слоты устройства
    for (int32 i = 0; i < 2 + input::kAxisSlotCount; ++i) {
        gMouseAxes[i].inverted = 0;
    }
    ResetInGameKeyStates();

    for (int32 i = 0; i < 47; ++i) {
        if (!gActionMarkUsed[i]) {
            continue;
        }
        if (gKeyBindPtrs[i]) {
            gKeyBindPtrs[i]->used = 1;
        }
        if (gKeyBindAltPtrs[i]) {
            gKeyBindAltPtrs[i]->used = 1;
        }
    }
    for (int32 i = 0; i < 3; ++i) {
        if (!gCurrentInputDevice.mAxisInverted[i]) {
            continue;
        }
        if (gCurrentInputDevice.mAxisBind[i]) {
            gCurrentInputDevice.mAxisBind[i]->inverted = 1;
        }
        if (gCurrentInputDevice.mAxisBindAlt[i]) {
            gCurrentInputDevice.mAxisBindAlt[i]->inverted = 1;
        }
    }

    if (strcmp(gCurrentInputDevice.mName, gShifterWheelName) == 0) {
        gInputDeviceType                        = 1;
        gCurrentInputDevice.mPovBindingsEnabled = 4;
        // Кнопки КПП - альтернативные привязки 7..14 записи за последним устройством.
        for (int32 i = 7; i < 15; ++i) {
            KeyEntry* const key = gInputDeviceRecords[gInputDeviceCount].mKeyBindAlt[i];
            if (key) {
                key->used = 1;
            }
        }
    }

    joySetAutoCenter(0);
    AcquireJoystick(0);
    ReselectJoystick(gCurrentInputDevice.mJoyIndex);
    if (gPrintJoy) {
        gInputDevicesReady = 1;
        gJoystickFFBReady  = 1;
        AcquireJoystick(1);
    } else if (gInputDevicesReady && gJoystickFFBReady == 1) {
        AcquireJoystick(1);
    }
    joySetAutoCenter(1);
    return 0;
}

bool IsTouchControlsRecord(const InputDeviceRecord& record) {
    return platform::JoystickIsVirtual(record.mJoyIndex);
}

int32 ResolveInputDeviceId(int32 id) {
    if (id != 0) {
        return id;
    }
    for (int32 i = 1; i < gInputDeviceCount; ++i) {
        if (IsTouchControlsRecord(gInputDeviceRecords[i])) {
            return i;
        }
    }
    return id;
}

bool IsGamepadRecord(const InputDeviceRecord& record) {
    return record.mJoyIndex >= 0 && record.mJoyIndex < gJoyDeviceCount && gJoyDeviceTable[record.mJoyIndex].mKind == platform::JoyDeviceKind::Gamepad;
}
