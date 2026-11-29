#pragma once
#include "core/config/Section.h"

// Звук: группа audio файла config/settings.json
struct AudioSettings : config::Section<AudioSettings, config::Scope::User> {
    // Звук сбоку слышен и дальним ухом; выключено - панорама оригинала
    CONFIG_FIELD(bool, softPan, true, {.label = "Мягкая панорама", .tooltip = "Звук сбоку слышен обоими ушами, дальним - тише (на 10 дБ, когда звук ровно сбоку), и плавно переходит из стороны в сторону. Выключено - как в оригинале: всё, что дальше 45 градусов от направления взгляда, звучит только в одном ухе"})
};

extern AudioSettings& gAudioSettings;
