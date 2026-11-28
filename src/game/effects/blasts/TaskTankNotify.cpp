#include "game/effects/blasts/TaskTankNotify.h"

#include "game/core/TheGame.h"
#include "game/tasks/TaskManager.h"
#include "game/vehicle/Vehicle.h"
#include "math/EngineAxes.h"

TaskTankNotify::TaskTankNotify(TheGame* game, TankBlowCallback callback, Vehicle* vehicle, float delay)
    : Task(0, "TankNotify") {
    mElapsed  = 0.0f;
    mDelay    = delay;
    mCallback = callback;
    mGame     = game;
    mVehicle  = vehicle;
    mGame->mTaskManager.Add(this);
    Task::Activate(1);
}

TaskTankNotify::~TaskTankNotify() {
    if (mCallback) {
        mCallback(&gZeroVector, 1, mVehicle);
    }
}

void TaskTankNotify::Process() {
    // Сравнивается неокруглённая сумма
    const double elapsed = mGame->mGlobalRate + mElapsed;
    mElapsed             = static_cast<float>(elapsed);
    if (elapsed > mDelay) {
        CreateNode(1);
    } else {
        AddNodeToManager(1);
    }
}
