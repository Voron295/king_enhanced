#pragma once
#include "core/config/Section.h"

#include <array>

// Цвет света в линейном пространстве
using TunnelLampColor = std::array<float, 3>;
// Тёплый белый люминесцентных ламп
inline constexpr TunnelLampColor kTunnelLampColor = {1.0f, 0.96f, 0.88f};

// Нарисованные лампы тоннелей при улучшенной графике (PaintedLamps): файл
// config/dev/tunnelLamps.json
struct TunnelLampSettings : config::Section<TunnelLampSettings> {
    // Сила лампы: поверхность, обращённая к лампе, на d м получает яркость / (1 + (d / спад)^2)
    CONFIG_FIELD(float, brightness, 1.5f, {.min = 0.0, .max = 20.0, .label = "Яркость", .tooltip = "Сила одной лампы; на расстоянии спада - вдвое меньше", .format = "%.2f"})
    CONFIG_FIELD(TunnelLampColor, color, kTunnelLampColor, {.min = 0.0, .max = 10.0, .label = "Цвет", .tooltip = "Цвет света ламп; яркость задаётся отдельно", .ui = config::Ui::Color})
    CONFIG_FIELD(float, range, 14.0f, {.min = 1.0, .max = 100.0, .label = "Дальность, м", .tooltip = "Дальше лампа не светит, к этому расстоянию свет плавно гаснет", .format = "%.1f"})
    CONFIG_FIELD(float, falloff, 4.1f, {.min = 0.5, .max = 100.0, .label = "Спад, м", .tooltip = "Расстояние от лампы, на котором её сила вдвое меньше", .format = "%.1f"})
    // Лампы дальше этого от камеры не светят; к краю отбора гаснут плавно
    CONFIG_FIELD(float, radius, 160.0f, {.min = 10.0, .max = 1000.0, .label = "Дальность отбора, м", .tooltip = "Лампы дальше этого расстояния от камеры не светят", .format = "%.0f", .sliderMax = 400.0})
    CONFIG_FIELD(int32, maxLamps, 64, {.min = 0, .max = 512, .label = "Ламп в кадре", .tooltip = "Сколько ближайших ламп впереди камеры светят в кадре"})
    // Точка лампы сдвинута от грани в сторону камеры (внутрь тоннеля), чтобы стена не заслоняла свет
    CONFIG_FIELD(float, lampOffset, 0.25f, {.min = 0.0, .max = 2.0, .label = "Сдвиг от стены, м", .tooltip = "Насколько точка лампы отстоит от стены внутрь тоннеля; действует на модули, собранные после правки", .format = "%.2f"})
    CONFIG_FIELD(float, fade, 0.35f, {.min = 0.01, .max = 1.0, .label = "Доля разгорания", .tooltip = "Доля дальности отбора у её края, на которой лампы плавно разгораются", .format = "%.2f"})
};

inline TunnelLampSettings gTunnelLampSettings;
