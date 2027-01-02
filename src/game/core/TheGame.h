#pragma once
#include "game/core/ItemSyncGame.h"

// TheGame - корневой контроллер игровой сцены (своих полей не добавляет), gTheGame. Иерархия:
// DoubleLinkedNode -> ScreenElement -> SceneElement -> GameBase (L1) -> SyncGame (L2) -> ItemSyncGame (L3) ->
// TheGame (L4), vtable L4 0x64D6C8, 58 слотов. Инстансы цепочки строятся только как TheGame: тела слотов, которые
// TheGame переопределяет, на уровнях L1..L3 живы лишь как базы прямых вызовов
class GameModule;
class OvlBase;

class TheGame : public ItemSyncGame {
public:
    TheGame(Rect* rect);

    // 0x5C5B80 - выдать локальный сетевой идентификатор предмета: первый нулевой байт в
    // ItemSyncGame::mNetItemIdUsed[1000], байт := 1, возврат mNetItemIdBase + idx * 10. Переполнение ->
    // LogError("anmindex limit") и возврат -1
    int32 AllocNetItemId();

    // 0x5C5BC0 - вернуть в пул локально выданный сетевой идентификатор предмета: при netId <= 1000000 гасится
    // байт mNetItemIdUsed[(netId - mNetItemIdBase) / 10]. Нижней границы нет
    void ReleaseNetItemId(int32 netId);

    // 0x4E0660 (слот 17) - завершение уровня (teardown блоков, задач и записи, сброс viewer, имя комнаты
    // "None_Room", авто-центр джойстика off)
    int EndLevel() override;

    // 0x4E05E0 (слот 34) - старт игровой сессии (джойстик, звуки вида, сетевые id, пирамида проекции, главные
    // объекты сцены) -> AEffectsInit
    void OnSessionStart() override;

    // 0x4E0770 (слот 35) - конец игровой сессии (сброс viewer, ввода и курсора, пересоздание рендерера под
    // HUD-прямоугольник) -> AEffectsRestart
    void OnSessionEnd() override;

    // 0x4E0980 (слот 25) - сброс 2 глобалов кадра и RenderRoom L1
    void* RenderRoom() override;

    // Логика стадии фона (часть слота 26): очередь событий (слот 19), затем заявка фоновой подгрузки базы
    void UpdateBackgroundStage() override;

    // 0x4E0C60 (слот 37) - клавиши Pause/Esc - в ProcessKeyEvent L1, F1..F3 - сперва закрытие паузы и панели
    // записи, F5..F7 при gConfF5F6F7 - в L1 и затем вьюеру; остальное - обработчику вьюера
    int ProcessKeyEvent(ControllerData* event) override;

    // Логика стадии переднего плана (часть слота 27): прокачка сети (слот 54), "after events"
    // сетевых предметов реестра и отсев дальних TreeBox
    bool UpdateForegroundStage() override;
    // 2D-слой HUD Viewer'а (хвост слота 27)
    void DrawForegroundOverlay() override;
    // Данные кадра: прямоугольник вида, окружение погоды, лампы светофоров, колёса
    // машин-гостей, видимость машин
    void PrepareScene() override;
    // Вид заезда и вид кабины занимают кадр под верхней полосой приборов
    void SyncViewRects();
    // Террейн, море, ветер деревьев и список фонарей их подсветки, тени и блики машин
    void StepScene() override;

    // 0x4E0C00 (слот 45) - начало кадра: база GameBase::BeginFrame, gGameTimeBias (не читается) и сброс
    // четырёх групп счётчиков статистики. Возврат 0
    int BeginFrame() override;

    // 0x4E0BF0 (слот 46) - конец кадра: GameBase::EndFrame, своей работы у уровня нет
    void EndFrame() override;

    // 0x4E0830 (слот 30) - база L1 (внутренние render-задачи), затем Viewer текущей сессии (флаги 0x80/0x40/0x1,
    // Init) и - вне клиента мультиплеера - TaskTrafficLight. Хвост - InitHudAndSpawnTasks
    void InitInternalTasks() override;

    // 0x4DF840 (слот 56) / 0x4DF8D0 (слот 57) - сперва база L3 (заглушка, всегда 0), при нуле - спавнер:
    // SpawnWorldObjectByName у слота 56, ветвление по id / 100000 у слота 57
    void SpawnWorldObject(char* moduleName, char* containerName, char* nodeName, int32 taskId, float nodeRadius, int32 vrIndex, Matrix pose, int32 netId) override;
    void SpawnWorldObjectById(char* moduleName, char* containerName, char* nodeName, int32 taskId, float nodeRadius, int32 vrIndex, Matrix pose, int32 netId) override;

    // 0x512510 (слот 22) - пути модуля: mGamePath + каталог режима (ENV / MENV / MTR / MTB), "<имя>.b3d" и "<имя>.res"
    int GetPathsForModuleName(const char* moduleName, std::string& outPath, std::string& outB3dName, std::string& outResName) override;

    // 0x56DD70 (слот 23) - пост-обработка загруженного модуля: регистрация его anmobj-блоков в реестре VR-модулей,
    // кадр skyMirrorKey по облачности, ter-текстуры и стартовый вид терраина для "aa"/"tr", onModuleLoadX, отражение
    // у материалов mat_refl_road
    void OnModuleLoaded(GameModule* module) override;

    // 0x571EB0 (слот 31) - загрузчик игровой сессии: бюджет видеопамяти реестра модулей, блоки классов
    // анимобъектов, подмена колбэков загрузки/выгрузки на CreateVehicle, ini-параметры времени и погоды, старт мира
    // (ветка "tball" сетевого матча либо обычная - профиль, сейв, xAiStartWorld, карта), море, терраин и перемотка
    // файла реплея
    void PreLoadGame() override;

    // 0x5110D0 (слот 29) - строит меню паузы MenuInGamePause (8 кнопок), регистрирует в GameApp, активирует;
    // тело - в MenuInGamePause.cpp
    int CreateInGameMenu() override;

    // 0x511BB0 (слот 40) - роутер команд меню паузы, 9 команд (ESC 27, load 110, exit-main 163, sound 164,
    // ctrl 165, техпомощь 166, save 167, restart 168, exit-game 169), каждая со своей SP/MP-веткой.
    // Возврат: 1 для известной команды, 0 иначе; тело - в MenuInGamePause.cpp
    int PauseMenuCommand(int subtype) override;

    // Слот 44: свободная камера L1 на живом объекте отключена
    int UpdateFreeCamera() override { return 0; }

    // 0x4E0D60 (слот 53) - диспетчер входящего сетевого сообщения: пять обработчиков подряд, выход на первом,
    // вернувшем != 0. Аргументы приходят от слота 55: msgId = тип блока 0x78, data = буфер разбора, size = длина
    // payload'а. Живой путь - воспроизведение реплея (.tr): насос слота 54 читает пакеты из файла и гонит их сюда.
    // Ни data, ни size не проверяются
    int ProcessNetMessage(int msgId, char* data, int size) override;
};

extern TheGame* gTheGame;
// 0x6974E4 - текущий инстанс игры, отдельный глобал от gTheGame; ставится в GameApp при старте игры
extern TheGame* gTheGameInstance;
// 0x696244 - третий отдельный глобал-указатель на тот же инстанс (его читают движок света, рендер
// растительности терраина и др.)
extern TheGame* gTheGamePtr;

// Четвёрка флагов HUD, которую раскладывает ApplyHudFlagMask; bit9 читает ещё Vehicle::make_new_Pos
inline int32 gHudFlag0    = 0; // 0x6CE39C
inline int32 gHudFlagBit6 = 0; // 0x6CE3A0
inline int32 gHudFlagBit8 = 0; // 0x6CE3A4
inline int32 gHudFlagBit9 = 0; // 0x6CE3A8
// 0x6F33D8 / 0x6F33DC - рабочие копии пары gSaveStatOpt3/4 на текущий заезд: их читают TaskPager::Draw,
// SaveGameMetadata и HandleGameplayEvent. gRaceOpt3 выбирает координаты путевой точки
inline int32 gRaceOpt3 = 0;
inline int32 gRaceOpt4 = 0;
// 0x696354 - режим осмотра дороги: ini EFFECTS/roadview == "on", отладочный
// Ctrl+G копирует сюда переключённый show_guilty
inline int32 gRoadViewEnabled = 0;
// 0x6F34F4 - число кадров записи реплея: int за 8 байт до конца файла (хвост {0xFFFFFF00, 4, номер
// последнего кадра, 4}), читает PreLoadGame при старте воспроизведения. Граница перемотки по mReplayFrameNumber
extern int32 gReplayFrameCount;
// 0x67B734 - id VR-модуля машины игрока, который заезд догружает в рамках бюджета памяти, когда машины
// ещё нет. Пишут PreLoadGame и RacePlayerEventHandler
extern int32 gVrModuleIdToLoad;
// 0x6F342C - база слота VR-модуля машины игрока: обычно 8 * GameApp::field_1B0, в сетевом "tball" - само
// field_1B0 (из него же выводятся id модуля gVrModuleIdToLoad = +100000 и позиция машины на поле). Смысл
// field_1B0 не установлен
extern int32 gVrModuleSlotBase;

// 0x56E530 - вторая половина слота 30: HUD заезда (маски и текстуры иконок), зеркало заднего вида, задачи
// TaskMess/TaskInfo/TaskPager/TaskTrfLights и стартовый роутер. Свободная функция: метод занял бы слот vtable,
// которого у TheGame нет. iniPath не читается: путь к INI берётся из gGameApp
void InitHudAndSpawnTasks(TheGame* game, const char* iniPath);

// 0x56F660 - пересчитать груз машины игрока по его заказам: сумма масс и объёмов (единица груза * число упаковок
// по всем заказам текущего игрока) уходит в слот 42 прикреплённой машины, затем апгрейды игрока
// (ApplyPlayerUpgradesToVehicle). Без игрока - только апгрейды
void ApplyOrderCargoToVehicle();

// 0x597260 - FOV-множители текущей комнаты: X = 2.0 при Viewer::mCameraMode != 0, иначе ini EFFECTS/xpyramid;
// Y = X * высота / ширина
void UpdateRoomViewScale(TheGame* game);

// 0x67E180 - EFFECTS/xpyramid; -1.0 в образе означает "ещё не читали".
inline double gXpyramid = -1.0;
// 0x6F34C4 / 0x6F34C8 - кластеры фонов "fon_main_cl" и "fon_mount_cl"
inline OvlBase* gFonMainCluster  = nullptr;
inline OvlBase* gFonMountCluster = nullptr;
