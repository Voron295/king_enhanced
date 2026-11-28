#pragma once
#include "core/config/Section.h"

// Тени отложенного освещения, выбор игрока: группа graphics.shadows файла
// config/settings.json. Значения набора качества - в ShadowSettings
struct ShadowUserSettings : config::Section<ShadowUserSettings, config::Scope::User> {
    enum class Quality : uint8 {
        Low,
        Medium,
        High,
        Ultra,
        Count,
    };

    static constexpr const char* kQualityNames[] = {"low", "medium", "high", "ultra"};

    CONFIG_FIELD(bool, enabled, true, {.label = "Тени", .tooltip = "Все тени отложенного освещения"})
    CONFIG_FIELD(Quality, quality, Quality::High, {.label = "Качество", .tooltip = "Набор значений теней; правки набора разработчиком - в config/dev/shadows.json", .names = kQualityNames})

    static const char* QualityName(Quality value) { return value < Quality::Count ? kQualityNames[static_cast<size_t>(value)] : "custom"; }
};

extern ShadowUserSettings& gShadowUserSettings;
