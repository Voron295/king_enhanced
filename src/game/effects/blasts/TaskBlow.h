#pragma once
#include "game/tasks/Task.h"
#include "math/Vector3.h"

#include <stddef.h>

class TheGame;

// 0x64D404 - взрыв: при рождении десять очагов огня TaskFire, осколки и звук "blowkapot3",
// затем ещё по огню за кадр 0.3 секунды
class TaskBlow : public Task {
public:
    TheGame* mGame;
    Vector3 mPos;
    float mElapsed;

    // 0x4D94E0
    TaskBlow(TheGame* game, const Vector3* pos);

    // 0x4D9940
    void OnPostPhysics() override;
};

// 0x4BC630 - взрыв в точке pos; второй аргумент не читается
void InitTaskBlow(Vector3* pos, int32 unused);
