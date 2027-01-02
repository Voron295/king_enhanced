// Сгенерировано tools/shaders/build_shaders.py из SceneForwardHdr.slang (PSForwardHdr), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

struct _MatrixStorage_float4x4natural_0
{
    float4  data_0[int(4)];
};

struct SLANG_ParameterGroup_SceneObject_natural_0
{
    _MatrixStorage_float4x4natural_0 gWorld_0;
    int4 gObjectFlags_0;
    float4  gEnvMatrix_0[int(4)];
    float4 gEnvCamera_0;
};

cbuffer SceneObject_0 : register(b3)
{
    SLANG_ParameterGroup_SceneObject_natural_0 SceneObject_0;
}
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
struct DeferredLight_0
{
    float4 position_1;
    float4 color_0;
    float4 direction_1;
    float4 attenuation_1;
    float4 spot_1;
    float4 up_0;
    float4 beam_0;
    float4 shadow_0;
};

struct SLANG_ParameterGroup_SceneLights_0
{
    int4 gObjectLightCount_0;
    float4 gLateParams_0;
    DeferredLight_0  gObjectLights_0[int(10)];
    float4 gInterior_0;
    float4 gInteriorSun_0;
};

cbuffer SceneLights_0 : register(b5)
{
    SLANG_ParameterGroup_SceneLights_0 SceneLights_0;
}
Texture2D<float4 > tex4_0 : register(t4);

struct SLANG_ParameterGroup_DeferredShadows_0
{
    float4  gShadowMatrix_0[int(64)];
    float4  gShadowRect_0[int(16)];
    float4 gShadowParams_0;
    float4  gCascadeMatrix_0[int(16)];
    float4 gCascadeSplit_0;
    float4 gCascadeTexel_0;
    float4 gCascadeParams_0;
    float4 gCascadePcf_0;
    float4  gCascadeCenter_0[int(4)];
    float4 gShadowFilter_0;
};

cbuffer DeferredShadows_0 : register(b6)
{
    SLANG_ParameterGroup_DeferredShadows_0 DeferredShadows_0;
}
Texture2D<float > tex8_0 : register(t8);

SamplerComparisonState tex8Sampler_0 : register(s8);

Texture2DArray<float > tex9_0 : register(t9);

SamplerComparisonState tex9Sampler_0 : register(s9);

Texture2D<float4 > tex15_0 : register(t15);

SamplerState tex15Sampler_0 : register(s15);

float3 FacingNormal_0(float3 normal_0, float3 viewPos_0)
{
    float3 geometric_0 = normalize(cross(ddx(viewPos_0), ddy(viewPos_0)));
    float3 geometric_1;
    if(dot(geometric_0, viewPos_0) > 0.0)
    {
        geometric_1 = - geometric_0;
    }
    else
    {
        geometric_1 = geometric_0;
    }
    float len_0 = length(normal_0);
    float3 _S1;
    if(len_0 > 9.99999997475242708e-07)
    {
        _S1 = normal_0 / len_0;
    }
    else
    {
        _S1 = float3(0.0, 0.0, -1.0);
    }
    if(dot(_S1, geometric_1) < -0.89999997615814209)
    {
        geometric_1 = - _S1;
    }
    else
    {
        geometric_1 = _S1;
    }
    return geometric_1;
}

float LitAlpha_0()
{
    int fade_0;
    if((SceneObject_0.gObjectFlags_0.w & int(4)) != int(0))
    {
        fade_0 = SceneObject_0.gObjectFlags_0.w >> int(8) & int(255);
    }
    else
    {
        fade_0 = int(-1);
    }
    bool _S2;
    if(fade_0 >= int(0))
    {
        _S2 = SceneMaterial_0.gMatSources_0.x == int(0);
    }
    else
    {
        _S2 = false;
    }
    if(_S2)
    {
        float alpha_0 = SceneMaterial_0.gMatParams_0.z * float(fade_0) * 0.00392156885936856;
        float _S3;
        if(alpha_0 > 0.99000000953674316)
        {
            _S3 = 1.0;
        }
        else
        {
            _S3 = alpha_0;
        }
        return _S3;
    }
    return SceneMaterial_0.gMatDiffuse_0.w;
}

struct GVSOut_0
{
    float4 pos_0 : SV_Position;
    float4 diffuse_1 : COLOR0;
    float4 normal_1 : TEXCOORD4;
    float4 view_0 : TEXCOORD5;
    float2 uv0_0 : TEXCOORD0;
    float2 uv1_0 : TEXCOORD1;
    float2 uv2_0 : TEXCOORD2;
    float2 uv3_0 : TEXCOORD3;
};

float2 GSelectUv_0(GVSOut_0 i_0, int index_0)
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
        float _S4 = m_0.x;
        float c_0 = cos(angle_0) * _S4;
        float s_0 = sin(angle_0) * _S4;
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
    float _S5 = d_0.x;
    float _S6 = d_0.y;
    return float2(m_2.x * _S5 + m_2.z * _S6, m_2.y * _S5 + m_2.w * _S6);
}

float2 BumpOffsetFromConstants_0(int index_2, float4 texel_1)
{
    bool _S7;
    if(SceneMaterial_0.gStageOp_0[index_2].x != int(22))
    {
        _S7 = true;
    }
    else
    {
        _S7 = SceneMaterial_0.gStageArg_0[index_2].w == int(0);
    }
    if(_S7)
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
    float _S8 = blur_0.x;
    float _S9 = blur_0.y;
    return float4((tex1_0.SampleLevel(tex1Sampler_0, uv_2 + blur_0, 0.0).xyz + tex1_0.SampleLevel(tex1Sampler_0, uv_2 - blur_0, 0.0).xyz + tex1_0.SampleLevel(tex1Sampler_0, uv_2 + float2(_S8, - _S9), 0.0).xyz + tex1_0.SampleLevel(tex1Sampler_0, uv_2 + float2(- _S8, _S9), 0.0).xyz) * (0.25 * (1.0 - SceneFrame_0.gFrameRefract_0.z * saturate(2.0 * length(slope_0)))), 1.0);
}

float3 LinearToSrgb_0(float3 c_1)
{
    float3 _S10 = saturate(c_1);
    float3 low_0 = _S10 * 12.92000007629394531;
    float3 high_0 = 1.0549999475479126 * pow(_S10, (float3)0.4166666567325592) - 0.05499999970197678;
    float _S11;
    if(_S10.x <= 0.00313080009073019)
    {
        _S11 = low_0.x;
    }
    else
    {
        _S11 = high_0.x;
    }
    float _S12;
    if(_S10.y <= 0.00313080009073019)
    {
        _S12 = low_0.y;
    }
    else
    {
        _S12 = high_0.y;
    }
    float _S13;
    if(_S10.z <= 0.00313080009073019)
    {
        _S13 = low_0.z;
    }
    else
    {
        _S13 = high_0.z;
    }
    return float3(_S11, _S12, _S13);
}

float4 GammaTexel_0(float4 t_0, bool fromView_0)
{
    float4 _S14;
    if(fromView_0)
    {
        _S14 = float4(LinearToSrgb_0(t_0.xyz), t_0.w);
    }
    else
    {
        _S14 = t_0;
    }
    return _S14;
}

bool IsWet_0()
{
    return (SceneObject_0.gObjectFlags_0.x & int(64)) != int(0);
}

float4 WithoutEnvironment_0(float4 t_1, int stage_0)
{
    bool environment_0;
    if(IsWet_0())
    {
        environment_0 = (SceneObject_0.gObjectFlags_0.x >> int(16) & int(3)) == stage_0;
    }
    else
    {
        environment_0 = false;
    }
    float4 _S15;
    if(environment_0)
    {
        _S15 = float4(0.0, 0.0, 0.0, t_1.w);
    }
    else
    {
        _S15 = t_1;
    }
    return _S15;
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
    bool _S16;
    if(SceneMaterial_0.gStageArg_0[index_3].w == int(2))
    {
        _S16 = texel_5.w < 0.5;
    }
    else
    {
        _S16 = false;
    }
    if(_S16)
    {
        discard;
    }
    return Stage_0(op_1.x, op_1.y, op_1.z, op_1.w, arg_1.x, arg_1.y, current_3, texel_5, diffuse_4, SceneMaterial_0.gTextureFactor_0);
}

float4 StagesFromConstants_0(float4 diffuse_5, float4 t0_0, float4 t1_0, float4 t2_0, float4 t3_0)
{
    float4 current_4;
    if(SceneMaterial_0.gStageOp_0[int(0)].x > int(1))
    {
        float4 current_5 = StageFromConstants_0(int(0), diffuse_5, t0_0, diffuse_5);
        if(SceneMaterial_0.gStageOp_0[int(1)].x > int(1))
        {
            float4 current_6 = StageFromConstants_0(int(1), current_5, t1_0, diffuse_5);
            if(SceneMaterial_0.gStageOp_0[int(2)].x > int(1))
            {
                float4 current_7 = StageFromConstants_0(int(2), current_6, t2_0, diffuse_5);
                if(SceneMaterial_0.gStageOp_0[int(3)].x > int(1))
                {
                    float4 _S17 = StageFromConstants_0(int(3), current_7, t3_0, diffuse_5);
                    current_4 = _S17;
                }
                else
                {
                    current_4 = current_7;
                }
            }
            else
            {
                current_4 = current_6;
            }
        }
        else
        {
            current_4 = current_5;
        }
    }
    else
    {
        current_4 = diffuse_5;
    }
    return current_4;
}

bool IsFoliage_0()
{
    return (SceneObject_0.gObjectFlags_0.x & int(16)) != int(0);
}

float4 AmbientDiffuse_0(float4 litDiffuse_0)
{
    if(IsFoliage_0())
    {
        return float4(saturate(litDiffuse_0.xyz * SceneEnvironment_0.gAmbient_0.xyz), litDiffuse_0.w);
    }
    return float4(saturate(SceneMaterial_0.gMatEmissive_0.xyz + SceneMaterial_0.gMatAmbient_0.xyz * SceneEnvironment_0.gAmbient_0.xyz), litDiffuse_0.w);
}

struct GStages_0
{
    float4 c1_0;
    float4 c0_0;
    float4 base_0;
};

GStages_0 ShadeStages_0(GVSOut_0 i_1, float4 litDiffuse_1, bool lit_0)
{
    bool views_0 = (SceneObject_0.gObjectFlags_0.x & int(1)) == int(0);
    float4 white_0 = float4(1.0, 1.0, 1.0, 1.0);
    float4 r0_0 = tex0_0.Sample(tex0Sampler_0, GSelectUv_0(i_1, SceneMaterial_0.gStageArg_0[int(0)].z));
    float2 dropUv_0 = GSelectUv_0(i_1, SceneMaterial_0.gStageArg_0[int(0)].z);
    float2 dropDx_0 = ddx(dropUv_0);
    float2 dropDy_0 = ddy(dropUv_0);
    float4 _S18 = tex1_0.Sample(tex1Sampler_0, GSelectUv_0(i_1, SceneMaterial_0.gStageArg_0[int(1)].z) + BumpOffsetFromConstants_0(int(0), r0_0));
    bool _S19;
    if((SceneMaterial_0.gMatFlags_0.w & int(256)) != int(0))
    {
        _S19 = r0_0.w > 0.0;
    }
    else
    {
        _S19 = false;
    }
    float4 r1_0;
    if(_S19)
    {
        r1_0 = BackdropTexel_0(i_1.pos_0.xy, DropSlope_0(dropUv_0, dropDx_0, dropDy_0));
    }
    else
    {
        r1_0 = _S18;
    }
    float4 r2_0 = tex2_0.Sample(tex2Sampler_0, GSelectUv_0(i_1, SceneMaterial_0.gStageArg_0[int(2)].z) + BumpOffsetFromConstants_0(int(1), r1_0));
    float4 r3_0 = tex3_0.Sample(tex3Sampler_0, GSelectUv_0(i_1, SceneMaterial_0.gStageArg_0[int(3)].z) + BumpOffsetFromConstants_0(int(2), r2_0));
    float4 t0_1;
    if(SceneMaterial_0.gStageArg_0[int(0)].w == int(0))
    {
        t0_1 = white_0;
    }
    else
    {
        if(views_0)
        {
            _S19 = SceneMaterial_0.gStageOp_0[int(0)].x != int(22);
        }
        else
        {
            _S19 = false;
        }
        t0_1 = WithoutEnvironment_0(GammaTexel_0(r0_0, _S19), int(0));
    }
    float4 t1_1;
    if(SceneMaterial_0.gStageArg_0[int(1)].w == int(0))
    {
        t1_1 = white_0;
    }
    else
    {
        if(views_0)
        {
            _S19 = SceneMaterial_0.gStageOp_0[int(1)].x != int(22);
        }
        else
        {
            _S19 = false;
        }
        t1_1 = WithoutEnvironment_0(GammaTexel_0(r1_0, _S19), int(1));
    }
    float4 t2_1;
    if(SceneMaterial_0.gStageArg_0[int(2)].w == int(0))
    {
        t2_1 = white_0;
    }
    else
    {
        if(views_0)
        {
            _S19 = SceneMaterial_0.gStageOp_0[int(2)].x != int(22);
        }
        else
        {
            _S19 = false;
        }
        t2_1 = WithoutEnvironment_0(GammaTexel_0(r2_0, _S19), int(2));
    }
    float4 t3_1;
    if(SceneMaterial_0.gStageArg_0[int(3)].w == int(0))
    {
        t3_1 = white_0;
    }
    else
    {
        if(views_0)
        {
            _S19 = SceneMaterial_0.gStageOp_0[int(3)].x != int(22);
        }
        else
        {
            _S19 = false;
        }
        t3_1 = WithoutEnvironment_0(GammaTexel_0(r3_0, _S19), int(3));
    }
    GStages_0 s_1;
    if(lit_0)
    {
        r1_0 = litDiffuse_1;
    }
    else
    {
        r1_0 = i_1.diffuse_1;
    }
    float4 _S20 = StagesFromConstants_0(r1_0, t0_1, t1_1, t2_1, t3_1);
    s_1.c1_0 = _S20;
    s_1.c0_0 = _S20;
    s_1.base_0 = s_1.c1_0;
    if(lit_0)
    {
        float4 _S21 = StagesFromConstants_0(float4(0.0, 0.0, 0.0, litDiffuse_1.w), t0_1, t1_1, t2_1, t3_1);
        s_1.c0_0 = _S21;
        float4 _S22 = StagesFromConstants_0(AmbientDiffuse_0(litDiffuse_1), t0_1, t1_1, t2_1, t3_1);
        s_1.base_0 = _S22;
    }
    if(SceneMaterial_0.gMatFlags_0.z != int(0))
    {
        _S19 = s_1.c1_0.w <= SceneMaterial_0.gAlphaRef_0.x;
    }
    else
    {
        _S19 = false;
    }
    if(_S19)
    {
        discard;
    }
    return s_1;
}

float ViewFog_0(GVSOut_0 i_2)
{
    float fog_0;
    if(i_2.view_0.w != 0.0)
    {
        fog_0 = saturate((SceneEnvironment_0.gFogRange_0.y - abs(i_2.view_0.z)) / (SceneEnvironment_0.gFogRange_0.y - SceneEnvironment_0.gFogRange_0.x));
    }
    else
    {
        fog_0 = 1.0;
    }
    return fog_0;
}

float3 SrgbToLinear_0(float3 c_2)
{
    float3 a_0 = abs(c_2);
    float3 low_1 = a_0 / 12.92000007629394531;
    float3 high_1 = pow((a_0 + 0.05499999970197678) / 1.0549999475479126, (float3)2.40000009536743164);
    float3 _S23 = float3(sign(c_2));
    float _S24;
    if(a_0.x <= 0.04044999927282333)
    {
        _S24 = low_1.x;
    }
    else
    {
        _S24 = high_1.x;
    }
    float _S25;
    if(a_0.y <= 0.04044999927282333)
    {
        _S25 = low_1.y;
    }
    else
    {
        _S25 = high_1.y;
    }
    float _S26;
    if(a_0.z <= 0.04044999927282333)
    {
        _S26 = low_1.z;
    }
    else
    {
        _S26 = high_1.z;
    }
    return _S23 * float3(_S24, _S25, _S26);
}

float CascadeMeasure_0(int cascade_0, float3 pos_1)
{
    float _S27;
    if(DeferredShadows_0.gCascadeParams_0.w > 0.5)
    {
        _S27 = length(pos_1 - DeferredShadows_0.gCascadeCenter_0[cascade_0].xyz);
    }
    else
    {
        _S27 = pos_1.z;
    }
    return _S27;
}

float CascadeKernelScale_0(int cascade_1)
{
    bool _S28;
    if(DeferredShadows_0.gShadowFilter_0.z < 0.5)
    {
        _S28 = true;
    }
    else
    {
        _S28 = DeferredShadows_0.gCascadeTexel_0[cascade_1] <= 0.0;
    }
    if(_S28)
    {
        return 1.0;
    }
    return min(1.0, DeferredShadows_0.gCascadeTexel_0[int(0)] / DeferredShadows_0.gCascadeTexel_0[cascade_1]);
}

int ScaledPcfMode_0(int mode_0, float scale_0)
{
    int _S29 = mode_0 - int(3);
    return int(3) + clamp(int(floor((float(int(3) + int(2) * _S29) * scale_0 - 1.0) * 0.5 + 0.5)), int(1), _S29 + int(1)) - int(1);
}

float FilterReach_0(int mode_1, float radius_0)
{
    if(mode_1 == int(1))
    {
        return radius_0 * 0.5;
    }
    bool _S30;
    if(mode_1 == int(2))
    {
        _S30 = true;
    }
    else
    {
        _S30 = mode_1 == int(6);
    }
    if(_S30)
    {
        return radius_0;
    }
    if(mode_1 >= int(3))
    {
        _S30 = mode_1 <= int(5);
    }
    else
    {
        _S30 = false;
    }
    if(_S30)
    {
        return float(mode_1 - int(3)) + 1.5;
    }
    return 0.0;
}

float NormalBiasScale_0(float reach_0)
{
    float _S31;
    if(DeferredShadows_0.gShadowFilter_0.y > 0.5)
    {
        _S31 = max(1.0, reach_0);
    }
    else
    {
        _S31 = 1.0;
    }
    return _S31;
}

float3 CascadeCoord_0(int cascade_2, float3 p_0)
{
    int row_0 = cascade_2 * int(4);
    return p_0.x * DeferredShadows_0.gCascadeMatrix_0[row_0].xyz + p_0.y * DeferredShadows_0.gCascadeMatrix_0[row_0 + int(1)].xyz + p_0.z * DeferredShadows_0.gCascadeMatrix_0[row_0 + int(2)].xyz + DeferredShadows_0.gCascadeMatrix_0[row_0 + int(3)].xyz;
}

struct ShadowTaps_0
{
    float4 bounds_0;
    float layer_0;
    float depth_0;
};

struct ShadowLookup_0
{
    ShadowTaps_0 taps_0;
    float2 uv_3;
    float texel_6;
    int mode_2;
    float radius_1;
    float lit_1;
};

bool CascadeLookup_0(int cascade_3, float3 pos_2, float3 normal_2, float offset_0, out ShadowLookup_0 lookup_0)
{
    int mode_3 = int(DeferredShadows_0.gCascadePcf_0.x + 0.5);
    float scale_1 = CascadeKernelScale_0(cascade_3);
    bool _S32;
    if(mode_3 >= int(3))
    {
        _S32 = mode_3 <= int(5);
    }
    else
    {
        _S32 = false;
    }
    int mode_4;
    float scale_2;
    if(_S32)
    {
        mode_4 = ScaledPcfMode_0(mode_3, scale_1);
        scale_2 = 1.0;
    }
    else
    {
        mode_4 = mode_3;
        scale_2 = scale_1;
    }
    float reach_1 = FilterReach_0(mode_4, DeferredShadows_0.gCascadePcf_0.y) * scale_2;
    float3 s_2 = CascadeCoord_0(cascade_3, pos_2 + normal_2 * (offset_0 * NormalBiasScale_0(reach_1) * DeferredShadows_0.gCascadeTexel_0[cascade_3]));
    float texel_7 = DeferredShadows_0.gCascadeParams_0.z;
    float margin_0 = (reach_1 + 1.0) * texel_7;
    float edge_0 = texel_7 * 0.5;
    float _S33 = 1.0 - edge_0;
    float _S34 = float(cascade_3);
    float _S35 = s_2.z;
    lookup_0.taps_0.bounds_0 = float4(edge_0, edge_0, _S33, _S33);
    lookup_0.taps_0.layer_0 = _S34;
    lookup_0.taps_0.depth_0 = _S35;
    lookup_0.uv_3 = s_2.xy;
    lookup_0.texel_6 = texel_7 * scale_2;
    lookup_0.mode_2 = mode_4;
    lookup_0.radius_1 = DeferredShadows_0.gCascadePcf_0.y;
    if(_S35 >= 1.0)
    {
        scale_2 = 1.0;
    }
    else
    {
        scale_2 = -1.0;
    }
    lookup_0.lit_1 = scale_2;
    float _S36 = s_2.x;
    if(_S36 < margin_0)
    {
        _S32 = true;
    }
    else
    {
        _S32 = s_2.y < margin_0;
    }
    if(_S32)
    {
        _S32 = true;
    }
    else
    {
        _S32 = _S36 > 1.0 - margin_0;
    }
    if(_S32)
    {
        _S32 = true;
    }
    else
    {
        _S32 = s_2.y > 1.0 - margin_0;
    }
    return !_S32;
}

bool CascadeLookups_0(DeferredLight_0 light_0, float3 pos_3, float3 normal_3, out ShadowLookup_0 first_0, out ShadowLookup_0 second_0, out float blend_0)
{
    int _S37 = int(DeferredShadows_0.gCascadeParams_0.x + 0.5);
    blend_0 = 0.0;
    int c_3 = int(0);
    float _S38 = light_0.shadow_0.z;
    for(;;)
    {
        if(c_3 < int(4))
        {
        }
        else
        {
            break;
        }
        if(c_3 >= _S37)
        {
            break;
        }
        float split_0 = DeferredShadows_0.gCascadeSplit_0[c_3];
        float measure_0 = CascadeMeasure_0(c_3, pos_3);
        bool _S39;
        if(measure_0 > DeferredShadows_0.gCascadeSplit_0[c_3])
        {
            _S39 = true;
        }
        else
        {
            bool _S40 = CascadeLookup_0(c_3, pos_3, normal_3, _S38, first_0);
            _S39 = !_S40;
        }
        if(_S39)
        {
            c_3 = c_3 + int(1);
            continue;
        }
        second_0 = first_0;
        float start_0;
        if(c_3 > int(0))
        {
            start_0 = DeferredShadows_0.gCascadeSplit_0[c_3 - int(1)];
        }
        else
        {
            start_0 = DeferredShadows_0.gCascadePcf_0.w;
        }
        float band_0 = (split_0 - start_0) * DeferredShadows_0.gCascadeParams_0.y;
        if(band_0 > 0.0)
        {
            start_0 = saturate((measure_0 - (split_0 - band_0)) / band_0);
        }
        else
        {
            start_0 = 0.0;
        }
        blend_0 = start_0;
        if(start_0 > 0.0)
        {
            if(c_3 + int(1) >= _S37)
            {
                second_0.lit_1 = 1.0;
            }
            else
            {
                bool _S41 = CascadeLookup_0(c_3 + int(1), pos_3, normal_3, _S38, second_0);
                if(!_S41)
                {
                    blend_0 = 0.0;
                }
            }
        }
        return true;
    }
    return false;
}

float ShadowTaps_Tap_0(ShadowTaps_0 this_0, float2 uv_4)
{
    float2 c_4 = clamp(uv_4, this_0.bounds_0.xy, this_0.bounds_0.zw);
    if(this_0.layer_0 < 0.0)
    {
        return tex8_0.SampleCmpLevelZero(tex8Sampler_0, c_4, this_0.depth_0);
    }
    return tex9_0.SampleCmpLevelZero(tex9Sampler_0, float3(c_4, this_0.layer_0), this_0.depth_0);
}

void PcfAxis_0(int size_1, float s_3, out float4 w_0, out float4 o_0)
{
    if(size_1 == int(3))
    {
        float _S42 = 2.0 * s_3;
        float _S43 = 3.0 - _S42;
        float _S44 = 1.0 + _S42;
        w_0 = float4(_S43, _S44, 0.0, 0.0);
        o_0 = float4((2.0 - s_3) / _S43 - 1.0, s_3 / _S44 + 1.0, 0.0, 0.0);
    }
    else
    {
        if(size_1 == int(5))
        {
            float _S45 = 3.0 * s_3;
            float _S46 = 4.0 - _S45;
            float _S47 = 1.0 + _S45;
            w_0 = float4(_S46, 7.0, _S47, 0.0);
            o_0 = float4((3.0 - 2.0 * s_3) / _S46 - 2.0, (3.0 + s_3) / 7.0, s_3 / _S47 + 2.0, 0.0);
        }
        else
        {
            float _S48 = 5.0 * s_3;
            float _S49 = _S48 - 6.0;
            float _S50 = 11.0 * s_3;
            float _S51 = _S50 - 28.0;
            float _S52 = - (_S50 + 17.0);
            float _S53 = - (_S48 + 1.0);
            w_0 = float4(_S49, _S51, _S52, _S53);
            float _S54 = 4.0 * s_3;
            o_0 = float4((_S54 - 5.0) / _S49 - 3.0, (_S54 - 16.0) / _S51 - 1.0, - (7.0 * s_3 + 5.0) / _S52 + 1.0, - s_3 / _S53 + 3.0);
        }
    }
    return;
}

float FilterPcf_0(ShadowTaps_0 taps_1, float2 uv_5, float texel_8, int size_2)
{
    float2 _S55 = uv_5 / texel_8 + 0.5;
    float2 base_1 = floor(_S55);
    float2 s_4 = _S55 - base_1;
    float2 _S56 = (base_1 - 0.5) * texel_8;
    float4 wu_0;
    float4 ou_0;
    PcfAxis_0(size_2, s_4.x, wu_0, ou_0);
    float4 wv_0;
    float4 ov_0;
    PcfAxis_0(size_2, s_4.y, wv_0, ov_0);
    int _S57 = size_2 / int(2) + int(1);
    int y_0 = int(0);
    float sum_0 = 0.0;
    float4 one_0 = float4(1.0, 1.0, 1.0, 1.0);
    for(;;)
    {
        if(y_0 < int(4))
        {
        }
        else
        {
            break;
        }
        if(y_0 >= _S57)
        {
            break;
        }
        int x_0 = int(0);
        for(;;)
        {
            if(x_0 < int(4))
            {
            }
            else
            {
                break;
            }
            if(x_0 >= _S57)
            {
                break;
            }
            float sum_1 = sum_0 + wu_0[x_0] * wv_0[y_0] * ShadowTaps_Tap_0(taps_1, _S56 + float2(ou_0[x_0], ov_0[y_0]) * texel_8);
            x_0 = x_0 + int(1);
            sum_0 = sum_1;
        }
        y_0 = y_0 + int(1);
    }
    return sum_0 / (dot(wu_0, one_0) * dot(wv_0, one_0));
}

float InterleavedGradientNoise_0(float2 pixel_1)
{
    return frac(52.98291778564453125 * frac(dot(floor(pixel_1), float2(0.06711056083440781, 0.00583714991807938))));
}

float FilterDisk_0(ShadowTaps_0 taps_2, float2 uv_6, float radius_2, int count_0, float2 pixel_2)
{
    float _S58 = 6.28318548202514648 * InterleavedGradientNoise_0(pixel_2);
    int i_3 = int(0);
    float sum_2 = 0.0;
    float _S59 = float(count_0);
    for(;;)
    {
        if(i_3 < int(32))
        {
        }
        else
        {
            break;
        }
        if(i_3 >= count_0)
        {
            break;
        }
        float angle_1 = float(i_3) * 2.3999631404876709 + _S58;
        float sum_3 = sum_2 + ShadowTaps_Tap_0(taps_2, uv_6 + float2(cos(angle_1), sin(angle_1)) * (sqrt((float(i_3) + 0.5) / _S59) * radius_2));
        i_3 = i_3 + int(1);
        sum_2 = sum_3;
    }
    return sum_2 / _S59;
}

float FilterShadow_0(ShadowTaps_0 taps_3, float2 uv_7, float texel_9, int mode_5, float radius_3, float2 pixel_3)
{
    if(mode_5 == int(1))
    {
        float h_0 = radius_3 * texel_9 * 0.5;
        float _S60 = - h_0;
        return (ShadowTaps_Tap_0(taps_3, uv_7 + float2(_S60, _S60)) + ShadowTaps_Tap_0(taps_3, uv_7 + float2(h_0, _S60)) + ShadowTaps_Tap_0(taps_3, uv_7 + float2(_S60, h_0)) + ShadowTaps_Tap_0(taps_3, uv_7 + float2(h_0, h_0))) * 0.25;
    }
    if(mode_5 == int(2))
    {
        int y_1 = int(-1);
        float lit_2 = 0.0;
        for(;;)
        {
            if(y_1 <= int(1))
            {
            }
            else
            {
                break;
            }
            int x_1 = int(-1);
            for(;;)
            {
                if(x_1 <= int(1))
                {
                }
                else
                {
                    break;
                }
                float lit_3 = lit_2 + ShadowTaps_Tap_0(taps_3, uv_7 + float2(float(x_1), float(y_1)) * (radius_3 * texel_9));
                x_1 = x_1 + int(1);
                lit_2 = lit_3;
            }
            y_1 = y_1 + int(1);
        }
        return lit_2 * 0.1111111119389534;
    }
    bool _S61;
    if(mode_5 >= int(3))
    {
        _S61 = mode_5 <= int(5);
    }
    else
    {
        _S61 = false;
    }
    if(_S61)
    {
        return FilterPcf_0(taps_3, uv_7, texel_9, int(3) + int(2) * (mode_5 - int(3)));
    }
    if(mode_5 == int(6))
    {
        return FilterDisk_0(taps_3, uv_7, radius_3 * texel_9, clamp(int(DeferredShadows_0.gShadowFilter_0.x + 0.5), int(1), int(32)), pixel_3);
    }
    return ShadowTaps_Tap_0(taps_3, uv_7);
}

float LookupLit_0(ShadowLookup_0 lookup_1, float2 pixel_4)
{
    if(lookup_1.lit_1 >= 0.0)
    {
        return lookup_1.lit_1;
    }
    return FilterShadow_0(lookup_1.taps_0, lookup_1.uv_3, lookup_1.texel_6, lookup_1.mode_2, lookup_1.radius_1, pixel_4);
}

float ShadowVisibility_0(DeferredLight_0 light_1, float3 pos_4, float3 normal_4, float2 pixel_5)
{
    int view_1 = int(light_1.shadow_0.x + 0.5) - int(1);
    float _S62 = light_1.shadow_0.y;
    if(_S62 <= 0.0)
    {
        return 1.0;
    }
    ShadowLookup_0 first_1;
    ShadowLookup_0 second_1;
    float blend_1 = 0.0;
    if(view_1 == int(16))
    {
        bool _S63 = CascadeLookups_0(light_1, pos_4, normal_4, first_1, second_1, blend_1);
        if(!_S63)
        {
            return 1.0;
        }
    }
    else
    {
        bool _S64;
        if(view_1 < int(0))
        {
            _S64 = true;
        }
        else
        {
            _S64 = view_1 >= int(16);
        }
        if(_S64)
        {
            return 1.0;
        }
        int mode_6 = int(DeferredShadows_0.gShadowParams_0.y + 0.5);
        float3 p_1 = pos_4 + normal_4 * (light_1.shadow_0.z * NormalBiasScale_0(FilterReach_0(mode_6, DeferredShadows_0.gShadowParams_0.z)) * length(light_1.position_1.xyz - pos_4));
        int row_1 = view_1 * int(4);
        float4 c_5 = p_1.x * DeferredShadows_0.gShadowMatrix_0[row_1] + p_1.y * DeferredShadows_0.gShadowMatrix_0[row_1 + int(1)] + p_1.z * DeferredShadows_0.gShadowMatrix_0[row_1 + int(2)] + DeferredShadows_0.gShadowMatrix_0[row_1 + int(3)];
        float _S65 = c_5.w;
        if(_S65 <= 0.0)
        {
            return 1.0;
        }
        float3 s_5 = c_5.xyz / _S65;
        float4 rect_0 = DeferredShadows_0.gShadowRect_0[view_1];
        float _S66 = s_5.z;
        if(_S66 >= 1.0)
        {
            _S64 = true;
        }
        else
        {
            _S64 = s_5.x < rect_0.x;
        }
        if(_S64)
        {
            _S64 = true;
        }
        else
        {
            _S64 = s_5.y < rect_0.y;
        }
        if(_S64)
        {
            _S64 = true;
        }
        else
        {
            _S64 = s_5.x > rect_0.z;
        }
        if(_S64)
        {
            _S64 = true;
        }
        else
        {
            _S64 = s_5.y > rect_0.w;
        }
        if(_S64)
        {
            return 1.0;
        }
        float texel_10 = DeferredShadows_0.gShadowParams_0.x;
        float edge_1 = texel_10 * 0.5;
        first_1.taps_0.bounds_0 = float4(rect_0.xy + edge_1, rect_0.zw - edge_1);
        first_1.taps_0.layer_0 = -1.0;
        first_1.taps_0.depth_0 = _S66;
        first_1.uv_3 = s_5.xy;
        first_1.texel_6 = texel_10;
        first_1.mode_2 = mode_6;
        first_1.radius_1 = DeferredShadows_0.gShadowParams_0.z;
        first_1.lit_1 = -1.0;
        second_1 = first_1;
    }
    float lit_4 = LookupLit_0(first_1, pixel_5);
    float lit_5;
    if(blend_1 > 0.0)
    {
        lit_5 = lerp(lit_4, LookupLit_0(second_1, pixel_5), blend_1);
    }
    else
    {
        lit_5 = lit_4;
    }
    return lerp(1.0, lit_5, _S62);
}

void AccumulateLight_0(DeferredLight_0 light_2, float3 pos_5, float3 normal_5, float3 toEye_0, float power_0, float visibility_0, float surfaceWrap_0, inout float3 diffuse_6, inout float3 specular_1)
{
    int type_0 = int(light_2.color_0.w);
    float3 color_1 = light_2.color_0.xyz;
    float wrap_0;
    float strength_0;
    float3 toLight_0;
    float3 color_2;
    if(type_0 == int(3))
    {
        toLight_0 = - light_2.direction_1.xyz;
        wrap_0 = surfaceWrap_0;
        strength_0 = 1.0;
        color_2 = color_1;
    }
    else
    {
        float3 delta_0 = light_2.position_1.xyz - pos_5;
        float dist_0 = max(length(delta_0), 9.99999997475242708e-07);
        float _S67 = light_2.position_1.w;
        if(dist_0 >= _S67)
        {
            return;
        }
        float3 toLight_1 = delta_0 / dist_0;
        float ratio_0 = dist_0 / _S67;
        float window_0 = saturate(1.0 - ratio_0 * ratio_0 * ratio_0 * ratio_0);
        float strength_1 = window_0 * window_0 / max(light_2.attenuation_1.x + light_2.attenuation_1.y * dist_0 + light_2.attenuation_1.z * dist_0 * dist_0, 9.99999997475242708e-07);
        if(type_0 == int(2))
        {
            float rho_0 = dot(- toLight_1, light_2.direction_1.xyz);
            float _S68 = light_2.spot_1.y;
            if(rho_0 <= _S68)
            {
                return;
            }
            float _S69 = light_2.spot_1.x;
            if(rho_0 < _S69)
            {
                strength_0 = strength_1 * pow(max((rho_0 - _S68) / max(_S69 - _S68, 9.99999997475242708e-07), 0.0), light_2.direction_1.w);
            }
            else
            {
                strength_0 = strength_1;
            }
            wrap_0 = surfaceWrap_0;
            toLight_0 = color_1;
        }
        else
        {
            if(type_0 == int(4))
            {
                float start_1 = light_2.attenuation_1.w;
                float3 _S70 = - delta_0;
                float3 _S71 = light_2.direction_1.xyz;
                float along_0 = dot(_S70, _S71);
                if(along_0 <= start_1)
                {
                    return;
                }
                float _S72 = max(surfaceWrap_0, light_2.direction_1.w);
                float3 _S73 = light_2.up_0.xyz;
                float3 right_0 = cross(_S71, _S73) * light_2.up_0.w;
                float fade_1 = sqrt(start_1 * 0.5);
                if(fade_1 > 0.0)
                {
                    wrap_0 = smoothstep(start_1, start_1 + fade_1, along_0);
                }
                else
                {
                    wrap_0 = 1.0;
                }
                float height_1 = dot(_S70, _S73) * light_2.beam_0.w - along_0 * light_2.beam_0.z;
                float _S74 = light_2.spot_1.x;
                if(height_1 >= _S74)
                {
                    return;
                }
                float cut_0 = smoothstep(0.0, light_2.spot_1.y, _S74 - height_1);
                float2 spot_2 = float2(dot(_S70, right_0), dot(delta_0, _S73)) / along_0 * light_2.beam_0.x;
                if(dot(spot_2, spot_2) >= 1.0)
                {
                    return;
                }
                float _S75 = light_2.beam_0.y;
                if(_S75 >= 0.0)
                {
                    float3 color_3 = color_1 * tex15_0.SampleLevel(tex15Sampler_0, float2((spot_2.x * 0.5 + 0.5 + _S75) / 2.0, spot_2.y * 0.5 + 0.5), 0.0).xyz;
                    strength_0 = 0.89999997615814209;
                    toLight_0 = color_3;
                }
                else
                {
                    strength_0 = 0.5;
                    toLight_0 = color_1;
                }
                float3 color_4 = toLight_0 * (1.0 - smoothstep(strength_0, 1.0, length(spot_2)));
                float strength_2 = strength_1 * (wrap_0 * cut_0);
                wrap_0 = _S72;
                strength_0 = strength_2;
                toLight_0 = color_4;
            }
            else
            {
                wrap_0 = surfaceWrap_0;
                strength_0 = strength_1;
                toLight_0 = color_1;
            }
        }
        float3 _S76 = toLight_0;
        toLight_0 = toLight_1;
        color_2 = _S76;
    }
    float strength_3 = strength_0 * visibility_0;
    float facing_0 = dot(normal_5, toLight_0);
    float lambert_0 = (facing_0 + wrap_0) / (1.0 + wrap_0);
    if(lambert_0 <= 0.0)
    {
        return;
    }
    diffuse_6 = diffuse_6 + color_2 * lambert_0 * strength_3;
    if(facing_0 <= 0.0)
    {
        return;
    }
    specular_1 = specular_1 + color_2 * pow(max(dot(normal_5, normalize(toLight_0 + toEye_0)), 0.0), power_0) * strength_3;
    return;
}

float4 HdrResult_0(GVSOut_0 i_4, GStages_0 s_6, float3 normal_6)
{
    int flags_0 = SceneObject_0.gObjectFlags_0.x;
    float fog_1 = ViewFog_0(i_4);
    if((flags_0 & int(8)) != int(0))
    {
        float3 tint_0 = saturate(s_6.c1_0.xyz);
        return float4(min(SrgbToLinear_0(tint_0 * saturate(s_6.c1_0.w)) * SceneLights_0.gLateParams_0.x, SrgbToLinear_0(tint_0)) * fog_1, 1.0);
    }
    float3 color_5 = SrgbToLinear_0(saturate(s_6.c1_0.xyz));
    float3 light_3;
    if((flags_0 & int(262144)) != int(0))
    {
        float3 direct_0 = SceneLights_0.gInterior_0.xyz + SceneLights_0.gInteriorSun_0.xyz * tex4_0.Load(int3(int(0), int(0), int(0))).x;
        if((flags_0 & int(2)) != int(0))
        {
            light_3 = SrgbToLinear_0(saturate(s_6.base_0.xyz)) * SceneLights_0.gInterior_0.w + max(color_5 - SrgbToLinear_0(saturate(s_6.c0_0.xyz)), (float3)0.0) * direct_0;
        }
        else
        {
            light_3 = color_5 * (SrgbToLinear_0(saturate(SceneEnvironment_0.gAmbient_0.xyz)) * SceneLights_0.gInterior_0.w + direct_0);
        }
        return float4(lerp(SrgbToLinear_0(SceneEnvironment_0.gFogColor_0.xyz), light_3, (float3)fog_1), s_6.c1_0.w);
    }
    if((flags_0 & int(2)) != int(0))
    {
        float strength_4;
        float3 _S77 = SrgbToLinear_0(saturate(s_6.c0_0.xyz));
        float3 _S78 = (float3)0.0;
        float3 albedo_0 = max(color_5 - _S77, _S78);
        float3 _S79 = i_4.view_0.xyz;
        float3 _S80 = normalize(- _S79);
        float _S81 = clamp(SceneMaterial_0.gMatParams_0.x, 1.0, 256.0);
        float3 _S82 = float3(0.0, 0.0, 0.0);
        float3 diffuse_7 = _S82;
        float3 specular_2 = _S82;
        float3 _S83 = _S79 * SceneLights_0.gLateParams_0.z + normal_6 * SceneLights_0.gLateParams_0.w;
        float sky_0 = 1.0;
        int k_0 = int(0);
        bool _S84 = (flags_0 & int(4)) != int(0);
        float3 base_2 = SrgbToLinear_0(saturate(s_6.base_0.xyz));
        bool _S85 = (flags_0 & int(32)) != int(0);
        float2 _S86 = i_4.pos_0.xy;
        for(;;)
        {
            if(k_0 < int(10))
            {
            }
            else
            {
                break;
            }
            if(k_0 >= SceneLights_0.gObjectLightCount_0.x)
            {
                break;
            }
            DeferredLight_0 light_4 = SceneLights_0.gObjectLights_0[k_0];
            float _S87 = SceneLights_0.gObjectLights_0[k_0].shadow_0.x;
            if(_S87 > 0.5)
            {
                strength_4 = ShadowVisibility_0(light_4, _S83, normal_6, _S86);
            }
            else
            {
                strength_4 = 1.0;
            }
            if(int(_S87 + 0.5) - int(1) == int(16))
            {
                sky_0 = strength_4;
            }
            AccumulateLight_0(light_4, _S83, normal_6, _S80, _S81, strength_4, 0.0, diffuse_7, specular_2);
            k_0 = k_0 + int(1);
        }
        if(_S84)
        {
            strength_4 = saturate(SceneMaterial_0.gMatSpecular_0.x);
        }
        else
        {
            strength_4 = 0.0;
        }
        if(_S85)
        {
            light_3 = max(base_2 - _S77 * ((1.0 - sky_0) * SceneLights_0.gLateParams_0.y), _S78);
        }
        else
        {
            light_3 = base_2;
        }
        light_3 = light_3 + albedo_0 * diffuse_7 + strength_4 * specular_2;
    }
    else
    {
        light_3 = color_5;
    }
    return float4(lerp(SrgbToLinear_0(SceneEnvironment_0.gFogColor_0.xyz), light_3, (float3)fog_1), s_6.c1_0.w);
}

float4 PSForwardHdr(GVSOut_0 i_5) : SV_TARGET
{
    float3 normal_7 = FacingNormal_0(i_5.normal_1.xyz, i_5.view_0.xyz);
    GStages_0 _S88 = ShadeStages_0(i_5, float4(SceneMaterial_0.gMatDiffuse_0.xyz, LitAlpha_0()), (SceneObject_0.gObjectFlags_0.x & int(2)) != int(0));
    return HdrResult_0(i_5, _S88, normal_7);
}

