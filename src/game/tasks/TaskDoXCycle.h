#pragma once
#include "game/tasks/Task.h"

// 0x64BDF8 - задача X-цикла мира (vtable): каждый тик прогоняет updateWorld и перепланирует себя.
class TaskDoXCycle : public Task {
public:
    TaskDoXCycle()
        : Task(0, "doXCycle") {}

    // 0x483D10
    void Process() override;
};

// 0x483D30
void CreateXCycleTask();
