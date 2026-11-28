// Сгенерировано tools/shaders/build_shaders.py из EnvProbe.slang (PSEnvFarFill), не править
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

TextureCube<float4 > tex3_0 : register(t3);

SamplerState tex3Sampler_0 : register(s3);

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

float4 PSEnvFarFill(VSOut_0 i_0) : SV_TARGET
{
    float3 dir_0 = EnvTargetDirection_0(i_0.uv_1);
    float4 _S7 = tex1_0.SampleLevel(tex1Sampler_0, dir_0, 0.0);
    int level_0 = int(1);
    float4 sum_0 = _S7;
    float3 whole_0 = tex3_0.SampleLevel(tex3Sampler_0, dir_0, 0.0).xyz;
    for(;;)
    {
        if(level_0 <= int(10))
        {
        }
        else
        {
            break;
        }
        bool _S8;
        if(float(level_0) > EnvFilter_0.gFilterParams_0.w)
        {
            _S8 = true;
        }
        else
        {
            _S8 = sum_0.w >= 1.0;
        }
        if(_S8)
        {
            break;
        }
        float4 coarse_0 = tex1_0.SampleLevel(tex1Sampler_0, dir_0, float(level_0));
        float _S9 = coarse_0.w;
        if(_S9 > 0.00100000004749745)
        {
            sum_0 = sum_0 + float4(coarse_0.xyz / _S9, 1.0) * ((1.0 - sum_0.w) * saturate(_S9 * 4.0));
        }
        level_0 = level_0 + int(1);
    }
    return float4(sum_0.xyz + whole_0 * saturate(1.0 - sum_0.w), 1.0);
}

