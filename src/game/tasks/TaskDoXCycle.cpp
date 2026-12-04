#include "game/tasks/TaskDoXCycle.h"

#include "game/ai/AiWorldStart.h" // updateWorld
#include "game/core/GameBase.h"   // GameBase::mTaskManager
#include "game/core/TheGame.h"
#include "game/tasks/TaskManager.h"
#include "ui/menu/MenuControls.h"

// 0x483D10
void TaskDoXCycle::OnLate() {
    updateWorld();
}

// 0x483D30. Менеджер задач берётся через gMenuControls: движок читает этот глобал, хотя
// gTheGame указывает на тот же экземпляр.
void CreateXCycleTask() {
    TaskDoXCycle* const task = new TaskDoXCycle();
    gMenuControls->GetTheGame()->mTaskManager.Add(task);
    task->Start();
}
