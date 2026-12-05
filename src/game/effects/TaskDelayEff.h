#pragma once
#include "game/tasks/Task.h"

class DelayedEffect;
class TheGame;

// 0x64C2D8 - очередь отложенных эффектов кадра: OnPrepareFrame исполняет каждую запись
// и освобождает её
class TaskDelayEff : public Task {
public:
    DelayedEffect** mQueue; // 255 слотов
    int32 mCount;

    // Регистрация в TaskManager и Start - часть конструктора
    explicit TaskDelayEff(TheGame* game);
    // 0x4BA170 - освобождает буфер очереди, записи в нём не трогает
    ~TaskDelayEff() override;

    // 0x4BA100
    void OnPrepareFrame() override;
};
