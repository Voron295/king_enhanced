#pragma once
#include "core/config/Section.h"

// Дым из-под шин по проскальзыванию: файл config/dev/tyreSmoke.json
struct TyreSmokeSettings : config::Section<TyreSmokeSettings> {
    CONFIG_FIELD(float, minSlip, 2.0f, {.min = 0.1, .max = 20.0, .label = "Проскальзывание начала дыма, м/с", .tooltip = "Колесо с меньшим проскальзыванием не дымит", .format = "%.1f"})
    CONFIG_FIELD(float, fullSlip, 8.0f, {.min = 0.2, .max = 40.0, .label = "Проскальзывание полного дыма, м/с", .tooltip = "С этого проскальзывания колесо выпускает полное число клубов, у порога начала - малую долю", .format = "%.1f"})
    CONFIG_FIELD(float, puffsPerSecond, 20.0f, {.min = 0.0, .max = 100.0, .label = "Клубов в секунду на колесо", .tooltip = "Клубов в секунду от одного колеса при полном дыме", .format = "%.1f"})
    CONFIG_FIELD(float, holdTime, 0.3f, {.min = 0.0, .max = 5.0, .label = "Проскальзывание до дыма, с", .tooltip = "Сколько колесо должно скользить, прежде чем пойдёт дым", .format = "%.2f"})
};

inline TyreSmokeSettings gTyreSmokeSettings;
