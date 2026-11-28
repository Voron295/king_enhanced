// Сгенерировано tools/shaders/build_shaders.py из DeferredLight.slang (PSImport), не править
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

float3 SrgbToLinear_0(float3 c_0)
{
    float3 a_0 = abs(c_0);
    float3 low_0 = a_0 / 12.92000007629394531;
    float3 high_0 = pow((a_0 + 0.05499999970197678) / 1.0549999475479126, (float3)2.40000009536743164);
    float3 _S1 = float3(sign(c_0));
    float _S2;
    if(a_0.x <= 0.04044999927282333)
    {
        _S2 = low_0.x;
    }
    else
    {
        _S2 = high_0.x;
    }
    float _S3;
    if(a_0.y <= 0.04044999927282333)
    {
        _S3 = low_0.y;
    }
    else
    {
        _S3 = high_0.y;
    }
    float _S4;
    if(a_0.z <= 0.04044999927282333)
    {
        _S4 = low_0.z;
    }
    else
    {
        _S4 = high_0.z;
    }
    return _S1 * float3(_S2, _S3, _S4);
}

struct ImportOut_0
{
    float4 albedo_0 : SV_Target0;
    float4 normal_0 : SV_Target1;
    float4 fog_0 : SV_Target2;
    float4 light_0 : SV_Target3;
};

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
};

ImportOut_0 PSImport(VSOut_0 i_0)
{
    ImportOut_0 o_0;
    o_0.albedo_0 = float4(0.0, 0.0, 0.0, 0.0);
    o_0.normal_0 = float4(0.5, 0.5, 0.0, 2.0);
    o_0.fog_0 = float4(0.0, 0.0, 0.0, 1.0);
    o_0.light_0 = float4(SrgbToLinear_0(tex0_0.Sample(tex0Sampler_0, i_0.uv_0).xyz), 1.0);
    return o_0;
}

