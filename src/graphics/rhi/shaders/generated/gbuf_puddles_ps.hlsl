// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (PSGBuffer SCENE_SURFACE=1), не править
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
    float4 gCabDimming_0;
    float4 gDialTint_0;
    float4 gDialParams_0;
};

cbuffer SceneEnvironment_0 : register(b1)
{
    SLANG_ParameterGroup_SceneEnvironment_0 SceneEnvironment_0;
}
struct SLANG_ParameterGroup_SceneView_natural_0
{
    _MatrixStorage_float4x4natural_0 gView_0;
    _MatrixStorage_float4x4natural_0 gProj_0;
};

cbuffer SceneView_0 : register(b0)
{
    SLANG_ParameterGroup_SceneView_natural_0 SceneView_0;
}
struct SLANG_ParameterGroup_ScenePuddles_0
{
    float4 gPuddleShape_0;
    float4 gPuddleRipple_0;
};

cbuffer ScenePuddles_0 : register(b7)
{
    SLANG_ParameterGroup_ScenePuddles_0 ScenePuddles_0;
}
float4x4 unpackStorage_0(_MatrixStorage_float4x4natural_0 _S1)
{
    return float4x4(_S1.data_0[int(0)][int(0)], _S1.data_0[int(0)][int(1)], _S1.data_0[int(0)][int(2)], _S1.data_0[int(0)][int(3)], _S1.data_0[int(1)][int(0)], _S1.data_0[int(1)][int(1)], _S1.data_0[int(1)][int(2)], _S1.data_0[int(1)][int(3)], _S1.data_0[int(2)][int(0)], _S1.data_0[int(2)][int(1)], _S1.data_0[int(2)][int(2)], _S1.data_0[int(2)][int(3)], _S1.data_0[int(3)][int(0)], _S1.data_0[int(3)][int(1)], _S1.data_0[int(3)][int(2)], _S1.data_0[int(3)][int(3)]);
}

bool IsFoliage_0()
{
    return (SceneObject_0.gObjectFlags_0.x & int(16)) != int(0);
}

struct GVSOut_0
{
    float4 pos_0 : SV_Position;
    float4 diffuse_1 : COLOR0;
    float4 normal_0 : TEXCOORD4;
    float4 view_0 : TEXCOORD5;
    float2 uv0_0 : TEXCOORD0;
    float2 uv1_0 : TEXCOORD1;
    float2 uv2_0 : TEXCOORD2;
    float2 uv3_0 : TEXCOORD3;
};

float4 GLitDiffuse_0(GVSOut_0 i_0)
{
    float4 _S2;
    if(IsFoliage_0())
    {
        _S2 = i_0.diffuse_1;
    }
    else
    {
        _S2 = SceneMaterial_0.gMatDiffuse_0;
    }
    return _S2;
}

float2 GSelectUv_0(GVSOut_0 i_1, int index_0)
{
    float2 uv_0;
    if(index_0 == int(1))
    {
        uv_0 = i_1.uv1_0;
    }
    else
    {
        if(index_0 == int(2))
        {
            uv_0 = i_1.uv2_0;
        }
        else
        {
            if(index_0 == int(3))
            {
                uv_0 = i_1.uv3_0;
            }
            else
            {
                uv_0 = i_1.uv0_0;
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
        float _S3 = m_0.x;
        float c_0 = cos(angle_0) * _S3;
        float s_0 = sin(angle_0) * _S3;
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
    float _S4 = d_0.x;
    float _S5 = d_0.y;
    return float2(m_2.x * _S4 + m_2.z * _S5, m_2.y * _S4 + m_2.w * _S5);
}

float2 BumpOffsetFromConstants_0(int index_2, float4 texel_1)
{
    bool _S6;
    if(SceneMaterial_0.gStageOp_0[index_2].x != int(22))
    {
        _S6 = true;
    }
    else
    {
        _S6 = SceneMaterial_0.gStageArg_0[index_2].w == int(0);
    }
    if(_S6)
    {
        return float2(0.0, 0.0);
    }
    return BumpOffset_0(BumpMatrix_0(index_2), texel_1);
}

float3 LinearToSrgb_0(float3 c_1)
{
    float3 _S7 = saturate(c_1);
    float3 low_0 = _S7 * 12.92000007629394531;
    float3 high_0 = 1.0549999475479126 * pow(_S7, (float3)0.4166666567325592) - 0.05499999970197678;
    float _S8;
    if(_S7.x <= 0.00313080009073019)
    {
        _S8 = low_0.x;
    }
    else
    {
        _S8 = high_0.x;
    }
    float _S9;
    if(_S7.y <= 0.00313080009073019)
    {
        _S9 = low_0.y;
    }
    else
    {
        _S9 = high_0.y;
    }
    float _S10;
    if(_S7.z <= 0.00313080009073019)
    {
        _S10 = low_0.z;
    }
    else
    {
        _S10 = high_0.z;
    }
    return float3(_S8, _S9, _S10);
}

float4 GammaTexel_0(float4 t_0, bool fromView_0)
{
    float4 _S11;
    if(fromView_0)
    {
        _S11 = float4(LinearToSrgb_0(t_0.xyz), t_0.w);
    }
    else
    {
        _S11 = t_0;
    }
    return _S11;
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
    float4 _S12;
    if(environment_0)
    {
        _S12 = float4(0.0, 0.0, 0.0, t_1.w);
    }
    else
    {
        _S12 = t_1;
    }
    return _S12;
}

float4 DialLight_0(float4 light_0, float4 base_0)
{
    if((SceneMaterial_0.gMatFlags_0.w & int(256)) == int(0))
    {
        return light_0;
    }
    float _S13 = light_0.w;
    bool needle_0 = _S13 > 0.5;
    float3 _S14 = light_0.xyz;
    float3 lamp_0;
    if(needle_0)
    {
        lamp_0 = float3(SceneEnvironment_0.gDialParams_0.z, SceneEnvironment_0.gDialParams_0.z, SceneEnvironment_0.gDialParams_0.z);
    }
    else
    {
        lamp_0 = SceneEnvironment_0.gDialParams_0.y * SceneEnvironment_0.gDialTint_0.xyz;
    }
    float3 lamp_1 = _S14 * lamp_0;
    float peak_0 = max(max(lamp_1.x, lamp_1.y), max(lamp_1.z, 0.00100000004749745));
    float3 lamp_2 = lamp_1 * (0.80000001192092896 * (1.0 - exp(- peak_0 / 0.80000001192092896)) / peak_0);
    if(!needle_0)
    {
        lamp_0 = lamp_2 + SceneEnvironment_0.gDialTint_0.xyz * (SceneEnvironment_0.gDialParams_0.x * _S13 * (1.0 - dot(base_0.xyz, float3(0.29899999499320984, 0.58700001239776611, 0.11400000005960464))));
    }
    else
    {
        lamp_0 = lamp_2;
    }
    return float4(lamp_0 * SceneEnvironment_0.gDialTint_0.w, _S13);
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
    bool _S15;
    if(SceneMaterial_0.gStageArg_0[index_3].w == int(2))
    {
        _S15 = texel_5.w < 0.5;
    }
    else
    {
        _S15 = false;
    }
    if(_S15)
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
                    float4 _S16 = StageFromConstants_0(int(3), current_7, t3_0, diffuse_5);
                    current_4 = _S16;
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
    float4 base_1;
};

GStages_0 ShadeStages_0(GVSOut_0 i_2, float4 litDiffuse_1, bool lit_0)
{
    bool views_0 = (SceneObject_0.gObjectFlags_0.x & int(1)) == int(0);
    float4 white_0 = float4(1.0, 1.0, 1.0, 1.0);
    float4 r0_0 = tex0_0.Sample(tex0Sampler_0, GSelectUv_0(i_2, SceneMaterial_0.gStageArg_0[int(0)].z));
    float4 r1_0 = tex1_0.Sample(tex1Sampler_0, GSelectUv_0(i_2, SceneMaterial_0.gStageArg_0[int(1)].z) + BumpOffsetFromConstants_0(int(0), r0_0));
    float4 r2_0 = tex2_0.Sample(tex2Sampler_0, GSelectUv_0(i_2, SceneMaterial_0.gStageArg_0[int(2)].z) + BumpOffsetFromConstants_0(int(1), r1_0));
    float4 r3_0 = tex3_0.Sample(tex3Sampler_0, GSelectUv_0(i_2, SceneMaterial_0.gStageArg_0[int(3)].z) + BumpOffsetFromConstants_0(int(2), r2_0));
    bool _S17;
    float4 t0_1;
    if(SceneMaterial_0.gStageArg_0[int(0)].w == int(0))
    {
        t0_1 = white_0;
    }
    else
    {
        if(views_0)
        {
            _S17 = SceneMaterial_0.gStageOp_0[int(0)].x != int(22);
        }
        else
        {
            _S17 = false;
        }
        t0_1 = WithoutEnvironment_0(GammaTexel_0(r0_0, _S17), int(0));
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
            _S17 = SceneMaterial_0.gStageOp_0[int(1)].x != int(22);
        }
        else
        {
            _S17 = false;
        }
        t1_1 = WithoutEnvironment_0(GammaTexel_0(r1_0, _S17), int(1));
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
            _S17 = SceneMaterial_0.gStageOp_0[int(2)].x != int(22);
        }
        else
        {
            _S17 = false;
        }
        t2_1 = WithoutEnvironment_0(GammaTexel_0(r2_0, _S17), int(2));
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
            _S17 = SceneMaterial_0.gStageOp_0[int(3)].x != int(22);
        }
        else
        {
            _S17 = false;
        }
        t3_1 = WithoutEnvironment_0(GammaTexel_0(r3_0, _S17), int(3));
    }
    if(SceneMaterial_0.gStageArg_0[int(1)].w != int(0))
    {
        _S17 = (SceneMaterial_0.gMatFlags_0.w & int(256)) != int(0);
    }
    else
    {
        _S17 = false;
    }
    if(_S17)
    {
        t1_1 = DialLight_0(r1_0, t0_1);
    }
    GStages_0 s_1;
    float4 _S18;
    if(lit_0)
    {
        _S18 = litDiffuse_1;
    }
    else
    {
        _S18 = i_2.diffuse_1;
    }
    float4 _S19 = StagesFromConstants_0(_S18, t0_1, t1_1, t2_1, t3_1);
    s_1.c1_0 = _S19;
    s_1.c0_0 = _S19;
    s_1.base_1 = s_1.c1_0;
    if(lit_0)
    {
        float4 _S20 = StagesFromConstants_0(float4(0.0, 0.0, 0.0, litDiffuse_1.w), t0_1, t1_1, t2_1, t3_1);
        s_1.c0_0 = _S20;
        float4 _S21 = StagesFromConstants_0(AmbientDiffuse_0(litDiffuse_1), t0_1, t1_1, t2_1, t3_1);
        s_1.base_1 = _S21;
    }
    if(SceneMaterial_0.gMatFlags_0.z != int(0))
    {
        _S17 = s_1.c1_0.w <= SceneMaterial_0.gAlphaRef_0.x;
    }
    else
    {
        _S17 = false;
    }
    if(_S17)
    {
        discard;
    }
    return s_1;
}

float3 FoliageNormal_0(float3 normal_1)
{
    float len_0 = length(normal_1);
    float3 _S22;
    if(len_0 > 9.99999997475242708e-07)
    {
        _S22 = normal_1 / len_0;
    }
    else
    {
        _S22 = float3(0.0, 0.0, -1.0);
    }
    return _S22;
}

float3 FacingNormal_0(float3 normal_2, float3 viewPos_0)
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
    float len_1 = length(normal_2);
    float3 _S23;
    if(len_1 > 9.99999997475242708e-07)
    {
        _S23 = normal_2 / len_1;
    }
    else
    {
        _S23 = float3(0.0, 0.0, -1.0);
    }
    if(dot(_S23, geometric_1) < -0.89999997615814209)
    {
        geometric_1 = - _S23;
    }
    else
    {
        geometric_1 = _S23;
    }
    return geometric_1;
}

float3 GNormal_0(GVSOut_0 i_3)
{
    float3 _S24;
    if(IsFoliage_0())
    {
        _S24 = FoliageNormal_0(i_3.normal_0.xyz);
    }
    else
    {
        _S24 = FacingNormal_0(i_3.normal_0.xyz, i_3.view_0.xyz);
    }
    return _S24;
}

float3 SrgbToLinear_0(float3 c_2)
{
    float3 a_0 = abs(c_2);
    float3 low_1 = a_0 / 12.92000007629394531;
    float3 high_1 = pow((a_0 + 0.05499999970197678) / 1.0549999475479126, (float3)2.40000009536743164);
    float3 _S25 = float3(sign(c_2));
    float _S26;
    if(a_0.x <= 0.04044999927282333)
    {
        _S26 = low_1.x;
    }
    else
    {
        _S26 = high_1.x;
    }
    float _S27;
    if(a_0.y <= 0.04044999927282333)
    {
        _S27 = low_1.y;
    }
    else
    {
        _S27 = high_1.y;
    }
    float _S28;
    if(a_0.z <= 0.04044999927282333)
    {
        _S28 = low_1.z;
    }
    else
    {
        _S28 = high_1.z;
    }
    return _S25 * float3(_S26, _S27, _S28);
}

float4 MulRow_0(float4 v_0, float4x4 m_3)
{
    return mul(v_0, m_3);
}

float3 ViewToWorldVector_0(float3 v_1)
{
    float3 a_1 = MulRow_0(float4(1.0, 0.0, 0.0, 0.0), unpackStorage_0(SceneView_0.gView_0)).xyz;
    float3 b_0 = MulRow_0(float4(0.0, 1.0, 0.0, 0.0), unpackStorage_0(SceneView_0.gView_0)).xyz;
    float3 c_3 = MulRow_0(float4(0.0, 0.0, 1.0, 0.0), unpackStorage_0(SceneView_0.gView_0)).xyz;
    float3 bc_0 = cross(b_0, c_3);
    return float3(dot(v_1, bc_0), dot(v_1, cross(c_3, a_1)), dot(v_1, cross(a_1, b_0))) / dot(a_1, bc_0);
}

float3 ViewToWorldPosition_0(float3 view_1)
{
    return ViewToWorldVector_0(view_1 - MulRow_0(float4(0.0, 0.0, 0.0, 1.0), unpackStorage_0(SceneView_0.gView_0)).xyz);
}

float PuddleHash_0(float2 p_0)
{
    float _S29 = p_0.x;
    float3 p3_0 = frac(float3(_S29, p_0.y, _S29) * 0.1031000018119812);
    float3 p3_1 = p3_0 + dot(p3_0, p3_0.yzx + 33.3300018310546875);
    return frac((p3_1.x + p3_1.y) * p3_1.z);
}

float PuddleNoise_0(float2 p_1)
{
    float2 cell_0 = floor(p_1);
    float2 f_0 = p_1 - cell_0;
    float2 u_0 = f_0 * f_0 * (3.0 - 2.0 * f_0);
    float _S30 = u_0.x;
    return lerp(lerp(PuddleHash_0(cell_0), PuddleHash_0(cell_0 + float2(1.0, 0.0)), _S30), lerp(PuddleHash_0(cell_0 + float2(0.0, 1.0)), PuddleHash_0(cell_0 + float2(1.0, 1.0)), _S30), u_0.y);
}

float PuddleMask_0(float2 world_0)
{
    if(ScenePuddles_0.gPuddleShape_0.y >= 1.0)
    {
        return 0.0;
    }
    float2 p_2 = world_0 * ScenePuddles_0.gPuddleShape_0.x;
    float _S31 = p_2.x;
    float _S32 = p_2.y;
    return saturate((lerp(PuddleNoise_0(p_2), PuddleNoise_0(float2(_S31 * 0.80000001192092896 - _S32 * 0.60000002384185791, _S31 * 0.60000002384185791 + _S32 * 0.80000001192092896) * 2.73000001907348633 + 17.29999923706054688), 0.34999999403953552) - ScenePuddles_0.gPuddleShape_0.y) * ScenePuddles_0.gPuddleShape_0.z);
}

float2 RippleSlope_0(float2 p_3, float time_0, float seed_0)
{
    float2 cell_1 = floor(p_3);
    float h1_0 = PuddleHash_0(cell_1 + seed_0);
    float h2_0 = PuddleHash_0(cell_1.yx - seed_0);
    float phase_0 = frac(time_0 * ScenePuddles_0.gPuddleRipple_0.z + h1_0 + h2_0);
    float2 d_1 = p_3 - cell_1 - (0.30000001192092896 + 0.39999997615814209 * float2(h1_0, h2_0));
    float r_0 = length(d_1);
    float x_0 = (r_0 - phase_0 * 0.30000001192092896) / 0.05999999865889549;
    bool _S33;
    if(abs(x_0) >= 1.0)
    {
        _S33 = true;
    }
    else
    {
        _S33 = r_0 < 9.99999997475242708e-07;
    }
    if(_S33)
    {
        return float2(0.0, 0.0);
    }
    float _S34 = 1.0 - phase_0;
    return d_1 / r_0 * (_S34 * _S34 * 0.5 * (cos(3.14159274101257324 * x_0) + cos(6.28318548202514648 * x_0)));
}

float3 PuddleNormal_0(float3 normal_3, float2 world_1, float puddle_0)
{
    bool _S35;
    if(ScenePuddles_0.gPuddleRipple_0.x <= 0.0)
    {
        _S35 = true;
    }
    else
    {
        _S35 = puddle_0 <= 0.0;
    }
    if(_S35)
    {
        return normal_3;
    }
    float2 p_4 = world_1 * ScenePuddles_0.gPuddleRipple_0.y;
    float time_1 = SceneFrame_0.gFrameTime_0.x;
    return normalize(normal_3 - MulRow_0(float4((RippleSlope_0(p_4, time_1, 0.0) + RippleSlope_0(p_4 + 0.5, time_1 + 0.37000000476837158, 41.0)) * (ScenePuddles_0.gPuddleRipple_0.x * puddle_0), 0.0, 0.0), unpackStorage_0(SceneView_0.gView_0)).xyz);
}

float2 EncodeOctahedron_0(float3 n_0)
{
    float3 _S36 = n_0 / (abs(n_0.x) + abs(n_0.y) + abs(n_0.z));
    float2 _S37 = _S36.xy;
    float2 e_0;
    if(_S36.z < 0.0)
    {
        float2 _S38 = 1.0 - abs(_S36.yx);
        float _S39;
        if(_S36.x >= 0.0)
        {
            _S39 = 1.0;
        }
        else
        {
            _S39 = -1.0;
        }
        float _S40;
        if(_S36.y >= 0.0)
        {
            _S40 = 1.0;
        }
        else
        {
            _S40 = -1.0;
        }
        e_0 = _S38 * float2(_S39, _S40);
    }
    else
    {
        e_0 = _S37;
    }
    return e_0 * 0.5 + 0.5;
}

float2 EncodeUpOctahedron_0(float3 n_1)
{
    float3 _S41 = n_1.xzy / (abs(n_1.x) + abs(n_1.y) + abs(n_1.z));
    float2 _S42 = _S41.xy;
    float2 e_1;
    if(_S41.z < 0.0)
    {
        float2 _S43 = 1.0 - abs(_S41.yx);
        float _S44;
        if(_S41.x >= 0.0)
        {
            _S44 = 1.0;
        }
        else
        {
            _S44 = -1.0;
        }
        float _S45;
        if(_S41.y >= 0.0)
        {
            _S45 = 1.0;
        }
        else
        {
            _S45 = -1.0;
        }
        e_1 = _S43 * float2(_S44, _S45);
    }
    else
    {
        e_1 = _S42;
    }
    return e_1;
}

float ViewFog_0(GVSOut_0 i_4)
{
    float fog_0;
    if(i_4.view_0.w != 0.0)
    {
        fog_0 = saturate((SceneEnvironment_0.gFogRange_0.y - abs(i_4.view_0.z)) / (SceneEnvironment_0.gFogRange_0.y - SceneEnvironment_0.gFogRange_0.x));
    }
    else
    {
        fog_0 = 1.0;
    }
    return fog_0;
}

struct GOut_0
{
    float4 albedo_0 : SV_Target0;
    float4 normal_4 : SV_Target1;
    float4 fog_1 : SV_Target2;
    float4 light_1 : SV_Target3;
};

GOut_0 GResult_0(GVSOut_0 i_5, GStages_0 s_2, float3 normal_5, bool lit_1, bool specular_1)
{
    GOut_0 o_0;
    float3 albedo_1;
    if(lit_1)
    {
        albedo_1 = max(SrgbToLinear_0(saturate(s_2.c1_0.xyz)) - SrgbToLinear_0(saturate(s_2.c0_0.xyz)), (float3)0.0);
    }
    else
    {
        albedo_1 = float3(0.0, 0.0, 0.0);
    }
    float _S46 = clamp(log2(max(SceneMaterial_0.gMatParams_0.x, 1.0)) / 8.0, 0.0, 1.0);
    bool wet_0 = IsWet_0();
    bool _S47;
    if(lit_1)
    {
        _S47 = specular_1;
    }
    else
    {
        _S47 = false;
    }
    float strength_0;
    if(_S47)
    {
        strength_0 = saturate(SceneMaterial_0.gMatSpecular_0.x);
    }
    else
    {
        strength_0 = 0.0;
    }
    float3 albedo_2;
    float power_0;
    if(wet_0)
    {
        float2 _S48 = ViewToWorldPosition_0(i_5.view_0.xyz).xy;
        float puddle_1 = PuddleMask_0(_S48);
        float3 albedo_3 = albedo_1 * lerp(1.0, ScenePuddles_0.gPuddleShape_0.w, puddle_1);
        albedo_1 = PuddleNormal_0(normal_5, _S48, puddle_1);
        power_0 = puddle_1;
        albedo_2 = albedo_3;
    }
    else
    {
        float3 _S49 = albedo_1;
        albedo_1 = normal_5;
        power_0 = _S46;
        albedo_2 = _S49;
    }
    if(wet_0)
    {
        strength_0 = saturate(SceneMaterial_0.gTextureFactor_0.w);
    }
    o_0.albedo_0 = float4(albedo_2, strength_0);
    int set_0 = SceneObject_0.gObjectFlags_0.x >> int(8) & int(255);
    int kind_0;
    if(lit_1)
    {
        if(IsFoliage_0())
        {
            kind_0 = int(3);
        }
        else
        {
            kind_0 = int(1);
        }
    }
    else
    {
        kind_0 = int(0);
    }
    float2 _S50 = EncodeOctahedron_0(albedo_1);
    if(lit_1)
    {
        int _S51 = kind_0 + (set_0 << int(2));
        if(wet_0)
        {
            kind_0 = int(1024);
        }
        else
        {
            kind_0 = int(0);
        }
        strength_0 = float(_S51 + kind_0);
    }
    else
    {
        strength_0 = 0.0;
    }
    o_0.normal_4 = float4(_S50, power_0, strength_0);
    if(wet_0)
    {
        o_0.normal_4.xyz = float3(EncodeUpOctahedron_0(albedo_1), 2.0 + power_0);
    }
    o_0.fog_1 = float4(SceneEnvironment_0.gFogColor_0.xyz, ViewFog_0(i_5));
    o_0.light_1 = float4(SrgbToLinear_0(saturate(s_2.base_1.xyz)), 1.0);
    return o_0;
}

GOut_0 PSGBuffer(GVSOut_0 i_6)
{
    bool lit_2 = (SceneObject_0.gObjectFlags_0.x & int(2)) != int(0);
    GStages_0 _S52 = ShadeStages_0(i_6, GLitDiffuse_0(i_6), lit_2);
    return GResult_0(i_6, _S52, GNormal_0(i_6), lit_2, (SceneObject_0.gObjectFlags_0.x & int(4)) != int(0));
}

