// Сгенерировано tools/shaders/build_shaders.py из Scene3D.slang (PSMain SCENE_DISCARD=0), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

struct SLANG_ParameterGroup_SceneMaterial_0
{
    float4 gTextureFactor_0;
    float4 gAlphaRef_0;
    int4  gStageOp_0[int(4)];
    int4  gStageArg_0[int(4)];
    float4  gStageBump_0[int(4)];
    float4 gMatDiffuse_0;
    float4 gMatAmbient_0;
    float4 gMatSpecular_0;
    float4 gMatEmissive_0;
    float4 gMatParams_0;
    int4 gMatSources_0;
    int4 gMatFlags_0;
    int4 gUvMode_0;
    float4  gUvMove_0[int(4)];
    float4  gUvParams_0[int(4)];
};

cbuffer SceneMaterial_0 : register(b2)
{
    SLANG_ParameterGroup_SceneMaterial_0 SceneMaterial_0;
}
Texture2D<float4 > tex0_0 : register(t0);

SamplerState tex0Sampler_0 : register(s0);

struct SLANG_ParameterGroup_SceneFrame_0
{
    float4 gFrameTime_0;
    float4 gFrameBackdrop_0;
    float4 gFrameRefract_0;
};

cbuffer SceneFrame_0 : register(b4)
{
    SLANG_ParameterGroup_SceneFrame_0 SceneFrame_0;
}
Texture2D<float4 > tex1_0 : register(t1);

SamplerState tex1Sampler_0 : register(s1);

Texture2D<float4 > tex2_0 : register(t2);

SamplerState tex2Sampler_0 : register(s2);

Texture2D<float4 > tex3_0 : register(t3);

SamplerState tex3Sampler_0 : register(s3);

struct Light_0
{
    float4 diffuse_0;
    float4 specular_0;
    float4 ambient_0;
    float4 position_0;
    float4 direction_0;
    float4 attenuation_0;
    float4 spot_0;
};

struct SLANG_ParameterGroup_SceneEnvironment_0
{
    float4 gAmbient_0;
    float4 gFogColor_0;
    float4 gFogRange_0;
    int4 gLightCount_0;
    Light_0  gLights_0[int(8)];
};

cbuffer SceneEnvironment_0 : register(b1)
{
    SLANG_ParameterGroup_SceneEnvironment_0 SceneEnvironment_0;
}
struct VSOut_0
{
    float4 pos_0 : SV_Position;
    float4 diffuse_1 : COLOR0;
    float4 specular_1 : COLOR1;
    float2 uv0_0 : TEXCOORD0;
    float2 uv1_0 : TEXCOORD1;
    float2 uv2_0 : TEXCOORD2;
    float2 uv3_0 : TEXCOORD3;
    float fog_0 : TEXCOORD4;
};

float2 SelectUv_0(VSOut_0 i_0, int index_0)
{
    float2 uv_0;
    if(index_0 == int(1))
    {
        uv_0 = i_0.uv1_0;
    }
    else
    {
        if(index_0 == int(2))
        {
            uv_0 = i_0.uv2_0;
        }
        else
        {
            if(index_0 == int(3))
            {
                uv_0 = i_0.uv3_0;
            }
            else
            {
                uv_0 = i_0.uv0_0;
            }
        }
    }
    return uv_0;
}

float4 BumpMatrix_0(int index_1)
{
    float4 m_0 = SceneMaterial_0.gStageBump_0[index_1];
    float4 m_1;
    if((SceneMaterial_0.gMatFlags_0.w >> index_1 & int(1)) != int(0))
    {
        float angle_0 = m_0.y * SceneFrame_0.gFrameTime_0.x;
        float _S1 = m_0.x;
        float c_0 = cos(angle_0) * _S1;
        float s_0 = sin(angle_0) * _S1;
        m_1 = float4(c_0, s_0, - s_0, c_0);
    }
    else
    {
        m_1 = m_0;
    }
    return m_1;
}

float2 BumpOffset_0(float4 m_2, float4 texel_0)
{
    float2 d_0 = (texel_0.xy * 255.0 - 128.0) / 128.0;
    float _S2 = d_0.x;
    float _S3 = d_0.y;
    return float2(m_2.x * _S2 + m_2.z * _S3, m_2.y * _S2 + m_2.w * _S3);
}

float2 BumpOffsetFromConstants_0(int index_2, float4 texel_1)
{
    bool _S4;
    if(SceneMaterial_0.gStageOp_0[index_2].x != int(22))
    {
        _S4 = true;
    }
    else
    {
        _S4 = SceneMaterial_0.gStageArg_0[index_2].w == int(0);
    }
    if(_S4)
    {
        return float2(0.0, 0.0);
    }
    return BumpOffset_0(BumpMatrix_0(index_2), texel_1);
}

float2 DropSlope_0(float2 uv_1, float2 uvDx_0, float2 uvDy_0)
{
    uint width_0;
    uint height_0;
    tex0_0.GetDimensions(width_0, height_0);
    float2 size_0 = float2(float(width_0), float(height_0));
    float2 grad_0 = (tex0_0.SampleLevel(tex0Sampler_0, uv_1, 0.0).xy * 255.0 - 128.0) / 240.0;
    float2 jx_0 = uvDx_0 * size_0;
    float2 jy_0 = uvDy_0 * size_0;
    return float2(dot(grad_0, jx_0), dot(grad_0, jy_0)) / max(max(length(jx_0), length(jy_0)), 9.99999997475242708e-07);
}

float4 BackdropTexel_0(float2 pixel_0, float2 slope_0)
{
    float2 aspect_0 = float2(SceneFrame_0.gFrameBackdrop_0.x / SceneFrame_0.gFrameBackdrop_0.y, 1.0);
    float2 uv_2 = pixel_0 * SceneFrame_0.gFrameBackdrop_0.xy + slope_0 * SceneFrame_0.gFrameRefract_0.x * aspect_0;
    float2 blur_0 = SceneFrame_0.gFrameRefract_0.y * aspect_0;
    float _S5 = blur_0.x;
    float _S6 = blur_0.y;
    return float4((tex1_0.SampleLevel(tex1Sampler_0, uv_2 + blur_0, 0.0).xyz + tex1_0.SampleLevel(tex1Sampler_0, uv_2 - blur_0, 0.0).xyz + tex1_0.SampleLevel(tex1Sampler_0, uv_2 + float2(_S5, - _S6), 0.0).xyz + tex1_0.SampleLevel(tex1Sampler_0, uv_2 + float2(- _S5, _S6), 0.0).xyz) * (0.25 * (1.0 - SceneFrame_0.gFrameRefract_0.z * saturate(2.0 * length(slope_0)))), 1.0);
}

float4 SelectArg_0(int arg_0, float4 current_0, float4 texel_2, float4 diffuse_2, float4 factor_0)
{
    int source_0 = arg_0 & int(15);
    float4 result_0;
    if(source_0 == int(0))
    {
        result_0 = diffuse_2;
    }
    else
    {
        if(source_0 == int(2))
        {
            result_0 = texel_2;
        }
        else
        {
            if(source_0 == int(3))
            {
                result_0 = factor_0;
            }
            else
            {
                result_0 = current_0;
            }
        }
    }
    return result_0;
}

float4 Combine_0(int op_0, float4 a1_0, float4 a2_0, float4 current_1, float4 texel_3, float4 factor_1)
{
    float4 result_1;
    if(op_0 == int(2))
    {
        result_1 = a1_0;
    }
    else
    {
        if(op_0 == int(3))
        {
            result_1 = a2_0;
        }
        else
        {
            if(op_0 == int(4))
            {
                result_1 = a1_0 * a2_0;
            }
            else
            {
                if(op_0 == int(5))
                {
                    result_1 = a1_0 * a2_0 * 2.0;
                }
                else
                {
                    if(op_0 == int(7))
                    {
                        result_1 = a1_0 + a2_0;
                    }
                    else
                    {
                        if(op_0 == int(13))
                        {
                            result_1 = lerp(a2_0, a1_0, (float4)texel_3.w);
                        }
                        else
                        {
                            if(op_0 == int(14))
                            {
                                result_1 = lerp(a2_0, a1_0, (float4)factor_1.w);
                            }
                            else
                            {
                                if(op_0 == int(16))
                                {
                                    result_1 = lerp(a2_0, a1_0, (float4)current_1.w);
                                }
                                else
                                {
                                    result_1 = current_1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result_1;
}

float4 Stage_0(int colorOp_0, int colorArg1_0, int colorArg2_0, int alphaOp_0, int alphaArg1_0, int alphaArg2_0, float4 current_2, float4 texel_4, float4 diffuse_3, float4 factor_2)
{
    return float4(Combine_0(colorOp_0, SelectArg_0(colorArg1_0, current_2, texel_4, diffuse_3, factor_2), SelectArg_0(colorArg2_0, current_2, texel_4, diffuse_3, factor_2), current_2, texel_4, factor_2).xyz, Combine_0(alphaOp_0, SelectArg_0(alphaArg1_0, current_2, texel_4, diffuse_3, factor_2), SelectArg_0(alphaArg2_0, current_2, texel_4, diffuse_3, factor_2), current_2, texel_4, factor_2).w);
}

float4 StageFromConstants_0(int index_3, float4 current_3, float4 texel_5, float4 diffuse_4)
{
    int4 op_1 = SceneMaterial_0.gStageOp_0[index_3];
    int4 arg_1 = SceneMaterial_0.gStageArg_0[index_3];
    bool _S7;
    if(SceneMaterial_0.gStageArg_0[index_3].w == int(2))
    {
        _S7 = texel_5.w < 0.5;
    }
    else
    {
        _S7 = false;
    }
    if(_S7)
    {
        discard;
    }
    return Stage_0(op_1.x, op_1.y, op_1.z, op_1.w, arg_1.x, arg_1.y, current_3, texel_5, diffuse_4, SceneMaterial_0.gTextureFactor_0);
}

float4 PSMain(VSOut_0 i_1) : SV_TARGET
{
    float4 current_4 = i_1.diffuse_1;
    float4 white_0 = float4(1.0, 1.0, 1.0, 1.0);
    float2 uv0_1 = SelectUv_0(i_1, SceneMaterial_0.gStageArg_0[int(0)].z);
    float2 uv0Dx_0 = ddx(uv0_1);
    float2 uv0Dy_0 = ddy(uv0_1);
    float4 t0_0 = tex0_0.Sample(tex0Sampler_0, uv0_1);
    float4 _S8 = tex1_0.Sample(tex1Sampler_0, SelectUv_0(i_1, SceneMaterial_0.gStageArg_0[int(1)].z) + BumpOffsetFromConstants_0(int(0), t0_0));
    bool _S9;
    if((SceneMaterial_0.gMatFlags_0.w & int(256)) != int(0))
    {
        _S9 = t0_0.w > 0.0;
    }
    else
    {
        _S9 = false;
    }
    float4 t1_0;
    if(_S9)
    {
        t1_0 = BackdropTexel_0(i_1.pos_0.xy, DropSlope_0(uv0_1, uv0Dx_0, uv0Dy_0));
    }
    else
    {
        t1_0 = _S8;
    }
    float4 t2_0 = tex2_0.Sample(tex2Sampler_0, SelectUv_0(i_1, SceneMaterial_0.gStageArg_0[int(2)].z) + BumpOffsetFromConstants_0(int(1), t1_0));
    float4 _S10 = tex3_0.Sample(tex3Sampler_0, SelectUv_0(i_1, SceneMaterial_0.gStageArg_0[int(3)].z) + BumpOffsetFromConstants_0(int(2), t2_0));
    float4 t0_1;
    if(SceneMaterial_0.gStageArg_0[int(0)].w == int(0))
    {
        t0_1 = white_0;
    }
    else
    {
        t0_1 = t0_0;
    }
    if(SceneMaterial_0.gStageArg_0[int(1)].w == int(0))
    {
        t1_0 = white_0;
    }
    float4 t2_1;
    if(SceneMaterial_0.gStageArg_0[int(2)].w == int(0))
    {
        t2_1 = white_0;
    }
    else
    {
        t2_1 = t2_0;
    }
    float4 t3_0;
    if(SceneMaterial_0.gStageArg_0[int(3)].w == int(0))
    {
        t3_0 = white_0;
    }
    else
    {
        t3_0 = _S10;
    }
    if(SceneMaterial_0.gStageOp_0[int(0)].x > int(1))
    {
        float4 _S11 = StageFromConstants_0(int(0), current_4, t0_1, i_1.diffuse_1);
        current_4 = _S11;
        if(SceneMaterial_0.gStageOp_0[int(1)].x > int(1))
        {
            float4 _S12 = StageFromConstants_0(int(1), current_4, t1_0, i_1.diffuse_1);
            current_4 = _S12;
            if(SceneMaterial_0.gStageOp_0[int(2)].x > int(1))
            {
                float4 _S13 = StageFromConstants_0(int(2), current_4, t2_1, i_1.diffuse_1);
                current_4 = _S13;
                if(SceneMaterial_0.gStageOp_0[int(3)].x > int(1))
                {
                    float4 _S14 = StageFromConstants_0(int(3), current_4, t3_0, i_1.diffuse_1);
                    current_4 = _S14;
                }
            }
        }
    }
    if(SceneMaterial_0.gMatFlags_0.z != int(0))
    {
        _S9 = current_4.w <= SceneMaterial_0.gAlphaRef_0.x;
    }
    else
    {
        _S9 = false;
    }
    if(_S9)
    {
        discard;
    }
    current_4.xyz = saturate(current_4.xyz + i_1.specular_1.xyz);
    current_4.xyz = lerp(SceneEnvironment_0.gFogColor_0.xyz, current_4.xyz, (float3)i_1.fog_0);
    return current_4;
}

