#pragma once
#include "core/common.h"
#include "game/effects/blasts/TaskBlowBenzo.h"
#include "game/tasks/Task.h"

class ItemBenzo;
class TheGame;

// 0x64D530 - отложенная пометка "колонка сгорела": через delay секунд задача гаснет,
// и деструктор зовёт callback в режиме 1
class TaskBenzoNotify : public Task {
public:
    BenzoPumpCallback mCallback;
    ItemBenzo* mBenzo;
    int32 mPumpId;
    TheGame* mGame;
    float mElapsed;
    float mDelay;

    // 0x4DC800
    TaskBenzoNotify(TheGame* game, int32 pumpId, BenzoPumpCallback callback, ItemBenzo* benzo, float delay);
    // 0x4DC8E0
    ~TaskBenzoNotify() override;

    // 0x4DC890
    void Process() override;
};
