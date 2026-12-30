// Полноэкранные проходы отложенного освещения: перенос фона в цель света, свет с
// туманом, приведение к кадру. Свет считается в линейном пространстве, цель
// света - HDR. Раскладка констант - rhi::DeferredConstants. Проход света
// перебирает направленные источники и источники кластера пикселя, тень
// источника - из атласа карт глубины, у солнца или луны - из каскадов
#include "Common.slang"
#include "DeferredLighting.slang"
#include "DeferredShadow.slang"

struct VSOut {
    float4 pos : SV_Position;
    float2 uv : TEXCOORD0;
};

// Полноэкранный треугольник; uv - от верхнего левого угла цели
[shader("vertex")]
VSOut VSFullscreen(uint id : SV_VertexID) {
    VSOut o;
    float2 uv = float2((id << 1) & 2, id & 2);
    o.uv      = uv;
    o.pos     = RhiPosition(float4(uv * float2(2.0, -2.0) + float2(-1.0, 1.0), 0.0, 1.0));
    return o;
}

// rhi::kDeferredMaxDirectional
static const int kMaxDirectional = 8;

cbuffer DeferredLighting : register(b0) {
    // _11, _22, _31, _32 проекции вида
    float4 gProjection;
    // _33, _43 проекции
    float4 gDepthParams;
    // Вьюпорт вида в пикселях цели: x, y, 1 / ширина, 1 / высота
    float4 gViewport;
    // Размер цели в пикселях
    float4 gTargetSize;
    // x - экспозиция
    float4 gTonemap;
    // x - число направленных
    int4 gLightCount;
    // x - срезов кластеров на единицу log(z / y), y - near первого среза
    float4 gClusters;
    // Номера направленных источников
    int4 gDirectional[kMaxDirectional / 4];
    // Мокрый асфальт: x - множитель силы блика к весу слоя отражения, y - степень
    // блика, z: 1 - в степени блика G-буфера у мокрого маска луж, w - доля силы
    // блика в середине лужи
    float4 gWet;
};

// --- перенос фона: кадр сцены (небо и панорама горизонта) в цель света, G-буфер -
// в начальное состояние "небо, без тумана"

RHI_TEXTURE2D(tex0, 0);

struct ImportOut {
    float4 albedo : SV_Target0;
    float4 normal : SV_Target1;
    float4 fog : SV_Target2;
    float4 light : SV_Target3;
};

[shader("fragment")]
ImportOut PSImport(VSOut i) {
    ImportOut o;
    o.albedo = float4(0.0, 0.0, 0.0, 0.0);
    o.normal = float4(0.5, 0.5, 0.0, 2.0);
    o.fog    = float4(0.0, 0.0, 0.0, 1.0);
    o.light  = float4(SrgbToLinear(RHI_SAMPLE(tex0, i.uv).rgb), 1.0);
    return o;
}

// --- свет и туман: += в цель света со смешиванием (1, доля без тумана)

RHI_TEXTURE2D(tex1, 1);
RHI_TEXTURE2D(tex2, 2);
RHI_TEXTURE2D_FLOAT(tex3, 3);
// Источники вида: строка на источник, rhi::kDeferredLightTexels текселей
RHI_DATA2D(tex4, 4);
// Заголовки кластеров, номера источников кластеров, наборы ламп поддерева
RHI_DATA2D_UINT(tex5, 5);
RHI_DATA2D_UINT(tex6, 6);
RHI_DATA2D_UINT(tex7, 7);

DeferredLight FetchLight(int k) {
    DeferredLight light;
    light.position    = RHI_FETCH(tex4, 0, k);
    light.color       = RHI_FETCH(tex4, 1, k);
    light.direction   = RHI_FETCH(tex4, 2, k);
    light.attenuation = RHI_FETCH(tex4, 3, k);
    light.spot        = RHI_FETCH(tex4, 4, k);
    light.up          = RHI_FETCH(tex4, 5, k);
    light.beam        = RHI_FETCH(tex4, 6, k);
    light.shape       = RHI_FETCH(tex4, 7, k);
    light.shadow      = RHI_FETCH(tex4, 8, k);
    return light;
}

// Бит k набора set: источник k светит набору
bool InLightSet(int set, int k) {
    uint word = RHI_FETCH(tex7, k >> 5, set);
    return ((word >> uint(k & 31)) & 1u) != 0u;
}

// Точка вида пикселя по глубине и проекции вида
float3 ViewPosition(float2 uv, float depth) {
    float z     = gDepthParams.y / (depth - gDepthParams.x);
    float2 px   = uv * gTargetSize.xy;
    float2 ndc  = (px - gViewport.xy) * gViewport.zw * 2.0 - 1.0;
    ndc.y       = -ndc.y;
    return float3((ndc.x - gProjection.z) * z / gProjection.x, (ndc.y - gProjection.w) * z / gProjection.y, z);
}

[shader("fragment")]
float4 PSLight(VSOut i) : SV_Target {
    float4 g1   = RHI_SAMPLE(tex1, i.uv);
    int encoded = int(g1.a + 0.5);
    int kind    = encoded & kGBufferKindMask;
    int set     = (encoded >> kGBufferSetShift) & kGBufferSetMask;
    if (kind == kGBufferSky) {
        return float4(0.0, 0.0, 0.0, 1.0);
    }
    float4 g2   = RHI_SAMPLE(tex2, i.uv);
    float fog   = g2.a;
    float3 lit  = float3(0.0, 0.0, 0.0);
    if ((kind & kGBufferLit) != 0) {
        float wrap      = kind == kGBufferFoliage ? kFoliageWrap : 0.0;
        float4 g0       = RHI_SAMPLE(tex0, i.uv);
        float3 normal   = GBufferNormal(g1);
        float power     = exp2(GBufferPowerCode(g1.z) * 8.0);
        if ((encoded & kGBufferWet) != 0) {
            g0.a  = g0.a * gWet.x * lerp(1.0, gWet.w, saturate(GBufferPowerCode(g1.z)) * gWet.z);
            power = gWet.y;
        }
        float3 pos      = ViewPosition(i.uv, RHI_SAMPLE(tex3, i.uv));
        float3 toEye    = normalize(-pos);
        float3 diffuse  = float3(0.0, 0.0, 0.0);
        float3 specular = float3(0.0, 0.0, 0.0);
        int2 cluster    = ClusterCell((i.uv * gTargetSize.xy - gViewport.xy) * gViewport.zw, pos.z, gClusters);
        uint header     = RHI_FETCH(tex5, cluster.x, cluster.y);
        int first       = int(header >> uint(kClusterCountBits));
        int directional = min(gLightCount.x, kMaxDirectional);
        int total       = directional + int(header & kClusterCountMask);
        // Направленные и источники кластера - одним циклом: тень источника в шейдере
        // одна, второй её экземпляр удваивает время и память сборки шейдера в GL
        for (int n = 0; n < total; n++) {
            int k;
            if (n < directional) {
                k = gDirectional[n >> 2][n & 3];
            } else {
                int index = first + n - directional;
                k         = int(RHI_FETCH(tex6, index & ((1 << kClusterIndexBits) - 1), index >> kClusterIndexBits));
            }
            DeferredLight light = FetchLight(k);
            if (light.spot.z != 0.0 && !InLightSet(set, k)) {
                continue;
            }
            float visibility = 1.0;
            if (light.shadow.x > 0.5) {
                visibility = ShadowVisibility(light, pos, normal, i.pos.xy);
                if (n < directional) {
                    light.color.rgb *= CascadeDebugTint(light, pos);
                }
            }
            AccumulateLight(light, pos, normal, toEye, power, visibility, wrap, diffuse, specular);
        }
        // Свет вершин D3D7 насыщался на 1, здесь - прямой свет и блик по отдельности
        lit = g0.rgb * min(diffuse, 1.0) + min(g0.a * specular, 1.0);
    }
    return float4(lit * fog + SrgbToLinear(g2.rgb) * (1.0 - fog), fog);
}

// --- приведение

[shader("fragment")]
float4 PSResolve(VSOut i) : SV_Target {
    return float4(ResolveLinear(RHI_SAMPLE(tex0, i.uv).rgb, gTonemap.x), 1.0);
}

// --- доля солнца в салоне кабины: одно число на весь салон, цель 1x1

cbuffer InteriorShadow : register(b1) {
    // Точка над крышей в виде, w - доля нового значения в смешивании
    float4 gInteriorPoint;
    // Направление на источник в виде
    float4 gInteriorToSun;
    // DeferredLight::shadow источника
    float4 gInteriorShadow;
};

// Разнос выборок в метрах: край тени накрывает салон постепенно
static const float kInteriorShadowSpread = 1.5;

[shader("fragment")]
float4 PSInteriorShadow(VSOut i) : SV_Target {
    DeferredLight light = (DeferredLight)0;
    light.shadow        = gInteriorShadow;
    float lit           = 0.0;
    for (int s = 0; s < 4; s++) {
        float side    = (s & 1) != 0 ? kInteriorShadowSpread : -kInteriorShadowSpread;
        float3 offset = s < 2 ? float3(side, 0.0, 0.0) : float3(0.0, 0.0, side);
        lit += 0.25 * ShadowVisibility(light, gInteriorPoint.xyz + offset, gInteriorToSun.xyz, i.pos.xy);
    }
    return float4(lit, lit, lit, gInteriorPoint.w);
}
