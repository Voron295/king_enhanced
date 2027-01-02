#pragma once
#include "core/common.h"
#include "platform/Joystick.h"

// Покадровый опрос ввода: отпустить незадействованные клавиши, снять снимок выбранного джойстика; раскладка
// по gKeyEntries / gAxisEntries - в GameApp::PollDeviceInput

struct KeyEntry;

// Характеристики перечисленного устройства ввода
struct JoyDeviceCaps {
    platform::JoyDeviceKind mKind;
    int32 mHasKnownSubtype;
    int32 mHasForceFeedback;
    int32 mHasRumble;
    // "Ось задействована" по слотам platform::JoyAxis: ноль гасит значение оси
    // в ровный 0.0f
    int32 mAxisEnabled[8];
    uint16 mNumAxes;
    uint16 mNumButtons;
    uint16 mNumPovs;
    uint16 mNumSliders;      // не больше двух
    char mProductName[260];
    char mInstanceName[260]; // ключ профилей kmjin.ini и $dev_NNN
};

// 0x6F3548 - таблица перечисленных устройств
extern JoyDeviceCaps gJoyDeviceTable[10];
// 0x6F4BB4 - индекс выбранного устройства (пишет SetCurrentJoystick 0x578730)
extern int32 gCurrentJoyIndex;
// 0x6F4BAC - запись выбранного устройства. Ставит SetCurrentJoystick,
// снимает ReleaseJoysticks.
extern JoyDeviceCaps* gJoyDeviceCaps;

// 0x6F3540 - общий масштаб осей, 1.0 / диапазон устройства
extern double gAxisScale;

// Снимок устройства ввода; опрос зануляет его перед каждым чтением
using JoyState = platform::JoystickState;

// 0x578F70 - опрос выбранного устройства. dumpLog != 0 дописывает снимок в joydata.log; единственный вызыватель -
// GameApp::PollDeviceInput - шлёт 0. Возврат 0 = состояние получено, иначе код ошибки
int32 joyReadState(JoyState* state, int32 dumpLog);

// 0x52FFF0 - вторая точка входа ResetKeyStates: отпустить все записи, которых нет ни в одной привязке.
// Единственный вызыватель - GameApp::PollDeviceInput
void ReleaseUnboundKeys(KeyEntry* entries);
