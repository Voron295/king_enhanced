#pragma once
#include "core/common.h"
#include "game/economy/PeriodicJob.h"

// Наследник "ObstaclesTask" (vtable 0x64B908): единственный job, который сам
// себе перевыбирает период после каждого запуска.
class ObstaclesJob : public PeriodicJob {
public:
    ObstaclesJob(void (*fn)(), double period, const char* name)
        : PeriodicJob(fn, period, name) {}

    // Слот 0: mFn(); период = ran3 % 300 + 600; опубликовать mNextTime в
    // gObstaclesNextTime.
    void Run() override;
};
