// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (VSMain), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

float4 RhiPosition_0(float4 p_0)
{
    return p_0;
}

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
    float4 color_0 : COLOR0;
    float4 uvBounds_0 : TEXCOORD1;
};

struct VSIn_0
{
    float2 pos_1 : POSITION;
    float2 uv_1 : TEXCOORD0;
    float4 color_1 : COLOR0;
    float4 uvBounds_1 : TEXCOORD1;
};

VSOut_0 VSMain(VSIn_0 i_0)
{
    VSOut_0 o_0;
    o_0.pos_0 = RhiPosition_0(float4(i_0.pos_1, 0.0, 1.0));
    o_0.uv_0 = i_0.uv_1;
    o_0.color_0 = i_0.color_1;
    o_0.uvBounds_0 = i_0.uvBounds_1;
    return o_0;
}

