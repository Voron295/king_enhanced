#pragma once
#include "core/config/Section.h"

// Пыль из-под колёс на грунте: файл config/dev/dust.json
struct DustSettings : config::Section<DustSettings> {
    CONFIG_FIELD(float, fullShake, 0.4f, {.min = 0.01, .max = 2.0, .label = "Тряска полной пыли", .tooltip = "Тряска колеса на грунте, при которой пыль идёт в полную силу (тяжёлая машина быстрее 15 м/с)", .format = "%.2f"})
    CONFIG_FIELD(float, ratePerWheel, 12.0f, {.min = 0.0, .max = 100.0, .label = "Клубов в секунду", .tooltip = "Клубов в секунду от одного колеса при полной тряске", .format = "%.1f"})
    CONFIG_FIELD(float, lifetime, 1.2f, {.min = 0.05, .max = 10.0, .label = "Время жизни, с", .tooltip = "Время жизни клуба", .format = "%.2f"})
    CONFIG_FIELD(float, startHeight, 1.0f, {.min = 0.05, .max = 20.0, .label = "Высота при рождении, м", .tooltip = "Высота клуба при рождении; ширина вдвое больше", .format = "%.2f"})
    CONFIG_FIELD(float, endHeight, 3.2f, {.min = 0.05, .max = 40.0, .label = "Высота в конце, м", .tooltip = "Высота клуба в конце жизни; ширина вдвое больше", .format = "%.2f"})
    CONFIG_FIELD(float, sizeSpread, 0.5f, {.min = 0.0, .max = 4.0, .label = "Разброс размера", .tooltip = "Случайная прибавка к размеру клуба, доля сверху", .format = "%.2f"})
    CONFIG_FIELD(float, minSizeScale, 0.6f, {.min = 0.0, .max = 1.0, .label = "Размер при слабой тряске", .tooltip = "Доля размера клуба при самой слабой тряске", .format = "%.2f"})
    CONFIG_FIELD(float, driftSpeed, 0.7f, {.min = 0.0, .max = 10.0, .label = "Снос, м/с", .tooltip = "Скорость сноса клуба вбок от колеса", .format = "%.2f"})
    CONFIG_FIELD(float, swirlRadius, 0.3f, {.min = 0.0, .max = 5.0, .label = "Радиус вращения, м", .tooltip = "Радиус вращения клуба вокруг оси сноса", .format = "%.2f"})
};

inline DustSettings gDustSettings;
