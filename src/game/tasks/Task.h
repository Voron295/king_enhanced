#pragma once
#include "core/common.h"
#include "game/tasks/TaskPhase.h"

#include <climits>

class TaskManager;

// Задача кадра (vtable 0x651EC8). Фазы, в которых она работает, объявляются в конструкторе:
// планировщик зовёт обработчик каждой объявленной фазы раз за кадр, пока задача активна.
// Новая задача неактивна до Start.
class Task {
public:
    TaskManager* mTaskManager {};
    int mRunCount {}; // число отработанных кадров после Start
    char* mName {};

    // 0x5D3140
    Task(const char* name, uint32 phases);
    // 0x5D31F0
    virtual ~Task();

    Task(const Task&)            = delete;
    Task& operator=(const Task&) = delete;

    virtual void OnFrameStart() {}
    virtual void OnPhysics() {}
    virtual void OnPostPhysics() {}
    virtual void OnWorld() {}
    virtual void OnCamera() {}
    virtual void OnEffects() {}
    virtual void OnPreBackground() {}
    virtual void OnRoom() {}
    virtual void OnPostRoom() {}
    virtual void OnPreForeground() {}
    virtual void OnPostForeground() {}
    virtual void OnPreLate() {}
    virtual void OnLate() {}

    // 0x5D3330 - работа со следующего кадра, счётчик кадров с нуля
    void Start();
    // 0x5D3250 - продолжение со следующего кадра
    void Resume();
    // Остановка до Resume или Start. Вызов из собственного обработчика не отменяет Resume,
    // пришедший в этом же кадре
    void Suspend();
    // 0x5D32B0 - удаление на следующем кадре, в свой черёд и без обработки
    void Destroy();
    // Удаление в этом кадре: в свой черёд, а если он прошёл - сразу после исполняемой задачи
    void DestroyNow();
    // 0x5D33A0
    bool IsActive() const { return mNextRunTick != kNever; }
    // 0x5D3310
    void RemoveFromManager();
    // Место среди задач своей фазы: больший порядок исполняется раньше, равный - в порядке
    // добавления в планировщик
    void SetOrder(int32 order);

private:
    friend class TaskManager;

    static constexpr int kNever = INT_MAX;

    uint32 mPhases;
    int32 mOrder {};
    int mNextRunTick {kNever};
    int mWakeTick {-1};
    int mRestartTick {kNever};
    int mDestroyTick {kNever};
    // Кадр, в котором планировщик уже дошёл до задачи, и его решение на этот кадр
    int mVisitTick {-1};
    bool mRunsThisTick {};
    bool mRunCountPending {};
};
