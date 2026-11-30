#pragma once
#include "core/config/Section.h"
#include "graphics/frame/BeamShape.h"

#include <array>

using LightColor = std::array<float, 3>;

// Луч фары (ближний или дальний свет), как его настраивает пользователь. Углы -
// в градусах от оси луча
struct BeamSettings : config::Section<BeamSettings> {
    // Сила в середине луча: поверхность, обращённая к фаре, на d м по оси
    // получает яркость / (1 + (d / falloff)^2); 1 - полная освещённость
    CONFIG_FIELD(float, brightness, {}, {.min = 0.0, .max = 1000000.0, .label = "Яркость", .tooltip = "Сила в середине луча. Поверхность, обращённая к фаре, на d м по оси получает яркость / (1 + (d / спад)^2) (1 - полная освещённость, больше - насыщение); ровная дорога, на которую луч падает почти по касательной, - в несколько раз меньше", .ui = config::Ui::Log, .format = "%.0f", .sliderMin = 10.0, .sliderMax = 100000.0})
    CONFIG_FIELD(LightColor, color, {}, {.min = 0.0, .max = 10.0, .label = "Цвет", .tooltip = "Цвет света в линейном пространстве; яркость задаётся отдельно", .ui = config::Ui::Color})
    // Дальше луч не светит, к ней свет плавно гаснет; середина луча смотрит на
    // дорогу на aim или, без aim, на kBeamAimShare дальности
    CONFIG_FIELD(float, range, {}, {.min = 5.0, .max = 1000.0, .label = "Дальность, м", .tooltip = "Дальше луч не светит, к этому расстоянию свет плавно гаснет. Середина луча смотрит на дорогу на расстоянии прицела, а при прицеле 0 - примерно на 3/8 дальности", .format = "%.0f", .sliderMin = 10.0, .sliderMax = 400.0})
    // Полуугол влево и вправо, края гаснут плавно
    CONFIG_FIELD(float, width, {}, {.min = 1.0, .max = 80.0, .label = "Ширина, градусы", .tooltip = "Полуугол луча влево и вправо от оси. В полную силу луч светит в трети этого угла, к краю плавно гаснет", .format = "%.1f"})
    // Вниз луч расходится до этого угла, вверх - до половины его
    CONFIG_FIELD(float, height, {}, {.min = 1.0, .max = 60.0, .label = "Высота, градусы", .tooltip = "Расхождение луча от оси: вниз - до этого угла (больше - пятно на дороге начинается ближе к машине), вверх - до половины. У ближнего со срезом верх задаёт срез", .format = "%.1f"})
    // Наклон оси вниз от направления фары в техданных
    CONFIG_FIELD(float, tilt, {}, {.min = -10.0, .max = 20.0, .label = "Наклон вниз, градусы", .tooltip = "Наклон всего луча вниз от направления фары: луч и пятно на дороге наклоняются вместе", .format = "%.2f", .sliderMin = -5.0, .sliderMax = 10.0})
    // Прицел горячей полосы, м (угол ниже оси, под которым с высоты фары виден прицел); 0 - kBeamAimShare дальности
    CONFIG_FIELD(float, aim, 0.0f, {.min = 0.0, .max = 1000.0, .label = "Прицел, м", .tooltip = "Самая яркая полоса луча лежит ниже оси на угол, под которым с высоты фары (0.9 м) виден этот прицел; ось наклонена вниз, поэтому на дорогу полоса ложится ближе прицела; 0 - прицел 3/8 дальности", .ui = config::Ui::Log, .format = "%.1f", .sliderMin = 0.0, .sliderMax = 300.0})
    // Расстояние, на котором сила вдвое меньше, чем у фары: чем оно больше, тем ровнее луч
    // вдоль дороги
    CONFIG_FIELD(float, falloff, 1.0f, {.min = 0.1, .max = 1000.0, .label = "Спад, м", .tooltip = "Расстояние от фары, на котором свет вдвое слабее (в самом луче сила падает как 1 / (1 + (d / спад)^2)); больше - ровнее вдоль дороги, при том же спаде яркость нужна ниже", .ui = config::Ui::Log, .format = "%.1f", .sliderMin = 0.5, .sliderMax = 200.0})
    // Горячая полоса: самая яркая часть луча вокруг прицела, остальной луч слабее в hotStrength раз
    CONFIG_FIELD(float, hotWidth, 1.5f, {.min = 0.1, .max = 20.0, .label = "Ширина яркой полосы, градусы", .tooltip = "Полуугол яркой полосы луча по вертикали вокруг места, где луч ложится на дорогу", .format = "%.1f"})
    CONFIG_FIELD(float, hotStrength, 20.0f, {.min = 1.0, .max = 1000.0, .label = "Яркость полосы, раз", .tooltip = "Во сколько раз яркая полоса сильнее остального луча; 1 - луч ровный, меньше - светлее вокруг пятна", .ui = config::Ui::Log, .format = "%.1f", .sliderMin = 1.0, .sliderMax = 100.0})
    // Ближе этого расстояния от точки фары вдоль оси луч не светит, за ним
    // набирает силу на коротком участке kBeamStartFadeScale
    CONFIG_FIELD(float, start, {}, {.min = 0.0, .max = 500.0, .label = "Начало света, м", .tooltip = "Расстояние от точки фары вдоль оси луча, ближе которого свет не действует; за ним луч плавно набирает силу на коротком участке (около 1 м при 2 м, 2 м при 8 м). 0 - светит от самой фары; пока нет теней, ближняя часть луча выжигает свой капот и бампер", .format = "%.1f", .sliderMax = 30.0})
};

struct LowBeamSettings : config::Section<LowBeamSettings, config::Scope::Dev, BeamSettings> {
    // Срез верха: граница на cutHeight над осью (минус - под осью)
    CONFIG_FIELD(bool, cutTop, {}, {.label = "Срез верха", .tooltip = "Резкая верхняя граница ближнего света: не слепит встречных. Выключено - верх луча мягкий, как у дальнего"})
    CONFIG_FIELD(float, cutHeight, {}, {.min = -10.0, .max = 10.0, .label = "Высота среза, градусы", .tooltip = "Угол верхней границы над осью луча; минус - под осью", .format = "%.2f", .sliderMin = -5.0, .sliderMax = 5.0})
    // Справа от оси срез поднят ступенькой: обочина и знаки
    CONFIG_FIELD(bool, rightStep, {}, {.label = "Ступенька справа", .tooltip = "Справа от оси срез поднят на 1.5 градуса: свет на обочину и знаки, встречных слева не слепит"})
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

// Доля дальности, на которой середина луча падает на ровную дорогу
inline constexpr float kBeamAimShare = 0.375f;
// Высота фары над дорогой, по которой середина луча наводится на дорогу, м
inline constexpr float kBeamAimHeight = 0.9f;
// Начало света по умолчанию: без теней ближняя часть луча выжигает свой капот и бампер
inline constexpr float kBeamDefaultStart = 0.5f;
// Участок нарастания за началом света s: sqrt(s * kBeamStartFadeScale) м.
// Значение повторено в DeferredLighting.slang
inline constexpr float kBeamStartFadeScale = 0.5f;
// Затухание луча 1 / (a0 + a2 d^2): a0 ограничивает силу у самой фары
inline constexpr float kBeamAttenuation0 = 1.0f;
inline constexpr float kBeamAttenuation2 = 1.0f;

// Параметры огней машин отложенного освещения (render.headlightCones): файл
// config/dev/headlights.json; пишет отладочная панель
struct HeadlightSettings : config::Section<HeadlightSettings> {
    CONFIG_FIELD(LowBeamSettings, lowBeam, DefaultLowBeam(), {.label = "Ближний свет"})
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

    static LowBeamSettings DefaultLowBeam();
    static BeamSettings DefaultHighBeam();
    static TailLightSettings DefaultStop();
    static TailLightSettings DefaultReverse();

    void Sanitize();
    BeamShape Shape(bool high) const;
};

extern HeadlightSettings gHeadlightSettings;
