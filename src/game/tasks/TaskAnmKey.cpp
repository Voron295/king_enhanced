#include "game/tasks/TaskAnmKey.h"

#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/core/TheGame.h"

TaskAnmKey::TaskAnmKey(TheGame* game, const char* key, int32 frameCount, double period)
    : Task(0, "anmkey") {
    mFrameCount = frameCount;
    mPeriod     = period;
    mTheGame    = game;
    mKeyBlock   = BlockContainer::FindBlockByName(nullptr, key);
    game->mTaskManager.Add(this);
}

void TaskAnmKey::Process() {
    const double cycles = mTheGame->mTimePassed / mPeriod;
    const double phase  = cycles - static_cast<int32>(cycles);
    BlockRef::SetActiveList(mKeyBlock, static_cast<int32>(phase * mFrameCount));
    Task::AddNodeToManager(1);
}
