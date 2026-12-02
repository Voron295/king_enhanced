// Сгенерировано tools/shaders/build_shaders.py из Scene3D.slang (VSMeshColor SCENE_DISCARD=0), не править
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

float2 VisibleUv_0(float2 uv_0, int index_0)
{
    float2 _S3;
    if(index_0 < SceneObject_0.gObjectFlags_0.z)
    {
        _S3 = uv_0;
    }
    else
    {
        _S3 = float2(0.0, 0.0);
    }
    return _S3;
}

void SetVisibleUvs_0(inout VSOut_0 o_1, float2 uv0_1, float2 uv1_1, float2 uv2_1, float2 uv3_1)
{
    o_1.uv0_0 = VisibleUv_0(uv0_1, int(0));
    o_1.uv1_0 = VisibleUv_0(uv1_1, int(1));
    o_1.uv2_0 = VisibleUv_0(uv2_1, int(2));
    o_1.uv3_0 = VisibleUv_0(uv3_1, int(3));
    return;
}

struct VSMeshColorIn_0
{
    float3 pos_2 : POSITION;
    float4 diffuse_3 : COLOR0;
    float2 uv0_2 : TEXCOORD0;
    float2 uv1_2 : TEXCOORD1;
    float2 uv2_2 : TEXCOORD2;
    float2 uv3_2 : TEXCOORD3;
};

VSOut_0 VSMeshColor(VSMeshColorIn_0 i_0)
{
    VSOut_0 o_2 = ColorVertex_0(i_0.pos_2, i_0.diffuse_3, (SceneObject_0.gObjectFlags_0.w & int(1)) != int(0));
    SetVisibleUvs_0(o_2, i_0.uv0_2, i_0.uv1_2, i_0.uv2_2, i_0.uv3_2);
    return o_2;
}

