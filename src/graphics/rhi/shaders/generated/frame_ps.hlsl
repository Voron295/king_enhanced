// Сгенерировано tools/shaders/build_shaders.py из Frame.slang (PSMain), не править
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

float4 PSMain(VSOut_0 i_0) : SV_TARGET
{
    return float4(frameTex_0.Sample(frameTexSampler_0, i_0.uv_0).xyz, 1.0);
}

