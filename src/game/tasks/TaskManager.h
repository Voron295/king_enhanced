#pragma once
#include "game/tasks/Task.h"

#include <vector>

// Планировщик задач кадра. Владеет добавленными задачами. Задачи одной фазы исполняются по
// убыванию Task::SetOrder, при равном порядке - в порядке добавления.
class TaskManager {
public:
    int mTickCount {}; // 0x00 - номер кадра сессии

    ~TaskManager();

    // 0x5D33C0 - удалить все задачи и обнулить номер кадра. Идемпотентно
    void Clear();
    // 0x5D34D0
    void Add(Task* task);
    // 0x5D3510 - снять задачу, не удаляя её
    void Remove(Task* task);

    // Обработчики одной фазы у всех активных задач. Задачи, чей срок удаления подошёл,
    // удаляются здесь же, в свой черёд
    void RunPhase(uint32 phase);
    // 0x5D37B0 - конец кадра; возвращает новый номер кадра
    int EndTick();

    bool IsRunning(const Task* task) const { return mCurrent == task; }
    void DestroyNow(Task* task);
    // Переставить задачу в списках фаз после смены её порядка
    void Reposition(Task* task);

private:
    // Решение на кадр принимается при первом обращении к задаче в этом кадре
    bool PrepareTask(Task* task);
    void FlushDestroyQueue();
    void ClearPhaseSlots(Task* task);
    void PlacePending();

    std::vector<Task*> mTasks;
    std::vector<Task*> mPhaseTasks[TaskPhase::kCount];
    std::vector<Task*> mDestroyQueue;
    // Задачи, ждущие места в списках фаз: пока список обходится, вставлять в него нельзя
    std::vector<Task*> mPending;
    Task* mCurrent {};
    bool mIterating {};
    // Снятые задачи оставляют в списках пустые ячейки: списки уплотняются в конце кадра
    bool mHasHoles {};
};
