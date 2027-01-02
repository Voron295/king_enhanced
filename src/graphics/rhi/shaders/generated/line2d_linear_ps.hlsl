// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSLineLinear), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
    float4 color_0 : COLOR0;
    float4 uvBounds_0 : TEXCOORD1;
};

float4 LineColor_0(VSOut_0 i_0)
{
    float _S1 = i_0.uv_0.y;
    return float4(i_0.color_0.xyz, i_0.color_0.w * saturate(0.5 - (length(float2(max(abs(i_0.uv_0.x) - i_0.uvBounds_0.x, 0.0), _S1)) - i_0.uvBounds_0.y) / (length(float2(ddx(_S1), ddy(_S1))) * 0.64999997615814209)));
}

float3 SrgbToLinear_0(float3 c_0)
{
    float3 a_0 = abs(c_0);
    float3 low_0 = a_0 / 12.92000007629394531;
    float3 high_0 = pow((a_0 + 0.05499999970197678) / 1.0549999475479126, (float3)2.40000009536743164);
    float3 _S2 = float3(sign(c_0));
    float _S3;
    if(a_0.x <= 0.04044999927282333)
    {
        _S3 = low_0.x;
    }
    else
    {
        _S3 = high_0.x;
    }
    float _S4;
    if(a_0.y <= 0.04044999927282333)
    {
        _S4 = low_0.y;
    }
    else
    {
        _S4 = high_0.y;
    }
    float _S5;
    if(a_0.z <= 0.04044999927282333)
    {
        _S5 = low_0.z;
    }
    else
    {
        _S5 = high_0.z;
    }
    return _S2 * float3(_S3, _S4, _S5);
}

float4 LinearColor_0(float4 color_1)
{
    return float4(SrgbToLinear_0(color_1.xyz), color_1.w);
}

float4 PSLineLinear(VSOut_0 i_1) : SV_TARGET
{
    return LinearColor_0(LineColor_0(i_1));
}

