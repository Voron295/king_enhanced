#include "game/effects/blasts/TaskBenzoNotify.h"

#include "game/core/TheGame.h"
#include "game/tasks/TaskManager.h"

TaskBenzoNotify::TaskBenzoNotify(TheGame* game, int32 pumpId, BenzoPumpCallback callback, int32 benzoVrIndex, float delay)
    : Task("BenzoNotify", TaskPhase::kLate) {
    mElapsed      = 0.0f;
    mDelay        = delay;
    mPumpId       = pumpId;
    mCallback     = callback;
    mBenzoVrIndex = benzoVrIndex;
    mGame         = game;
    mGame->mTaskManager.Add(this);
    Task::Start();
}

TaskBenzoNotify::~TaskBenzoNotify() {
    if (mCallback) {
        CallBenzoPump(mCallback, mPumpId, 1, mBenzoVrIndex);
    }
}

void TaskBenzoNotify::OnLate() {
    // Сравнивается неокруглённая сумма
    const double elapsed = mGame->mGlobalRate + mElapsed;
    mElapsed             = static_cast<float>(elapsed);
    if (elapsed > mDelay) {
        Destroy();
    }
}
