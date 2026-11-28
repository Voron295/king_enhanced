#pragma once
#include "core/common.h"

struct AxisEntry;
struct KeyEntry;

// Запись устройства ввода (0x2B8): имя, джойстик и привязки 47 действий.
// Таблица записей - gInputDeviceRecords, текущая копия - gCurrentInputDevice
// (её поля привязаны отдельными именами).
struct InputDeviceRecord {
    char mName[0x104] {};          // 0x000
    int32 mJoyIndex {};            // 0x104 - индекс в таблице джойстиков
    KeyEntry* mKeyBind[47] {};     // 0x108
    KeyEntry* mKeyBindAlt[47] {};  // 0x1C4
    AxisEntry* mAxisBind[3] {};    // 0x280
    AxisEntry* mAxisBindAlt[3] {}; // 0x28C
    // 0x298 - инверсия осей mAxisBind/mAxisBindAlt; SelectInputDevice переносит
    // её в AxisEntry::inverted
    int32 mAxisInverted[3] {};
    int32 mInputFromDevice1 {};   // 0x2A4
    int32 mInputFromDevice2 {};   // 0x2A8
    int32 mPovBindingsEnabled {}; // 0x2AC - ненулевое: POV-шляпка даёт коды 291..294
    int32 mSteerAxesDiffer {};    // 0x2B0
    int32 mDeviceType {};         // 0x2B4

    // 0x52FD30
    InputDeviceRecord();
    // 0x52FD50 - раскладка клавиатуры по умолчанию
    void SetDefaults();
    // Код клавиши основной привязки действия по умолчанию, -1 - без клавиши
    static int32 GetDefaultKey(int32 action);
};
