// Сгенерировано tools/shaders/build_shaders.py из Scene3D.slang (VSMeshAnimated SCENE_DISCARD=0), не править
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
struct SLANG_ParameterGroup_SceneView_natural_0
{
    _MatrixStorage_float4x4natural_0 gView_0;
    _MatrixStorage_float4x4natural_0 gProj_0;
};

cbuffer SceneView_0 : register(b0)
{
    SLANG_ParameterGroup_SceneView_natural_0 SceneView_0;
}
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
struct SLANG_ParameterGroup_SceneFrame_0
{
    float4 gFrameTime_0;
};

cbuffer SceneFrame_0 : register(b4)
{
    SLANG_ParameterGroup_SceneFrame_0 SceneFrame_0;
}
float4x4 unpackStorage_0(_MatrixStorage_float4x4natural_0 _S1)
{
    return float4x4(_S1.data_0[int(0)][int(0)], _S1.data_0[int(0)][int(1)], _S1.data_0[int(0)][int(2)], _S1.data_0[int(0)][int(3)], _S1.data_0[int(1)][int(0)], _S1.data_0[int(1)][int(1)], _S1.data_0[int(1)][int(2)], _S1.data_0[int(1)][int(3)], _S1.data_0[int(2)][int(0)], _S1.data_0[int(2)][int(1)], _S1.data_0[int(2)][int(2)], _S1.data_0[int(2)][int(3)], _S1.data_0[int(3)][int(0)], _S1.data_0[int(3)][int(1)], _S1.data_0[int(3)][int(2)], _S1.data_0[int(3)][int(3)]);
}

float4 MulRow_0(float4 v_0, float4x4 m_0)
{
    return mul(v_0, m_0);
}

float4 RhiPosition_0(float4 p_0)
{
    return p_0;
}

float4 MaterialColor_0(int source_0, float4 material_0, float4 color1_0, float4 color2_0)
{
    if(source_0 == int(1))
    {
        return color1_0;
    }
    if(source_0 == int(2))
    {
        return color2_0;
    }
    return material_0;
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

VSOut_0 WorldVertex_0(float3 pos_1, float3 normalIn_0, float4 diffuseIn_0, float4 specularIn_0, bool fog_1, bool specularEnable_0, int fade_0)
{
    VSOut_0 o_0;
    float2 _S2 = float2(0.0, 0.0);
    o_0.uv0_0 = _S2;
    o_0.uv1_0 = _S2;
    o_0.uv2_0 = _S2;
    o_0.uv3_0 = _S2;
    o_0.fog_0 = 1.0;
    float4 viewPos_0 = MulRow_0(MulRow_0(float4(pos_1, 1.0), unpackStorage_0(SceneObject_0.gWorld_0)), unpackStorage_0(SceneView_0.gView_0));
    o_0.pos_0 = RhiPosition_0(MulRow_0(viewPos_0, unpackStorage_0(SceneView_0.gProj_0)));
    if(fog_1)
    {
        o_0.fog_0 = saturate((SceneEnvironment_0.gFogRange_0.y - abs(viewPos_0.z)) / (SceneEnvironment_0.gFogRange_0.y - SceneEnvironment_0.gFogRange_0.x));
    }
    if(SceneMaterial_0.gMatFlags_0.x == int(0))
    {
        o_0.diffuse_1 = diffuseIn_0;
        o_0.specular_1 = specularIn_0;
        if(SceneEnvironment_0.gCabDimming_0.x != 0.0)
        {
            o_0.diffuse_1.xyz = o_0.diffuse_1.xyz * (1.0 - SceneEnvironment_0.gCabDimming_0.x);
        }
        return o_0;
    }
    float3 _S3 = float3(0.0, 0.0, 0.0);
    float3 normal_0;
    if(SceneObject_0.gObjectFlags_0.y != int(0))
    {
        normal_0 = MulRow_0(MulRow_0(float4(normalIn_0, 0.0), unpackStorage_0(SceneObject_0.gWorld_0)), unpackStorage_0(SceneView_0.gView_0)).xyz;
    }
    else
    {
        normal_0 = _S3;
    }
    bool _S4;
    float strength_0;
    float3 gloss_0;
    float4 matDiffuse_0 = MaterialColor_0(SceneMaterial_0.gMatSources_0.x, SceneMaterial_0.gMatDiffuse_0, diffuseIn_0, specularIn_0);
    float4 matAmbient_0 = MaterialColor_0(SceneMaterial_0.gMatSources_0.y, SceneMaterial_0.gMatAmbient_0, diffuseIn_0, specularIn_0);
    float4 matEmissive_0 = MaterialColor_0(SceneMaterial_0.gMatSources_0.z, SceneMaterial_0.gMatEmissive_0, diffuseIn_0, specularIn_0);
    float4 matSpecular_0 = MaterialColor_0(SceneMaterial_0.gMatSources_0.w, SceneMaterial_0.gMatSpecular_0, diffuseIn_0, specularIn_0);
    float3 _S5 = SceneEnvironment_0.gAmbient_0.xyz;
    int k_0 = int(0);
    float3 ambient_1 = _S5;
    float3 diffuse_2 = _S3;
    float3 specular_2 = _S3;
    float _S6 = matDiffuse_0.w;
    bool _S7 = fade_0 >= int(0);
    float3 _S8 = matEmissive_0.xyz;
    float3 _S9 = matAmbient_0.xyz;
    float3 _S10 = matDiffuse_0.xyz;
    float3 _S11 = matSpecular_0.xyz;
    float _S12 = float(fade_0);
    float3 _S13 = viewPos_0.xyz;
    float3 _S14 = float3(0.0, 0.0, -1.0);
    float3 _S15 = float3(1.0, 1.0, 1.0);
    float3 _S16 = (float3)0.0;
    for(;;)
    {
        if(k_0 < int(8))
        {
        }
        else
        {
            break;
        }
        if(k_0 >= SceneEnvironment_0.gLightCount_0.x)
        {
            break;
        }
        Light_0 light_0 = SceneEnvironment_0.gLights_0[k_0];
        int type_0 = int(SceneEnvironment_0.gLights_0[k_0].attenuation_0.w);
        bool inView_0 = SceneEnvironment_0.gLights_0[k_0].spot_0.z != 0.0;
        if(inView_0)
        {
            gloss_0 = light_0.direction_0.xyz;
        }
        else
        {
            gloss_0 = MulRow_0(float4(light_0.direction_0.xyz, 0.0), unpackStorage_0(SceneView_0.gView_0)).xyz;
        }
        float3 toLight_0;
        float strength_1;
        if(type_0 == int(3))
        {
            toLight_0 = - normalize(gloss_0);
            strength_1 = 1.0;
        }
        else
        {
            if(inView_0)
            {
                toLight_0 = light_0.position_0.xyz;
            }
            else
            {
                toLight_0 = MulRow_0(float4(light_0.position_0.xyz, 1.0), unpackStorage_0(SceneView_0.gView_0)).xyz;
            }
            float3 delta_0 = toLight_0 - _S13;
            float dist_0 = max(length(delta_0), 9.99999997475242708e-07);
            float3 toLight_1 = delta_0 / dist_0;
            if(dist_0 > light_0.position_0.w)
            {
                strength_0 = 0.0;
            }
            else
            {
                strength_0 = 1.0 / max(light_0.attenuation_0.x + light_0.attenuation_0.y * dist_0 + light_0.attenuation_0.z * dist_0 * dist_0, 9.99999997475242708e-07);
            }
            if(type_0 == int(2))
            {
                float rho_0 = dot(- toLight_1, normalize(gloss_0));
                float _S17 = light_0.spot_0.y;
                if(rho_0 <= _S17)
                {
                    strength_1 = 0.0;
                }
                else
                {
                    float _S18 = light_0.spot_0.x;
                    if(rho_0 < _S18)
                    {
                        strength_1 = strength_0 * pow(max((rho_0 - _S17) / max(_S18 - _S17, 9.99999997475242708e-07), 0.0), light_0.direction_0.w);
                    }
                    else
                    {
                        strength_1 = strength_0;
                    }
                }
            }
            else
            {
                strength_1 = strength_0;
            }
            toLight_0 = toLight_1;
        }
        float lambert_0 = max(dot(normal_0, toLight_0), 0.0);
        float3 ambient_2 = ambient_1 + light_0.ambient_0.xyz * strength_1;
        float3 diffuse_3 = diffuse_2 + light_0.diffuse_0.xyz * lambert_0 * strength_1;
        if(specularEnable_0)
        {
            _S4 = lambert_0 > 0.0;
        }
        else
        {
            _S4 = false;
        }
        if(_S4)
        {
            specular_2 = specular_2 + light_0.specular_0.xyz * pow(max(dot(normal_0, normalize(toLight_0 + _S14)), 0.0), max(SceneMaterial_0.gMatParams_0.x, 0.00009999999747379)) * strength_1;
        }
        k_0 = k_0 + int(1);
        ambient_1 = ambient_2;
        diffuse_2 = diffuse_3;
    }
    if(SceneEnvironment_0.gCabDimming_0.x == 0.0)
    {
        _S4 = SceneEnvironment_0.gCabDimming_0.y == 0.0;
    }
    else
    {
        _S4 = false;
    }
    if(_S4)
    {
        o_0.diffuse_1.xyz = saturate(_S8 + _S9 * ambient_1 + _S10 * diffuse_2);
    }
    else
    {
        o_0.diffuse_1.xyz = min(saturate((_S8 + _S9 * ambient_1) * (1.0 - SceneEnvironment_0.gCabDimming_0.x) + _S10 * diffuse_2), (float3)(1.0 - SceneEnvironment_0.gCabDimming_0.y));
    }
    o_0.diffuse_1[int(3)] = _S6;
    if(_S7)
    {
        _S4 = SceneMaterial_0.gMatSources_0.x == int(0);
    }
    else
    {
        _S4 = false;
    }
    if(_S4)
    {
        float alpha_0 = SceneMaterial_0.gMatParams_0.z * _S12 * 0.00392156885936856;
        if(alpha_0 > 0.99000000953674316)
        {
            strength_0 = 1.0;
        }
        else
        {
            strength_0 = alpha_0;
        }
        o_0.diffuse_1[int(3)] = strength_0;
    }
    float3 gloss_1 = saturate(_S11 * specular_2);
    if(SceneEnvironment_0.gCabDimming_0.z != 0.0)
    {
        _S4 = true;
    }
    else
    {
        _S4 = SceneEnvironment_0.gCabDimming_0.x != 0.0;
    }
    if(_S4)
    {
        _S4 = true;
    }
    else
    {
        _S4 = SceneEnvironment_0.gCabDimming_0.y != 0.0;
    }
    if(_S4)
    {
        gloss_0 = min(gloss_1, max(_S15 - SceneEnvironment_0.gCabDimming_0.y - o_0.diffuse_1.xyz, _S16));
    }
    else
    {
        gloss_0 = gloss_1;
    }
    o_0.specular_1 = float4(gloss_0, 0.0);
    return o_0;
}

float2 EnvironmentUv_0(float2 uv_0, float3 pos_2, int type_1, float4 params_0, float minZ_0, float minZValue_0)
{
    float3 p_1 = pos_2;
    bool _S19 = type_1 == int(3);
    if(_S19)
    {
        p_1 = pos_2.x * SceneObject_0.gEnvMatrix_0[int(0)].xyz + pos_2.y * SceneObject_0.gEnvMatrix_0[int(1)].xyz + pos_2.z * SceneObject_0.gEnvMatrix_0[int(2)].xyz + SceneObject_0.gEnvMatrix_0[int(3)].xyz;
    }
    else
    {
        float3 n_0 = normalize(SceneObject_0.gEnvCamera_0.xyz - pos_2);
        float _S20 = n_0.z;
        p_1 = float3(- n_0.x, - n_0.y, _S20);
        if(abs(_S20) < minZ_0)
        {
            p_1[int(2)] = minZValue_0;
        }
        else
        {
            if(p_1.z > 1.0)
            {
                p_1[int(2)] = 1.0;
            }
            else
            {
                if(p_1.z < -1.0)
                {
                    p_1[int(2)] = -1.0;
                }
            }
        }
        p_1[int(0)] = clamp(p_1.x, -1.0, 1.0);
    }
    if(type_1 == int(0))
    {
        if(p_1.z < 0.00000999999974738)
        {
            p_1[int(2)] = 0.00000999999974738;
        }
        float depth_0 = abs(p_1.z);
        return float2(params_0.z * p_1.x * 0.5 / depth_0 + 0.5, params_0.w * p_1.y * 0.5 / depth_0 + 0.5);
    }
    bool _S21 = type_1 == int(1);
    bool _S22;
    if(_S21)
    {
        _S22 = true;
    }
    else
    {
        _S22 = type_1 == int(2);
    }
    if(_S22)
    {
        float v_1;
        if(_S21)
        {
            v_1 = acos(p_1.z) * 0.63661980628967285;
        }
        else
        {
            v_1 = 1.0 - p_1.z * 0.5;
        }
        float t_0 = acos(p_1.x);
        float t_1;
        if(p_1.y < 0.0)
        {
            t_1 = 6.28318500518798828 - t_0;
        }
        else
        {
            t_1 = t_0;
        }
        return float2(t_1 * 0.15915493667125702, v_1);
    }
    if(_S19)
    {
        return float2(p_1.x * 0.1428571492433548 + 0.5, 0.60000002384185791 - p_1.z * 0.25);
    }
    return uv_0;
}

float2 AnimateUv_0(float2 uv_1, int index_0, float3 pos_3)
{
    float2 _S23 = uv_1;
    int mode_0 = SceneMaterial_0.gUvMode_0[index_0];
    if(SceneMaterial_0.gUvMode_0[index_0] == int(0))
    {
        return _S23;
    }
    float4 move_0 = SceneMaterial_0.gUvMove_0[index_0];
    float4 params_1 = SceneMaterial_0.gUvParams_0[index_0];
    float t_2 = SceneFrame_0.gFrameTime_0.x;
    bool face_0 = (mode_0 & int(16)) != int(0);
    float2 _S24 = float2(0.0, 0.0);
    bool _S25 = (mode_0 & int(2)) != int(0);
    float rotSin_0;
    float rotCos_0;
    if(_S25)
    {
        float _S26 = move_0.z * t_2;
        float _S27 = cos(_S26);
        rotSin_0 = sin(_S26);
        rotCos_0 = _S27;
    }
    else
    {
        rotSin_0 = 0.0;
        rotCos_0 = 1.0;
    }
    bool _S28 = (mode_0 & int(1)) != int(0);
    bool _S29;
    if(_S28)
    {
        if(face_0)
        {
            _S29 = _S25;
        }
        else
        {
            _S29 = false;
        }
        _S29 = !_S29;
    }
    else
    {
        _S29 = false;
    }
    float2 shift_0;
    if(_S29)
    {
        float2 s_0 = move_0.xy * t_2;
        shift_0 = s_0 - trunc(s_0);
    }
    else
    {
        shift_0 = _S24;
    }
    bool _S30 = (mode_0 & int(8)) != int(0);
    if(_S30)
    {
        float _S31 = t_2 * 4.5;
        float _S32 = cos(_S31);
        rotSin_0 = sin(_S31);
        rotCos_0 = _S32;
    }
    int envType_0 = mode_0 >> int(8);
    if(face_0)
    {
        if(_S28)
        {
            _S23 = _S23 + shift_0;
        }
        else
        {
            if(_S25)
            {
                float2 d_0 = _S23 - params_1.xy;
                float _S33 = d_0.y;
                float _S34 = d_0.x;
                _S23 = float2(_S33 * rotSin_0 + rotCos_0 * _S34 + params_1.x, _S33 * rotCos_0 - rotSin_0 * _S34 + params_1.y);
            }
            else
            {
                if((mode_0 & int(4)) != int(0))
                {
                    _S23 = EnvironmentUv_0(_S23, pos_3, envType_0, params_1, 0.00100000004749745, 0.00100000004749745);
                }
            }
        }
        return _S23;
    }
    if(_S28)
    {
        _S23 = _S23 + shift_0;
    }
    if(_S25)
    {
        float2 d_1 = _S23 - params_1.xy;
        float _S35 = d_1.y;
        float _S36 = d_1.x;
        _S23 = float2(_S35 * rotSin_0 + rotCos_0 * _S36 + params_1.x, _S35 * rotCos_0 - rotSin_0 * _S36 + params_1.y);
    }
    bool _S37 = (mode_0 & int(4)) != int(0);
    if(_S37)
    {
        _S23 = EnvironmentUv_0(_S23, pos_3, envType_0, params_1, 0.00000999999974738, 0.00000999999974738);
    }
    if(_S30)
    {
        float _S38 = pos_3.x;
        float _S39 = pos_3.y;
        float a_0 = sin(_S38 * 2.51327419281005859) + cos(_S39 * 2.19911479949951172);
        float b_0 = cos((_S39 + _S38) * 0.9424777626991272) + sin((_S38 - _S39) * 1.2566370964050293);
        float k_1;
        if(_S37)
        {
            k_1 = 0.00124999997206032;
        }
        else
        {
            k_1 = 0.00999999977648258;
        }
        _S23[int(1)] = _S23[int(1)] + (b_0 * rotCos_0 - a_0 * rotSin_0) * k_1;
        _S23[int(0)] = _S23[int(0)] + (a_0 * rotCos_0 + b_0 * rotSin_0) * k_1;
    }
    return _S23;
}

float2 VisibleUv_0(float2 uv_2, int index_1)
{
    float2 _S40;
    if(index_1 < SceneObject_0.gObjectFlags_0.z)
    {
        _S40 = uv_2;
    }
    else
    {
        _S40 = float2(0.0, 0.0);
    }
    return _S40;
}

void SetMeshUvs_0(inout VSOut_0 o_1, float3 pos_4, float2 uv0_1, float2 uv1_1, float2 uv2_1, float2 uv3_1)
{
    o_1.uv0_0 = VisibleUv_0(AnimateUv_0(uv0_1, int(0), pos_4), int(0));
    o_1.uv1_0 = VisibleUv_0(AnimateUv_0(uv1_1, int(1), pos_4), int(1));
    o_1.uv2_0 = VisibleUv_0(AnimateUv_0(uv2_1, int(2), pos_4), int(2));
    o_1.uv3_0 = VisibleUv_0(AnimateUv_0(uv3_1, int(3), pos_4), int(3));
    return;
}

struct VSMeshIn_0
{
    float3 pos_5 : POSITION;
    float3 normal_1 : NORMAL;
    float2 uv0_2 : TEXCOORD0;
    float2 uv1_2 : TEXCOORD1;
    float2 uv2_2 : TEXCOORD2;
    float2 uv3_2 : TEXCOORD3;
};

VSOut_0 VSMeshAnimated(VSMeshIn_0 i_0)
{
    int fade_1;
    if((SceneObject_0.gObjectFlags_0.w & int(4)) != int(0))
    {
        fade_1 = SceneObject_0.gObjectFlags_0.w >> int(8) & int(255);
    }
    else
    {
        fade_1 = int(-1);
    }
    VSOut_0 o_2 = WorldVertex_0(i_0.pos_5, i_0.normal_1, float4(1.0, 1.0, 1.0, 1.0), float4(0.0, 0.0, 0.0, 0.0), (SceneObject_0.gObjectFlags_0.w & int(1)) != int(0), (SceneObject_0.gObjectFlags_0.w & int(2)) != int(0), fade_1);
    SetMeshUvs_0(o_2, i_0.pos_5, i_0.uv0_2, i_0.uv1_2, i_0.uv2_2, i_0.uv3_2);
    return o_2;
}

