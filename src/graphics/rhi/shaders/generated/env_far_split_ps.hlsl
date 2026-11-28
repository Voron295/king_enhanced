// Сгенерировано tools/shaders/build_shaders.py из EnvProbe.slang (PSEnvFarSplit), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

struct SLANG_ParameterGroup_EnvFilter_0
{
    int4 gFilterFace_0;
    float4 gFilterParams_0;
    float4 gTransferDepth_0;
    float4 gFarSplit_0;
};

cbuffer EnvFilter_0 : register(b0)
{
    SLANG_ParameterGroup_EnvFilter_0 EnvFilter_0;
}
TextureCube<float4 > tex1_0 : register(t1);

SamplerState tex1Sampler_0 : register(s1);

float3 EnvFaceDirection_0(int face_0, float2 st_0)
{
    float3 _S1 = float3(1.0, 0.0, 0.0);
    float3 _S2 = float3(0.0, 1.0, 0.0);
    float3 _S3 = float3(0.0, 0.0, 1.0);
    float3 forward_0;
    float3 right_0;
    float3 up_0;
    if(face_0 == int(0))
    {
        float3 _S4 = float3(0.0, 0.0, -1.0);
        forward_0 = _S1;
        right_0 = _S4;
        up_0 = _S2;
    }
    else
    {
        if(face_0 == int(1))
        {
            forward_0 = float3(-1.0, 0.0, 0.0);
            right_0 = _S3;
            up_0 = _S2;
        }
        else
        {
            if(face_0 == int(2))
            {
                float3 _S5 = float3(0.0, 0.0, -1.0);
                forward_0 = _S2;
                right_0 = _S1;
                up_0 = _S5;
            }
            else
            {
                if(face_0 == int(3))
                {
                    forward_0 = float3(0.0, -1.0, 0.0);
                    right_0 = _S1;
                    up_0 = _S3;
                }
                else
                {
                    if(face_0 == int(5))
                    {
                        float3 _S6 = float3(-1.0, 0.0, 0.0);
                        forward_0 = float3(0.0, 0.0, -1.0);
                        right_0 = _S6;
                    }
                    else
                    {
                        forward_0 = _S3;
                        right_0 = _S1;
                    }
                    up_0 = _S2;
                }
            }
        }
    }
    return forward_0 + right_0 * st_0.x + up_0 * st_0.y;
}

float3 EnvTargetDirection_0(float2 uv_0)
{
    return normalize(EnvFaceDirection_0(EnvFilter_0.gFilterFace_0.x, float2(uv_0.x * 2.0 - 1.0, 1.0 - uv_0.y * 2.0)));
}

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_1 : TEXCOORD0;
};

float4 PSEnvFarSplit(VSOut_0 i_0) : SV_TARGET
{
    float4 texel_0 = tex1_0.SampleLevel(tex1Sampler_0, EnvTargetDirection_0(i_0.uv_1), 0.0);
    float coverage_0 = saturate(1.0 - (EnvFilter_0.gFarSplit_0.x - texel_0.w) * EnvFilter_0.gFarSplit_0.y);
    return float4(texel_0.xyz * coverage_0, coverage_0);
}

