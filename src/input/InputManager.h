#pragma once
#include "core/common.h"
#include "input/InputCodes.h"
#include "input/InputDeviceRecord.h"
#include "io/Joystick.h"

class InputManager {
public:
    // 0x576CC0 - колбэки до и после смены захвата джойстика
    static void SetupCallbacks(JoyAcquireCallback before, JoyAcquireCallback after);
    // 0x4E11A0 - колбэк "до": освободить эффекты FFB и обнулить указатели на них; аргумент не читается
    static void DropJoystickEffects(int32 acquire);
    // 0x4E11D0 - колбэк "после": при захвате создать шесть эффектов
    static void CreateJoystickEffects(int32 acquire);
};

// Рантайм-таблицы ввода: заполняет SelectInputDevice, читает игровая логика; редактор привязок MenuControls
// перечитывает их и пишет обратно

// Состояние одной клавиши/кнопки; индекс записи = код (input/InputCodes.h)
struct KeyEntry {
    uint8 pressed; // текущее состояние (обновляет опрос устройства)
    uint8 used;    // клавиша задействована в привязках (проставляет RebuildControlsList)
};

// Ось устройства ввода
struct AxisEntry {
    float value;    // текущее значение оси
    float mScale;   // чувствительность; читается только у осей мыши
    int32 inverted; // 1 - значение оси берётся со знаком минус
};

// 0x6CF4F8 - записи устройств ввода (gInputDeviceCount штук и запись за ними)
const int32 kInputDeviceRecordCount = 13;
extern InputDeviceRecord gInputDeviceRecords[kInputDeviceRecordCount];
// 0x6D1DD8 - запись текущего устройства (копирует SelectInputDevice)
extern InputDeviceRecord gCurrentInputDevice;
// 0x6D1C30 - 47 флагов: привязки действия помечаются задействованными. Писателя нет, всегда нули
extern int32 gActionMarkUsed[48];
// 0x678740 - префикс имени руля с КПП ("ACT LABS Force RS"): InitInputData
// заводит такому устройству вторую запись
extern const char* gShifterWheelPrefix;
// 0x678744 - имя второй записи руля с КПП, для неё SelectInputDevice ставит тип 1
extern const char* gShifterWheelName;

// Таблицы имён, заполняются при статической инициализации
// 0x6EF2F4 - имена 47 управляющих действий (ключи kmjin.ini)
const int32 kActionCount = 47;
extern char gActionNames[kActionCount][30];

// Управляющие действия - индексы gKeyBindPtrs / gKeyBindAltPtrs и аргумент
// GetActionKeyState; имена - по ключам VVK_* в kmjin.ini
enum GameAction : int32 {
    kActionAccel         = 0,
    kActionSteerLeft     = 1,
    kActionSteerRight    = 2,
    kActionBrake         = 3,
    kActionAccel2        = 4, // Ctrl: полный газ/тормоз, с kActionBeams - дальний свет
    kActionGearUp        = 5,
    kActionGearDown      = 6,
    kActionGearReverse   = 7,
    kActionGear1         = 8,
    kActionGear2         = 9,
    kActionGear3         = 10,
    kActionGear4         = 11,
    kActionGear5         = 12,
    kActionGear6         = 13,
    kActionGear7         = 14,
    kActionGear8         = 15,
    kActionGear9         = 16,
    kActionGearNeutral   = 17,
    kActionViewerLeft    = 18,
    kActionViewerRight   = 19,
    kActionOutsideView   = 20,
    kActionHorn          = 21,
    kActionHandbrake     = 22,
    kActionBeams         = 23,
    kActionCamNear       = 24,
    kActionCamFar        = 25,
    kActionCamLeft       = 26,
    kActionCamRight      = 27,
    kActionTv            = 28, // верхнее зеркало-монитор
    kActionQuickSave     = 29,
    kActionQuickLoad     = 30,
    kActionRadio         = 31, // в kmjin.ini - VVK_TV_BACK
    kActionTvNextCar     = 32,
    kActionBuy           = 33, // клавиша "плюс"
    kActionSell          = 34, // клавиша "минус"
    kActionMap           = 35,
    kActionScore         = 36, // панель F2
    kActionState         = 37, // панель F3
    kActionWiper         = 38,
    kActionHelp          = 39, // панель F1
    kActionAttachTrailer = 40,
    kActionStartEngine   = 41,
    kActionRepair        = 42,
    kActionPagerNext     = 43,
    kActionMyCompany     = 44,
};
// 0x6EF878 - имена кодов ввода: 0..299 - клавиши и кнопки (индекс gKeyEntries),
// 300 + 4 * ось + вариант - восемь осей по четыре варианта
const int32 kInputCodeCount = 332;
extern char gInputCodeNames[kInputCodeCount][40];
// 0x55FA60 - заполнить обе таблицы
void InitKeyNameTables();

// 0x6D1968 - таблица клавиш/кнопок по коду (input::kKeyEntryCount записей)
extern KeyEntry* const gKeyEntries;
// 0x6D1BB8 - две оси мыши (руль X и Y), сразу за ними оси устройства
extern AxisEntry* const gMouseAxes;
// 0x6D1BD0 - оси устройства по слотам input::kAxisSlotCount: восемь джойстика,
// затем шесть геймпада
extern AxisEntry* const gAxisEntries;

// 0x6D1EE0 / 0x6D1F9C - записи, привязанные к каждому из 47 управляющих действий
// (основная и альтернативная привязка); nullptr = действие не на клавише
extern KeyEntry** const gKeyBindPtrs;
extern KeyEntry** const gKeyBindAltPtrs;

// Оси, привязанные к первым четырём действиям (руль/газ/тормоз). Соответствие
// глобал <-> действие: 0x6D2060 - действие 0, 0x6D205C - действие 3 (вторая
// половина той же оси руля), 0x6D2058 - действия 1 и 2 (его читает
// ResetControlBinding после SelectInputDevice), 0x6D2064 - их же пишет
// RebuildControlsList.
extern AxisEntry*& gAxisPtr2058;
extern AxisEntry*& gAxisPtr205C;
extern AxisEntry*& gAxisPtr2060;
extern AxisEntry*& gAxisPtr2064;

// Флаги "ввод не с клавиатуры" (оба = (mInputId != 0), пишет RebuildControlsList)
extern int& gInputFromDevice1; // 0x6D207C
extern int& gInputFromDevice2; // 0x6D2080
// 0x6D2088 - половины руля сидят на разных осях
extern int& gSteerAxesDiffer;
// 0x6D208C - тип текущего устройства ввода (==1 гейтит часть кодов в редакторе привязок)
extern int& gInputDeviceType;
// 0x6D209C - число доступных устройств ввода (клавиатура + джойстики)
extern int gInputDeviceCount;

// 0x530010 - состояние управляющего действия action: байт pressed основной привязки, при пустой или отпущенной -
// альтернативной, иначе 1 у нажатой экранной кнопки и 0. Возвращается сам байт, а не 0/1
int32 GetActionKeyState(int32 action);
