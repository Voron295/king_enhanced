// Сгенерировано tools/shaders/build_shaders.py из DeferredReflect.slang (PSSsrSource), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

struct SsrSource_0
{
    float4  worldToView_0[int(3)];
    float4 projection_0;
    float4 viewport_0;
    float4 target_0;
    float4 params_0;
    float4 fade_0;
};

struct SLANG_ParameterGroup_DeferredReflect_0
{
    float4 gProjection_0;
    float4 gDepthParams_0;
    float4 gViewport_0;
    float4 gTargetSize_0;
    float4  gViewToWorld_0[int(4)];
    float4 gProbe_0;
    float4 gBoxMin_0;
    float4 gBoxMax_0;
    float4 gFarProbe_0;
    float4 gPaint_0;
    float4 gWet_0;
    float4 gPuddle_0;
    float4 gStretch_0;
    SsrSource_0 gSsr_0;
    float4 gSsrBlur_0;
};

cbuffer DeferredReflect_0 : register(b0)
{
    SLANG_ParameterGroup_DeferredReflect_0 DeferredReflect_0;
}
Texture2D<float > tex3_0 : register(t3);

SamplerState tex3Sampler_0 : register(s3);

Texture2D<float4 > tex0_0 : register(t0);

SamplerState tex0Sampler_0 : register(s0);

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
};

float4 PSSsrSource(VSOut_0 i_0) : SV_TARGET
{
    return float4(tex0_0.Sample(tex0Sampler_0, i_0.uv_0).xyz, DeferredReflect_0.gDepthParams_0.y / (tex3_0.Sample(tex3Sampler_0, i_0.uv_0) - DeferredReflect_0.gDepthParams_0.x));
}

