// Сгенерировано tools/shaders/build_shaders.py из Scene3D.slang (VSMeshColorAnimated SCENE_DISCARD=0), не править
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

VSOut_0 ColorVertex_0(float3 pos_1, float4 diffuse_2, bool fog_1)
{
    VSOut_0 o_0;
    o_0.diffuse_1 = diffuse_2;
    if(SceneEnvironment_0.gCabDimming_0.x != 0.0)
    {
        o_0.diffuse_1.xyz = o_0.diffuse_1.xyz * (1.0 - SceneEnvironment_0.gCabDimming_0.x);
    }
    o_0.specular_1 = float4(0.0, 0.0, 0.0, 0.0);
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
    return o_0;
}

float2 EnvironmentUv_0(float2 uv_0, float3 pos_2, int type_0, float4 params_0, float minZ_0, float minZValue_0)
{
    float3 p_1 = pos_2;
    bool _S3 = type_0 == int(3);
    if(_S3)
    {
        p_1 = pos_2.x * SceneObject_0.gEnvMatrix_0[int(0)].xyz + pos_2.y * SceneObject_0.gEnvMatrix_0[int(1)].xyz + pos_2.z * SceneObject_0.gEnvMatrix_0[int(2)].xyz + SceneObject_0.gEnvMatrix_0[int(3)].xyz;
    }
    else
    {
        float3 n_0 = normalize(SceneObject_0.gEnvCamera_0.xyz - pos_2);
        float _S4 = n_0.z;
        p_1 = float3(- n_0.x, - n_0.y, _S4);
        if(abs(_S4) < minZ_0)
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
    if(type_0 == int(0))
    {
        if(p_1.z < 0.00000999999974738)
        {
            p_1[int(2)] = 0.00000999999974738;
        }
        float depth_0 = abs(p_1.z);
        return float2(params_0.z * p_1.x * 0.5 / depth_0 + 0.5, params_0.w * p_1.y * 0.5 / depth_0 + 0.5);
    }
    bool _S5 = type_0 == int(1);
    bool _S6;
    if(_S5)
    {
        _S6 = true;
    }
    else
    {
        _S6 = type_0 == int(2);
    }
    if(_S6)
    {
        float v_1;
        if(_S5)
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
    if(_S3)
    {
        return float2(p_1.x * 0.1428571492433548 + 0.5, 0.60000002384185791 - p_1.z * 0.25);
    }
    return uv_0;
}

float2 AnimateUv_0(float2 uv_1, int index_0, float3 pos_3)
{
    float2 _S7 = uv_1;
    int mode_0 = SceneMaterial_0.gUvMode_0[index_0];
    if(SceneMaterial_0.gUvMode_0[index_0] == int(0))
    {
        return _S7;
    }
    float4 move_0 = SceneMaterial_0.gUvMove_0[index_0];
    float4 params_1 = SceneMaterial_0.gUvParams_0[index_0];
    float t_2 = SceneFrame_0.gFrameTime_0.x;
    bool face_0 = (mode_0 & int(16)) != int(0);
    float2 _S8 = float2(0.0, 0.0);
    bool _S9 = (mode_0 & int(2)) != int(0);
    float rotSin_0;
    float rotCos_0;
    if(_S9)
    {
        float _S10 = move_0.z * t_2;
        float _S11 = cos(_S10);
        rotSin_0 = sin(_S10);
        rotCos_0 = _S11;
    }
    else
    {
        rotSin_0 = 0.0;
        rotCos_0 = 1.0;
    }
    bool _S12 = (mode_0 & int(1)) != int(0);
    bool _S13;
    if(_S12)
    {
        if(face_0)
        {
            _S13 = _S9;
        }
        else
        {
            _S13 = false;
        }
        _S13 = !_S13;
    }
    else
    {
        _S13 = false;
    }
    float2 shift_0;
    if(_S13)
    {
        float2 s_0 = move_0.xy * t_2;
        shift_0 = s_0 - trunc(s_0);
    }
    else
    {
        shift_0 = _S8;
    }
    bool _S14 = (mode_0 & int(8)) != int(0);
    if(_S14)
    {
        float _S15 = t_2 * 4.5;
        float _S16 = cos(_S15);
        rotSin_0 = sin(_S15);
        rotCos_0 = _S16;
    }
    int envType_0 = mode_0 >> int(8);
    if(face_0)
    {
        if(_S12)
        {
            _S7 = _S7 + shift_0;
        }
        else
        {
            if(_S9)
            {
                float2 d_0 = _S7 - params_1.xy;
                float _S17 = d_0.y;
                float _S18 = d_0.x;
                _S7 = float2(_S17 * rotSin_0 + rotCos_0 * _S18 + params_1.x, _S17 * rotCos_0 - rotSin_0 * _S18 + params_1.y);
            }
            else
            {
                if((mode_0 & int(4)) != int(0))
                {
                    _S7 = EnvironmentUv_0(_S7, pos_3, envType_0, params_1, 0.00100000004749745, 0.00100000004749745);
                }
            }
        }
        return _S7;
    }
    if(_S12)
    {
        _S7 = _S7 + shift_0;
    }
    if(_S9)
    {
        float2 d_1 = _S7 - params_1.xy;
        float _S19 = d_1.y;
        float _S20 = d_1.x;
        _S7 = float2(_S19 * rotSin_0 + rotCos_0 * _S20 + params_1.x, _S19 * rotCos_0 - rotSin_0 * _S20 + params_1.y);
    }
    bool _S21 = (mode_0 & int(4)) != int(0);
    if(_S21)
    {
        _S7 = EnvironmentUv_0(_S7, pos_3, envType_0, params_1, 0.00000999999974738, 0.00000999999974738);
    }
    if(_S14)
    {
        float _S22 = pos_3.x;
        float _S23 = pos_3.y;
        float a_0 = sin(_S22 * 2.51327419281005859) + cos(_S23 * 2.19911479949951172);
        float b_0 = cos((_S23 + _S22) * 0.9424777626991272) + sin((_S22 - _S23) * 1.2566370964050293);
        float k_0;
        if(_S21)
        {
            k_0 = 0.00124999997206032;
        }
        else
        {
            k_0 = 0.00999999977648258;
        }
        _S7[int(1)] = _S7[int(1)] + (b_0 * rotCos_0 - a_0 * rotSin_0) * k_0;
        _S7[int(0)] = _S7[int(0)] + (a_0 * rotCos_0 + b_0 * rotSin_0) * k_0;
    }
    return _S7;
}

float2 VisibleUv_0(float2 uv_2, int index_1)
{
    float2 _S24;
    if(index_1 < SceneObject_0.gObjectFlags_0.z)
    {
        _S24 = uv_2;
    }
    else
    {
        _S24 = float2(0.0, 0.0);
    }
    return _S24;
}

void SetMeshUvs_0(inout VSOut_0 o_1, float3 pos_4, float2 uv0_1, float2 uv1_1, float2 uv2_1, float2 uv3_1)
{
    o_1.uv0_0 = VisibleUv_0(AnimateUv_0(uv0_1, int(0), pos_4), int(0));
    o_1.uv1_0 = VisibleUv_0(AnimateUv_0(uv1_1, int(1), pos_4), int(1));
    o_1.uv2_0 = VisibleUv_0(AnimateUv_0(uv2_1, int(2), pos_4), int(2));
    o_1.uv3_0 = VisibleUv_0(AnimateUv_0(uv3_1, int(3), pos_4), int(3));
    return;
}

struct VSMeshColorIn_0
{
    float3 pos_5 : POSITION;
    float4 diffuse_3 : COLOR0;
    float2 uv0_2 : TEXCOORD0;
    float2 uv1_2 : TEXCOORD1;
    float2 uv2_2 : TEXCOORD2;
    float2 uv3_2 : TEXCOORD3;
};

VSOut_0 VSMeshColorAnimated(VSMeshColorIn_0 i_0)
{
    VSOut_0 o_2 = ColorVertex_0(i_0.pos_5, i_0.diffuse_3, (SceneObject_0.gObjectFlags_0.w & int(1)) != int(0));
    SetMeshUvs_0(o_2, i_0.pos_5, i_0.uv0_2, i_0.uv1_2, i_0.uv2_2, i_0.uv3_2);
    return o_2;
}

