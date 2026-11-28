// Сгенерировано tools/shaders/build_shaders.py из RhiTestFetch.slang (PSFetch), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

Texture2D<float4 > tex0_0 : register(t0);

Texture2D<uint > tex1_0 : register(t1);

Texture2D<uint > tex2_0 : register(t2);

Texture2D<float4 > tex9_0 : register(t9);

struct SLANG_ParameterGroup_RhiTestSlots_0
{
    float4 gSlotValue_0;
};

cbuffer RhiTestSlots_0 : register(b7)
{
    SLANG_ParameterGroup_RhiTestSlots_0 RhiTestSlots_0;
}
Texture2D<float > tex10_0 : register(t10);

SamplerComparisonState tex10Sampler_0 : register(s10);

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
};

float4 PSFetch(VSOut_0 i_0) : SV_TARGET
{
    float4 wide_0 = tex0_0.Load(int3(int(2), int(1), int(0)));
    float4  values_0[int(7)];
    values_0[int(0)] = float4(wide_0.x - 1.0e+05, wide_0.y, wide_0.z * 1000.0, wide_0.w);
    uint word_0 = tex1_0.Load(int3(int(1), int(2), int(0)));
    values_0[int(1)] = float4(float(word_0 & 255U), float(word_0 >> int(8) & 255U), float(word_0 >> int(16) & 255U), float(word_0 >> int(24)));
    uint low_0 = tex2_0.Load(int3(int(3), int(0), int(0)));
    uint high_0 = tex2_0.Load(int3(int(0), int(1), int(0)));
    values_0[int(2)] = float4(float(low_0 & 255U), float(low_0 >> int(8)), float(high_0 & 255U), float(high_0 >> int(8)));
    int3 _S1 = int3(int(0), int(0), int(0));
    values_0[int(3)] = tex0_0.Load(_S1);
    values_0[int(4)] = tex9_0.Load(_S1);
    values_0[int(5)] = RhiTestSlots_0.gSlotValue_0;
    values_0[int(6)] = float4(tex10_0.SampleCmpLevelZero(tex10Sampler_0, float2(0.5, 0.125), 0.5), 0.0, 0.0, 1.0);
    return values_0[min(int(i_0.pos_0.x), int(6))];
}

