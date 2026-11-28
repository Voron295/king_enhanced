// Сгенерировано tools/shaders/build_shaders.py из RhiTest.slang (PSRead), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

Texture2D<float > tex0_0 : register(t0);

SamplerState tex0Sampler_0 : register(s0);

Texture2D<float > tex1_0 : register(t1);

SamplerComparisonState tex1Sampler_0 : register(s1);

Texture2DArray<float > tex2_0 : register(t2);

SamplerComparisonState tex2Sampler_0 : register(s2);

TextureCube<float4 > tex3_0 : register(t3);

SamplerState tex3Sampler_0 : register(s3);

Texture2DArray<float4 > tex4_0 : register(t4);

SamplerState tex4Sampler_0 : register(s4);

Texture2D<float4 > tex5_0 : register(t5);

SamplerState tex5Sampler_0 : register(s5);

Texture2D<float4 > tex6_0 : register(t6);

SamplerState tex6Sampler_0 : register(s6);

Texture2D<float4 > tex7_0 : register(t7);

SamplerState tex7Sampler_0 : register(s7);

TextureCube<float4 > tex8_0 : register(t8);

SamplerState tex8Sampler_0 : register(s8);

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
};

float4 PSRead(VSOut_0 i_0) : SV_TARGET
{
    float2 center_0 = float2(0.5, 0.5);
    float4  values_0[int(16)];
    values_0[int(0)] = float4(tex0_0.Sample(tex0Sampler_0, center_0), 0.0, 0.0, 1.0);
    values_0[int(1)] = float4(tex1_0.SampleCmpLevelZero(tex1Sampler_0, center_0, 0.20000000298023224), 0.0, 0.0, 1.0);
    values_0[int(2)] = float4(tex1_0.SampleCmpLevelZero(tex1Sampler_0, center_0, 0.30000001192092896), 0.0, 0.0, 1.0);
    float3 _S1 = float3(center_0, 1.0);
    values_0[int(3)] = float4(tex2_0.SampleCmpLevelZero(tex2Sampler_0, _S1, 0.69999998807907104), 0.0, 0.0, 1.0);
    values_0[int(4)] = float4(tex2_0.SampleCmpLevelZero(tex2Sampler_0, _S1, 0.80000001192092896), 0.0, 0.0, 1.0);
    values_0[int(5)] = float4(tex2_0.SampleCmpLevelZero(tex2Sampler_0, float3(center_0, 0.0), 0.44999998807907104), 0.0, 0.0, 1.0);
    values_0[int(6)] = tex3_0.Sample(tex3Sampler_0, float3(1.0, 0.75, 0.75));
    values_0[int(7)] = tex3_0.Sample(tex3Sampler_0, float3(0.0, -1.0, 0.0));
    float3 _S2 = float3(0.0, 0.0, 1.0);
    values_0[int(8)] = tex3_0.Sample(tex3Sampler_0, _S2);
    values_0[int(9)] = tex4_0.Sample(tex4Sampler_0, float3(center_0, 2.0));
    values_0[int(10)] = tex4_0.Sample(tex4Sampler_0, _S1);
    values_0[int(11)] = tex5_0.Sample(tex5Sampler_0, center_0);
    values_0[int(12)] = tex6_0.Sample(tex6Sampler_0, center_0);
    values_0[int(13)] = tex7_0.Sample(tex7Sampler_0, center_0);
    values_0[int(14)] = tex8_0.SampleLevel(tex8Sampler_0, _S2, 1.0);
    values_0[int(15)] = tex8_0.SampleLevel(tex8Sampler_0, float3(-1.0, 0.0, 0.0), 2.0);
    return values_0[min(int(i_0.pos_0.x), int(15))];
}

