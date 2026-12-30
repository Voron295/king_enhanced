#pragma once
#include "core/config/Section.h"

// Вид из кабины: файл config/dev/cabview.json. Обзор меняют клавиши "камера ближе/дальше".
// Обзор - ключ EFFECTS/xpyramid в truck.ini: ширина пирамиды вида на единице
// расстояния у кадра 4:3, высота - 3/4 от неё
struct CabViewSettings : config::Section<CabViewSettings> {
    CONFIG_FIELD(double, zoomMin, 1.0, {.min = 0.1, .max = 10.0, .label = "Обзор: минимум", .tooltip = "Самый узкий обзор из кабины (xpyramid). В оригинале 1.2", .format = "%.2f", .sliderMax = 4.0})
    CONFIG_FIELD(double, zoomMax, 4.0, {.min = 0.1, .max = 10.0, .label = "Обзор: максимум", .tooltip = "Самый широкий обзор из кабины (xpyramid). В оригинале 2.0", .format = "%.2f", .sliderMax = 4.0})
    CONFIG_FIELD(double, zoomSpeed, 0.2, {.min = 0.01, .max = 5.0, .label = "Скорость, в секунду", .tooltip = "На сколько меняется xpyramid за секунду удержания клавиши. В оригинале 0.2", .format = "%.2f", .sliderMax = 1.0})
    // Свет мира в салоне при улучшенном освещении
    CONFIG_FIELD(float, ambientShare, 0.8f, {.min = 0.0, .max = 2.0, .label = "Салон: фоновый свет", .tooltip = "Доля фонового света мира, которая доходит до салона"})
    CONFIG_FIELD(float, sunShare, 0.4f, {.min = 0.0, .max = 2.0, .label = "Салон: солнце", .tooltip = "Доля света солнца или луны, рассеянная по салону. В тени её нет"})
    CONFIG_FIELD(float, lampShare, 0.3f, {.min = 0.0, .max = 2.0, .label = "Салон: фонари и фары", .tooltip = "Доля света фонарей и чужих фар в салоне"})
    CONFIG_FIELD(float, shadowHeight, 2.0f, {.min = 0.0, .max = 10.0, .label = "Салон: высота точки тени, м", .tooltip = "Над глазом водителя. Слишком низкая точка попадает в тень своего кузова"})
    CONFIG_FIELD(float, shadowTime, 0.5f, {.min = 0.0, .max = 10.0, .label = "Салон: переход в тень, с", .tooltip = "За это время салон проходит две трети пути к новой яркости; 0 - сразу, под деревьями на ходу салон мигает"})

    CONFIG_FIELD(float, hoodLift, 0.15f, {.min = 0.0, .max = 2.0, .label = "Капот: подъём над кузовом, м", .tooltip = "На сколько поднята поверхность капота для света и теней: капот в кабине не совпадает с капотом модели машины и без подъёма попадает в его тень"})

    void Sanitize() {
        if (zoomMax < zoomMin) {
            zoomMax = zoomMin;
        }
    }
};

inline CabViewSettings gCabViewSettings;
