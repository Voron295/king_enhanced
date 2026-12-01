#pragma once
#include "core/config/Section.h"

// Отражения окружения отложенного освещения, выбор игрока: группа graphics.reflections
// файла config/settings.json. Значения набора качества - в ReflectionSettings
struct ReflectionUserSettings : config::Section<ReflectionUserSettings, config::Scope::User> {
    enum class Quality : uint8 {
        Low,
        Medium,
        High,
        Ultra,
        Count,
    };

    static constexpr const char* kQualityNames[] = {"low", "medium", "high", "ultra"};
    // Отражение по экрану по умолчанию у уровней low..ultra
    static constexpr bool kQualitySsr[] = {false, true, true, true};

    CONFIG_FIELD(bool, enabled, true, {.label = "Отражения окружения", .tooltip = "Выключено - без отражений окружения, куб не рисуется"})
    CONFIG_FIELD(Quality, quality, Quality::High, {.label = "Качество", .tooltip = "Набор значений отражений; правки набора разработчиком - в config/dev/reflections.json", .names = kQualityNames})
    CONFIG_FIELD(bool, paint, true, {.label = "Отражения на машинах", .tooltip = "Краска машин отражает окружение лаком по Френелю"})
    CONFIG_FIELD(bool, ssr, true, {.label = "SSR", .tooltip = "Поверх куба - отражение того, что видно на экране (копия освещённого кадра до отражений); где луч не попал - куб"})

    // Уровень и SSR по умолчанию для него
    void ApplyQuality(Quality value) {
        quality = value < Quality::Count ? value : Quality::High;
        ssr     = kQualitySsr[static_cast<size_t>(quality)];
    }

    static const char* QualityName(Quality value) { return value < Quality::Count ? kQualityNames[static_cast<size_t>(value)] : "custom"; }
};

extern ReflectionUserSettings& gReflectionUserSettings;
