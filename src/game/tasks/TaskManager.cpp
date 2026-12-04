#include "game/tasks/TaskManager.h"

#include "core/Log.h"

#include <algorithm>

namespace {

using PhaseHandler = void (Task::*)();

const PhaseHandler kPhaseHandlers[TaskPhase::kCount] = {
    &Task::OnFrameStart,
    &Task::OnPhysics,
    &Task::OnPostPhysics,
    &Task::OnWorld,
    &Task::OnCamera,
    &Task::OnEffects,
    &Task::OnPreBackground,
    &Task::OnRoom,
    &Task::OnPostRoom,
    &Task::OnPreForeground,
    &Task::OnPostForeground,
    &Task::OnPreLate,
    &Task::OnLate,
};

uint32 PhaseIndex(uint32 phase) {
    for (uint32 i = 0; i < TaskPhase::kCount; ++i) {
        if (phase == BIT(i)) {
            return i;
        }
    }
    LogError("TaskManager: unknown phase");
}

void EraseHoles(std::vector<Task*>& tasks) {
    tasks.erase(std::remove(tasks.begin(), tasks.end(), nullptr), tasks.end());
}

} // namespace

TaskManager::~TaskManager() {
    Clear();
}

// 0x5D33C0 - задачи удаляются в порядке, обратном добавлению
void TaskManager::Clear() {
    mTickCount = 0;
    mDestroyQueue.clear();
    mPending.clear();
    for (std::vector<Task*>& tasks : mPhaseTasks) {
        tasks.clear();
    }
    // Деструктор задачи может удалить или добавить другую задачу
    while (!mTasks.empty()) {
        Task* const task = mTasks.back();
        mTasks.pop_back();
        delete task;
    }
    mHasHoles = false;
}

// 0x5D34D0
void TaskManager::Add(Task* task) {
    if (task->mTaskManager) {
        LogError("TaskManager::add(Task*t) used twice");
    }
    task->mTaskManager = this;
    mTasks.push_back(task);
    mPending.push_back(task);
    PlacePending();
}

void TaskManager::Reposition(Task* task) {
    if (std::find(mPending.begin(), mPending.end(), task) == mPending.end()) {
        ClearPhaseSlots(task);
        mPending.push_back(task);
    }
    PlacePending();
}

// Списки могут обходиться прямо сейчас, поэтому ячейка обнуляется, а не вынимается
void TaskManager::ClearPhaseSlots(Task* task) {
    for (uint32 i = 0; i < TaskPhase::kCount; ++i) {
        if ((task->mPhases & BIT(i)) == 0) {
            continue;
        }
        std::vector<Task*>& tasks = mPhaseTasks[i];
        const auto it             = std::find(tasks.begin(), tasks.end(), task);
        if (it != tasks.end()) {
            *it       = nullptr;
            mHasHoles = true;
        }
    }
}

void TaskManager::PlacePending() {
    if (mIterating) {
        return;
    }
    for (Task* const task : mPending) {
        for (uint32 i = 0; i < TaskPhase::kCount; ++i) {
            if ((task->mPhases & BIT(i)) == 0) {
                continue;
            }
            std::vector<Task*>& tasks = mPhaseTasks[i];
            const auto before         = std::find_if(tasks.begin(), tasks.end(), [task](const Task* other) {
                return other && other->mOrder < task->mOrder;
            });
            tasks.insert(before, task);
        }
    }
    mPending.clear();
}

// 0x5D3510
void TaskManager::Remove(Task* task) {
    if (mCurrent == task) {
        LogError("Error in detach of the task");
    }
    const auto it = std::find(mTasks.begin(), mTasks.end(), task);
    if (it != mTasks.end()) {
        *it       = nullptr;
        mHasHoles = true;
    }
    ClearPhaseSlots(task);
    mDestroyQueue.erase(std::remove(mDestroyQueue.begin(), mDestroyQueue.end(), task), mDestroyQueue.end());
    mPending.erase(std::remove(mPending.begin(), mPending.end(), task), mPending.end());
    task->mTaskManager = nullptr;
}

bool TaskManager::PrepareTask(Task* task) {
    if (task->mVisitTick == mTickCount) {
        return task->mRunsThisTick;
    }
    task->mVisitTick = mTickCount;
    if (task->mDestroyTick <= mTickCount) {
        delete task;
        return false;
    }
    task->mRunsThisTick = task->mNextRunTick <= mTickCount;
    if (task->mRunsThisTick) {
        // Задача периодическая: следующий кадр назначен заранее, Suspend его снимает
        task->mNextRunTick = mTickCount + 1;
        if (task->mRestartTick <= mTickCount) {
            task->mRestartTick = Task::kNever;
            task->mRunCount    = 0;
        }
        task->mRunCountPending = true;
    }
    return task->mRunsThisTick;
}

void TaskManager::RunPhase(uint32 phase) {
    const uint32 index         = PhaseIndex(phase);
    const PhaseHandler handler = kPhaseHandlers[index];
    FlushDestroyQueue();
    PlacePending();
    // Обработчик может добавлять и снимать задачи: снятые оставляют пустую ячейку, новые
    // ждут конца обхода
    std::vector<Task*>& tasks = mPhaseTasks[index];
    mIterating                = true;
    for (size_t i = 0; i < tasks.size(); ++i) {
        Task* const task = tasks[i];
        if (!task || !PrepareTask(task)) {
            continue;
        }
        mCurrent = task;
        (task->*handler)();
        mCurrent = nullptr;
        if (task->mRunCountPending) {
            task->mRunCountPending = false;
            ++task->mRunCount;
        }
        FlushDestroyQueue();
    }
    mIterating = false;
    PlacePending();
}

// 0x5D37B0
int TaskManager::EndTick() {
    FlushDestroyQueue();
    PlacePending();
    if (mHasHoles) {
        EraseHoles(mTasks);
        for (std::vector<Task*>& tasks : mPhaseTasks) {
            EraseHoles(tasks);
        }
        mHasHoles = false;
    }
    return ++mTickCount;
}

void TaskManager::DestroyNow(Task* task) {
    if (task->mVisitTick != mTickCount) {
        task->mDestroyTick = mTickCount;
        return;
    }
    if (std::find(mDestroyQueue.begin(), mDestroyQueue.end(), task) == mDestroyQueue.end()) {
        mDestroyQueue.push_back(task);
    }
}

void TaskManager::FlushDestroyQueue() {
    while (!mDestroyQueue.empty()) {
        Task* const task = mDestroyQueue.front();
        mDestroyQueue.erase(mDestroyQueue.begin());
        delete task;
    }
}
