#include "game/economy/ObstaclesJob.h"

#include "game/core/Ran3.h"

// 0x435900 - тело, затем новый случайный период 600..899 и публикация времени
// следующего запуска в глобал (уходит в сейв).
void ObstaclesJob::Run() {
    mFn();
    mPeriod            = static_cast<double>(gAiRan3.Next() % 300u + 600);
    gObstaclesNextTime = mNextTime;
}
