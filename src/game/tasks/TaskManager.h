#pragma once
#include "game/core/Pool.h"
#include "game/tasks/Task.h"
#include "game/tasks/TaskNode.h"

extern Pool<TaskNode> gTaskNodePool;

class TaskManager {
public:
    int mTickCount;        // 0x00 - счётчик кадров/тиков (тайм-база планировщика); читается движком света
    Task* mOwnedTasks;     // 0x04 - список владения всеми живыми Task (add/detach/dtor)
    TaskNode* mTimedQueue; // 0x08 - очередь расписания по времени (ключ = мс, TimePassedMs)
    TaskNode* mFrameQueue; // 0x0C - очередь расписания по кадрам (ключ = mTickCount)
    int mTaskDumpEnabled;  // 0x14 - DEBUG-флаг дампа задач в state.dump
    double* mTimePassed;   // 0x18 - указатель на время кадра в секундах (*1000 = мс)

    // 0x5D33C0 - разрушить все 3 списка задач. Идемпотентно; зовётся и в конце игровой сессии,
    // чтобы следующий заезд стартовал с пустым расписанием.
    void Clear();
    ~TaskManager();

    // --- per-frame драйвер задач ---
    // 0x5D37B0 - прогнать готовые задачи очередей, ++mTickCount; возвращает новый mTickCount.
    int Tick();
    // Прогон Tick по частям для фиксированного шага расчёта. Голова - готовые задачи
    // кадровой очереди до точки отрисовки, хвост - остаток кадровой
    // очереди, очередь по времени и ++mTickCount. Голова и хвост подряд - это Tick
    void RunHead();
    int RunTail();
    // 0x5D3820 - выполнить один узел расписания по его режиму (TaskNode::mMode).
    void ProcessGameTask(TaskNode* node);
    // 0x5D39C0 - снять узел из очереди расписания (продвигает голову mFrameQueue/mTimedQueue).
    void RemoveTaskNode(TaskNode* node);
    // 0x5D3510 - снять задачу полностью: из расписания + из списка владения + обнулить back-ptr.
    void RemoveTaskFully(Task* task);
    // 0x5D36F0 - снять из расписания все узлы, ссылающиеся на задачу.
    void DetachTask(Task* task);
    // 0x5D3780 - сколько узлов расписания ссылаются на задачу.
    int HasTask(Task* task);

    // --- enqueue ---
    // 0x5D35C0 - вставить узел в mFrameQueue: по mScheduledTick (возр.), при равенстве по mTaskId
    // (убыв.); дубль (task+tick+mode) разрушается.
    void AppendTaskNode(TaskNode* node);
    // 0x5D34D0 - добавить задачу в список владения mOwnedTasks.
    Task* Add(Task* task);
    // 0x5D3590 - дамп очереди mFrameQueue в лог (error-путь исчерпания пула узлов).
    void PrintTasks();

private:
    // 0x5D3800 - прошедшее время в мс (ключ очереди mTimedQueue) из *mTimePassed.
    int TimePassedMs();
};
