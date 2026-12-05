#include "game/effects/TaskDelayEff.h"

#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/blasts/DelayedEffect.h"

static const uint32 kDelayEffQueueCapacity = 255;

// TaskManager берётся из аргумента game: gTheGamePtr здесь ещё хранит указатель прошлой сессии
TaskDelayEff::TaskDelayEff(TheGame* game)
    : Task("DelayEff", TaskPhase::kPrepare) {
    mQueue = new DelayedEffect*[kDelayEffQueueCapacity]();
    mCount = 0;
    game->mTaskManager.Add(this);
    Task::Start();
}

TaskDelayEff::~TaskDelayEff() {
    if (gTaskDelayEff == this) {
        gTaskDelayEff = nullptr;
    }
    delete[] mQueue;
    mQueue = nullptr;
}

// Счётчик перечитывается на каждом шаге
void TaskDelayEff::OnPrepareFrame() {
    for (uint32 i = 0; i < static_cast<uint32>(mCount); ++i) {
        if (mQueue[i]) {
            mQueue[i]->Execute();
            delete mQueue[i];
        }
    }
    mCount = 0;
}
