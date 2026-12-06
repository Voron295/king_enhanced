#include "MenuGameStart.h"

#include "MainMenu.h"
#include "MenuControls.h"
#include "MenuGraphics.h"
#include "MenuHost.h"
#include "MenuNode.h"
#include "MenuPopup.h"
#include "MenuRecord.h"
#include "core/GameApp.h"
#include "core/InstallType.h"
#include "core/LoadTimer.h"
#include "core/LoadingState.h"
#include "core/Log.h"
#include "core/StringHelpers.h" // RemoveDoubleSpacesFromString
#include "game/ai/Player.h"     // AI_Player - полный тип узла PlayerIdNode
#include "game/ai/Present.h"    // PresentModuleCallback
#include "game/ai/RacePlayerEvents.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/core/SceneElement.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/ovl/Cluster.h"
#include "game/ovl/OvlBase.h"
#include "game/tasks/wipers/TaskWipersBase.h" // SetRainDetailMode
#include "game/vehicle/VehicleNodes.h"        // SetCaseSwitch
#include "game/vrstate/ModuleRegistry.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/RoomRenderParams.h"
#include "game/world/WorldLoad.h"
#include "graphics/GfxSurface.h"
#include "graphics/GraphicsDevice.h"
#include "graphics/LightManager.h"
#include "graphics/Mask.h"
#include "graphics/MirrorObj.h"
#include "graphics/Texture.h"
#include "io/ConfigHelpers.h"
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "ui/Font.h"
#include "ui/hud/HudLayout.h"
#include "ui/menu/ingame/InGameMenu.h"        // SetMasterVolumeScaled (общий хелпер)
#include "ui/menu/ingame/MenuInGameSound.h"   // gMenuInGameSound->GetSfxVol() при старте
#include "ui/menu/ingame/MenuRecordHud.h"
#include "ui/menu/movie/ScreenElementMovie.h" // PlayMovie (заставка новой игры)
#include "ui/sprite/SpriteList.h"
// Внутриигровые меню
#include "graphics/DisplayState.h"
#include "platform/Window.h"
#include "ui/menu/MenuEndGame.h"
#include "ui/menu/ingame/MenuInGameConnect.h"
#include "ui/menu/ingame/MenuInGameCtrl.h"
#include "ui/menu/ingame/MenuInGameExit.h"
#include "ui/menu/ingame/MenuInGameGas.h"
#include "ui/menu/ingame/MenuInGameLoad.h"
#include "ui/menu/ingame/MenuInGameMy.h"
#include "ui/menu/ingame/MenuInGameRadio.h"
#include "ui/menu/ingame/MenuInGameRadioSearch.h"
#include "ui/menu/ingame/MenuInGameSave.h"
#include "ui/menu/ingame/MenuInGameService.h"

#include <algorithm>
#include <cstring>
#include <string>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

// 0x6CED88 - защёлкнутое имя сохранёнки для сетевого запуска: при a2 != 0 сюда
// кладут аргумент (или null), при повторном заходе с a2 == 0 берут обратно.
// Кроме StartGameFromMenu его никто не трогает.
static char* gPendingSaveName = nullptr;
// 0x6CEB7C - буфер под это имя (копия аргумента)
static char gPendingSaveNameBuf[260] = {};
// 0x6F2D38 - второй читатель - MenuPopup
char gSaveGameToLoad[128] = {};
// 0x6CEC84 - второй читатель - SetMenuActiveCallback
MenuMouse* cursor_aMsk = nullptr;

// 0x512E00. Подготовка графики к загрузке уровня: переинициализировать 2D-кластер
// меню, задать видеорежим (AdjustWin) по упакованному ini, перегрузить шрифты меню
// (matrix1/matrix2/menublk) и создать движок света gLightManager. Возвращает его
// (вызыватель результат не использует). Второй аргумент не читается.
static LightManager* PrepareStartGame(TheGame* game, int /*flags*/) {
    if (gMenuCluster) {
        gMenuCluster->Reinit();
    }
    gMenuFontBackup = gMatrix1Font; // вернёт RestoreGraphicsForMainMenu при выходе

    if (gMenuGraphics->GetVideoIni() & MenuGraphics::kVideoChangeMode) {
        platform::HideSystemCursor();
    }

    game->mRenderFlags |= kRenderZBuffer;
    gRenderStateFlags |= kRenderZBuffer;
    ScreenElement* screen = gGameApp.mRootScreen;
    gGameApp.mClearMode   = -1;

    // чёрный кадр (двойная буферизация - дважды)
    screen->pGraphicsData->SetupViewport();
    screen->pGraphicsData->ClearDevice(SurfaceColor::Argb(0xFF000000));
    screen->SwapBuffers();
    screen->pGraphicsData->ClearDevice(SurfaceColor::Argb(0xFF000000));
    screen->SwapBuffers();

    int depth = kDepth8;
    if ((gMenuGraphics->GetVideoIni() & MenuGraphics::kVideoDepthMask) == kDepth16) {
        depth = kDepth16;
    }

    // без штатного режима в video_ini разрешение не меняется
    int32 frameWidth  = 0;
    int32 frameHeight = 0;
    if ((gMenuGraphics->GetVideoIni() & MenuGraphics::kVideoChangeMode) && gMenuGraphics->GetGameFrameSize(frameWidth, frameHeight)) {
        gGameApp.AdjustWin(frameWidth, frameHeight, depth, gGameApp.mDrawFlags | GetStandardGraphicsFlags() | GfxSurface::kZBuffer);
    }

    if (gMenuGraphics->GetVideoIni() & MenuGraphics::kVideoChangeMode) {
        platform::HideSystemCursor();
    }

    gDepthMode = kDepth16;

    gMatrix1Font = Font::LoadFromFile("matrix1.fon");
    gMatrix2Font = Font::LoadFromFile("matrix2.fon");
    gMenublkFont = Font::LoadFromFile("menublk.fon");
    SetMenuActiveCallback(0, 0);

    // ещё пара чёрных кадров уже в новом видеорежиме
    screen->pGraphicsData->SetupViewport();
    screen->pGraphicsData->ClearDevice(SurfaceColor::Argb(0xFF000000));
    screen->SwapBuffers();
    screen->pGraphicsData->ClearDevice(SurfaceColor::Argb(0xFF000000));
    screen->SwapBuffers();

    // число источников света - от слайдера детализации
    int lightCount = 4 * gMenuGraphics->GetDetailLevel() / 100 + 4;

    gLightManager = new LightManager(lightCount);
    return gLightManager;
}

// Полоса загрузки: gLoadingBarProgress растёт по ходу загрузки, отношение к
// gLoadingBarTotal и есть заполнение.
static int gLoadingBarProgress = 0;   // 0x6CED70
static int gLoadingBarTotal    = 800; // 0x675468
// Картинка фона загрузки и бегунок полосы (их же рисует MenuPopup::RenderMenu)
Texture* loadpixTxr           = nullptr; // 0x6CED7C
static Texture* loadrunnerTxr = nullptr; // 0x6CED80

// 0x510510. Сбросить прогресс, назначить "вес" загрузки под режим (реплей 900,
// сеть 900/970 по типу гонки, одиночная 3550 для сохранёнки и 4000 для новой
// игры) и подгрузить текстуры полосы под режим глубины ресурсов.
static void InitLoadingBar() {
    gLoadingBarProgress = 0;

    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        gLoadingBarTotal = 900;
    } else if (gMenuControls->GetMultiplayerMode()) {
        gLoadingBarTotal = gMenuHost->GetRaceType() >= MenuHost::kRaceTBall ? 900 : 970;
    } else {
        gLoadingBarTotal = gSaveGameToLoad[0] ? 3550 : 4000;
    }

    // Каталог здесь без подчёркивания ("m15\\"), в отличие от "m_15\\" у курсора и
    // кнопок внутриигровых меню
    if (GetDepthModeForRes() == kResDepth15) {
        loadpixTxr    = NamedResourceStorage::GetByName<Texture>("m15\\loadpix.txr");
        loadrunnerTxr = NamedResourceStorage::GetByName<Texture>("m15\\loadrunner.txr");
    } else if (GetDepthModeForRes() == kResDepth16) {
        loadpixTxr    = NamedResourceStorage::GetByName<Texture>("m16\\loadpix.txr");
        loadrunnerTxr = NamedResourceStorage::GetByName<Texture>("m16\\loadrunner.txr");
    }
    // При режиме не 15 и не 16 бит текстуры не грузятся, а флаги ниже читаются по
    // прежним (в первый раз - нулевым) указателям

    if ((loadpixTxr->mFlags & 2) == 0) {
        loadpixTxr->AllocSurface(0);
    }
    if ((loadrunnerTxr->mFlags & 2) == 0) {
        loadrunnerTxr->AllocSurface(0);
    }
}

// --- HUD-раскладка при входе в игру (читают также DrawRightSideHud/DrawLoadingBar) ---
int32 gRightSideBarOffsetX = 0; // 0x6CED3C
int32 gRightSideBarOffsetY = 0; // 0x6CED40
// Не чаще одного кадра полосы за этот интервал: на нём же обслуживается окно
static const double kLoadingBarFrameMs = 33.0;
static int64 gLoadingBarLastFrame      = 0;

// 0x5105F0. Прогресс растёт на каждом тике, а кадр с полосой выводится не чаще
// kLoadingBarFrameMs и без ожидания обновления экрана. Рисует только во время
// входа в игру.
void DrawLoadingBar() {
    if (!IsGameLoading()) {
        return;
    }
    ++gLoadCounters.mLoadingBarCalls;
    int step = gLoadingBarProgress++;
    if (step < 0) {
        step = 0;
    }
    if (step > gLoadingBarTotal) {
        step = gLoadingBarTotal;
    }
    const int64 now = LoadTimer::Now();
    if (gLoadingBarLastFrame != 0 && LoadTimer::ToMs(now - gLoadingBarLastFrame) < kLoadingBarFrameMs) {
        return;
    }
    gLoadingBarLastFrame = now;
    PumpLoadingMessages();
    if (platform::IsMainWindowMinimized()) {
        return;
    }
    ScreenElement* const screen = gGameApp.mRootScreen;
    screen->pGraphicsData->SetupViewport();
    screen->pGraphicsData->ClearGraphicsBuffers();
    const HudSpace space = GetLoadingScreenSpace(loadpixTxr->mWidth, loadpixTxr->mHeight);
    const DrawTransformScope transform(space.mScale, space.mOriginX, space.mOriginY);
    Rect src {0, 0, 0, 0};
    const int32 x = (space.mWidth - loadpixTxr->mWidth) / 2;
    const int32 y = (space.mHeight - loadpixTxr->mHeight) / 2;
    DrawTexture2(screen->pGraphicsData, x, y, loadpixTxr);
    src.left   = -x;
    src.top    = 0;
    src.right  = space.mWidth * step / gLoadingBarTotal + src.left;
    src.bottom = loadrunnerTxr->mHeight;
    DrawTextureRect(screen->pGraphicsData, loadrunnerTxr, &src, 0, y + 552);
    {
        const LoadTickAccumulator flipTime(gLoadCounters.mFlipTicks);
        gGraphicsDevice.SetPresentVsync(false);
        screen->pGraphicsData->Flip();
        gGraphicsDevice.SetPresentVsync(true);
    }
    ++gLoadCounters.mLoadingBarFlips;
}

static const char* GetLoadKindName() {
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        return "replay";
    }
    if (gMenuControls->GetMultiplayerMode()) {
        return gSaveGameToLoad[0] ? "network, saved game" : "network, new game";
    }
    return gSaveGameToLoad[0] ? "saved game" : "new game";
}

// 0x5C4380 - маркер начала записи реплея: -4096, 0, 0.
static void WriteReplayHeader(SyncGame* game) {
    if (game->mReplayFile && game->mReplayRecording) {
        WriteIntToFile(-4096, game->mReplayFile);
        WriteIntToFile(0, game->mReplayFile);
        WriteIntToFile(0, game->mReplayFile);
    }
}

// 0x512680 - сброс флагов реплея и открытие файла записи (режим 1) или
// воспроизведения (режим > 1).
void OpenRecordReplayFile() {
    gTheGame->mReplayRecording = 0;
    gTheGame->mReplayPlaying   = 0;
    if (!gMenuControls->GetRecordPlayState()) {
        return;
    }
    if (gTheGame->mReplayFile) {
        fclose(gTheGame->mReplayFile);
        gTheGame->mReplayFile = nullptr;
    }
    const int state = gMenuControls->GetRecordPlayState();
    if (state == kRecordOn) {
        gTheGame->mReplayRecording = 1;
        std::string fileName       = std::string(gMenuRecord->GetRecordName()) + ".tr";
        const char* name           = RemoveDoubleSpacesFromString(fileName.data());
        if (!name || !*name) {
            name = "tr.tr";
        }
        gTheGame->mReplayFile = FilePath::OpenFile(name, "wb");
        WriteReplayHeader(gTheGame);
    } else if (state > kRecordOn) {
        gMenuControls->SetMapShowState(0);
        gMenuControls->CloseHudPanels();
        const char* recordName = gMenuRecord->GetRecordsList()->GetActiveRowText();
#ifdef KING_TEST_HARNESS
        recordName = harness::OverrideReplayName(recordName);
#endif
        std::string fileName;
        const char* name;
        if (recordName && *recordName) {
            fileName = std::string(recordName) + ".tr";
            name     = fileName.c_str();
        } else {
            name = "demo.tr0";
        }
        gTheGame->mReplayFile        = FilePath::OpenFile(name, "rb");
        gTheGame->mReplayPlaying     = 1;
        gTheGame->mReplaySpeed       = 1.0;
        gTheGame->mReplayFrameNumber = 0;
    }
}

// 0x510720. Модуль <path><name>.b3d + .res с суффиксом по уровню
// детализации текстур; у "trucks" суффикс на ступень грубее.
static GameModule* LoadGameResource(const char* path, const char* name) {
    std::string b3dName = std::string(name) + ".b3d";
    std::string resName = std::string(name) + ".res";
    return gTheGame->LoadGameModule(gTheGame->GetFullPath(path), b3dName.data(), resName.data());
}

// 0x512880. Общие ресурсы уровня, затем либо панель реплея, либо
// загрузка мира (ENV / MENV / MTR по режиму сети), детализация и бюджет
// видеопамяти, файл реплея.
void InitSomeLoadingAndRecordPlayData() {
    gTheGame->mDrawLoadingBarFunc = DrawLoadingBar;
    SetRainDetailMode(0);
    {
        const LoadTimer timer("LoadGameResource common");
        LoadGameResource("COMMON\\", "common");
    }
    LoadResModule("COMMON\\", "esc");
    {
        const LoadTimer timer("LoadGameResource cabines");
        LoadGameResource("COMMON\\", "cabines")->mLoadProgressCallback = nullptr;
    }
    {
        const LoadTimer timer("LoadGameResource trucks");
        LoadGameResource("COMMON\\", "trucks")->mLoadProgressCallback = nullptr;
    }
    if (const char* err = gNamedResourceStorage.ProcessLink()) {
        LogError(err, nullptr);
    }

    gMenuControls->SetTheGame(gTheGame);
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        gMenuRecordHud = new MenuRecordHud();
        gGameApp.AddSprite(gMenuRecordHud);
        gMenuRecordHud->Preload();
    } else if (gMenuControls->GetMultiplayerMode() == 0) {
        TheGame_LoadResourcesFromPath(gTheGame->GetFullPath(".\\ENV"), &RacePlayerEventHandler, PresentModuleCallback);
    } else if (gMenuHost->GetRaceType() == MenuHost::kRaceCircuit) {
        TheGame_LoadResourcesFromPath(gTheGame->GetFullPath(".\\MENV"), &RacePlayerEventHandler, PresentModuleCallback);
    } else if (gMenuHost->GetRaceType() == MenuHost::kRaceTrial) {
        TheGame_LoadResourcesFromPath(gTheGame->GetFullPath(".\\MTR"), &RacePlayerEventHandler, PresentModuleCallback);
    }
    gTheGame->mDrawLoadingBarFunc = nullptr;

    gGameApp.mRootScreen->pGraphicsData->SetPalette(gTheGame->mGameModules->mPaletteTextures[0]);
    gTheGame->mIniParams->mDetailLevel = gMenuGraphics->GetDetailLevel();

    // Ползунок детализации доходит до 182, а вариантов геометрии три: выше 104 индекс
    // уходил бы в минус
    const int32 geometryCase = std::clamp(2 - gMenuGraphics->GetDetailLevel() / 35, 0, 2);
    SetCaseSwitch(BlockContainer::FindBlockByName(nullptr, "GeometryKey"), geometryCase);
    if (OvlBase* sky = NamedResourceStorage::GetByName<OvlBase>(geometryCase != 2 ? "sky_max_cl" : "sky_min_cl")) {
        sky->Reinit();
    }

    BlockBase* textureKey = BlockContainer::FindBlockByName(nullptr, "TextureSizeKey");
    gVrMemBudgetThreshold = 0x70800;
    BlockRef::SetActiveList(textureKey, 0);

    OpenRecordReplayFile();
}

// Один блок построения меню: снять прежний спрайт (если был), создать новый,
// добавить в экранный список, активировать.
template <class T, class... Args>
static void RebuildInGameMenu(T*& slot, ScreenElement* screen, Args... args) {
    if (slot) {
        gGameApp.RemoveSprite(slot);
    }
    slot = new T(screen, args...);
    gGameApp.AddSprite(slot);
    slot->SetActive();
}

// 0x50C970. Строит всё дерево внутриигровых меню поверх текущего экранного
// элемента. Хвост грузит pause.msk.
static void InitInGameMenus() {
    ScreenElement* screen = gGameApp.mRootScreen;

    RebuildInGameMenu(gMenuInGameLoad, screen, 0);
    RebuildInGameMenu(gMenuInGameSave, screen, 0);
    RebuildInGameMenu(gMenuEndGame, screen);
    RebuildInGameMenu(gMenuInGameGas, screen);
    RebuildInGameMenu(gMenuInGameService, screen);
    RebuildInGameMenu(gMenuInGameConnect, screen);
    RebuildInGameMenu(gMenuInGameMy, screen);
    RebuildInGameMenu(gMenuInGameExit, screen);
    RebuildInGameMenu(gMenuInGameRadioSearch, screen);
    RebuildInGameMenu(gMenuInGameRadioPolice, screen, MenuInGameRadio::kModePolice);
    RebuildInGameMenu(gMenuInGameRadioMafia, screen, MenuInGameRadio::kModeMafia);
    RebuildInGameMenu(gMenuInGameRadioOpponent, screen, MenuInGameRadio::kModeOpponent);
    RebuildInGameMenu(gMenuInGameRadioNeighbor, screen, MenuInGameRadio::kModeNeighbour);
    RebuildInGameMenu(gMenuInGameSound, screen);
    RebuildInGameMenu(gMenuInGameCtrl, screen);

    gPauseMask = NamedResourceStorage::GetByName<Mask>(
        GetDepthModeForRes() == kResDepth15 ? "m15\\pause.msk" : "m16\\pause.msk");
}
// 0x5BA290 - смешать записи палитры
// [lo..hi] с цветом (r,g,b) весом weight/256: c = (c*(255-w) + col*w) >> 8.
// lo < 0 подтягивается к 0, hi > 255 - к 255; lo > 255, hi < 0, lo > hi и
// вес вне 1..255 - ничего.
static void PaletteBlendToColor(GraphicsPalette* pal, int lo, int hi, uint8 r, uint8 g, uint8 b, int weight) {
    if (lo < 0) {
        lo = 0;
    } else if (lo > 255) {
        return;
    }
    if (hi < 0) {
        return;
    }
    if (hi > 255) {
        hi = 255;
    }
    if (weight <= 0 || weight > 255 || lo > hi) {
        return;
    }
    const int32 rw   = r * weight;
    const int32 gw   = g * weight;
    const int32 bw   = b * weight;
    const int32 keep = 255 - weight;
    for (int i = lo; i <= hi; ++i) {
        RGB& c = pal->mColors[i];
        c.r    = static_cast<uint8>((c.r * keep + rw) >> 8);
        c.g    = static_cast<uint8>((c.g * keep + gw) >> 8);
        c.b    = static_cast<uint8>((c.b * keep + bw) >> 8);
    }
}

// Панели нарисованы под штатный кадр своего набора: в пространстве другого
// размера они прижаты к правому краю и центрированы по высоте. Y у всех трёх
// пар общий
bool LayoutSideBars() {
    struct SideBarLayout {
        int32 frameWidth, frameHeight;
        int32 posX;   // левая панель X
        int32 rightX; // правая панель X
        int32 commonY;
    };
    static const SideBarLayout kSideBarLayouts[4] = {
        {640, 480, 0x1A0, 0xFE, -360},
        {800, 600, 0x240, 0x19E, -300},
        {1024, 768, 0x320, 0x27F, -216},
        {1600, 1200, 0x560, 0x4BF, 0},
    };
    const int32 hudMode = gMenuGraphics->GetHudMode();
    if (hudMode < MenuGraphics::kVideoResSmall || hudMode > MenuGraphics::kVideoResHuge) {
        return false;
    }
    const SideBarLayout& layout = kSideBarLayouts[hudMode / MenuGraphics::kVideoResStep - 1];
    const HudSpace space        = GetSideHudSpace();
    const int32 extraWidth      = space.mWidth - layout.frameWidth;
    const int32 extraHeight     = space.mHeight - layout.frameHeight;
    gBackF2PosX                 = 0;
    gSideBarOffsetX             = layout.posX + extraWidth;
    gRightSideBarOffsetX        = layout.rightX + extraWidth;
    gSideBarOffsetY             = layout.commonY + extraHeight / 2 - 50;
    gBackF2PosY                 = gSideBarOffsetY;
    gRightSideBarOffsetY        = gSideBarOffsetY;
    return true;
}

// 0x510E80. Раскладка внутриигрового HUD при старте игры. arg != 0 - путь новой
// игры (интро-ролик KotrNewgame.avi). arg == 0 - основной вход: остановить
// незавершённую сетевую запись реплея, разложить боковые панели по видеорежиму,
// поднять внутриигровые меню и объекты сессии, выставить громкость.
void SetupSideBarOffsets(int mode) {
    if (mode) {
        PlayMovie("\\KotrNewgame.avi", MoviePlayer::kModeNewGame);
        return;
    }

    // Была включена запись реплея в сетевой игре -> выключить и снять "нажато" с
    // кнопки записи экрана Record
    if (gMenuControls->GetRecordPlayState() == kRecordOn && gMenuControls->GetMultiplayerMode()) {
        gMenuControls->SetRecordPlayState(kRecordOff);
        gMenuRecord->GetChildById(MenuRecord::kBtnRecordOn)->mStateFlags &= ~Sprite::kStateActive;
    }

    if (!LoadTimer::IsSessionOpen()) {
        LoadTimer::BeginSession(GetLoadKindName());
    }
    BeginGameLoading();
    gLoadingBarLastFrame = 0;
    LoadTimer setupTimer("SetupSideBarOffsets");

    if (!LayoutSideBars()) {
        gSideBarOffsetY      = gBackF2PosY - 50;
        gBackF2PosY          = gSideBarOffsetY;
        gRightSideBarOffsetY = gSideBarOffsetY;
    }

    {
        const LoadTimer timer("TheGame::Preload");
        gTheGame->Preload();
    }
    {
        const LoadTimer timer("InitSomeLoadingAndRecordPlayData");
        InitSomeLoadingAndRecordPlayData();
    }

    // затемнить палитру уровня в чёрный (weight 255) и загрузить её
    PaletteBlendToColor(&gTheGame->mPalette, 0, 255, 0, 0, 0, 255);
    gTheGame->mPalette.Upload();

    gMirrorObj.SetTheGame(gTheGame);
    {
        const LoadTimer timer("InitInGameMenus");
        InitInGameMenus();
    }

    {
        const LoadTimer timer("TheGame::OnSessionStart");
        gTheGame->OnSessionStart();
    }

    // отложенно удалить прежний внутриигровой pause-экран, если он был
    if (gTheGame->mMenuInGamePause) {
        gGameApp.QueuePendingRemove(gTheGame->mMenuInGamePause);
    }
    {
        const LoadTimer timer("CreateInGameMenu");
        gTheGame->CreateInGameMenu();
    }

    gTheGame->mReplayFrameNumber = 0;

    // Громкость из процента (mSfxVol) * 0.01
    int16 volPercent = gMenuInGameSound->GetSfxVol();
    SetMasterVolumeScaled(static_cast<float>(static_cast<double>(volPercent) * 0.01));
    setupTimer.Stop();

    EndGameLoading();
    LoadTimer::EndSession();
}

// 0x50C880
int PrepareForGameStart() {
    GetInstallType();
    return 1;
}

// 0x510B20. Запуск игры из меню: защёлкивает имя сохранёнки, готовит TheGame,
// гасит экран, догружает ресурс-модуль "IND", деактивирует меню и поднимает
// внутриигровой HUD (маски тултипа + курсор). Финал зависит от раскладки:
// "широкая" (разрешение kVideoResHuge в упакованном video-ini при ini "EFFECTS/slarge")
// получает всплывающий экран, иначе раскладывается боковая панель.
void StartGameFromMenu(const char* saveName, int a2) {
    int slarge = 1;
    GetPrivateProfileInt2("EFFECTS", "slarge", 1, &slarge, gGameApp.mConfigFileName);

    const char* name;
    if ((gMenuGraphics->GetVideoIni() & MenuGraphics::kVideoResMask) == MenuGraphics::kVideoResHuge && slarge != 0 && !gMenuGraphics->HasDisplayFrameSize()) {
        if (a2) {
            // сетевой запуск: имя только защёлкивается, игру поднимет узел
            // сетевого меню (он же вызовет нас повторно с a2 == 0)
            if (saveName) {
                gPendingSaveName = gPendingSaveNameBuf;
                strcpy(gPendingSaveNameBuf, saveName);
            } else {
                gPendingSaveName = nullptr;
            }
            gMenuNode5->InitMultiplayer(0);
            return;
        }
        name = gPendingSaveName;
    } else {
        name             = saveName;
        gPendingSaveName = const_cast<char*>(saveName);
    }

    if (name) {
        strcpy(gSaveGameToLoad, name);
    } else {
        gSaveGameToLoad[0] = 0;
    }

    LoadTimer::BeginSession(GetLoadKindName());
    LoadTimer startTimer("StartGameFromMenu");
    PrepareStartGame(gTheGame, 1);
    gMenuGraphics->SetDepthMode(GetDepthMode());
    gTheGame->mDrawLoadingBarFunc = nullptr;

    // два чёрных кадра, чтобы меню не осталось на экране на время загрузки
    gGameApp.mRootScreen->pGraphicsData->SetupViewport();
    gGameApp.mRootScreen->pGraphicsData->ClearDevice(SurfaceColor::Argb(0xFF000000));
    gGameApp.mRootScreen->SwapBuffers();
    gGameApp.mRootScreen->pGraphicsData->ClearDevice(SurfaceColor::Argb(0xFF000000));
    gGameApp.mRootScreen->SwapBuffers();

    LoadResModule("COMMON\\", "IND");

    if (gMenuMain->m_pCurrentActiveMenu) {
        gMenuMain->m_pCurrentActiveMenu->SetActive();
    }
    gMenuMain->m_pCurrentActiveMenu = nullptr;
    gMenuMain->SetActive();

    InitLoadingBar();

    // внутриигровые маски тултипа и курсор - свой набор на 15/16-битный режим
    if (GetDepthModeForRes() == kResDepth15) {
        tip1_leftMsk  = NamedResourceStorage::GetByName<Mask>("m_15\\tip1_left.msk");
        tip1_middMsk  = NamedResourceStorage::GetByName<Mask>("m_15\\tip1_midd.msk");
        tip1_rightMsk = NamedResourceStorage::GetByName<Mask>("m_15\\tip1_right.msk");
    } else {
        tip1_leftMsk  = NamedResourceStorage::GetByName<Mask>("m_16\\tip1_left.msk");
        tip1_middMsk  = NamedResourceStorage::GetByName<Mask>("m_16\\tip1_midd.msk");
        tip1_rightMsk = NamedResourceStorage::GetByName<Mask>("m_16\\tip1_right.msk");
    }

    if (cursor_aMsk) {
        // У MenuMouse нет деструктора
        delete cursor_aMsk;
    }
    cursor_aMsk = new MenuMouse(GetDepthModeForRes() == kResDepth15 ? "m_15\\cursor_a.msk" : "m_16\\cursor_a.msk");
    startTimer.Stop();

    // Условие раскладки перечитывается: PrepareStartGame между этими точками мог
    // поменять видеорежим
    if ((gMenuGraphics->GetVideoIni() & MenuGraphics::kVideoResMask) == MenuGraphics::kVideoResHuge && slarge != 0 && !gMenuGraphics->HasDisplayFrameSize()) {
        // Удаление откладывается: вызов может идти из обхода списка экранов
        if (gMenuPopup) {
            gMenuPopup->SetActive();
            gGameApp.QueuePendingRemove(gMenuPopup);
        }
        gMenuPopup = new MenuPopup(gGameApp.mRootScreen);
        gGameApp.AddSprite(gMenuPopup);
        gMenuPopup->Preload();
    } else {
        SetupSideBarOffsets(0);
    }
}
