#include "game/tasks/TaskMess.h"

#include "game/core/SceneElement.h" // GetDepthModeForRes
#include "game/core/TheGame.h"
#include "game/world/NamedResourceStorage.h"

#include <cstring>

TaskMess* gTaskMess = nullptr; // 0x6F3450

// 0x56AE80. Планирование (TaskManager::Add + Activate) - внутри конструктора.
TaskMess::TaskMess(TheGame* game)
    : Task(11, "mess") {
    mTheGame = game;

    game->mTaskManager.Add(this);
    Task::Activate(1);

    mMessTopTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\MessTop.txr" : "m_16\\MessTop.txr");
}

// 0x56AF40
TaskMess::~TaskMess() {
    if (gTaskMess == this) {
        gTaskMess = nullptr;
    }
    if (mMessageText) {
        ::operator delete(mMessageText);
    }
}

// 0x56B980. Время берётся прямо из gTheGame->mTimePassed, без debug-заморозки GetGameTickCount.
void TaskMess::Process() {
    if (mRunCount < 2) {
        mShowStartMs = gTheGame->mTimePassed * 1000.0;
    }

    const int32 state = mMessageState;
    if (state >= kMessLaps) {
        if (state == kMessRaceResult || state == kMessBanner) {
            if (gTheGame->mTimePassed * 1000.0 > mShowStartMs + 3000.0) {
                mMessageState = kMessNone;
            }
        } else if (gTheGame->mTimePassed * 1000.0 > mShowStartMs + 4000.0) {
            mMessageState = kMessNone;
        }
    }

    Task::AddNodeToManager(1);
}

// 0x56AF70. Отказ, если текущее сообщение kMessRaceResult или если новое состояние не выше
// текущего непустого и меньше kMessHint.
// Текст адресуется через глобал gTaskMess, а состояние и время - через this: на другом
// экземпляре текст уйдёт в gTaskMess; gTaskMess на ноль не проверяется.
int32 TaskMess::ShowMessage(int32 state, const char* message) {
    const int32 current = mMessageState;
    if (state >= current && current != kMessNone && state < kMessHint) {
        return 0;
    }
    if (current == kMessRaceResult) {
        return 0;
    }

    if (message) {
        if (gTaskMess->mMessageText) {
            ::operator delete(gTaskMess->mMessageText);
        }
        gTaskMess->mMessageText = static_cast<char*>(::operator new(strlen(message) + 1));
        strcpy(gTaskMess->mMessageText, message);
    }

    mMessageState = state;
    mShowStartMs  = gTheGame->mTimePassed * 1000.0;
    return 1;
}

void ShowTaskMessage(int32 state, const char* text, int32 arg, int32 value) {
    if (gTaskMess && gTaskMess->ShowMessage(state, text)) {
        gTaskMess->mMessageArg   = arg;
        gTaskMess->mMessageValue = value;
    }
}
