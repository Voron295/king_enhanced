#pragma once
#include "core/config/Section.h"

// Адаптивные курки DualSense, подбор при разработке: файл config/dev/triggers.json. Сила - 0..8, зона - 0..9, десятая часть хода
struct TriggerSettings : config::Section<TriggerSettings> {
    CONFIG_FIELD(float, gasPush, 0.05f, {.min = 0.0, .max = 0.09, .label = "Газ: продавить упор", .tooltip = "Доля хода за началом упора, после которой снимается ограничение газа", .format = "%.2f"})
    CONFIG_FIELD(int32, brakeZone, 1, {.min = 0, .max = 9, .label = "Тормоз: начало сопротивления"})
    CONFIG_FIELD(int32, absForce, 5, {.min = 0, .max = 8, .label = "ABS: сила дрожи"})
    CONFIG_FIELD(int32, absFrequency, 18, {.min = 1, .max = 60, .label = "ABS: частота, Гц"})
};

inline TriggerSettings gTriggerSettings;
