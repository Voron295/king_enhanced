// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (VSGColor), не править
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

struct VSColorIn_0
{
    float3 pos_2 : POSITION;
    float4 diffuse_2 : COLOR0;
    float2 uv0_1 : TEXCOORD0;
};

GVSOut_0 VSGColor(VSColorIn_0 i_0)
{
    GVSOut_0 o_1 = GVertex_0(i_0.pos_2, float3(0.0, 0.0, 0.0), VertexColor_0(i_0.diffuse_2), SceneMaterial_0.gMatParams_0.y != 0.0);
    o_1.uv0_0 = i_0.uv0_1;
    return o_1;
}

