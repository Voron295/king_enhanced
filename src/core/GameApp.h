#pragma once
#include "core/common.h"
#include "input/InputCodes.h"

#undef GetClassName

class ScreenElement;
class ScreenSprite;
class TheGame;
class Font;
class Texture;
struct ControllerData;

// Приложение игры: главное окно, видеорежим, список экранов и драйвер кадра.
class GameApp {
public:
    const char* mCmdLine {};
    const char* mExePath {}; // полный путь exe

    // Кольцевая очередь отложенного удаления экранных объектов
    int mPendingRemoveHead {};
    int mPendingRemoveTail {};
    void* mPendingRemove[10] {};

    // Список экранов: голова, хвост (последний добавленный - верхний), экран -
    // получатель ввода и корневой экран, чья поверхность - кадр целиком
    ScreenElement* mScreenListHead {};
    ScreenElement* mScreenListTail {};
    ScreenElement* mInputScreen {};
    ScreenElement* mRootScreen {};

    int mWidth {};
    int mHeight {};
    int mDepth {};
    int32 mDrawFlags {};            // биты GfxSurface::k*: видеорежим и поверхность корневого экрана
    Font* mMenuFont {};
    char* mGamePath {};             // каталог exe
    const char* mConfigFileName {}; // путь truck.ini
    // Запрошенный размер клиентской области. Хвост DrawFrame сравнивает его с
    // mWidth/mHeight и, если они разошлись (окно изменили снаружи), пересоздаёт
    // графику.
    int mRequestedWidth {};
    int mRequestedHeight {};
    enum : int32 {
        kAppFixedWindowSize    = 0x1,  // размер окна зафиксирован
        kAppBorderIn           = 0x2,  // [ENV] bordin
        kAppMouseSmoothing     = 0x4,
        kAppMouseToInputScreen = 0x8,  // мышь целиком уходит mInputScreen
        kAppKeepAspect         = 0x10, // окно держит пропорции кадра
        kAppNoPresent          = 0x20, // кадр и курсор не выводятся
        // От выхода в главное меню до старта следующей сессии: пауза и читы не принимаются
        kAppGameKeysLocked = 0x40,
        kAppStatisticFull  = 0x10000000, // [RENDER] statistic full - вместе с kAppStatistic
        kAppStatistic      = 0x20000000, // [RENDER] statistic on
    };
    int mStateFlags {};
    int mClearMode {}; // [RENDER] clear
    int mAltTab {};    // [ENV] alttab
    int mMousePosX {};
    int mMousePosY {};
    // Половина размера перекрестья-курсора; сравнивается с 3: > 3 -
    // двухпиксельное перекрестье (по две линии), иначе однопиксельное.
    int mCrosshairHalfSize {};
    // Гасит весь насос ввода в DrawFrame: при ненулевом значении PopInputEvent
    // не зовётся вовсе и цикл выходит на первой же итерации.
    int mSuppressInputPump {};
    enum : int32 {
        kLangEnglish = 0,
        kLangRussian = 1,
        kLangGerman  = 2,
        kLangFrench  = 3,
        kLangSpanish = 4,
    };
    int mLanguage {}; // [ENV] langv
    TheGame* mTheGame {};
    // Re-entrancy guard кадра для OnIdle: 1 = кадр разрешён. OnIdle опускает
    // его в 0 перед ProcessFrame и поднимает обратно после.
    int mFrameEnabled {};
    int mGamePause {};
    int mAppActive {}; // приложение активно (событие окна Activate)
    // Запрос выхода из игры (ставят OK-хендлеры меню выхода). OnIdle, увидев
    // его, сносит экраны и разрушает главное окно.
    int mExitRequested {};
    int mSoundEnabled {}; // [ENV] sound
    int mMidiEnabled {};  // [ENV] midi
    int mProtectInput {}; // [ENV] protectinput
    // Длительность последней паузы в миллисекундах. Насос ввода кладёт сюда
    // отметку GameTimeMs() в момент нажатия kKeyPause, а при снятии паузы
    // заменяет её разностью (now - отметка). Потребитель - GameBase::Process
    // (вычитает из шага кадра), после чего DrawFrame зануляет поле в конце
    // первого же непаузного кадра.
    double mPauseDurationMs {};
    double mScaleTime {};     // [RENDER] scale_time - масштаб полос отладочного оверлея
    double mLastInputTime {}; // время последнего события ввода, мс по GameTimeMs
    int mThreadId {};         // поток приложения; всегда 0
    char* mTargetTexture {};  // [RENDER] targettexture, nullptr при "none"
    int mShowFps {};          // [RENDER] fps - счётчик кадров в углу экрана

    // 0x4E1EB0 - конфиг [ENV]/[RENDER]
    explicit GameApp(const char* configFile);
    // 0x5E2920 - инициализация приложения перед циклом сообщений: командная
    // строка, окно и видеорежим, StartGame, menu.fon. Возврат 1.
    int Init();

    // 0x5E3040 - запомнить позицию курсора и выставить её системе. Зовётся из
    // TheGame::OnSessionEnd серединой экрана
    void SetMousePos(int x, int y);
    void StartGame(int argn, const char** argv);
    void SetTheGame(TheGame* game);

    // 0x5DD850 - пересоздать графику и окно под указанный размер, глубину и флаги отрисовки
    // (меню графики, ролик-заставка): стиль окна при входе и выходе из полноэкранного режима,
    // ReinitGraphics, центрирование окна. -1 в depthMode/flags - текущие
    int AdjustWin(int width, int height, int depthMode, int flags);

    // 0x5E1AA0 - пересоздать графику под новый размер: снять палитру у корневой поверхности,
    // ReInitDirectDraw, перезагрузить menu.fon, разослать всем экранным элементам InitGraphicsData
    // и вернуть палитру на место
    void ReinitGraphics(int32 width, int32 height, int32 depth, int32 flags);

    // 0x5E41F0 - "<mGamePath>\<name>" в статическом буфере
    char* GetFullPath(const char* name);

    // 0x5FD120 - глушит голоса Sound'ов, не обновлённых в этом кадре (mVoiceGeneration !=
    // gVoiceGeneration) и не play-флагнутых, затем SoundVoice::GC() и ++gVoiceGeneration.
    // Зовётся из хвоста GameBase::Process
    void ReapStaleVoices();

    // 0x5DD3D0 - кадр на пустой очереди сообщений
    int OnIdle(int32 idleCount);

    // 0x5E1FB0 - драйвер кадра. Порядок фаз строгий: ProcessGamepad -> Update экранов -> clear ->
    // Render экранов -> Draw2D -> насос ввода -> курсор -> swap -> разбор кольца отложенного
    // удаления -> ReinitGraphics
    void DrawFrame();

    // 0x4E0DD0 - продвинуть таймбейс отладочной заморозки кадра и, если камера сидит в кабине
    // тягача, отдать кадр разбору ввода игрока
    void ProcessGamepad();

    // 0x4E0E70 - базовый 2D-слой: отладочный оверлей, пауза, заливка первых двух тиков сессии,
    // опрос устройства ввода (кнопки/POV -> gKeyEntries, оси -> gAxisEntries) и HUD
    void Draw2D();
    // Части Draw2D в их порядке: отладочный слой, пауза и заливка первых тиков;
    // опрос устройства ввода; затем HUD
    void DrawFrameOverlays();
    void PollDeviceInput();
    // Экранные элементы кадра; sceneViews - только трёхмерные виды, иначе остальные
    void UpdateScreenElements();
    void RenderScreenElements(bool sceneViews);
    // Насос событий ввода: экраны, пауза, снимки
    void ProcessInputEvents();
    void DrawCursor();

    // 0x5E1C00 - экранный элемент под координатами (x, y) или nullptr. Список обходится от хвоста
    // назад, верхний элемент проверяется первым
    ScreenElement* GetElementOnCoords(int32 x, int32 y);

    ScreenElement* AddScreenElement(ScreenElement* element);
    // 0x5E4170 - то же для спрайтового экрана (меню): добавляет его
    // ScreenElement-подобъект и возвращает сам спрайт
    ScreenSprite* AddSprite(ScreenSprite* sprite);
    // 0x5E41D0 - сделать экран получателем ввода. Зовут OK-хендлеры
    // внутриигровых меню при возврате в игру. Возврат - прежний
    ScreenElement* SetInputScreen(ScreenElement* screen);

    // 0x5695E0 - кадр и отложенные запросы игры (ролик, сброс интерфейсов, конец сессии)
    void ProcessFrame();
    // 0x4E1ED0 - запрос выхода
    void OnAltF4();
    // 0x4E1FA0 - символ чит-кода, набранный в паузе
    void ProcessCheatcode(int32 key);
    // 0x5763D0 - F6 - снимок экрана, прочие события - DispatchKeyEvent
    void MakeScreenshot(ControllerData* event);
    // 0x5E1F60 - событие экрану mInputScreen вне паузы
    void DispatchKeyEvent(ControllerData* event);
    // 0x5E2F20 - снести все экранные элементы
    void DestroyScreenElements();
    // 0x4E1F00 - разрушение приложения: ввод, эффекты FFB, экраны, строки конфига
    void DestroyGameLevel();
    // 0x5DB9B0 - убрать спрайтовый экран из списка и удалить его
    void RemoveSprite(ScreenSprite* sprite);
    // 0x5DB970 - положить объект в кольцевую очередь отложенного удаления
    // (mPendingRemove[10], голова/хвост); при полной очереди запись молча
    // теряется. Разгребает её хвост DrawFrame.
    void QueuePendingRemove(void* obj);

private:
    // 0x5E30D0 - путь к конфигу и чтение [ENV]/[RENDER]
    void ReadConfig(const char* configFile);
    // 0x5E3B40 - главное окно, видеорежим, корневой экран
    void FirstInit();
    // Снимок, заказанный MakeScreenshot: после всего HUD, который рисуется вслед за вводом
    void WriteRequestedPhoto();

    bool mPhotoRequested {};
};

extern GameApp gGameApp; // 0x696770
extern Texture* gScreen2Tex;

// 0x4E2588 - таблица синусов и игра для игровых часов
void SetupSinTableAndOthers(TheGame* game);

// 0x721788 - гейт консольной/дамповой отладки (truck.ini); все записи в mmap-дамп
// кадра идут под ним
extern int32 gConsoleEnabled;
// 0x696B28 / 0x696930 - по кнопкам устройства (input::DeviceKeyCode): "кнопка
// удерживается" и время её нажатия; Draw2D отпускает кнопку через 0.03 с
extern int32 gPadButtonHeld[input::kDeviceKeyCount];
extern float gPadButtonPressTime[input::kDeviceKeyCount];

// 0x67FB7C - цепочка аварийной очистки: ExitGameWithDebug зовёт голову без
// аргументов, каждое звено сохраняет предыдущую и вызывает её после своей работы
typedef int (*ExitCleanupCallback)();
extern ExitCleanupCallback gExitCleanupCallback;

// 0x721798 - Init отработал
extern int32 gAppInitDone;
// 0x721774 - гейт настройки подсистем в FirstInit и их очистки; писателей нет
inline int32 gSkipSubsystemInit = 0;
// 0x5E3B20 - пройти цепочку очистки при закрытии главного окна
void ShutdownSubsystems();

// Мс на clear устройства и на swap/flip кадра
inline float gClearTime = 0.0f; // 0x721768
inline float gSwapTime  = 0.0f; // 0x72176C
// Покадровая съёмка в .\F7DIR (тумблер горячей клавиши printSomeStatistics) и номер следующего
// кадра .\F5DIR/.\F7DIR; сравнение с 9999 знаковое
inline int32 gMakeScreenSeq  = 0; // 0x721780
inline int32 gScreenSeqCount = 0; // 0x721778

// 0x721794 - поток кадра простаивает
extern int32 gAppIsIdle;
