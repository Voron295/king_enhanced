// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSCaptureHdr), не править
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

float3 CompressHighlights_0(float3 color_0)
{
    float peak_0 = max(color_0.x, max(color_0.y, color_0.z));
    if(peak_0 <= 1.0)
    {
        return color_0;
    }
    return lerp(color_0 / peak_0, float3(1.0, 1.0, 1.0), (float3)(1.0 - 1.0 / (0.5 * (peak_0 - 1.0) + 1.0)));
}

float3 LinearToSrgb_0(float3 c_0)
{
    float3 _S2 = saturate(c_0);
    float3 low_0 = _S2 * 12.92000007629394531;
    float3 high_0 = 1.0549999475479126 * pow(_S2, (float3)0.4166666567325592) - 0.05499999970197678;
    float _S3;
    if(_S2.x <= 0.00313080009073019)
    {
        _S3 = low_0.x;
    }
    else
    {
        _S3 = high_0.x;
    }
    float _S4;
    if(_S2.y <= 0.00313080009073019)
    {
        _S4 = low_0.y;
    }
    else
    {
        _S4 = high_0.y;
    }
    float _S5;
    if(_S2.z <= 0.00313080009073019)
    {
        _S5 = low_0.z;
    }
    else
    {
        _S5 = high_0.z;
    }
    return float3(_S3, _S4, _S5);
}

float3 ResolveLinear_0(float3 color_1, float exposure_0)
{
    return LinearToSrgb_0(CompressHighlights_0(max(color_1, (float3)0.0) * exposure_0));
}

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
    float4 color_2 : COLOR0;
    float4 uvBounds_0 : TEXCOORD1;
};

float4 PSCaptureHdr(VSOut_0 i_0) : SV_TARGET
{
    int col_0 = int(i_0.pos_0.x);
    int row_0 = int(i_0.pos_0.y);
    int tick_0 = int(Capture_0.gCaptureParams_0.x);
    bool _S6;
    if((tick_0 + row_0) % int(2) != int(0))
    {
        _S6 = true;
    }
    else
    {
        _S6 = (col_0 + tick_0) / int(2) % int(2) != int(0);
    }
    if(_S6)
    {
        discard;
    }
    return float4(min(floor(ResolveLinear_0(spriteTex_0.Load(int3(int(floor(i_0.uv_0.x)) + int(2) * int(Wobble_0(row_0) + Wobble_0(col_0)), int(floor(i_0.uv_0.y)), int(0))).xyz, Capture_0.gCaptureParams_0.y) * 16.0) / 15.0, (float3)1.0), 1.0);
}

