#pragma once

#include "core/IntTypes.h"
#include "math/Rect.h"
#include "math/Size.h"
#include "platform/Events.h"

#include <vector>

// Главное окно игры (оно единственное), его события, курсор и мониторы.
// Все размеры и координаты - в физических пикселях.
namespace platform {

// --- события окна ---

enum class WindowEventType : uint8 {
    Created,   // окно создано, NativeHandle уже действителен
    Destroyed, // окно разрушается; после обработки ставится запрос завершения
    Timer,     // тик таймера окна (20 мс)
    Key,       // code - kEv* клавиатуры, key - kKey* либо байт символа для kEvChar
    Mouse,     // code - kEv* мыши, x/y - клиентские координаты
    Activate,  // приложение стало активным / неактивным (active)
    // Перерисовка рамки при смене активности (active). handled - рамка
    // остаётся в виде активной
    FrameActivate,
    Resize,         // клиентская область стала size, resizeKind - как
    QueryFixedSize, // handled - внешний размер окна фиксирован на size
    CloseRequest,   // крестик, Alt+F4 системы или RequestMainWindowClose
    SystemCommand,  // команда системного меню (command)
    // Контекст GL потерян (Android): ресурсы видеокарты недействительны,
    // пересоздавать их нечем
    GraphicsLost,
};

enum class ResizeKind : uint8 {
    Restored,
    Minimized,
    Maximized,
    Other,
};

enum class SystemCommand : uint8 {
    Close,
    KeyMenu, // меню окна с клавиатуры
    Other,
};

struct WindowEvent {
    WindowEventType type  = WindowEventType::Timer;
    int16 code            = 0;
    int16 key             = 0;
    int32 x               = 0;
    int32 y               = 0;
    bool active           = false;
    ResizeKind resizeKind = ResizeKind::Other;
    SystemCommand command = SystemCommand::Other;
    Size size;
};

// Обработчик зовётся синхронно, из того же стека, что и разбор очереди.
// false - платформа делает обработку по умолчанию.
using WindowEventHandler = bool (*)(WindowEvent& event);
void SetWindowEventHandler(WindowEventHandler handler);

// Сырые события платформы до разбора в WindowEvent (отладочный слой imgui).
// true - событие поглощено. Аргумент - SDL_Event.
using PlatformEventHook = bool (*)(const void* event);
void SetPlatformEventHook(PlatformEventHook hook);

// Уход приложения в фон и возврат (Android). Зовётся в потоке игры до того, как
// платформа отпустит графический контекст, и после того, как вернёт его
using AppLifecycleHandler = void (*)(void* context, bool background);
void SetAppLifecycleHandler(AppLifecycleHandler handler, void* context);

// --- очередь ---

// В очереди есть события
bool HasPendingEvents();
// Разобрать очередь до опустошения; false - пришёл запрос завершения,
// следующие события не разбираются, код в exitCode
bool DispatchEvents(int32& exitCode);
// Разобрать всё, что есть, не останавливаясь на запросе завершения; true -
// запрос был (код последнего в quitCode)
bool PumpEvents(int32& quitCode);
// Поставить в очередь запрос завершения с кодом
void PostQuit(int32 code);

// --- окно ---

enum class WindowFrame : uint8 {
    Borderless, // без рамки и заголовка
    Framed,     // рамка, заголовок и иконка игры, меняется размер
};

// Чем рисуется кадр в окне; задаётся до CreateMainWindow
enum class WindowGraphics : uint8 {
    Native,   // родной API ОС поверх HWND
    OpenGL,   // OpenGL 3.3 core
    OpenGLES, // OpenGL ES 3.0
};
void SetMainWindowGraphics(WindowGraphics graphics);

// Окно создаётся невидимым для экрана (кадр ещё не готов) до RevealMainWindow
bool CreateMainWindow(WindowFrame frame);
void DestroyMainWindow();
// HWND на Windows - для устройства отрисовки
void* MainWindowNativeHandle();
// SDL_Window* - для контекста GL и отладочного слоя
void* MainWindowSdlWindow();

enum : uint32 {
    kPlaceShow         = 0x1,
    kPlaceHide         = 0x2,
    kPlaceFrameChanged = 0x4, // после смены рамки
    kPlaceNoActivate   = 0x8,
};
// Внешний прямоугольник окна (с рамкой) в координатах рабочего стола; окно
// поднимается наверх
void PlaceMainWindow(int32 x, int32 y, int32 width, int32 height, uint32 flags);
void SetMainWindowFrame(WindowFrame frame, bool visible);
// Внешний прямоугольник окна в координатах рабочего стола
Rect GetMainWindowRect();
Size GetMainWindowClientSize();
bool IsMainWindowMinimized();
// Добавка рамки Framed к клиентской области по ширине и высоте
bool GetFrameExtraSize(Size& extra);
// Показать окно на экране. waitForPresent - дождаться, пока композитор выведет
// уже показанный кадр
void RevealMainWindow(bool waitForPresent);
// Отложенное закрытие: CloseRequest придёт через очередь
void RequestMainWindowClose();

// --- курсор ---

struct CursorImage;
// Курсор системы из пикселей ARGB без умножения на альфу, width * height
// пикселей окна; горячая точка - в тех же пикселях. nullptr - курсора с
// картинкой у платформы нет (телефон) или ОС отказала
CursorImage* CreateCursorImage(const uint32* pixels, int32 width, int32 height, int32 hotX, int32 hotY);
void DestroyCursorImage(CursorImage* image);
// Над окном показывается image. false - в снимках кадра курсора системы не
// будет (прогон харнесса), игра рисует курсор в кадре сама
bool ShowCursorImage(CursorImage* image);
// Над окном курсора системы нет
void HideSystemCursor();
// Системный курсор в клиентские координаты окна; порождает событие движения
// мыши. false - окна нет или ОС отказала
bool WarpMouse(int32 x, int32 y);

// --- мониторы и окно выбора при старте ---

struct MonitorInfo {
    Rect rect; // в координатах рабочего стола
    bool primary     = false;
    char device[32]  = {};
    uint32 displayId = 0; // номер дисплея SDL
};
// Мониторы в порядке перечисления ОС; номер в этом порядке - настройка graphics.display.monitor
std::vector<MonitorInfo> EnumerateMonitors();
// Режимы монитора от 640x480 без повторов, от крупных к мелким
std::vector<Size> EnumerateDisplayModes(const MonitorInfo& monitor);
// Размер основного экрана, если мониторы не перечислились
Rect PrimaryScreenRect();
// Пикселей на единицу координат рабочего стола (точку UIKit, Retina)
float DisplayPixelDensity(uint32 displayId);
// Shift зажат прямо сейчас (окна ещё может не быть)
bool IsShiftHeld();

enum class DisplayFrameSize : uint8 {
    Monitor,  // размер выбранного монитора
    Custom,   // width x height
    GameMenu, // режим из настроек графики игры
};

struct DisplayChoice {
    int32 monitor              = 0;
    DisplayFrameSize frameSize = DisplayFrameSize::Monitor;
    int32 width                = 0;
    int32 height               = 0;
    bool windowed              = false;
    bool vsync                 = true;
    bool showDialog            = true;
    bool noLod                 = true;
    // Пункт режима освещения показывается; deferredLighting - выбран deferred
    bool lightingChoice   = false;
    bool deferredLighting = false;
    // Уровни теней и отражений улучшенной графики: 0 - выкл, 1-4 - low, medium, high, ultra
    int32 shadowLevel     = 3;
    int32 reflectionLevel = 3;
    bool ssr              = true;
    bool paintReflections = true;
    // Вкладка "Геймплей": камеры
    double chaseSmoothing   = 0.0;
    double chaseRotateSpeed = 0.0;
    bool highCabinEye       = true;
    bool cabZoom            = true;
    bool earlyTraffic       = true;
    bool trailerFraming     = true;
    double trafficDensity   = 1.0;
    bool licenceMovieOnce   = true;
    bool tyreSmoke          = true;
    // Вкладка "Интерфейс"
    double topBarScale  = 1.0;
    double sideScale    = 1.0;
    double bottomScale  = 1.0;
    double mapLineScale = 1.0;
    double mapIconScale = 1.0;
    double mapSize      = 1.0;
    double minimapSize  = 1.0;
};

enum class DisplayDialogResult : uint8 {
    Accepted,    // choice заполнен выбором игрока
    Cancelled,   // игрок выбрал выход
    Unavailable, // окна выбора нет на платформе или оно не открылось
};
// Модальное окно выбора монитора и разрешения. choice на входе - текущие
// настройки, на выходе (Accepted) - выбор
DisplayDialogResult RunDisplayDialog(const std::vector<MonitorInfo>& monitors, DisplayChoice& choice);

} // namespace platform
