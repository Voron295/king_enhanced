#pragma once
#include "game/tasks/Task.h"
#include "math/Vector3.h"

#include <stddef.h>

class TheGame;
class Vehicle;

// Callback цистерны: mode 0 - толчок от взрыва в точке localPoint (оси цистерны),
// mode 1 - потушить пожар
using TankBlowCallback = void (*)(const Vector3* localPoint, int32 mode, Vehicle* vehicle);

// 0x64D4C8 - взрыв цистерны: 14 точек рвутся по таймеру с шагом около 1.5 с,
// через 3 с разом загораются 12 очагов огня
class TaskBlowProcessTank : public Task {
public:
    int32 mBlowStarted[14] {};
    float mBlowTimes[14] {};     // i * 1.5 + разброс +-0.23
    Vector3 mBlowPoints[14];     // в осях цистерны
    int32 mBlowFrames[14] {};    // кадры после взрыва точки
    Vector3 mFirePoints[12];
    Vector3 mFireVelocities[12]; // в осях цистерны
    float mFireTime {3.0f};
    float mFiresStarted {};
    float mMaxBlowTime; // не читается
    float mEndTime;
    float mElapsed {};
    TheGame* mGame;
    Vehicle* mVehicle;
    TankBlowCallback mCallback;

    // 0x4DAFC0
    TaskBlowProcessTank(TheGame* game, Vehicle* vehicle, TankBlowCallback callback);

    // 0x4DB920
    void Process() override;

private:
    Vector3 ToWorld(const Vector3& local) const;
};

// 0x4BA1C0 - взрыв цистерны vehicle
TaskBlowProcessTank* CreateTankBlowTask(Vehicle* vehicle, TankBlowCallback callback);
