#include "game/tasks/Task.h"

#include "core/Log.h"
#include "game/core/Pool.h"
#include "game/tasks/TaskManager.h"
#include "game/tasks/TaskNode.h"

// 0x5D3140
Task::Task(int taskId, const char* name)
    : mTaskId(taskId) {
    if (name) {
        mName = static_cast<char*>(::operator new(strlen(name) + 1));
        strcpy(mName, name);
    }
}

// 0x5D31F0
Task::~Task() {
    RemoveFromManager();
    if (mName) {
        ::operator delete(mName);
    }
}

// При исчерпании пула new даёт nullptr, и AppendTaskNode его пропускает.
void Task::ScheduleNode(int delay, int mode) {
    if (!mTaskManager) {
        return;
    }
    TaskNode* node = new TaskNode(this, delay, mode);
    if (!node) {
        mTaskManager->PrintTasks();
        LogError("Not enough blocks in user-defined heap for Task's activation");
    }
    mTaskManager->AppendTaskNode(node);
}

void Task::AddNodeToManager(int delay) {
    ScheduleNode(delay, 0);
} // 0x5D3250
void Task::CreateNode(int delay) {
    ScheduleNode(delay, 1);
} // 0x5D32B0
void Task::Activate(int delay) {
    ScheduleNode(delay, 2);
} // 0x5D3330

// 0x5D3310
void Task::RemoveFromManager() {
    if (mTaskManager) {
        mTaskManager->RemoveTaskFully(this);
    }
    mTaskManager = nullptr;
}

int Task::IsScheduled() {
    if (!mTaskManager) {
        return 0;
    }
    return mTaskManager->HasTask(this);
}
