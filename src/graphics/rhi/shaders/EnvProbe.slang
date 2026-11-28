// Куб окружения. Перенос: грань, снятая видом без побочных эффектов программами
// прямого пути (цвет в гамме), - в грань куба граней в линейном пространстве, в
// альфу - расстояние от точки съёмки до поверхности по глубине грани (коррекция
// параллакса по глубине куба, закрытие огней куба; небо - kEnvSkyDistance). Огней
// в кубе нет: их отражение считается отдельно, по их позициям.
// Префильтр: уровень куба чтения - свёртка куба граней с лепестком GGX
// шероховатости уровня (выборка по значимости, уровень мипа выборки - по её
// плотности, чтобы редкие выборки не давали пятен). Раскладка констант
// префильтра - rhi::EnvFilterConstants.
// Дальний куб - тот же снимок без того, что ближе начала дальнего слоя: разделение
// оставляет цвет на покрытие (покрытие - в альфе), мипы его усредняют, заполнение
// закрывает дыры уровня 0 цветом грубых уровней по покрытию (push-pull); где дали нет
// нигде рядом (тоннель), остаётся куб граней
#include "Common.slang"
#include "EnvReflection.slang"

struct VSOut {
    float4 pos : SV_Position;
    float2 uv : TEXCOORD0;
};

cbuffer EnvFilter : register(b0) {
    // x - грань, y - выборок на тексель (0 - копия уровня)
    int4 gFilterFace;
    // x - уровень результата, y - его шероховатость, z - телесный угол текселя уровня
    // 0 куба граней, w - наибольший уровень куба граней
    float4 gFilterParams;
    // Перенос: _33, _43 проекции грани
    float4 gTransferDepth;
    // Разделение дальнего куба: x - начало дальнего слоя, м; y - 1 / ширина мягкой
    // границы перед ним, 1 / м
    float4 gFarSplit;
};

RHI_TEXTURE2D(tex0, 0);
RHI_TEXTURE_CUBE(tex1, 1);
RHI_TEXTURE2D_FLOAT(tex2, 2);
RHI_TEXTURE_CUBE(tex3, 3);

static const float kPi = 3.14159265;
// Шаг второй координаты выборок: дробная часть золотого сечения
static const float kGoldenStep = 0.618034;
// Поправка уровня выборки: выборка накрывает соседей своего текселя
static const float kFilterLodBias = 1.0;
// EnvProbe::kMaxFilterSamples
static const int kMaxFilterSamples = 128;
// Расстояние до неба и всего за дальней плоскостью грани, м (в пределах fp16)
static const float kEnvSkyDistance = 10000.0;

// Расстояние от точки съёмки до поверхности грани по её глубине depth в точке uv
float EnvFaceDistance(float depth, float2 uv) {
    if (depth >= 1.0) {
        return kEnvSkyDistance;
    }
    float2 st = uv * 2.0 - 1.0;
    float z   = gTransferDepth.y / (depth - gTransferDepth.x);
    return clamp(z * sqrt(1.0 + dot(st, st)), 0.0, kEnvSkyDistance);
}

// tex0 - цвет грани, tex2 - её глубина. Грань - 90 градусов: на краю st = 1
[shader("fragment")]
float4 PSEnvTransfer(VSOut i) : SV_Target {
    float distance = EnvFaceDistance(RHI_SAMPLE(tex2, i.uv), i.uv);
    return float4(SrgbToLinear(RHI_SAMPLE(tex0, i.uv).rgb), distance);
}

[shader("fragment")]
float4 PSEnvFilter(VSOut i) : SV_Target {
    float2 st     = float2(i.uv.x * 2.0 - 1.0, 1.0 - i.uv.y * 2.0);
    float3 normal = normalize(EnvFaceDirection(gFilterFace.x, st));
    int samples   = gFilterFace.y;
    // Копия уровня несёт и расстояние в альфе
    if (samples <= 0) {
        return RHI_SAMPLE_LEVEL(tex1, normal, gFilterParams.x);
    }
    float alpha   = max(gFilterParams.y, 0.001);
    float alpha2  = alpha * alpha;
    float3 helper = abs(normal.y) < 0.999 ? float3(0.0, 1.0, 0.0) : float3(1.0, 0.0, 0.0);
    float3 tangent   = normalize(cross(helper, normal));
    float3 bitangent = cross(normal, tangent);
    float3 sum       = float3(0.0, 0.0, 0.0);
    float weight     = 0.0;
    for (int k = 0; k < kMaxFilterSamples; k++) {
        if (k >= samples) {
            break;
        }
        float2 xi      = float2((float(k) + 0.5) / float(samples), frac(float(k) * kGoldenStep));
        float phi      = 2.0 * kPi * xi.y;
        float cosTheta = sqrt((1.0 - xi.x) / (1.0 + (alpha2 - 1.0) * xi.x));
        float sinTheta = sqrt(saturate(1.0 - cosTheta * cosTheta));
        float3 halfway = normalize(tangent * (sinTheta * cos(phi)) + bitangent * (sinTheta * sin(phi)) + normal * cosTheta);
        // Взгляд по нормали: свет - отражение нормали относительно половинного вектора
        float3 light = 2.0 * dot(normal, halfway) * halfway - normal;
        float nl     = dot(normal, light);
        if (nl > 0.0) {
            float nh    = saturate(cosTheta);
            float d     = nh * nh * (alpha2 - 1.0) + 1.0;
            float ndf   = alpha2 / (kPi * d * d);
            float pdf   = max(ndf * 0.25, 0.000001);
            float solid = 1.0 / (float(samples) * pdf);
            float lod   = clamp(0.5 * log2(solid / gFilterParams.z) + kFilterLodBias, 0.0, gFilterParams.w);
            sum += RHI_SAMPLE_LEVEL(tex1, light, lod).rgb * nl;
            weight += nl;
        }
    }
    return float4(weight > 0.0 ? sum / weight : RHI_SAMPLE_LEVEL(tex1, normal, gFilterParams.x).rgb, 1.0);
}

// Направление на середину текселя цели грани gFilterFace.x
float3 EnvTargetDirection(float2 uv) {
    float2 st = float2(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0);
    return normalize(EnvFaceDirection(gFilterFace.x, st));
}

// tex1 - куб граней: цвет на покрытие и покрытие (поверхность не ближе начала
// дальнего слоя; перед ним - мягкая граница, иначе предмет у границы появлялся бы в
// дальнем кубе скачком при смене куба)
[shader("fragment")]
float4 PSEnvFarSplit(VSOut i) : SV_Target {
    float4 texel   = RHI_SAMPLE_LEVEL(tex1, EnvTargetDirection(i.uv), 0.0);
    float coverage = saturate(1.0 - (gFarSplit.x - texel.a) * gFarSplit.y);
    return float4(texel.rgb * coverage, coverage);
}

// Грубых уровней заполнения не больше этого (сторона 512 - 9)
static const int kEnvFarFillLevels = 10;
// Покрытие грубого текселя меньше этого - дали в нём нет
static const float kEnvFarFillMin = 0.001;
// Грубый тексель с покрытием от 1 / этого закрывает дыру целиком: даль в нём есть,
// пусть и не на всей площади
static const float kEnvFarFillGain = 4.0;

// tex1 - разделение с мипами, tex3 - куб граней. Недостающая доля покрытия уровня 0
// добирается средним цветом дали грубых уровней, от тонких к грубым; остаток - куб
// граней
[shader("fragment")]
float4 PSEnvFarFill(VSOut i) : SV_Target {
    float3 dir = EnvTargetDirection(i.uv);
    float4 sum = RHI_SAMPLE_LEVEL(tex1, dir, 0.0);
    for (int level = 1; level <= kEnvFarFillLevels; level++) {
        if (float(level) > gFilterParams.w || sum.a >= 1.0) {
            break;
        }
        float4 coarse = RHI_SAMPLE_LEVEL(tex1, dir, float(level));
        if (coarse.a > kEnvFarFillMin) {
            float share = (1.0 - sum.a) * saturate(coarse.a * kEnvFarFillGain);
            sum += float4(coarse.rgb / coarse.a, 1.0) * share;
        }
    }
    float3 whole = RHI_SAMPLE_LEVEL(tex3, dir, 0.0).rgb;
    return float4(sum.rgb + whole * saturate(1.0 - sum.a), 1.0);
}
