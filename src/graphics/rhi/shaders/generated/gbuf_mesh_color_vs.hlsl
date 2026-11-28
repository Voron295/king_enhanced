// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (VSGMeshColor), не править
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
float4x4 unpackStorage_0(_MatrixStorage_float4x4natural_0 _S1)
{
    return float4x4(_S1.data_0[int(0)][int(0)], _S1.data_0[int(0)][int(1)], _S1.data_0[int(0)][int(2)], _S1.data_0[int(0)][int(3)], _S1.data_0[int(1)][int(0)], _S1.data_0[int(1)][int(1)], _S1.data_0[int(1)][int(2)], _S1.data_0[int(1)][int(3)], _S1.data_0[int(2)][int(0)], _S1.data_0[int(2)][int(1)], _S1.data_0[int(2)][int(2)], _S1.data_0[int(2)][int(3)], _S1.data_0[int(3)][int(0)], _S1.data_0[int(3)][int(1)], _S1.data_0[int(3)][int(2)], _S1.data_0[int(3)][int(3)]);
}

bool IsFoliage_0()
{
    return (SceneObject_0.gObjectFlags_0.x & int(16)) != int(0);
}

float3 DecodeOctahedron_0(float2 e_0)
{
    float2 _S2 = e_0 * 2.0 - 1.0;
    float _S3 = _S2.x;
    float _S4 = _S2.y;
    float _S5 = 1.0 - abs(_S3) - abs(_S4);
    float3 n_0 = float3(_S3, _S4, _S5);
    if(_S5 < 0.0)
    {
        float2 _S6 = 1.0 - abs(n_0.yx);
        float _S7;
        if(n_0.x >= 0.0)
        {
            _S7 = 1.0;
        }
        else
        {
            _S7 = -1.0;
        }
        float _S8;
        if(n_0.y >= 0.0)
        {
            _S8 = 1.0;
        }
        else
        {
            _S8 = -1.0;
        }
        n_0.xy = _S6 * float2(_S7, _S8);
    }
    return normalize(n_0);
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
    float3 _S9 = viewPos_0.xyz;
    float _S10;
    if(fog_0)
    {
        _S10 = 1.0;
    }
    else
    {
        _S10 = 0.0;
    }
    o_0.view_0 = float4(_S9, _S10);
    o_0.diffuse_0 = diffuse_1;
    float2 _S11 = float2(0.0, 0.0);
    o_0.uv0_0 = _S11;
    o_0.uv1_0 = _S11;
    o_0.uv2_0 = _S11;
    o_0.uv3_0 = _S11;
    return o_0;
}

float2 VisibleUv_0(float2 uv_0, int index_0)
{
    float2 _S12;
    if(index_0 < SceneObject_0.gObjectFlags_0.z)
    {
        _S12 = uv_0;
    }
    else
    {
        _S12 = float2(0.0, 0.0);
    }
    return _S12;
}

struct VSMeshColorIn_0
{
    float3 pos_2 : POSITION;
    float4 diffuse_2 : COLOR0;
    float2 uv0_1 : TEXCOORD0;
    float2 uv1_1 : TEXCOORD1;
    float2 uv2_1 : TEXCOORD2;
    float2 uv3_1 : TEXCOORD3;
};

GVSOut_0 VSGMeshColor(VSMeshColorIn_0 i_0)
{
    float3 normal_1;
    if(IsFoliage_0())
    {
        normal_1 = DecodeOctahedron_0(i_0.uv1_1);
    }
    else
    {
        normal_1 = float3(0.0, 0.0, 0.0);
    }
    GVSOut_0 o_1 = GVertex_0(i_0.pos_2, normal_1, VertexColor_0(i_0.diffuse_2), (SceneObject_0.gObjectFlags_0.w & int(1)) != int(0));
    o_1.uv0_0 = VisibleUv_0(i_0.uv0_1, int(0));
    o_1.uv1_0 = VisibleUv_0(i_0.uv1_1, int(1));
    o_1.uv2_0 = VisibleUv_0(i_0.uv2_1, int(2));
    o_1.uv3_0 = VisibleUv_0(i_0.uv3_1, int(3));
    return o_1;
}

