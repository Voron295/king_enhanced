#include "MenuGraphics.h"

#include "MainMenu.h"
#include "MenuHost.h"
#include "MenuNode.h"
#include "MenuStart.h"
#include "core/DisplaySettings.h"
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/Log.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/DisplayState.h"
#include "graphics/GfxSurface.h"
#include "graphics/GraphicsPalette.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "io/ConfigHelpers.h"
#include "io/Ini.h"
#include "platform/Platform.h"
#include "platform/Window.h"
#include "ui/Font.h"
#include "ui/GraphicsSettingsWindow.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteContainerMenu.h"
#include "ui/sprite/SpriteScroll.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#if defined(_MSC_VER) && (defined(_M_IX86) || defined(_M_X64))
#include <intrin.h>
#define KING_CPU_X86_MSVC 1
#elif (defined(__GNUC__) || defined(__clang__)) && (defined(__i386__) || defined(__x86_64__))
#include <cpuid.h>
#include <x86intrin.h>
#define KING_CPU_X86_GNU 1
#endif

static int gVpas  = 0; // 0x6CED1C
static int gVpam  = 0; // 0x6CED20
static int gVpal  = 0; // 0x6CED24
static int gVpasl = 0; // 0x6CED28

// Код ошибки видеорежима (errorId, gVpa*)
enum : int {
    kModeErrorNone            = 0,
    kModeErrorUnsupported     = 3,
    kModeErrorNoTextureMemory = 5,
};

// Результат теста режима в кэше ini (ключ секции DRV%d)
enum : int {
    kModeCacheUntested        = -1,
    kModeCacheOk              = 0,
    kModeCacheUnsupported     = 1,
    kModeCacheNoTextureMemory = 2,
};

// 0x5D7AE0 - протестировать видеорежим и по глубине вычислить число буферов
// (8бит -> 1, 16бит -> 2/3, 32бит -> 6).
static int TestDirectDrawMode(int /*width*/, int /*height*/, int depthMode, int /*flags*/, int* bufCount, int* errorId, int* tmem, int* vmem) {
    // Любой режим доступен; объём памяти в ini нужен только расчёту качества графики
    const int ok = 1;
    *errorId     = kModeErrorNone;
    *tmem        = 0x4000000;
    *vmem        = 0x4000000;
    if (ok) {
        switch (depthMode) {
            case kDepth8:
                *bufCount = 1;
                break;
            case kDepth16:
                *bufCount = gSurfaceIs565 ? 2 : 3;
                break;
            case kDepth24:
            case kDepth32:
                *bufCount = 6;
                break;
            default:
                *bufCount = 0;
                break;
        }
    }
    return ok;
}

// 0x5FEF13 - семейство процессора в младшем байте, бит 0x100 - поддержка MMX
// Семейство 6 без MMX, такт = наносекунда (1 ГГц -> полный detail)
static int DetectCpuInfo() {
#if defined(KING_CPU_X86_MSVC) || defined(KING_CPU_X86_GNU)
    uint32 regs[4] = {};
#if defined(KING_CPU_X86_MSVC)
    __cpuid(reinterpret_cast<int*>(regs), 1);
#else
    __cpuid(1, regs[0], regs[1], regs[2], regs[3]);
#endif
    int info = static_cast<int>((regs[0] & 0xF00) >> 8);
    if (regs[3] & 0x800000) {
        info |= 0x100;
    }
    return info;
#else
    return 6;
#endif
}

static const int gCpuInfo = DetectCpuInfo(); // 0x71E804

// 0x513780 - снимок счётчика тактов с сериализацией конвейера: cpuid(0) до и
// после rdtsc, чтобы замер не размазало внеочередным исполнением.
static uint64 TimeStampCounter() {
#if defined(KING_CPU_X86_MSVC)
    int regs[4];
    __cpuid(regs, 0);
    uint64 tsc = __rdtsc();
    __cpuid(regs, 0);
    return tsc;
#elif defined(KING_CPU_X86_GNU)
    uint32 regs[4];
    __cpuid(0, regs[0], regs[1], regs[2], regs[3]);
    uint64 tsc = __rdtsc();
    __cpuid(0, regs[0], regs[1], regs[2], regs[3]);
    return tsc;
#else
    return static_cast<uint64>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
#endif
}

// 0x5136A0 - оценить detail-фактор (0..1) по измеренной частоте CPU: busy-wait
// 100 мс по игровому таймеру, приращение RDTSC / 100000 = МГц. Семейство < 5
// (нет RDTSC) -> 0. <300 МГц -> 0, >700 МГц -> 1, между - (МГц - 300) * 0.0025
// (на 700 МГц даёт ровно 1.0).
static double MeasureCpuDetailFactor() {
    if ((gCpuInfo & 0xFF) < 5) {
        return 0.0;
    }

    double start    = GameTimeMs();
    uint64 tsc0     = TimeStampCounter();
    double deadline = start + 100.0;
    // Крутимся, пока таймер не догнал дедлайн
    while (!(GameTimeMs() >= deadline)) {
    }
    int64 mhz = static_cast<int64>(TimeStampCounter() - tsc0) / 100000;

    // В лог уходит только младший dword
    WriteDebugWarning("MHZ=", static_cast<int>(mhz));

    if (mhz < 300) {
        return 0.0;
    }
    if (mhz > 700) {
        return 1.0;
    }
    return static_cast<double>(mhz - 300) * 0.0025;
}

// 0x5154A0 - прочитать/протестировать один видеорежим адаптера drvNum (ini-ключ
// секции DRV%d). errorId <- kModeError*, allowed <- доступен ли режим (1/0).
// Возвращает 1, если режим был свежепротестирован (значение в ini было -1), иначе 0.
static int GetIniVideoParams(int drvNum, const char* key, int width, int height, int depth, int flags, int* errorId, int* allowed) {
    char appName[32];
    sprintf(appName, "DRV%d", drvNum + 1);

    int cached;
    GetPrivateProfileInt2(appName, key, kModeCacheUntested, &cached, gGameApp.mConfigFileName);

    if (cached == kModeCacheUntested) {
        // Режим ещё не тестировался - проверить и записать в кэш
        int bufCount, tmem, vmem;
        int works = TestDirectDrawMode(width, height, depth, flags | 0x8000, &bufCount, errorId, &tmem, &vmem);
        *allowed  = (works != 0);

        int status;
        if (*allowed) {
            IniWriteString(appName, "name", gDeviceName, gGameApp.mConfigFileName);
            WritePrivateProfileInt(appName, "tmem", tmem, gGameApp.mConfigFileName);
            WritePrivateProfileInt(appName, "vmem", vmem, gGameApp.mConfigFileName);
            status = kModeCacheOk;
        } else {
            status = (*errorId != kModeErrorUnsupported) + kModeCacheUnsupported;
        }
        WritePrivateProfileInt(appName, key, status, gGameApp.mConfigFileName);
        return 1;
    }

    if (cached == kModeCacheOk) {
        *allowed = 1;
        return 0;
    }

    // закэшированная ошибка режима
    *allowed = 0;
    if (cached == kModeCacheUnsupported) {
        *errorId = kModeErrorUnsupported;
    } else if (cached == kModeCacheNoTextureMemory) {
        *errorId = kModeErrorNoTextureMemory;
    }
    return 0;
}

// 0x515930 - протестировать видеоадаптер drvNum: для каждой из 4 резолюций
// (640/800/1024/1600) прочитать/проверить доступность через кэш ini секции DRV%d.
// Возвращает 1 и заполняет out-параметры, если хоть один режим доступен; иначе 0.
// gVpaX-out получают код ошибки режима, availX-out - флаг доступности.
static int TestGraphicsAccelerator(int drvNum, int* depthMode, int* gVpasOut, int* smallAvailOut, int* gVpamOut, int* medAvailOut, int* gVpalOut, int* largeAvailOut, int* gVpaslOut, int* hugeAvailOut) {
    int savedDriver = gCurrentDriver;
    gCurrentDriver  = drvNum;

    // Режим из кэша без ошибки код ошибки не пишет
    int errorS {kModeErrorNone}, allowedS {};
    int errorM {kModeErrorNone}, allowedM {};
    int errorL {kModeErrorNone}, allowedL {};
    int errorSL {kModeErrorNone}, allowedSL {};

    int fresh = GetIniVideoParams(drvNum, "vpas", 640, 480, 2, 0x7600, &errorS, &allowedS);
    fresh |= GetIniVideoParams(drvNum, "vpam", 800, 600, 2, 0x7600, &errorM, &allowedM);
    fresh |= GetIniVideoParams(drvNum, "vpal", 1024, 768, 2, 0x7600, &errorL, &allowedL);
    fresh |= GetIniVideoParams(drvNum, "vpasl", 1600, 1200, 2, 0x7600, &errorSL, &allowedSL);

    bool writeResults = false;
    if (fresh == 0) {
        // все 4 режима прочитаны из кэша ini (свежих тестов не было)
        if (allowedS || allowedM || allowedL || allowedSL) {
            // хотя бы один доступен - сразу отдать результаты (без пересчёта дефолтов)
            writeResults = true;
        } else {
            // ни один режим не доступен - стереть кэш DRV%d и перепроверить
            char appName[16];
            sprintf(appName, "DRV%d", drvNum + 1);
            WritePrivateProfileInt(appName, "vpas", -1, gGameApp.mConfigFileName);
            WritePrivateProfileInt(appName, "vpam", -1, gGameApp.mConfigFileName);
            WritePrivateProfileInt(appName, "vpal", -1, gGameApp.mConfigFileName);
            WritePrivateProfileInt(appName, "vpasl", -1, gGameApp.mConfigFileName);
            GetIniVideoParams(drvNum, "vpas", 640, 480, 2, 0x7600, &errorS, &allowedS);
            GetIniVideoParams(drvNum, "vpam", 800, 600, 2, 0x7600, &errorM, &allowedM);
            GetIniVideoParams(drvNum, "vpal", 1024, 768, 2, 0x7600, &errorL, &allowedL);
            GetIniVideoParams(drvNum, "vpasl", 1600, 1200, 2, 0x7600, &errorSL, &allowedSL);
        }
    }

    if (!writeResults) {
        MenuGraphics::ApplyDefaultVideoMode(allowedS, allowedM, allowedL);
        if (!allowedS && !allowedM && !allowedL && !allowedSL) {
            gCurrentDriver = savedDriver; // ни один режим не доступен - откат
            return 0;
        }
    }

    *depthMode     = GetDepthMode();
    *gVpasOut      = errorS;
    *smallAvailOut = allowedS;
    *gVpamOut      = errorM;
    *medAvailOut   = allowedM;
    *gVpalOut      = errorL;
    *largeAvailOut = allowedL;
    *gVpaslOut     = errorSL;
    *hugeAvailOut  = allowedSL;
    return 1;
}

// Вход в сетевую игру стартовым узлом меню
static void MenuNodeInitMultiplayer(int mode) {
    gStartMenuNode->InitMultiplayer(mode);
}

// 0x515C00. Настройки показывает окно imgui; экран остаётся пустым пунктом
// главного меню, а видеорежим, grf и dtl читаются из ini как прежде
MenuGraphics::MenuGraphics(ScreenElement* a2)
    : MainMenuElement(a2, ScreenElement::DefaultPos, 0, gMatrix1Font, nullptr) {
    int numdev;
    GetPrivateProfileInt2("ENV", "numdev", 1, &numdev, gGameApp.mConfigFileName);
    mCurrentDriver = numdev - 1;
    gCurrentDriver = mCurrentDriver;

    if (!TestGraphicsAccelerator(mCurrentDriver, &mDepthMode, &gVpas, &mSmallResAvailable, &gVpam, &mMedResAvailable, &gVpal, &mLargeResAvailable, &gVpasl, &mHugeResAvailable)) {
        WriteDebugWarning("Your computer does not have graphic accelerator", 0);
        platform::ShowErrorBox("ERROR", "Your computer does not have graphic accelerator");
        FlushDebugLog();
        std::_Exit(0);
    }

    int video;
    GetPrivateProfileInt2("EFFECTS", "video", kVideoChangeMode | kVideoResMedium | kDepth16, &video, gGameApp.mConfigFileName);
    mVideoIni = video;
    if (mMedResAvailable == 0 && (mVideoIni & kVideoResMask) > kVideoResSmall) {
        mVideoIni = (mVideoIni & kVideoDepthMask) | kVideoResSmall;
    }

    const Rect& monitor = gDisplaySettings.monitorRect;
    platform::PlaceMainWindow((monitor.left + monitor.right - 640) / 2, (monitor.top + monitor.bottom - 480) / 2, 640, 480, platform::kPlaceShow);

    SetCursors(new MenuMouse("cursor.msk"));

    int dtlVal;
    GetPrivateProfileInt2("EFFECTS", "dtl", 100, &dtlVal, gGameApp.mConfigFileName);
    mDetailLevel = static_cast<int16>(dtlVal);
    int grfVal;
    GetPrivateProfileInt2("EFFECTS", "grf", 100, &grfVal, gGameApp.mConfigFileName);
    mGraphicsQuality = static_cast<int16>(grfVal);
}

void MenuGraphics::Preload() {
    MainMenuElement::Preload();
    GraphicsPalette* const palette = gGameApp.mRootScreen->pGraphicsData->GetPalette();
    if (!palette) {
        return;
    }
    if (!mUnderlay) {
        mSavedClearMode = gGameApp.mClearMode;
        mUnderlay       = true;
    }
    // Середина главного меню - прозрачный круг: под ним виден цвет очистки кадра
    gGameApp.mClearMode = palette->FindNearestColor(kSettingsBackColor[0], kSettingsBackColor[1], kSettingsBackColor[2]);
}

void MenuGraphics::SetActive() {
    MainMenuElement::SetActive();
    if (mUnderlay) {
        gGameApp.mClearMode = mSavedClearMode;
        mUnderlay           = false;
    }
}

// Штатные размеры кадра по ступеням mVideoIni & kVideoResMask
static const int32 kStandardFrameSizes[4][2] = {{640, 480}, {800, 600}, {1024, 768}, {1600, 1200}};

bool MenuGraphics::HasDisplayFrameSize() const {
    return gDisplaySettings.frameSize != DisplaySettings::FrameSize::GameMenu;
}

bool MenuGraphics::GetGameFrameSize(int32& width, int32& height) const {
    if (gDisplaySettings.frameSize == DisplaySettings::FrameSize::Monitor) {
        width  = gDisplaySettings.monitorRect.right - gDisplaySettings.monitorRect.left;
        height = gDisplaySettings.monitorRect.bottom - gDisplaySettings.monitorRect.top;
        return true;
    }
    if (gDisplaySettings.frameSize == DisplaySettings::FrameSize::Custom) {
        width  = gDisplaySettings.width;
        height = gDisplaySettings.height;
        return true;
    }
    const int32 mode = mVideoIni & kVideoResMask;
    if (mode < kVideoResSmall || mode > kVideoResHuge) {
        return false;
    }
    width  = kStandardFrameSizes[mode / kVideoResStep - 1][0];
    height = kStandardFrameSizes[mode / kVideoResStep - 1][1];
    return true;
}

int32 MenuGraphics::GetHudMode() const {
    int32 width  = 0;
    int32 height = 0;
    if (!HasDisplayFrameSize() || !GetGameFrameSize(width, height)) {
        return mVideoIni & kVideoResMask;
    }
    int32 mode = kVideoResSmall;
    for (int32 i = 1; i < 4; ++i) {
        if (width >= kStandardFrameSizes[i][0] && height >= kStandardFrameSizes[i][1]) {
            mode = (i + 1) * kVideoResStep;
        }
    }
    return mode;
}

// 0x516250
void MenuGraphics::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnOk: { // применить настройки и выйти (либо войти в сетевую игру)
            int resMode   = mVideoIni & (kVideoChangeMode | kVideoResMask);
            bool startNet = false;
            int vpaValue  = 0;
            if (resMode == (kVideoChangeMode | kVideoResSmall) && (mVideoIni & kVideoDepthMask) == kDepth16 && !mSmallResAvailable) {
                vpaValue = gVpas;
                startNet = true;
            } else if (resMode == (kVideoChangeMode | kVideoResMedium) && (mVideoIni & kVideoDepthMask) == kDepth16 && !mMedResAvailable) {
                vpaValue = gVpam;
                startNet = true;
            } else if (resMode == (kVideoChangeMode | kVideoResLarge) && (mVideoIni & kVideoDepthMask) == kDepth16 && !mLargeResAvailable) {
                vpaValue = gVpal;
                startNet = true;
            } else if (resMode == (kVideoChangeMode | kVideoResHuge) && (mVideoIni & kVideoDepthMask) == kDepth16 && !mHugeResAvailable) {
                vpaValue = gVpasl;
                startNet = true;
            }

            if (startNet) {
                MenuNodeInitMultiplayer(vpaValue == kModeErrorNoTextureMemory ? MenuNode::kStatusNoTextureMemory : MenuNode::kStatusResolutionFailed);
                gMenuSwitchAllowed = 0;
                break;
            }

            SetActive();
            gMenuMain->m_pCurrentActiveMenu = nullptr;
            if (gGameApp.mInputScreen == static_cast<ScreenElement*>(this)) {
                gMenuMain->Preload();
            }
            WritePrivateProfileInt("EFFECTS", "video", mVideoIni, gGameApp.mConfigFileName);
            WritePrivateProfileInt("ENV", "numdev", mCurrentDriver + 1, gGameApp.mConfigFileName);
            WritePrivateProfileInt("EFFECTS", "grf", mGraphicsQuality, gGameApp.mConfigFileName);
            WritePrivateProfileInt("EFFECTS", "dtl", mDetailLevel, gGameApp.mConfigFileName);
            break;
        }
        default:
            break;
    }
}

// 0x515670 - пересчитать дефолты графики после (пере)детекта адаптера и выбрать
// разрешение по умолчанию. Пишет глобальные меню (gMenuGraphics/gMenuStart/gMenuHost),
// которые при первом вызове (из конструктора MenuGraphics) ещё null.
void MenuGraphics::ApplyDefaultVideoMode(int smallResAvailable, int medResAvailable, int largeResAvailable) {
    WritePrivateProfileInt("EFFECTS", "eff", 0x3FF, gGameApp.mConfigFileName);

    // Детализация из измеренной скорости CPU (фактор 0..1 -> 0..100)
    int detail = (int)(MeasureCpuDetailFactor() * 100.0);
    WritePrivateProfileInt("EFFECTS", "dtl", detail, gGameApp.mConfigFileName);
    if (gMenuGraphics) {
        gMenuGraphics->mDetailLevel = (int16)detail;
    }

    // Качество графики из объёма видеопамяти: grf = (ln(vmemMB) - 1.8) * 0.625 * 100, кламп 0..100
    int vmemBytes;
    GetPrivateProfileInt2("DRV1", "vmem", 0, &vmemBytes, gGameApp.mConfigFileName);
    int quality = 0;
    if (vmemBytes) {
        int vmemMB = vmemBytes / 0x100000;
        quality    = (int)((log((double)vmemMB) - 1.8) * 0.625 * 100.0);
        if (quality > 100) {
            quality = 100;
        } else if (quality < 0) {
            quality = 0;
        }
    }
    WritePrivateProfileInt("EFFECTS", "grf", quality, gGameApp.mConfigFileName);
    if (gMenuGraphics) {
        gMenuGraphics->mGraphicsQuality = (int16)quality;
    }

    // Плотность трафика = detail * quality / 100
    int traffic = detail * quality / 100;
    if (gMenuStart) {
        gMenuStart->SetTrafficSize((int16)traffic);
    }
    if (gMenuHost) {
        gMenuHost->SetTrafficSize((int16)traffic);
    }
    WritePrivateProfileInt("EFFECTS", "trafs", traffic, gGameApp.mConfigFileName);
    WritePrivateProfileInt("EFFECTS", "trafm", traffic, gGameApp.mConfigFileName);

    // Разрешение по умолчанию
    int videoMode;
    if (quality > 50 && medResAvailable && largeResAvailable) {
        videoMode = kVideoChangeMode | kVideoResMedium | kDepth16;
    } else if (smallResAvailable) {
        videoMode = kVideoChangeMode | kVideoResSmall | kDepth16;
    } else if (medResAvailable) {
        videoMode = kVideoChangeMode | kVideoResMedium | kDepth16;
    } else {
        videoMode = kVideoChangeMode | kVideoResLarge | kDepth16;
    }
    if (gMenuGraphics) {
        gMenuGraphics->mVideoIni = videoMode;
    }
    WritePrivateProfileInt("EFFECTS", "video", videoMode, gGameApp.mConfigFileName);
}
