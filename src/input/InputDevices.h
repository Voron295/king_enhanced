#pragma once
#include "core/common.h"

struct InputDeviceRecord;

// 0x696CC4 - устройства ввода подняты
extern int32 gInputDevicesReady;

// 0x530CF0 - записи устройств ввода по найденным джойстикам
void InitInputData();
// 0x530FB0 - сделать запись устройства ввода id текущей: копия записи, пометки задействованных клавиш и осей,
// перевыбор джойстика и его захват. Возврат 0, при id вне диапазона - 1
int32 SelectInputDevice(int32 id);
// Запись устройства ввода - геймпад
bool IsGamepadRecord(const InputDeviceRecord& record);
