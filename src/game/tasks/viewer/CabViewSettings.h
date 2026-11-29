#pragma once
#include "core/config/Section.h"

// Обзор из кабины клавишами "камера ближе/дальше": файл config/dev/cabview.json.
// Обзор - ключ EFFECTS/xpyramid в truck.ini: ширина пирамиды вида на единице
// расстояния у кадра 4:3, высота - 3/4 от неё
struct CabViewSettings : config::Section<CabViewSettings> {
    CONFIG_FIELD(double, zoomMin, 1.0, {.min = 0.1, .max = 10.0, .label = "Обзор: минимум", .tooltip = "Самый узкий обзор из кабины (xpyramid). В оригинале 1.2", .format = "%.2f", .sliderMax = 4.0})
    CONFIG_FIELD(double, zoomMax, 4.0, {.min = 0.1, .max = 10.0, .label = "Обзор: максимум", .tooltip = "Самый широкий обзор из кабины (xpyramid). В оригинале 2.0", .format = "%.2f", .sliderMax = 4.0})
    CONFIG_FIELD(double, zoomSpeed, 0.2, {.min = 0.01, .max = 5.0, .label = "Скорость, в секунду", .tooltip = "На сколько меняется xpyramid за секунду удержания клавиши. В оригинале 0.2", .format = "%.2f", .sliderMax = 1.0})

    void Sanitize() {
        if (zoomMax < zoomMin) {
            zoomMax = zoomMin;
        }
    }
};

inline CabViewSettings gCabViewSettings;
