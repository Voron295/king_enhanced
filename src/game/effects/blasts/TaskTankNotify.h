#pragma once
#include "core/common.h"
#include "game/effects/blasts/TaskBlowProcessTank.h"
#include "game/tasks/Task.h"

class TheGame;
class Vehicle;

// 0x64D4EC - отложенное тушение цистерны: через delay секунд задача гаснет,
// и деструктор зовёт callback в режиме 1
class TaskTankNotify : public Task {
public:
    TankBlowCallback mCallback;
    Vehicle* mVehicle;
    TheGame* mGame;
    float mElapsed;
    float mDelay;

    // 0x4DBEE0
    TaskTankNotify(TheGame* game, TankBlowCallback callback, Vehicle* vehicle, float delay);
    // 0x4DBFB0
    ~TaskTankNotify() override;

    // 0x4DBF60
    void Process() override;
};
