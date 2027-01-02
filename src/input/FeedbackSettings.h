#pragma once
#include "core/config/Section.h"

// Отдача руля и вибрация геймпада: группа feedback файла config/settings.json. Сила группы
// эффектов умножается на общую
struct FeedbackSettings : config::Section<FeedbackSettings, config::Scope::User> {
    CONFIG_FIELD(double, strength, 1.0, {.min = 0.0, .max = 1.0, .label = "Общая сила", .tooltip = "Сила всех эффектов отдачи руля и вибрации геймпада; 0 - выключены", .format = "%.2f"})
    CONFIG_FIELD(double, wheel, 1.0, {.min = 0.0, .max = 1.0, .label = "Сопротивление руля", .tooltip = "Возврат руля к центру, сопротивление повороту и увод повреждённого руля. Только для руля", .format = "%.2f"})
    CONFIG_FIELD(double, slip, 1.0, {.min = 0.0, .max = 1.0, .label = "Занос", .tooltip = "Передние колёса скользят вбок", .format = "%.2f"})
    CONFIG_FIELD(double, road, 1.0, {.min = 0.0, .max = 1.0, .label = "Неровности дороги", .tooltip = "Бордюры, ямы, гравий и бездорожье, у руля ещё мелкие толчки на обычной дороге", .format = "%.2f"})
    CONFIG_FIELD(double, impacts, 1.0, {.min = 0.0, .max = 1.0, .label = "Удары", .tooltip = "Толчок при столкновении", .format = "%.2f"})

    float WheelGain() const { return static_cast<float>(strength * wheel); }
    float RoadGain() const { return static_cast<float>(strength * road); }
    float ImpactGain() const { return static_cast<float>(strength * impacts); }
};

extern FeedbackSettings& gFeedbackSettings;
