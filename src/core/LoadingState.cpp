#include "core/LoadingState.h"

#include "graphics/DisplayState.h"
#include "platform/Events.h"
#include "platform/Window.h"

namespace {

bool sLoading        = false;
bool sCloseRequested = false;
bool sQuitRequested  = false;
int32 sQuitCode      = 0;

} // namespace

// Кадры с курсором игры во время загрузки не рисуются
void BeginGameLoading() {
    sLoading = true;
    platform::HideSystemCursor();
}

void EndGameLoading() {
    sLoading = false;
    if (sQuitRequested) {
        platform::PostQuit(sQuitCode);
    }
    if (sCloseRequested && ghWnd) {
        platform::RequestMainWindowClose();
    }
    sCloseRequested = false;
    sQuitRequested  = false;
    sQuitCode       = 0;
}

bool IsGameLoading() {
    return sLoading;
}

void PumpLoadingMessages() {
    int32 quitCode = 0;
    if (platform::PumpEvents(quitCode)) {
        sQuitRequested = true;
        sQuitCode      = quitCode;
    }
}

bool HandleLoadingWindowEvent(const platform::WindowEvent& event) {
    if (!sLoading) {
        return false;
    }
    switch (event.type) {
        case platform::WindowEventType::Mouse:
            return true;
        case platform::WindowEventType::CloseRequest:
            sCloseRequested = true;
            return true;
        case platform::WindowEventType::Key:
            if (event.code == platform::kEvSysKeyDown && event.key == platform::kKeyF4) {
                sCloseRequested = true;
            }
            return true;
        case platform::WindowEventType::SystemCommand:
            switch (event.command) {
                case platform::SystemCommand::Close:
                    sCloseRequested = true;
                    return true;
                // Меню окна с клавиатуры - модальный цикл, загрузка в нём стоит
                case platform::SystemCommand::KeyMenu:
                    return true;
                default:
                    return false;
            }
        default:
            return false;
    }
}
