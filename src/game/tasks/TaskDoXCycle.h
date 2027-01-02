#pragma once
#include "game/tasks/Task.h"

// 0x64BDF8 - задача X-цикла мира (vtable): каждый тик прогоняет updateWorld.
class TaskDoXCycle : public Task {
public:
    TaskDoXCycle()
        : Task("doXCycle", TaskPhase::kLate) {}

    // 0x483D10
    void OnLate() override;
};

// 0x483D30
void CreateXCycleTask();
