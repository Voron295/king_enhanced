#pragma once
#include "core/DisplaySettings.h"
#include "core/config/Section.h"
#include "game/ai/CareerSettings.h"
#include "game/effects/EffectsUserSettings.h"
#include "game/tasks/viewer/CameraSettings.h"
#include "game/vehicle/TrafficSettings.h"
#include "graphics/frame/ReflectionUserSettings.h"
#include "graphics/frame/ShadowUserSettings.h"
#include "input/ControlsSettings.h"
#include "net/NetSettings.h"
#include "ui/hud/HudSettings.h"

// Качество картинки: группа graphics.quality
struct GraphicsQualitySettings : config::Section<GraphicsQualitySettings, config::Scope::User> {
    CONFIG_FIELD(DisplaySettings::Lighting, lighting, DisplaySettings::Lighting::Deferred, {.label = "Освещение", .tooltip = "deferred - улучшенная графика, forward - классическая картинка. Действует со следующего запуска; на GLES всегда forward", .names = DisplaySettings::kLightingNames})
    // Кабина темнее мира за стеклом; false - свет кабины оригинала
    CONFIG_FIELD(bool, cabLight, true, {.label = "Свет кабины", .tooltip = "Кабина освещена слабее мира за стеклом. Выключено - кабина светится, как в оригинале"})
    // Подсветка приборов при включённых фарах; false - тёмные приборы оригинала
    CONFIG_FIELD(bool, dashBacklight, true, {.label = "Подсветка приборов", .tooltip = "При включённых фарах шкалы и цифры приборов в кабине подсвечены тёплым светом, а стрелки светятся чуть ярче своим цветом. Выключено - приборы без подсветки, как в оригинале"})
    // Солнце, луна, лампы мира и фары машин освещают кабину при улучшенной графике
    CONFIG_FIELD(bool, cabWorldLight, true, {.label = "Свет мира в кабине", .tooltip = "Солнце, луна, фонари и фары других машин освещают капот и кабину (улучшенная графика). Выключено - кабину освещает только её собственный свет"})
};

// Графика: группа graphics
struct GraphicsUserSettings : config::Section<GraphicsUserSettings, config::Scope::User> {
    CONFIG_FIELD(DisplaySettings, display, {}, {.label = "Вывод"})
    CONFIG_FIELD(GraphicsQualitySettings, quality, {}, {.label = "Качество"})
    CONFIG_FIELD(ShadowUserSettings, shadows, {}, {.label = "Тени"})
    CONFIG_FIELD(ReflectionUserSettings, reflections, {}, {.label = "Отражения"})
};

// Выбор игрока: корень файла config/settings.json. Пишут окно выбора при старте, окно
// настроек графики и отладочная панель
struct UserSettings : config::Section<UserSettings, config::Scope::User> {
    CONFIG_FIELD(GraphicsUserSettings, graphics, {}, {.label = "Графика"})
    CONFIG_FIELD(CameraSettings, camera, {}, {.label = "Камера"})
    CONFIG_FIELD(TrafficSettings, traffic, {}, {.label = "Трафик"})
    CONFIG_FIELD(CareerSettings, career, {}, {.label = "Карьера"})
    CONFIG_FIELD(EffectsUserSettings, effects, {}, {.label = "Эффекты"})
    CONFIG_FIELD(HudSettings, hud, {}, {.label = "Интерфейс"})
    CONFIG_FIELD(ControlsSettings, controls, {}, {.label = "Управление"})
    CONFIG_FIELD(NetSettings, net, {}, {.label = "Сеть"})

    // Умолчания, у SSR - по уровню отражений
    UserSettings MakeBaseline() const;
};

extern UserSettings gUserSettings;
extern GraphicsQualitySettings& gGraphicsQuality;
