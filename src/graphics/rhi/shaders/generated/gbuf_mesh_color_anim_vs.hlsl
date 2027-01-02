// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (VSGMeshColorAnimated), не править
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
    float4 gFrameBackdrop_0;
    float4 gFrameRefract_0;
};

cbuffer SceneFrame_0 : register(b4)
{
    SLANG_ParameterGroup_SceneFrame_0 SceneFrame_0;
}
float4x4 unpackStorage_0(_MatrixStorage_float4x4natural_0 _S1)
{
    return float4x4(_S1.data_0[int(0)][int(0)], _S1.data_0[int(0)][int(1)], _S1.data_0[int(0)][int(2)], _S1.data_0[int(0)][int(3)], _S1.data_0[int(1)][int(0)], _S1.data_0[int(1)][int(1)], _S1.data_0[int(1)][int(2)], _S1.data_0[int(1)][int(3)], _S1.data_0[int(2)][int(0)], _S1.data_0[int(2)][int(1)], _S1.data_0[int(2)][int(2)], _S1.data_0[int(2)][int(3)], _S1.data_0[int(3)][int(0)], _S1.data_0[int(3)][int(1)], _S1.data_0[int(3)][int(2)], _S1.data_0[int(3)][int(3)]);
}

float4 VertexColor_0(float4 color_0)
{
    return color_0;
}

float4 MulRow_0(float4 v_0, float4x4 m_0)
{
    return mul(v_0, m_0);
}

float4 RhiPosition_0(float4 p_0)
{
    return p_0;
}

struct GVSOut_0
{
    float4 pos_0 : SV_Position;
    float4 diffuse_0 : COLOR0;
    float4 normal_0 : TEXCOORD4;
    float4 view_0 : TEXCOORD5;
    float2 uv0_0 : TEXCOORD0;
    float2 uv1_0 : TEXCOORD1;
    float2 uv2_0 : TEXCOORD2;
    float2 uv3_0 : TEXCOORD3;
};

GVSOut_0 GVertex_0(float3 pos_1, float3 normalIn_0, float4 diffuse_1, bool fog_0)
{
    float4 viewPos_0 = MulRow_0(MulRow_0(float4(pos_1, 1.0), unpackStorage_0(SceneObject_0.gWorld_0)), unpackStorage_0(SceneView_0.gView_0));
    GVSOut_0 o_0;
    o_0.pos_0 = RhiPosition_0(MulRow_0(viewPos_0, unpackStorage_0(SceneView_0.gProj_0)));
    o_0.normal_0 = float4(MulRow_0(MulRow_0(float4(normalIn_0, 0.0), unpackStorage_0(SceneObject_0.gWorld_0)), unpackStorage_0(SceneView_0.gView_0)).xyz, 0.0);
    float3 _S2 = viewPos_0.xyz;
    float _S3;
    if(fog_0)
    {
        _S3 = 1.0;
    }
    else
    {
        _S3 = 0.0;
    }
    o_0.view_0 = float4(_S2, _S3);
    o_0.diffuse_0 = diffuse_1;
    float2 _S4 = float2(0.0, 0.0);
    o_0.uv0_0 = _S4;
    o_0.uv1_0 = _S4;
    o_0.uv2_0 = _S4;
    o_0.uv3_0 = _S4;
    return o_0;
}

float2 EnvironmentUv_0(float2 uv_0, float3 pos_2, int type_0, float4 params_0, float minZ_0, float minZValue_0)
{
    float3 p_1 = pos_2;
    bool _S5 = type_0 == int(3);
    if(_S5)
    {
        p_1 = pos_2.x * SceneObject_0.gEnvMatrix_0[int(0)].xyz + pos_2.y * SceneObject_0.gEnvMatrix_0[int(1)].xyz + pos_2.z * SceneObject_0.gEnvMatrix_0[int(2)].xyz + SceneObject_0.gEnvMatrix_0[int(3)].xyz;
    }
    else
    {
        float3 n_0 = normalize(SceneObject_0.gEnvCamera_0.xyz - pos_2);
        float _S6 = n_0.z;
        p_1 = float3(- n_0.x, - n_0.y, _S6);
        if(abs(_S6) < minZ_0)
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
    bool _S7 = type_0 == int(1);
    bool _S8;
    if(_S7)
    {
        _S8 = true;
    }
    else
    {
        _S8 = type_0 == int(2);
    }
    if(_S8)
    {
        float v_1;
        if(_S7)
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
    if(_S5)
    {
        return float2(p_1.x * 0.1428571492433548 + 0.5, 0.60000002384185791 - p_1.z * 0.25);
    }
    return uv_0;
}

float2 AnimateUv_0(float2 uv_1, int index_0, float3 pos_3)
{
    float2 _S9 = uv_1;
    int mode_0 = SceneMaterial_0.gUvMode_0[index_0];
    if(SceneMaterial_0.gUvMode_0[index_0] == int(0))
    {
        return _S9;
    }
    float4 move_0 = SceneMaterial_0.gUvMove_0[index_0];
    float4 params_1 = SceneMaterial_0.gUvParams_0[index_0];
    float t_2 = SceneFrame_0.gFrameTime_0.x;
    bool face_0 = (mode_0 & int(16)) != int(0);
    float2 _S10 = float2(0.0, 0.0);
    bool _S11 = (mode_0 & int(2)) != int(0);
    float rotSin_0;
    float rotCos_0;
    if(_S11)
    {
        float _S12 = move_0.z * t_2;
        float _S13 = cos(_S12);
        rotSin_0 = sin(_S12);
        rotCos_0 = _S13;
    }
    else
    {
        rotSin_0 = 0.0;
        rotCos_0 = 1.0;
    }
    bool _S14 = (mode_0 & int(1)) != int(0);
    bool _S15;
    if(_S14)
    {
        if(face_0)
        {
            _S15 = _S11;
        }
        else
        {
            _S15 = false;
        }
        _S15 = !_S15;
    }
    else
    {
        _S15 = false;
    }
    float2 shift_0;
    if(_S15)
    {
        float2 s_0 = move_0.xy * t_2;
        shift_0 = s_0 - trunc(s_0);
    }
    else
    {
        shift_0 = _S10;
    }
    bool _S16 = (mode_0 & int(8)) != int(0);
    if(_S16)
    {
        float _S17 = t_2 * 4.5;
        float _S18 = cos(_S17);
        rotSin_0 = sin(_S17);
        rotCos_0 = _S18;
    }
    int envType_0 = mode_0 >> int(8);
    if(face_0)
    {
        if(_S14)
        {
            _S9 = _S9 + shift_0;
        }
        else
        {
            if(_S11)
            {
                float2 d_0 = _S9 - params_1.xy;
                float _S19 = d_0.y;
                float _S20 = d_0.x;
                _S9 = float2(_S19 * rotSin_0 + rotCos_0 * _S20 + params_1.x, _S19 * rotCos_0 - rotSin_0 * _S20 + params_1.y);
            }
            else
            {
                if((mode_0 & int(4)) != int(0))
                {
                    _S9 = EnvironmentUv_0(_S9, pos_3, envType_0, params_1, 0.00100000004749745, 0.00100000004749745);
                }
            }
        }
        return _S9;
    }
    if(_S14)
    {
        _S9 = _S9 + shift_0;
    }
    if(_S11)
    {
        float2 d_1 = _S9 - params_1.xy;
        float _S21 = d_1.y;
        float _S22 = d_1.x;
        _S9 = float2(_S21 * rotSin_0 + rotCos_0 * _S22 + params_1.x, _S21 * rotCos_0 - rotSin_0 * _S22 + params_1.y);
    }
    bool _S23 = (mode_0 & int(4)) != int(0);
    if(_S23)
    {
        _S9 = EnvironmentUv_0(_S9, pos_3, envType_0, params_1, 0.00000999999974738, 0.00000999999974738);
    }
    if(_S16)
    {
        float _S24 = pos_3.x;
        float _S25 = pos_3.y;
        float a_0 = sin(_S24 * 2.51327419281005859) + cos(_S25 * 2.19911479949951172);
        float b_0 = cos((_S25 + _S24) * 0.9424777626991272) + sin((_S24 - _S25) * 1.2566370964050293);
        float k_0;
        if(_S23)
        {
            k_0 = 0.00124999997206032;
        }
        else
        {
            k_0 = 0.00999999977648258;
        }
        _S9[int(1)] = _S9[int(1)] + (b_0 * rotCos_0 - a_0 * rotSin_0) * k_0;
        _S9[int(0)] = _S9[int(0)] + (a_0 * rotCos_0 + b_0 * rotSin_0) * k_0;
    }
    return _S9;
}

float2 VisibleUv_0(float2 uv_2, int index_1)
{
    float2 _S26;
    if(index_1 < SceneObject_0.gObjectFlags_0.z)
    {
        _S26 = uv_2;
    }
    else
    {
        _S26 = float2(0.0, 0.0);
    }
    return _S26;
}

struct VSMeshColorIn_0
{
    float3 pos_4 : POSITION;
    float4 diffuse_2 : COLOR0;
    float2 uv0_1 : TEXCOORD0;
    float2 uv1_1 : TEXCOORD1;
    float2 uv2_1 : TEXCOORD2;
    float2 uv3_1 : TEXCOORD3;
};

GVSOut_0 VSGMeshColorAnimated(VSMeshColorIn_0 i_0)
{
    GVSOut_0 o_1 = GVertex_0(i_0.pos_4, float3(0.0, 0.0, 0.0), VertexColor_0(i_0.diffuse_2), (SceneObject_0.gObjectFlags_0.w & int(1)) != int(0));
    o_1.uv0_0 = VisibleUv_0(AnimateUv_0(i_0.uv0_1, int(0), i_0.pos_4), int(0));
    o_1.uv1_0 = VisibleUv_0(AnimateUv_0(i_0.uv1_1, int(1), i_0.pos_4), int(1));
    o_1.uv2_0 = VisibleUv_0(AnimateUv_0(i_0.uv2_1, int(2), i_0.pos_4), int(2));
    o_1.uv3_0 = VisibleUv_0(AnimateUv_0(i_0.uv3_1, int(3), i_0.pos_4), int(3));
    return o_1;
}

