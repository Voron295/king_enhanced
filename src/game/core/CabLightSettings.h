#pragma once
#include "core/config/Section.h"

#include <array>

using BacklightTint = std::array<float, 3>;

// Тёплая лампа за прибором; больше 1 - серые шкалы светлее
inline constexpr BacklightTint kDefaultBacklightTint = {1.3f, 1.12f, 0.8f};

// Свет кабины глубокой ночью, доля дневного. Лампы и луна доходят до кабины слабее света дня
inline constexpr float kDefaultNightShare = 0.6f;

// Свет вида из кабины: файл config/dev/cab.json. Доли - от света кабины оригинала. Параметры
// подсветки приборов (backlight*) лежат в том же файле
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
    // Подсветка приборов при включённых фарах
    CONFIG_FIELD(float, backlight, 1.0f, {.min = 0.0, .max = 4.0, .label = "Подсветка приборов", .tooltip = "Сила подсветки циферблатов ночью; 1 - шкала и цифры в цвете своей текстуры, умноженном на оттенок", .format = "%.2f"})
    CONFIG_FIELD(float, backlightDayShare, 0.0f, {.min = 0.0, .max = 1.0, .label = "Подсветка на солнце", .tooltip = "Доля подсветки под ярким солнцем; в сумерки, в грозу и без солнца - полная", .format = "%.2f"})
    // Подсветка гаснет под солнцем: сила лампы солнца, с которой она начинает гаснуть и до которой гаснет
    // (ясным днём около 1, в пасмурную погоду 0.5, в грозу 0.1)
    CONFIG_FIELD(float, backlightSunDim, 0.35f, {.min = 0.0, .max = 2.0, .label = "Подсветка: солнце от", .tooltip = "Сила солнца, с которой подсветка приборов начинает гаснуть", .format = "%.2f"})
    CONFIG_FIELD(float, backlightSunFull, 0.85f, {.min = 0.0, .max = 2.0, .label = "Подсветка: солнце до", .tooltip = "Сила солнца, при которой подсветка приборов погашена до доли дня", .format = "%.2f"})
    // Сумерки: высота солнца по часу, до которой подсветка в полную силу при любом солнце
    CONFIG_FIELD(float, backlightDuskEnd, 0.35f, {.min = 0.0, .max = 1.0, .label = "Подсветка: конец сумерек", .tooltip = "Высота солнца, до которой подсветка в полную силу при любом солнце", .format = "%.2f"})
    // В непогоду солнце для подсветки приборов слабее ещё на эту долю: мир плоский и светлый
    CONFIG_FIELD(float, sunCloudDimming, 0.3f, {.min = 0.0, .max = 1.0, .label = "Солнце в непогоду", .tooltip = "На какую долю слабее солнце для подсветки приборов в непогоду", .format = "%.2f"})
    CONFIG_FIELD(BacklightTint, backlightTint, kDefaultBacklightTint, {.min = 0.0, .max = 4.0, .label = "Оттенок подсветки", .tooltip = "Множитель цвета текселя циферблата: тёплая лампа за прибором; больше 1 - серые шкалы светлее", .ui = config::Ui::Color})
    CONFIG_FIELD(float, backlightGlow, 0.04f, {.min = 0.0, .max = 2.0, .label = "Подсветка: свечение поля", .tooltip = "Ровное слабое свечение поля циферблата до оправы (в долях оттенка); 0 - светится только шкала", .format = "%.2f"})
    CONFIG_FIELD(float, backlightLamp, 2.2f, {.min = 0.0, .max = 4.0, .label = "Подсветка: усиление печати", .tooltip = "Во сколько раз светлее цвет печати циферблата (цифры, штрихи) при подсветке; форма и цвет печати сохраняются", .format = "%.2f"})
    CONFIG_FIELD(float, needleGlow, 0.25f, {.min = 0.0, .max = 4.0, .label = "Подсветка: свечение стрелок", .tooltip = "Во сколько раз цвет стрелки прибавляется к её цвету при подсветке; оттенок стрелки сохраняется (красная остаётся красной); 0 - стрелки не светятся", .format = "%.2f"})
};

inline CabLightSettings gCabLightSettings;
