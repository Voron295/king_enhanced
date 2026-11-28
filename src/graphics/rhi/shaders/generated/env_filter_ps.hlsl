// Сгенерировано tools/shaders/build_shaders.py из EnvProbe.slang (PSEnvFilter), не править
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

struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float2 uv_0 : TEXCOORD0;
};

float4 PSEnvFilter(VSOut_0 i_0) : SV_TARGET
{
    float3 normal_0 = normalize(EnvFaceDirection_0(EnvFilter_0.gFilterFace_0.x, float2(i_0.uv_0.x * 2.0 - 1.0, 1.0 - i_0.uv_0.y * 2.0)));
    int samples_0 = EnvFilter_0.gFilterFace_0.y;
    if(samples_0 <= int(0))
    {
        return tex1_0.SampleLevel(tex1Sampler_0, normal_0, EnvFilter_0.gFilterParams_0.x);
    }
    float alpha_0 = max(EnvFilter_0.gFilterParams_0.y, 0.00100000004749745);
    float _S7 = alpha_0 * alpha_0;
    float3 helper_0;
    if(abs(normal_0.y) < 0.99900001287460327)
    {
        helper_0 = float3(0.0, 1.0, 0.0);
    }
    else
    {
        helper_0 = float3(1.0, 0.0, 0.0);
    }
    float3 tangent_0 = normalize(cross(helper_0, normal_0));
    float3 _S8 = cross(normal_0, tangent_0);
    float3 _S9 = float3(0.0, 0.0, 0.0);
    int k_0 = int(0);
    float3 sum_0 = _S9;
    float weight_0 = 0.0;
    float _S10 = float(samples_0);
    float _S11 = _S7 - 1.0;
    for(;;)
    {
        if(k_0 < int(128))
        {
        }
        else
        {
            break;
        }
        if(k_0 >= samples_0)
        {
            break;
        }
        float _S12 = (float(k_0) + 0.5) / _S10;
        float phi_0 = 6.28318548202514648 * frac(float(k_0) * 0.6180340051651001);
        float cosTheta_0 = sqrt((1.0 - _S12) / (1.0 + _S11 * _S12));
        float sinTheta_0 = sqrt(saturate(1.0 - cosTheta_0 * cosTheta_0));
        float3 halfway_0 = normalize(tangent_0 * (sinTheta_0 * cos(phi_0)) + _S8 * (sinTheta_0 * sin(phi_0)) + normal_0 * cosTheta_0);
        float3 light_0 = 2.0 * dot(normal_0, halfway_0) * halfway_0 - normal_0;
        float nl_0 = dot(normal_0, light_0);
        if(nl_0 > 0.0)
        {
            float nh_0 = saturate(cosTheta_0);
            float d_0 = nh_0 * nh_0 * _S11 + 1.0;
            float weight_1 = weight_0 + nl_0;
            sum_0 = sum_0 + tex1_0.SampleLevel(tex1Sampler_0, light_0, clamp(0.5 * log2(1.0 / (_S10 * max(_S7 / (3.14159274101257324 * d_0 * d_0) * 0.25, 9.99999997475242708e-07)) / EnvFilter_0.gFilterParams_0.z) + 1.0, 0.0, EnvFilter_0.gFilterParams_0.w)).xyz * nl_0;
            weight_0 = weight_1;
        }
        k_0 = k_0 + int(1);
    }
    if(weight_0 > 0.0)
    {
        helper_0 = sum_0 / weight_0;
    }
    else
    {
        helper_0 = tex1_0.SampleLevel(tex1Sampler_0, normal_0, EnvFilter_0.gFilterParams_0.x).xyz;
    }
    return float4(helper_0, 1.0);
}

