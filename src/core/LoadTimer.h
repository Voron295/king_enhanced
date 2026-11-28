#pragma once
#include "core/common.h"

// Счётчики загрузки: только копят числа и время, на результаты загрузки не влияют.
// Время - в тиках QueryPerformanceCounter.
struct LoadCounters {
    int32 mRouteSearches;  // SearchRouteDijkstra с полным поиском
    int32 mRouteCacheHits; // ответ из таблиц маршрутов
    int32 mRouteTrivial;   // начало и конец в одном узле
    int64 mRouteTicks;
    int32 mPositionIdFromV;
    int32 mLoadingBarCalls;
    int32 mLoadingBarFlips;
    int64 mFlipTicks;
};

extern LoadCounters gLoadCounters;

// Замер фазы загрузки игры. Сессия замеров открывается на старте игры из меню и
// по её закрытию дописывается в load_times.log рабочего каталога; вне сессии
// таймер ничего не записывает. Имя фазы должно жить до закрытия сессии
// (строковый литерал).
class LoadTimer {
public:
    explicit LoadTimer(const char* name);
    ~LoadTimer();
    LoadTimer(const LoadTimer&)            = delete;
    LoadTimer& operator=(const LoadTimer&) = delete;

    static int64 Now();
    static double ToMs(int64 ticks);

    static void BeginSession(const char* kind);
    static void EndSession();
    static bool IsSessionOpen();

    // Закончить фазу раньше конца блока; повторный вызов ничего не делает
    void Stop();

private:
    int32 mIndex {-1};
    uint32 mSession;
    int64 mStart {};
};

// Время блока прибавляется к счётчику
class LoadTickAccumulator {
public:
    explicit LoadTickAccumulator(int64& total)
        : mTotal(total), mStart(LoadTimer::Now()) {}
    ~LoadTickAccumulator() { mTotal += LoadTimer::Now() - mStart; }
    LoadTickAccumulator(const LoadTickAccumulator&)            = delete;
    LoadTickAccumulator& operator=(const LoadTickAccumulator&) = delete;

private:
    int64& mTotal;
    int64 mStart;
};
