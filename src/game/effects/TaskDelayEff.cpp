#include "game/effects/TaskDelayEff.h"

#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/blasts/DelayedEffect.h"

static const uint32 kDelayEffQueueCapacity = 255;

// TaskManager берётся из аргумента game: gTheGamePtr здесь ещё хранит указатель прошлой сессии
TaskDelayEff::TaskDelayEff(TheGame* game)
    : Task(20, "DelayEff") {
    mQueue = new DelayedEffect*[kDelayEffQueueCapacity]();
    mCount = 0;
    game->mTaskManager.Add(this);
    Task::Activate(1);
}

TaskDelayEff::~TaskDelayEff() {
    if (gTaskDelayEff == this) {
        gTaskDelayEff = nullptr;
    }
    delete[] mQueue;
    mQueue = nullptr;
}

// Счётчик перечитывается на каждом шаге
void TaskDelayEff::Process() {
    for (uint32 i = 0; i < static_cast<uint32>(mCount); ++i) {
        if (mQueue[i]) {
            mQueue[i]->Execute();
            delete mQueue[i];
        }
    }
    mCount = 0;
    AddNodeToManager(1);
}
