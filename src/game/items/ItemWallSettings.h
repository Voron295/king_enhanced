#pragma once
#include "core/config/Section.h"

// Перевёрнутая машина и тела у стены: файл config/dev/itemwall.json
struct ItemWallSettings : config::Section<ItemWallSettings> {
    CONFIG_FIELD(float, overturnedUpZ, 0.3f, {.min = 0.0, .max = 1.0, .label = "Ось up перевёрнутой", .tooltip = "Ось up кузова ниже этого значения - машина на боку или на крыше", .format = "%.2f"})
    CONFIG_FIELD(float, overturnedFriction, 0.4f, {.min = 0.0, .max = 4.0, .label = "Трение перевёрнутой", .tooltip = "Доля нормального импульса, которую гладкий удар о стену снимает со скорости вдоль стены у перевёрнутой машины", .format = "%.2f"})
    CONFIG_FIELD(float, groundNormalZ, 0.7f, {.min = 0.0, .max = 1.0, .label = "Нормаль земли, z", .tooltip = "Контакт с нормалью выше этого значения - земля, а не стена", .format = "%.2f"})
    CONFIG_FIELD(float, keptPoseMaxShift, 0.5f, {.min = 0.0, .max = 5.0, .label = "Сдвиг позы у стены, м", .tooltip = "Насколько поза последнего под-шага у стены может уйти от начала шага, чтобы тело не откатывалось на прошлый кадр", .format = "%.2f"})
};

inline ItemWallSettings gItemWallSettings;
