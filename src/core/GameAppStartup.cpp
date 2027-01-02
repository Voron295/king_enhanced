// Старт приложения: GameMain, конструктор gGameApp и Init - конфиг, окно,
// видеорежим, корневой экран.
#include "GameApp.h"

#include "Log.h"
#include "MainWindow.h"
#include "Version.h"
#include "audio/Sound.h" // DeinitSoundFiles
#include "audio/SoundDevice.h"
#include "core/CrashReport.h"
#include "core/DisplaySettings.h"
#include "core/GameClock.h"
#include "core/JobPool.h"
#include "core/JobSettings.h"
#include "core/Settings.h"
#include "core/TruckConfig.h"
#include "game/core/ScreenElement.h"
#include "game/world/CascadeShadows.h"
#include "game/world/DebugSceneView.h"
#include "game/world/EnvProbeViews.h"
#include "game/world/ShadowViews.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/GraphicsDevice.h"
#include "io/ConfigHelpers.h"
#include "io/GameFile.h"
#include "io/Ini.h"
#include "platform/Platform.h"
#include "platform/Window.h"
#include "platform/steam/Steam.h"
#include "ui/Font.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <string>
#if defined(_MSC_VER)
#include <new.h>
#endif
#include <new>

static ExitCleanupCallback gPrevCleanupGameApp = nullptr; // 0x7217C0

// "Звук включён" из [ENV] sound; читателей нет
static int32 gSoundConfigEnabled = 0; // 0x72178C
int32 gAppInitDone               = 0; // 0x721798
// Проба звуковых caps уже сделана
static int32 gSoundCapsProbed = 0; // 0x723B4C
// 0x720CA8 - буфер GetFullPath
static std::string gFullPathBuffer;

// 0x720C24 - argv для слота StartGame: [0] - каталог exe с "exe" поверх трёх
// последних символов, [1..24] - токены командной строки
static const int32 kArgvSlots  = 25;
static char* gArgv[kArgvSlots] = {};

// 0x7209F4 и 0x720BD0 (последний результат, только пишется) - состояние GetPathDirectory
static std::string gPathDirectoryBuffer;
static char* gPathDirectoryResult = nullptr; // 0x720BD0

// 0x5E4280 - каталог пути в статическом буфере: всё до последнего ':' / '/' / '\'; разделитель
// остаётся, если это ':' или он первый символ. Без разделителя - "."
static char* GetPathDirectory(const char* path) {
    gPathDirectoryBuffer = path;
    const size_t i       = gPathDirectoryBuffer.find_last_of(":/\\");
    if (i != std::string::npos) {
        gPathDirectoryBuffer.resize(gPathDirectoryBuffer[i] == ':' || i == 0 ? i + 1 : i);
        gPathDirectoryResult = gPathDirectoryBuffer.data();
        return gPathDirectoryResult;
    }
    static char dot[]    = ".";
    gPathDirectoryResult = dot;
    return gPathDirectoryResult;
}

// 0x5E3070 - обработчик нехватки памяти; возврат 0 - не повторять
#if defined(_MSC_VER)
static int OutOfMemoryHandler(size_t size) {
    char text[64];
    sprintf(text, "%u", static_cast<uint32>(size));
    LogError("Out of memory ", text);
    return 0;
}
#else
// Размер запроса стандартный обработчик не получает; снятие обработчика даёт bad_alloc
static void OutOfMemoryHandler() {
    LogError("Out of memory ", "");
    std::set_new_handler(nullptr);
}
#endif
// 0x5FCEB0 - пара к ProbeSoundCaps: снять пробу и отпустить звуковое устройство
static void ReleaseSoundCaps() {
    if (gSoundCapsProbed) {
        gSoundCapsProbed = 0;
        SoundCaps_Shutdown();
    }
}

// 0x5E30A0 - звено цепочки аварийной очистки базового уровня: при поднятом звуке (mSoundEnabled)
// заглушить и снести его, затем вызвать предыдущее звено
static int GameAppExitCleanup() {
    if (gGameApp.mSoundEnabled) {
        SetMasterVolumeScaled(0.0f);
        DeinitSoundFiles();
        ReleaseSoundCaps();
    }
    return gPrevCleanupGameApp();
}

// 0x4E1EB0
GameApp::GameApp(const char* configFile) {
    platform::EnterDataDirectory();
    ReadConfig(configFile);
}

// 0x5E30D0. Конфиг всегда берётся из текущего каталога
void GameApp::ReadConfig(const char* configFile) {
    gPrevCleanupGameApp  = gExitCleanupCallback;
    gExitCleanupCallback = &GameAppExitCleanup;

    int32 drawFlags = 0;

#if defined(_MSC_VER)
    _set_new_handler(&OutOfMemoryHandler);
    _set_new_mode(1);
#else
    std::set_new_handler(&OutOfMemoryHandler);
#endif

    char value[0x88];
    char* const configPath = new char[strlen(configFile) + 3];
    configPath[0]          = '.';
    configPath[1]          = '\\';
    strcpy(configPath + 2, configFile);
    mConfigFileName = configPath;

    IniReadString("RENDER", "fps", "off", value, 0x3C, mConfigFileName);
    mShowFps = strcmp(value, "on") == 0;
    IniReadString("RENDER", "statistic", "off", value, 0x3C, mConfigFileName);
    if (strcmp(value, "on") == 0) {
        mStateFlags |= kAppStatistic;
    } else if (strcmp(value, "full") == 0) {
        mStateFlags |= kAppStatistic | kAppStatisticFull;
    }

    IniReadString("RENDER", "targettexture", "none", value, 0x3C, mConfigFileName);
    if (strcmp(value, "none") == 0) {
        mTargetTexture = nullptr;
    } else {
        mTargetTexture = new char[strlen(value) + 1];
        strcpy(mTargetTexture, value);
    }

    int32 depth = 0;
    GetPrivateProfileInt2("RENDER", "clear", 0, &depth, mConfigFileName);
    mClearMode   = depth;
    int32 width  = 0;
    int32 height = 0;
    GetPrivateProfileInt2("ENV", "xres", 640, &width, mConfigFileName);
    GetPrivateProfileInt2("ENV", "yres", 480, &height, mConfigFileName);
    GetPrivateProfileInt2("ENV", "cres", 2, &depth, mConfigFileName);
    int32 number = 0;
    GetPrivateProfileInt2("ENV", "numdev", 1, &number, mConfigFileName);
    --number;
    gCurrentDriver = number;

    IniReadString("RENDER", "zbuf", "on", value, 0x3C, mConfigFileName);
    if (strcmp(value, "on") == 0) {
        drawFlags = GfxSurface::kZBuffer;
    }
    IniReadString("ENV", "protectinput", "off", value, 0x3C, mConfigFileName);
    mProtectInput = strcmp(value, "on") == 0;
    IniReadString("ENV", "bordin", "off", value, 0x3C, mConfigFileName);
    if (strcmp(value, "on") == 0) {
        mStateFlags |= kAppBorderIn;
    }
    IniReadString("ENV", "alttab", "off", value, 0x3C, mConfigFileName);
    mAltTab = strcmp(value, "on") == 0;
    IniReadString("ENV", "fullscreen", "on", value, 0x3C, mConfigFileName);
    if (strcmp(value, "on") == 0) {
        drawFlags |= GfxSurface::kFrameBits | GfxSurface::kFullScreen | GfxSurface::kTextureBlit;
    }
    drawFlags |= ((drawFlags & GfxSurface::kFullScreen) != 0 ? GfxSurface::kForeignFlip : GfxSurface::kTextureBlit | GfxSurface::kFrameBits) | GfxSurface::kD3D;
    IniReadString("ENV", "mouse", "on", value, 0x3C, mConfigFileName);
    mSuppressInputPump = strcmp(value, "joystick") == 0;
    IniReadString("ENV", "midi", "off", value, 0x3C, mConfigFileName);
    if (strcmp(value, "on") == 0) {
        mMidiEnabled = 1;
    }
    IniReadString("ENV", "sound", "off", value, 0x3C, mConfigFileName);
    if (strcmp(value, "on") == 0) {
        mSoundEnabled       = 1;
        gSoundConfigEnabled = 1;
    }

    IniReadString("ENV", "langv", "rus", value, 0x1E, mConfigFileName);
    if (strcmp(value, "eng") == 0) {
        mLanguage = kLangEnglish;
    } else if (strcmp(value, "ger") == 0) {
        mLanguage = kLangGerman;
    } else if (strcmp(value, "fra") == 0) {
        mLanguage = kLangFrench;
    } else if (strcmp(value, "spa") == 0) {
        mLanguage = kLangSpanish;
    } else {
        mLanguage = kLangRussian;
    }

    mHeight    = height;
    mWidth     = width;
    mDepth     = depth;
    mDrawFlags = drawFlags;
    if (width == 320) {
        mCrosshairHalfSize = 3;
    } else if (width == 640) {
        mCrosshairHalfSize = 7;
    } else {
        mCrosshairHalfSize = width / 100;
    }
}

// 0x5E28B0 - прогрев кучи: 100 блоков по 64 КБ дважды заполняются и освобождаются
static void PrefaultHeap() {
    uint8* blocks[100];
    for (int32 i = 0; i < 100; ++i) {
        blocks[i] = new uint8[0x10000];
    }
    for (int32 pass = 0; pass < 2; ++pass) {
        for (int32 i = 0; i < 100; ++i) {
            volatile uint8* block = blocks[i];
            for (int32 j = 0; j < 0x10000; ++j) {
                block[j] = static_cast<uint8>(j);
            }
        }
    }
    for (int32 i = 0; i < 100; ++i) {
        delete[] blocks[i];
    }
}

// 0x5E2920
int GameApp::Init() {
    PrefaultHeap();

    const char* directory = GetPathDirectory(mExePath);
    gArgv[0]              = new char[strlen(directory) + 1];
    strcpy(gArgv[0], directory);
    const size_t length = strlen(directory);
    if (length >= 3) {
        gArgv[0][length - 3] = 'e';
        gArgv[0][length - 2] = 'x';
        gArgv[0][length - 1] = 'e';
    }
    mGamePath = new char[strlen(directory) + 1];
    strcpy(mGamePath, directory);

    std::string commandLine = mCmdLine ? mCmdLine : "";
    int32 argc              = 1;
    char* cursor            = commandLine.data();
    for (int32 slot = 1; slot < kArgvSlots; ++slot) {
        const char* token = GameStrtok(&cursor);
        if (!token) {
            break;
        }
        gArgv[slot] = new char[strlen(token) + 1];
        strcpy(gArgv[slot], token);
        ++argc;
    }

    FirstInit();

    const Rect& monitor = gDisplaySettings.monitorRect;
    int32 width         = mWidth * gXStretch;
    int32 height        = mHeight * gYStretch;
    if (mStateFlags & kAppBorderIn) {
        const int32 right = AdjustWindow(kFrameRight);
        width += AdjustWindow(kFrameLeft) + right;
        const int32 bottom = AdjustWindow(kFrameBottom);
        height += AdjustWindow(kFrameTop) + bottom;
    }
    // kAppFixedWindowSize снимается на время SetWindowPos и возвращается после
    const int32 savedBit = mStateFlags & kAppFixedWindowSize;
    mStateFlags &= ~kAppFixedWindowSize;
    platform::PlaceMainWindow((monitor.left + monitor.right - width) / 2, (monitor.top + monitor.bottom - height) / 2, width, height, platform::kPlaceShow);
    mStateFlags |= savedBit;

    StartGame(argc, (const char**)gArgv);

    mFrameEnabled = 1;
    gAppInitDone  = 1;
    mMenuFont     = Font::LoadFromFile("menu.fon");
    return 1;
}

// 0x603EE0 - масштаб игровых часов: 1000 / частота QPC
static void GameClockInit() {
    gClockScaleMs = 1000.0 / GameClockTicksToDouble(platform::PerfFrequency());
}

// 0x5FCE20 - разовая проба звуковых caps; не ноль - строка ошибки. Повторный вызов - nullptr
static const char* ProbeSoundCaps() {
    if (gSoundCapsProbed) {
        return nullptr;
    }
    gSoundCapsProbed   = 1;
    const int32 result = SoundCaps_Init(0);
    if (!result) {
        return nullptr;
    }
    return SoundLib_ErrorString(result);
}

// 0x5D3EF0 - видеорежим и растяжение окна в глобалы графического ядра
static void SetDisplayParams(int32 width, int32 height, int32 depth, int32 xStretch, int32 yStretch) {
    gDWidth           = width;
    gDHeight          = height;
    gXStretch         = xStretch;
    gDisplayDepthMode = depth;
    gYStretch         = yStretch;
}

// 0x5E3B40
void GameApp::FirstInit() {
    CreateGameWindow();

    mRequestedWidth  = mWidth;
    mRequestedHeight = mHeight;
    gDepthMode       = mDepth;

    if (!gSkipSubsystemInit) {
        int32 xStretch = 0;
        GetPrivateProfileInt2("ENV", "xstretch", 1, &xStretch, mConfigFileName);
        if (xStretch < 1) {
            xStretch = 1;
        }
        int32 yStretch = 0;
        GetPrivateProfileInt2("ENV", "ystretch", 1, &yStretch, mConfigFileName);
        if (yStretch < 1) {
            yStretch = 1;
        }
        SetDisplayParams(mWidth, mHeight, mDepth, xStretch, yStretch);
        gGraphicsDevice.ActivateDisplay(mDrawFlags);
        GameClockInit();

        if (mSuppressInputPump) {
            // Значения [JOYSTICK] читаются в локали и дальше не используются
            double curve[12];
            GetPrivateProfileFloat("JOYSTICK", "l0", 0.0, &curve[0], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "l1", 0.0, &curve[1], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "l2", 0.0, &curve[2], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "l3", 0.0, &curve[3], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "m0", 0.5, &curve[4], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "m1", 0.5, &curve[5], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "m2", 0.5, &curve[6], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "m3", 0.5, &curve[7], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "r0", 1.0, &curve[8], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "r1", 1.0, &curve[9], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "r2", 1.0, &curve[10], mConfigFileName);
            GetPrivateProfileFloat("JOYSTICK", "r3", 1.0, &curve[11], mConfigFileName);
        }
    }

    SetMousePos(mWidth / 2, mHeight / 2);
    if (mSoundEnabled && ProbeSoundCaps() != nullptr) {
        mSoundEnabled = 0;
    }

    int32 width  = mWidth * gXStretch;
    int32 height = mHeight * gYStretch;
    if (mStateFlags & kAppBorderIn) {
        const int32 right = AdjustWindow(kFrameRight);
        width -= AdjustWindow(kFrameLeft) + right;
        const int32 bottom = AdjustWindow(kFrameBottom);
        height -= AdjustWindow(kFrameTop) + bottom;
    }
    ScreenElement* const screen = new ScreenElement(static_cast<uint16>(width), static_cast<uint16>(height), static_cast<uint16>(mDepth), mDrawFlags);
    mRootScreen                 = screen;
    mInputScreen                = screen;
    mScreenListTail             = screen;
    mScreenListHead             = screen;

    GetPrivateProfileFloat("RENDER", "scale_time", static_cast<double>(screen->GetWidth() - 100) * 0.005, &mScaleTime, mConfigFileName);

    GraphicsPalette* const palette = mRootScreen->pGraphicsData->GetPalette();
    if (palette) {
        palette->Upload();
    }
}

// Смена видеорежима

// 0x5DD850
int GameApp::AdjustWin(int width, int height, int depthMode, int flags) {
    int32 leaveFullscreen  = 0;
    const int32 fullscreen = mDrawFlags & GfxSurface::kFullScreen;
    if (fullscreen && !(flags & GfxSurface::kFullScreen)) {
        leaveFullscreen = 1;
    }
    if (!fullscreen && (flags & GfxSurface::kFullScreen)) {
        platform::SetMainWindowFrame(platform::WindowFrame::Borderless, true);
    }
    if (depthMode == -1) {
        depthMode = mDepth;
    }
    if (flags == -1) {
        flags = mDrawFlags;
    }
    mDrawFlags = flags;
    mDepth     = depthMode;

    if ((mStateFlags & kAppBorderIn) && !(flags & GfxSurface::kFullScreen)) {
        int32 frameX = AdjustWindow(kFrameRight);
        frameX += AdjustWindow(kFrameLeft);
        width -= frameX;
        int32 frameY = AdjustWindow(kFrameBottom);
        frameY += AdjustWindow(kFrameTop);
        height -= frameY;
    }
    ReinitGraphics(width, height, depthMode, flags);

    if (!(mDrawFlags & GfxSurface::kFullScreen)) {
        const int32 clientWidth  = gXStretch * width;
        const int32 clientHeight = gYStretch * height;
        const int32 right        = AdjustWindow(kFrameRight);
        const int32 outerWidth   = right + AdjustWindow(kFrameLeft) + clientWidth;
        const int32 bottom       = AdjustWindow(kFrameBottom);
        const int32 outerHeight  = AdjustWindow(kFrameTop) + clientHeight + bottom;
        const Rect& monitor      = gDisplaySettings.monitorRect;
        const int32 x            = (monitor.left + monitor.right - outerWidth) / 2;
        const int32 y            = (monitor.top + monitor.bottom - outerHeight) / 2;

        const int32 savedBit = mStateFlags & kAppFixedWindowSize;
        mStateFlags &= ~kAppFixedWindowSize;
        platform::PlaceMainWindow(x, y, outerWidth, outerHeight, platform::kPlaceShow);
        if (leaveFullscreen) {
            platform::SetMainWindowFrame(platform::WindowFrame::Framed, false);
            platform::PlaceMainWindow(x, y, outerWidth, outerHeight, platform::kPlaceShow | platform::kPlaceFrameChanged);
        }
        mStateFlags |= savedBit;
    }
    return 1;
}

// 0x5E1AA0. ReInitDirectDraw получает глубину mDepth, аргумент depth уходит только экранным элементам
void GameApp::ReinitGraphics(int32 width, int32 height, int32 depth, int32 flags) {
    if (flags == -1) {
        flags = mDrawFlags;
    }
    GraphicsPalette* const palette = mRootScreen->pGraphicsData->GetPalette();
    gGraphicsDevice.ChangeDisplayMode(width, height, mDepth, flags);

    if (mMenuFont) {
        delete mMenuFont;
        mMenuFont = Font::LoadFromFile(GetFullPath("menu.fon"));
        if (!mMenuFont) {
            mMenuFont = Font::LoadFromFile("menu.fon");
        }
        if (!mMenuFont) {
            mMenuFont = Font::LoadFromFile(GetFullPath("menu.sft"));
            if (!mMenuFont) {
                mMenuFont = Font::LoadFromFile("menu.sft");
            }
        }
    }

    for (ScreenElement* e = mScreenListHead; e; e = static_cast<ScreenElement*>(e->mNext)) {
        e->InitGraphicsData(width, height, depth, flags);
    }
    mWidth           = width;
    mRequestedWidth  = width;
    mHeight          = height;
    mRequestedHeight = height;
    mRootScreen->pGraphicsData->SetPalette(palette);
}

// 0x5E41F0
char* GameApp::GetFullPath(const char* name) {
    gFullPathBuffer = std::string(mGamePath) + "\\" + name;
    return gFullPathBuffer.data();
}

// 0x5D2E20 - последнее звено цепочки аварийной очистки
static int DirectDrawExitCleanup() {
    gDebugSceneView.Shutdown();
    gShadowViews.Shutdown();
    gCascadeShadows.Shutdown();
    gEnvProbeViews.Shutdown();
    gGraphicsDevice.Shutdown();
    return 0;
}

ExitCleanupCallback gExitCleanupCallback = &DirectDrawExitCleanup; // 0x67FB7C

void ShutdownSubsystems() {
    if (!gSkipSubsystemInit) {
        gExitCleanupCallback();
    }
}

int GameMain(const char* commandLine) {
    crash_report::Install();
    GameApp* const app = &gGameApp;
    app->mCmdLine      = commandLine;
    app->mExePath      = platform::ExecutablePath();

    DebugLog("%s %s", kProductName, kGameVersion);
    // Ключи оригинала из truck.ini прочитаны при статической инициализации; настройки
    // Enhanced - здесь, когда каталог данных уже выбран на всех платформах
    LoadSettings();
    gJobs.Start(gJobSettings.WorkerCount());
    // Steam требует инициализации до создания устройства рендера, иначе не работает оверлей
    steam::Init();
    if (!RunDisplayDialog(commandLine)) {
        steam::Shutdown();
        return 0;
    }

    int32 exitCode = -1;
    if (app->Init()) {
        // Пока очередь событий пуста, гонятся кадры
        int32 idleCount = 0;
        for (;;) {
            while (!platform::HasPendingEvents()) {
                app->OnIdle(idleCount++);
                steam::RunFrame();
                FlushDebugLog();
            }
            if (!platform::DispatchEvents(exitCode)) {
                break;
            }
            idleCount = 0;
        }
    }

    app->DestroyGameLevel();
    steam::Shutdown();
    return exitCode;
}
