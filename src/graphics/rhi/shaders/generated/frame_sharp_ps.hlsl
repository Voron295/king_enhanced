// Сгенерировано tools/shaders/build_shaders.py из Frame.slang (PSSharp), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

Texture2D<float4 > frameTex_0 : register(t0);

SamplerState frameTexSampler_0 : register(s0);

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
};

float4 PSSharp(VSOut_0 i_0) : SV_TARGET
{
    float2 size_0;
    frameTex_0.GetDimensions(size_0[int(0)], size_0[int(1)]);
    float2 texel_0 = i_0.uv_0 * size_0;
    float2 seam_0 = floor(texel_0 + 0.5);
    return float4(frameTex_0.Sample(frameTexSampler_0, (seam_0 + clamp((texel_0 - seam_0) / (fwidth((texel_0))), (float2)-0.5, (float2)0.5)) / size_0).xyz, 1.0);
}

