// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSPremultipliedLinear), не править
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

float4 PSPremultipliedLinear(VSOut_0 i_1) : SV_TARGET
{
    float4 color_1 = SpriteColor_0(i_1);
    float _S5 = color_1.w;
    return float4(SrgbToLinear_0(saturate(color_1.xyz / max(_S5, 0.00009999999747379))) * _S5, _S5);
}

