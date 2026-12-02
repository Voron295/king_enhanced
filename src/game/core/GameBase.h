#pragma once
#include "game/core/SceneElement.h"
#include "game/core/SimStep.h"
#include "game/tasks/TaskManager.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/world/RoomRenderParams.h"
#include "graphics/DisplayState.h"
#include "math/Matrix.h"
#include "math/Vector3.h"
#include "math/dVector3.h"
#include "ui/Font.h"

#include <utility>

class SpriteContainer;
class MenuInGamePause;
class TheGame;
class BlockRoom;
class ColPoint;
class InetMessage; // аргумент слота 55
struct ControllerData;

// GameBase - уровень L1 цепочки TheGame, vtable 0x652310. Слоты 0..28 объявлены в SceneElement, новые слоты L1 -
// 29..55; порядок объявления виртуалов совпадает с номерами слотов
class GameBase : public SceneElement {
public:
    // ---- поля L1 ----
    int mLastMainPaletteId {-1};  // прошлокадровый mMainPaletteId; сменился -> mPaletteChangedFlag = 1
    int mStereoEye {};            // при mRenderFlags & kRenderStereo
    int mPendingTimeSet {};       // GameBase::Process: если != 0 - принять mPendingTimePassed
    double mPendingTimePassed {}; // отложенное значение mTimePassed
    Vector3 mViewProbeStart;      // начало отрезка-пробы вида: позиция корневого пространства комнаты (слот 43)
    Vector3 mStreamingPos;        // позиция для фоновой подгрузки (UpdateBackgroundStage -> VisitShapesAtPoint)
    double mPrevFrameTick {};     // GameTimeMs()*0.001 прошлого кадра (BeginFrame: mFrameLen = now - этот)
    // Тайминг профайлера рендера: mRenderTimeStart - метка начала паузы, mRenderTime += (конец - старт).
    // mRenderTime вычитается из dt кадра в BeginFrame, поэтому оба таймбейса - игровой таймер
    double mRenderTime {};      // накопитель
    double mRenderTimeStart {}; // метка старта
    BlockSpace* mRoomRootBlock {};
    // Радиус заметаемой сферы, которой слот 43 пробивает путь вида (ColPoint::mRadius); на него же масштабируется
    // отход от стены
    double mViewCollisionRadius {1.5};
    char* mConfigFileName;     // копия gGameApp.mConfigFileName
    char* mHomeFolder {};      // INSTALL/home + '\\'
    char* mGamePath {};        // INSTALL/base + '\\'
    Matrix mCurrentRoomMatrix; // ctor = identity
    // Блок комнаты из файла уровня на старте сессии; nullptr - комнату грузит PreLoadGame по именам наблюдателя
    // (LoadModuleAndSetRoom)
    BlockRoom* mStartRoomBlock {};
    // Реестр модулей и анимобъектов (vrStateMod); слот 28 - геттер
    ModuleRegistry mModuleRegistry {};
    SpriteContainer* mMenuPauseSpriteContainer {};
    RoomRenderParams mIniParamsData; // отдаётся как mIniParams
    MenuInGamePause* mMenuInGamePause {};
    Font* mMenuFont {};
    // Ввод мыши свободной камеры (слот 37 kEvMouseMove: отклонение курсора от центра экрана), интегрирует слот 44
    double mMouseTurnRate {};  // рыскание
    double mMousePitchRate {}; // тангаж
    double mFreeCamSpeed {};   // скорость полёта свободной камеры (слот 44)
    double mFreeCamStrafe {};  // боковая скорость (режим 0 слота 44; только читается)
    dVector3 mViewPos {};      // позиция камеры/вида (-> Translation в GetViewMatrix)
    // View-углы Эйлера. В GetViewMatrix: mYawOffset + mYawCurrent идёт в RotationZ (рыскание), mPitchCurrent -
    // в RotationX, mRollCurrent - в RotationY
    double mYawCurrent {};
    double mPitchCurrent {};  // слот 44 клампит +-RENDER/tanglimith
    double mRollCurrent {};   // слот 44 режим 2: крен от поворота
    double mYawOffset {};
    double mGlobalRate {0.1}; // -> mRenderer->mGlobalRate
    double mTimePassed {};
    double mFrameLen {0.1};
    // Номер кадра, растёт в PrepareFrame: все виды одного кадра видят одно значение
    uint32 mPreparedFrame {};
    // Режим вида (F2/F3/F4 и средняя кнопка мыши в слоте 37; читатели - слоты 39/43/44). В kViewModeOrbit слот 43
    // возвращает углы вида, снятые до вызова слота 44
    enum : int32 {
        kViewModeFly     = 0,
        kViewModeOrbit   = 1,
        kViewModeFlyBank = 2, // полёт с креном от поворота
    };
    int mViewMode {kViewModeFly};
    // Ввод свободной камеры (слот 37)
    enum : int32 {
        kViewInputLeftButton  = 0x1,
        kViewInputRightButton = 0x2,
        kViewInputReset       = 0x4, // пробел, сброс в слоте 44
        kViewInputReverse     = 0x8, // Backspace, реверс скорости
    };
    int mViewInputFlags {};
    TaskManager mTaskManager;
    // Кадр рисует текущее состояние без задач: время и мир не шагают (новый снимок под паузой)
    bool mRedrawOnly {};
    // Фиксированный шаг расчёта: проходы планировщика без отрисовки, отрисовка раз за кадр
    SimStep mSimStep;
    bool mFixedStepActive {};  // включён фиксированный шаг: весь кадр, включая Draw2D
    bool mTailPending {};      // хвост последнего прохода ещё не выполнен
    bool mStereoStages {};     // созданы стадии второго глаза
    bool mFgOverlay[2] {};     // итог UpdateForegroundStage последнего прохода по глазам
    int32 mFramePasses {};     // проходов расчёта в этом кадре
    double mDrawRate {};       // длина кадра: шаг отрисовки деревьев, моря и экранных анимаций
    bool mKeysAwaitPass {};    // кадр без прохода: нажатия не сбрасываются
    double mDrawnTime {};      // время кадров с фиксированным шагом: сумма для средней длины кадра
    int32 mDrawnFrames {};     // и число этих кадров

    uint32 mRenderFlags {};    // биты kRender*, публикуется в gRenderStateFlags
    int mSessionEndPending {}; // GameBase::Process при простое фоновой загрузки -> слот 35 OnSessionEnd
    // Гейт коллизии вида со сценой; TheGame::PreLoadGame сбрасывает в 0. При нуле слот 43 делает один проход
    // запроса с colFlags = 0 и не отталкивает камеру
    int mIsViewCollisionEnabled {1};
    int mDebugTime {}; // ENV/debugtime
    // Выход из игры запрошен: ставят PauseMenuCommand (код 4) и сообщение реплея 0x3B8, обрабатывает
    // GameApp::ProcessFrame
    int mExitToMenuPending {};
    int mIsViewUpdateTaskEnabled {1}; // флаг задачи taskinternal id 40
    double mXPyramid {0.8};           // RENDER/xpyramid
    double mYPyramid {0.6};           // RENDER/ypyramid
    double mStereoSeparation {};      // ENV/stereo: разнос глаз
    double mStereoAngle {};           // ENV/stereo: угол (рад)
    int mPaletteChangedFlag {};       // BeginFrame ставит 1 при смене палитры, EndFrame применяет и сбрасывает
    GraphicsPalette mPalette;

    // 0x5DC450: окно на весь текущий экран приложения, настройки ENV/RENDER/
    // INSTALL из конфига, mRenderFlags публикуется в gRenderStateFlags
    explicit GameBase(Rect* rect);

    // 0x5DDAD0
    ~GameBase() override;

    // 0x5E00F0 (слот 17) - завершение уровня L1: снос реестра модулей и всех списков задач. TheGame::EndLevel
    // зовёт это тело прямым вызовом
    int EndLevel() override;

    // 0x5E16A0 / 0x5E16B0 (слоты 5/6) - размер окна берётся у приложения, а не у элемента; this не читается
    int GetWidth() override;
    int GetHeight() override;

    // 0x4E0220 (слот 28) - геттер реестра загруженных модулей
    ModuleRegistry* GetModuleRegistry() override { return &mModuleRegistry; }

    // 0x5DBA00 / 0x5DBB30 (слоты 10/11) - поверхность (база ScreenElement) и пересоздание GameRenderer;
    // слот 11 сохраняет mFrameMarker
    void InitGraphicsData(int width, int height, int depth, int flags) override;
    void InitGraphicsRect(Rect rect) override;

    // 0x4E01E0 (слот 13) - оконное событие уходит в слот 37, возврат 0
    int ProcessEvents(void* controllerData) override;
    // 0x5DBAF0 (слот 14) - F5..F7 - прямо в ProcessKeyEvent L1, F9 - переключить рендер моделей, прочее -
    // в слот 13
    int Draw(void* controllerData) override;

    // 0x5E16C0 (слот 12) - тело одного кадра: сброс таймингов -> Clear/BeginScene -> первокадровая настройка ->
    // драйвер задач (mTaskManager.Tick) -> EndScene -> запись таймингов -> конец сессии
    void ProcessRender() override;
    // Стадии в проходе делают только логику, отрисовка - DrawDeferredFrame раз за кадр
    bool IsFixedStepActive() const { return mFixedStepActive; }
    // Кадр без проходов расчёта (пауза): накладка гасит заявки HUD сама
    void EndFixedStepFrame() { mFixedStepActive = false; }
    // Шаг времени для того, что считается в отрисовке и интерфейсе раз за кадр: длина кадра с
    // фиксированным шагом, mGlobalRate без него
    double GetDrawRate() const { return mFixedStepActive ? mDrawRate : mGlobalRate; }
    // Сколько раз за кадр отрисовка пускает то, что мир порождает за тик (искры сварки): с фиксированным
    // шагом по разу на проход кадра, без него один
    int32 GetDrawSpawnCount() const { return mFixedStepActive ? mFramePasses : 1; }
    // Средняя длина кадра при фиксированном шаге: тики идут проходами, а не кадрами
    double GetAverageFrameLength() const { return mDrawnFrames > 0 ? mDrawnTime / mDrawnFrames : 0.0; }
    // Кадр, который идёт проходами фиксированного шага: ProcessRender вызовут для видимой игры, первый
    // кадр сессии идёт целиком
    bool RunsFixedStepFrame() const { return (bFlags & kScreenVisible) != 0 && mTaskManager.mTickCount > 0 && UsesFixedStep(); }
    // Кадр прошёл без прохода расчёта: одноразовые нажатия клавиш ждут прохода. Ответ - раз за кадр
    bool TakeKeysAwaitPass() { return std::exchange(mKeysAwaitPass, false); }

    // 0x5DF660 (слот 25) - рендер текущей комнаты под матрицей вида. Живой путь - прямой вызов из
    // TheGame::RenderRoom
    void* RenderRoom() override;
    // 0x5DFA00 (слот 26) - фон и скайдом с замером gBackgroundTime. Зовёт стадия 30 после UpdateBackgroundStage
    void* RenderBackground() override;
    // 0x5DFF30 (слот 27) - передний план под обратной матрицей позы и база SceneElement с замером
    // gForegroundTime. Зовёт стадия 10 перед UpdateForegroundStage
    void* RenderForeground() override;

    // Логика стадий тика вокруг отрисовки фона и переднего плана (EngineTask 30/31
    // и 10/11). Стадия 30: UpdateBackgroundStage -> RenderBackground. Стадия 10:
    // RenderForeground -> UpdateForegroundStage -> DrawForegroundOverlay, если
    // UpdateForegroundStage вернул true.
    // База: заявка фоновой подгрузки модуля мира по форме-маркеру у mStreamingPos
    virtual void UpdateBackgroundStage();
    virtual bool UpdateForegroundStage();
    virtual void DrawForegroundOverlay();
    // Подготовка кадра перед первым видом (стадия 20 до RenderRoom): всё, что шагает
    // раз за кадр. Кабина и зеркала рисуют её результат без своего шага
    virtual void PrepareFrame();

    // 0x5DF340 - разложить позу на mViewPos и углы; текущие углы вида подтягиваются к углам позы, оставаясь
    // не дальше 0.001 рад, а позиция позы становится позицией стриминга
    void SetViewFromPose(Matrix* pose);
    // 0x5DF4D0 - пересадить вид в комнату room с позой pose: углы - SetViewFromPose, матрица корневого
    // пространства комнаты - поворот по текущим углам плюс позиция позы. Возврат - room
    BlockRoom* PlaceViewInRoom(BlockRoom* room, Matrix* pose);

    // 0x5DBCB0 - обратная к позе вида (FromPosAndRot по mViewPos и углам), то есть матрица мир -> вид
    Matrix GetInversePoseMatrix();

    // 0x5DC1B0 - полный путь mGamePath + subPath в общем статическом буфере: возвращённую строку надо
    // скопировать до следующего вызова. mGamePath == ".\\" даёт пустой префикс
    char* GetFullPath(const char* subPath);

    // 0x5DC250 - полный путь к файлу уровня в другом общем статическом буфере: mGamePath (кроме ".\\") +
    // subFolder (кроме ".\\") + fileName. Возврат живёт до следующего вызова
    char* GetFullPathToFile(const char* subFolder, const char* fileName);

    // 0x5DBC40 - матрица вида из mViewPos и углов (mYawOffset + mYawCurrent / mPitchCurrent / mRollCurrent):
    // RotationY * RotationX(-rotY) * RotationZ * Translate
    Matrix GetViewMatrix();

    // 0x5DE520 / 0x5DE540 - начало и конец паузы, вырезаемой из шага кадра (mRenderTimeStart / mRenderTime)
    void RenderTimerStart();
    void RenderTimerStop();

    // --- Новые виртуалы L1 (слоты 29..55), порядок объявления = номер слота ---
    virtual int CreateInGameMenu();   // слот 29
    virtual void InitInternalTasks(); // слот 30
    virtual void PreLoadGame();       // слот 31
    virtual void Nullsub32() {}       // слот 32
    virtual void Nullsub33() {}       // слот 33
    virtual void OnSessionStart();    // слот 34
    // Хвост перезапускает сессию: слот 31 (PreLoadGame - загрузчик следующего заезда), затем слот 30
    // (InitInternalTasks)
    virtual void OnSessionEnd();                        // слот 35
    virtual void TeardownLevel();                       // слот 36
    virtual int ProcessKeyEvent(ControllerData* event); // слот 37
    // Пустой на всех уровнях; слот 43 отдаёт сюда снимок последнего попадания запроса вида
    virtual void OnViewHit(ColPoint* hit) {} // слот 38
    // слот 39
    virtual int PushViewOutOfWall(Matrix* viewMatrix, Matrix* roomMatrix, ColPoint* hit);
    virtual int PauseMenuCommand(int a); // слот 40
    virtual void Nullsub41() {}          // слот 41
    virtual int DrawPauseScreen();       // слот 42
    virtual int UpdateView();            // слот 43
    virtual int UpdateFreeCamera();      // слот 44
    // Слоты 45/46: тайминг кадра и палитра. TheGame::BeginFrame/EndFrame зовут эти базовые тела обычным вызовом
    // С фиксированным шагом проход берёт из них только логику, отрисовочную половину
    // (BeginFrameRender / EndFrameRender) зовёт DrawDeferredFrame
    virtual int BeginFrame(); // слот 45
    virtual void EndFrame();  // слот 46

    // слот 47
    virtual int LoadGameModuleFromFolder(char* subFolder, char* b3dName, char* resName);
    // слот 48
    virtual int LoadGameModuleFromCurrentDir(char* b3dName);
    // слот 49: обёртка LoadBaseModule + ProcessLink
    virtual char* LoadModuleAndProcessLink(char* subFolder, const char* moduleName);
    // слот 50 0x4E0200: слот 49 с корневым путём ".\\"
    virtual char* LoadModuleFromCurrentDir(const char* moduleName);
    virtual int UnloadModules(); // слот 51
    // слот 52
    virtual int CreateRootGameModule(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    // слот 53. Возврат int - по сигнатуре уровней L2+
    virtual int ProcessNetMessage(int msgId, char* data, int a3);
    // слот 54. Возврат int: TheGame::PreLoadGame отдаёт его наружу как свой результат. Живое тело -
    // SyncGame::PumpMessagesAndReplay
    virtual int PumpMessagesAndReplay();
    // Слот 55; живая реализация - SyncGame: разбирает блок принятого сообщения по типу, у типа 0x78 фолбэк
    // в слот 53. applyInterp - гейт интерполяции позы, t - её коэффициент
    virtual int ApplyNetMessageBlock(InetMessage* msg, int32 applyInterp, float t) { return 0; }
    // Начало прохода фиксированного шага: заявки на один кадр, которые гасит отрисовка, гаснут
    // в первом проходе кадра - кадр без прохода рисует их снова, а не теряет
    virtual void BeginSimPass() {}

private:
    // Кадр при mRedrawOnly
    void RedrawFrame();
    // Отрисовочные половины BeginFrame и EndFrame
    int BeginFrameRender();
    void EndFrameRender();
    // Флаги PreRender: без звука устройства и при перерисовке звуки блоков не обновляются
    int PreRenderFlags() const;
    bool UsesFixedStep() const;
    // Кадр с фиксированным шагом: долг часов проходами, затем одна отрисовка
    void RunFixedStepFrame();
    // Хвост прошлого прохода, ввод игрока, голова нового
    void RunSimPass();
    // Довести начатый проход до конца перед возвратом к шагу по кадру
    void FinishDeferredPass();
    void DrawDeferredFrame();
};
