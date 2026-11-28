// Размытое отражение по экрану у шероховатых поверхностей. Резкий проход
// (PSSsrTrace) пишет у отражающих пикселей, которым нужно размытие, tex12 (rgb - цвет
// попадания из мипа 0 копии на уверенность, a - уверенность) и tex13 (r - 1: пиксель
// прослежен, g - путь луча в долях дальности на уверенность), с мипами. Сбор -
// нормированная свёртка: выборки по эллипсу лепестка с весами Гаусса, плоскости и
// нормали делятся на сумму тех же весов у прослеженных, поэтому край мокрого и
// соседние поверхности не разбавляют уверенность, а машина перед мокрой дорогой не
// подмешивает в неё своё. Размывается всё отражение вместе с уверенностью: край
// отражённого силуэта плавно уходит в куб. Радиус - конус лепестка на пути луча,
// видимый с глубины мнимого изображения за поверхностью. Подключается после
// объявления tex1 (G-буфер), DeferredLighting.slang, EnvReflection.slang и
// ScreenReflection.slang. Константы blur - как rhi::DeferredReflectConstants::ssrBlur

RHI_TEXTURE2D(tex12, 12);
RHI_TEXTURE2D(tex13, 13);

// До kSsrSharpStart шероховатости отражение по экрану - резкий путь (марш в самом
// проходе: почти зеркало лужи и лака не теряет чёткости), с kSsrSharpEnd - сбор,
// между ними - смесь
static const float kSsrSharpStart = 0.06;
static const float kSsrSharpEnd   = 0.1;
static const int kSsrBlurTaps     = 16;
// Выборки - до стольких отклонений Гаусса
static const float kSsrBlurReach = 2.0;
// Путь луча окрестности - по уровням мипа прослеженного от kSsrTravelLod через
// kSsrTravelLodStep, вес каждого следующего - kSsrTravelCoarseWeight от прежнего: у
// промаха своего пути нет, а радиус не должен скакать на краю силуэта
static const float kSsrTravelLod          = 3.0;
static const float kSsrTravelLodStep      = 2.0;
static const int kSsrTravelLevels         = 3;
static const float kSsrTravelCoarseWeight = 0.0625;
// Сбор не идёт, только если попаданий нет и на грубом уровне (вес в сумме мал)
static const float kSsrTravelEpsilon = 0.000001;
// Нужное размытие больше предела во столько раз - уверенность уступает кубу
static const float kSsrBlurOvershoot = 2.0;
// Выборка дальше от плоскости пикселя (м плюс доля глубины) - другая поверхность
static const float kSsrBlurPlaneBase = 0.1;
static const float kSsrBlurPlanePerZ = 0.02;
// Вес по нормали выборки растёт от этого косинуса с нормалью пикселя до 1
static const float kSsrBlurNormalMin = 0.8;
static const float kSsrGoldenAngle   = 2.39996323;
static const float kSsrPi            = 3.14159265;
static const float kSsrBlurEpsilon   = 0.0001;

// Доля сбора в отражении по экрану: 0 - только резкий путь
float SsrBlurShare(float roughness, float4 blur) {
    return blur.w > 0.0 ? smoothstep(kSsrSharpStart, kSsrSharpEnd, roughness) : 0.0;
}

// Пиксель цели копии и глубина вида -> точка вида копии
float3 SsrScreenToView(float2 px, float z, SsrSource s) {
    float2 ndc = (px - s.viewport.xy) * s.viewport.zw * 2.0 - 1.0;
    ndc.y      = -ndc.y;
    return float3((ndc.x - s.projection.z) * z / s.projection.x, (ndc.y - s.projection.w) * z / s.projection.y, z);
}

// Размытое отражение пикселя px (пиксель цели, центр) с точкой вида pos и нормалью
// normal: rgb - цвет на уверенность, a - уверенность. wet - класс поверхности
// (мокрое или краска), stretch - вытягивание лепестка по вертикали экрана
float4 SsrGather(float2 px, float3 pos, float3 normal, bool wet, float roughness, float stretch, float jitter, float4 blur, SsrSource s) {
    float4 none = float4(0.0, 0.0, 0.0, 0.0);
    float2 size = s.target.xy;
    float2 uv   = px / size;
    // Путь окрестности - по нескольким уровням сразу, тонкий с наибольшим весом: где
    // в тонком попаданий нет, путь плавно берётся из грубых. Отсечение по одному
    // уровню резало размытый край по квадратам его текселей
    float hits   = 0.0;
    float travel = 0.0;
    float weight = 1.0;
    for (int level = 0; level < kSsrTravelLevels; level++) {
        float lod = min(kSsrTravelLod + float(level) * kSsrTravelLodStep, blur.y);
        hits += RHI_SAMPLE_LEVEL(tex12, uv, lod).a * weight;
        travel += RHI_SAMPLE_LEVEL(tex13, uv, lod).g * weight;
        weight *= kSsrTravelCoarseWeight;
    }
    if (hits <= kSsrTravelEpsilon) {
        return none;
    }
    travel = travel / hits * s.params.z;
    float dist   = max(length(pos), kSsrNearZ);
    float pixels = travel * s.fade.y * SsrPixelsPerMeter(pos.z * (dist + travel) / dist, s);
    float2 sigma = ReflectLobe(roughness, stretch) * pixels;
    float need   = max(sigma.x, sigma.y);
    float limit  = blur.x * kSsrBlurOvershoot;
    float keep   = need > limit ? limit / need : 1.0;
    sigma        = min(sigma, float2(blur.x, blur.x));
    float2 reach = sigma * kSsrBlurReach;
    // Уровень мипа - по шагу выборок вдоль длинной оси эллипса в текселях
    // прослеженного: по среднему шагу вытянутый эллипс повторял предмет копиями
    float spacing   = sqrt(kSsrPi / float(kSsrBlurTaps)) * max(reach.x, reach.y) / blur.z;
    float lod       = clamp(log2(max(spacing, 1.0)), 0.0, blur.y);
    float2 lo       = s.viewport.xy;
    float2 hi       = s.viewport.xy + 1.0 / s.viewport.zw;
    float tolerance = kSsrBlurPlaneBase + kSsrBlurPlanePerZ * pos.z;
    float turn      = jitter * 2.0 * kSsrPi;
    float4 sum      = none;
    float total     = 0.0;
    for (int k = 0; k < kSsrBlurTaps; k++) {
        // Точки Фогеля: плотность по диску ровная, share - доля площади внутри точки
        float share = (float(k) + 0.5) / float(kSsrBlurTaps);
        float angle = float(k) * kSsrGoldenAngle + turn;
        float2 q    = px + float2(cos(angle), sin(angle)) * (sqrt(share) * reach);
        if (q.x < lo.x || q.y < lo.y || q.x >= hi.x || q.y >= hi.y) {
            continue;
        }
        float2 qi   = floor(q) + 0.5;
        float4 g1   = RHI_FETCH(tex1, qi.x, qi.y);
        int encoded = int(g1.a + 0.5);
        if ((encoded & kGBufferKindMask) != kGBufferLit || ((encoded & kGBufferWet) != 0) != wet) {
            continue;
        }
        float3 p     = SsrScreenToView(qi, SsrSceneDepth(qi), s);
        float plane  = saturate(1.0 - abs(dot(normal, p - pos)) / tolerance);
        float facing = saturate((dot(normal, GBufferNormal(g1)) - kSsrBlurNormalMin) / (1.0 - kSsrBlurNormalMin));
        float w      = exp(-0.5 * kSsrBlurReach * kSsrBlurReach * share) * plane * facing;
        float2 tuv   = q / size;
        sum += RHI_SAMPLE_LEVEL(tex12, tuv, lod) * w;
        total += RHI_SAMPLE_LEVEL(tex13, tuv, lod).r * w;
    }
    if (total <= kSsrBlurEpsilon) {
        return none;
    }
    return sum * (keep / total);
}
