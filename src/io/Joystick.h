#pragma once
#include "core/common.h"

// Модуль джойстика: перечисление и выбор устройства, захват и FFB-команды поверх
// platform/Joystick.h и platform/ForceFeedback.h. Перечисление и выбор -
// JoystickSetup.cpp, захват и команды - Joystick.cpp; таблица характеристик
// устройств и опрос - input/InputPoll.h, эффекты FFB - io/FfbEffect.h.

// Коды FFB-команд: их же числами шлют меню и паузы
enum : int32 {
    kFfbCommandPause    = 4,
    kFfbCommandContinue = 8,
};

// 0x6F4BA0 - у выбранного устройства есть force feedback (prn_joy взводит
// флаг принудительно)
extern int32 gJoystickFFBReady;
// 0x6F4BB0 - число перечисленных устройств
extern int32 gJoyDeviceCount;
// 0x67C4BC - автоцентровка, прочитанная у устройства при выборе
extern int32 gJoyAutoCenter;

typedef void (*JoyAcquireCallback)(int32 acquire);
// 0x6F4BC4 / 0x6F4BC8 - колбэки до и после смены захвата (InputManager::SetupCallbacks)
extern JoyAcquireCallback gJoyBeforeAcquire;
extern JoyAcquireCallback gJoyAfterAcquire;

// 0x578D10 - поднять ввод, перечислить джойстики и выбрать
// устройство: первое с известным подтипом, иначе первое с FFB, иначе с
// наибольшим числом осей. deadZone - мёртвая зона в долях 1/10000 хода,
// отрицательная - по умолчанию. Возврат 0, если устройство выбрано.
int32 InitJoysticks(int32 deadZone);

// 0x578730 - сделать устройство index текущим: эксклюзивный фоновый
// захват, диапазон и мёртвая зона по осям. Мёртвая зона запоминается для
// ReselectJoystick.
int32 SetCurrentJoystick(int32 index, float deadZone);

// 0x578CE0 - SetCurrentJoystick с параметрами последнего вызова
int32 ReselectJoystick(int32 index);

// 0x577F50 - захватить или отпустить текущее устройство с колбэками до
// и после. Без устройства - 1, иначе код результата захвата.
int32 AcquireJoystick(int32 acquire);

// 0x5791F0 - освободить все созданные эффекты FFB
void ReleaseJoystickEffects();

// 0x579220 - освободить эффекты FFB, устройство (при FFB вернуть ему
// автоцентровку, прочитанную при выборе) и сам ввод
void ReleaseJoysticks();

// 0x5781C0 - FFB-команда устройству (kFfbCommand*). Без устройства или FFB -
// platform::kJoyResultNotInitialized.
int32 joySendFFBCommand(int32 command);

// 0x578090 - автоцентровка руля; ошибка
// (и отсутствие устройства) пишется в лог.
int32 joySetAutoCenter(int32 toggle);
