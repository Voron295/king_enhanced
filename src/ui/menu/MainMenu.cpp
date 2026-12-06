#include "MainMenu.h"

#include "MenuControls.h"
#include "MenuControlsInGame.h"
#include "MenuDriver.h"
#include "MenuExit.h"
#include "MenuGameStart.h"
#include "MenuGraphics.h"
#include "MenuHost.h"
#include "MenuMultiplayer.h"
#include "MenuNode.h"
#include "MenuRecord.h"
#include "MenuStart.h"
#include "PlayerProfile.h"
#include "audio/MidiPlayer.h"
#include "audio/MidiPlaylist.h"
#include "core/GameApp.h"
#include "core/GameHeap.h"
#include "core/KingRand.h"
#include "core/Log.h"
#include "core/MainWindow.h"
#include "core/StringHelpers.h"
#include "core/Version.h"
#include "game/ai/AiWorldStart.h" // InitGameArrays
#include "game/blocks/BlockBase.h"
#include "game/core/TheGame.h"
#include "game/ovl/Cluster.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/OverlayModule.h"
#include "game/world/WorldLoad.h" // ResetAiWorld
#include "graphics/GfxSurface.h"
#include "graphics/LightManager.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "input/InputDevices.h"
#include "io/ConfigHelpers.h"
#include "io/Ini.h"
#include "platform/Events.h"
#include "platform/Platform.h"
#include "ui/ControllerData.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/hud/HudDraw.h" // gTooltipSprite
#include "ui/menu/MenuGameStart.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/MenuInGameCtrl.h"
#include "ui/menu/movie/ScreenElementMovie.h"

#include <cmath>

static SpriteData stru_6CE980; // 0x6CE980
// Активные маски тултипа (их читает DrawTheHud); второй писатель - StartGameFromMenu
Mask* tip1_leftMsk  = nullptr; // 0x6F2EF0
Mask* tip1_middMsk  = nullptr; // 0x6F2EF4
Mask* tip1_rightMsk = nullptr; // 0x6F2EF8
// Меню-бэкапы тех же масок: RestoreGraphicsForMainMenu при выходе из игры копирует
// их обратно в активные, поэтому конструктор меню выставляет оба набора.
static Mask* tip1_leftMskBak  = nullptr; // 0x6F2F08
static Mask* tip1_middMskBak  = nullptr; // 0x6F2F0C
static Mask* tip1_rightMskBak = nullptr; // 0x6F2F10

static SpriteData gMainMenuSpriteData;   // 0x6CE958
Cluster* gMenuCluster = nullptr;         // 0x6CED14
// 0x6CEDB0 - предыдущее звено цепочки очистки, его зовёт ReinitGameStructs__
static ExitCleanupCallback gSomeOldCallback    = nullptr;
static int gEngineEffectOn                     = 0;       // 0x6CED68
static MenuMouse* cursor_aMsk8bit              = nullptr; // 0x6CEC80
MainMenu* gMenuMain                            = nullptr; // 0x6CECA0
static MenuControlsInGame* gMenuInGameControls = nullptr; // 0x6CEC9C
static MenuExit* gMenuExit                     = nullptr; // 0x6CECAC
int gMenuSwitchAllowed                         = 1;       // 0x675AB0

// 0x5DD460 - вызов не из потока кадра (ни запомненный поток, ни поток
// приложения): закрыть кадр и, если поток кадра сейчас не в простое, повиснуть.
static void StopFrameFromForeignThread() {
    const uint32 thread = platform::CurrentThreadId();
    if (thread == gFrameThreadId || thread == static_cast<uint32>(gGameApp.mThreadId)) {
        return;
    }
    gGameApp.mFrameEnabled = 0;
    if (!gAppIsIdle) {
        // Флаг простоя не перечитывается: ожидание превращается в вечное зависание
        for (;;) {
        }
    }
}

// 0x527CB0 - звено цепочки аварийной очистки (ставит ctor MainMenu): позиция
// и комната машины игрока в warn-файл, остановка кадра, музыка, сброс AI-мира,
// затем предыдущее звено.
static int ReinitGameStructs__() {
    if (gViewerInstance) {
        Vehicle* const veh = gViewerInstance->mAttachedVehicle;
        const Vector3 pos  = veh->GetTaskPosMatrix().pos;
        char message[0x80];
        sprintf(message, "Pos=%f,%f,%f. Room=%s", pos.x, pos.y, pos.z, veh->GetEmbeddedBlock()->GetRoot()->mName);
        WriteDebugWarning(message, 0);
    }
    StopFrameFromForeignThread();
    if (gMenuControls && gMenuControls->GetEnableMusic()) {
        MidiPlayerDestroy();
        MidiPlaylistClear();
    }
    InitGameArrays();
    ResetAiWorld();
    return gSomeOldCallback();
}

// 0x527E30 - колбэк наведения на спрайт меню (gSetMenuActiveCb). Курсор
// экрана игры: без спрайта - обычный, над спрайтом - "активный" по глубине;
// у главного меню - и у открытого подменю, причём там всегда 8-битный.
int SetMenuActiveCallback(SpriteContainer*, Sprite* sprite) {
    ScreenElement* const screen = gGameApp.mInputScreen;
    if (screen) {
        if (!sprite) {
            screen->cursor = screen->cursor2;
            if (screen == gMenuMain && gMenuMain->m_pCurrentActiveMenu) {
                gMenuMain->m_pCurrentActiveMenu->cursor = gMenuMain->m_pCurrentActiveMenu->cursor2;
            }
        } else {
            screen->cursor = GetDepthMode() == kPixelPalette8 ? cursor_aMsk8bit : cursor_aMsk;
            if (screen == gMenuMain && gMenuMain->m_pCurrentActiveMenu) {
                gMenuMain->m_pCurrentActiveMenu->cursor = cursor_aMsk8bit;
            }
        }
    }
    gTooltipSprite = sprite;
    return 0;
}

// 0x675D44 - "меню ещё не инициализировано": одноразовый инициализатор первого
// кадра главного меню, сбрасывает его Render.
static int gMenuNeedsInit = 1;
// 0x675D40 - показывать интро-ролик. Писателей нет, ветка else не исполняется.
static int gShowIntroMovie = 1;

// 0x50BE00
int GetStandardGraphicsFlags() {
    return GfxSurface::kFrameBits | GfxSurface::kFullScreen | GfxSurface::kTextureBlit | GfxSurface::kD3D | GfxSurface::kForeignFlip;
}

int GetMenuGraphicsFlags() {
    return GfxSurface::kFrameBits | GfxSurface::kFullScreen | GfxSurface::kTextureBlit | GfxSurface::kD3D;
}

void ApplyMenuPalette() {
    GraphicsPalette* const palette = gTheGame->mLoadScreenModule->mPaletteTextures[0];
    gGameApp.mRootScreen->pGraphicsData->SetPalette(palette);
    palette->Upload();
}

// 0x6CED74 - объект, который снимается при выходе в меню. Писателей нет, ветка
// удаления не исполняется.
static DoubleLinkedNode* gPendingMenuObject = nullptr;
// 0x6CED54 - источник маски фона паузы (копируется в gPauseMask); писателей нет
static Mask* gPauseMaskSource = nullptr;
// 0x6CED18 - бэкап шрифта меню: PrepareStartGame сохраняет сюда gMatrix1Font
// перед запуском игры, RestoreGraphicsForMainMenu возвращает его обратно
Font* gMenuFontBackup = nullptr;

// 0x512BD0. Выход из игры обратно в главное меню: снести менеджер света,
// переинициализировать 2D-кластер меню, освободить игровые шрифты, пересоздать
// графику 800x600x8бит, поднять палитру меню и вернуть tip1-маски из бэкапов
// (без этого DrawTheHud получает null).
void RestoreGraphicsForMainMenu() {
    if (gLightManager) {
        delete gLightManager;
    }
    gLightManager = nullptr;

    if (gMenuCluster) {
        gMenuCluster->Reinit();
    }

    gGameApp.mClearMode = 0;
    gGameApp.mStateFlags |= GameApp::kAppGameKeysLocked;

    gMenuControls->SetRecordPlayState(kRecordOff);
    // снять "нажато" с кнопки записи реплея на экране Record
    gMenuRecord->GetChildById(MenuRecord::kBtnRecordOn)->mStateFlags &= ~Sprite::kStateActive;

    if (gPendingMenuObject) {
        delete gPendingMenuObject;
        gPendingMenuObject = nullptr;
    }

    // игровые шрифты живут только на время сессии
    delete gMatrix1Font;
    delete gMatrix2Font;
    delete gMenublkFont;
    // Меню между сессиями рисует своим шрифтом, сохранённым перед заездом
    gMatrix1Font = gMenuFontBackup;
    gMatrix2Font = nullptr;
    gMenublkFont = nullptr;
    // Конструктор спрайта меряет текст шрифтом предыдущего созданного меню
    gMenuFont  = gMatrix1Font;
    gMenuFont2 = gMatrix1Font;

    gPauseMask = gPauseMaskSource;
    if (gMenuInGameCtrl) {
        gGameApp.QueuePendingRemove(gMenuInGameCtrl);
        gMenuInGameCtrl = nullptr;
    }

    // Флаги перечитываются перед каждым вычислением - InitDirectDraw/AdjustWin их меняют
    gGameApp.AdjustWin(800, 600, kDepth8, (gGameApp.mDrawFlags & ~(GetStandardGraphicsFlags() | GfxSurface::kZBuffer)) | GetMenuGraphicsFlags());

    gGameApp.mRootScreen->pGraphicsData->SetupViewport();
    gGameApp.mRootScreen->ClearDevice(0);
    gGameApp.mRootScreen->SwapBuffers();
    ApplyMenuPalette();

    gMenuControls->SetTheGame(nullptr);
    gDepthMode = kDepth8;

    tip1_leftMsk  = tip1_leftMskBak;
    tip1_middMsk  = tip1_middMskBak;
    tip1_rightMsk = tip1_rightMskBak;
    SetMenuActiveCallback(nullptr, nullptr);
}

// 0x527EC0
MainMenu::MainMenu(ScreenElement* a2)
    : Menu(a2, ScreenElement::DefaultPos, Sprite::kDrawMask, PrepareFonts(), nullptr) {
    SetGameVersion("Enhanced " KING_VERSION_STRING);

    OverlayModule* loadOvl                = new OverlayModule("load.ovl", gTheGame->mLoadScreenModule, false);
    gTheGame->mLoadScreenModule->mOvlFile = loadOvl;

    gMenuCluster = NamedResourceStorage::GetByName<Cluster>("2Dmenu_cl");
    if (gMenuCluster) {
        gMenuCluster->Reinit();
    }

    gSomeOldCallback     = gExitCleanupCallback;
    gExitCleanupCallback = ReinitGameStructs__;

    char retStr[128];
    IniReadString("EFFECTS", "eng", "off", retStr, 4, gGameApp.mConfigFileName);
    gEngineEffectOn = strcmp(retStr, "on") == 0;

    KingSrand(platform::CoarseTicksMs());

    if (!gTheGame->mMenuFont) {
        Font* font = Font::LoadFromFile("menu.fon");
        if (!font) {
            ExitGameWithDebug("menu.fon is absent.");
        }
        gTheGame->mMenuFont = font;
    }

    back_main_txr                 = NamedResourceStorage::GetByName<Texture>("m\\back_main.txr");
    Mask* commonMask              = NamedResourceStorage::GetByName<Mask>("common.msk");
    gDefaultStateDataTmp.mTexture = gScreen2Tex;
    gMainMenuSpriteData.mMask     = commonMask;
    mSpriteData[0]                = gMainMenuSpriteData;
    mSpriteData[1]                = gMainMenuSpriteData;
    mSpriteData[2]                = gMainMenuSpriteData;
    mSpriteData[3]                = gMainMenuSpriteData;

    SetCursors(new MenuMouse("cursor.msk"));
    cursor_aMsk8bit = new MenuMouse("cursor_a.msk");

    gSetMenuActiveCb = SetMenuActiveCallback;

    gDefaultStateDataTmp2.mTextColor              = 6;
    gDefaultStateDataTmp2.mFillColor              = 2;
    gDefaultStateDataTmp2.mBorderColorRightBottom = 0;
    gDefaultStateDataTmp2.mBorderColorLeftTop     = 4;

    Sprite::gDefaultStateDataTmp3            = gDefaultStateDataTmp2;
    Sprite::gDefaultStateDataTmp3.mTextColor = 7;

    Sprite::gDefaultStateDataTmp7                         = Sprite::gDefaultStateDataTmp3;
    Sprite::gDefaultStateDataTmp7.mBorderColorRightBottom = 4;
    Sprite::gDefaultStateDataTmp7.mBorderColorLeftTop     = 0;

    Sprite::gDefaultStateDataTmp6            = Sprite::gDefaultStateDataTmp7;
    Sprite::gDefaultStateDataTmp6.mTextColor = 6;

    Sprite::gDefaultStateDataTmp5            = Sprite::gDefaultStateDataTmp6;
    Sprite::gDefaultStateDataTmp5.mTextColor = 3;

    Sprite::gDefaultStateDataTmp4.mOpacity                = 0.5f;
    Sprite::gDefaultStateDataTmp4.mTextColor              = 4;
    Sprite::gDefaultStateDataTmp4.mFillColor              = 0;
    Sprite::gDefaultStateDataTmp4.mBorderColorRightBottom = 0;
    Sprite::gDefaultStateDataTmp4.mBorderColorLeftTop     = 3;

    stru_6CE980.mOpacity                = 0.5f;
    stru_6CE980.mTextColor              = 4;
    stru_6CE980.mFillColor              = 0;
    stru_6CE980.mBorderColorLeftTop     = 0;
    stru_6CE980.mBorderColorRightBottom = 3;

    SpriteContainer* mainMenuCont = new SpriteContainer("MENU", 0);

    mainMenuCont->AddChild(Sprite::CreateRoundButton("m\\exit", kBtnExit, 596, 452));
    mainMenuCont->AddChild(Sprite::CreateRoundButton("m\\chang", kBtnChangeDriver, 648, 332));
    mainMenuCont->AddChild(Sprite::CreateRoundButton("m\\multi", kBtnMultiplayer, 648, 202));

    auto* btnSingle = Sprite::CreateRoundButton("m\\singl", kBtnSinglePlayer, 596, 82);
    mainMenuCont->AddChild(btnSingle, 0);
    mainMenuCont->AddChild(Sprite::CreateRoundButton("m\\recor", kBtnRecord, 79, 452));
    mainMenuCont->AddChild(Sprite::CreateRoundButton("m\\demo", kBtnDemo, 27, 332));
    mainMenuCont->AddChild(Sprite::CreateRoundButton("m\\contr", kBtnControls, 27, 202));
    mainMenuCont->AddChild(Sprite::CreateRoundButton("m\\graph", kBtnGraphics, 79, 82));

    mainMenuCont->SetChildActive(btnSingle);
    mParent->AddChild(mainMenuCont, 0);

    gMenuMain = this;
    Menu::SetActive();

    gMenuControls = new MenuControls(a2);
    gGameApp.AddScreenElement(gMenuControls);
    gMenuControls->SetActive();

    gMenuGraphics = new MenuGraphics(a2);
    gGameApp.AddScreenElement(gMenuGraphics);
    gMenuGraphics->SetActive();
    gMenuInGameControls = new MenuControlsInGame(a2);
    gGameApp.AddScreenElement(gMenuInGameControls);
    gMenuInGameControls->SetActive();

    gMenuExit = new MenuExit(a2);
    gGameApp.AddScreenElement(gMenuExit);
    gMenuExit->SetActive();

    gMenuRecord = new MenuRecord(a2);
    gGameApp.AddScreenElement(gMenuRecord);
    gMenuRecord->SetActive();

    gMenuMultiplayer = new MenuMultiplayer(a2);
    gGameApp.AddScreenElement(gMenuMultiplayer);
    gMenuMultiplayer->SetActive();

    gMenuHost = new MenuHost(a2);
    gGameApp.AddScreenElement(gMenuHost);
    gMenuHost->SetActive();
    gMenuDriver = new MenuDriver(a2);
    gGameApp.AddScreenElement(gMenuDriver);
    gMenuDriver->SetActive();

    gMenuStart = new MenuStart(a2);
    gGameApp.AddScreenElement(gMenuStart);
    gMenuStart->SetActive();

    char installMode[32];
    IniReadString("INSTALL", "mode", "minimal", installMode, 0x1E, gGameApp.mConfigFileName);
    if (!strcmp(installMode, "minimal")) {
        gMenuControls->SetInstallMode(0);
    } else if (!strcmp(installMode, "medium")) {
        gMenuControls->SetInstallMode(1);
    } else {
        gMenuControls->SetInstallMode(2);
    }

    gGameApp.mStateFlags |= GameApp::kAppGameKeysLocked;

    // Сначала бэкап, затем активный из бэкапа
    tip1_leftMskBak  = NamedResourceStorage::GetByName<Mask>("tip1_left.msk");
    tip1_leftMsk     = tip1_leftMskBak;
    tip1_middMskBak  = NamedResourceStorage::GetByName<Mask>("tip1_midd.msk");
    tip1_middMsk     = tip1_middMskBak;
    tip1_rightMskBak = NamedResourceStorage::GetByName<Mask>("tip1_right.msk");
    tip1_rightMsk    = tip1_rightMskBak;

    Preload();
}

MainMenu::~MainMenu() {
    delete cursor_aMsk8bit;
    delete gLargeFont;
    gLargeFont = nullptr;
}

// 0x527D70. Проверить, что docfile последнего водителя существует; если нет -
// сбросить устройство ввода и нажать за пользователя Cancel на экране водителя.
// Затем перечитать привязки из профиля и залить палитру.
void ValidateLastDriverProfile() {
    char name[36];
    strcpy(name, gMenuDriver->GetLastDriverName());

    if (!OpenFileForPlayer(RemoveDoubleSpacesFromString(name), kProfileRead)) {
        gMenuControls->SetInputId(ResolveInputDeviceId(0));
        WritePrivateProfileInt("EFFECTS", "control", 0, gGameApp.mConfigFileName);
        gMenuDriver->SpriteClicked(Menu::kBtnOk);
    }

    gMenuControls->WriteControlsToProfile();
    gGameApp.mClearMode = 0;
    ApplyMenuPalette();
}

// Часть 0x5287B0. Фон главного меню + база ScreenSprite
void MainMenu::Render() {
    if (gMenuNeedsInit) {
        return;
    }
    if (!m_pCurrentActiveMenu) {
        DrawTexture2(pGraphicsData, 0, 0, back_main_txr);
    }
    ScreenSprite::Render();
}

// Часть 0x5287B0. На первом кадре меню - одноразовый инициализатор: создаёт шесть
// узлов сетевого меню и экран-проигрыватель, проигрывает интро-ролик Kotr.avi и
// возвращает режим 800x600x8
void MainMenu::Update() {
    if (!gMenuNeedsInit) {
        ScreenSprite::Update();
        return;
    }

    // шесть узлов сетевого меню: создать, зарегистрировать в приложении и погасить
    MenuNode** const nodes[] = {&gStartMenuNode, &gMenuNode1, &gMenuNode2, &gMenuNode3, &gMenuMultiplayerScreen, &gMenuNode5};
    for (int i = 0; i < 6; ++i) {
        MenuNode* node = new MenuNode(gGameApp.mRootScreen, i);
        *nodes[i]      = node;
        gGameApp.AddSprite(node);
        (*nodes[i])->SetActive();
    }

    gGameApp.mRootScreen->pGraphicsData->SetPalette(gTheGame->mLoadScreenModule->mPaletteTextures[0]);

    if (gShowIntroMovie) {
        gScreenMovie = new ScreenElementMovie(gGameApp.mRootScreen);
        gGameApp.AddScreenElement(gScreenMovie);

        gGameApp.mClearMode = -1;
        gGameApp.AdjustWin(640, 480, kDepth16, GfxSurface::kFrameBits | GfxSurface::kFullScreen | GfxSurface::kTextureBlit | GfxSurface::kD3D | GfxSurface::kForeignFlip);
        if (PlayMovie("\\Kotr.avi", MoviePlayer::kModeIntro)) {
            // ролик пошёл - меню гасим, инициализация закончена
            SetActive();
            gMenuNeedsInit = 0;
            return;
        }

        // ролика нет - вернуть 800x600x8
        gGameApp.AdjustWin(800, 600, kDepth8, GetMenuGraphicsFlags());
        ApplyMenuPalette();
        gGameApp.mRootScreen->SwapBuffers();
        gGameApp.mClearMode = 0;
    } else {
        gScreenMovie->SetActive();
        gGameApp.AdjustWin(800, 600, kDepth8, GetMenuGraphicsFlags());
    }

    ValidateLastDriverProfile();
    gMenuNeedsInit = 0;
}

// 0x527820. Роутинг ввода круглого главного меню: движение
// мыши внутри круга R=240 вокруг (400,327) отдаётся открытому поверх экрану,
// всё остальное идёт в собственное дерево спрайтов.
int MainMenu::ProcessEvents(void* controllerData) {
    ControllerData* data = static_cast<ControllerData*>(controllerData);

    if (data->id == platform::kEvMouseMove) {
        // Знак после возведения в квадрат не важен
        int dx = data->x - 400;
        int dy = data->y - 327;
        if (sqrt((double)(dy * dy + dx * dx)) < 240.0) {
            Menu* current = m_pCurrentActiveMenu;
            if (current) {
                return current->ProcessEvents(data);
            }
        }
    }

    if (ScreenSprite::ProcessEvents(data)) {
        // клик по кнопке главного меню, пока активен игровой экран - вернуть меню
        if (gGameApp.mInputScreen != static_cast<ScreenElement*>(this) && data->id == platform::kEvLButtonDown) {
            Preload();
        }
    } else if (gGameApp.mInputScreen == static_cast<ScreenElement*>(this)) {
        Menu* current = m_pCurrentActiveMenu;
        if (current && data->id != platform::kEvMouseMove) {
            return current->ProcessEvents(data);
        }
    }
    return 1;
}

// 0x527B20. Кнопки круглого главного меню.
void MainMenu::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnRecord:
            SetActiveMenu(gMenuRecord);
            break;
        case kBtnSinglePlayer:
            gMenuControls->SetMultiplayerMode(0);
            SetActiveMenu(gMenuStart);
            break;
        case kBtnControls:
            SetActiveMenu(gMenuControls);
            break;
        case kBtnMultiplayer:
            SetActiveMenu(gMenuMultiplayer);
            break;
        case kBtnChangeDriver:
            gMenuDriver->SetFromMultiplayer(0);
            SetActiveMenu(gMenuDriver);
            break;
        case kBtnDemo:
            if (PrepareForGameStart()) {
                gGameApp.AdjustWin(640, 480, kDepth16, GfxSurface::kFrameBits | GfxSurface::kFullScreen | GfxSurface::kTextureBlit | GfxSurface::kD3D | GfxSurface::kForeignFlip);
                if (PlayMovie("\\KotrDemo.avi", MoviePlayer::kModeDemo)) {
                    Menu* current = m_pCurrentActiveMenu;
                    if (current) {
                        current->SetActive();
                    }
                    m_pCurrentActiveMenu = nullptr;
                    SetActive();
                }
            }
            break;
        case kBtnGraphics:
            SetActiveMenu(gMenuGraphics);
            break;
        case kBtnExit:
            SetActiveMenu(gMenuExit);
            break;
        default:
            break;
    }
}

void MainMenu::SetActiveMenu(Menu* a2) {
    gMenuSwitchAllowed = 1;

    Menu* current = m_pCurrentActiveMenu;
    if (current) {
        if (a2 != current) {
            current->SetActive();
        }
        Menu* v4 = m_pCurrentActiveMenu;
        if (v4 == gMenuDriver || v4 == gMenuControls || v4 == gMenuGraphics) {
            v4->SpriteClicked(kBtnOk);
        }
        if (!gMenuSwitchAllowed) {
            return;
        }
    }

    if (a2) {
        a2->Preload();
        m_pCurrentActiveMenu = a2;
        return;
    }
    Preload();
    m_pCurrentActiveMenu = nullptr;
}
