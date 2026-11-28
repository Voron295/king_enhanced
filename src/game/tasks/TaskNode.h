#pragma once
#include "core/DoubleLinkedNode.h"

#include <cstddef>

class Task;

// Узел расписания задач, живёт в пуле gTaskNodePool. Режим (mMode): 0 обычный тик,
// 1 деактивация, 2 разовая.
struct TaskNode : public DoubleLinkedNode {
    Task* mTask;        // 0x0C - задача, которую запускает узел
    int mScheduledTick; // 0x10 - абсолютный кадр/мс запуска (ключ очереди расписания)
    int mMode;          // 0x14 - режим: 0 обычный тик, 1 деактивация, 2 разовая активация

    TaskNode(Task* task, int scheduledTick, int mode)
        : mTask(task), mScheduledTick(scheduledTick), mMode(mode) {}

    // Узлы живут в пуле gTaskNodePool: new/delete идут в пул, не в кучу.
    // noexcept -> при исчерпании пула new даёт nullptr (без вызова ctor).
    static void* operator new(size_t) noexcept;
    static void operator delete(void* p) noexcept;
};
