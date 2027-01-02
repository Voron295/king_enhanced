#pragma once
#include "core/config/Section.h"

// Преломление сцены каплями на стекле кабины: файл config/dev/glassdrops.json
struct GlassDropSettings : config::Section<GlassDropSettings> {
    CONFIG_FIELD(float, shift, 0.1f, {.min = 0.0, .max = 0.2, .label = "Сдвиг", .tooltip = "Насколько капля сдвигает картинку за стеклом у своего края, в долях высоты кадра", .format = "%.3f"})
    CONFIG_FIELD(float, blur, 0.0025f, {.min = 0.0, .max = 0.02, .label = "Размытие", .tooltip = "Радиус размытия картинки в капле, в долях высоты кадра", .format = "%.4f"})
    CONFIG_FIELD(float, shade, 0.1f, {.min = 0.0, .max = 1.0, .label = "Тёмный край", .tooltip = "Затемнение края капли, 0 - без затемнения", .format = "%.2f"})
};

inline GlassDropSettings gGlassDropSettings;
