#pragma once
#include "core/config/Section.h"

#include <SDL3/SDL_platform.h>

#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
inline constexpr bool kDefaultTouchControls = true;
#else
inline constexpr bool kDefaultTouchControls = false;
#endif

// Экранное управление: группа controls файла config/settings.json
struct ControlsSettings : config::Section<ControlsSettings, config::Scope::User> {
    // Руль - касанием экрана или наклоном устройства (акселерометр)
    enum class Steer : uint8 {
        Touch,
        Tilt,
    };

    static constexpr const char* kSteerNames[] = {"touch", "tilt"};

    CONFIG_FIELD(bool, touch, kDefaultTouchControls, {.label = "Сенсорное управление"})
    CONFIG_FIELD(Steer, steer, Steer::Touch, {.label = "Руль", .tooltip = "touch - касанием экрана, tilt - наклоном устройства; без датчика - касанием", .names = kSteerNames})
};

extern ControlsSettings& gControlsSettings;
