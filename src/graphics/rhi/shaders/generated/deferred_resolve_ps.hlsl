// Сгенерировано tools/shaders/build_shaders.py из DeferredLight.slang (PSResolve), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

Texture2D<float4 > tex0_0 : register(t0);

SamplerState tex0Sampler_0 : register(s0);

struct SLANG_ParameterGroup_DeferredLighting_0
{
    float4 gProjection_0;
    float4 gDepthParams_0;
    float4 gViewport_0;
    float4 gTargetSize_0;
    float4 gTonemap_0;
    int4 gLightCount_0;
    float4 gClusters_0;
    int4  gDirectional_0[int(2)];
    float4 gWet_0;
};

cbuffer DeferredLighting_0 : register(b0)
{
    SLANG_ParameterGroup_DeferredLighting_0 DeferredLighting_0;
}
float3 CompressHighlights_0(float3 color_0, float start_0, float desaturation_0)
{
    float peak_0 = max(color_0.x, max(color_0.y, color_0.z));
    if(peak_0 <= start_0)
    {
        return color_0;
    }
    float range_0 = 1.0 - start_0;
    float compressed_0 = 1.0 - range_0 * range_0 / max(peak_0 - start_0 + range_0, 9.99999997475242708e-07);
    return lerp(color_0 * (compressed_0 / peak_0), float3(compressed_0, compressed_0, compressed_0), (float3)(1.0 - 1.0 / (desaturation_0 * (peak_0 - compressed_0) + 1.0)));
}

float3 LinearToSrgb_0(float3 c_0)
{
    float3 _S1 = saturate(c_0);
    float3 low_0 = _S1 * 12.92000007629394531;
    float3 high_0 = 1.0549999475479126 * pow(_S1, (float3)0.4166666567325592) - 0.05499999970197678;
    float _S2;
    if(_S1.x <= 0.00313080009073019)
    {
        _S2 = low_0.x;
    }
    else
    {
        _S2 = high_0.x;
    }
    float _S3;
    if(_S1.y <= 0.00313080009073019)
    {
        _S3 = low_0.y;
    }
    else
    {
        _S3 = high_0.y;
    }
    float _S4;
    if(_S1.z <= 0.00313080009073019)
    {
        _S4 = low_0.z;
    }
    else
    {
        _S4 = high_0.z;
    }
    return float3(_S2, _S3, _S4);
}

float3 ResolveLinear_0(float3 color_1, float4 tonemap_0)
{
    return LinearToSrgb_0(CompressHighlights_0(max(color_1, (float3)0.0) * tonemap_0.x, tonemap_0.y, tonemap_0.z));
}

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
};

float4 PSResolve(VSOut_0 i_0) : SV_TARGET
{
    return float4(ResolveLinear_0(tex0_0.Sample(tex0Sampler_0, i_0.uv_0).xyz, DeferredLighting_0.gTonemap_0), 1.0);
}

