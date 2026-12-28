// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSTextured), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

Texture2D<float4 > spriteTex_0 : register(t0);

SamplerState spriteTexSampler_0 : register(s0);

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
    float4 color_0 : COLOR0;
    float4 uvBounds_0 : TEXCOORD1;
};

float4 SpriteColor_0(VSOut_0 i_0)
{
    float2 size_0;
    spriteTex_0.GetDimensions(size_0[int(0)], size_0[int(1)]);
    float2 texel_0 = i_0.uv_0 * size_0;
    float2 seam_0 = floor(texel_0 + 0.5);
    return spriteTex_0.Sample(spriteTexSampler_0, clamp((seam_0 + clamp((texel_0 - seam_0) / (fwidth((texel_0))), (float2)-0.5, (float2)0.5)) / size_0, i_0.uvBounds_0.xy, i_0.uvBounds_0.zw)) * i_0.color_0;
}

float4 PSTextured(VSOut_0 i_1) : SV_TARGET
{
    return SpriteColor_0(i_1);
}

