#include "game/tasks/Task.h"

#include "game/tasks/TaskManager.h"

#include <cstring>

// 0x5D3140
Task::Task(const char* name, uint32 phases)
    : mPhases(phases) {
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

// 0x5D3330
void Task::Start() {
    if (!mTaskManager) {
        return;
    }
    Resume();
    mRestartTick = mTaskManager->mTickCount + 1;
}

// 0x5D3250
void Task::Resume() {
    if (!mTaskManager) {
        return;
    }
    const int next = mTaskManager->mTickCount + 1;
    mWakeTick      = next;
    if (mNextRunTick > next) {
        mNextRunTick = next;
    }
}

void Task::Suspend() {
    if (!mTaskManager) {
        return;
    }
    const bool wakePending = mTaskManager->IsRunning(this) && mWakeTick > mTaskManager->mTickCount;
    mNextRunTick           = wakePending ? mWakeTick : kNever;
}

// 0x5D32B0
void Task::Destroy() {
    if (!mTaskManager) {
        return;
    }
    const int next = mTaskManager->mTickCount + 1;
    if (mDestroyTick > next) {
        mDestroyTick = next;
    }
}

void Task::DestroyNow() {
    if (mTaskManager) {
        mTaskManager->DestroyNow(this);
    }
}

void Task::SetOrder(int32 order) {
    mOrder = order;
    if (mTaskManager) {
        mTaskManager->Reposition(this);
    }
}

// 0x5D3310
void Task::RemoveFromManager() {
    if (mTaskManager) {
        mTaskManager->Remove(this);
    }
    mTaskManager = nullptr;
}
