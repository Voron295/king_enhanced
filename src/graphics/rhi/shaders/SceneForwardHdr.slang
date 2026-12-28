// Отложенное прозрачное главного вида и кабина в цель света (SceneShaderKey с
// kSceneForwardHdr): вершинные стадии и стадии текстур - как у G-прохода, свет по
// пикселю той же формулой, что у прохода освещения, по источникам объекта из
// блока SceneLights, тени источников - из того же атласа и каскадов, что у прохода
// освещения (вода моря и горизонт тоже здесь: тень гасит вклад источника в их цвет). Цвет
// линейный, смешивание идёт в цели света до тонмаппинга.
// gObjectFlags.x: бит 0 - текстуры без вида sRGB, бит 1 - освещаемое, бит 2 -
// блик, бит 3 - эмиссия: цвет с альфой и множителем прибавляется, туман её гасит,
// бит 5 - вода: тень солнца гасит и долю gLateParams.y отражения неба (слой стадий
// без диффуза; у воды с кубом окружения - сам куб и его остаток ярче 1), бит 7 -
// вода с кубом
#if !defined(SCENE_SURFACE) || SCENE_SURFACE == 0
#define SCENE_BACKDROP 1
#endif
#include "SceneDeferred.slang"
#include "DeferredShadow.slang"

// Раскладка - rhi::SceneLightsConstants
cbuffer SceneLights : register(b5) {
    // x - число источников
    int4 gObjectLightCount;
    // x - множитель эмиссии, y - доля тени солнца на отражении неба у воды
    float4 gLateParams;
    DeferredLight gObjectLights[10];
};

// Альфа освещаемого: прозрачность объекта (BlockLodFade) поверх альфы материала
float LitAlpha() {
    int fade = (gObjectFlags.w & 4) != 0 ? (gObjectFlags.w >> 8) & 255 : -1;
    if (fade >= 0 && gMatSources.x == 0) {
        float alpha = gMatParams.z * float(fade) * 0.0039215689;
        return alpha > 0.99 ? 1.0 : alpha;
    }
    return gMatDiffuse.a;
}

float4 HdrResult(GVSOut i, GStages s, float3 normal) {
    int flags    = gObjectFlags.x;
    float fog    = ViewFog(i);
    // Спад свечения задан альфой в гамме: в линейное переводится цвет, уже
    // умноженный на альфу, иначе слабый хвост раздувается в пятно с резким краем.
    // Множитель поднимает хвост, но не выше цвета спрайта - середина не уходит в белое
    if ((flags & kObjectEmissive) != 0) {
        float3 tint = saturate(s.c1.rgb);
        float3 glow = min(SrgbToLinear(tint * saturate(s.c1.a)) * gLateParams.x, SrgbToLinear(tint));
        return float4(glow * fog, 1.0);
    }
    float3 color = SrgbToLinear(saturate(s.c1.rgb));
#if SCENE_SURFACE == SCENE_SURFACE_WATER
    float3 excess = s.excess;
#endif
    if ((flags & kObjectLit) != 0) {
        float3 albedo   = max(color - SrgbToLinear(saturate(s.c0.rgb)), 0.0);
        float3 toEye    = normalize(-i.view.xyz);
        float power     = clamp(gMatParams.x, 1.0, 256.0);
        float3 diffuse  = float3(0.0, 0.0, 0.0);
        float3 specular = float3(0.0, 0.0, 0.0);
        float sky       = 1.0;
        for (int k = 0; k < 10; k++) {
            if (k >= gObjectLightCount.x) {
                break;
            }
            DeferredLight light = gObjectLights[k];
            float visibility    = light.shadow.x > 0.5 ? ShadowVisibility(light, i.view.xyz, normal, i.pos.xy) : 1.0;
            if (int(light.shadow.x + 0.5) - 1 == kShadowCascadeView) {
                sky = visibility;
            }
            AccumulateLight(light, i.view.xyz, normal, toEye, power, visibility, 0.0, diffuse, specular);
        }
        float strength = (flags & kObjectSpecular) != 0 ? saturate(gMatSpecular.r) : 0.0;
        float3 base    = SrgbToLinear(saturate(s.base.rgb));
        if ((flags & kObjectWater) != 0) {
            base = max(base - SrgbToLinear(saturate(s.c0.rgb)) * ((1.0 - sky) * gLateParams.y), 0.0);
#if SCENE_SURFACE == SCENE_SURFACE_WATER
            excess *= 1.0 - (1.0 - sky) * gLateParams.y;
#endif
        }
        color = base + albedo * min(diffuse, 1.0) + min(strength * specular, 1.0);
    }
#if SCENE_SURFACE == SCENE_SURFACE_WATER
    color += excess;
#endif
    return float4(lerp(SrgbToLinear(gFogColor.rgb), color, fog), s.c1.a);
}

[shader("fragment")]
float4 PSForwardHdr(GVSOut i) : SV_Target {
    float3 normal = FacingNormal(i.normal.xyz, i.view.xyz);
    bool lit      = (gObjectFlags.x & kObjectLit) != 0;
    return HdrResult(i, ShadeStages(i, float4(gMatDiffuse.rgb, LitAlpha()), lit), normal);
}

#if RHI_GL
[shader("fragment")]
float4 PSForwardHdrVariant(GVSOut i) : SV_Target {
    float3 normal = FacingNormal(i.normal.xyz, i.view.xyz);
    bool lit      = (gObjectFlags.x & kObjectLit) != 0;
    return HdrResult(i, ShadeStagesVariant(i, float4(gMatDiffuse.rgb, LitAlpha()), lit), normal);
}
#endif
