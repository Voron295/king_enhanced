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

    CONFIG_FIELD(int32, monitor, -1, {.min = -1, .max = 64, .label = "Монитор", .tooltip = "Номер монитора в порядке перечисления; -1 и номер вне списка - основной"})
    CONFIG_FIELD(FrameSize, frameSize, FrameSize::Monitor, {.label = "Размер кадра", .tooltip = "Размер кадра заезда: monitor - размер монитора, custom - width x height, menu - размер ступени [EFFECTS] video из truck.ini. На Android и iOS - всегда размер экрана", .names = kFrameSizeNames})
    CONFIG_FIELD(int32, width, {}, {.min = 0, .max = 16384, .label = "Ширина кадра", .tooltip = "Ширина кадра при frameSize = custom; меньше 640 - размер монитора"})
    CONFIG_FIELD(int32, height, {}, {.min = 0, .max = 16384, .label = "Высота кадра", .tooltip = "Высота кадра при frameSize = custom; меньше 480 - размер монитора"})
    CONFIG_FIELD(bool, windowed, {}, {.label = "В окне", .tooltip = "Оконный режим; на Android и iOS - всегда полный экран"})
    CONFIG_FIELD(bool, vsync, true, {.label = "Вертикальная синхронизация"})
    CONFIG_FIELD(bool, showDialog, true, {.label = "Окно выбора при старте", .tooltip = "Выключено - окно открывают Shift при запуске или ключ командной строки -display"})
    CONFIG_FIELD(bool, noLod, true, {.label = "Без LOD", .tooltip = "Модели рисуются самым детальным уровнем; фонари, колёса и другие детали, которые оригинал убирает вдали, остаются на любом расстоянии (в тенях и отражениях окружения их нет); отсечение по области остаётся"})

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
// low, medium, high, ultra; новый уровень отражений ставит SSR по умолчанию для него
int32 GetShadowLevel();
int32 GetReflectionLevel();
void ApplyShadowLevel(int32 level);
void ApplyReflectionLevel(int32 level);

// Окно выбора монитора и разрешения; показывается, если не отключено, и всегда
// при зажатом Shift или ключе -display в commandLine. Выбор сохраняется в
// config/settings.json. false - игрок выбрал выход
bool RunDisplayDialog(const char* commandLine);
