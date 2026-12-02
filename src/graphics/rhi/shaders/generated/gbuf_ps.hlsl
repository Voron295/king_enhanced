// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (PSGBuffer), не править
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
    float4 _S1;
    if(IsFoliage_0())
    {
        _S1 = i_0.diffuse_1;
    }
    else
    {
        _S1 = SceneMaterial_0.gMatDiffuse_0;
    }
    return _S1;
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
        float _S2 = m_0.x;
        float c_0 = cos(angle_0) * _S2;
        float s_0 = sin(angle_0) * _S2;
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
    float _S3 = d_0.x;
    float _S4 = d_0.y;
    return float2(m_2.x * _S3 + m_2.z * _S4, m_2.y * _S3 + m_2.w * _S4);
}

float2 BumpOffsetFromConstants_0(int index_2, float4 texel_1)
{
    bool _S5;
    if(SceneMaterial_0.gStageOp_0[index_2].x != int(22))
    {
        _S5 = true;
    }
    else
    {
        _S5 = SceneMaterial_0.gStageArg_0[index_2].w == int(0);
    }
    if(_S5)
    {
        return float2(0.0, 0.0);
    }
    return BumpOffset_0(BumpMatrix_0(index_2), texel_1);
}

float3 LinearToSrgb_0(float3 c_1)
{
    float3 _S6 = saturate(c_1);
    float3 low_0 = _S6 * 12.92000007629394531;
    float3 high_0 = 1.0549999475479126 * pow(_S6, (float3)0.4166666567325592) - 0.05499999970197678;
    float _S7;
    if(_S6.x <= 0.00313080009073019)
    {
        _S7 = low_0.x;
    }
    else
    {
        _S7 = high_0.x;
    }
    float _S8;
    if(_S6.y <= 0.00313080009073019)
    {
        _S8 = low_0.y;
    }
    else
    {
        _S8 = high_0.y;
    }
    float _S9;
    if(_S6.z <= 0.00313080009073019)
    {
        _S9 = low_0.z;
    }
    else
    {
        _S9 = high_0.z;
    }
    return float3(_S7, _S8, _S9);
}

float4 GammaTexel_0(float4 t_0, bool fromView_0)
{
    float4 _S10;
    if(fromView_0)
    {
        _S10 = float4(LinearToSrgb_0(t_0.xyz), t_0.w);
    }
    else
    {
        _S10 = t_0;
    }
    return _S10;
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
    float4 _S11;
    if(environment_0)
    {
        _S11 = float4(0.0, 0.0, 0.0, t_1.w);
    }
    else
    {
        _S11 = t_1;
    }
    return _S11;
}

float4 DialLight_0(float4 light_0, float4 base_0)
{
    if((SceneMaterial_0.gMatFlags_0.w & int(256)) == int(0))
    {
        return light_0;
    }
    float _S12 = light_0.w;
    bool needle_0 = _S12 > 0.5;
    float3 _S13 = light_0.xyz;
    float3 lamp_0;
    if(needle_0)
    {
        lamp_0 = float3(SceneEnvironment_0.gDialParams_0.z, SceneEnvironment_0.gDialParams_0.z, SceneEnvironment_0.gDialParams_0.z);
    }
    else
    {
        lamp_0 = SceneEnvironment_0.gDialParams_0.y * SceneEnvironment_0.gDialTint_0.xyz;
    }
    float3 lamp_1 = _S13 * lamp_0;
    float peak_0 = max(max(lamp_1.x, lamp_1.y), max(lamp_1.z, 0.00100000004749745));
    float3 lamp_2 = lamp_1 * (0.80000001192092896 * (1.0 - exp(- peak_0 / 0.80000001192092896)) / peak_0);
    if(!needle_0)
    {
        lamp_0 = lamp_2 + SceneEnvironment_0.gDialTint_0.xyz * (SceneEnvironment_0.gDialParams_0.x * _S12 * (1.0 - dot(base_0.xyz, float3(0.29899999499320984, 0.58700001239776611, 0.11400000005960464))));
    }
    else
    {
        lamp_0 = lamp_2;
    }
    return float4(lamp_0 * SceneEnvironment_0.gDialTint_0.w, _S12);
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
    bool _S14;
    if(SceneMaterial_0.gStageArg_0[index_3].w == int(2))
    {
        _S14 = texel_5.w < 0.5;
    }
    else
    {
        _S14 = false;
    }
    if(_S14)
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
                    float4 _S15 = StageFromConstants_0(int(3), current_7, t3_0, diffuse_5);
                    current_4 = _S15;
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
    bool _S16;
    float4 t0_1;
    if(SceneMaterial_0.gStageArg_0[int(0)].w == int(0))
    {
        t0_1 = white_0;
    }
    else
    {
        if(views_0)
        {
            _S16 = SceneMaterial_0.gStageOp_0[int(0)].x != int(22);
        }
        else
        {
            _S16 = false;
        }
        t0_1 = WithoutEnvironment_0(GammaTexel_0(r0_0, _S16), int(0));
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
            _S16 = SceneMaterial_0.gStageOp_0[int(1)].x != int(22);
        }
        else
        {
            _S16 = false;
        }
        t1_1 = WithoutEnvironment_0(GammaTexel_0(r1_0, _S16), int(1));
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
            _S16 = SceneMaterial_0.gStageOp_0[int(2)].x != int(22);
        }
        else
        {
            _S16 = false;
        }
        t2_1 = WithoutEnvironment_0(GammaTexel_0(r2_0, _S16), int(2));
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
            _S16 = SceneMaterial_0.gStageOp_0[int(3)].x != int(22);
        }
        else
        {
            _S16 = false;
        }
        t3_1 = WithoutEnvironment_0(GammaTexel_0(r3_0, _S16), int(3));
    }
    if(SceneMaterial_0.gStageArg_0[int(1)].w != int(0))
    {
        _S16 = (SceneMaterial_0.gMatFlags_0.w & int(256)) != int(0);
    }
    else
    {
        _S16 = false;
    }
    if(_S16)
    {
        t1_1 = DialLight_0(r1_0, t0_1);
    }
    GStages_0 s_1;
    float4 _S17;
    if(lit_0)
    {
        _S17 = litDiffuse_1;
    }
    else
    {
        _S17 = i_2.diffuse_1;
    }
    float4 _S18 = StagesFromConstants_0(_S17, t0_1, t1_1, t2_1, t3_1);
    s_1.c1_0 = _S18;
    s_1.c0_0 = _S18;
    s_1.base_1 = s_1.c1_0;
    if(lit_0)
    {
        float4 _S19 = StagesFromConstants_0(float4(0.0, 0.0, 0.0, litDiffuse_1.w), t0_1, t1_1, t2_1, t3_1);
        s_1.c0_0 = _S19;
        float4 _S20 = StagesFromConstants_0(AmbientDiffuse_0(litDiffuse_1), t0_1, t1_1, t2_1, t3_1);
        s_1.base_1 = _S20;
    }
    if(SceneMaterial_0.gMatFlags_0.z != int(0))
    {
        _S16 = s_1.c1_0.w <= SceneMaterial_0.gAlphaRef_0.x;
    }
    else
    {
        _S16 = false;
    }
    if(_S16)
    {
        discard;
    }
    return s_1;
}

float3 FoliageNormal_0(float3 normal_1)
{
    float len_0 = length(normal_1);
    float3 _S21;
    if(len_0 > 9.99999997475242708e-07)
    {
        _S21 = normal_1 / len_0;
    }
    else
    {
        _S21 = float3(0.0, 0.0, -1.0);
    }
    return _S21;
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
    float3 _S22;
    if(len_1 > 9.99999997475242708e-07)
    {
        _S22 = normal_2 / len_1;
    }
    else
    {
        _S22 = float3(0.0, 0.0, -1.0);
    }
    if(dot(_S22, geometric_1) < -0.89999997615814209)
    {
        geometric_1 = - _S22;
    }
    else
    {
        geometric_1 = _S22;
    }
    return geometric_1;
}

float3 GNormal_0(GVSOut_0 i_3)
{
    float3 _S23;
    if(IsFoliage_0())
    {
        _S23 = FoliageNormal_0(i_3.normal_0.xyz);
    }
    else
    {
        _S23 = FacingNormal_0(i_3.normal_0.xyz, i_3.view_0.xyz);
    }
    return _S23;
}

float3 SrgbToLinear_0(float3 c_2)
{
    float3 a_0 = abs(c_2);
    float3 low_1 = a_0 / 12.92000007629394531;
    float3 high_1 = pow((a_0 + 0.05499999970197678) / 1.0549999475479126, (float3)2.40000009536743164);
    float3 _S24 = float3(sign(c_2));
    float _S25;
    if(a_0.x <= 0.04044999927282333)
    {
        _S25 = low_1.x;
    }
    else
    {
        _S25 = high_1.x;
    }
    float _S26;
    if(a_0.y <= 0.04044999927282333)
    {
        _S26 = low_1.y;
    }
    else
    {
        _S26 = high_1.y;
    }
    float _S27;
    if(a_0.z <= 0.04044999927282333)
    {
        _S27 = low_1.z;
    }
    else
    {
        _S27 = high_1.z;
    }
    return _S24 * float3(_S25, _S26, _S27);
}

float2 EncodeOctahedron_0(float3 n_0)
{
    float3 _S28 = n_0 / (abs(n_0.x) + abs(n_0.y) + abs(n_0.z));
    float2 _S29 = _S28.xy;
    float2 e_0;
    if(_S28.z < 0.0)
    {
        float2 _S30 = 1.0 - abs(_S28.yx);
        float _S31;
        if(_S28.x >= 0.0)
        {
            _S31 = 1.0;
        }
        else
        {
            _S31 = -1.0;
        }
        float _S32;
        if(_S28.y >= 0.0)
        {
            _S32 = 1.0;
        }
        else
        {
            _S32 = -1.0;
        }
        e_0 = _S30 * float2(_S31, _S32);
    }
    else
    {
        e_0 = _S29;
    }
    return e_0 * 0.5 + 0.5;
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
    float4 normal_3 : SV_Target1;
    float4 fog_1 : SV_Target2;
    float4 light_1 : SV_Target3;
};

GOut_0 GResult_0(GVSOut_0 i_5, GStages_0 s_2, float3 normal_4, bool lit_1, bool specular_1)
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
    float power_0 = clamp(log2(max(SceneMaterial_0.gMatParams_0.x, 1.0)) / 8.0, 0.0, 1.0);
    bool wet_0 = IsWet_0();
    bool _S33;
    if(lit_1)
    {
        _S33 = specular_1;
    }
    else
    {
        _S33 = false;
    }
    float strength_0;
    if(_S33)
    {
        strength_0 = saturate(SceneMaterial_0.gMatSpecular_0.x);
    }
    else
    {
        strength_0 = 0.0;
    }
    if(wet_0)
    {
        strength_0 = saturate(SceneMaterial_0.gTextureFactor_0.w);
    }
    o_0.albedo_0 = float4(albedo_1, strength_0);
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
    float2 _S34 = EncodeOctahedron_0(normal_4);
    if(lit_1)
    {
        int _S35 = kind_0 + (set_0 << int(2));
        if(wet_0)
        {
            kind_0 = int(1024);
        }
        else
        {
            kind_0 = int(0);
        }
        strength_0 = float(_S35 + kind_0);
    }
    else
    {
        strength_0 = 0.0;
    }
    o_0.normal_3 = float4(_S34, power_0, strength_0);
    o_0.fog_1 = float4(SceneEnvironment_0.gFogColor_0.xyz, ViewFog_0(i_5));
    o_0.light_1 = float4(SrgbToLinear_0(saturate(s_2.base_1.xyz)), 1.0);
    return o_0;
}

GOut_0 PSGBuffer(GVSOut_0 i_6)
{
    bool lit_2 = (SceneObject_0.gObjectFlags_0.x & int(2)) != int(0);
    GStages_0 _S36 = ShadeStages_0(i_6, GLitDiffuse_0(i_6), lit_2);
    return GResult_0(i_6, _S36, GNormal_0(i_6), lit_2, (SceneObject_0.gObjectFlags_0.x & int(4)) != int(0));
}

