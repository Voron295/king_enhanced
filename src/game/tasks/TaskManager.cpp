#include "game/tasks/TaskManager.h"

#include "core/Log.h"
#include "game/core/Pool.h"

// Пул task-узлов на 500 узлов.
Pool<TaskNode> gTaskNodePool(500);

// Задача, исполняемая прямо сейчас (гард от само-detach).
static Task* gCurrentTask = nullptr; // 0x720138

// Снять все узлы после головы (голова - якорь InsertAfter) и разрушить каждый.
static void DrainAfterHead(DoubleLinkedNode* head) {
    for (DoubleLinkedNode* n = head->mNext; n; n = head->mNext) {
        n->Remove();
        delete n;
    }
}

// 0x5D33C0
TaskManager::~TaskManager() {
    Clear();
}

// Идемпотентно, зовётся и в конце сессии.
void TaskManager::Clear() {
    mTickCount = 0;

    // Очередь расписания по кадрам
    if (mFrameQueue) {
        DrainAfterHead(mFrameQueue);
        delete mFrameQueue;
        mFrameQueue = nullptr;
    }

    // Очередь расписания по времени; голова обязана принадлежать пулу
    if (mTimedQueue) {
        DrainAfterHead(mTimedQueue);
        if (!gTaskNodePool.IsUsed(mTimedQueue)) {
            LogError("incorrect release task");
        }
        delete mTimedQueue;
        mTimedQueue = nullptr;
    }

    // Список владения задачами; узлы - сами Task (куча)
    if (mOwnedTasks) {
        DrainAfterHead(mOwnedTasks);
        delete mOwnedTasks;
        mOwnedTasks = nullptr;
    }
}

// 0x5D3800 - прошедшее время в мс (ключ очереди mTimedQueue)
int TaskManager::TimePassedMs() {
    return mTimePassed ? static_cast<int>(*mTimePassed * 1000.0) : 0;
}

// 0x5D37B0 - per-frame драйвер: прогнать готовые задачи обеих очередей, ++кадр
int TaskManager::Tick() {
    while (mFrameQueue && mFrameQueue->mScheduledTick <= mTickCount) {
        ProcessGameTask(mFrameQueue);
    }
    while (mTimedQueue && mTimedQueue->mScheduledTick <= TimePassedMs()) {
        ProcessGameTask(mTimedQueue);
    }
    return ++mTickCount;
}

void TaskManager::RunHead() {
    while (mFrameQueue && mFrameQueue->mScheduledTick <= mTickCount && !(mFrameQueue->mTask && mFrameQueue->mTask->IsDrawPoint())) {
        ProcessGameTask(mFrameQueue);
    }
}

int TaskManager::RunTail() {
    while (mFrameQueue && mFrameQueue->mScheduledTick <= mTickCount) {
        ProcessGameTask(mFrameQueue);
    }
    while (mTimedQueue && mTimedQueue->mScheduledTick <= TimePassedMs()) {
        ProcessGameTask(mTimedQueue);
    }
    return ++mTickCount;
}

// 0x5D3820 - выполнить один узел расписания по его режиму (mMode)
void TaskManager::ProcessGameTask(TaskNode* node) {
    Task* task = node->mTask;
    if (!task) {
        return;
    }
    task->mScheduledTick = node->mScheduledTick;

    if (node->mMode == 0) {
        // обычный тик
        gCurrentTask = task;
        if (!gTaskNodePool.IsUsed(node)) {
            LogError("incorrect request to task");
        }
        // Дамп задач (BEGIN/END TASK -> state.dump) по mTaskDumpEnabled не реализован.
        task->Process();
        gCurrentTask = nullptr;
        if (!gTaskNodePool.IsUsed(node)) {
            LogError("incorrect request to task(1)");
        }
        ++task->mRunCount;
        RemoveTaskNode(node);
        delete node;
    } else if (node->mMode == 2) {
        // разовая активация
        task->mRunCount = 0;
        task->Process();
        ++task->mRunCount;
        RemoveTaskNode(node);
        delete node;
    } else {
        // деактивация (mode 1): снять задачу целиком (её узлы разрушит DetachTask)
        // и разрушить саму задачу
        RemoveTaskFully(task);
        delete task;
    }
}

// 0x5D39C0 - снять узел из очереди расписания (продвигает голову mFrameQueue/mTimedQueue)
void TaskManager::RemoveTaskNode(TaskNode* node) {
    if (node == mFrameQueue) {
        mFrameQueue = static_cast<TaskNode*>(node->mNext);
    } else if (node == mTimedQueue) {
        mTimedQueue = static_cast<TaskNode*>(node->mNext);
    } else {
        node->Remove();
        return;
    }
    // Голова продвинута - отцепить преемника от снятого узла
    if (node->mNext) {
        node->mNext->mPrev = nullptr;
    }
}

// 0x5D3510 - снять задачу целиком: из расписания (DetachTask) + из списка
// владения + обнулить back-ptr задачи
void TaskManager::RemoveTaskFully(Task* task) {
    DetachTask(task);
    if (task == mOwnedTasks) {
        mOwnedTasks = static_cast<Task*>(task->mNext);
        if (task->mNext) {
            task->mNext->mPrev = nullptr;
        }
    } else {
        task->Remove();
    }
    task->mTaskManager = nullptr;
}

// 0x5D36F0 - снять из расписания все узлы, ссылающиеся на задачу
void TaskManager::DetachTask(Task* task) {
    if (gCurrentTask == task) {
        LogError("Error in detach of the task");
    }
    for (TaskNode* n = mFrameQueue; n;) {
        TaskNode* next = static_cast<TaskNode*>(n->mNext);
        if (n->mTask == task) {
            RemoveTaskNode(n);
            delete n;
        }
        n = next;
    }
    for (TaskNode* n = mTimedQueue; n;) {
        TaskNode* next = static_cast<TaskNode*>(n->mNext);
        if (n->mTask == task) {
            RemoveTaskNode(n);
            delete n;
        }
        n = next;
    }
}

// 0x5D3780 - сколько узлов расписания ссылаются на задачу
int TaskManager::HasTask(Task* task) {
    int count = 0;
    for (TaskNode* n = mFrameQueue; n; n = static_cast<TaskNode*>(n->mNext)) {
        if (n->mTask == task) {
            ++count;
        }
    }
    return count;
}

// 0x5D35C0 - вставка узла в mFrameQueue. delay -> абсолютный кадр (+= mTickCount); дубль
// (тот же task+tick+mode) разрушается; порядок - mScheduledTick по возрастанию, при равенстве
// mTaskId по убыванию.
void TaskManager::AppendTaskNode(TaskNode* node) {
    if (!node || !node->mTask) {
        return;
    }
    node->mScheduledTick += mTickCount;

    TaskNode* cur = mFrameQueue;
    if (!cur) {
        mFrameQueue = node;
        return;
    }

    // Дедуп: узел с тем же (task, tick, mode) уже в очереди
    do {
        if (cur->mTask == node->mTask &&
            cur->mScheduledTick == node->mScheduledTick &&
            cur->mMode == node->mMode) {
            delete node;
            return;
        }
        cur = static_cast<TaskNode*>(cur->mNext);
    } while (cur);

    // Вставка перед головой, если узел раньше по (tick, tie-break id)
    TaskNode* head = mFrameQueue;
    if (head->mScheduledTick > node->mScheduledTick ||
        (head->mScheduledTick == node->mScheduledTick &&
            head->mTask->mTaskId < node->mTask->mTaskId)) {
        node->mNext = head;
        head->mPrev = node;
        mFrameQueue = node;
        return;
    }

    // Промотать до последнего узла с tick < нашего
    TaskNode* pos = head;
    if (pos->mNext) {
        do {
            if (static_cast<TaskNode*>(pos->mNext)->mScheduledTick >= node->mScheduledTick) {
                break;
            }
            pos = static_cast<TaskNode*>(pos->mNext);
        } while (pos->mNext);
    }
    // Среди равного tick - промотать пока id следующего > нашего (порядок id убыв.)
    for (; pos->mNext; pos = static_cast<TaskNode*>(pos->mNext)) {
        TaskNode* nx = static_cast<TaskNode*>(pos->mNext);
        if (nx->mScheduledTick != node->mScheduledTick) {
            break;
        }
        if (nx->mTask->mTaskId <= node->mTask->mTaskId) {
            break;
        }
    }
    node->InsertAfter(pos);
}

// 0x5D34D0 - добавить задачу в список владения mOwnedTasks (InsertAfter головы)
Task* TaskManager::Add(Task* task) {
    if (task->mTaskManager) {
        LogError("TaskManager::add(Task*t) used twice");
    }
    task->mTaskManager = this;
    if (mOwnedTasks) {
        return static_cast<Task*>(task->InsertAfter(mOwnedTasks));
    }
    mOwnedTasks = task;
    return nullptr;
}

// 0x5D3590 - дамп очереди mFrameQueue в лог (error-путь исчерпания пула узлов)
void TaskManager::PrintTasks() {
    for (TaskNode* n = mFrameQueue; n; n = static_cast<TaskNode*>(n->mNext)) {
        WriteDebugWarning(n->mTask->mName, n->mMode);
    }
}
