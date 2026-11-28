#include "core/MainWindow.h"

#include "core/DisplaySettings.h"
#include "core/GameApp.h"
#include "core/LoadingState.h"
#include "core/Log.h"
#include "core/SystemCursor.h"
#include "debug/DebugUi.h"
#include "game/core/ScreenElement.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/GraphicsDevice.h"
#include "input/InputEvents.h"
#include "input/TouchControls.h"
#include "platform/AudioDevice.h"
#include "platform/Events.h"
#include "platform/Platform.h"
#include "platform/Window.h"
#include "ui/ControllerData.h"

uint32 gFrameThreadId = 0;

namespace {

// 0x5ACB50 / 0x5ACB80 / 0x5ACBB0 / 0x5ACAC0 - клавиатурное событие в кольцо ввода
void PushKeyEvent(int16 code, int16 key) {
    ControllerData event {};
    event.id         = code;
    event.keyPressed = key;
    PushInputEvent(&event);
}

// 0x5ACBE0 / 0x5ACC10 / 0x5ACC40 / 0x5ACC70 / 0x5ACCA0 - мышиное событие
void PushMouseEvent(int16 code, int32 x, int32 y) {
    ControllerData event {};
    event.id = code;
    event.x  = static_cast<int16>(x);
    event.y  = static_cast<int16>(y);
    if (gFrameViewWidth > 0 && gFrameViewHeight > 0) {
        event.x = static_cast<int16>((event.x - gFrameViewX) * gDWidth / gFrameViewWidth);
        event.y = static_cast<int16>((event.y - gFrameViewY) * gDHeight / gFrameViewHeight);
    }
    PushInputEvent(&event);
}

// 0x5DD560 - новый размер клиентской области окна становится запрошенным
// размером кадра (ширина кратна четырём); DrawFrame пересоздаёт под него графику
void OnSize(platform::ResizeKind kind, int32 width, int32 height) {
    GameApp* const app = &gGameApp;
    if ((app->mDrawFlags & GfxSurface::kFullScreen) || (app->mStateFlags & GameApp::kAppFixedWindowSize)) {
        return;
    }
    if (kind != platform::ResizeKind::Restored && kind != platform::ResizeKind::Maximized) {
        return;
    }
    width  = (width / gXStretch + 1) & ~3;
    height = height / gYStretch;
    if (app->mStateFlags & GameApp::kAppKeepAspect) {
        height = app->mHeight * width / app->mWidth;
    }
    app->mRequestedWidth  = width;
    app->mRequestedHeight = height;
}

// 0x5DD5E0 - при kAppFixedWindowSize окно фиксируется на
// размере клиентской области с рамкой
bool OnQueryFixedSize(Size& size) {
    // В режиме вывода на весь экран окном распоряжается устройство отрисовки
    if (!(gGameApp.mStateFlags & GameApp::kAppFixedWindowSize) || (gGameApp.mDrawFlags & GfxSurface::kFullScreen)) {
        return false;
    }
    int32 width = gXStretch * gGameApp.mWidth;
    width += AdjustWindow(kFrameRight);
    width += AdjustWindow(kFrameLeft);
    int32 height = gYStretch * gGameApp.mHeight;
    height += AdjustWindow(kFrameBottom);
    height += AdjustWindow(kFrameTop);
    size.width  = width;
    size.height = height;
    return true;
}

// 0x5DD4F0 - закрыть кадр и пройти цепочку очистки; запрос завершения цикла
// ставит платформа
void OnDestroy() {
    GameApp* const app = &gGameApp;
    gSystemCursor.Release();
    if (app->mFrameEnabled) {
        app->mFrameEnabled  = 0;
        app->mExitRequested = 1;
        if (app->mThreadId) {
            // mThreadId всегда 0; при ненулевом выход завис бы здесь навсегда
            for (;;) {
            }
        }
    }
    ShutdownSubsystems();
}

bool OnKey(int16 code, int16 key) {
    switch (code) {
        case platform::kEvSysKeyDown:
            if (key == platform::kKeyReturn && gGraphicsDevice.ToggleFullscreen()) {
                return true;
            }
            [[fallthrough]];
        case platform::kEvKeyDown:
        case platform::kEvKeyUp:
        case platform::kEvChar:
            PushKeyEvent(code, key);
            return true;
        default:
            return false;
    }
}

bool OnMouse(int16 code, int32 x, int32 y) {
    switch (code) {
        case platform::kEvMouseMove:
        case platform::kEvLButtonDown:
        case platform::kEvLButtonUp:
        case platform::kEvRButtonDown:
        case platform::kEvRButtonUp:
            PushMouseEvent(code, x, y);
            return true;
        default:
            return false;
    }
}

bool OnWindowEvent(platform::WindowEvent& event) {
    GameApp* const app = &gGameApp;
    if (IsGameLoading() && HandleLoadingWindowEvent(event)) {
        return true;
    }
    switch (event.type) {
        case platform::WindowEventType::Created: // 0x5DD380
            ghWnd = platform::MainWindowNativeHandle();
            return true;
        case platform::WindowEventType::Destroyed:
            OnDestroy();
            return true;
        case platform::WindowEventType::FrameActivate: // 0x5DD290
            return (app->mDrawFlags & GfxSurface::kFullScreen) && !app->mAltTab && !event.active;
        case platform::WindowEventType::Activate:      // 0x5DD2C0
            platform::AudioDevice::SetFocusMuted(!event.active);
            if (gAppInitDone) {
                app->mAppActive    = event.active ? 1 : 0;
                app->mFrameEnabled = event.active ? 1 : 0;
                if (app->mFrameEnabled) {
                    app->mRootScreen->SetupViewport();
                }
            }
            return false;
        case platform::WindowEventType::Resize:
            OnSize(event.resizeKind, event.size.width, event.size.height);
            return true;
        case platform::WindowEventType::QueryFixedSize:
            return OnQueryFixedSize(event.size);
        case platform::WindowEventType::Timer: // 0x5DD4A0
            if (!gFrameThreadId) {
                gFrameThreadId = platform::CurrentThreadId();
            }
            return true;
        case platform::WindowEventType::Key:
            return OnKey(event.code, event.key);
        case platform::WindowEventType::Mouse:
            return OnMouse(event.code, event.x, event.y);
        case platform::WindowEventType::GraphicsLost:
            DebugLog("OpenGL context lost: textures and buffers are gone, exiting");
            ExitGameWithDebug("OpenGL context lost");
        default:
            return false;
    }
}

// Отладочный слой видит сообщения окна вне загрузки
bool DebugUiEventHook(const void* event) {
    return gTouchControls.HandleEvent(event) || (!IsGameLoading() && DebugUiHandleEvent(event));
}

} // namespace

// 0x5ACA80
int32 WinSetCursorPosition(int32 x, int32 y) {
    if (!ghWnd) {
        return 0;
    }
    if (gFrameViewWidth > 0 && gFrameViewHeight > 0 && gDWidth > 0 && gDHeight > 0) {
        x = gFrameViewX + x * gFrameViewWidth / gDWidth;
        y = gFrameViewY + y * gFrameViewHeight / gDHeight;
    }
    return platform::WarpMouse(x, y) ? 1 : 0;
}

int32 AdjustWindow(int32 part) {
    Size extra;
    if (!platform::GetFrameExtraSize(extra)) {
        LogError("WindowAdjustRect fail");
    }
    switch (part) {
        case kFrameRight:
            return extra.width;
        case kFrameBottom:
            return extra.height;
        default:
            return 0;
    }
}

// В оконной ветке рамка добавляется при сброшенном kAppBorderIn - условие обратно Init/FirstInit
void CreateGameWindow() {
    GameApp* const app = &gGameApp;
    platform::SetWindowEventHandler(&OnWindowEvent);
    platform::SetPlatformEventHook(&DebugUiEventHook);
    if (gDisplaySettings.activeRenderApi == rhi::Backend::OpenGL) {
        platform::SetMainWindowGraphics(platform::WindowGraphics::OpenGL);
    } else if (gDisplaySettings.activeRenderApi == rhi::Backend::OpenGLES) {
        platform::SetMainWindowGraphics(platform::WindowGraphics::OpenGLES);
    }

    if (app->mDrawFlags & GfxSurface::kFullScreen) {
        platform::CreateMainWindow(platform::WindowFrame::Borderless);
        platform::PlaceMainWindow(0, 0, gXStretch * app->mWidth, gYStretch * app->mHeight, platform::kPlaceShow);
        platform::HideSystemCursor();
        return;
    }

    platform::CreateMainWindow(platform::WindowFrame::Framed);
    int32 width  = gXStretch * app->mWidth;
    int32 height = gYStretch * app->mHeight;
    if (!(app->mStateFlags & GameApp::kAppBorderIn)) {
        const int32 right = AdjustWindow(kFrameRight);
        width += AdjustWindow(kFrameLeft) + right;
        const int32 bottom = AdjustWindow(kFrameBottom);
        height += AdjustWindow(kFrameTop) + bottom;
    }
    const int32 savedBit = app->mStateFlags & GameApp::kAppFixedWindowSize;
    app->mStateFlags &= ~GameApp::kAppFixedWindowSize;
    platform::PlaceMainWindow(0, 0, width, height, platform::kPlaceHide);
    app->mStateFlags |= savedBit;
}
