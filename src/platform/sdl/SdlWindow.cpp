#include "platform/AudioDevice.h"
#include "platform/Platform.h"
#include "platform/Window.h"
#include "platform/sdl/SdlKeyboard.h"
#include "platform/sdl/SdlVideo.h"

#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <cstring>

#ifdef _WIN32
#define NOMINMAX
#include <Windows.h>
#include <dwmapi.h>
#endif

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace platform {

namespace {

// Строка 130 в res/king.rc
const char kTitle[]         = "King of the Road: Enhanced";
const uint64 kTimerPeriodMs = 20;

enum class Activity : uint8 {
    Unknown, // игре ещё не сообщали
    Active,
    Inactive,
};

SDL_Window* sWindow              = nullptr;
void* sNativeHandle              = nullptr;
WindowEventHandler sEventHandler = nullptr;
PlatformEventHook sEventHook     = nullptr;
AppLifecycleHandler sLifecycleHandler {};
void* sLifecycleContext {};
WindowGraphics sGraphics = WindowGraphics::Native;

bool sQuitPending    = false;
int32 sQuitCode      = 0;
uint64 sNextTimerMs  = 0;
Activity sActivity   = Activity::Unknown;
ResizeKind sSizeKind = ResizeKind::Other;
Size sReportedSize;
Size sFixedClient; // нулевой - размер не зафиксирован
#ifdef SDL_PLATFORM_IOS
bool sInBackground {};
#endif
#ifndef _WIN32
Size sFrameExtra; // рамка Framed, замеренная, пока окно было с рамкой
#endif

bool Dispatch(WindowEvent& event) {
    return sEventHandler && sEventHandler(event);
}

float PixelDensity() {
    const float density = sWindow ? SDL_GetWindowPixelDensity(sWindow) : 1.0f;
    return density > 0.0f ? density : 1.0f;
}

int32 ToPixels(float value) {
    return static_cast<int32>(std::floor(value * PixelDensity()));
}

int32 ToWindowUnits(int32 pixels) {
    return static_cast<int32>(std::lround(static_cast<float>(pixels) / PixelDensity()));
}

bool IsMinimized() {
    return sWindow && (SDL_GetWindowFlags(sWindow) & SDL_WINDOW_MINIMIZED) != 0;
}

#ifdef _WIN32
// Окно остаётся показанным и активным, но на экран не выводится: первый кадр
// готов заметно позже первого показа окна
void SetCloaked(bool cloaked) {
    BOOL cloak = cloaked ? TRUE : FALSE;
    DwmSetWindowAttribute(static_cast<HWND>(sNativeHandle), DWMWA_CLOAK, &cloak, sizeof(cloak));
}
#endif

void Borders(int32& top, int32& left, int32& bottom, int32& right) {
    top    = 0;
    left   = 0;
    bottom = 0;
    right  = 0;
    if (sWindow && !(SDL_GetWindowFlags(sWindow) & SDL_WINDOW_BORDERLESS)) {
        SDL_GetWindowBordersSize(sWindow, &top, &left, &bottom, &right);
    }
}

// Activate приходит игре только при смене состояния, по текущим флагам окна:
// события фокуса в очереди могут отставать от уже отданного состояния
void SyncActivity() {
    if (!sWindow) {
        return;
    }
    bool focused = (SDL_GetWindowFlags(sWindow) & SDL_WINDOW_INPUT_FOCUS) != 0;
#ifdef KING_TEST_HARNESS
    // Без фокуса игра не рисует кадры; прогон харнесса от фокуса не зависит
    focused = focused || harness::IsActive();
#endif
    const Activity now = focused ? Activity::Active : Activity::Inactive;
    if (now == sActivity || (sActivity == Activity::Unknown && !focused)) {
        return;
    }
    sActivity = now;
    WindowEvent event;
    event.type   = WindowEventType::Activate;
    event.active = focused;
    Dispatch(event);
}

// Resize - по текущему размеру; свёрнутое окно сообщает нулевой размер
void SyncSize() {
    if (!sWindow) {
        return;
    }
    const SDL_WindowFlags flags = SDL_GetWindowFlags(sWindow);
    ResizeKind kind             = ResizeKind::Restored;
    Size size;
    if (flags & SDL_WINDOW_MINIMIZED) {
        kind = ResizeKind::Minimized;
    } else {
        if (flags & SDL_WINDOW_MAXIMIZED) {
            kind = ResizeKind::Maximized;
        }
        SDL_GetWindowSizeInPixels(sWindow, &size.width, &size.height);
    }
    if (kind == sSizeKind && size.width == sReportedSize.width && size.height == sReportedSize.height) {
        return;
    }
    sSizeKind     = kind;
    sReportedSize = size;
    WindowEvent event;
    event.type       = WindowEventType::Resize;
    event.resizeKind = kind;
    event.size       = size;
    Dispatch(event);
}

// Игра отвечает внешним размером окна с рамкой; SDL ограничивает клиентскую
// область
void SyncFixedSize() {
    if (!sWindow) {
        return;
    }
    WindowEvent event;
    event.type = WindowEventType::QueryFixedSize;
    Size client;
    if (Dispatch(event)) {
        int32 top    = 0;
        int32 left   = 0;
        int32 bottom = 0;
        int32 right  = 0;
        Borders(top, left, bottom, right);
        client.width  = std::max(1, event.size.width - left - right);
        client.height = std::max(1, event.size.height - top - bottom);
    }
    if (client.width == sFixedClient.width && client.height == sFixedClient.height) {
        return;
    }
    sFixedClient = client;
    if (client.width == 0) {
        SDL_SetWindowMinimumSize(sWindow, 0, 0);
        SDL_SetWindowMaximumSize(sWindow, 0, 0);
        return;
    }
    SDL_SetWindowMinimumSize(sWindow, ToWindowUnits(client.width), ToWindowUnits(client.height));
    SDL_SetWindowMaximumSize(sWindow, ToWindowUnits(client.width), ToWindowUnits(client.height));
}

bool TimerDue() {
    return sWindow && SDL_GetTicks() >= sNextTimerMs;
}

void DispatchTimer() {
    if (!TimerDue()) {
        return;
    }
    sNextTimerMs = SDL_GetTicks() + kTimerPeriodMs;
    WindowEvent event;
    event.type = WindowEventType::Timer;
    Dispatch(event);
    // Игра меняет ответ о фиксации размера без всякого события окна
    SyncFixedSize();
}

bool Pending() {
    return sQuitPending || TimerDue() || SDL_HasEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
}

void DispatchKeyCode(int16 code, int16 key) {
    WindowEvent event;
    event.type = WindowEventType::Key;
    event.code = code;
    event.key  = key;
    Dispatch(event);
}

// Порядок как у TranslateMessage: нажатие, следом его символ
void OnKeyboard(const SDL_KeyboardEvent& key) {
    const int16 virtualKey = SdlKeyToVirtualKey(key);
    if (!virtualKey) {
        return;
    }
    const bool system = IsSystemKey(key, virtualKey);
    if (!key.down) {
        DispatchKeyCode(system ? kEvSysKeyUp : kEvKeyUp, virtualKey);
        return;
    }
    DispatchKeyCode(system ? kEvSysKeyDown : kEvKeyDown, virtualKey);
    if (system) {
        return;
    }
    const int16 control = SdlKeyToControlChar(key, virtualKey);
    if (control) {
        DispatchKeyCode(kEvChar, control);
    }
}

void OnTextInput(const char* text) {
    uint8 bytes[64];
    const uint32 count = Utf8ToCp1251(text, bytes, sizeof(bytes));
    for (uint32 i = 0; i < count; ++i) {
        DispatchKeyCode(kEvChar, bytes[i]);
    }
}

void DispatchMouse(int16 code, float x, float y) {
    WindowEvent event;
    event.type = WindowEventType::Mouse;
    event.code = code;
    event.x    = ToPixels(x);
    event.y    = ToPixels(y);
    Dispatch(event);
}

void OnMouseButton(const SDL_MouseButtonEvent& button) {
    int16 code = 0;
    switch (button.button) {
        case SDL_BUTTON_LEFT:
            code = button.down ? kEvLButtonDown : kEvLButtonUp;
            break;
        case SDL_BUTTON_RIGHT:
            code = button.down ? kEvRButtonDown : kEvRButtonUp;
            break;
        case SDL_BUTTON_MIDDLE:
            code = button.down ? kEvMButtonDown : kEvMButtonUp;
            break;
        case SDL_BUTTON_X1:
        case SDL_BUTTON_X2:
            code = button.down ? kEvXButtonDown : kEvXButtonUp;
            break;
        default:
            return;
    }
    DispatchMouse(code, button.x, button.y);
}

void OnCloseRequest() {
    if (!sWindow) {
        return;
    }
    WindowEvent event;
    event.type = WindowEventType::CloseRequest;
    if (!Dispatch(event)) {
        DestroyMainWindow();
    }
}

void ProcessEvent(const SDL_Event& event) {
    if (sEventHook && sEventHook(&event)) {
        return;
    }
    switch (event.type) {
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP:
            OnKeyboard(event.key);
            break;
        case SDL_EVENT_TEXT_INPUT:
            OnTextInput(event.text.text);
            break;
        case SDL_EVENT_MOUSE_MOTION:
            DispatchMouse(kEvMouseMove, event.motion.x, event.motion.y);
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            OnMouseButton(event.button);
            break;
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            SyncActivity();
            break;
        case SDL_EVENT_WINDOW_RESIZED:
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        case SDL_EVENT_WINDOW_MINIMIZED:
        case SDL_EVENT_WINDOW_MAXIMIZED:
        case SDL_EVENT_WINDOW_RESTORED:
            SyncSize();
            break;
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        case SDL_EVENT_QUIT:
            OnCloseRequest();
            break;
        case SDL_EVENT_RENDER_DEVICE_RESET:
        case SDL_EVENT_RENDER_DEVICE_LOST: {
            DebugOutput("app: GL context lost\n");
            WindowEvent lost;
            lost.type = WindowEventType::GraphicsLost;
            Dispatch(lost);
            break;
        }
        default:
            break;
    }
}

#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
// В фоне SDL блокирует поток игры внутри опроса событий до возврата; звук
// идёт мимо SDL и останавливается здесь же. Наблюдатель зовётся в момент
// отправки события, до блокировки. WILL_ENTER_BACKGROUND приходит раньше, чем
// SDL отпустит контекст в потоке игры, DID_ENTER_FOREGROUND - после возврата
// контекста и новой поверхности окна. На iOS поток игры в фоне не
// блокируется, его держит WaitWhileInBackground
bool SDLCALL WatchAppLifecycle(void*, SDL_Event* event) {
    switch (event->type) {
        case SDL_EVENT_WILL_ENTER_BACKGROUND:
#ifdef SDL_PLATFORM_IOS
            // Сцена и приложение UIKit сообщают об уходе каждое
            if (sInBackground) {
                break;
            }
            sInBackground = true;
#endif
            DebugOutput("app: enter background\n");
            AudioDevice::SetSuspended(true);
            if (sLifecycleHandler) {
                sLifecycleHandler(sLifecycleContext, true);
            }
            break;
        case SDL_EVENT_DID_ENTER_FOREGROUND:
#ifdef SDL_PLATFORM_IOS
            if (!sInBackground) {
                break;
            }
#endif
            if (sLifecycleHandler) {
                DebugOutput("app: enter foreground\n");
                sLifecycleHandler(sLifecycleContext, false);
            } else {
                DebugOutput(SDL_GL_GetCurrentContext() ? "app: enter foreground, GL context kept\n" : "app: enter foreground, no current GL context\n");
            }
            AudioDevice::SetSuspended(false);
#ifdef SDL_PLATFORM_IOS
            sInBackground = false;
#endif
            break;
        default:
            break;
    }
    return true;
}
#endif

#ifdef SDL_PLATFORM_IOS
// Рисование GL в фоне iOS завершает процесс: игра ждёт возврата, разбирая
// события
void WaitWhileInBackground() {
    SDL_Event event;
    while (sInBackground && !sQuitPending) {
        if (SDL_WaitEventTimeout(&event, 100)) {
            ProcessEvent(event);
        }
    }
}
#endif

} // namespace

bool EnsureSdlVideo() {
    static bool ready = false;
    if (ready) {
        return true;
    }
    // Alt+F4 разбирает сама игра; закрытие окна не завершает процесс в обход игры
    SDL_SetHint(SDL_HINT_WINDOWS_CLOSE_ON_ALT_F4, "0");
    SDL_SetHint(SDL_HINT_QUIT_ON_LAST_WINDOW_CLOSE, "0");
    // Щелчок, активирующий окно, доходит до игры; заставка экрана не
    // запрещается
    SDL_SetHint(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, "1");
    SDL_SetHint(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "1");
#ifdef SDL_PLATFORM_MACOS
    // Обмен из потока рендера после изменения окна обновляет контекст в главном
    // потоке; синхронно это взаимная блокировка, пока главный ждёт кадр
    SDL_SetHint(SDL_HINT_MAC_OPENGL_ASYNC_DISPATCH, "1");
#endif
    ready = SDL_InitSubSystem(SDL_INIT_VIDEO);
#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
    if (ready) {
        SDL_AddEventWatch(WatchAppLifecycle, nullptr);
    }
#endif
    return ready;
}

void SetWindowEventHandler(WindowEventHandler handler) {
    sEventHandler = handler;
}

void SetPlatformEventHook(PlatformEventHook hook) {
    sEventHook = hook;
}

void SetAppLifecycleHandler(AppLifecycleHandler handler, void* context) {
    sLifecycleHandler = handler;
    sLifecycleContext = context;
}

void SetMainWindowGraphics(WindowGraphics graphics) {
    sGraphics = graphics;
}

// Пока игра считает себя неактивной, кадры не гонятся: цикл спит до события
// или тика таймера
bool HasPendingEvents() {
#ifdef SDL_PLATFORM_IOS
    WaitWhileInBackground();
#endif
    SDL_PumpEvents();
    if (Pending()) {
        return true;
    }
    if (!sWindow || sActivity != Activity::Inactive) {
        return false;
    }
    const uint64 now  = SDL_GetTicks();
    const uint64 wait = sNextTimerMs > now ? sNextTimerMs - now : 0;
    SDL_WaitEventTimeout(nullptr, static_cast<Sint32>(wait));
    return Pending();
}

bool DispatchEvents(int32& exitCode) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ProcessEvent(event);
    }
    DispatchTimer();
    if (sQuitPending) {
        sQuitPending = false;
        exitCode     = sQuitCode;
        return false;
    }
    return true;
}

bool PumpEvents(int32& quitCode) {
#ifdef SDL_PLATFORM_IOS
    WaitWhileInBackground();
#endif
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ProcessEvent(event);
    }
    DispatchTimer();
    if (!sQuitPending) {
        return false;
    }
    sQuitPending = false;
    quitCode     = sQuitCode;
    return true;
}

void PostQuit(int32 code) {
    sQuitPending = true;
    sQuitCode    = code;
}

bool CreateMainWindow(WindowFrame frame) {
    if (sWindow || !EnsureSdlVideo()) {
        return false;
    }
    const bool framed     = frame == WindowFrame::Framed;
    SDL_WindowFlags flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    flags |= framed ? SDL_WINDOW_RESIZABLE : SDL_WINDOW_BORDERLESS;
#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
    // Полный экран прячет строку состояния и кнопки навигации
    flags |= SDL_WINDOW_FULLSCREEN;
#endif
    if (sGraphics != WindowGraphics::Native) {
        // Формат пикселей окна выбирается при создании; на Windows от профиля
        // зависит и то, пойдёт GLES через WGL или через EGL
        const bool es = sGraphics == WindowGraphics::OpenGLES;
        SDL_GL_ResetAttributes();
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, es ? SDL_GL_CONTEXT_PROFILE_ES : SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, es ? 0 : 3);
#ifdef SDL_PLATFORM_MACOS
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
#endif
        SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
        SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
        SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
        // Глубина у сцены своя, в текстуре
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
        SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 0);
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
        SDL_GL_SetAttribute(SDL_GL_FRAMEBUFFER_SRGB_CAPABLE, 0);
        flags |= SDL_WINDOW_OPENGL;
    }
#ifdef KING_TEST_HARNESS
    // Окно прогона не берёт фокус при показе
    if (harness::IsActive()) {
        flags |= SDL_WINDOW_NOT_FOCUSABLE;
        SDL_SetHint(SDL_HINT_WINDOW_ACTIVATE_WHEN_SHOWN, "0");
    }
#endif
    sWindow = SDL_CreateWindow(framed ? kTitle : "", 640, 480, flags);
    if (!sWindow) {
        return false;
    }
#ifdef _WIN32
    sNativeHandle = SDL_GetPointerProperty(SDL_GetWindowProperties(sWindow), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
    SetCloaked(true);
#else
    sNativeHandle = sWindow;
#endif
    sActivity     = Activity::Unknown;
    sSizeKind     = ResizeKind::Other;
    sReportedSize = Size {};
    sFixedClient  = Size {};
#if !defined(__ANDROID__) && !defined(SDL_PLATFORM_IOS)
    // На телефоне ввод текста поднимает экранную клавиатуру поверх игры
    SDL_StartTextInput(sWindow);
#endif

    WindowEvent event;
    event.type = WindowEventType::Created;
    Dispatch(event);
    sNextTimerMs = SDL_GetTicks() + kTimerPeriodMs;
    SDL_HideCursor();
    return true;
}

// Сначала игра закрывает подсистемы, которым окно ещё нужно, потом окно
// разрушается и ставится запрос завершения
void DestroyMainWindow() {
    if (!sWindow) {
        return;
    }
    WindowEvent event;
    event.type = WindowEventType::Destroyed;
    Dispatch(event);
    SDL_StopTextInput(sWindow);
    SDL_DestroyWindow(sWindow);
    sWindow       = nullptr;
    sNativeHandle = nullptr;
    PostQuit(0);
}

void* MainWindowNativeHandle() {
    return sNativeHandle;
}

void* MainWindowSdlWindow() {
    return sWindow;
}

// Позиция и размер SDL - у клиентской области; рамка пересчитывается по
// текущему стилю окна. Свёрнутое окно не двигается
void PlaceMainWindow(int32 x, int32 y, int32 width, int32 height, uint32 flags) {
    if (!sWindow) {
        return;
    }
    SyncFixedSize();
    if (flags & kPlaceHide) {
        SDL_HideWindow(sWindow);
    }
    if (!IsMinimized()) {
        int32 top    = 0;
        int32 left   = 0;
        int32 bottom = 0;
        int32 right  = 0;
        Borders(top, left, bottom, right);
        SDL_SetWindowSize(sWindow, std::max(1, ToWindowUnits(width - left - right)), std::max(1, ToWindowUnits(height - top - bottom)));
        SDL_SetWindowPosition(sWindow, x + left, y + top);
    }
    if (flags & kPlaceShow) {
        SDL_ShowWindow(sWindow);
    }
    SyncActivity();
    SyncSize();
}

// Скрытая смена рамки в игре всегда идёт перед показом окна; настоящее
// скрытие дало бы лишнюю пару смен активности
void SetMainWindowFrame(WindowFrame frame, bool visible) {
    if (!sWindow) {
        return;
    }
    if (frame == WindowFrame::Framed) {
        SDL_SetWindowBordered(sWindow, true);
        SDL_SetWindowResizable(sWindow, true);
    } else {
        SDL_SetWindowResizable(sWindow, false);
        SDL_SetWindowBordered(sWindow, false);
    }
    if (visible) {
        SDL_ShowWindow(sWindow);
    }
}

Rect GetMainWindowRect() {
    if (!sWindow) {
        return Rect {};
    }
    int32 x      = 0;
    int32 y      = 0;
    int32 width  = 0;
    int32 height = 0;
    SDL_GetWindowPosition(sWindow, &x, &y);
    SDL_GetWindowSize(sWindow, &width, &height);
    int32 top    = 0;
    int32 left   = 0;
    int32 bottom = 0;
    int32 right  = 0;
    Borders(top, left, bottom, right);
    return Rect {x - left, y - top, x + width + right, y + height + bottom};
}

Size GetMainWindowClientSize() {
    Size size;
    if (sWindow && !IsMinimized()) {
        SDL_GetWindowSizeInPixels(sWindow, &size.width, &size.height);
    }
    return size;
}

bool IsMainWindowMinimized() {
    return IsMinimized();
}

bool GetFrameExtraSize(Size& extra) {
#ifdef _WIN32
    // Рамка стиля Framed (WS_OVERLAPPEDWINDOW) по системной метрике, даже пока
    // окно без рамки
    RECT rect           = {100, 100, 200, 200};
    const BOOL adjusted = AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
    extra.width         = rect.right - rect.left - 100;
    extra.height        = rect.bottom - rect.top - 100;
    return adjusted != FALSE;
#else
    if (sWindow && !(SDL_GetWindowFlags(sWindow) & SDL_WINDOW_BORDERLESS)) {
        int32 top    = 0;
        int32 left   = 0;
        int32 bottom = 0;
        int32 right  = 0;
        if (SDL_GetWindowBordersSize(sWindow, &top, &left, &bottom, &right)) {
            sFrameExtra = Size {left + right, top + bottom};
        }
    }
    extra = sFrameExtra;
    return true;
#endif
}

void RevealMainWindow(bool waitForPresent) {
    if (!sWindow) {
        return;
    }
#ifdef _WIN32
    if (waitForPresent) {
        DwmFlush();
    }
#ifdef KING_TEST_HARNESS
    // Окно прогона остаётся невидимым: снимки берутся из текстуры сцены
    if (harness::IsActive()) {
        return;
    }
#endif
    SetCloaked(false);
#else
    (void)waitForPresent;
    SDL_ShowWindow(sWindow);
#endif
}

void RequestMainWindowClose() {
    if (!sWindow) {
        return;
    }
    SDL_Event event {};
    event.type            = SDL_EVENT_WINDOW_CLOSE_REQUESTED;
    event.window.windowID = SDL_GetWindowID(sWindow);
    SDL_PushEvent(&event);
}

struct CursorImage {
    SDL_Cursor* mCursor {};
};

// Изображение передаётся в пикселях окна; при плотности больше единицы
// основным становится уменьшенное до единиц окна, исходное - его вариантом
CursorImage* CreateCursorImage(const uint32* pixels, int32 width, int32 height, int32 hotX, int32 hotY) {
#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
    (void)pixels;
    (void)width;
    (void)height;
    (void)hotX;
    (void)hotY;
    return nullptr;
#else
    if (!pixels || width <= 0 || height <= 0) {
        return nullptr;
    }
    // Курсор SDL держит поверхность и строит из неё курсоры ОС позже: пиксели
    // копируются
    SDL_Surface* const image = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_ARGB8888);
    if (!image) {
        return nullptr;
    }
    for (int32 y = 0; y < height; ++y) {
        std::memcpy(static_cast<uint8*>(image->pixels) + static_cast<size_t>(y) * image->pitch, pixels + static_cast<size_t>(y) * width, static_cast<size_t>(width) * 4);
    }
    SDL_Surface* base   = image;
    const float density = PixelDensity();
    if (density > 1.0f) {
        const int32 baseWidth     = std::max(1, static_cast<int32>(std::lround(static_cast<float>(width) / density)));
        const int32 baseHeight    = std::max(1, static_cast<int32>(std::lround(static_cast<float>(height) / density)));
        SDL_Surface* const scaled = SDL_ScaleSurface(image, baseWidth, baseHeight, SDL_SCALEMODE_NEAREST);
        if (scaled && SDL_AddSurfaceAlternateImage(scaled, image)) {
            base = scaled;
            hotX = static_cast<int32>(static_cast<float>(hotX) / density);
            hotY = static_cast<int32>(static_cast<float>(hotY) / density);
        } else if (scaled) {
            SDL_DestroySurface(scaled);
        }
    }
    hotX                     = std::clamp(hotX, 0, base->w - 1);
    hotY                     = std::clamp(hotY, 0, base->h - 1);
    SDL_Cursor* const cursor = SDL_CreateColorCursor(base, hotX, hotY);
    if (base != image) {
        SDL_DestroySurface(base);
    }
    SDL_DestroySurface(image);
    if (!cursor) {
        return nullptr;
    }
    return new CursorImage {cursor};
#endif
}

void DestroyCursorImage(CursorImage* image) {
    if (!image) {
        return;
    }
    if (SDL_GetCursor() == image->mCursor) {
        SDL_SetCursor(SDL_GetDefaultCursor());
    }
    SDL_DestroyCursor(image->mCursor);
    delete image;
}

// Отладочный слой тоже ставит и прячет курсор: состояние сверяется с SDL
bool ShowCursorImage(CursorImage* image) {
    if (!image) {
        return false;
    }
    if (SDL_GetCursor() != image->mCursor) {
        SDL_SetCursor(image->mCursor);
    }
#ifdef KING_TEST_HARNESS
    // Снимки прогона берутся из кадра: курсор рисует игра
    if (harness::IsActive()) {
        return false;
    }
#endif
    if (!SDL_CursorVisible()) {
        SDL_ShowCursor();
    }
    return true;
}

void HideSystemCursor() {
    if (SDL_CursorVisible()) {
        SDL_HideCursor();
    }
}

// На Windows перенос курсора кладёт в очередь событие движения в новую точку
bool WarpMouse(int32 x, int32 y) {
    if (!sWindow) {
        return false;
    }
    const float density = PixelDensity();
#ifdef KING_TEST_HARNESS
    if (harness::OnWarpMouse(static_cast<float>(x) / density, static_cast<float>(y) / density)) {
        return true;
    }
#endif
    SDL_WarpMouseInWindow(sWindow, static_cast<float>(x) / density, static_cast<float>(y) / density);
    return true;
}

} // namespace platform
