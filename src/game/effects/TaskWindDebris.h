#pragma once
#include "core/common.h"
#include "game/tasks/Task.h"

class TheGame;

// 0x64C90C - каждый кадр перекрашивает слот 249 палитры (серый осколков crPart)
// и под ветер выбрасывает мусор перед колесом машины игрока: в ясную погоду листья и пыль,
// в непогоду мокрый мусор
class TaskWindDebris : public Task {
public:
    // 0x4C9AD0
    TaskWindDebris(TheGame* game);
    // 0x4C9B60
    ~TaskWindDebris() override;
    // 0x4C9B70
    void OnPrepareFrame() override;

private:
    TheGame* mTheGame;
};
