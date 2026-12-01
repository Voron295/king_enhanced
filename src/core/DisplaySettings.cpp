#include "core/DisplaySettings.h"

#include "core/Settings.h"
#include "core/StringCompare.h"
#include "core/UserSettings.h"
#include "graphics/RenderSettings.h"

#include <SDL3/SDL_platform.h>
#include <algorithm>
#include <cmath>
#include <vector>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace {

constexpr int32 kQualityLevels = 4;

bool HasDisplaySwitch(const char* commandLine) {
    if (!commandLine) {
        return false;
    }
    const char kSwitch[] = "display";
    const size_t length  = sizeof(kSwitch) - 1;
    const char* cursor   = commandLine;
    while (*cursor) {
        while (*cursor == ' ' || *cursor == '\t') {
            ++cursor;
        }
        const char* const token = cursor;
        while (*cursor && *cursor != ' ' && *cursor != '\t') {
            ++cursor;
        }
        const size_t tokenLength = static_cast<size_t>(cursor - token);
        if (tokenLength == length + 1 && (token[0] == '-' || token[0] == '/') && CompareNoCaseN(token + 1, kSwitch, length) == 0) {
            return true;
        }
    }
    return false;
}

template <class User>
int32 QualityLevel(const User& user) {
    return user.enabled ? static_cast<int32>(user.quality) + 1 : 0;
}

// SSR отражений при смене уровня - по уровню
template <class User>
void ApplyQualityLevel(User& user, int32 level) {
    user.enabled = level > 0;
    if (level > 0 && level <= kQualityLevels) {
        const auto quality = static_cast<typename User::Quality>(level - 1);
        if (quality != user.quality) {
            if constexpr (requires { user.ApplyQuality(quality); }) {
                user.ApplyQuality(quality);
            } else {
                user.quality = quality;
            }
        }
    }
}

} // namespace

void ResolveDisplaySettings() {
    DisplaySettings& s                                = gDisplaySettings;
    const std::vector<platform::MonitorInfo> monitors = platform::EnumerateMonitors();
    s.activeMonitor                                   = s.monitor;
    if (s.monitor < 0 || static_cast<size_t>(s.monitor) >= monitors.size()) {
        s.activeMonitor = 0;
        for (size_t i = 0; i < monitors.size(); ++i) {
            if (monitors[i].primary) {
                s.activeMonitor = static_cast<int32>(i);
            }
        }
    }
    s.monitorRect = monitors.empty() ? platform::PrimaryScreenRect() : monitors[static_cast<size_t>(s.activeMonitor)].rect;
    if (s.frameSize != DisplaySettings::FrameSize::Custom || s.width < 640 || s.height < 480) {
        if (s.frameSize == DisplaySettings::FrameSize::Custom) {
            s.frameSize = DisplaySettings::FrameSize::Monitor;
        }
        s.width  = 0;
        s.height = 0;
    }

#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
    // Окно на телефоне всегда во весь экран
    s.frameSize = DisplaySettings::FrameSize::Monitor;
    s.width     = 0;
    s.height    = 0;
    s.windowed  = false;
#endif
#ifdef SDL_PLATFORM_IOS
    // Границы экрана UIKit - в точках, а кадр игры строится в пикселях экрана
    if (!monitors.empty()) {
        const platform::MonitorInfo& info = monitors[static_cast<size_t>(s.activeMonitor)];
        const float density               = platform::DisplayPixelDensity(info.displayId);
        s.frameSize                       = DisplaySettings::FrameSize::Custom;
        s.width                           = static_cast<int32>(std::lround(static_cast<float>(info.rect.Width()) * density));
        s.height                          = static_cast<int32>(std::lround(static_cast<float>(info.rect.Height()) * density));
    }
#endif

    s.activeRenderApi = gRenderSettings.renderApi;
#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
    // Настольного OpenGL на телефоне нет
    s.activeRenderApi = rhi::Backend::OpenGLES;
#elif !defined(_WIN32)
    if (s.activeRenderApi == rhi::Backend::D3D11) {
        s.activeRenderApi = rhi::Backend::OpenGL;
    }
#endif
    const bool deferred = gGraphicsQuality.lighting == DisplaySettings::Lighting::Deferred && s.activeRenderApi != rhi::Backend::OpenGLES;
    s.activeLighting    = deferred ? DisplaySettings::Lighting::Deferred : DisplaySettings::Lighting::Forward;
}

int32 GetShadowLevel() {
    return QualityLevel(gShadowUserSettings);
}

int32 GetReflectionLevel() {
    return QualityLevel(gReflectionUserSettings);
}

void ApplyShadowLevel(int32 level) {
    ApplyQualityLevel(gShadowUserSettings, level);
}

void ApplyReflectionLevel(int32 level) {
    ApplyQualityLevel(gReflectionUserSettings, level);
}

bool RunDisplayDialog(const char* commandLine) {
    ResolveDisplaySettings();
#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
    return true;
#endif
#ifdef KING_TEST_HARNESS
    // Прогон идёт со скрытым окном: настоящий Shift и ключ showDialog не открывают выбор
    if (harness::IsActive()) {
        return true;
    }
#endif
    DisplaySettings& s = gDisplaySettings;
    if (!s.showDialog && !platform::IsShiftHeld() && !HasDisplaySwitch(commandLine)) {
        return true;
    }
    const std::vector<platform::MonitorInfo> monitors = platform::EnumerateMonitors();
    if (monitors.empty()) {
        return true;
    }
    platform::DisplayChoice choice;
    choice.monitor    = s.activeMonitor;
    choice.frameSize  = s.frameSize;
    choice.width      = s.width;
    choice.height     = s.height;
    choice.windowed   = s.windowed;
    choice.vsync      = s.vsync;
    choice.showDialog = s.showDialog;
    choice.noLod      = s.noLod;
    // Deferred на GLES не делается: выбора нет
    choice.lightingChoice   = s.activeRenderApi != rhi::Backend::OpenGLES;
    choice.deferredLighting = s.activeLighting == DisplaySettings::Lighting::Deferred;
    choice.shadowLevel      = GetShadowLevel();
    choice.reflectionLevel  = GetReflectionLevel();
    choice.ssr              = gReflectionUserSettings.ssr;
    choice.paintReflections = gReflectionUserSettings.paint;
    choice.chaseSmoothing   = gCameraSettings.chaseSmoothing;
    choice.chaseRotateSpeed = gCameraSettings.chaseRotateSpeed;
    choice.highCabinEye     = gCameraSettings.highCabinEye;
    choice.cabZoom          = gCameraSettings.cabZoom;
    choice.earlyTraffic     = gTrafficSettings.earlyDetail;
    choice.trailerFraming   = gCameraSettings.trailerFraming;
    choice.trafficDensity   = gTrafficSettings.density;
    choice.licenceMovieOnce = gCareerSettings.licenceMovieOnce;
    choice.tyreSmoke        = gEffectsUserSettings.tyreSmoke;
    choice.topBarScale      = gHudSettings.topBarScale;
    choice.sideScale        = gHudSettings.sideScale;
    choice.bottomScale      = gHudSettings.bottomScale;
    choice.mapLineScale     = gHudSettings.mapLineScale;
    choice.mapIconScale     = gHudSettings.mapIconScale;
    choice.mapSize          = gHudSettings.mapSize;
    choice.minimapSize      = gHudSettings.minimapSize;
    switch (platform::RunDisplayDialog(monitors, choice)) {
        case platform::DisplayDialogResult::Accepted:
            if (choice.monitor != s.activeMonitor) {
                s.monitor       = choice.monitor;
                s.activeMonitor = choice.monitor;
            }
            s.monitorRect = monitors[static_cast<size_t>(choice.monitor)].rect;
            s.windowed    = choice.windowed;
            s.vsync       = choice.vsync;
            s.showDialog  = choice.showDialog;
            s.noLod       = choice.noLod;
            s.frameSize   = choice.frameSize;
            s.width       = choice.width;
            s.height      = choice.height;
            if (choice.lightingChoice) {
                gGraphicsQuality.lighting = choice.deferredLighting ? DisplaySettings::Lighting::Deferred : DisplaySettings::Lighting::Forward;
                s.activeLighting          = gGraphicsQuality.lighting;
                if (choice.deferredLighting) {
                    ApplyShadowLevel(choice.shadowLevel);
                    ApplyReflectionLevel(choice.reflectionLevel);
                    if (choice.reflectionLevel > 0) {
                        gReflectionUserSettings.ssr   = choice.ssr;
                        gReflectionUserSettings.paint = choice.paintReflections;
                    }
                }
            }
            gCameraSettings.chaseSmoothing   = choice.chaseSmoothing;
            gCameraSettings.chaseRotateSpeed = choice.chaseRotateSpeed;
            gCameraSettings.highCabinEye     = choice.highCabinEye;
            gCameraSettings.cabZoom          = choice.cabZoom;
            gTrafficSettings.earlyDetail     = choice.earlyTraffic;
            gCameraSettings.trailerFraming   = choice.trailerFraming;
            gTrafficSettings.density         = choice.trafficDensity;
            gCareerSettings.licenceMovieOnce = choice.licenceMovieOnce;
            gEffectsUserSettings.tyreSmoke   = choice.tyreSmoke;
            gHudSettings.topBarScale         = choice.topBarScale;
            gHudSettings.sideScale           = choice.sideScale;
            gHudSettings.bottomScale         = choice.bottomScale;
            gHudSettings.mapLineScale        = choice.mapLineScale;
            gHudSettings.mapIconScale        = choice.mapIconScale;
            gHudSettings.mapSize             = choice.mapSize;
            gHudSettings.minimapSize         = choice.minimapSize;
            SaveSettings();
            return true;
        case platform::DisplayDialogResult::Cancelled:
            return false;
        default:
            // Без окна выбора игра стартует с сохранёнными настройками
            return true;
    }
}
