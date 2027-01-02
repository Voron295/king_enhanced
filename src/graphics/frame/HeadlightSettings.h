#pragma once
#include "core/config/Section.h"
#include "graphics/frame/BeamShape.h"

#include <array>

using LightColor = std::array<float, 3>;

// Луч фары (ближний или дальний свет): конус с рисунком пятна из LightPatterns
struct BeamSettings : config::Section<BeamSettings> {
    // Свет в самом ярком месте рисунка у фары; 1 - свет, при котором белое становится белым
    CONFIG_FIELD(float, brightness, {}, {.min = 0.0, .max = 1000000.0, .label = "Яркость", .tooltip = "Освещённость поверхности у фары в самом ярком месте рисунка, 1 - как от полуденного солнца", .ui = config::Ui::Log, .format = "%.1f", .sliderMin = 0.1, .sliderMax = 1000.0})
    CONFIG_FIELD(LightColor, color, {}, {.min = 0.0, .max = 10.0, .label = "Цвет", .tooltip = "Цвет света в линейном пространстве; яркость задаётся отдельно", .ui = config::Ui::Color})
    CONFIG_FIELD(float, range, {}, {.min = 5.0, .max = 1000.0, .label = "Дальность, м", .tooltip = "Дальше луч не светит, к этому расстоянию свет плавно гаснет", .format = "%.0f", .sliderMin = 10.0, .sliderMax = 400.0})
    CONFIG_FIELD(float, falloff, {}, {.min = 0.1, .max = 1000.0, .label = "Начало спада, м", .tooltip = "На этом расстоянии свет слабеет вдвое, дальше - обратно квадрату расстояния. Больше - ровнее свет между бампером и далью", .format = "%.1f", .sliderMin = 1.0, .sliderMax = 50.0})
    CONFIG_FIELD(bool, pattern, true, {.label = "Рисунок пятна", .tooltip = "Выключено - ровный конус с мягким краем, без картинки"})
    // Половина угла конуса, в который вписан рисунок пятна
    CONFIG_FIELD(float, angle, {}, {.min = 5.0, .max = 75.0, .label = "Угол конуса, градусы", .tooltip = "От оси до края рисунка пятна. Рисунок растягивается вместе с конусом: больше угол - шире и выше всё пятно", .format = "%.1f"})
    // Наклон оси вниз от направления фары в техданных
    CONFIG_FIELD(float, tilt, {}, {.min = -45.0, .max = 45.0, .label = "Наклон вниз, градусы", .tooltip = "Наклон всего луча вниз от направления фары: луч и пятно на дороге наклоняются вместе", .format = "%.2f"})
    // Ближе этого расстояния от точки фары вдоль оси луч не светит, за ним
    // набирает силу на коротком участке kBeamStartFadeScale
    CONFIG_FIELD(float, start, {}, {.min = 0.0, .max = 500.0, .label = "Начало света, м", .tooltip = "Расстояние от точки фары вдоль оси луча, ближе которого свет не действует; за ним луч плавно набирает силу на коротком участке (около 1 м при 2 м, 2 м при 8 м). 0 - светит от самой фары; пока нет теней, ближняя часть луча выжигает свой капот и бампер", .format = "%.1f", .sliderMax = 30.0})
    // Плоскость привязана к машине: на подъёме дорога впереди остаётся освещённой
    CONFIG_FIELD(bool, cut, true, {.label = "Срезать свет сверху", .tooltip = "Плоскость над фарой вдоль пола машины: выше неё луч не светит"})
    CONFIG_FIELD(float, cutHeight, {}, {.min = -5.0, .max = 100.0, .label = "Высота среза, м", .tooltip = "Высота плоскости среза над точкой фары", .format = "%.2f", .sliderMin = -1.0, .sliderMax = 10.0})
    CONFIG_FIELD(float, cutFade, {}, {.min = 0.01, .max = 100.0, .label = "Мягкость среза, м", .tooltip = "Под плоскостью среза свет плавно гаснет на этом участке высоты", .format = "%.2f", .sliderMax = 10.0})
};

// Стоп-сигнал или задний ход: широкий конус назад от фонаря
struct TailLightSettings : config::Section<TailLightSettings> {
    CONFIG_FIELD(float, brightness, {}, {.min = 0.0, .max = 100.0, .label = "Яркость", .tooltip = "Сила фонаря: у самого фонаря освещённость равна яркости, вдвое меньше - на четверти дальности", .ui = config::Ui::Log, .format = "%.2f", .sliderMin = 0.01, .sliderMax = 20.0})
    CONFIG_FIELD(LightColor, color, {}, {.min = 0.0, .max = 10.0, .label = "Цвет", .tooltip = "Цвет света в линейном пространстве; яркость задаётся отдельно", .ui = config::Ui::Color})
    CONFIG_FIELD(float, range, {}, {.min = 0.5, .max = 100.0, .label = "Дальность, м", .tooltip = "Дальше фонарь не светит, к этому расстоянию свет плавно гаснет. Светит широким конусом назад", .format = "%.1f", .sliderMin = 1.0, .sliderMax = 30.0})
};

// Сдвиг точки, из которой выходит свет, от точки огня в техданных в осях машины,
// м. along - от машины: у фар вперёд, у задних фонарей назад; outward - от
// середины машины в сторону огня, у левого и правого огня зеркально
struct LightPointOffset : config::Section<LightPointOffset> {
    CONFIG_FIELD(float, along, {}, {.min = -2.0, .max = 2.0, .label = "От машины, м", .tooltip = "Сдвиг точки выхода света от машины по её оси: у фар вперёд, у задних фонарей назад; минус - к середине машины", .format = "%.2f", .sliderMin = -1.0, .sliderMax = 1.0})
    CONFIG_FIELD(float, up, {}, {.min = -2.0, .max = 2.0, .label = "Вверх, м", .tooltip = "Сдвиг точки выхода света вверх по оси машины; минус - вниз", .format = "%.2f", .sliderMin = -1.0, .sliderMax = 1.0})
    CONFIG_FIELD(float, outward, {}, {.min = -2.0, .max = 2.0, .label = "Наружу, м", .tooltip = "Сдвиг в сторону от середины машины: левый огонь - влево, правый - вправо (зеркально); минус - к середине", .format = "%.2f", .sliderMin = -1.0, .sliderMax = 1.0})
};

// Начало света по умолчанию: без теней ближняя часть луча выжигает свой капот и бампер
inline constexpr float kBeamDefaultStart = 0.5f;
// Участок нарастания за началом света s: sqrt(s * kBeamStartFadeScale) м.
// Значение повторено в DeferredLighting.slang
inline constexpr float kBeamStartFadeScale = 0.5f;

// Параметры огней машин отложенного освещения (render.headlightCones): файл
// config/dev/headlights.json; пишет отладочная панель
struct HeadlightSettings : config::Section<HeadlightSettings> {
    CONFIG_FIELD(BeamSettings, lowBeam, DefaultLowBeam(), {.label = "Ближний свет"})
    CONFIG_FIELD(BeamSettings, highBeam, DefaultHighBeam(), {.label = "Дальний свет"})
    CONFIG_FIELD(TailLightSettings, stop, DefaultStop(), {.label = "Стоп-сигналы"})
    CONFIG_FIELD(TailLightSettings, reverse, DefaultReverse(), {.label = "Задний ход"})
    // Точки выхода света: фары ближнего и дальнего, стоп-сигналы и задний ход
    CONFIG_FIELD(LightPointOffset, headlightPoint, {}, {.label = "Точка фары"})
    CONFIG_FIELD(LightPointOffset, tailLightPoint, {}, {.label = "Точка задних фонарей"})
    // Множитель силы всех огней машин
    CONFIG_FIELD(float, gain, 1.0f, {.min = 0.0, .max = 10.0, .label = "Множитель яркости", .tooltip = "Множитель всех огней машин", .format = "%.2f"})
    // Огни машин дальше этого расстояния от камеры не подаются, м
    CONFIG_FIELD(float, maxDistance, 300.0f, {.min = 10.0, .max = 2000.0, .label = "Дальность отбора машин, м", .tooltip = "Огни машин дальше этого расстояния от камеры не подаются", .format = "%.0f", .sliderMax = 1000.0})

    static BeamSettings DefaultLowBeam();
    static BeamSettings DefaultHighBeam();
    static TailLightSettings DefaultStop();
    static TailLightSettings DefaultReverse();

    void Sanitize();
    BeamShape Shape(bool high) const;
};

extern HeadlightSettings gHeadlightSettings;
