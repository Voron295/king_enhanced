// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSCapture), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

struct SLANG_ParameterGroup_Capture_0
{
    float4 gCaptureParams_0;
    float4  gCaptureWobble_0[int(64)];
};

cbuffer Capture_0 : register(b0)
{
    SLANG_ParameterGroup_Capture_0 Capture_0;
}
Texture2D<float4 > spriteTex_0 : register(t0);

float Wobble_0(int index_0)
{
    int _S1 = min(index_0, int(255));
    return Capture_0.gCaptureWobble_0[_S1 >> int(2)][_S1 & int(3)];
}

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
    float4 color_0 : COLOR0;
    float4 uvBounds_0 : TEXCOORD1;
};

float4 PSCapture(VSOut_0 i_0) : SV_TARGET
{
    int col_0 = int(i_0.pos_0.x);
    int row_0 = int(i_0.pos_0.y);
    int tick_0 = int(Capture_0.gCaptureParams_0.x);
    bool _S2;
    if((tick_0 + row_0) % int(2) != int(0))
    {
        _S2 = true;
    }
    else
    {
        _S2 = (col_0 + tick_0) / int(2) % int(2) != int(0);
    }
    if(_S2)
    {
        discard;
    }
    return float4(min(floor(spriteTex_0.Load(int3(int(floor(i_0.uv_0.x)) + int(2) * int(Wobble_0(row_0) + Wobble_0(col_0)), int(floor(i_0.uv_0.y)), int(0))).xyz * 16.0) / 15.0, (float3)1.0), 1.0);
}

