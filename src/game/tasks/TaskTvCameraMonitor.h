#pragma once
#include "game/tasks/Task.h"
#include "math/Matrix.h"

class GameModule;

// 0x650AB0 - задача "tvcameramonitor" (vtable). Заводит её MirrorObj::Rebuild рядом с
// TaskTvCamera, но по сути это сводный покадровый драйвер горячих клавиш и хозработ:
// скорость реплея, xpyramid, фары, заказы, пауза/карта/F1-F3/радио, быстрые сейв/лоад,
// сцепка, пейджер, заправка чужих машин, пересадка, износ, море, сетевой пакет погоды 0x3BB,
// звук прибоя, дождь по высоте, догрузка фона. Порядок шагов важен.
class TaskTvCameraMonitor : public Task {
public:
    TaskTvCameraMonitor();

    // 0x597A90
    void OnService() override;
    // Шаги, которым нужна камера кадра: море и фон по её комнате, угол обзора
    void OnView() override;
};

// 0x6F34D0 - GameModule комнаты, для которой морской сегмент уже взведён (память морской
// фазы между кадрами). Читает только морская фаза.
inline GameModule* gLastSeaModule = nullptr;

// 0x675D38 - тик TaskManager, на котором машину перенесли в другое место (спавн по имени,
// смена машины в меню, приёмник реплея); через два тика монитор догружает фон и
// перевыбирает окружение.
inline int32 gEnvRefreshTick = -1;

// Запись сообщения реплея 0x3BE (0x78 байт) - пересадка камеры на машину: mModuleName -
// модуль машины, mRoomName - комната, mPose - матрица комнаты; mObjId приёмник не читает.
struct VehicleSwitchRecord {
    int32 mVrId;          // 0x00
    char mModuleName[32]; // 0x04
    char mRoomName[32];   // 0x24
    Matrix mPose;         // 0x44
    int32 mObjId;         // 0x74
};
VALIDATE_SIZE(VehicleSwitchRecord, 0x78);

// 0x56FA70 - записать в реплей пересадку на машину; только при записи
void SendVehicleSwitchRecord(int32 vrId, int32 objId, const char* moduleName, const char* roomName, const Matrix& pose);
