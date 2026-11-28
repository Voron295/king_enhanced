#pragma once
#include "core/config/Section.h"

// Карьера: группа career файла config/settings.json
struct CareerSettings : config::Section<CareerSettings, config::Scope::User> {
    // Ролик о выданных лицензиях - только в первый раз за прохождение; выключено - при каждой выдаче
    CONFIG_FIELD(bool, licenceMovieOnce, true, {.label = "Ролик о лицензиях один раз", .tooltip = "Ролик, который идёт, когда за победу в соревновании выдают лицензии, показывается только в первый раз за прохождение. Выключено - как в оригинале: при каждой выдаче, с паузой на перезагрузку сцены после него"})
};

extern CareerSettings& gCareerSettings;
