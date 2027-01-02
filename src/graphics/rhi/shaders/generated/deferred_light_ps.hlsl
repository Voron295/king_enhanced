// Сгенерировано tools/shaders/build_shaders.py из DeferredLight.slang (PSLight), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

Texture2D<float4 > tex1_0 : register(t1);

SamplerState tex1Sampler_0 : register(s1);

Texture2D<float4 > tex2_0 : register(t2);

SamplerState tex2Sampler_0 : register(s2);

Texture2D<float4 > tex0_0 : register(t0);

SamplerState tex0Sampler_0 : register(s0);

struct SLANG_ParameterGroup_DeferredLighting_0
{
    float4 gProjection_0;
    float4 gDepthParams_0;
    float4 gViewport_0;
    float4 gTargetSize_0;
    float4 gTonemap_0;
    int4 gLightCount_0;
    float4 gClusters_0;
    int4  gDirectional_0[int(2)];
    float4 gWet_0;
};

cbuffer DeferredLighting_0 : register(b0)
{
    SLANG_ParameterGroup_DeferredLighting_0 DeferredLighting_0;
}
Texture2D<float > tex3_0 : register(t3);

SamplerState tex3Sampler_0 : register(s3);

Texture2D<uint > tex5_0 : register(t5);

Texture2D<uint > tex6_0 : register(t6);

Texture2D<float4 > tex4_0 : register(t4);

Texture2D<uint > tex7_0 : register(t7);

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

float3 DecodeUpOctahedron_0(float2 e_0)
{
    float _S1 = e_0.x;
    float _S2 = e_0.y;
    float _S3 = 1.0 - abs(_S1) - abs(_S2);
    float3 n_0 = float3(_S1, _S2, _S3);
    if(_S3 < 0.0)
    {
        float2 _S4 = 1.0 - abs(n_0.yx);
        float _S5;
        if(n_0.x >= 0.0)
        {
            _S5 = 1.0;
        }
        else
        {
            _S5 = -1.0;
        }
        float _S6;
        if(n_0.y >= 0.0)
        {
            _S6 = 1.0;
        }
        else
        {
            _S6 = -1.0;
        }
        n_0.xy = _S4 * float2(_S5, _S6);
    }
    return normalize(n_0.xzy);
}

float3 DecodeOctahedron_0(float2 e_1)
{
    float2 _S7 = e_1 * 2.0 - 1.0;
    float _S8 = _S7.x;
    float _S9 = _S7.y;
    float _S10 = 1.0 - abs(_S8) - abs(_S9);
    float3 n_1 = float3(_S8, _S9, _S10);
    if(_S10 < 0.0)
    {
        float2 _S11 = 1.0 - abs(n_1.yx);
        float _S12;
        if(n_1.x >= 0.0)
        {
            _S12 = 1.0;
        }
        else
        {
            _S12 = -1.0;
        }
        float _S13;
        if(n_1.y >= 0.0)
        {
            _S13 = 1.0;
        }
        else
        {
            _S13 = -1.0;
        }
        n_1.xy = _S11 * float2(_S12, _S13);
    }
    return normalize(n_1);
}

float3 GBufferNormal_0(float4 g1_0)
{
    float3 _S14;
    if(g1_0.z >= 1.5)
    {
        _S14 = DecodeUpOctahedron_0(g1_0.xy);
    }
    else
    {
        _S14 = DecodeOctahedron_0(g1_0.xy);
    }
    return _S14;
}

float GBufferPowerCode_0(float stored_0)
{
    if(stored_0 >= 1.5)
    {
        return stored_0 - 2.0;
    }
    float _S15;
    if(stored_0 < 0.0)
    {
        _S15 = -1.0 - stored_0;
    }
    else
    {
        _S15 = stored_0;
    }
    return _S15;
}

float3 ViewPosition_0(float2 uv_0, float depth_0)
{
    float z_0 = DeferredLighting_0.gDepthParams_0.y / (depth_0 - DeferredLighting_0.gDepthParams_0.x);
    float2 _S16 = (uv_0 * DeferredLighting_0.gTargetSize_0.xy - DeferredLighting_0.gViewport_0.xy) * DeferredLighting_0.gViewport_0.zw * 2.0 - 1.0;
    float2 ndc_0 = _S16;
    ndc_0[int(1)] = - _S16.y;
    return float3((ndc_0.x - DeferredLighting_0.gProjection_0.z) * z_0 / DeferredLighting_0.gProjection_0.x, (ndc_0.y - DeferredLighting_0.gProjection_0.w) * z_0 / DeferredLighting_0.gProjection_0.y, z_0);
}

int2 ClusterCell_0(float2 local_0, float z_1, float4 clusters_0)
{
    return int2(clamp(int(local_0.y * 9.0), int(0), int(8)) * int(16) + clamp(int(local_0.x * 16.0), int(0), int(15)), clamp(int(floor(log(max(z_1, 9.99999997475242708e-07) / clusters_0.y) * clusters_0.x)), int(0), int(23)));
}

struct DeferredLight_0
{
    float4 position_0;
    float4 color_0;
    float4 direction_0;
    float4 attenuation_0;
    float4 spot_0;
    float4 up_0;
    float4 beam_0;
    float4 shadow_0;
};

DeferredLight_0 FetchLight_0(int k_0)
{
    DeferredLight_0 light_0;
    light_0.position_0 = tex4_0.Load(int3(int(0), k_0, int(0)));
    light_0.color_0 = tex4_0.Load(int3(int(1), k_0, int(0)));
    light_0.direction_0 = tex4_0.Load(int3(int(2), k_0, int(0)));
    light_0.attenuation_0 = tex4_0.Load(int3(int(3), k_0, int(0)));
    light_0.spot_0 = tex4_0.Load(int3(int(4), k_0, int(0)));
    light_0.up_0 = tex4_0.Load(int3(int(5), k_0, int(0)));
    light_0.beam_0 = tex4_0.Load(int3(int(6), k_0, int(0)));
    light_0.shadow_0 = tex4_0.Load(int3(int(7), k_0, int(0)));
    return light_0;
}

bool InLightSet_0(int set_0, int k_1)
{
    return (tex7_0.Load(int3(k_1 >> int(5), set_0, int(0))) >> uint(k_1 & int(31)) & 1U) != 0U;
}

float CascadeMeasure_0(int cascade_0, float3 pos_0)
{
    float _S17;
    if(DeferredShadows_0.gCascadeParams_0.w > 0.5)
    {
        _S17 = length(pos_0 - DeferredShadows_0.gCascadeCenter_0[cascade_0].xyz);
    }
    else
    {
        _S17 = pos_0.z;
    }
    return _S17;
}

float CascadeKernelScale_0(int cascade_1)
{
    bool _S18;
    if(DeferredShadows_0.gShadowFilter_0.z < 0.5)
    {
        _S18 = true;
    }
    else
    {
        _S18 = DeferredShadows_0.gCascadeTexel_0[cascade_1] <= 0.0;
    }
    if(_S18)
    {
        return 1.0;
    }
    return min(1.0, DeferredShadows_0.gCascadeTexel_0[int(0)] / DeferredShadows_0.gCascadeTexel_0[cascade_1]);
}

int ScaledPcfMode_0(int mode_0, float scale_0)
{
    int _S19 = mode_0 - int(3);
    return int(3) + clamp(int(floor((float(int(3) + int(2) * _S19) * scale_0 - 1.0) * 0.5 + 0.5)), int(1), _S19 + int(1)) - int(1);
}

float FilterReach_0(int mode_1, float radius_0)
{
    if(mode_1 == int(1))
    {
        return radius_0 * 0.5;
    }
    bool _S20;
    if(mode_1 == int(2))
    {
        _S20 = true;
    }
    else
    {
        _S20 = mode_1 == int(6);
    }
    if(_S20)
    {
        return radius_0;
    }
    if(mode_1 >= int(3))
    {
        _S20 = mode_1 <= int(5);
    }
    else
    {
        _S20 = false;
    }
    if(_S20)
    {
        return float(mode_1 - int(3)) + 1.5;
    }
    return 0.0;
}

float NormalBiasScale_0(float reach_0)
{
    float _S21;
    if(DeferredShadows_0.gShadowFilter_0.y > 0.5)
    {
        _S21 = max(1.0, reach_0);
    }
    else
    {
        _S21 = 1.0;
    }
    return _S21;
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
    float depth_1;
};

struct ShadowLookup_0
{
    ShadowTaps_0 taps_0;
    float2 uv_1;
    float texel_0;
    int mode_2;
    float radius_1;
    float lit_0;
};

bool CascadeLookup_0(int cascade_3, float3 pos_1, float3 normal_0, float offset_0, out ShadowLookup_0 lookup_0)
{
    int mode_3 = int(DeferredShadows_0.gCascadePcf_0.x + 0.5);
    float scale_1 = CascadeKernelScale_0(cascade_3);
    bool _S22;
    if(mode_3 >= int(3))
    {
        _S22 = mode_3 <= int(5);
    }
    else
    {
        _S22 = false;
    }
    int mode_4;
    float scale_2;
    if(_S22)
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
    float3 s_0 = CascadeCoord_0(cascade_3, pos_1 + normal_0 * (offset_0 * NormalBiasScale_0(reach_1) * DeferredShadows_0.gCascadeTexel_0[cascade_3]));
    float texel_1 = DeferredShadows_0.gCascadeParams_0.z;
    float margin_0 = (reach_1 + 1.0) * texel_1;
    float edge_0 = texel_1 * 0.5;
    float _S23 = 1.0 - edge_0;
    float _S24 = float(cascade_3);
    float _S25 = s_0.z;
    lookup_0.taps_0.bounds_0 = float4(edge_0, edge_0, _S23, _S23);
    lookup_0.taps_0.layer_0 = _S24;
    lookup_0.taps_0.depth_1 = _S25;
    lookup_0.uv_1 = s_0.xy;
    lookup_0.texel_0 = texel_1 * scale_2;
    lookup_0.mode_2 = mode_4;
    lookup_0.radius_1 = DeferredShadows_0.gCascadePcf_0.y;
    if(_S25 >= 1.0)
    {
        scale_2 = 1.0;
    }
    else
    {
        scale_2 = -1.0;
    }
    lookup_0.lit_0 = scale_2;
    float _S26 = s_0.x;
    if(_S26 < margin_0)
    {
        _S22 = true;
    }
    else
    {
        _S22 = s_0.y < margin_0;
    }
    if(_S22)
    {
        _S22 = true;
    }
    else
    {
        _S22 = _S26 > 1.0 - margin_0;
    }
    if(_S22)
    {
        _S22 = true;
    }
    else
    {
        _S22 = s_0.y > 1.0 - margin_0;
    }
    return !_S22;
}

bool CascadeLookups_0(DeferredLight_0 light_1, float3 pos_2, float3 normal_1, out ShadowLookup_0 first_0, out ShadowLookup_0 second_0, out float blend_0)
{
    int _S27 = int(DeferredShadows_0.gCascadeParams_0.x + 0.5);
    blend_0 = 0.0;
    int c_0 = int(0);
    float _S28 = light_1.shadow_0.z;
    for(;;)
    {
        if(c_0 < int(4))
        {
        }
        else
        {
            break;
        }
        if(c_0 >= _S27)
        {
            break;
        }
        float split_0 = DeferredShadows_0.gCascadeSplit_0[c_0];
        float measure_0 = CascadeMeasure_0(c_0, pos_2);
        bool _S29;
        if(measure_0 > DeferredShadows_0.gCascadeSplit_0[c_0])
        {
            _S29 = true;
        }
        else
        {
            bool _S30 = CascadeLookup_0(c_0, pos_2, normal_1, _S28, first_0);
            _S29 = !_S30;
        }
        if(_S29)
        {
            c_0 = c_0 + int(1);
            continue;
        }
        second_0 = first_0;
        float start_0;
        if(c_0 > int(0))
        {
            start_0 = DeferredShadows_0.gCascadeSplit_0[c_0 - int(1)];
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
            if(c_0 + int(1) >= _S27)
            {
                second_0.lit_0 = 1.0;
            }
            else
            {
                bool _S31 = CascadeLookup_0(c_0 + int(1), pos_2, normal_1, _S28, second_0);
                if(!_S31)
                {
                    blend_0 = 0.0;
                }
            }
        }
        return true;
    }
    return false;
}

float ShadowTaps_Tap_0(ShadowTaps_0 this_0, float2 uv_2)
{
    float2 c_1 = clamp(uv_2, this_0.bounds_0.xy, this_0.bounds_0.zw);
    if(this_0.layer_0 < 0.0)
    {
        return tex8_0.SampleCmpLevelZero(tex8Sampler_0, c_1, this_0.depth_1);
    }
    return tex9_0.SampleCmpLevelZero(tex9Sampler_0, float3(c_1, this_0.layer_0), this_0.depth_1);
}

void PcfAxis_0(int size_0, float s_1, out float4 w_0, out float4 o_0)
{
    if(size_0 == int(3))
    {
        float _S32 = 2.0 * s_1;
        float _S33 = 3.0 - _S32;
        float _S34 = 1.0 + _S32;
        w_0 = float4(_S33, _S34, 0.0, 0.0);
        o_0 = float4((2.0 - s_1) / _S33 - 1.0, s_1 / _S34 + 1.0, 0.0, 0.0);
    }
    else
    {
        if(size_0 == int(5))
        {
            float _S35 = 3.0 * s_1;
            float _S36 = 4.0 - _S35;
            float _S37 = 1.0 + _S35;
            w_0 = float4(_S36, 7.0, _S37, 0.0);
            o_0 = float4((3.0 - 2.0 * s_1) / _S36 - 2.0, (3.0 + s_1) / 7.0, s_1 / _S37 + 2.0, 0.0);
        }
        else
        {
            float _S38 = 5.0 * s_1;
            float _S39 = _S38 - 6.0;
            float _S40 = 11.0 * s_1;
            float _S41 = _S40 - 28.0;
            float _S42 = - (_S40 + 17.0);
            float _S43 = - (_S38 + 1.0);
            w_0 = float4(_S39, _S41, _S42, _S43);
            float _S44 = 4.0 * s_1;
            o_0 = float4((_S44 - 5.0) / _S39 - 3.0, (_S44 - 16.0) / _S41 - 1.0, - (7.0 * s_1 + 5.0) / _S42 + 1.0, - s_1 / _S43 + 3.0);
        }
    }
    return;
}

float FilterPcf_0(ShadowTaps_0 taps_1, float2 uv_3, float texel_2, int size_1)
{
    float2 _S45 = uv_3 / texel_2 + 0.5;
    float2 base_0 = floor(_S45);
    float2 s_2 = _S45 - base_0;
    float2 _S46 = (base_0 - 0.5) * texel_2;
    float4 wu_0;
    float4 ou_0;
    PcfAxis_0(size_1, s_2.x, wu_0, ou_0);
    float4 wv_0;
    float4 ov_0;
    PcfAxis_0(size_1, s_2.y, wv_0, ov_0);
    int _S47 = size_1 / int(2) + int(1);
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
        if(y_0 >= _S47)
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
            if(x_0 >= _S47)
            {
                break;
            }
            float sum_1 = sum_0 + wu_0[x_0] * wv_0[y_0] * ShadowTaps_Tap_0(taps_1, _S46 + float2(ou_0[x_0], ov_0[y_0]) * texel_2);
            x_0 = x_0 + int(1);
            sum_0 = sum_1;
        }
        y_0 = y_0 + int(1);
    }
    return sum_0 / (dot(wu_0, one_0) * dot(wv_0, one_0));
}

float InterleavedGradientNoise_0(float2 pixel_0)
{
    return frac(52.98291778564453125 * frac(dot(floor(pixel_0), float2(0.06711056083440781, 0.00583714991807938))));
}

float FilterDisk_0(ShadowTaps_0 taps_2, float2 uv_4, float radius_2, int count_0, float2 pixel_1)
{
    float _S48 = 6.28318548202514648 * InterleavedGradientNoise_0(pixel_1);
    int i_0 = int(0);
    float sum_2 = 0.0;
    float _S49 = float(count_0);
    for(;;)
    {
        if(i_0 < int(32))
        {
        }
        else
        {
            break;
        }
        if(i_0 >= count_0)
        {
            break;
        }
        float angle_0 = float(i_0) * 2.3999631404876709 + _S48;
        float sum_3 = sum_2 + ShadowTaps_Tap_0(taps_2, uv_4 + float2(cos(angle_0), sin(angle_0)) * (sqrt((float(i_0) + 0.5) / _S49) * radius_2));
        i_0 = i_0 + int(1);
        sum_2 = sum_3;
    }
    return sum_2 / _S49;
}

float FilterShadow_0(ShadowTaps_0 taps_3, float2 uv_5, float texel_3, int mode_5, float radius_3, float2 pixel_2)
{
    if(mode_5 == int(1))
    {
        float h_0 = radius_3 * texel_3 * 0.5;
        float _S50 = - h_0;
        return (ShadowTaps_Tap_0(taps_3, uv_5 + float2(_S50, _S50)) + ShadowTaps_Tap_0(taps_3, uv_5 + float2(h_0, _S50)) + ShadowTaps_Tap_0(taps_3, uv_5 + float2(_S50, h_0)) + ShadowTaps_Tap_0(taps_3, uv_5 + float2(h_0, h_0))) * 0.25;
    }
    if(mode_5 == int(2))
    {
        int y_1 = int(-1);
        float lit_1 = 0.0;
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
                float lit_2 = lit_1 + ShadowTaps_Tap_0(taps_3, uv_5 + float2(float(x_1), float(y_1)) * (radius_3 * texel_3));
                x_1 = x_1 + int(1);
                lit_1 = lit_2;
            }
            y_1 = y_1 + int(1);
        }
        return lit_1 * 0.1111111119389534;
    }
    bool _S51;
    if(mode_5 >= int(3))
    {
        _S51 = mode_5 <= int(5);
    }
    else
    {
        _S51 = false;
    }
    if(_S51)
    {
        return FilterPcf_0(taps_3, uv_5, texel_3, int(3) + int(2) * (mode_5 - int(3)));
    }
    if(mode_5 == int(6))
    {
        return FilterDisk_0(taps_3, uv_5, radius_3 * texel_3, clamp(int(DeferredShadows_0.gShadowFilter_0.x + 0.5), int(1), int(32)), pixel_2);
    }
    return ShadowTaps_Tap_0(taps_3, uv_5);
}

float LookupLit_0(ShadowLookup_0 lookup_1, float2 pixel_3)
{
    if(lookup_1.lit_0 >= 0.0)
    {
        return lookup_1.lit_0;
    }
    return FilterShadow_0(lookup_1.taps_0, lookup_1.uv_1, lookup_1.texel_0, lookup_1.mode_2, lookup_1.radius_1, pixel_3);
}

float ShadowVisibility_0(DeferredLight_0 light_2, float3 pos_3, float3 normal_2, float2 pixel_4)
{
    int view_0 = int(light_2.shadow_0.x + 0.5) - int(1);
    float _S52 = light_2.shadow_0.y;
    if(_S52 <= 0.0)
    {
        return 1.0;
    }
    ShadowLookup_0 first_1;
    ShadowLookup_0 second_1;
    float blend_1 = 0.0;
    if(view_0 == int(16))
    {
        bool _S53 = CascadeLookups_0(light_2, pos_3, normal_2, first_1, second_1, blend_1);
        if(!_S53)
        {
            return 1.0;
        }
    }
    else
    {
        bool _S54;
        if(view_0 < int(0))
        {
            _S54 = true;
        }
        else
        {
            _S54 = view_0 >= int(16);
        }
        if(_S54)
        {
            return 1.0;
        }
        int mode_6 = int(DeferredShadows_0.gShadowParams_0.y + 0.5);
        float3 p_1 = pos_3 + normal_2 * (light_2.shadow_0.z * NormalBiasScale_0(FilterReach_0(mode_6, DeferredShadows_0.gShadowParams_0.z)) * length(light_2.position_0.xyz - pos_3));
        int row_1 = view_0 * int(4);
        float4 c_2 = p_1.x * DeferredShadows_0.gShadowMatrix_0[row_1] + p_1.y * DeferredShadows_0.gShadowMatrix_0[row_1 + int(1)] + p_1.z * DeferredShadows_0.gShadowMatrix_0[row_1 + int(2)] + DeferredShadows_0.gShadowMatrix_0[row_1 + int(3)];
        float _S55 = c_2.w;
        if(_S55 <= 0.0)
        {
            return 1.0;
        }
        float3 s_3 = c_2.xyz / _S55;
        float4 rect_0 = DeferredShadows_0.gShadowRect_0[view_0];
        float _S56 = s_3.z;
        if(_S56 >= 1.0)
        {
            _S54 = true;
        }
        else
        {
            _S54 = s_3.x < rect_0.x;
        }
        if(_S54)
        {
            _S54 = true;
        }
        else
        {
            _S54 = s_3.y < rect_0.y;
        }
        if(_S54)
        {
            _S54 = true;
        }
        else
        {
            _S54 = s_3.x > rect_0.z;
        }
        if(_S54)
        {
            _S54 = true;
        }
        else
        {
            _S54 = s_3.y > rect_0.w;
        }
        if(_S54)
        {
            return 1.0;
        }
        float texel_4 = DeferredShadows_0.gShadowParams_0.x;
        float edge_1 = texel_4 * 0.5;
        first_1.taps_0.bounds_0 = float4(rect_0.xy + edge_1, rect_0.zw - edge_1);
        first_1.taps_0.layer_0 = -1.0;
        first_1.taps_0.depth_1 = _S56;
        first_1.uv_1 = s_3.xy;
        first_1.texel_0 = texel_4;
        first_1.mode_2 = mode_6;
        first_1.radius_1 = DeferredShadows_0.gShadowParams_0.z;
        first_1.lit_0 = -1.0;
        second_1 = first_1;
    }
    float lit_3 = LookupLit_0(first_1, pixel_4);
    float lit_4;
    if(blend_1 > 0.0)
    {
        lit_4 = lerp(lit_3, LookupLit_0(second_1, pixel_4), blend_1);
    }
    else
    {
        lit_4 = lit_3;
    }
    return lerp(1.0, lit_4, _S52);
}

float3 CascadeDebugTint_0(DeferredLight_0 light_3, float3 pos_4)
{
    bool _S57;
    if(DeferredShadows_0.gCascadePcf_0.z < 0.5)
    {
        _S57 = true;
    }
    else
    {
        _S57 = int(light_3.shadow_0.x + 0.5) - int(1) != int(16);
    }
    if(_S57)
    {
        return float3(1.0, 1.0, 1.0);
    }
    float3  _S58[int(4)] = { float3(1.0, 0.34999999403953552, 0.34999999403953552), float3(0.34999999403953552, 1.0, 0.34999999403953552), float3(0.34999999403953552, 0.5, 1.0), float3(1.0, 1.0, 0.30000001192092896) };
    int _S59 = int(DeferredShadows_0.gCascadeParams_0.x + 0.5);
    int c_3 = int(0);
    float3 _S60 = float3(1.0, 1.0, 1.0);
    for(;;)
    {
        if(c_3 < int(4))
        {
        }
        else
        {
            break;
        }
        if(c_3 >= _S59)
        {
            break;
        }
        if(CascadeMeasure_0(c_3, pos_4) <= DeferredShadows_0.gCascadeSplit_0[c_3])
        {
            return _S58[c_3];
        }
        c_3 = c_3 + int(1);
    }
    return _S60;
}

void AccumulateLight_0(DeferredLight_0 light_4, float3 pos_5, float3 normal_3, float3 toEye_0, float power_0, float visibility_0, float surfaceWrap_0, inout float3 diffuse_0, inout float3 specular_0)
{
    int type_0 = int(light_4.color_0.w);
    float3 color_1 = light_4.color_0.xyz;
    float wrap_0;
    float strength_0;
    float3 toLight_0;
    float3 color_2;
    if(type_0 == int(3))
    {
        toLight_0 = - light_4.direction_0.xyz;
        wrap_0 = surfaceWrap_0;
        strength_0 = 1.0;
        color_2 = color_1;
    }
    else
    {
        float3 delta_0 = light_4.position_0.xyz - pos_5;
        float dist_0 = max(length(delta_0), 9.99999997475242708e-07);
        float _S61 = light_4.position_0.w;
        if(dist_0 >= _S61)
        {
            return;
        }
        float3 toLight_1 = delta_0 / dist_0;
        float ratio_0 = dist_0 / _S61;
        float window_0 = saturate(1.0 - ratio_0 * ratio_0 * ratio_0 * ratio_0);
        float strength_1 = window_0 * window_0 / max(light_4.attenuation_0.x + light_4.attenuation_0.y * dist_0 + light_4.attenuation_0.z * dist_0 * dist_0, 9.99999997475242708e-07);
        if(type_0 == int(2))
        {
            float rho_0 = dot(- toLight_1, light_4.direction_0.xyz);
            float _S62 = light_4.spot_0.y;
            if(rho_0 <= _S62)
            {
                return;
            }
            float _S63 = light_4.spot_0.x;
            if(rho_0 < _S63)
            {
                strength_0 = strength_1 * pow(max((rho_0 - _S62) / max(_S63 - _S62, 9.99999997475242708e-07), 0.0), light_4.direction_0.w);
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
                float start_1 = light_4.attenuation_0.w;
                float3 _S64 = - delta_0;
                float3 _S65 = light_4.direction_0.xyz;
                float along_0 = dot(_S64, _S65);
                if(along_0 <= start_1)
                {
                    return;
                }
                float _S66 = max(surfaceWrap_0, light_4.direction_0.w);
                float3 _S67 = light_4.up_0.xyz;
                float3 right_0 = cross(_S65, _S67) * light_4.up_0.w;
                float fade_0 = sqrt(start_1 * 0.5);
                if(fade_0 > 0.0)
                {
                    wrap_0 = smoothstep(start_1, start_1 + fade_0, along_0);
                }
                else
                {
                    wrap_0 = 1.0;
                }
                float height_0 = dot(_S64, _S67) * light_4.beam_0.w - along_0 * light_4.beam_0.z;
                float _S68 = light_4.spot_0.x;
                if(height_0 >= _S68)
                {
                    return;
                }
                float cut_0 = smoothstep(0.0, light_4.spot_0.y, _S68 - height_0);
                float2 spot_1 = float2(dot(_S64, right_0), dot(delta_0, _S67)) / along_0 * light_4.beam_0.x;
                if(dot(spot_1, spot_1) >= 1.0)
                {
                    return;
                }
                float _S69 = light_4.beam_0.y;
                if(_S69 >= 0.0)
                {
                    float3 color_3 = color_1 * tex15_0.SampleLevel(tex15Sampler_0, float2((spot_1.x * 0.5 + 0.5 + _S69) / 2.0, spot_1.y * 0.5 + 0.5), 0.0).xyz;
                    strength_0 = 0.89999997615814209;
                    toLight_0 = color_3;
                }
                else
                {
                    strength_0 = 0.5;
                    toLight_0 = color_1;
                }
                float3 color_4 = toLight_0 * (1.0 - smoothstep(strength_0, 1.0, length(spot_1)));
                float strength_2 = strength_1 * (wrap_0 * cut_0);
                wrap_0 = _S66;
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
        float3 _S70 = toLight_0;
        toLight_0 = toLight_1;
        color_2 = _S70;
    }
    float strength_3 = strength_0 * visibility_0;
    float facing_0 = dot(normal_3, toLight_0);
    float lambert_0 = (facing_0 + wrap_0) / (1.0 + wrap_0);
    if(lambert_0 <= 0.0)
    {
        return;
    }
    diffuse_0 = diffuse_0 + color_2 * lambert_0 * strength_3;
    if(facing_0 <= 0.0)
    {
        return;
    }
    specular_0 = specular_0 + color_2 * pow(max(dot(normal_3, normalize(toLight_0 + toEye_0)), 0.0), power_0) * strength_3;
    return;
}

float3 SrgbToLinear_0(float3 c_4)
{
    float3 a_0 = abs(c_4);
    float3 low_0 = a_0 / 12.92000007629394531;
    float3 high_0 = pow((a_0 + 0.05499999970197678) / 1.0549999475479126, (float3)2.40000009536743164);
    float3 _S71 = float3(sign(c_4));
    float _S72;
    if(a_0.x <= 0.04044999927282333)
    {
        _S72 = low_0.x;
    }
    else
    {
        _S72 = high_0.x;
    }
    float _S73;
    if(a_0.y <= 0.04044999927282333)
    {
        _S73 = low_0.y;
    }
    else
    {
        _S73 = high_0.y;
    }
    float _S74;
    if(a_0.z <= 0.04044999927282333)
    {
        _S74 = low_0.z;
    }
    else
    {
        _S74 = high_0.z;
    }
    return _S71 * float3(_S72, _S73, _S74);
}

struct VSOut_0
{
    float4 pos_6 : SV_Position;
    float2 uv_6 : TEXCOORD0;
};

float4 PSLight(VSOut_0 i_1) : SV_TARGET
{
    float4 g1_1 = tex1_0.Sample(tex1Sampler_0, i_1.uv_6);
    int encoded_0 = int(g1_1.w + 0.5);
    int kind_0 = encoded_0 & int(3);
    int _S75 = encoded_0 >> int(2) & int(255);
    if(kind_0 == int(2))
    {
        return float4(0.0, 0.0, 0.0, 1.0);
    }
    float4 g2_0 = tex2_0.Sample(tex2Sampler_0, i_1.uv_6);
    float fog_0 = g2_0.w;
    float3 _S76 = float3(0.0, 0.0, 0.0);
    float3 lit_5;
    if((kind_0 & int(1)) != int(0))
    {
        float _S77;
        if(kind_0 == int(3))
        {
            _S77 = 0.5;
        }
        else
        {
            _S77 = 0.0;
        }
        float4 g0_0 = tex0_0.Sample(tex0Sampler_0, i_1.uv_6);
        float3 _S78 = GBufferNormal_0(g1_1);
        float _S79 = GBufferPowerCode_0(g1_1.z);
        float _S80 = (exp2((_S79 * 8.0)));
        float power_1;
        if((encoded_0 & int(1024)) != int(0))
        {
            g0_0[int(3)] = g0_0.w * DeferredLighting_0.gWet_0.x * lerp(1.0, DeferredLighting_0.gWet_0.w, saturate(_S79) * DeferredLighting_0.gWet_0.z);
            power_1 = DeferredLighting_0.gWet_0.y;
        }
        else
        {
            power_1 = _S80;
        }
        float3 pos_7 = ViewPosition_0(i_1.uv_6, tex3_0.Sample(tex3Sampler_0, i_1.uv_6));
        float3 _S81 = normalize(- pos_7);
        float3 diffuse_1 = _S76;
        float3 specular_1 = _S76;
        int2 cluster_0 = ClusterCell_0((i_1.uv_6 * DeferredLighting_0.gTargetSize_0.xy - DeferredLighting_0.gViewport_0.xy) * DeferredLighting_0.gViewport_0.zw, pos_7.z, DeferredLighting_0.gClusters_0);
        uint header_0 = tex5_0.Load(int3(cluster_0.x, cluster_0.y, int(0)));
        int _S82 = int(header_0 >> 12U);
        int directional_0 = min(DeferredLighting_0.gLightCount_0.x, int(8));
        int _S83 = directional_0 + int(header_0 & 4095U);
        int n_2 = int(0);
        for(;;)
        {
            if(n_2 < _S83)
            {
            }
            else
            {
                break;
            }
            int k_2;
            if(n_2 < directional_0)
            {
                k_2 = DeferredLighting_0.gDirectional_0[n_2 >> int(2)][n_2 & int(3)];
            }
            else
            {
                int index_0 = _S82 + n_2 - directional_0;
                k_2 = int(tex6_0.Load(int3(index_0 & int(511), index_0 >> int(9), int(0))));
            }
            DeferredLight_0 light_5 = FetchLight_0(k_2);
            bool _S84;
            if(light_5.spot_0.z != 0.0)
            {
                _S84 = !InLightSet_0(_S75, k_2);
            }
            else
            {
                _S84 = false;
            }
            if(_S84)
            {
                n_2 = n_2 + int(1);
                continue;
            }
            float visibility_1;
            if(light_5.shadow_0.x > 0.5)
            {
                float _S85 = ShadowVisibility_0(light_5, pos_7, _S78, i_1.pos_6.xy);
                if(n_2 < directional_0)
                {
                    light_5.color_0.xyz = light_5.color_0.xyz * CascadeDebugTint_0(light_5, pos_7);
                }
                visibility_1 = _S85;
            }
            else
            {
                visibility_1 = 1.0;
            }
            AccumulateLight_0(light_5, pos_7, _S78, _S81, power_1, visibility_1, _S77, diffuse_1, specular_1);
            n_2 = n_2 + int(1);
        }
        lit_5 = g0_0.xyz * diffuse_1 + g0_0.w * specular_1;
    }
    else
    {
        lit_5 = _S76;
    }
    return float4(lit_5 * fog_0 + SrgbToLinear_0(g2_0.xyz) * (1.0 - fog_0), fog_0);
}

