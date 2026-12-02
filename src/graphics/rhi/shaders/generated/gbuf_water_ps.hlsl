// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (PSGBuffer SCENE_SURFACE=2), не править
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
struct SsrSource_0
{
    float4  worldToView_0[int(3)];
    float4 projection_0;
    float4 viewport_0;
    float4 target_0;
    float4 params_0;
    float4 fade_0;
};

struct SLANG_ParameterGroup_SceneWater_0
{
    float4 gWaterProbe_0;
    float4 gWaterBoxMin_0;
    float4 gWaterBoxMax_0;
    float4 gWaterFarProbe_0;
    float4 gWaterParams_0;
    float4 gWaterDebug_0;
    SsrSource_0 gWaterSsr_0;
    int4 gWaterLightCount_0;
    float4  gWaterLights_0[int(32)];
    float4  gWaterLightColors_0[int(32)];
};

cbuffer SceneWater_0 : register(b7)
{
    SLANG_ParameterGroup_SceneWater_0 SceneWater_0;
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
Texture2D<float4 > tex11_0 : register(t11);

TextureCube<float4 > tex10_0 : register(t10);

SamplerState tex10Sampler_0 : register(s10);

TextureCube<float4 > tex14_0 : register(t14);

SamplerState tex14Sampler_0 : register(s14);

SamplerState tex11Sampler_0 : register(s11);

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

float4 MulRow_0(float4 v_0, float4x4 m_3)
{
    return mul(v_0, m_3);
}

float3 ViewToWorldVector_0(float3 v_1)
{
    float3 a_0 = MulRow_0(float4(1.0, 0.0, 0.0, 0.0), unpackStorage_0(SceneView_0.gView_0)).xyz;
    float3 b_0 = MulRow_0(float4(0.0, 1.0, 0.0, 0.0), unpackStorage_0(SceneView_0.gView_0)).xyz;
    float3 c_2 = MulRow_0(float4(0.0, 0.0, 1.0, 0.0), unpackStorage_0(SceneView_0.gView_0)).xyz;
    float3 bc_0 = cross(b_0, c_2);
    return float3(dot(v_1, bc_0), dot(v_1, cross(c_2, a_0)), dot(v_1, cross(a_0, b_0))) / dot(a_0, bc_0);
}

float3 ViewToWorldPosition_0(float3 view_1)
{
    return ViewToWorldVector_0(view_1 - MulRow_0(float4(0.0, 0.0, 0.0, 1.0), unpackStorage_0(SceneView_0.gView_0)).xyz);
}

float EnvRoughness_0(float power_0)
{
    return sqrt(2.0 / (max(power_0, 0.0) + 2.0));
}

float3 SsrWorldToView_0(float3 world_0, SsrSource_0 s_1)
{
    float4 p_0 = float4(world_0, 1.0);
    return float3(dot(p_0, s_1.worldToView_0[int(0)]), dot(p_0, s_1.worldToView_0[int(1)]), dot(p_0, s_1.worldToView_0[int(2)]));
}

float3 SsrWorldToViewDirection_0(float3 dir_0, SsrSource_0 s_2)
{
    return float3(dot(dir_0, s_2.worldToView_0[int(0)].xyz), dot(dir_0, s_2.worldToView_0[int(1)].xyz), dot(dir_0, s_2.worldToView_0[int(2)].xyz));
}

float3 SsrOriginBias_0(float3 pos_1, float3 normal_1)
{
    return pos_1 + normal_1 * (0.01999999955296516 + 0.0020000000949949 * abs(pos_1.z));
}

float SsrJitter_0(float2 pixel_0)
{
    return frac(52.98291778564453125 * frac(dot(floor(pixel_0), float2(0.06711056083440781, 0.00583714991807938))));
}

float3 SsrProject_0(float3 p_1, SsrSource_0 s_3)
{
    float _S15 = p_1.z;
    return float3((float2(p_1.x * s_3.projection_0.x / _S15 + s_3.projection_0.z, - (p_1.y * s_3.projection_0.y / _S15 + s_3.projection_0.w)) * 0.5 + 0.5) / s_3.viewport_0.zw + s_3.viewport_0.xy, 1.0 / _S15);
}

float SsrClipSegment_0(float2 h0_0, float2 d_1, float2 lo_0, float2 hi_0)
{
    float _S16 = d_1.x;
    float t_2;
    if(_S16 > 0.0)
    {
        t_2 = min(1.0, (hi_0.x - h0_0.x) / _S16);
    }
    else
    {
        if(_S16 < 0.0)
        {
            t_2 = min(1.0, (lo_0.x - h0_0.x) / _S16);
        }
        else
        {
            t_2 = 1.0;
        }
    }
    float _S17 = d_1.y;
    if(_S17 > 0.0)
    {
        t_2 = min(t_2, (hi_0.y - h0_0.y) / _S17);
    }
    else
    {
        if(_S17 < 0.0)
        {
            t_2 = min(t_2, (lo_0.y - h0_0.y) / _S17);
        }
    }
    return max(t_2, 0.0);
}

float SsrSceneDepth_0(float2 px_0)
{
    return tex11_0.Load(int3(int(px_0.x), int(px_0.y), int(0))).w;
}

float SsrSceneDepthSmooth_0(float2 px_1)
{
    float2 _S18 = px_1 - 0.5;
    float2 base_1 = floor(_S18);
    float2 f_0 = _S18 - base_1;
    float2 c_3 = base_1 + 0.5;
    float _S19 = f_0.x;
    return lerp(lerp(SsrSceneDepth_0(c_3), SsrSceneDepth_0(c_3 + float2(1.0, 0.0)), _S19), lerp(SsrSceneDepth_0(c_3 + float2(0.0, 1.0)), SsrSceneDepth_0(c_3 + float2(1.0, 1.0)), _S19), f_0.y);
}

float SsrTravel_0(float3 origin_0, float3 end_0, float h0z_0, float h1z_0, float t_3, float len_0)
{
    float z_0 = 1.0 / lerp(h0z_0, h1z_0, t_3);
    float _S20 = origin_0.z;
    float _S21 = end_0.z - _S20;
    float _S22;
    if(abs(_S21) > 0.00009999999747379)
    {
        _S22 = saturate((z_0 - _S20) / _S21);
    }
    else
    {
        _S22 = t_3;
    }
    return _S22 * len_0;
}

struct SsrHit_0
{
    float2 px_2;
    float z_1;
    float travel_0;
    float confidence_0;
    float free_0;
};

SsrHit_0 SsrMarch_0(float3 origin_1, float3 dir_1, float roughness_0, float jitter_0, SsrSource_0 s_4)
{
    SsrHit_0 miss_0;
    miss_0.px_2 = float2(0.0, 0.0);
    miss_0.z_1 = 0.0;
    miss_0.travel_0 = 0.0;
    miss_0.confidence_0 = 0.0;
    miss_0.free_0 = 0.0;
    bool front_0;
    if(s_4.target_0.w <= 0.0)
    {
        front_0 = true;
    }
    else
    {
        front_0 = roughness_0 >= s_4.params_0.w;
    }
    if(front_0)
    {
        front_0 = true;
    }
    else
    {
        front_0 = origin_1.z <= 0.05000000074505806;
    }
    if(front_0)
    {
        return miss_0;
    }
    float maxDistance_0 = s_4.params_0.z;
    float _S23 = dir_1.z;
    float len_1;
    if(_S23 < 0.0)
    {
        len_1 = min(maxDistance_0, (origin_1.z - 0.05000000074505806) / - _S23);
    }
    else
    {
        len_1 = maxDistance_0;
    }
    if(len_1 <= 0.0)
    {
        return miss_0;
    }
    float3 end_1 = origin_1 + dir_1 * len_1;
    float3 h0_1 = SsrProject_0(origin_1, s_4);
    float3 h1_0 = SsrProject_0(end_1, s_4);
    float2 lo_1 = s_4.viewport_0.xy;
    float2 _S24 = s_4.viewport_0.zw;
    float2 hi_1 = lo_1 + 1.0 / _S24 - 1.0;
    float2 _S25 = h1_0.xy;
    float2 _S26 = h0_1.xy;
    float2 d_2 = _S25 - _S26;
    float span_0 = length(d_2);
    float tMax_0 = SsrClipSegment_0(_S26, d_2, lo_1, hi_1);
    if(span_0 * tMax_0 < 1.5)
    {
        return miss_0;
    }
    float edgeFade_0;
    float hitT_0;
    int _S27 = clamp(int(s_4.params_0.x), int(1), int(64));
    float _S28 = origin_1.z;
    float prevScene_0 = -1.0;
    front_0 = true;
    bool probed_0 = false;
    float prevZ_0 = _S28;
    float prevT_0 = 0.0;
    bool clear_0 = true;
    float freeT_0 = 0.0;
    int i_2 = int(0);
    int k_0 = int(0);
    float _S29 = h0_1.z;
    float _S30 = h1_0.z;
    float _S31 = s_4.fade_0.x;
    bool _S32 = _S31 > 0.0;
    float _S33 = float(_S27);
    float _S34 = _S23 + 0.34999999403953552;
    float _S35 = s_4.params_0.w;
    float roughFade_0 = 1.0 - smoothstep(_S35 * 0.60000002384185791, _S35, roughness_0);
    float _S36 = _S30 - _S29;
    float _S37 = s_4.params_0.y;
    for(;;)
    {
        if(i_2 < int(128))
        {
        }
        else
        {
            hitT_0 = -1.0;
            break;
        }
        if(k_0 >= _S27)
        {
            hitT_0 = -1.0;
            break;
        }
        float t_4 = (float(k_0) + 1.0 - jitter_0) / _S33 * tMax_0;
        float rayZ_0 = 1.0 / lerp(_S29, _S30, t_4);
        float target_1 = prevScene_0 * 1.00499999523162842 + 0.01999999955296516;
        bool _S38;
        if(front_0)
        {
            _S38 = !probed_0;
        }
        else
        {
            _S38 = false;
        }
        bool _S39;
        if(_S38)
        {
            _S39 = prevScene_0 > 0.0;
        }
        else
        {
            _S39 = false;
        }
        bool _S40;
        if(_S39)
        {
            _S40 = prevZ_0 < target_1;
        }
        else
        {
            _S40 = false;
        }
        bool probe_0;
        if(_S40)
        {
            probe_0 = target_1 < rayZ_0;
        }
        else
        {
            probe_0 = false;
        }
        bool probe_1;
        if(probe_0)
        {
            float probeT_0 = (1.0 / target_1 - _S29) / _S36;
            if(probeT_0 > prevT_0)
            {
                probe_1 = probeT_0 < t_4;
            }
            else
            {
                probe_1 = false;
            }
            if(probe_1)
            {
                hitT_0 = probeT_0;
                edgeFade_0 = target_1;
            }
            else
            {
                hitT_0 = t_4;
                edgeFade_0 = rayZ_0;
            }
        }
        else
        {
            probe_1 = probe_0;
            hitT_0 = t_4;
            edgeFade_0 = rayZ_0;
        }
        if(!probe_1)
        {
            k_0 = k_0 + int(1);
        }
        if(hitT_0 * span_0 >= 1.5)
        {
            float scene_0 = SsrSceneDepth_0(lerp(_S26, _S25, (float2)hitT_0));
            float gap_0 = edgeFade_0 - scene_0;
            bool _S41;
            if(gap_0 > 0.0)
            {
                _S41 = front_0;
            }
            else
            {
                _S41 = false;
            }
            bool _S42;
            if(_S41)
            {
                _S42 = gap_0 < _S37 + abs(edgeFade_0 - prevZ_0);
            }
            else
            {
                _S42 = false;
            }
            if(_S42)
            {
                float a_1 = prevT_0;
                float b_1 = hitT_0;
                int r_0 = int(0);
                for(;;)
                {
                    if(r_0 < int(5))
                    {
                    }
                    else
                    {
                        break;
                    }
                    float m_4 = (a_1 + b_1) * 0.5;
                    if(1.0 / lerp(_S29, _S30, m_4) > SsrSceneDepth_0(lerp(_S26, _S25, (float2)m_4)))
                    {
                        b_1 = m_4;
                    }
                    else
                    {
                        a_1 = m_4;
                    }
                    r_0 = r_0 + int(1);
                }
                float az_0 = 1.0 / lerp(_S29, _S30, a_1);
                float bz_0 = 1.0 / lerp(_S29, _S30, b_1);
                if(bz_0 - SsrSceneDepth_0(lerp(_S26, _S25, (float2)b_1)) <= _S37 + abs(bz_0 - az_0))
                {
                    float ga_0 = az_0 - SsrSceneDepthSmooth_0(lerp(_S26, _S25, (float2)a_1));
                    float gb_0 = bz_0 - SsrSceneDepthSmooth_0(lerp(_S26, _S25, (float2)b_1));
                    if(gb_0 > ga_0)
                    {
                        prevScene_0 = max(a_1 + (b_1 - a_1) * clamp(- ga_0 / (gb_0 - ga_0), -1.0, 2.0), 0.0);
                    }
                    else
                    {
                        prevScene_0 = b_1;
                    }
                    hitT_0 = prevScene_0;
                    break;
                }
            }
            bool front_1 = gap_0 <= 0.0;
            bool _S43;
            if(clear_0)
            {
                _S43 = front_1;
            }
            else
            {
                _S43 = false;
            }
            clear_0 = _S43;
            prevScene_0 = scene_0;
            front_0 = front_1;
        }
        if(clear_0)
        {
            freeT_0 = hitT_0;
        }
        int _S44 = i_2 + int(1);
        probed_0 = probe_1;
        prevZ_0 = edgeFade_0;
        prevT_0 = hitT_0;
        i_2 = _S44;
    }
    if(hitT_0 < 0.0)
    {
        miss_0.free_0 = SsrTravel_0(origin_1, end_1, _S29, _S30, freeT_0, len_1);
        return miss_0;
    }
    SsrHit_0 hit_0;
    hit_0.px_2 = lerp(_S26, _S25, (float2)hitT_0);
    hit_0.z_1 = 1.0 / lerp(_S29, _S30, hitT_0);
    float _S45 = SsrTravel_0(origin_1, end_1, _S29, _S30, hitT_0, len_1);
    hit_0.travel_0 = _S45;
    hit_0.free_0 = _S45;
    float2 edge_0 = min(hit_0.px_2 - lo_1, hi_1 - hit_0.px_2) * _S24;
    if(_S32)
    {
        edgeFade_0 = saturate(min(edge_0.x, edge_0.y) / _S31);
    }
    else
    {
        edgeFade_0 = 1.0;
    }
    hit_0.confidence_0 = edgeFade_0 * saturate(_S34 / 0.34999999403953552) * saturate((1.0 - hit_0.travel_0 / maxDistance_0) / 0.25) * roughFade_0;
    return hit_0;
}

float3 EnvSphereDirection_0(float3 pos_2, float3 ray_0, float3 center_0, float radius_0)
{
    float3 d_3 = pos_2 - center_0;
    float b_2 = dot(d_3, ray_0);
    float c_4 = dot(d_3, d_3) - radius_0 * radius_0;
    if(c_4 >= 0.0)
    {
        return ray_0;
    }
    return normalize(d_3 + ray_0 * (- b_2 + sqrt(max(b_2 * b_2 - c_4, 0.0))));
}

float3 EnvProxyDirection_0(float3 pos_3, float3 ray_1, float3 probe_2, float4 boxMin_0, float4 boxMax_0)
{
    float3 _S46 = pos_3;
    int mode_0 = int(boxMin_0.w + 0.5);
    if(mode_0 == int(1))
    {
        float3 _S47 = boxMin_0.xyz;
        float3 _S48 = boxMax_0.xyz;
        float2 inside_0 = abs(_S46.xy - ((_S47 + _S48) * 0.5).xy) / max((_S48 - _S47) * 0.5, (float3)0.00000999999974738).xy;
        float weight_0 = 1.0 - smoothstep(0.34999999403953552, 1.0, max(inside_0.x, inside_0.y));
        if(weight_0 <= 0.0)
        {
            return ray_1;
        }
        _S46[int(2)] = clamp(_S46.z, boxMin_0.z + 0.00999999977648258, boxMax_0.z - 0.00999999977648258);
        float _S49 = ray_1.x;
        float weight_1;
        if(abs(_S49) > 0.00000999999974738)
        {
            weight_1 = _S49;
        }
        else
        {
            weight_1 = 0.00000999999974738;
        }
        float _S50 = ray_1.y;
        float _S51;
        if(abs(_S50) > 0.00000999999974738)
        {
            _S51 = _S50;
        }
        else
        {
            _S51 = 0.00000999999974738;
        }
        float _S52 = ray_1.z;
        float _S53;
        if(abs(_S52) > 0.00000999999974738)
        {
            _S53 = _S52;
        }
        else
        {
            _S53 = 0.00000999999974738;
        }
        float3 safe_0 = float3(weight_1, _S51, _S53);
        float3 exits_0 = max((_S48 - _S46) / safe_0, (_S47 - _S46) / safe_0);
        float t_5 = min(exits_0.x, min(exits_0.y, exits_0.z));
        if(t_5 <= 0.0)
        {
            return ray_1;
        }
        float3 corrected_0 = normalize(_S46 + ray_1 * t_5 - probe_2);
        if(_S52 > 0.0)
        {
            weight_1 = weight_0 * saturate((corrected_0.z + 0.10000000149011612) / 0.10000000149011612);
        }
        else
        {
            weight_1 = weight_0;
        }
        return normalize(lerp(ray_1, corrected_0, (float3)weight_1));
    }
    if(mode_0 == int(2))
    {
        return EnvSphereDirection_0(_S46, ray_1, probe_2, boxMax_0.w);
    }
    return ray_1;
}

float EnvCubeSize_0()
{
    uint width_0;
    uint height_0;
    tex10_0.GetDimensions(width_0, height_0);
    return float(width_0);
}

float3 EnvCubeDirection_0(float3 world_1)
{
    return float3(world_1.x, world_1.z, world_1.y);
}

float EnvDepthGap_0(float3 p_2)
{
    return length(p_2) - tex10_0.SampleLevel(tex10Sampler_0, EnvCubeDirection_0(p_2), 0.0).w;
}

float3 EnvTexelCenter_0(float3 dir_2, float size_0)
{
    float3 a_2 = abs(dir_2);
    float _S54 = a_2.x;
    float _S55 = a_2.y;
    float major_0 = max(_S54, max(_S55, a_2.z));
    float3 st_0 = dir_2 / major_0;
    float3 snapped_0 = (min(floor((st_0 * 0.5 + 0.5) * size_0), (float3)(size_0 - 1.0)) + 0.5) / size_0 * 2.0 - 1.0;
    if(_S54 >= major_0)
    {
        return float3(st_0.x, snapped_0.y, snapped_0.z);
    }
    if(_S55 >= major_0)
    {
        return float3(snapped_0.x, st_0.y, snapped_0.z);
    }
    return float3(snapped_0.x, snapped_0.y, st_0.z);
}

float EnvDepthTexelGap_0(float3 p_3, float size_1)
{
    return length(p_3) - tex10_0.SampleLevel(tex10Sampler_0, EnvTexelCenter_0(EnvCubeDirection_0(p_3), size_1), 0.0).w;
}

bool EnvDepthCrossing_0(float3 pos_4, float3 ray_2, float3 probe_3, float free_1, out float3 crossing_0)
{
    crossing_0 = ray_2;
    float size_2 = EnvCubeSize_0();
    float3 x_0 = pos_4 - probe_3;
    float _S56 = length(x_0);
    float _S57 = max(_S56, 0.5);
    float prevT_1;
    if(_S56 > 0.5)
    {
        prevT_1 = EnvDepthGap_0(x_0);
    }
    else
    {
        prevT_1 = -1.0;
    }
    float prevGap_0;
    if(free_1 > 0.0)
    {
        float _S58 = EnvDepthTexelGap_0(x_0 + ray_2 * free_1, size_2);
        prevT_1 = free_1;
        prevGap_0 = _S58;
    }
    else
    {
        float _S59 = prevT_1;
        prevT_1 = 0.0;
        prevGap_0 = _S59;
    }
    int k_1 = int(1);
    for(;;)
    {
        if(k_1 <= int(12))
        {
        }
        else
        {
            break;
        }
        float s_5 = 0.94999998807907104 * float(k_1) / 12.0;
        float t_6 = _S57 * s_5 / (1.0 - s_5);
        if(t_6 <= prevT_1)
        {
            k_1 = k_1 + int(1);
            continue;
        }
        float gap_1 = EnvDepthTexelGap_0(x_0 + ray_2 * t_6, size_2);
        bool _S60;
        if(gap_1 >= 0.0)
        {
            _S60 = prevGap_0 < 0.0;
        }
        else
        {
            _S60 = false;
        }
        if(_S60)
        {
            float a_3 = prevT_1;
            float b_3 = t_6;
            float gb_1 = gap_1;
            int r_1 = int(0);
            for(;;)
            {
                if(r_1 < int(5))
                {
                }
                else
                {
                    break;
                }
                float m_5 = (a_3 + b_3) * 0.5;
                float gm_0 = EnvDepthTexelGap_0(x_0 + ray_2 * m_5, size_2);
                if(gm_0 >= 0.0)
                {
                    b_3 = m_5;
                    gb_1 = gm_0;
                }
                else
                {
                    a_3 = m_5;
                }
                r_1 = r_1 + int(1);
            }
            float3 back_0 = x_0 + ray_2 * b_3;
            if(gb_1 <= 0.5 + length(back_0) * 6.0 * 2.0 / size_2 + (b_3 - a_3))
            {
                float sa_0 = EnvDepthGap_0(x_0 + ray_2 * a_3);
                float sb_0 = EnvDepthGap_0(back_0);
                float h_0;
                if(sb_0 > sa_0)
                {
                    h_0 = max(a_3 + (b_3 - a_3) * clamp(- sa_0 / (sb_0 - sa_0), -1.0, 2.0), 0.5 * b_3);
                }
                else
                {
                    h_0 = b_3;
                }
                crossing_0 = x_0 + ray_2 * h_0;
                return true;
            }
        }
        prevT_1 = t_6;
        prevGap_0 = gap_1;
        k_1 = k_1 + int(1);
    }
    return false;
}

struct EnvPick_0
{
    float3 dir_3;
    bool farLayer_0;
};

EnvPick_0 EnvParallaxPick_0(float3 pos_5, float3 ray_3, float3 probe_4, float4 boxMin_1, float4 boxMax_1, float4 farProbe_0, float hit_1, float free_2)
{
    EnvPick_0 pick_0;
    pick_0.dir_3 = ray_3;
    pick_0.farLayer_0 = false;
    if(hit_1 > 0.0)
    {
        float3 target_2 = pos_5 + ray_3 * hit_1 - probe_4;
        float len_2 = length(target_2);
        if(len_2 > 0.5)
        {
            pick_0.dir_3 = target_2 / len_2;
            return pick_0;
        }
    }
    if(int(boxMin_1.w + 0.5) != int(3))
    {
        pick_0.dir_3 = EnvProxyDirection_0(pos_5, ray_3, probe_4, boxMin_1, boxMax_1);
        return pick_0;
    }
    float3 crossing_1;
    bool _S61 = EnvDepthCrossing_0(pos_5, ray_3, probe_4, free_2, crossing_1);
    if(_S61)
    {
        pick_0.dir_3 = normalize(crossing_1);
        return pick_0;
    }
    float _S62 = farProbe_0.w;
    if(_S62 > 0.0)
    {
        pick_0.farLayer_0 = true;
        pick_0.dir_3 = EnvSphereDirection_0(pos_5, ray_3, farProbe_0.xyz, _S62);
    }
    return pick_0;
}

float EnvRoughnessMip_0(float roughness_1, float maxMip_0)
{
    return sqrt(saturate(roughness_1)) * maxMip_0;
}

float EnvMipLevel_0(float power_1, float maxMip_1)
{
    return EnvRoughnessMip_0(EnvRoughness_0(power_1), maxMip_1);
}

float4 EnvSampleLayer_0(float3 dir_4, float level_0, bool farLayer_1)
{
    if(farLayer_1)
    {
        return tex14_0.SampleLevel(tex14Sampler_0, dir_4, level_0);
    }
    return tex10_0.SampleLevel(tex10Sampler_0, dir_4, level_0);
}

float2 ReflectLobe_0(float roughness_2, float stretch_0)
{
    float root_0 = sqrt(max(stretch_0, 1.0));
    return float2(roughness_2 / root_0, roughness_2 * root_0);
}

struct EnvLightLobe_0
{
    float3 ray_4;
    float3 normal_2;
    float3 across_0;
    float3 along_0;
    float2 width2_0;
};

EnvLightLobe_0 MakeEnvLightLobe_0(float3 ray_5, float3 normal_3, float roughness_3, float stretch_1)
{
    float2 width_1 = ReflectLobe_0(max(roughness_3, 0.0020000000949949), stretch_1) * 2.0;
    EnvLightLobe_0 lobe_0;
    lobe_0.ray_4 = ray_5;
    lobe_0.normal_2 = normal_3;
    lobe_0.width2_0 = width_1 * width_1;
    float3 along_1 = normal_3 - ray_5 * dot(normal_3, ray_5);
    float len_3 = length(along_1);
    float3 along_2;
    if(len_3 < 0.00000999999974738)
    {
        if(abs(ray_5.z) < 0.89999997615814209)
        {
            along_2 = float3(0.0, 0.0, 1.0);
        }
        else
        {
            along_2 = float3(1.0, 0.0, 0.0);
        }
        along_2 = normalize(cross(cross(ray_5, along_2), ray_5));
    }
    else
    {
        along_2 = along_1 / len_3;
    }
    lobe_0.along_0 = along_2;
    lobe_0.across_0 = cross(ray_5, along_2);
    return lobe_0;
}

float3 EnvLightReflection_0(EnvLightLobe_0 lobe_1, float3 pos_6, float3 probe_5, float4 light_1, float4 color_0)
{
    float3 _S63 = light_1.xyz;
    float3 toLight_0 = _S63 - pos_6;
    float distance_0 = length(toLight_0);
    if(distance_0 < 0.00999999977648258)
    {
        return float3(0.0, 0.0, 0.0);
    }
    float3 l_0 = toLight_0 / distance_0;
    float c_5 = dot(l_0, lobe_1.ray_4);
    float horizon_0 = saturate(dot(l_0, lobe_1.normal_2) / 0.05000000074505806);
    bool _S64;
    if(c_5 < 0.00100000004749745)
    {
        _S64 = true;
    }
    else
    {
        _S64 = horizon_0 <= 0.0;
    }
    if(_S64)
    {
        return float3(0.0, 0.0, 0.0);
    }
    float angle_1 = atan(light_1.w / max(distance_0, 5.0));
    float angle2_0 = angle_1 * angle_1;
    float2 width2_1 = lobe_1.width2_0 + angle2_0;
    float2 offset_0 = float2(dot(l_0, lobe_1.across_0), dot(l_0, lobe_1.along_0)) / c_5;
    float _S65 = offset_0.x;
    float _S66 = width2_1.x;
    float _S67 = offset_0.y;
    float _S68 = width2_1.y;
    float q_0 = 1.0 + _S65 * _S65 / _S66 + _S67 * _S67 / _S68;
    float3 radiance_0 = color_0.xyz * (angle2_0 * horizon_0 / (sqrt(_S66 * _S68) * q_0 * q_0 * c_5 * c_5 * c_5));
    if(max(radiance_0.x, max(radiance_0.y, radiance_0.z)) < 0.00009999999747379)
    {
        return float3(0.0, 0.0, 0.0);
    }
    float3 fromProbe_0 = _S63 - probe_5;
    float probeDistance_0 = length(fromProbe_0);
    float3 radiance_1;
    if(probeDistance_0 > 0.00999999977648258)
    {
        radiance_1 = radiance_0 * saturate((tex10_0.SampleLevel(tex10Sampler_0, EnvCubeDirection_0(fromProbe_0 / probeDistance_0), 0.0).w - probeDistance_0) / max(color_0.w, 0.00999999977648258) + 1.0);
    }
    else
    {
        radiance_1 = radiance_0;
    }
    return radiance_1;
}

float SsrPixelsPerMeter_0(float z_2, SsrSource_0 s_6)
{
    return s_6.projection_0.y * 0.5 / (s_6.viewport_0.w * max(z_2, 0.05000000074505806));
}

float SsrDepthAgreement_0(float a_4, float z_3, float texel_2)
{
    float tolerance_0 = 0.25 + 0.05000000074505806 * z_3 + texel_2;
    float dev_0 = abs(a_4 - z_3);
    float _S69;
    if(dev_0 < 2.0 * tolerance_0)
    {
        _S69 = saturate(2.0 - dev_0 / tolerance_0);
    }
    else
    {
        _S69 = 0.0;
    }
    return _S69;
}

float3 SsrSourceColor_0(float2 px_3, float lod_0, float z_4, SsrSource_0 s_7)
{
    float metersPerPixel_0 = 1.0 / SsrPixelsPerMeter_0(z_4, s_7);
    float2 uv_1 = px_3 / s_7.target_0.xy;
    float3 _S70 = float3(0.0, 0.0, 0.0);
    int i_3 = int(0);
    float level_1 = lod_0;
    float rest_0 = 1.0;
    float3 color_1 = _S70;
    float4 _S71 = tex11_0.SampleLevel(tex11Sampler_0, uv_1, 0.0);
    float2 _S72 = px_3 - 0.5;
    float2 base_2 = floor(_S72);
    float2 _S73 = _S72 - base_2;
    float2 _S74 = 1.0 - _S73;
    float w_0 = SsrDepthAgreement_0(_S71.w, z_4, metersPerPixel_0);
    bool _S75 = w_0 < 1.0;
    float3 _S76 = (float3)w_0;
    for(;;)
    {
        if(i_3 < int(8))
        {
        }
        else
        {
            break;
        }
        if(level_1 <= 0.0)
        {
            break;
        }
        float4 c_6 = tex11_0.SampleLevel(tex11Sampler_0, uv_1, level_1);
        float w_1 = SsrDepthAgreement_0(c_6.w, z_4, (exp2((level_1))) * metersPerPixel_0) * rest_0;
        float3 color_2 = color_1 + c_6.xyz * w_1;
        float rest_1 = rest_0 - w_1;
        if(rest_1 <= 0.00100000004749745)
        {
            return color_2;
        }
        float level_2 = level_1 - 1.0;
        i_3 = i_3 + int(1);
        level_1 = level_2;
        rest_0 = rest_1;
        color_1 = color_2;
    }
    float4 c_7 = _S71;
    if(_S75)
    {
        int k_2 = int(0);
        float3 matched_0 = _S70;
        float total_0 = 0.0;
        for(;;)
        {
            if(k_2 < int(4))
            {
            }
            else
            {
                break;
            }
            float2 o_0 = float2(float(k_2 & int(1)), float(k_2 >> int(1)));
            float2 q_1 = base_2 + o_0 + 0.5;
            float4 t_7 = tex11_0.Load(int3(int(q_1.x), int(q_1.y), int(0)));
            float2 b_4 = lerp(_S74, _S73, o_0);
            float weight_2 = b_4.x * b_4.y * SsrDepthAgreement_0(t_7.w, z_4, metersPerPixel_0);
            float3 matched_1 = matched_0 + t_7.xyz * weight_2;
            float total_1 = total_0 + weight_2;
            k_2 = k_2 + int(1);
            matched_0 = matched_1;
            total_0 = total_1;
        }
        if(total_0 > 0.00100000004749745)
        {
            c_7.xyz = lerp(matched_0 / total_0, c_7.xyz, _S76);
        }
    }
    return color_1 + c_7.xyz * rest_0;
}

float4 SsrHitColor_0(SsrHit_0 hit_2, float roughness_4, float stretch_2, float jitter_1, SsrSource_0 s_8)
{
    if(hit_2.confidence_0 <= 0.0)
    {
        return float4(0.0, 0.0, 0.0, 0.0);
    }
    float footprint_0 = roughness_4 * s_8.fade_0.y * hit_2.travel_0 * SsrPixelsPerMeter_0(hit_2.z_1, s_8);
    float3 _S77 = float3(0.0, 0.0, 0.0);
    float3 color_3;
    if(stretch_2 > 1.0)
    {
        float _S78 = s_8.viewport_0.y;
        float _S79 = _S78 + 1.0 / s_8.viewport_0.w - 1.0;
        float reach_0 = footprint_0 * stretch_2;
        float _S80 = clamp(log2(max(max(footprint_0, 2.0 * reach_0 / 4.0), 1.0)), 0.0, s_8.target_0.z);
        int t_8 = int(0);
        color_3 = _S77;
        for(;;)
        {
            if(t_8 < int(4))
            {
            }
            else
            {
                break;
            }
            float3 color_4 = color_3 + SsrSourceColor_0(float2(hit_2.px_2.x, clamp(hit_2.px_2.y + ((float(t_8) + jitter_1) / 4.0 * 2.0 - 1.0) * reach_0, _S78, _S79)), _S80, hit_2.z_1, s_8);
            t_8 = t_8 + int(1);
            color_3 = color_4;
        }
        color_3 = color_3 / 4.0;
    }
    else
    {
        color_3 = SsrSourceColor_0(hit_2.px_2, clamp(log2(max(footprint_0, 1.0)), 0.0, s_8.target_0.z), hit_2.z_1, s_8);
    }
    return float4(color_3, hit_2.confidence_0);
}

float3 SsrBlend_0(float3 env_0, float4 ssr_0, SsrSource_0 s_9)
{
    if(s_9.fade_0.z > 0.5)
    {
        return ssr_0.xyz * ssr_0.w;
    }
    return lerp(env_0, ssr_0.xyz, (float3)ssr_0.w);
}

float4 WaterTexel_0(GVSOut_0 i_4, float3 geometric_0, float4 t_9, float2 bump_0, inout float3 excess_0)
{
    float3 _S81 = i_4.normal_0.xyz;
    float3 viewNormal_0;
    if(dot(_S81, _S81) > 9.99999997475242708e-07)
    {
        viewNormal_0 = _S81;
    }
    else
    {
        viewNormal_0 = geometric_0;
    }
    float3 _S82 = i_4.view_0.xyz;
    if(dot(viewNormal_0, _S82) > 0.0)
    {
        viewNormal_0 = - viewNormal_0;
    }
    float3 world_2 = ViewToWorldPosition_0(_S82);
    float3 toEye_0 = normalize(ViewToWorldVector_0(- _S82));
    float3 normal_4 = normalize(ViewToWorldVector_0(viewNormal_0));
    float3 normal_5 = normalize(float3(normal_4.xy * 0.00999999977648258, normal_4.z));
    float3 helper_0;
    if(abs(normal_5.z) < 0.89999997615814209)
    {
        helper_0 = float3(0.0, 0.0, 1.0);
    }
    else
    {
        helper_0 = float3(1.0, 0.0, 0.0);
    }
    float3 tangent_0 = normalize(cross(helper_0, normal_5));
    float2 tilt_0 = bump_0 * SceneWater_0.gWaterParams_0.x;
    float3 bumped_0 = normalize(normal_5 + tangent_0 * tilt_0.x + cross(normal_5, tangent_0) * tilt_0.y);
    float3 ray_6 = reflect(- toEye_0, bumped_0);
    float below_0 = dot(ray_6, normal_5);
    float3 ray_7;
    if(below_0 < 0.0)
    {
        ray_7 = normalize(ray_6 - normal_5 * (2.0 * below_0));
    }
    else
    {
        ray_7 = ray_6;
    }
    float roughness_5 = EnvRoughness_0(SceneWater_0.gWaterParams_0.w);
    float jitter_2 = SsrJitter_0(i_4.pos_0.xy);
    SsrHit_0 hit_3 = SsrMarch_0(SsrOriginBias_0(SsrWorldToView_0(world_2, SceneWater_0.gWaterSsr_0), SsrWorldToViewDirection_0(normal_5, SceneWater_0.gWaterSsr_0)), normalize(SsrWorldToViewDirection_0(ray_7, SceneWater_0.gWaterSsr_0)), roughness_5, jitter_2, SceneWater_0.gWaterSsr_0);
    EnvPick_0 pick_1 = EnvParallaxPick_0(world_2, ray_7, SceneWater_0.gWaterProbe_0.xyz, SceneWater_0.gWaterBoxMin_0, SceneWater_0.gWaterBoxMax_0, SceneWater_0.gWaterFarProbe_0, hit_3.travel_0, hit_3.free_0);
    float3 _S83 = EnvSampleLayer_0(EnvCubeDirection_0(pick_1.dir_3), EnvMipLevel_0(SceneWater_0.gWaterParams_0.w, SceneWater_0.gWaterProbe_0.w), pick_1.farLayer_0).xyz;
    float3 env_1;
    if(SceneWater_0.gWaterLightCount_0.x > int(0))
    {
        EnvLightLobe_0 _S84 = MakeEnvLightLobe_0(ray_7, normal_5, roughness_5, 1.0);
        int k_3 = int(0);
        env_1 = _S83;
        for(;;)
        {
            if(k_3 < int(32))
            {
            }
            else
            {
                break;
            }
            if(k_3 >= SceneWater_0.gWaterLightCount_0.x)
            {
                break;
            }
            float3 env_2 = env_1 + EnvLightReflection_0(_S84, world_2, SceneWater_0.gWaterProbe_0.xyz, SceneWater_0.gWaterLights_0[k_3], SceneWater_0.gWaterLightColors_0[k_3]);
            k_3 = k_3 + int(1);
            env_1 = env_2;
        }
    }
    else
    {
        env_1 = _S83;
    }
    float3 env_3 = SsrBlend_0(env_1, SsrHitColor_0(hit_3, roughness_5, 1.0, jitter_2, SceneWater_0.gWaterSsr_0), SceneWater_0.gWaterSsr_0);
    float grazing_0 = 1.0 - saturate(dot(bumped_0, toEye_0));
    float grazing2_0 = grazing_0 * grazing_0;
    float fresnel_0 = SceneWater_0.gWaterParams_0.z + (1.0 - SceneWater_0.gWaterParams_0.z) * grazing2_0 * grazing2_0 * grazing_0;
    float weight_3;
    if(SceneWater_0.gWaterDebug_0.x > 0.5)
    {
        weight_3 = 1.0;
    }
    else
    {
        weight_3 = t_9.w * lerp(1.0, fresnel_0, SceneWater_0.gWaterParams_0.y);
    }
    excess_0 = max(env_3 - 1.0, (float3)0.0) * weight_3;
    return float4(LinearToSrgb_0(env_3), weight_3);
}

void ApplyWaterTexel_0(GVSOut_0 i_5, float4 r0_0, float4 r1_0, float4 r2_0, inout float4 t1_0, inout float4 t2_0, inout float4 t3_0, inout float3 excess_1)
{
    float3 _S85 = i_5.view_0.xyz;
    float3 geometric_1 = cross(ddx(_S85), ddy(_S85));
    if(SceneWater_0.gWaterProbe_0.w < 0.0)
    {
        return;
    }
    int stage_1 = SceneObject_0.gObjectFlags_0.x >> int(16) & int(3);
    bool _S86;
    if(stage_1 == int(1))
    {
        _S86 = SceneMaterial_0.gStageArg_0[int(1)].w != int(0);
    }
    else
    {
        _S86 = false;
    }
    if(_S86)
    {
        float4 _S87 = WaterTexel_0(i_5, geometric_1, t1_0, BumpOffsetFromConstants_0(int(0), r0_0), excess_1);
        t1_0 = _S87;
    }
    else
    {
        if(stage_1 == int(2))
        {
            _S86 = SceneMaterial_0.gStageArg_0[int(2)].w != int(0);
        }
        else
        {
            _S86 = false;
        }
        if(_S86)
        {
            float4 _S88 = WaterTexel_0(i_5, geometric_1, t2_0, BumpOffsetFromConstants_0(int(1), r1_0), excess_1);
            t2_0 = _S88;
        }
        else
        {
            if(stage_1 == int(3))
            {
                _S86 = SceneMaterial_0.gStageArg_0[int(3)].w != int(0);
            }
            else
            {
                _S86 = false;
            }
            if(_S86)
            {
                float4 _S89 = WaterTexel_0(i_5, geometric_1, t3_0, BumpOffsetFromConstants_0(int(2), r2_0), excess_1);
                t3_0 = _S89;
            }
        }
    }
    return;
}

float4 SelectArg_0(int arg_0, float4 current_0, float4 texel_3, float4 diffuse_2, float4 factor_0)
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
            result_0 = texel_3;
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

float4 Combine_0(int op_0, float4 a1_0, float4 a2_0, float4 current_1, float4 texel_4, float4 factor_1)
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
                            result_1 = lerp(a2_0, a1_0, (float4)texel_4.w);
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

float4 Stage_0(int colorOp_0, int colorArg1_0, int colorArg2_0, int alphaOp_0, int alphaArg1_0, int alphaArg2_0, float4 current_2, float4 texel_5, float4 diffuse_3, float4 factor_2)
{
    return float4(Combine_0(colorOp_0, SelectArg_0(colorArg1_0, current_2, texel_5, diffuse_3, factor_2), SelectArg_0(colorArg2_0, current_2, texel_5, diffuse_3, factor_2), current_2, texel_5, factor_2).xyz, Combine_0(alphaOp_0, SelectArg_0(alphaArg1_0, current_2, texel_5, diffuse_3, factor_2), SelectArg_0(alphaArg2_0, current_2, texel_5, diffuse_3, factor_2), current_2, texel_5, factor_2).w);
}

float4 StageFromConstants_0(int index_3, float4 current_3, float4 texel_6, float4 diffuse_4)
{
    int4 op_1 = SceneMaterial_0.gStageOp_0[index_3];
    int4 arg_1 = SceneMaterial_0.gStageArg_0[index_3];
    bool _S90;
    if(SceneMaterial_0.gStageArg_0[index_3].w == int(2))
    {
        _S90 = texel_6.w < 0.5;
    }
    else
    {
        _S90 = false;
    }
    if(_S90)
    {
        discard;
    }
    return Stage_0(op_1.x, op_1.y, op_1.z, op_1.w, arg_1.x, arg_1.y, current_3, texel_6, diffuse_4, SceneMaterial_0.gTextureFactor_0);
}

float4 StagesFromConstants_0(float4 diffuse_5, float4 t0_0, float4 t1_1, float4 t2_1, float4 t3_1)
{
    float4 current_4;
    if(SceneMaterial_0.gStageOp_0[int(0)].x > int(1))
    {
        float4 current_5 = StageFromConstants_0(int(0), diffuse_5, t0_0, diffuse_5);
        if(SceneMaterial_0.gStageOp_0[int(1)].x > int(1))
        {
            float4 current_6 = StageFromConstants_0(int(1), current_5, t1_1, diffuse_5);
            if(SceneMaterial_0.gStageOp_0[int(2)].x > int(1))
            {
                float4 current_7 = StageFromConstants_0(int(2), current_6, t2_1, diffuse_5);
                if(SceneMaterial_0.gStageOp_0[int(3)].x > int(1))
                {
                    float4 _S91 = StageFromConstants_0(int(3), current_7, t3_1, diffuse_5);
                    current_4 = _S91;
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
    float4 base_3;
    float3 excess_2;
};

GStages_0 ShadeStages_0(GVSOut_0 i_6, float4 litDiffuse_1, bool lit_0)
{
    bool views_0 = (SceneObject_0.gObjectFlags_0.x & int(1)) == int(0);
    float4 white_0 = float4(1.0, 1.0, 1.0, 1.0);
    float4 r0_1 = tex0_0.Sample(tex0Sampler_0, GSelectUv_0(i_6, SceneMaterial_0.gStageArg_0[int(0)].z));
    float4 r1_1 = tex1_0.Sample(tex1Sampler_0, GSelectUv_0(i_6, SceneMaterial_0.gStageArg_0[int(1)].z) + BumpOffsetFromConstants_0(int(0), r0_1));
    float4 r2_1 = tex2_0.Sample(tex2Sampler_0, GSelectUv_0(i_6, SceneMaterial_0.gStageArg_0[int(2)].z) + BumpOffsetFromConstants_0(int(1), r1_1));
    float4 r3_0 = tex3_0.Sample(tex3Sampler_0, GSelectUv_0(i_6, SceneMaterial_0.gStageArg_0[int(3)].z) + BumpOffsetFromConstants_0(int(2), r2_1));
    bool _S92;
    float4 t0_1;
    if(SceneMaterial_0.gStageArg_0[int(0)].w == int(0))
    {
        t0_1 = white_0;
    }
    else
    {
        if(views_0)
        {
            _S92 = SceneMaterial_0.gStageOp_0[int(0)].x != int(22);
        }
        else
        {
            _S92 = false;
        }
        t0_1 = WithoutEnvironment_0(GammaTexel_0(r0_1, _S92), int(0));
    }
    float4 t1_2;
    float4 _S93;
    if(SceneMaterial_0.gStageArg_0[int(1)].w == int(0))
    {
        _S93 = white_0;
    }
    else
    {
        if(views_0)
        {
            _S92 = SceneMaterial_0.gStageOp_0[int(1)].x != int(22);
        }
        else
        {
            _S92 = false;
        }
        _S93 = WithoutEnvironment_0(GammaTexel_0(r1_1, _S92), int(1));
    }
    t1_2 = _S93;
    float4 t2_2;
    if(SceneMaterial_0.gStageArg_0[int(2)].w == int(0))
    {
        _S93 = white_0;
    }
    else
    {
        if(views_0)
        {
            _S92 = SceneMaterial_0.gStageOp_0[int(2)].x != int(22);
        }
        else
        {
            _S92 = false;
        }
        _S93 = WithoutEnvironment_0(GammaTexel_0(r2_1, _S92), int(2));
    }
    t2_2 = _S93;
    float4 t3_2;
    if(SceneMaterial_0.gStageArg_0[int(3)].w == int(0))
    {
        _S93 = white_0;
    }
    else
    {
        if(views_0)
        {
            _S92 = SceneMaterial_0.gStageOp_0[int(3)].x != int(22);
        }
        else
        {
            _S92 = false;
        }
        _S93 = WithoutEnvironment_0(GammaTexel_0(r3_0, _S92), int(3));
    }
    t3_2 = _S93;
    if(SceneMaterial_0.gStageArg_0[int(1)].w != int(0))
    {
        _S92 = (SceneMaterial_0.gMatFlags_0.w & int(256)) != int(0);
    }
    else
    {
        _S92 = false;
    }
    if(_S92)
    {
        t1_2 = DialLight_0(r1_1, t0_1);
    }
    float3 excess_3 = float3(0.0, 0.0, 0.0);
    ApplyWaterTexel_0(i_6, r0_1, r1_1, r2_1, t1_2, t2_2, t3_2, excess_3);
    GStages_0 s_10;
    if(lit_0)
    {
        _S93 = litDiffuse_1;
    }
    else
    {
        _S93 = i_6.diffuse_1;
    }
    float4 _S94 = StagesFromConstants_0(_S93, t0_1, t1_2, t2_2, t3_2);
    s_10.c1_0 = _S94;
    s_10.c0_0 = _S94;
    s_10.base_3 = s_10.c1_0;
    s_10.excess_2 = excess_3;
    if(lit_0)
    {
        float4 _S95 = StagesFromConstants_0(float4(0.0, 0.0, 0.0, litDiffuse_1.w), t0_1, t1_2, t2_2, t3_2);
        s_10.c0_0 = _S95;
        float4 _S96 = StagesFromConstants_0(AmbientDiffuse_0(litDiffuse_1), t0_1, t1_2, t2_2, t3_2);
        s_10.base_3 = _S96;
    }
    if(SceneMaterial_0.gMatFlags_0.z != int(0))
    {
        _S92 = s_10.c1_0.w <= SceneMaterial_0.gAlphaRef_0.x;
    }
    else
    {
        _S92 = false;
    }
    if(_S92)
    {
        discard;
    }
    return s_10;
}

float3 FoliageNormal_0(float3 normal_6)
{
    float len_4 = length(normal_6);
    float3 _S97;
    if(len_4 > 9.99999997475242708e-07)
    {
        _S97 = normal_6 / len_4;
    }
    else
    {
        _S97 = float3(0.0, 0.0, -1.0);
    }
    return _S97;
}

float3 FacingNormal_0(float3 normal_7, float3 viewPos_0)
{
    float3 geometric_2 = normalize(cross(ddx(viewPos_0), ddy(viewPos_0)));
    float3 geometric_3;
    if(dot(geometric_2, viewPos_0) > 0.0)
    {
        geometric_3 = - geometric_2;
    }
    else
    {
        geometric_3 = geometric_2;
    }
    float len_5 = length(normal_7);
    float3 _S98;
    if(len_5 > 9.99999997475242708e-07)
    {
        _S98 = normal_7 / len_5;
    }
    else
    {
        _S98 = float3(0.0, 0.0, -1.0);
    }
    if(dot(_S98, geometric_3) < -0.89999997615814209)
    {
        geometric_3 = - _S98;
    }
    else
    {
        geometric_3 = _S98;
    }
    return geometric_3;
}

float3 GNormal_0(GVSOut_0 i_7)
{
    float3 _S99;
    if(IsFoliage_0())
    {
        _S99 = FoliageNormal_0(i_7.normal_0.xyz);
    }
    else
    {
        _S99 = FacingNormal_0(i_7.normal_0.xyz, i_7.view_0.xyz);
    }
    return _S99;
}

float3 SrgbToLinear_0(float3 c_8)
{
    float3 a_5 = abs(c_8);
    float3 low_1 = a_5 / 12.92000007629394531;
    float3 high_1 = pow((a_5 + 0.05499999970197678) / 1.0549999475479126, (float3)2.40000009536743164);
    float3 _S100 = float3(sign(c_8));
    float _S101;
    if(a_5.x <= 0.04044999927282333)
    {
        _S101 = low_1.x;
    }
    else
    {
        _S101 = high_1.x;
    }
    float _S102;
    if(a_5.y <= 0.04044999927282333)
    {
        _S102 = low_1.y;
    }
    else
    {
        _S102 = high_1.y;
    }
    float _S103;
    if(a_5.z <= 0.04044999927282333)
    {
        _S103 = low_1.z;
    }
    else
    {
        _S103 = high_1.z;
    }
    return _S100 * float3(_S101, _S102, _S103);
}

float2 EncodeOctahedron_0(float3 n_0)
{
    float3 _S104 = n_0 / (abs(n_0.x) + abs(n_0.y) + abs(n_0.z));
    float2 _S105 = _S104.xy;
    float2 e_0;
    if(_S104.z < 0.0)
    {
        float2 _S106 = 1.0 - abs(_S104.yx);
        float _S107;
        if(_S104.x >= 0.0)
        {
            _S107 = 1.0;
        }
        else
        {
            _S107 = -1.0;
        }
        float _S108;
        if(_S104.y >= 0.0)
        {
            _S108 = 1.0;
        }
        else
        {
            _S108 = -1.0;
        }
        e_0 = _S106 * float2(_S107, _S108);
    }
    else
    {
        e_0 = _S105;
    }
    return e_0 * 0.5 + 0.5;
}

float ViewFog_0(GVSOut_0 i_8)
{
    float fog_0;
    if(i_8.view_0.w != 0.0)
    {
        fog_0 = saturate((SceneEnvironment_0.gFogRange_0.y - abs(i_8.view_0.z)) / (SceneEnvironment_0.gFogRange_0.y - SceneEnvironment_0.gFogRange_0.x));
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
    float4 normal_8 : SV_Target1;
    float4 fog_1 : SV_Target2;
    float4 light_2 : SV_Target3;
};

GOut_0 GResult_0(GVSOut_0 i_9, GStages_0 s_11, float3 normal_9, bool lit_1, bool specular_1)
{
    GOut_0 o_1;
    float3 albedo_1;
    if(lit_1)
    {
        albedo_1 = max(SrgbToLinear_0(saturate(s_11.c1_0.xyz)) - SrgbToLinear_0(saturate(s_11.c0_0.xyz)), (float3)0.0);
    }
    else
    {
        albedo_1 = float3(0.0, 0.0, 0.0);
    }
    float power_2 = clamp(log2(max(SceneMaterial_0.gMatParams_0.x, 1.0)) / 8.0, 0.0, 1.0);
    bool wet_0 = IsWet_0();
    bool _S109;
    if(lit_1)
    {
        _S109 = specular_1;
    }
    else
    {
        _S109 = false;
    }
    float strength_0;
    if(_S109)
    {
        strength_0 = saturate(SceneMaterial_0.gMatSpecular_0.x);
    }
    else
    {
        strength_0 = 0.0;
    }
    float power_3 = -1.0 - power_2;
    if(wet_0)
    {
        strength_0 = saturate(SceneMaterial_0.gTextureFactor_0.w);
    }
    o_1.albedo_0 = float4(albedo_1, strength_0);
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
    float2 _S110 = EncodeOctahedron_0(normal_9);
    if(lit_1)
    {
        int _S111 = kind_0 + (set_0 << int(2));
        if(wet_0)
        {
            kind_0 = int(1024);
        }
        else
        {
            kind_0 = int(0);
        }
        strength_0 = float(_S111 + kind_0);
    }
    else
    {
        strength_0 = 0.0;
    }
    o_1.normal_8 = float4(_S110, power_3, strength_0);
    o_1.fog_1 = float4(SceneEnvironment_0.gFogColor_0.xyz, ViewFog_0(i_9));
    float4 _S112 = float4(SrgbToLinear_0(saturate(s_11.base_3.xyz)), 1.0);
    o_1.light_2 = _S112;
    o_1.light_2.xyz = _S112.xyz + s_11.excess_2;
    return o_1;
}

GOut_0 PSGBuffer(GVSOut_0 i_10)
{
    bool lit_2 = (SceneObject_0.gObjectFlags_0.x & int(2)) != int(0);
    GStages_0 _S113 = ShadeStages_0(i_10, GLitDiffuse_0(i_10), lit_2);
    return GResult_0(i_10, _S113, GNormal_0(i_10), lit_2, (SceneObject_0.gObjectFlags_0.x & int(4)) != int(0));
}

