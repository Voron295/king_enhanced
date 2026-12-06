#include "game/tasks/TaskTrfLights.h"

#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/core/TheGame.h"
#include "ui/menu/MenuControls.h"

TaskTrfLights* gTaskTrafficLights = nullptr; // 0x696358

// 0x4CE210. Оба блока ищутся по имени через gNamedResourceStorage, а не по дереву.
// Конструктор только регистрирует задачу; Start зовёт вызыватель.
TaskTrfLights::TaskTrfLights(TheGame* game, const char* key0, const char* key1)
    : Task("TRFLights", TaskPhase::kLate) {
    mTheGame = game;

    mLightBlock0 = BlockContainer::FindBlockByName(nullptr, key0);
    mLightBlock1 = BlockContainer::FindBlockByName(nullptr, key1);

    mTheGame->mTaskManager.Add(this);

    mLightsState = 0;
    mLightList0  = 0;
    mLightList1  = 3;
}

TaskTrfLights::~TaskTrfLights() {
    if (gTaskTrafficLights == this) {
        gTaskTrafficLights = nullptr;
    }
}

// 0x4CE2B0. Таблица фаз (phase = (int)(time * 0.4) % 12; blink = (int)(time + time) % 2):
//   0..3  : block0 <- 0         block1 <- 3          state 0
//   4     : block0 <- blink     block1 <- 3+(blink)  state 0   (мигание)
//   5     : block0 <- 2         block1 <- 5          state 0
//   6..9  : block0 <- 3         block1 <- 0          state 1
//   10    : block0 <- 3+(blink) block1 <- blink      state 1   (мигание)
//   11    : block0 <- 5         block1 <- 2          state 0
void TaskTrfLights::OnLate() {
    double time = mTheGame->mTimePassed;
    if (gMenuControls->GetRecordPlayState() == kReplayPlayback) {
        // В реплее время обязано приходить из записи, иначе воспроизведение недетерминировано.
        time = gTheGame->mReplayTimeMs * 0.001;
    }

    // Усечение к нулю; остаток от знакового деления на 12
    const int32 phase = static_cast<int32>(time * 0.4) % 12;

    if (phase < 4) {
        mLightsState = 0;
        mLightList0  = 0;
        mLightList1  = 3;
    } else if (phase == 4) {
        mLightsState      = 0;
        const int32 blink = static_cast<int32>(time + time) % 2;
        mLightList0       = blink;
        mLightList1       = blink != 0 ? 4 : 3;
    } else if (phase == 5) {
        mLightsState = 0;
        mLightList0  = 2;
        mLightList1  = 5;
    } else if (phase < 10) {
        mLightsState = 1;
        mLightList0  = 3;
        mLightList1  = 0;
    } else if (phase == 10) {
        mLightsState      = 1;
        const int32 blink = static_cast<int32>(time + time) % 2;
        mLightList0       = blink != 0 ? 4 : 3;
        mLightList1       = blink;
    } else {
        mLightsState = 0;
        mLightList0  = 5;
        mLightList1  = 2;
    }
}

void TaskTrfLights::ApplyToScene() {
    BlockRef::SetActiveList(mLightBlock0, mLightList0);
    BlockRef::SetActiveList(mLightBlock1, mLightList1);
}
