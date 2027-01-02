// G-проход отложенного освещения (SceneShaderKey с kSceneGBuffer): те же блоки
// констант и стадии текстур, что у Scene3D. Комбайнер стадий считается в гамме,
// как в forward: доли слоёв (отражение по фактору, смешивание по альфе) заданы
// для гаммы, в линейном отражение неба забивает тёмную текстуру. Комбайнер
// аффинен по цвету вершины после света D (color = C0 + K * D) и считается трижды:
// при D = 0, D = цвет материала и D = фоновый свет вершины D3D7. Последний в
// линейном - эмиссия с фоновым светом, разность первых двух в линейном - альбедо
// для прямого света.
// Цели: 0 - альбедо (RGBA8Srgb) и сила блика, 1 - нормаль вида октаэдром, степень
// блика, флаги и набор ламп (флаги + набор * 4), 2 - цвет тумана (как в данных) и его
// доля, 3 - цель света: эмиссия и фоновый свет.
// gObjectFlags.x: бит 0 - текстуры без вида sRGB (выборка в гамме), бит 1 -
// освещаемое, бит 2 - блик, бит 4 - листва, бит 6 - мокрое (слой отражения
// окружения дороги: тексель стадии из битов 16-17 - ноль, вес слоя - сила блика,
// отражение даёт проход отражений), биты 8-15 - набор ламп поддерева.
// Нормаль плоской грани, видимой с обратной стороны, разворачивается к камере.
// Листва (вершины с цветом и двумя наборами UV) освещаемая: цвет вершины - тон
// альбедо, фоновый свет - тон на фоновый свет области, нормаль - октаэдром в
// наборе UV 1 и как есть, без разворота.
// SCENE_SURFACE - вариант пиксельной стадии (rhi::SceneSurface): тяжёлый код
// получают только отрисовки, которым он нужен, общий вариант остаётся лёгким.
// Лужи (1) - мокрое при лужах: маска луж по мировой позиции темнит альбедо, рябь
// от капель наклоняет нормаль, вместо степени блика в RT1 - маска (степень мокрого
// задают константы проходов); блок ScenePuddles. Вода (2) - вода с кубом
// окружения: слой окружения за bump-стадией (тексель стадии из битов 16-17) - куб
// по нормали воды, возмущённой смещением bump, поверх - отражение по экрану; вес
// слоя - альфа текселя с долей Френеля; блок SceneWater. Комбайнер стадий в гамме
// режет отражение до 1: остаток ярче 1 (огни куба и SSR) с весом слоя
// прибавляется к цели света линейным. Степень блика у воды пишется как -1 -
// степень: проход отражений не добавляет ей отражение краски
#include "Scene3D.slang"
#include "DeferredLighting.slang"

#ifndef SCENE_SURFACE
#define SCENE_SURFACE 0
#endif
#define SCENE_SURFACE_PUDDLES 1
#define SCENE_SURFACE_WATER 2
// Стадия 1 может быть копией сцены под стеклом кабины
#ifndef SCENE_BACKDROP
#define SCENE_BACKDROP 0
#endif

#if SCENE_SURFACE == SCENE_SURFACE_WATER
#define ENV_DEPTH_CUBE 1
#include "EnvReflection.slang"
#include "ScreenReflection.slang"
#endif

static const int kObjectLinearTextures = 1;
static const int kObjectLit            = 2;
static const int kObjectSpecular       = 4;
static const int kObjectEmissive       = 8;
static const int kObjectFoliage        = 16;
static const int kObjectWater          = 32;
static const int kObjectWet            = 64;
static const int kObjectLightSetShift  = 8;
static const int kObjectEnvStageShift  = 16;
static const int kObjectEnvStageMask   = 3;
static const int kObjectInterior       = 0x40000;

#if SCENE_SURFACE == SCENE_SURFACE_WATER
// Наклон нормали воды к горизонтали сжимается во столько раз: волны геометрии
// моря отражение почти не наклоняют, как и в развёртке отражения моря в игре
static const float kWaterNormalFlatten = 0.01;
// rhi::kEnvMaxReflectLights
static const int kWaterMaxLights = 32;

// Раскладка - rhi::SceneWaterConstants
cbuffer SceneWater : register(b7) {
    // Точка съёмки куба, w - наибольший уровень мипа; w < 0 - куба нет, слой прежний
    float4 gWaterProbe;
    // Посредник параллакса: углы бокса, w - rhi::EnvProxyMode; у boxMax w - радиус сферы
    float4 gWaterBoxMin;
    float4 gWaterBoxMax;
    // Дальний куб: как у прохода отражений
    float4 gWaterFarProbe;
    // x - наклон нормали на единицу смещения bump, y - доля Френеля в весе, z - F0,
    // w - степень блика (размытие)
    float4 gWaterParams;
    // x: 1 - вес слоя 1 без Френеля (отладка)
    float4 gWaterDebug;
    // Копия цели света: в G-проходе - прошлого кадра, в отложенном прозрачном - этого
    SsrSource gWaterSsr;
    // Огни куба: как блок EnvReflectLights прохода отражений
    int4 gWaterLightCount;
    float4 gWaterLights[kWaterMaxLights];
    float4 gWaterLightColors[kWaterMaxLights];
};
#endif

#if SCENE_SURFACE == SCENE_SURFACE_PUDDLES
// Второй масштаб шума маски луж: мельче во столько раз, повёрнут и сдвинут -
// сетка первого в нём не повторяется; его доля в маске
static const float kPuddleDetailScale  = 2.73;
static const float kPuddleDetailCos    = 0.8;
static const float kPuddleDetailSin    = 0.6;
static const float kPuddleDetailShift  = 17.3;
static const float kPuddleDetailWeight = 0.35;
// Рябь: точка падения капли - не ближе этой доли ячейки к её краю, кольцо
// расходится до доли ячейки, ширина кольца - доля ячейки; вторая сетка сдвинута на
// полъячейки и по фазе
static const float kRippleMargin     = 0.3;
static const float kRippleRadius     = 0.3;
static const float kRippleWidth      = 0.06;
static const float kRippleGridShift  = 0.5;
static const float kRipplePhaseShift = 0.37;
static const float kRippleSeed       = 41.0;
static const float kPi               = 3.14159265;

// Раскладка - rhi::ScenePuddleConstants
cbuffer ScenePuddles : register(b7) {
    // x - 1 / размер пятна (м), y - порог шума (выше - лужа; 1 и больше - луж нет),
    // z - 1 / ширина края лужи в долях шума, w - множитель альбедо в центре лужи
    float4 gPuddleShape;
    // x - наклон ряби (0 - без ряби), y - 1 / размер ячейки ряби (м), z - капель в
    // секунду на ячейку
    float4 gPuddleRipple;
};
#endif

bool IsFoliage() {
    return (gObjectFlags.x & kObjectFoliage) != 0;
}

bool IsWet() {
    return (gObjectFlags.x & kObjectWet) != 0;
}

// Тексель стадии окружения мокрого - ноль: слой оставляет только затемнение (1 - вес)
float4 WithoutEnvironment(float4 t, int stage) {
    bool environment = IsWet() && ((gObjectFlags.x >> kObjectEnvStageShift) & kObjectEnvStageMask) == stage;
    return environment ? float4(0.0, 0.0, 0.0, t.a) : t;
}

struct GVSOut {
    float4 pos : SV_Position;
    float4 diffuse : COLOR0;
    float4 normal : TEXCOORD4;
    // xyz - позиция в пространстве вида, w - туман включён
    float4 view : TEXCOORD5;
    float2 uv0 : TEXCOORD0;
    float2 uv1 : TEXCOORD1;
    float2 uv2 : TEXCOORD2;
    float2 uv3 : TEXCOORD3;
};

#if SCENE_SURFACE != 0
// Направление вида в мир: обратная к повороту вида через присоединённую матрицу
float3 ViewToWorldVector(float3 v) {
    float3 a  = MulRow(float4(1.0, 0.0, 0.0, 0.0), gView).xyz;
    float3 b  = MulRow(float4(0.0, 1.0, 0.0, 0.0), gView).xyz;
    float3 c  = MulRow(float4(0.0, 0.0, 1.0, 0.0), gView).xyz;
    float3 bc = cross(b, c);
    return float3(dot(v, bc), dot(v, cross(c, a)), dot(v, cross(a, b))) / dot(a, bc);
}

float3 ViewToWorldPosition(float3 view) {
    return ViewToWorldVector(view - MulRow(float4(0.0, 0.0, 0.0, 1.0), gView).xyz);
}
#endif

#if SCENE_SURFACE == SCENE_SURFACE_WATER
// Тексель слоя окружения воды: куб по отражённому лучу взгляда от нормали воды,
// наклонённой смещением bump-стадии, с огнями куба, поверх - отражение по экрану по
// тому же лучу; вес - альфа текселя (как в данных) с долей Френеля. Нормаль -
// вершинная, без неё - геометрическая (geometric - в виде). excess - срезанный
// комбайнером остаток отражения ярче 1 с весом слоя, линейный
float4 WaterTexel(GVSOut i, float3 geometric, float4 t, float2 bump, inout float3 excess) {
    float3 viewNormal = dot(i.normal.xyz, i.normal.xyz) > 0.000001 ? i.normal.xyz : geometric;
    if (dot(viewNormal, i.view.xyz) > 0.0) {
        viewNormal = -viewNormal;
    }
    float3 world   = ViewToWorldPosition(i.view.xyz);
    float3 toEye   = normalize(ViewToWorldVector(-i.view.xyz));
    float3 normal  = normalize(ViewToWorldVector(viewNormal));
    normal         = normalize(float3(normal.xy * kWaterNormalFlatten, normal.z));
    float3 helper  = abs(normal.z) < 0.9 ? float3(0.0, 0.0, 1.0) : float3(1.0, 0.0, 0.0);
    float3 tangent = normalize(cross(helper, normal));
    float2 tilt    = bump * gWaterParams.x;
    float3 bumped  = normalize(normal + tangent * tilt.x + cross(normal, tangent) * tilt.y);
    float3 ray     = reflect(-toEye, bumped);
    // Луч под поверхность воды отражается обратно над ней
    float below = dot(ray, normal);
    if (below < 0.0) {
        ray = normalize(ray - normal * (2.0 * below));
    }
    float roughness  = EnvRoughness(gWaterParams.w);
    // Начало луча сдвинуто по нормали: вода есть в копии кадра со своей глубиной
    float3 ssrOrigin = SsrOriginBias(SsrWorldToView(world, gWaterSsr), SsrWorldToViewDirection(normal, gWaterSsr));
    float3 ssrRay    = normalize(SsrWorldToViewDirection(ray, gWaterSsr));
    float jitter     = SsrJitter(i.pos.xy);
    SsrHit hit       = SsrMarch(ssrOrigin, ssrRay, roughness, jitter, gWaterSsr);
    EnvPick pick     = EnvParallaxPick(world, ray, gWaterProbe.xyz, gWaterBoxMin, gWaterBoxMax, gWaterFarProbe, hit.travel, hit.free);
    float3 env       = EnvSampleLayer(EnvCubeDirection(pick.dir), EnvMipLevel(gWaterParams.w, gWaterProbe.w), pick.farLayer).rgb;
    if (gWaterLightCount.x > 0) {
        EnvLightLobe lobe = MakeEnvLightLobe(ray, normal, roughness, 1.0);
        for (int k = 0; k < kWaterMaxLights; k++) {
            if (k >= gWaterLightCount.x) {
                break;
            }
            env += EnvLightReflection(lobe, world, gWaterProbe.xyz, gWaterLights[k], gWaterLightColors[k]);
        }
    }
    env              = SsrBlend(env, SsrHitColor(hit, roughness, 1.0, jitter, gWaterSsr), gWaterSsr);
    float grazing    = 1.0 - saturate(dot(bumped, toEye));
    float grazing2   = grazing * grazing;
    float fresnel    = gWaterParams.z + (1.0 - gWaterParams.z) * grazing2 * grazing2 * grazing;
    float weight     = gWaterDebug.x > 0.5 ? 1.0 : t.a * lerp(1.0, fresnel, gWaterParams.y);
    excess           = max(env - 1.0, 0.0) * weight;
    return float4(LinearToSrgb(env), weight);
}

// Слой окружения воды стоит за bump-стадией (стадия 1..3); rN - выборка стадии N,
// её смещение сдвигает UV следующей
void ApplyWaterTexel(GVSOut i, float4 r0, float4 r1, float4 r2, inout float4 t1, inout float4 t2, inout float4 t3, inout float3 excess) {
    float3 geometric = cross(ddx(i.view.xyz), ddy(i.view.xyz));
    if (gWaterProbe.w < 0.0) {
        return;
    }
    int stage = (gObjectFlags.x >> kObjectEnvStageShift) & kObjectEnvStageMask;
    if (stage == 1 && gStageArg[1].w != 0) {
        t1 = WaterTexel(i, geometric, t1, BumpOffsetFromConstants(0, r0), excess);
    } else if (stage == 2 && gStageArg[2].w != 0) {
        t2 = WaterTexel(i, geometric, t2, BumpOffsetFromConstants(1, r1), excess);
    } else if (stage == 3 && gStageArg[3].w != 0) {
        t3 = WaterTexel(i, geometric, t3, BumpOffsetFromConstants(2, r2), excess);
    }
}
#endif

#if SCENE_SURFACE == SCENE_SURFACE_PUDDLES
// Хеш точки сетки без синуса: на координатах в тысячи ячеек точность не теряется
float PuddleHash(float2 p) {
    float3 p3 = frac(float3(p.x, p.y, p.x) * 0.1031);
    p3 += dot(p3, p3.yzx + 33.33);
    return frac((p3.x + p3.y) * p3.z);
}

// Шум значений со сглаженной интерполяцией: 0..1
float PuddleNoise(float2 p) {
    float2 cell = floor(p);
    float2 f    = p - cell;
    float2 u    = f * f * (3.0 - 2.0 * f);
    float a     = PuddleHash(cell);
    float b     = PuddleHash(cell + float2(1.0, 0.0));
    float c     = PuddleHash(cell + float2(0.0, 1.0));
    float d     = PuddleHash(cell + float2(1.0, 1.0));
    return lerp(lerp(a, b, u.x), lerp(c, d, u.x), u.y);
}

// Маска лужи по мировой позиции (м, Z вверх): 0 - асфальт, 1 - середина лужи
float PuddleMask(float2 world) {
    if (gPuddleShape.y >= 1.0) {
        return 0.0;
    }
    float2 p = world * gPuddleShape.x;
    float2 q = float2(p.x * kPuddleDetailCos - p.y * kPuddleDetailSin, p.x * kPuddleDetailSin + p.y * kPuddleDetailCos) * kPuddleDetailScale + kPuddleDetailShift;
    float n  = lerp(PuddleNoise(p), PuddleNoise(q), kPuddleDetailWeight);
    return saturate((n - gPuddleShape.y) * gPuddleShape.z);
}

// Наклон ряби одной сетки ячеек (dh/dx, dh/dy в мире): в ячейке - капля со своей
// точкой падения и фазой, кольцо расходится и гаснет за период. Профиль кольца
// sin(pi x) (1 + cos(pi x)) / 2 по x от -1 до 1 гладко уходит в ноль на краях
float2 RippleSlope(float2 p, float time, float seed) {
    float2 cell   = floor(p);
    float2 local  = p - cell;
    float h1      = PuddleHash(cell + seed);
    float h2      = PuddleHash(cell.yx - seed);
    float2 center = kRippleMargin + (1.0 - 2.0 * kRippleMargin) * float2(h1, h2);
    float phase   = frac(time * gPuddleRipple.z + h1 + h2);
    float2 d      = local - center;
    float r       = length(d);
    float x       = (r - phase * kRippleRadius) / kRippleWidth;
    if (abs(x) >= 1.0 || r < 0.000001) {
        return float2(0.0, 0.0);
    }
    float fade = (1.0 - phase) * (1.0 - phase);
    return d / r * (fade * 0.5 * (cos(kPi * x) + cos(2.0 * kPi * x)));
}

// Нормаль вида лужи с рябью от капель (две сетки со сдвигом), рябь - по маске
float3 PuddleNormal(float3 normal, float2 world, float puddle) {
    if (gPuddleRipple.x <= 0.0 || puddle <= 0.0) {
        return normal;
    }
    float2 p     = world * gPuddleRipple.y;
    float time   = gFrameTime.x;
    float2 slope = RippleSlope(p, time, 0.0) + RippleSlope(p + kRippleGridShift, time + kRipplePhaseShift, kRippleSeed);
    slope *= gPuddleRipple.x * puddle;
    return normalize(normal - MulRow(float4(slope, 0.0, 0.0), gView).xyz);
}
#endif

// Позиция считается тем же выражением, что у Scene3D: прозрачное поверх G-буфера
// проверяет глубину по ней
GVSOut GVertex(float3 pos, float3 normalIn, float4 diffuse, bool fog) {
    GVSOut o;
    float4 viewPos = MulRow(MulRow(float4(pos, 1.0), gWorld), gView);
    o.pos          = RhiPosition(MulRow(viewPos, gProj));
    o.normal       = float4(MulRow(MulRow(float4(normalIn, 0.0), gWorld), gView).xyz, 0.0);
    o.view         = float4(viewPos.xyz, fog ? 1.0 : 0.0);
    o.diffuse      = diffuse;
    o.uv0          = float2(0.0, 0.0);
    o.uv1          = float2(0.0, 0.0);
    o.uv2          = float2(0.0, 0.0);
    o.uv3          = float2(0.0, 0.0);
    return o;
}

float4 VertexColor(float4 color) {
#if RHI_GL
    return color.bgra;
#else
    return color;
#endif
}

[shader("vertex")]
GVSOut VSGColor(VSColorIn i) {
    GVSOut o = GVertex(i.pos, float3(0.0, 0.0, 0.0), VertexColor(i.diffuse), gMatParams.y != 0.0);
    o.uv0    = i.uv0;
    return o;
}

[shader("vertex")]
GVSOut VSGMesh(VSMeshIn i) {
    GVSOut o = GVertex(i.pos, i.normal, float4(1.0, 1.0, 1.0, 1.0), (gObjectFlags.w & 1) != 0);
    o.uv0    = VisibleUv(i.uv0, 0);
    o.uv1    = VisibleUv(i.uv1, 1);
    o.uv2    = VisibleUv(i.uv2, 2);
    o.uv3    = VisibleUv(i.uv3, 3);
    return o;
}

[shader("vertex")]
GVSOut VSGMeshAnimated(VSMeshIn i) {
    GVSOut o = GVertex(i.pos, i.normal, float4(1.0, 1.0, 1.0, 1.0), (gObjectFlags.w & 1) != 0);
    o.uv0    = VisibleUv(AnimateUv(i.uv0, 0, i.pos), 0);
    o.uv1    = VisibleUv(AnimateUv(i.uv1, 1, i.pos), 1);
    o.uv2    = VisibleUv(AnimateUv(i.uv2, 2, i.pos), 2);
    o.uv3    = VisibleUv(AnimateUv(i.uv3, 3, i.pos), 3);
    return o;
}

[shader("vertex")]
GVSOut VSGMeshColor(VSMeshColorIn i) {
    float3 normal = IsFoliage() ? DecodeOctahedron(i.uv1) : float3(0.0, 0.0, 0.0);
    GVSOut o      = GVertex(i.pos, normal, VertexColor(i.diffuse), (gObjectFlags.w & 1) != 0);
    o.uv0    = VisibleUv(i.uv0, 0);
    o.uv1    = VisibleUv(i.uv1, 1);
    o.uv2    = VisibleUv(i.uv2, 2);
    o.uv3    = VisibleUv(i.uv3, 3);
    return o;
}

[shader("vertex")]
GVSOut VSGMeshColorAnimated(VSMeshColorIn i) {
    GVSOut o = GVertex(i.pos, float3(0.0, 0.0, 0.0), VertexColor(i.diffuse), (gObjectFlags.w & 1) != 0);
    o.uv0    = VisibleUv(AnimateUv(i.uv0, 0, i.pos), 0);
    o.uv1    = VisibleUv(AnimateUv(i.uv1, 1, i.pos), 1);
    o.uv2    = VisibleUv(AnimateUv(i.uv2, 2, i.pos), 2);
    o.uv3    = VisibleUv(AnimateUv(i.uv3, 3, i.pos), 3);
    return o;
}

float4 GammaTexel(float4 t, bool fromView) {
    return fromView ? float4(LinearToSrgb(t.rgb), t.a) : t;
}

float2 GSelectUv(GVSOut i, int index) {
    float2 uv;
    if (index == 1) {
        uv = i.uv1;
    } else if (index == 2) {
        uv = i.uv2;
    } else if (index == 3) {
        uv = i.uv3;
    } else {
        uv = i.uv0;
    }
    return uv;
}

// Нормаль октаэдром в [0, 1]
float2 EncodeOctahedron(float3 n) {
    n /= abs(n.x) + abs(n.y) + abs(n.z);
    float2 e = n.xy;
    if (n.z < 0.0) {
        e = (1.0 - abs(n.yx)) * float2(n.x >= 0.0 ? 1.0 : -1.0, n.y >= 0.0 ? 1.0 : -1.0);
    }
    return e * 0.5 + 0.5;
}

#if SCENE_SURFACE == SCENE_SURFACE_PUDDLES
// Нормаль знаковым октаэдром с осью y вида (DecodeUpOctahedron)
float2 EncodeUpOctahedron(float3 n) {
    n = n.xzy / (abs(n.x) + abs(n.y) + abs(n.z));
    float2 e = n.xy;
    if (n.z < 0.0) {
        e = (1.0 - abs(n.yx)) * float2(n.x >= 0.0 ? 1.0 : -1.0, n.y >= 0.0 ? 1.0 : -1.0);
    }
    return e;
}
#endif

struct GOut {
    float4 albedo : SV_Target0;
    float4 normal : SV_Target1;
    float4 fog : SV_Target2;
    float4 light : SV_Target3;
};

// Доля цвета без тумана
float ViewFog(GVSOut i) {
    float fog = 1.0;
    if (i.view.w != 0.0) {
        fog = saturate((gFogRange.y - abs(i.view.z)) / (gFogRange.y - gFogRange.x));
    }
    return fog;
}

// Нормаль вида к камере: разворачивается только нормаль, почти противоположная
// геометрической (по производным позиции, всегда к камере), - обратная сторона
// плоской грани. Сглаженные нормали под скользящим углом (протектор колёс,
// листва) остаются как в данных: их разворот даёт пятна изнанки
float3 FacingNormal(float3 normal, float3 viewPos) {
    float3 geometric = normalize(cross(ddx(viewPos), ddy(viewPos)));
    if (dot(geometric, viewPos) > 0.0) {
        geometric = -geometric;
    }
    float len = length(normal);
    normal    = len > 0.000001 ? normal / len : float3(0.0, 0.0, -1.0);
    return dot(normal, geometric) < -0.9 ? -normal : normal;
}

// Результат стадий в гамме: c1 и c0 - при D = цвет материала и D = 0, base - при
// D = фоновый свет вершины (у неосвещаемого - цвет вершины)
struct GStages {
    float4 c1;
    float4 c0;
    float4 base;
#if SCENE_SURFACE == SCENE_SURFACE_WATER
    // Остаток отражения воды ярче 1 с весом слоя, линейный
    float3 excess;
#endif
};

GOut GResult(GVSOut i, GStages s, float3 normal, bool lit, bool specular) {
    GOut o;
    float3 albedo = lit ? max(SrgbToLinear(saturate(s.c1.rgb)) - SrgbToLinear(saturate(s.c0.rgb)), 0.0) : float3(0.0, 0.0, 0.0);
    // Степень блика 1..256 по логарифму
    float power    = clamp(log2(max(gMatParams.x, 1.0)) / 8.0, 0.0, 1.0);
    bool wet       = IsWet();
    float strength = lit && specular ? saturate(gMatSpecular.r) : 0.0;
#if SCENE_SURFACE == SCENE_SURFACE_PUDDLES
    if (wet) {
        float3 world = ViewToWorldPosition(i.view.xyz);
        float puddle = PuddleMask(world.xy);
        albedo *= lerp(1.0, gPuddleShape.w, puddle);
        normal = PuddleNormal(normal, world.xy, puddle);
        power  = puddle;
    }
#elif SCENE_SURFACE == SCENE_SURFACE_WATER
    power = -1.0 - power;
#endif
    o.albedo       = float4(albedo, wet ? saturate(gTextureFactor.a) : strength);
    int set        = (gObjectFlags.x >> kObjectLightSetShift) & kGBufferSetMask;
    int kind       = lit ? (IsFoliage() ? kGBufferFoliage : kGBufferLit) : 0;
    o.normal       = float4(EncodeOctahedron(normal), power, lit ? float(kind + (set << kGBufferSetShift) + (wet ? kGBufferWet : 0)) : 0.0);
#if SCENE_SURFACE == SCENE_SURFACE_PUDDLES
    if (wet) {
        o.normal.xyz = float3(EncodeUpOctahedron(normal), kGBufferUpNormal + power);
    }
#endif
    o.fog       = float4(gFogColor.rgb, ViewFog(i));
    o.light     = float4(SrgbToLinear(saturate(s.base.rgb)), 1.0);
#if SCENE_SURFACE == SCENE_SURFACE_WATER
    o.light.rgb += s.excess;
#endif
    return o;
}

// --- D3D11: стадии из констант

float4 StagesFromConstants(float4 diffuse, float4 t0, float4 t1, float4 t2, float4 t3) {
    float4 current = diffuse;
    if (gStageOp[0].x > 1) {
        current = StageFromConstants(0, current, t0, diffuse);
        if (gStageOp[1].x > 1) {
            current = StageFromConstants(1, current, t1, diffuse);
            if (gStageOp[2].x > 1) {
                current = StageFromConstants(2, current, t2, diffuse);
                if (gStageOp[3].x > 1) {
                    current = StageFromConstants(3, current, t3, diffuse);
                }
            }
        }
    }
    return current;
}

// Фоновый свет вершины D3D7 освещаемого материала; у листвы - тон на фоновый
// свет области
float4 AmbientDiffuse(float4 litDiffuse) {
    if (IsFoliage()) {
        return float4(saturate(litDiffuse.rgb * gAmbient.rgb), litDiffuse.a);
    }
    return float4(saturate(gMatEmissive.rgb + gMatAmbient.rgb * gAmbient.rgb), litDiffuse.a);
}

// Нормаль листвы - сглаженная сфера кроны: обратная сторона остаётся обратной
float3 FoliageNormal(float3 normal) {
    float len = length(normal);
    return len > 0.000001 ? normal / len : float3(0.0, 0.0, -1.0);
}

float3 GNormal(GVSOut i) {
    return IsFoliage() ? FoliageNormal(i.normal.xyz) : FacingNormal(i.normal.xyz, i.view.xyz);
}

// Цвет освещаемого для прямого света: у листвы - тон вершины
float4 GLitDiffuse(GVSOut i) {
    return IsFoliage() ? i.diffuse : gMatDiffuse;
}

// Стадии трижды; litDiffuse - цвет материала освещаемого
GStages ShadeStages(GVSOut i, float4 litDiffuse, bool lit) {
    bool views   = (gObjectFlags.x & kObjectLinearTextures) == 0;
    float4 white = float4(1.0, 1.0, 1.0, 1.0);
    float4 r0    = RHI_SAMPLE(tex0, GSelectUv(i, gStageArg[0].z));
#if SCENE_BACKDROP
    float2 dropUv = GSelectUv(i, gStageArg[0].z);
    float2 dropDx = ddx(dropUv);
    float2 dropDy = ddy(dropUv);
#endif
    float4 r1    = RHI_SAMPLE(tex1, GSelectUv(i, gStageArg[1].z) + BumpOffsetFromConstants(0, r0));
#if SCENE_BACKDROP
    if ((gMatFlags.w & 256) != 0 && r0.a > 0.0) {
        r1 = BackdropTexel(i.pos.xy, DropSlope(dropUv, dropDx, dropDy));
    }
#endif
    float4 r2    = RHI_SAMPLE(tex2, GSelectUv(i, gStageArg[2].z) + BumpOffsetFromConstants(1, r1));
    float4 r3    = RHI_SAMPLE(tex3, GSelectUv(i, gStageArg[3].z) + BumpOffsetFromConstants(2, r2));
    float4 t0    = gStageArg[0].w == 0 ? white : WithoutEnvironment(GammaTexel(r0, views && gStageOp[0].x != 22), 0);
    float4 t1    = gStageArg[1].w == 0 ? white : WithoutEnvironment(GammaTexel(r1, views && gStageOp[1].x != 22), 1);
    float4 t2    = gStageArg[2].w == 0 ? white : WithoutEnvironment(GammaTexel(r2, views && gStageOp[2].x != 22), 2);
    float4 t3    = gStageArg[3].w == 0 ? white : WithoutEnvironment(GammaTexel(r3, views && gStageOp[3].x != 22), 3);
#if SCENE_SURFACE == SCENE_SURFACE_WATER
    float3 excess = float3(0.0, 0.0, 0.0);
    ApplyWaterTexel(i, r0, r1, r2, t1, t2, t3, excess);
#endif
    GStages s;
    s.c1   = StagesFromConstants(lit ? litDiffuse : i.diffuse, t0, t1, t2, t3);
    s.c0   = s.c1;
    s.base = s.c1;
#if SCENE_SURFACE == SCENE_SURFACE_WATER
    s.excess = excess;
#endif
    if (lit) {
        s.c0   = StagesFromConstants(float4(0.0, 0.0, 0.0, litDiffuse.a), t0, t1, t2, t3);
        s.base = StagesFromConstants(AmbientDiffuse(litDiffuse), t0, t1, t2, t3);
    }
    if (gMatFlags.z != 0 && s.c1.a <= gAlphaRef.x) {
        discard;
    }
    return s;
}

[shader("fragment")]
GOut PSGBuffer(GVSOut i) {
    bool lit = (gObjectFlags.x & kObjectLit) != 0;
    return GResult(i, ShadeStages(i, GLitDiffuse(i), lit), GNormal(i), lit, (gObjectFlags.x & kObjectSpecular) != 0);
}

// --- GL: вариант под состояние стадий (константы специализации Scene3D.slang)

#if RHI_GL
float4 VariantStages(float4 diffuse, float4 t0, float4 t1, float4 t2, float4 t3) {
    float4 current = diffuse;
    float4 factor  = gTextureFactor;
    if (STAGES > 0) {
        current = Stage(S0_COLOR_OP, S0_COLOR_ARG1, S0_COLOR_ARG2, S0_ALPHA_OP, S0_ALPHA_ARG1, S0_ALPHA_ARG2, current, t0, diffuse, factor);
    }
    if (STAGES > 1) {
        current = Stage(S1_COLOR_OP, S1_COLOR_ARG1, S1_COLOR_ARG2, S1_ALPHA_OP, S1_ALPHA_ARG1, S1_ALPHA_ARG2, current, t1, diffuse, factor);
    }
    if (STAGES > 2) {
        current = Stage(S2_COLOR_OP, S2_COLOR_ARG1, S2_COLOR_ARG2, S2_ALPHA_OP, S2_ALPHA_ARG1, S2_ALPHA_ARG2, current, t2, diffuse, factor);
    }
    if (STAGES > 3) {
        current = Stage(S3_COLOR_OP, S3_COLOR_ARG1, S3_COLOR_ARG2, S3_ALPHA_OP, S3_ALPHA_ARG1, S3_ALPHA_ARG2, current, t3, diffuse, factor);
    }
    return current;
}

#if SCENE_SURFACE == SCENE_SURFACE_WATER
// Слой окружения воды по состоянию стадий варианта
void ApplyWaterTexelVariant(GVSOut i, float3 geometric, float4 r0, float4 r1, float4 r2, inout float4 t1, inout float4 t2, inout float4 t3, inout float3 excess) {
    if (gWaterProbe.w < 0.0) {
        return;
    }
    int stage    = (gObjectFlags.x >> kObjectEnvStageShift) & kObjectEnvStageMask;
    float2 bump1 = float2(0.0, 0.0);
    float2 bump2 = float2(0.0, 0.0);
    float2 bump3 = float2(0.0, 0.0);
    if (S0_COLOR_OP == 22) {
        if (S0_TEX != 0) {
            bump1 = BumpOffset(BumpMatrix(0), r0);
        }
    }
    if (S1_COLOR_OP == 22) {
        if (S1_TEX != 0) {
            bump2 = BumpOffset(BumpMatrix(1), r1);
        }
    }
    if (S2_COLOR_OP == 22) {
        if (S2_TEX != 0) {
            bump3 = BumpOffset(BumpMatrix(2), r2);
        }
    }
    if (STAGES > 1) {
        if (S1_TEX != 0) {
            if (stage == 1) {
                t1 = WaterTexel(i, geometric, t1, bump1, excess);
            }
        }
    }
    if (STAGES > 2) {
        if (S2_TEX != 0) {
            if (stage == 2) {
                t2 = WaterTexel(i, geometric, t2, bump2, excess);
            }
        }
    }
    if (STAGES > 3) {
        if (S3_TEX != 0) {
            if (stage == 3) {
                t3 = WaterTexel(i, geometric, t3, bump3, excess);
            }
        }
    }
}
#endif

GStages ShadeStagesVariant(GVSOut i, float4 litDiffuse, bool lit) {
    bool views   = (gObjectFlags.x & kObjectLinearTextures) == 0;
    float4 white = float4(1.0, 1.0, 1.0, 1.0);
#if SCENE_SURFACE == SCENE_SURFACE_WATER
    // Производные - до discard
    float3 geometric = cross(ddx(i.view.xyz), ddy(i.view.xyz));
#endif
    float4 r0    = white;
    float4 r1    = white;
    float4 r2    = white;
    float4 r3    = white;
    if (STAGES > 0) {
        if (S0_TEX != 0) {
            r0 = tex0.Sample(GSelectUv(i, S0_UV));
        }
    }
    if (STAGES > 1) {
        if (S1_TEX != 0) {
            float2 uv = GSelectUv(i, S1_UV);
            if (S0_COLOR_OP == 22) {
                if (S0_TEX != 0) {
                    uv += BumpOffset(BumpMatrix(0), r0);
                }
            }
#if SCENE_BACKDROP
            if (BACKDROP != 0) {
                float2 dropUv = GSelectUv(i, S0_UV);
                float2 dropDx = ddx(dropUv);
                float2 dropDy = ddy(dropUv);
                if (r0.a > 0.0) {
                    r1 = BackdropTexel(i.pos.xy, DropSlope(dropUv, dropDx, dropDy));
                }
            } else {
                r1 = tex1.Sample(uv);
            }
#else
            r1 = tex1.Sample(uv);
#endif
        }
    }
    if (STAGES > 2) {
        if (S2_TEX != 0) {
            float2 uv = GSelectUv(i, S2_UV);
            if (S1_COLOR_OP == 22) {
                if (S1_TEX != 0) {
                    uv += BumpOffset(BumpMatrix(1), r1);
                }
            }
            r2 = tex2.Sample(uv);
        }
    }
    if (STAGES > 3) {
        if (S3_TEX != 0) {
            float2 uv = GSelectUv(i, S3_UV);
            if (S2_COLOR_OP == 22) {
                if (S2_TEX != 0) {
                    uv += BumpOffset(BumpMatrix(2), r2);
                }
            }
            r3 = tex3.Sample(uv);
        }
    }
    if (STAGES > 0) {
        if (S0_TEX == 2) {
            if (r0.a < 0.5) {
                discard;
            }
        }
    }
    if (STAGES > 1) {
        if (S1_TEX == 2) {
            if (r1.a < 0.5) {
                discard;
            }
        }
    }
    if (STAGES > 2) {
        if (S2_TEX == 2) {
            if (r2.a < 0.5) {
                discard;
            }
        }
    }
    if (STAGES > 3) {
        if (S3_TEX == 2) {
            if (r3.a < 0.5) {
                discard;
            }
        }
    }
    float4 t0 = WithoutEnvironment(GammaTexel(r0, views && S0_COLOR_OP != 22), 0);
    float4 t1 = WithoutEnvironment(GammaTexel(r1, views && S1_COLOR_OP != 22), 1);
    float4 t2 = WithoutEnvironment(GammaTexel(r2, views && S2_COLOR_OP != 22), 2);
    float4 t3 = WithoutEnvironment(GammaTexel(r3, views), 3);
#if SCENE_SURFACE == SCENE_SURFACE_WATER
    float3 excess = float3(0.0, 0.0, 0.0);
    ApplyWaterTexelVariant(i, geometric, r0, r1, r2, t1, t2, t3, excess);
#endif
    GStages s;
    s.c1   = VariantStages(lit ? litDiffuse : i.diffuse, t0, t1, t2, t3);
    s.c0   = s.c1;
    s.base = s.c1;
#if SCENE_SURFACE == SCENE_SURFACE_WATER
    s.excess = excess;
#endif
    if (lit) {
        s.c0   = VariantStages(float4(0.0, 0.0, 0.0, litDiffuse.a), t0, t1, t2, t3);
        s.base = VariantStages(AmbientDiffuse(litDiffuse), t0, t1, t2, t3);
    }
    if (ALPHA_TEST != 0) {
        if (s.c1.a <= gAlphaRef.x) {
            discard;
        }
    }
    return s;
}

[shader("fragment")]
GOut PSGBufferVariant(GVSOut i) {
    bool lit = (gObjectFlags.x & kObjectLit) != 0;
    return GResult(i, ShadeStagesVariant(i, GLitDiffuse(i), lit), GNormal(i), lit, (gObjectFlags.x & kObjectSpecular) != 0);
}
#endif
