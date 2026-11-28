// Отражения окружения после прохода света и тумана: += в цель света у освещаемых
// точек с отражающей поверхностью (ReflectSurface.slang): мокрое и лужи, краска
// машин. Уровень мипа куба - по шероховатости поверхности, направление выборки - с
// коррекцией параллакса посредником, промах коррекции - дальний куб; у влажного
// асфальта отражение вытянуто по вертикали экрана. К кубу прибавляются огни куба (блок EnvReflectLights) тем же
// лепестком - в самом кубе их нет, пятно в нём дробилось бы мипами и выборками
// префильтра и вытягивания. Поверх куба - отражение по экрану из копии цели света: у почти
// зеркала - марш прямо здесь, у шероховатого - сбор размытого результата резкого
// прохода PSSsrTrace (ScreenReflectionBlur.slang); куб остаётся там, где оно не
// попало или не уверено. Отражение туманится долей без тумана пикселя. Раскладка
// констант - rhi::DeferredReflectConstants
#include "Common.slang"
#include "DeferredLighting.slang"
#define ENV_DEPTH_CUBE 1
#include "EnvReflection.slang"
#define SSR_DEPTH_BUFFER 1
#include "ScreenReflection.slang"
#include "ReflectSurface.slang"

struct VSOut {
    float4 pos : SV_Position;
    float2 uv : TEXCOORD0;
};

cbuffer DeferredReflect : register(b0) {
    // _11, _22, _31, _32 проекции вида
    float4 gProjection;
    // _33, _43 проекции
    float4 gDepthParams;
    // Вьюпорт вида в пикселях цели: x, y, 1 / ширина, 1 / высота
    float4 gViewport;
    // Размер цели в пикселях
    float4 gTargetSize;
    // Строки 0..2 - направление вида в мир, 3 - камера в мире
    float4 gViewToWorld[4];
    // Точка съёмки куба, w - наибольший уровень мипа
    float4 gProbe;
    // Посредник: углы бокса, w - rhi::EnvProxyMode; у boxMax w - радиус сферы
    float4 gBoxMin;
    float4 gBoxMax;
    // Дальний куб: точка съёмки, w - радиус сферы-посредника (0 - дальнего куба нет)
    float4 gFarProbe;
    // x - F0 краски, 0 - без отражения; y: 1 - SSR на краске; z - шероховатость лака
    float4 gPaint;
    // x - вес на единицу веса слоя, y - F0, z - степень блика (0 - без отражения), w - множитель
    float4 gWet;
    // Лужи: x - 1 маска луж в RT1.b мокрого, y - шероховатость влажного асфальта,
    // z - середины лужи, w - вес отражения в середине лужи
    float4 gPuddle;
    // x - вытягивание отражения влажного асфальта по вертикали экрана (1 - без)
    float4 gStretch;
    // Копия цели света - этого же кадра и этого же вида
    SsrSource gSsr;
    // Размытие SSR: x - предел отклонения, пиксели цели; y - наибольший уровень мипа
    // прослеженного, z - пикселей цели на его тексель, w: 1 - прослеженное этого кадра есть
    float4 gSsrBlur;
};

// rhi::kEnvMaxReflectLights
static const int kEnvMaxReflectLights = 32;

// Огни куба чтения (раскладка rhi::EnvReflectLightConstants)
cbuffer EnvReflectLights : register(b1) {
    // x - огней
    int4 gEnvLightCount;
    // Огонь в мире, w - радиус светящегося тела, м
    float4 gEnvLights[kEnvMaxReflectLights];
    // Яркость тела (линейная), w - запас закрытия из точки съёмки, м
    float4 gEnvLightColors[kEnvMaxReflectLights];
};

RHI_TEXTURE2D(tex0, 0);
RHI_TEXTURE2D(tex1, 1);
RHI_TEXTURE2D(tex2, 2);
RHI_TEXTURE2D_FLOAT(tex3, 3);

// Уверенность в текселе резкого прохода, с которой путь до попадания (g, в 8 битах на
// уверенность) ещё читается
static const float kSsrTraceHitMin = 0.05;

// Глубина вида копии - из буфера глубины: копия снята с этого же кадра и вида
float SsrBufferDepth(float2 px) {
    return gDepthParams.y / (RHI_FETCH(tex3, px.x, px.y) - gDepthParams.x);
}

#include "ScreenReflectionBlur.slang"

float3 ReflectViewPosition(float2 uv, float depth) {
    float z    = gDepthParams.y / (depth - gDepthParams.x);
    float2 px  = uv * gTargetSize.xy;
    float2 ndc = (px - gViewport.xy) * gViewport.zw * 2.0 - 1.0;
    ndc.y      = -ndc.y;
    return float3((ndc.x - gProjection.z) * z / gProjection.x, (ndc.y - gProjection.w) * z / gProjection.y, z);
}

float3 ViewToWorldDirection(float3 v) {
    return v.x * gViewToWorld[0].xyz + v.y * gViewToWorld[1].xyz + v.z * gViewToWorld[2].xyz;
}

// Копия для отражений по экрану: tex0 - цель света, tex3 - глубина; результат -
// цвет и глубина вида
[shader("fragment")]
float4 PSSsrSource(VSOut i) : SV_Target {
    float z = gDepthParams.y / (RHI_SAMPLE(tex3, i.uv) - gDepthParams.x);
    return float4(RHI_SAMPLE(tex0, i.uv).rgb, z);
}

// Резкий проход отражения по экрану для сбора размытого: у мокрого и у краски с
// шероховатостью от kSsrSharpStart - марш, цвет из мипа 0 копии без фона за краем, цель - tex12/tex13
// ScreenReflectionBlur.slang (в размере цели или вдвое меньше: тексель берёт
// левый верхний пиксель своего квадрата); в tex13.b - корень доли дальности, которую
// луч прошёл перед всем видимым (SsrHit::free)
struct SsrTraceOut {
    float4 color : SV_Target0;
    float4 info : SV_Target1;
};

[shader("fragment")]
SsrTraceOut PSSsrTrace(VSOut i) {
    SsrTraceOut o;
    o.color     = float4(0.0, 0.0, 0.0, 0.0);
    o.info      = float4(0.0, 0.0, 0.0, 0.0);
    float2 px   = floor(i.pos.xy) * gSsrBlur.z + 0.5;
    float2 uv   = px / gTargetSize.xy;
    float4 g1   = RHI_SAMPLE(tex1, uv);
    int encoded = int(g1.a + 0.5);
    if ((encoded & kGBufferKindMask) != kGBufferLit) {
        return o;
    }
    ReflectSurface surface = DecodeReflectSurface(RHI_SAMPLE(tex0, uv), g1, encoded, gPaint, gWet, gPuddle, gStretch);
    bool wet               = (encoded & kGBufferWet) != 0;
    if (surface.strength <= 0.0 || !surface.screen || (!wet && surface.roughness < kSsrSharpStart)) {
        return o;
    }
    float3 pos    = ReflectViewPosition(uv, RHI_SAMPLE(tex3, uv));
    float3 normal = GBufferNormal(g1);
    float3 ray    = reflect(-normalize(-pos), normal);
    SsrHit hit    = SsrMarch(SsrOriginBias(pos, normal), ray, surface.roughness, SsrJitter(px), gSsr);
    o.info.r      = 1.0;
    o.info.b      = sqrt(saturate(hit.free / gSsr.params.z));
    if (hit.confidence > 0.0) {
        o.color  = float4(SsrSourceColor(hit.px, 0.0, hit.z, gSsr) * hit.confidence, hit.confidence);
        o.info.g = saturate(hit.travel / gSsr.params.z) * hit.confidence;
    }
    return o;
}

[shader("fragment")]
float4 PSReflect(VSOut i) : SV_Target {
    float4 g1   = RHI_SAMPLE(tex1, i.uv);
    int encoded = int(g1.a + 0.5);
    if ((encoded & kGBufferKindMask) != kGBufferLit) {
        return float4(0.0, 0.0, 0.0, 0.0);
    }
    ReflectSurface surface = DecodeReflectSurface(RHI_SAMPLE(tex0, i.uv), g1, encoded, gPaint, gWet, gPuddle, gStretch);
    if (surface.strength <= 0.0) {
        return float4(0.0, 0.0, 0.0, 0.0);
    }
    float3 pos     = ReflectViewPosition(i.uv, RHI_SAMPLE(tex3, i.uv));
    float3 normal  = GBufferNormal(g1);
    float3 toEye   = normalize(-pos);
    float weight   = surface.strength * EnvBrdfWeight(surface.f0, dot(normal, toEye), surface.roughness);
    float3 viewRay = reflect(-toEye, normal);
    float3 ray     = normalize(ViewToWorldDirection(viewRay));
    float3 world   = ViewToWorldDirection(pos) + gViewToWorld[3].xyz;
    // Цвет на уверенность; путь до попадания и свободный путь луча - для куба
    float4 ssr      = float4(0.0, 0.0, 0.0, 0.0);
    float hitTravel = 0.0;
    float free      = 0.0;
    if (surface.screen) {
        float jitter = SsrJitter(i.pos.xy);
        float share  = SsrBlurShare(surface.roughness, gSsrBlur);
        if (share < 1.0) {
            SsrHit hit   = SsrMarch(SsrOriginBias(pos, normal), viewRay, surface.roughness, jitter, gSsr);
            float4 sharp = SsrHitColor(hit, surface.roughness, surface.stretch, jitter, gSsr);
            ssr          = float4(sharp.rgb * sharp.a, sharp.a) * (1.0 - share);
            hitTravel    = hit.travel;
            free         = hit.free;
        } else {
            // Свой тексель резкого прохода
            float2 texel = floor(i.pos.xy / gSsrBlur.z) + 0.5;
            float found  = RHI_FETCH(tex12, texel.x, texel.y).a;
            float3 info  = RHI_FETCH(tex13, texel.x, texel.y).rgb;
            hitTravel    = found > kSsrTraceHitMin ? info.g / found * gSsr.params.z : 0.0;
            free         = info.b * info.b * gSsr.params.z;
        }
        if (share > 0.0) {
            ssr += SsrGather(i.pos.xy, pos, normal, (encoded & kGBufferWet) != 0, surface.roughness, surface.stretch, jitter, gSsrBlur, gSsr) * share;
        }
    }
    // Лак - по самому лучу: кузов стоит у точки съёмки куба, поправка параллакса по его
    // глубине у него находит землю под машиной или проскакивает в небо, и вместо
    // окружения на борту светлое пятно
    EnvPick pick;
    if (surface.coat) {
        pick.dir      = ray;
        pick.farLayer = false;
    } else {
        pick = EnvParallaxPick(world, ray, gProbe.xyz, gBoxMin, gBoxMax, gFarProbe, hitTravel, free);
    }
    float3 surfaceNormal = ViewToWorldDirection(normal);
    float3 env           = EnvSampleStretched(EnvCubeDirection(pick.dir), EnvCubeDirection(surfaceNormal), surface.roughness, surface.stretch, gProbe.w, pick.farLayer);
    if (gEnvLightCount.x > 0) {
        EnvLightLobe lobe = MakeEnvLightLobe(ray, surfaceNormal, surface.roughness, surface.stretch);
        for (int k = 0; k < kEnvMaxReflectLights; k++) {
            if (k >= gEnvLightCount.x) {
                break;
            }
            env += EnvLightReflection(lobe, world, gProbe.xyz, gEnvLights[k], gEnvLightColors[k]);
        }
    }
    float fog = RHI_SAMPLE(tex2, i.uv).a;
    // Альфа - доля, на которую ослабляется свет под отражением (смешивание src + dst * (1 - a))
    return float4(SsrBlendPremultiplied(env, ssr, gSsr) * (weight * fog), surface.coat ? weight * fog : 0.0);
}
