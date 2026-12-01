#pragma once
#include "core/config/Section.h"

// ABS, купленный на СТО: файл config/dev/abs.json
struct AbsSettings : config::Section<AbsSettings> {
    CONFIG_FIELD(float, gripShare, 0.9f, {.min = 0.1, .max = 1.0, .label = "Доля сцепления", .tooltip = "Доля сцепления колеса, на которой ABS держит тормозное усилие сверх сцепления", .format = "%.2f"})
    CONFIG_FIELD(float, minSpeed, 1.0f, {.min = 0.0, .max = 10.0, .label = "Скорость выключения, м/с", .tooltip = "Ниже этой скорости ABS не вмешивается: колесо блокируется, и машина стоит на тормозе", .format = "%.2f"})
};

inline AbsSettings gAbsSettings;
