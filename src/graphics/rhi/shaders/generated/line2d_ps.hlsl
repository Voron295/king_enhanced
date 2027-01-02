// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSLine), не править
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

float4 PSLine(VSOut_0 i_1) : SV_TARGET
{
    return LineColor_0(i_1);
}

