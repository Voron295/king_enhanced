#pragma once
#include "core/config/Section.h"

// Комья грязи из-под буксующих колёс: файл config/dev/clods.json
struct ClodSettings : config::Section<ClodSettings> {
    CONFIG_FIELD(float, maxPerSecond, 32.0f, {.min = 1.0, .max = 240.0, .label = "Струй в секунду на колесо", .tooltip = "Не больше стольких струй комьев в секунду игрового времени от одного колеса: каждая живёт до 0.6 с и занимает узел пула из 500 задач", .format = "%.0f"})
};

inline ClodSettings gClodSettings;
