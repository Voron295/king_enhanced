#pragma once
#include "core/config/Section.h"

// Свет кабины глубокой ночью, доля дневного. Лампы и луна доходят до кабины слабее света дня
inline constexpr float kDefaultNightShare = 0.6f;

// Свет вида из кабины: файл config/dev/cab.json. Доли - от света кабины оригинала
struct CabLightSettings : config::Section<CabLightSettings> {
    CONFIG_FIELD(float, dayShare, 0.8f, {.min = 0.0, .max = 1.0, .label = "Свет днём", .tooltip = "Доля собственного света кабины днём в ясную погоду", .format = "%.2f"})
    // Ночью собственный свет кабины - доля nightShare дневного. Свет мира - фоновый свет погоды
    // и половина солнца (яркость, 0..1): ночь ниже nightWorldLight, день выше dayWorldLight,
    // между ними доля растёт линейно
    CONFIG_FIELD(float, nightShare, kDefaultNightShare, {.min = 0.0, .max = 1.0, .label = "Свет ночью", .tooltip = "Доля собственного света кабины глубокой ночью от дневной; 1 - ночью как днём", .format = "%.2f"})
    CONFIG_FIELD(float, nightWorldLight, 0.21f, {.min = 0.0, .max = 2.0, .label = "Свет мира ночью", .tooltip = "Свет мира (фоновый свет погоды и половина солнца), при котором и ниже которого в кабине ночь", .format = "%.2f"})
    CONFIG_FIELD(float, dayWorldLight, 0.65f, {.min = 0.0, .max = 2.0, .label = "Свет мира днём", .tooltip = "Свет мира, при котором и выше которого в кабине день", .format = "%.2f"})
    // Непогода (0 - ясно, 1 - гроза) гасит собственный свет кабины на эту долю
    CONFIG_FIELD(float, stormDimming, 0.45f, {.min = 0.0, .max = 1.0, .label = "Затемнение в грозу", .tooltip = "На какую долю темнее кабина в грозу; в пасмурную погоду - пропорционально непогоде", .format = "%.2f"})
    CONFIG_FIELD(float, weatherTime, 1.0f, {.min = 0.0, .max = 10.0, .label = "Сглаживание погоды, с", .tooltip = "Постоянная времени, за которую кабина следует за непогодой", .format = "%.2f"})
    // В тени (мост, навес, дом между кабиной и солнцем) собственный свет кабины днём темнее на
    // эту долю. Тень ищут отрезки от глаза к солнцу по коллизии мира, только при тенях солнца
    CONFIG_FIELD(float, shadeDimming, 0.35f, {.min = 0.0, .max = 1.0, .label = "Затемнение в тени", .tooltip = "На какую долю темнее кабина днём, когда солнце закрыто; 0 - тень не ищется", .format = "%.2f"})
    CONFIG_FIELD(float, shadeReach, 120.0f, {.min = 1.0, .max = 1000.0, .label = "Дальность тени, м", .tooltip = "Длина отрезков к солнцу: что дальше, кабину не затеняет", .format = "%.0f"})
    CONFIG_FIELD(float, shadeTime, 0.3f, {.min = 0.0, .max = 10.0, .label = "Сглаживание тени, с", .tooltip = "Постоянная времени входа в тень и выхода из неё", .format = "%.2f"})
};

inline CabLightSettings gCabLightSettings;
