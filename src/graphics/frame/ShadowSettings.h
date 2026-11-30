#pragma once
#include "core/config/Section.h"
#include "graphics/frame/ShadowUserSettings.h"
#include "graphics/rhi/Programs.h"

#include <array>

// Фильтр края тени: число - код в константах прохода света. Сетки - выборки с
// разносом pcfRadius; Pcf - треугольное ядро N x N текселей на билинейных
// сравнениях (4, 9, 16 выборок); Disk - спираль выборок радиуса pcfRadius,
// повёрнутая по шуму пикселя
enum class ShadowFilter : uint8 {
    Single,
    Grid4,
    Grid9,
    Pcf3,
    Pcf5,
    Pcf7,
    Disk,
    Count,
};

// Пределы полей теней: общие для набора качества и общих полей
struct ShadowLimits {
    static constexpr uint32 kMaxCascades    = rhi::kShadowMaxCascades;
    static constexpr uint32 kMaxSplits      = kMaxCascades - 1;
    static constexpr uint32 kMinDiskSamples = 4;
    static constexpr uint32 kMaxDiskSamples = 32;
    // Пределы Sanitize, общие с ползунками панели
    static constexpr int32 kMaxDepthBias        = 100000;
    static constexpr float kMaxSlopeBias        = 16.0f;
    static constexpr float kMaxNormalBias       = 8.0f;
    static constexpr float kMinPcfRadius        = 0.25f;
    static constexpr float kMaxPcfRadius        = 4.0f;
    static constexpr float kMaxFadeTime         = 5.0f;
    static constexpr float kMinCascadeDistance  = 20.0f;
    static constexpr float kMaxCascadeDistance  = 5000.0f;
    static constexpr float kMinSplitGap         = 1.0f;
    static constexpr float kMaxSplit            = 5000.0f;
    static constexpr float kMaxCascadeFadeTime  = 10.0f;
    static constexpr float kMaxCascadeAngleStep = 5.0f;
    static constexpr float kMinHorizonFade      = -10.0f;
    static constexpr float kMaxHorizonFadeLow   = 45.0f;
    static constexpr float kMaxHorizonFadeHigh  = 60.0f;
    static constexpr const char* kFilterNames[] = {"single", "grid4", "grid9", "pcf3", "pcf5", "pcf7", "disk"};
    using CascadeSplits                         = std::array<float, kMaxSplits>;
};

// Значения теней, которые задаёт уровень качества игрока
struct ShadowPreset : ShadowLimits, config::Section<ShadowPreset> {
    // Тени лучей фар чужих машин и прожекторов
    CONFIG_FIELD(bool, remoteShadows, true, {.label = "Тени чужих фар и прожекторов", .tooltip = "Лучи фар чужих машин и прожекторы ламп - по вкладу в кадр"})
    // Сетка атласа - 4 x 4 ячейки
    CONFIG_FIELD(uint32, atlasSize, 4096, {.min = 1, .max = 16384, .label = "Атлас", .tooltip = "Сторона атласа фар и прожекторов: 2048 или 4096"})
    // Предел теневых источников кадра
    CONFIG_FIELD(uint32, spotShadows, 6, {.min = 0, .max = 8, .label = "Теневых источников", .tooltip = "Предел теневых источников: фары игрока - первые две, остальные места - по вкладу; источник держит место не меньше 0.5 с и пока его вклад не ниже 0.8 вклада лучшего претендента"})
    // Фильтр края; разнос сетки или радиус диска в текселях
    CONFIG_FIELD(ShadowFilter, filter, ShadowFilter::Pcf5, {.label = "Фильтр фар", .tooltip = "single - одно сравнение, grid - сетка выборок, pcf - треугольное ядро, disk - диск с поворотом по шуму пикселя", .names = kFilterNames})
    CONFIG_FIELD(float, pcfRadius, 1.0f, {.min = kMinPcfRadius, .max = kMaxPcfRadius, .label = "Разнос/радиус фар", .tooltip = "Разнос выборок сетки или радиус диска, текселей; у PCF ширину задаёт размер ядра", .format = "%.2f"})
    // Каскады направленного источника (солнце или луна): число (0 - без теней
    // солнца и луны) и сторона слоя
    CONFIG_FIELD(uint32, cascadeCount, 3, {.min = 0, .max = kMaxCascades, .label = "Каскадов", .tooltip = "Число каскадов, 0 - без теней солнца и луны"})
    CONFIG_FIELD(uint32, cascadeSize, 2048, {.min = 1, .max = 16384, .label = "Слой каскада", .tooltip = "Сторона слоя: 1024, 2048 или 4096"})
    // Дальность теней от камеры, м; с cascadeFogLimit - не дальше конца тумана и
    // дальней плоскости главного вида
    CONFIG_FIELD(float, cascadeDistance, 500.0f, {.min = kMinCascadeDistance, .max = kMaxCascadeDistance, .label = "Дальность, м", .tooltip = "Дальняя граница последнего каскада: по глубине вида или радиус сферы вокруг центра", .ui = config::Ui::Log, .format = "%.0f"})
    // Разбиение по дальности: доля логарифмического (остальное - равномерное).
    // Ручные границы: первые cascadeSplitCount дальних границ каскадов по
    // возрастанию, м; остальные границы кроме последней делят оставшуюся дальность
    // по cascadeLambda
    CONFIG_FIELD(float, cascadeLambda, 0.8f, {.min = 0.0, .max = 1.0, .label = "Доля логарифма", .tooltip = "Границы - смесь логарифмического (1) и равномерного (0) разбиения: больше - ближний каскад короче и чётче", .format = "%.2f"})
    CONFIG_FIELD(bool, cascadeManualSplits, {}, {.label = "Ручные границы", .tooltip = "Первые дальние границы каскадов задаются вручную (cascadeSplits); остальные кроме последней делят дальность за последней ручной по доле логарифма"})
    CONFIG_FIELD(uint32, cascadeSplitCount, kMaxSplits, {.max = kMaxSplits, .label = "Ручных границ", .tooltip = "Сколько первых границ каскадов ручные"})
    CONFIG_FIELD(CascadeSplits, cascadeSplits, (CascadeSplits {25.0f, 80.0f, 200.0f}), {.min = 0.0, .max = kMaxSplit, .label = "Границы каскадов, м", .tooltip = "Дальние границы первых каскадов, по возрастанию"})
    // Доля каскада у дальней границы, где он смешивается со следующим (последний -
    // гаснет к отсутствию тени)
    CONFIG_FIELD(float, cascadeBlend, 0.1f, {.min = 0.0, .max = 0.5, .label = "Смешивание на стыках", .tooltip = "Доля каскада у дальней границы (по расстоянию до центра или глубине вида), где он плавно переходит в следующий; последний - гаснет", .format = "%.2f"})
    // Отбрасывающие дальше от объёма каскада к источнику не рисуются, м
    CONFIG_FIELD(float, cascadeCasterReach, 300.0f, {.min = 10.0, .max = 5000.0, .label = "Досягаемость отбрасывающих, м", .tooltip = "Отбрасывающие дальше от рамки каскада в сторону источника не рисуются: длинные тени высоких зданий при низком солнце", .ui = config::Ui::Log, .format = "%.0f"})
    CONFIG_FIELD(ShadowFilter, cascadeFilter, ShadowFilter::Pcf5, {.label = "Фильтр солнца", .tooltip = "single - одно сравнение, grid - сетка выборок, pcf - треугольное ядро, disk - диск с поворотом по шуму пикселя", .names = kFilterNames})
    CONFIG_FIELD(float, cascadePcfRadius, 1.0f, {.min = kMinPcfRadius, .max = kMaxPcfRadius, .label = "Разнос/радиус солнца", .tooltip = "Разнос выборок сетки или радиус диска, текселей; у PCF ширину задаёт размер ядра", .format = "%.2f"})
    // Луна - мягче
    CONFIG_FIELD(ShadowFilter, moonFilter, ShadowFilter::Pcf7, {.label = "Фильтр луны", .tooltip = "single - одно сравнение, grid - сетка выборок, pcf - треугольное ядро, disk - диск с поворотом по шуму пикселя", .names = kFilterNames})
    CONFIG_FIELD(float, moonPcfRadius, 2.0f, {.min = kMinPcfRadius, .max = kMaxPcfRadius, .label = "Разнос/радиус луны", .tooltip = "Разнос выборок сетки или радиус диска, текселей; у PCF ширину задаёт размер ядра", .format = "%.2f"})
    // Выборок фильтра Disk
    CONFIG_FIELD(uint32, diskSamples, 16, {.min = kMinDiskSamples, .max = kMaxDiskSamples, .label = "Выборок диска", .tooltip = "Выборок фильтра \"Диск\" у фар, солнца и луны: больше - мельче зерно, цена растёт линейно; 16 - как PCF 7x7"})
    // Ближний каскад - каждый кадр, дальние - по очереди
    CONFIG_FIELD(bool, cascadeStagger, true, {.label = "Дальние каскады по очереди", .tooltip = "Ближний каскад - каждый кадр, второй - через кадр, третий и четвёртый - по очереди; сдвинутый или изменённый - сразу. Выкл - все каждый кадр"})

    void Sanitize();
};

// Параметры теней отложенного освещения: файл config/dev/shadows.json; на лету - раздел
// "Тени" отладочной панели. Включение и уровень качества - выбор игрока (ShadowUserSettings)
struct ShadowSettings : ShadowLimits, config::Section<ShadowSettings> {
    // Пятна-тени оригинала (под машинами и TrashBox, под деревьями) в отложенном
    // освещении: Auto - при тени солнца от каскадов пятна деревьев гаснут, пятна под
    // машинами бледнеют до blobVehicleAlpha; On - как в оригинале; Off - без пятен
    enum class BlobShadows : uint8 {
        Auto,
        On,
        Off,
    };

    using Quality = ShadowUserSettings::Quality;

    // Центр каскадов: Player - сферы вокруг машины игрока (без неё или при камере
    // дальше cascadePlayerRange - вокруг камеры), каскад выбирается по расстоянию до
    // центра; Camera - сферы вокруг срезов пирамиды главной камеры, выбор по глубине вида
    enum class CascadeCenter : uint8 {
        Player,
        Camera,
    };

    static constexpr const char* kBlobShadowsNames[]   = {"auto", "on", "off"};
    static constexpr const char* kCascadeCenterNames[] = {"player", "camera"};

    // Наборы уровней качества; действует набор уровня игрока gShadowUserSettings.quality
    CONFIG_FIELD(ShadowPreset, low, (ShadowPreset {.remoteShadows = false, .atlasSize = 2048, .spotShadows = 2, .filter = ShadowFilter::Pcf3, .cascadeCount = 2, .cascadeSize = 1024, .cascadeDistance = 200.0f, .cascadeLambda = 0.35f, .cascadeFilter = ShadowFilter::Pcf3, .moonFilter = ShadowFilter::Pcf5}), {.label = "Низкое", .tooltip = "Набор уровня low"})
    CONFIG_FIELD(ShadowPreset, medium, (ShadowPreset {.atlasSize = 2048, .spotShadows = 4, .cascadeDistance = 300.0f, .cascadeLambda = 0.35f}), {.label = "Среднее", .tooltip = "Набор уровня medium"})
    CONFIG_FIELD(ShadowPreset, high, (ShadowPreset {.cascadeLambda = 0.65f}), {.label = "Высокое", .tooltip = "Набор уровня high"})
    CONFIG_FIELD(ShadowPreset, ultra, (ShadowPreset {.spotShadows = 8, .filter = ShadowFilter::Pcf7, .cascadeCount = 4, .cascadeSize = 4096, .cascadeDistance = 800.0f, .cascadeFilter = ShadowFilter::Pcf7, .cascadeStagger = false}), {.label = "Ультра", .tooltip = "Набор уровня ultra"})
    // Тени лучей фар машины игрока
    CONFIG_FIELD(bool, playerHeadlights, true, {.label = "Тени фар игрока", .tooltip = "Карта глубины на каждую фару машины игрока"})
    // Смещение глубины карты: постоянное (шаги D32F) и по наклону грани
    CONFIG_FIELD(int32, depthBias, 16, {.min = 0, .max = kMaxDepthBias, .label = "Постоянное смещение", .tooltip = "Сдвиг глубины карты в шагах D32F", .ui = config::Ui::Log})
    CONFIG_FIELD(float, slopeBias, 2.0f, {.min = 0.0, .max = kMaxSlopeBias, .label = "Наклонное смещение", .tooltip = "Сдвиг глубины карты на наклон грани к источнику: против полос на наклонных к лучу гранях", .format = "%.2f"})
    // Сдвиг точки по нормали перед выборкой, в текселях карты на её расстоянии
    CONFIG_FIELD(float, normalBias, 1.5f, {.min = 0.0, .max = kMaxNormalBias, .label = "Сдвиг по нормали, текселей", .tooltip = "Точка сдвигается по нормали на долю текселя карты на своём расстоянии от фары: против угрей на дороге, слишком много - тень отрывается от основания предмета", .format = "%.2f"})
    // Ближняя плоскость карты луча фары за точкой выхода света, м
    CONFIG_FIELD(float, nearPlane, 0.15f, {.min = 0.02, .max = 2.0, .label = "Ближняя плоскость, м", .tooltip = "Начало карты за точкой выхода света; с тенью свет фары начинается здесь же", .ui = config::Ui::Log, .format = "%.2f"})
    // Ближняя плоскость карты прожектора, м: корпус прожектора в карту не попадает
    CONFIG_FIELD(float, spotNearPlane, 0.5f, {.min = 0.05, .max = 5.0, .label = "Ближняя плоскость прожектора, м", .tooltip = "Начало карты прожектора за лампой: корпус прожектора ближе не закрывает карту", .ui = config::Ui::Log, .format = "%.2f"})
    // Время включения и гашения тени, с
    CONFIG_FIELD(float, fadeTime, 0.3f, {.min = 0.0, .max = kMaxFadeTime, .label = "Включение тени, с", .tooltip = "Тень набирает и теряет силу за это время", .format = "%.2f"})

    CONFIG_FIELD(bool, cascadeFogLimit, true, {.label = "Не дальше тумана", .tooltip = "Дальность режется концом тумана и дальней плоскостью главного вида: за туманом тень не видна, а плотность текселей растёт"})
    CONFIG_FIELD(int32, cascadeDepthBias, 64, {.min = 0, .max = kMaxDepthBias, .label = "Постоянное смещение", .tooltip = "Сдвиг глубины каскада в шагах D32F", .ui = config::Ui::Log})
    CONFIG_FIELD(float, cascadeSlopeBias, 2.0f, {.min = 0.0, .max = kMaxSlopeBias, .label = "Наклонное смещение", .tooltip = "Сдвиг глубины на наклон грани к источнику", .format = "%.2f"})
    // Сдвиг точки по нормали, текселей каскада
    CONFIG_FIELD(float, cascadeNormalBias, 1.0f, {.min = 0.0, .max = kMaxNormalBias, .label = "Сдвиг по нормали, текселей", .tooltip = "Точка сдвигается по нормали на долю текселя своего каскада: против полос на склонах; слишком много - тень отрывается", .format = "%.2f"})
    CONFIG_FIELD(bool, moonShadows, true, {.label = "Тени луны", .tooltip = "Каскады от луны ночью"})
    // Сдвиг по нормали умножается на охват ядра в текселях (не меньше 1)
    CONFIG_FIELD(bool, kernelNormalBias, true, {.label = "Сдвиг по нормали растёт с ядром", .tooltip = "Сдвиг по нормали (фары и каскады) умножается на охват ядра в текселях, не меньше 1: PCF 5x5 - x2.5, 7x7 - x3.5. Против полос на склонах от крайних выборок широкого ядра; выкл - тень плотнее прилегает к основанию предмета"})
    // Ядро дальних каскадов уменьшается до размера ядра первого каскада в метрах:
    // край тени одинаковой ширины во всех каскадах. PCF - ядром меньшего размера,
    // сетки и диск - разносом выборок
    CONFIG_FIELD(bool, cascadeKernelMeters, {}, {.label = "Ядро дальних каскадов в метрах ближнего", .tooltip = "Ядро каскада уменьшается в отношение текселей первого и своего каскада: ширина размытого края в метрах почти одна во всех каскадах. PCF - ядром меньшего размера (7x7 -> 5x5 -> 3x3), сетки и диск - разносом выборок. Выкл - ядро одно в текселях, вдали край шире"})
    // Терраин отбрасывает тень в каскадах
    CONFIG_FIELD(bool, terrainShadows, true, {.label = "Терраин отбрасывает тень", .tooltip = "Сетка терраина в каскадах; выключить при угловатых или дышащих тенях холмов"})
    // Сила тени по яркости источника (в гамме, 0.3r + 0.59g + 0.11b): нет тени до
    // первого порога, полная - от второго
    CONFIG_FIELD(float, sunMinBrightness, 0.08f, {.min = 0.0, .max = 1.0, .label = "Яркость без тени", .tooltip = "Яркость источника в гамме, ниже которой тени нет: пасмурное солнце ~0.1", .format = "%.3f"})
    CONFIG_FIELD(float, sunFullBrightness, 0.2f, {.min = 0.0, .max = 2.0, .label = "Яркость полной тени", .tooltip = "Яркость источника, с которой тень полной силы", .format = "%.3f"})
    // Высота источника над горизонтом, град: тень гаснет от верхней границы к нижней
    CONFIG_FIELD(float, horizonFadeHigh, 6.0f, {.min = kMinHorizonFade, .max = kMaxHorizonFadeHigh, .label = "Гашение у горизонта: верх, гр", .tooltip = "Высота источника, ниже которой тень начинает гаснуть", .format = "%.1f"})
    CONFIG_FIELD(float, horizonFadeLow, 2.0f, {.min = kMinHorizonFade, .max = kMaxHorizonFadeLow, .label = "Гашение у горизонта: низ, гр", .tooltip = "Высота источника, на которой тени уже нет", .format = "%.1f"})
    // Шаг квантования направления каскадов, град
    CONFIG_FIELD(float, cascadeAngleStep, 0.0f, {.min = 0.0, .max = kMaxCascadeAngleStep, .label = "Шаг направления, гр", .tooltip = "Направление каскадов квантуется по азимуту и высоте: тени не ползут и не мерцают при непрерывном ходе солнца; на шаге направления все каскады перерисовываются в одном кадре", .format = "%.2f"})
    // Время смены источника (солнце/луна): старая тень гаснет, новая набирает силу, с
    CONFIG_FIELD(float, cascadeFadeTime, 1.0f, {.min = 0.0, .max = kMaxCascadeFadeTime, .label = "Смена солнце/луна, с", .tooltip = "Тень прежнего источника гаснет, новая набирает силу за это время", .format = "%.2f"})
    CONFIG_FIELD(CascadeCenter, cascadeCenter, CascadeCenter::Player, {.label = "Центр каскадов", .tooltip = "player - сферы вокруг машины игрока, camera - срезы пирамиды главной камеры", .names = kCascadeCenterNames})
    // Камера дальше от машины игрока, м - центр каскадов на камере
    CONFIG_FIELD(float, cascadePlayerRange, 60.0f, {.min = 5.0, .max = 1000.0, .label = "Камера от машины не дальше, м", .tooltip = "Камера дальше от машины игрока (свободная камера, телевизионные виды повтора) - центр каскадов переходит на камеру за 0.3 с", .ui = config::Ui::Log, .format = "%.0f"})

    // Карты рисуются без отсечения граней: тень дают и плоскости, обращённые к
    // источнику обратной стороной (стены леса, заборы, листья)
    CONFIG_FIELD(bool, twoSided, true, {.label = "Двусторонние карты", .tooltip = "Карты фар, прожекторов и каскадов рисуются без отсечения граней: тень дают и плоскости, повёрнутые к источнику обратной стороной (стены леса, заборы); у замкнутых тел ближе к источнику всё равно лицевая сторона"})
    // В тени - только деревья, существующие для главного вида: дерево внутри
    // пирамиды главной камеры, которое главный вид не нарисовал (отсечено окном
    // портала), тени не даёт
    CONFIG_FIELD(bool, treesMainView, true, {.label = "Деревья в тенях - только из главного вида", .tooltip = "Дерево внутри пирамиды главной камеры, которое главный вид не нарисовал, тени не даёт; деревья сзади и сбоку - дают"})
    CONFIG_FIELD(BlobShadows, blobShadows, BlobShadows::Auto, {.label = "Пятна-тени оригинала", .tooltip = "auto - при тени солнца пятна деревьев гаснут, пятна машин бледнеют; on - как в оригинале; off - без пятен", .names = kBlobShadowsNames})
    // Прозрачность пятна под машиной при полной тени солнца (Auto)
    CONFIG_FIELD(float, blobVehicleAlpha, 0.4f, {.min = 0.0, .max = 1.0, .label = "Пятно машины при тени солнца", .tooltip = "Прозрачность пятна под машиной и TrashBox при полной тени солнца в режиме \"Авто\": контактное затемнение под днищем, которого карта каскада не даёт", .format = "%.2f"})
    // Доля, на которую тень солнца гасит отражение неба и окружения на воде
    CONFIG_FIELD(float, waterSkyShadow, 0.6f, {.min = 0.0, .max = 1.0, .label = "Тень на отражении неба у воды", .tooltip = "Доля, на которую тень солнца гасит отражение неба и окружения на воде моря и горизонта: тени мостов и пирсов на дневной воде; 0 - тень гасит только прямой свет", .format = "%.2f"})

    ShadowPreset& Preset(Quality quality);
    const ShadowPreset& Preset(Quality quality) const;
    // Набор уровня игрока
    const ShadowPreset& Active() const { return Preset(gShadowUserSettings.quality); }
    static const char* BlobShadowsName(BlobShadows mode);

    void Sanitize();
    // Охват фильтра от точки в текселях, без билинейной четвёрки
    static float FilterReach(ShadowFilter filter, float radius);
    static const char* FilterName(ShadowFilter filter);
};

inline ShadowSettings gShadowSettings;
