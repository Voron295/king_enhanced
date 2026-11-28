#pragma once
#include "game/tasks/Task.h"

class BlockBase;
class TheGame;

// 0x6512A0 - циклическая анимация блока-ссылки (vtable): номер активного подсписка - доля
// текущего периода игрового времени, умноженная на число кадров.
class TaskAnmKey : public Task {
public:
    // 0x5A3D80. Id задачи - 0; Activate зовёт вызыватель.
    TaskAnmKey(TheGame* game, const char* key, int32 frameCount, double period);

    // 0x5A3E10
    void Process() override;

private:
    TheGame* mTheGame;    // 0x20
    BlockBase* mKeyBlock; // 0x24 - блок-ссылка по имени key
    int32 mFrameCount;    // 0x28
    double mPeriod;       // 0x30 - длина цикла в секундах игрового времени
};
