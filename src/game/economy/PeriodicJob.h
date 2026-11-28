#pragma once
#include "core/common.h"
#include "game/economy/JobScheduler.h"

#include <list>

// Планировщик периодических job'ов AI-мира. Цепочка вызова:
//   TaskManager -> TaskDoXCycle::Process
//               -> updateWorld            (взводит mPending, тикает мир)
//               -> JobScheduler::RunDueJob
//
// За один тик исполняется ровно один созревший job: драйвер линейно ищет
// первый элемент с `GetAiGameTime() > mNextTime`, вынимает его из списка,
// вызывает, сдвигает время и либо удаляет (одноразовый), либо вставляет назад.

// Периодический job (vtable 0x64B920). Наследник ObstaclesJob после вызова mFn
// перевыбирает себе случайный период и публикует время следующего запуска.
class PeriodicJob {
public:
    // Биты mFlags
    enum : int {
        kFlagOneShot = 0x1 // после запуска delete
    };

    int mFlags {};
    double mNextTime {};  // время следующего запуска (шкала GetGameTime)
    double mPeriod {};    // период, секунды игрового времени
    const char* mName {}; // имя для state-dump'а
    void (*mFn)() {};     // тело job'а

    // 0x4358B0 - mFlags = 0, mNextTime = GetAiGameTime(), остальное из аргументов.
    PeriodicJob(void (*fn)(), double period, const char* name);

    // 0x4358F0 - выполнить тело. У наследника переопределён.
    virtual void Run();
    // Задачи удаляются по указателю на базу
    virtual ~PeriodicJob() = default;
};

// 0x68D128 - время следующего запуска ObstaclesJob (сохраняется в сейв).
inline double gObstaclesNextTime = 0.0;

// 0x401000 - игровое время AI-мира в секундах (кэш, который updateWorld
// обновляет из TheGame::mTimePassed). Не путать с GameTimeMs() - там
// миллисекунды кадрового таймера.
double GetAiGameTime();

// 0x68A840 - кэш TheGame::mTimePassed
extern double gAiTimeCache;
