#pragma once
#include "core/DoubleLinkedNode.h"

class TaskManager;

// Базовая задача планировщика (vtable 0x651EC8); подклассы переопределяют деструктор и Process.
class Task : public DoubleLinkedNode {
public:
    // mTaskId общий для задач частиц, капель, пыли и ветрового мусора
    enum : int {
        kTaskIdEffects = 0x62,
    };

    TaskManager* mTaskManager {}; // 0x0C
    int mRunCount {};             // 0x10 - счётчик прогонов (++ в ProcessGameTask)
    int mTaskId;                  // 0x14 - ключ tie-break сортировки расписания
    int mScheduledTick {};        // 0x18 - tasksCount узла в момент прогона (кадр/мс планирования)
    char* mName {};               // 0x1C

    // 0x5D3140
    Task(int taskId, const char* name);
    // 0x5D31F0
    ~Task() override;

    // Покадровая работа задачи; задача сама себя перепланирует.
    virtual void Process() {}
    // Задача - первая стадия отрисовки прохода: голова прохода
    // останавливается перед ней
    virtual bool IsDrawPoint() const { return false; }
    // 0x5D3330 - поставить разовый TaskNode (mode 2) в расписание.
    virtual void Activate(int delay);
    // 0x5D32B0 - поставить TaskNode деактивации (mode 1) в расписание.
    virtual void CreateNode(int delay);

    // 0x5D3250 - поставить обычный TaskNode (mode 0) в расписание.
    void AddNodeToManager(int delay);
    // 0x5D3310 - снять задачу из менеджера и обнулить back-ptr.
    void RemoveFromManager();
    // 0x5D33A0
    int IsScheduled();

private:
    // Создать узел из пула и поставить в расписание; при исчерпании пула - PrintTasks + LogError.
    void ScheduleNode(int delay, int mode);
};
