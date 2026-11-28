#pragma once
#include "core/config/Section.h"
#include "graphics/rhi/RhiTypes.h"
#include "math/Rect.h"
#include "platform/Window.h"

// Вывод из окна выбора при старте: группа graphics.display файла config/settings.json
struct DisplaySettings : config::Section<DisplaySettings, config::Scope::User> {
    // Что задаёт размер кадра заезда
    using FrameSize = platform::DisplayFrameSize;
    // На GLES, а значит на Android и iOS, освещение всегда forward
    enum class Lighting : uint8 {
        Forward,
        Deferred,
    };

    static constexpr const char* kFrameSizeNames[] = {"monitor", "custom", "menu"};
    static constexpr const char* kLightingNames[]  = {"forward", "deferred"};

    // Номер монитора в порядке перечисления; -1 и номер вне списка - основной
    CONFIG_FIELD(int32, monitor, -1, {.min = -1, .max = 64})
    CONFIG_FIELD(FrameSize, frameSize, FrameSize::Monitor, {.names = kFrameSizeNames})
    // Размер кадра при FrameSize::Custom, не меньше 640x480
    CONFIG_FIELD(int32, width, {}, {.min = 0, .max = 16384})
    CONFIG_FIELD(int32, height, {}, {.min = 0, .max = 16384})
    CONFIG_FIELD(bool, windowed, {})
    // Вывод кадра с ожиданием обновления экрана
    CONFIG_FIELD(bool, vsync, true)
    CONFIG_FIELD(bool, showDialog, true)
    // Модели всегда самым детальным уровнем LOD; отсечение по дальности остаётся
    CONFIG_FIELD(bool, noLod, true)

    // Бэкенд рендера этого запуска: render.renderApi под платформу
    rhi::Backend activeRenderApi = rhi::Backend::D3D11;
    // Режим освещения этого запуска
    Lighting activeLighting = Lighting::Forward;
    // Монитор этого запуска: monitor или основной, если monitor не выбран или отключён
    int32 activeMonitor = 0;
    // Выбранный монитор в координатах рабочего стола
    Rect monitorRect;
};

extern DisplaySettings& gDisplaySettings;

// Монитор по номеру, размер кадра и бэкенд под платформу, режим освещения запуска
void ResolveDisplaySettings();

// Уровни теней и отражений deferred окон настроек: 0 - выключено, 1-4 - наборы
// low, medium, high, ultra. Смена уровня ставит значения нового набора поверх
// прежних, тот же уровень ничего не меняет
int32 GetShadowLevel();
int32 GetReflectionLevel();
void ApplyShadowLevel(int32 level);
void ApplyReflectionLevel(int32 level);

// Окно выбора монитора и разрешения; показывается, если не отключено, и всегда
// при зажатом Shift или ключе -display в commandLine. Выбор сохраняется в
// config/settings.json. false - игрок выбрал выход
bool RunDisplayDialog(const char* commandLine);
