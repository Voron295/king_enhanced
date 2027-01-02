#pragma once
#include "core/common.h"

// Программы, которые бэкенд обязан уметь собрать из своих исходников, и раскладка
// их констант. Раскладка структур совпадает с блоками констант шейдеров каждого
// бэкенда: матрицы по строкам, вектор умножается слева
namespace rhi {

enum class ProgramId : uint8 {
    // Эмуляция фиксированного конвейера: свет, туман, четыре стадии текстур.
    // Константы обеих стадий - блоки SceneBlock, текстуры и сэмплеры 0..3.
    // Вершины без света: позиция, цвет, один набор UV
    Scene3DColor,
    // Меш с нормалями: позиция, нормаль, 1, 2 или 4 набора UV
    Scene3DMesh,
    // Меш без света: позиция, цвет, 2 или 4 набора UV
    Scene3DMeshColor,
    // Scene3DMesh и Scene3DMeshColor с анимацией координат текстур
    Scene3DMeshAnimated,
    Scene3DMeshColorAnimated,
    // G-проход отложенного освещения с теми же вершинными стадиями: четыре цели
    // G-буфера, константы и текстуры - как у Scene3D*
    Scene3DGColor,
    Scene3DGMesh,
    Scene3DGMeshColor,
    Scene3DGMeshAnimated,
    Scene3DGMeshColorAnimated,
    // Отложенное прозрачное в цель света: вершинные стадии G-прохода, свет по
    // пикселю (блок SceneLights), смешивание в линейном пространстве
    Scene3DHColor,
    Scene3DHMesh,
    Scene3DHMeshColor,
    Scene3DHMeshAnimated,
    Scene3DHMeshColorAnimated,
    // Глубина сплошной геометрии без материала: блоки SceneView и SceneObject, без текстур
    Scene3DDepth,
    // Полноэкранный треугольник по номеру вершины, текстура 0, альфа = 1
    Frame,
    // То же, увеличенный тексель остаётся одноцветным (линейный сэмплер)
    FrameSharp,
    // 2D: текстура 0 на цвет вершины, резкие тексели при масштабе
    Sprite2D,
    // 2D: цвет вершины
    Color2D,
    // 2D: отрезок с круглыми концами и сглаженным краем
    Line2D,
    // 2D в цель света: цвет в гамме пишется линейным. У картинок с цветом,
    // умноженным на альфу, программа своя
    Sprite2DLinear,
    Sprite2DPremultipliedLinear,
    Color2DLinear,
    Line2DLinear,
    // Самотест RHI: полноэкранный треугольник на глубине 0.25 с постоянными
    // значениями в четырёх целях
    RhiTestWrite,
    // То же за дальней плоскостью, глубина 1.5
    RhiTestFar,
    // Выборки из текстур 0..8 самотеста (8 - куб с мипами): значение проверки на пиксель строки
    RhiTestRead,
    // Чтение по текселю из текстур 0..2 самотеста (RGBA32F, R32UI, R16UI), старшие
    // слоты: RGBA32F в kRhiTestTextureSlot, сравнение с линейным фильтром в
    // kRhiTestShadowSlot, константы в kRhiTestConstantSlot
    RhiTestFetch,
    // Отложенное освещение, полноэкранный треугольник; константы DeferredConstants
    // в слоте 0 пиксельной стадии. Кадр сцены (текстура 0) - в цель света и
    // начальное состояние G-буфера
    DeferredImport,
    // Свет и туман по G-буферу (текстуры 0..2) и глубине (3); тени - атлас
    // kShadowAtlasSlot, каскады kShadowCascadeSlot и ShadowConstants в
    // kShadowConstantSlot
    DeferredLight,
    // Цель света (текстура 0) в кадр: экспозиция, тонмаппинг, sRGB
    DeferredResolve,
    // Просмотр G-буфера плитками: текстуры 0..2 и глубина 3 - G-буфер, 4 - цель
    // света, 5 - заголовки кластеров, 6 - атлас теней, 7 - каскады, kEnvCubeSlot -
    // куб окружения, kSsrSourceSlot - копия цели света, kSsrTraceSlot и
    // kSsrTraceInfoSlot - резкий проход SSR, kEnvFarCubeSlot - дальний куб;
    // константы DeferredDebugConstants в слоте 0 пиксельной стадии
    DeferredDebug,
    // Грань куба окружения: снятая грань (текстура 0, цвет в гамме) и её глубина
    // (текстура 2) - в грань куба: цвет в линейном пространстве, в альфе -
    // расстояние от точки съёмки; полноэкранный треугольник, константы
    // EnvFilterConstants в слоте 0 пиксельной стадии
    EnvProbeTransfer,
    // Отражения окружения после света и тумана: G-буфер (текстуры 0..2), глубина 3,
    // куб окружения kEnvCubeSlot, копия цели света kSsrSourceSlot, резкий проход SSR
    // kSsrTraceSlot и kSsrTraceInfoSlot, дальний куб kEnvFarCubeSlot; константы
    // DeferredReflectConstants в слоте 0
    // и огни куба EnvReflectLightConstants в kEnvReflectLightSlot пиксельной стадии,
    // результат прибавляется к цели света
    DeferredReflect,
    // Префильтр куба окружения: уровень куба чтения из куба граней с мипами
    // (текстура 1) выборками по лепестку GGX шероховатости уровня, полноэкранный
    // треугольник; константы EnvFilterConstants в слоте 0 пиксельной стадии
    EnvProbeFilter,
    // Копия для отражений по экрану: цель света (текстура 0) и глубина (3) - в цвет
    // и глубину вида; константы DeferredReflectConstants в слоте 0
    DeferredSsrSource,
    // Резкий проход отражения по экрану для размытия шероховатых: G-буфер (текстуры
    // 0, 1), глубина 3, копия цели света kSsrSourceSlot - в две цели: цвет попадания
    // на уверенность и уверенность (RGBA16F), признак прослеженного и путь луча
    // (RGBA8); константы DeferredReflectConstants в слоте 0
    DeferredSsrTrace,
    // Разделение дальнего куба: уровень 0 куба граней (текстура 1) - цвет на
    // покрытие и покрытие (поверхность дальше начала дальнего слоя); константы
    // EnvFilterConstants в слоте 0 пиксельной стадии
    EnvProbeFarSplit,
    // Заполнение дыр дальнего куба: мипы разделения (текстура 1) от уровня 0 к
    // грубым, остаток - куб граней (текстура 3); константы EnvFilterConstants
    EnvProbeFarFill,
    // Доля солнца над крышей кабины по каскадам теней: альфа - доля нового значения в
    // смешивании с прошлым кадром. Константы InteriorShadowConstants в kInteriorShadowConstantSlot
    DeferredInteriorShadow,
};

// Программы с вариантами SceneShaderKey (прямые, G-прохода, отложенного прозрачного) идут в ProgramId первыми
constexpr uint32 kSceneProgramCount = 15;
constexpr uint32 kSceneStages       = 4;
constexpr uint32 kSceneMaxLights    = 8;

struct LightConstants {
    float diffuse[4];
    float specular[4];
    float ambient[4];
    float position[4];    // w - дальность
    float direction[4];   // w - показатель спада конуса
    float attenuation[4]; // w - тип источника
    float spot[4];        // косинусы половин внутреннего и внешнего углов конуса
};

// Блоки констант Scene3D - номера слотов обеих стадий, по частоте смены
enum SceneBlock : uint32 {
    kSceneBlockView,
    kSceneBlockEnvironment,
    kSceneBlockMaterial,
    kSceneBlockObject,
    kSceneBlockFrame,
    kSceneBlockCount,
    // Источники отложенного прозрачного: только при проигрывании отложенного списка
    kSceneBlockLights = kSceneBlockCount,
};

struct SceneViewConstants {
    float view[16];
    float proj[16];
};

struct SceneEnvironmentConstants {
    float ambient[4];
    float fogColor[4];
    float fogRange[4];   // начало, конец
    int32 lightCount[4]; // [0]
    LightConstants lights[kSceneMaxLights];
};

struct SceneMaterialConstants {
    float textureFactor[4];
    float alphaRef[4];                // [0] - порог альфа-теста
    int32 stageOp[kSceneStages][4];   // операция цвета, аргументы цвета 1 и 2, операция альфы
    int32 stageArg[kSceneStages][4];  // аргументы альфы 1 и 2, набор координат, 0 - нет текстуры / 1 - есть / 2 - с ключом
    float stageBump[kSceneStages][4]; // матрица смещения координат следующей стадии: 00, 01, 10, 11
    float diffuse[4];
    float ambient[4];
    float specular[4];
    float emissive[4];
    float params[4];  // степень блика, туман включён, 1 - прозрачность материала (статический меш)
    int32 sources[4]; // источники цвета: рассеянного, фонового, собственного, блика
    // Освещение включено, блик включён, альфа-тест, стадии с bump-матрицей от времени
    // (бит на стадию: в stageBump амплитуда и частота поворота) и kSceneBackdropStage
    int32 flags[4];
    // Анимация наборов UV статического меша: режим (scene3d::UvAnimation), сдвиг
    // по u и v и скорость поворота, точка поворота и масштабы развёртки
    int32 uvMode[4];
    float uvMove[4][4];
    float uvParams[4][4];
};

// Бит SceneMaterialConstants::flags[3]: стадия 1 читает копию сцены под стеклом
// кабины по точке экрана, капли стадии 0 её преломляют
constexpr int32 kSceneBackdropStage = 0x100;

struct SceneObjectConstants {
    float world[16];
    // x не используется; у вершин есть нормаль; статический меш: видимых наборов UV,
    // биты тумана области (1), блика (2), прозрачности объекта (4) и она сама в
    // битах 8..15
    int32 flags[4];
    // Развёртка окружения статического меша: полная матрица движка (строки right,
    // front, up, pos) и камера в пространстве объекта
    float envMatrix[4][4];
    float envCamera[4];
};

struct SceneFrameConstants {
    float time[4];     // время игры, с
    float backdrop[4]; // 1 / размер копии сцены для стадии с подложкой
    float refract[4];  // капли на стекле: сдвиг и размытие в долях высоты кадра, затемнение края
};

// Источники вида отложенного освещения лежат в текстуре RGBA32F (строка на
// источник), наборы ламп поддерева - в R32UI (строка на набор, бит на источник)
constexpr uint32 kDeferredMaxLights = 1024;
// Наборы ламп поддерева за вид: битовая маска по источникам вида
constexpr uint32 kDeferredMaxLightSets = 256;
constexpr uint32 kDeferredLightWords   = kDeferredMaxLights / 32;
// Направленные (солнце, луна) - вне кластеров, номерами в константах прохода
constexpr uint32 kDeferredMaxDirectional = 8;

// Тип источника: значения D3D7 и луч фары
enum DeferredLightType : uint32 {
    kDeferredLightPoint       = 1,
    kDeferredLightSpot        = 2,
    kDeferredLightDirectional = 3,
    // Прожектор с профилем луча фары (DeferredLightConstants::beam)
    kDeferredLightBeam = 4,
};

// Источник света прохода DeferredLight; в списке вида - в мире
struct DeferredLightConstants {
    float position[4];    // в пространстве вида, w - дальность
    float color[4];       // линейный, w - DeferredLightType
    float direction[4];   // направление луча в пространстве вида, w - показатель спада конуса; у луча фары - обёртка Ламберта
    float attenuation[4]; // a0, a1, a2; w - у луча фары начало света вдоль оси
    float spot[4];        // косинусы половин внутреннего и внешнего углов конуса, z - 1 у лампы поддерева; луч фары: высота среза над фарой и мягкость среза, м
    float up[4];          // луч фары: "вверх" поперёк оси, w - знак правой стороны: right = cross(direction, up) * w
    float beam[4];        // луч фары: 1 / тангенс половины угла конуса, номер рисунка (LightPatterns::Pattern, меньше нуля - ровный конус), синус и косинус наклона оси вниз
    float shadow[4];      // номер вида тени + 1 (0 - без тени), сила тени 0..1, сдвиг точки по нормали на метр расстояния до источника, начало света луча без тени
};

constexpr uint32 kDeferredLightTexels = sizeof(DeferredLightConstants) / 16;

// Кластеры прохода света: тайлы вьюпорта вида и срезы глубины по экспоненте.
// Заголовок кластера (R32UI, kClusterTilesX * kClusterTilesY по x, срез по y) -
// начало списка << kClusterCountBits | число источников; список - номера
// источников в R16UI шириной kClusterIndexWidth
constexpr uint32 kClusterTilesX     = 16;
constexpr uint32 kClusterTilesY     = 9;
constexpr uint32 kClusterSlices     = 24;
constexpr uint32 kClusterCount      = kClusterTilesX * kClusterTilesY * kClusterSlices;
constexpr uint32 kClusterCountBits  = 12;
constexpr uint32 kClusterMaxLights  = 256;
constexpr uint32 kClusterIndexBits  = 9;
constexpr uint32 kClusterIndexWidth = 1u << kClusterIndexBits;
constexpr uint32 kClusterIndexRows  = 512;
constexpr uint32 kClusterMaxIndices = kClusterIndexWidth * kClusterIndexRows;
static_assert(kClusterMaxLights < (1u << kClusterCountBits));
static_assert(kClusterMaxIndices <= (1u << (32 - kClusterCountBits)));
static_assert(kDeferredMaxLights <= 0x10000);

// Тени прохода света: виды источников в ячейках атласа карт глубины D32F и
// каскады направленного источника (солнце или луна) в слоях массива D32F
constexpr uint32 kShadowMaxViews     = 16;
constexpr uint32 kShadowConstantSlot = 6;
constexpr uint32 kShadowAtlasSlot    = 8;
constexpr uint32 kShadowMaxCascades  = 4;
constexpr uint32 kShadowCascadeSlot  = 9;
// Номер вида в записи источника (shadow.x - 1), означающий каскады
constexpr uint32 kShadowCascadeView = kShadowMaxViews;

struct ShadowConstants {
    float matrix[kShadowMaxViews][4][4];           // по строкам: точка вида главной камеры -> uv атласа (x, y) и глубина (z), всё делится на w
    float rect[kShadowMaxViews][4];                // ячейка вида в uv атласа: левый верх, правый низ
    float params[4];                               // размер текселя атласа в uv, фильтр (ShadowFilter), разнос сетки или радиус диска в текселях
    float cascadeMatrix[kShadowMaxCascades][4][4]; // по строкам: точка вида главной камеры -> uv слоя (x, y) и глубина (z), w = 1
    float cascadeSplit[4];                         // дальняя граница каскада: по глубине вида главной камеры или радиус сферы
    float cascadeTexel[4];                         // тексель каскада в мире, м
    float cascadeParams[4];                        // каскадов, доля каскада под смешивание со следующим, размер текселя в uv, 1 - выбор по сферам
    float cascadePcf[4];                           // фильтр (ShadowFilter), разнос сетки или радиус диска в текселях, 1 - каскады цветом (отладка), ближняя граница первого каскада
    float cascadeCenter[kShadowMaxCascades][4];    // центр сферы каскада в виде главной камеры (xyz)
    float filter[4];                               // выборок диска, 1 - сдвиг по нормали растёт с ядром, 1 - ядро дальних каскадов в метрах первого
};

struct DeferredConstants {
    float projection[4];  // _11, _22, _31, _32 проекции вида
    float depthParams[4]; // _33, _43
    float viewport[4];    // вьюпорт вида в пикселях цели: x, y, 1 / ширина, 1 / высота
    float targetSize[4];  // ширина и высота цели
    float tonemap[4];     // экспозиция, начало сжатия, обесцвечивание
    int32 lightCount[4];  // x - направленных
    float clusters[4];    // срезов на единицу log(z / near), near первого среза
    int32 directional[kDeferredMaxDirectional];
    float wet[4];         // мокрый асфальт: множитель силы блика к весу отражения слоя, степень блика; 1 - маска луж в RT1.b мокрого, доля силы блика в середине лужи
};

// Куб окружения, дальний куб и копия цели света для отражений по экрану: одни слоты
// у прохода отражений, просмотра G-буфера и воды G-прохода и отложенного
// прозрачного. Резкий проход SSR (цвет и уверенность, признак и путь луча) - у
// прохода отражений и просмотра G-буфера
constexpr uint32 kEnvCubeSlot      = 10;
constexpr uint32 kSsrSourceSlot    = 11;
constexpr uint32 kSsrTraceSlot     = 12;
constexpr uint32 kSsrTraceInfoSlot = 13;
constexpr uint32 kEnvFarCubeSlot   = 14;
// Рисунки пятна фар подряд по u: проход света и отложенное прозрачное
constexpr uint32 kLightPatternSlot  = 15;
constexpr uint32 kLightPatternCount = 2;

// Посредник параллакса отражений: выборка куба по точке, где отражённый луч
// пикселя выходит из бокса или сферы вокруг точки съёмки, либо где он уходит за
// поверхность, видимую из точки съёмки (расстояние до неё - в альфе куба)
enum EnvProxyMode : int32 {
    kEnvProxyOff,
    kEnvProxyBox,
    kEnvProxySphere,
    kEnvProxyDepth,
};

// Отражение по экрану: вид копии цели света (rgb - свет, a - глубина вида, мипы) и
// параметры луча (ScreenReflection.slang)
struct SsrConstants {
    float worldToView[3][4]; // мир -> вид копии: координата c = dot((мир, 1), строка c)
    float projection[4];     // _11, _22, _31, _32 проекции вида копии
    float viewport[4];       // вьюпорт вида копии в пикселях цели: x, y, 1 / ширина, 1 / высота
    float target[4];         // ширина и высота копии, наибольший уровень мипа, 1 - копия есть
    float params[4];         // шагов, толщина (м), дальность луча (м), порог шероховатости GGX
    float fade[4];           // доля края вьюпорта под угасание, множитель размытия, 1 - только SSR (отладка)
};

struct DeferredReflectConstants {
    float projection[4]; // как DeferredConstants
    float depthParams[4];
    float viewport[4];
    float targetSize[4];
    float viewToWorld[4][4]; // строки 0..2 - поворот направления вида в мир, 3 - камера в мире
    float probe[4];          // точка съёмки куба, w - наибольший уровень мипа
    float boxMin[4];         // посредник: углы бокса, w - EnvProxyMode
    float boxMax[4];         // w - радиус сферы
    float farProbe[4];       // дальний куб: точка съёмки, w - радиус сферы-посредника (0 - дальнего куба нет)
    float paint[4];          // краска (блик без мокрого): F0 (0 - выключено), 1 - отражение по экрану, шероховатость GGX лака
    float wet[4];            // мокрое: вес отражения на единицу веса слоя, F0, степень блика (0 - выключено), множитель веса
    float puddle[4];         // лужи: 1 - маска луж в RT1.b мокрого, шероховатость GGX влажного асфальта и середины лужи, вес отражения в середине лужи
    float stretch[4];        // вытягивание отражения влажного асфальта по вертикали экрана (1 - без)
    SsrConstants ssr;        // копия этого кадра, вид - этот же
    float ssrBlur[4];        // размытие SSR: предел отклонения (пиксели цели), наибольший уровень мипа резкого прохода, пикселей цели на его тексель, 1 - резкий проход этого кадра есть
};

struct EnvFilterConstants {
    int32 face[4];     // грань, выборок на тексель (0 - копия уровня исходного куба)
    float params[4];   // уровень результата, его шероховатость, телесный угол текселя уровня 0 исходного куба, наибольший уровень исходного
    float depth[4];    // перенос грани: _33, _43 её проекции
    float farSplit[4]; // разделение дальнего куба: начало дальнего слоя (м), 1 / ширина мягкой границы (1 / м)
};

// Огни куба чтения для прохода отражений (слот 1 пиксельной стадии) и воды:
// светящиеся шары, отражённые лепестком поверхности; закрыты тем, что в кубе из
// точки съёмки ближе огня больше чем на запас
constexpr uint32 kEnvReflectLightSlot = 1;
constexpr uint32 kEnvMaxReflectLights = 32;

struct EnvReflectLightConstants {
    int32 count[4];                          // x - огней
    float position[kEnvMaxReflectLights][4]; // в мире, w - радиус светящегося тела, м
    float color[kEnvMaxReflectLights][4];    // яркость тела (линейная), w - запас закрытия, м
};

// Вода G-прохода и отложенного прозрачного (слой окружения - куб): константы; куб -
// в kEnvCubeSlot, дальний куб - в kEnvFarCubeSlot, копия цели света - в kSsrSourceSlot
constexpr uint32 kSceneWaterSlot = 7;

struct SceneWaterConstants {
    float probe[4];  // точка съёмки куба, w - наибольший уровень мипа; w < 0 - куба нет, слой воды прежний
    float boxMin[4]; // посредник, как DeferredReflectConstants
    float boxMax[4];
    float farProbe[4];
    float params[4];  // наклон нормали на единицу смещения bump, доля Френеля в весе, F0, степень блика (размытие)
    float debug[4];   // x: 1 - вес слоя 1 без Френеля (отладка)
    SsrConstants ssr; // в G-проходе - копия прошлого кадра со своим видом, в отложенном прозрачном - этого
    EnvReflectLightConstants lights;
};

// Лужи на мокром в G-проходе (вариант SceneSurface::Puddles): константы в том же
// слоте, что у воды - варианты не пересекаются
constexpr uint32 kScenePuddleSlot = kSceneWaterSlot;

struct ScenePuddleConstants {
    float shape[4];  // 1 / размер пятна (м), порог шума (1 и больше - луж нет), 1 / ширина края в долях шума, множитель альбедо в середине лужи
    float ripple[4]; // наклон ряби (0 - без ряби), 1 / размер ячейки ряби (м), капель в секунду на ячейку
};

// Источники отложенной освещаемой отрисовки: направленные сверх предела ламп объекта
constexpr uint32 kLateMaxLights      = 8;
constexpr uint32 kLateMaxDirectional = 2;

struct SceneLightsConstants {
    int32 lightCount[4]; // [0]
    float params[4];     // [0] - множитель эмиссии, [1] - доля тени солнца на отражении воды, [2] - масштаб позиции к глазу для света, [3] - её сдвиг по нормали, м
    DeferredLightConstants lights[kLateMaxLights + kLateMaxDirectional];
    // Салон кабины (kGObjectInterior) освещён целиком одинаково
    float interior[4];    // свет без тени в линейном, [3] - доля фонового света
    float interiorSun[4]; // солнце или луна, умножается на тексель kInteriorShadowSlot
};

// Доля солнца в салоне: текстура 1x1, сглаженная по времени
constexpr uint32 kInteriorShadowSlot         = 4;
constexpr uint32 kInteriorShadowConstantSlot = 1;

struct InteriorShadowConstants {
    float point[4];  // точка над крышей в виде главной камеры, [3] - доля нового значения
    float toSun[4];  // направление на источник в том же виде
    float shadow[4]; // DeferredLightConstants::shadow источника
};

// Буфер плитки просмотра G-буфера: номер ветки PSDebugView
enum class GBufferView : uint8 {
    Albedo,
    SpecularStrength,
    Normal,
    SpecularPower,
    Flags,
    FogColor,
    FogFraction,
    Depth,
    LightSet,
    Light,
    Overexposure,
    ClusterLights,
    ShadowAtlas,
    ShadowCascades,
    EnvCube,
    MirrorBall,
    ReflectionWeight,
    ScreenReflection,
    PuddleMask,
    ScreenReflectionBlur,
    EnvFarCube,
    Count,
};

constexpr uint32 kGBufferViewCount = static_cast<uint32>(GBufferView::Count);
constexpr uint32 kGBufferMaxTiles  = 21;

struct DeferredDebugConstants {
    float grid[4];                         // угол сетки x, y и сторона плитки в долях цели
    int32 gridSize[4];                     // столбцов, плиток
    float depth[4];                        // _33, _43 проекции, дальняя граница
    float viewport[4];                     // как DeferredConstants::viewport последнего прохода света
    float clusters[4];                     // как DeferredConstants::clusters, ширина и высота цели
    int32 tiles[kGBufferMaxTiles][4];      // [0] - GBufferView плитки
    float shadow[4];                       // атлас: 1 - есть, число видов, текселей по стороне; слоёв каскадов
    float shadowRect[kShadowMaxViews][4];
    float shadowRange[kShadowMaxViews][4]; // ближняя и дальняя плоскости вида
    float projection[4];                   // как DeferredConstants::projection
    float envParams[4];                    // куб: 1 - есть, уровень мипа плиток куба и шара, наибольший уровень; 1 - дальний куб есть
    float viewToWorld[4][4];               // как DeferredReflectConstants
    float paint[4];
    float wet[4];
    float puddle[4];
    float stretch[4];
    SsrConstants ssr;
    float ssrBlur[4];
    float tonemap[4]; // как DeferredConstants::tonemap
};

static_assert(kGBufferViewCount <= kGBufferMaxTiles);

// Самотест RHI: старшие слоты текстур и констант
constexpr uint32 kRhiTestConstantSlot = 7;
constexpr uint32 kRhiTestTextureSlot  = 9;
constexpr uint32 kRhiTestShadowSlot   = 10;

struct RhiTestSlotConstants {
    float value[4];
};

} // namespace rhi
