// Сгенерировано tools/shaders/build_shaders.py из DeferredLight.slang (PSInteriorShadow), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

struct SLANG_ParameterGroup_InteriorShadow_0
{
    float4 gInteriorPoint_0;
    float4 gInteriorToSun_0;
    float4 gInteriorShadow_0;
};

cbuffer InteriorShadow_0 : register(b1)
{
    SLANG_ParameterGroup_InteriorShadow_0 InteriorShadow_0;
}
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

float CascadeMeasure_0(int cascade_0, float3 pos_0)
{
    float _S1;
    if(DeferredShadows_0.gCascadeParams_0.w > 0.5)
    {
        _S1 = length(pos_0 - DeferredShadows_0.gCascadeCenter_0[cascade_0].xyz);
    }
    else
    {
        _S1 = pos_0.z;
    }
    return _S1;
}

float CascadeKernelScale_0(int cascade_1)
{
    bool _S2;
    if(DeferredShadows_0.gShadowFilter_0.z < 0.5)
    {
        _S2 = true;
    }
    else
    {
        _S2 = DeferredShadows_0.gCascadeTexel_0[cascade_1] <= 0.0;
    }
    if(_S2)
    {
        return 1.0;
    }
    return min(1.0, DeferredShadows_0.gCascadeTexel_0[int(0)] / DeferredShadows_0.gCascadeTexel_0[cascade_1]);
}

int ScaledPcfMode_0(int mode_0, float scale_0)
{
    int _S3 = mode_0 - int(3);
    return int(3) + clamp(int(floor((float(int(3) + int(2) * _S3) * scale_0 - 1.0) * 0.5 + 0.5)), int(1), _S3 + int(1)) - int(1);
}

float FilterReach_0(int mode_1, float radius_0)
{
    if(mode_1 == int(1))
    {
        return radius_0 * 0.5;
    }
    bool _S4;
    if(mode_1 == int(2))
    {
        _S4 = true;
    }
    else
    {
        _S4 = mode_1 == int(6);
    }
    if(_S4)
    {
        return radius_0;
    }
    if(mode_1 >= int(3))
    {
        _S4 = mode_1 <= int(5);
    }
    else
    {
        _S4 = false;
    }
    if(_S4)
    {
        return float(mode_1 - int(3)) + 1.5;
    }
    return 0.0;
}

float NormalBiasScale_0(float reach_0)
{
    float _S5;
    if(DeferredShadows_0.gShadowFilter_0.y > 0.5)
    {
        _S5 = max(1.0, reach_0);
    }
    else
    {
        _S5 = 1.0;
    }
    return _S5;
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
    float depth_0;
};

struct ShadowLookup_0
{
    ShadowTaps_0 taps_0;
    float2 uv_0;
    float texel_0;
    int mode_2;
    float radius_1;
    float lit_0;
};

bool CascadeLookup_0(int cascade_3, float3 pos_1, float3 normal_0, float offset_0, out ShadowLookup_0 lookup_0)
{
    int mode_3 = int(DeferredShadows_0.gCascadePcf_0.x + 0.5);
    float scale_1 = CascadeKernelScale_0(cascade_3);
    bool _S6;
    if(mode_3 >= int(3))
    {
        _S6 = mode_3 <= int(5);
    }
    else
    {
        _S6 = false;
    }
    int mode_4;
    float scale_2;
    if(_S6)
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
    float _S7 = 1.0 - edge_0;
    float _S8 = float(cascade_3);
    float _S9 = s_0.z;
    lookup_0.taps_0.bounds_0 = float4(edge_0, edge_0, _S7, _S7);
    lookup_0.taps_0.layer_0 = _S8;
    lookup_0.taps_0.depth_0 = _S9;
    lookup_0.uv_0 = s_0.xy;
    lookup_0.texel_0 = texel_1 * scale_2;
    lookup_0.mode_2 = mode_4;
    lookup_0.radius_1 = DeferredShadows_0.gCascadePcf_0.y;
    if(_S9 >= 1.0)
    {
        scale_2 = 1.0;
    }
    else
    {
        scale_2 = -1.0;
    }
    lookup_0.lit_0 = scale_2;
    float _S10 = s_0.x;
    if(_S10 < margin_0)
    {
        _S6 = true;
    }
    else
    {
        _S6 = s_0.y < margin_0;
    }
    if(_S6)
    {
        _S6 = true;
    }
    else
    {
        _S6 = _S10 > 1.0 - margin_0;
    }
    if(_S6)
    {
        _S6 = true;
    }
    else
    {
        _S6 = s_0.y > 1.0 - margin_0;
    }
    return !_S6;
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
    float4 shape_0;
    float4 shadow_0;
};

bool CascadeLookups_0(DeferredLight_0 light_0, float3 pos_2, float3 normal_1, out ShadowLookup_0 first_0, out ShadowLookup_0 second_0, out float blend_0)
{
    int _S11 = int(DeferredShadows_0.gCascadeParams_0.x + 0.5);
    blend_0 = 0.0;
    int c_0 = int(0);
    float _S12 = light_0.shadow_0.z;
    for(;;)
    {
        if(c_0 < int(4))
        {
        }
        else
        {
            break;
        }
        if(c_0 >= _S11)
        {
            break;
        }
        float split_0 = DeferredShadows_0.gCascadeSplit_0[c_0];
        float measure_0 = CascadeMeasure_0(c_0, pos_2);
        bool _S13;
        if(measure_0 > DeferredShadows_0.gCascadeSplit_0[c_0])
        {
            _S13 = true;
        }
        else
        {
            bool _S14 = CascadeLookup_0(c_0, pos_2, normal_1, _S12, first_0);
            _S13 = !_S14;
        }
        if(_S13)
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
            if(c_0 + int(1) >= _S11)
            {
                second_0.lit_0 = 1.0;
            }
            else
            {
                bool _S15 = CascadeLookup_0(c_0 + int(1), pos_2, normal_1, _S12, second_0);
                if(!_S15)
                {
                    blend_0 = 0.0;
                }
            }
        }
        return true;
    }
    return false;
}

float ShadowTaps_Tap_0(ShadowTaps_0 this_0, float2 uv_1)
{
    float2 c_1 = clamp(uv_1, this_0.bounds_0.xy, this_0.bounds_0.zw);
    if(this_0.layer_0 < 0.0)
    {
        return tex8_0.SampleCmpLevelZero(tex8Sampler_0, c_1, this_0.depth_0);
    }
    return tex9_0.SampleCmpLevelZero(tex9Sampler_0, float3(c_1, this_0.layer_0), this_0.depth_0);
}

void PcfAxis_0(int size_0, float s_1, out float4 w_0, out float4 o_0)
{
    if(size_0 == int(3))
    {
        float _S16 = 2.0 * s_1;
        float _S17 = 3.0 - _S16;
        float _S18 = 1.0 + _S16;
        w_0 = float4(_S17, _S18, 0.0, 0.0);
        o_0 = float4((2.0 - s_1) / _S17 - 1.0, s_1 / _S18 + 1.0, 0.0, 0.0);
    }
    else
    {
        if(size_0 == int(5))
        {
            float _S19 = 3.0 * s_1;
            float _S20 = 4.0 - _S19;
            float _S21 = 1.0 + _S19;
            w_0 = float4(_S20, 7.0, _S21, 0.0);
            o_0 = float4((3.0 - 2.0 * s_1) / _S20 - 2.0, (3.0 + s_1) / 7.0, s_1 / _S21 + 2.0, 0.0);
        }
        else
        {
            float _S22 = 5.0 * s_1;
            float _S23 = _S22 - 6.0;
            float _S24 = 11.0 * s_1;
            float _S25 = _S24 - 28.0;
            float _S26 = - (_S24 + 17.0);
            float _S27 = - (_S22 + 1.0);
            w_0 = float4(_S23, _S25, _S26, _S27);
            float _S28 = 4.0 * s_1;
            o_0 = float4((_S28 - 5.0) / _S23 - 3.0, (_S28 - 16.0) / _S25 - 1.0, - (7.0 * s_1 + 5.0) / _S26 + 1.0, - s_1 / _S27 + 3.0);
        }
    }
    return;
}

float FilterPcf_0(ShadowTaps_0 taps_1, float2 uv_2, float texel_2, int size_1)
{
    float2 _S29 = uv_2 / texel_2 + 0.5;
    float2 base_0 = floor(_S29);
    float2 s_2 = _S29 - base_0;
    float2 _S30 = (base_0 - 0.5) * texel_2;
    float4 wu_0;
    float4 ou_0;
    PcfAxis_0(size_1, s_2.x, wu_0, ou_0);
    float4 wv_0;
    float4 ov_0;
    PcfAxis_0(size_1, s_2.y, wv_0, ov_0);
    int _S31 = size_1 / int(2) + int(1);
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
        if(y_0 >= _S31)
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
            if(x_0 >= _S31)
            {
                break;
            }
            float sum_1 = sum_0 + wu_0[x_0] * wv_0[y_0] * ShadowTaps_Tap_0(taps_1, _S30 + float2(ou_0[x_0], ov_0[y_0]) * texel_2);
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

float FilterDisk_0(ShadowTaps_0 taps_2, float2 uv_3, float radius_2, int count_0, float2 pixel_1)
{
    float _S32 = 6.28318548202514648 * InterleavedGradientNoise_0(pixel_1);
    int i_0 = int(0);
    float sum_2 = 0.0;
    float _S33 = float(count_0);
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
        float angle_0 = float(i_0) * 2.3999631404876709 + _S32;
        float sum_3 = sum_2 + ShadowTaps_Tap_0(taps_2, uv_3 + float2(cos(angle_0), sin(angle_0)) * (sqrt((float(i_0) + 0.5) / _S33) * radius_2));
        i_0 = i_0 + int(1);
        sum_2 = sum_3;
    }
    return sum_2 / _S33;
}

float FilterShadow_0(ShadowTaps_0 taps_3, float2 uv_4, float texel_3, int mode_5, float radius_3, float2 pixel_2)
{
    if(mode_5 == int(1))
    {
        float h_0 = radius_3 * texel_3 * 0.5;
        float _S34 = - h_0;
        return (ShadowTaps_Tap_0(taps_3, uv_4 + float2(_S34, _S34)) + ShadowTaps_Tap_0(taps_3, uv_4 + float2(h_0, _S34)) + ShadowTaps_Tap_0(taps_3, uv_4 + float2(_S34, h_0)) + ShadowTaps_Tap_0(taps_3, uv_4 + float2(h_0, h_0))) * 0.25;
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
                float lit_2 = lit_1 + ShadowTaps_Tap_0(taps_3, uv_4 + float2(float(x_1), float(y_1)) * (radius_3 * texel_3));
                x_1 = x_1 + int(1);
                lit_1 = lit_2;
            }
            y_1 = y_1 + int(1);
        }
        return lit_1 * 0.1111111119389534;
    }
    bool _S35;
    if(mode_5 >= int(3))
    {
        _S35 = mode_5 <= int(5);
    }
    else
    {
        _S35 = false;
    }
    if(_S35)
    {
        return FilterPcf_0(taps_3, uv_4, texel_3, int(3) + int(2) * (mode_5 - int(3)));
    }
    if(mode_5 == int(6))
    {
        return FilterDisk_0(taps_3, uv_4, radius_3 * texel_3, clamp(int(DeferredShadows_0.gShadowFilter_0.x + 0.5), int(1), int(32)), pixel_2);
    }
    return ShadowTaps_Tap_0(taps_3, uv_4);
}

float LookupLit_0(ShadowLookup_0 lookup_1, float2 pixel_3)
{
    if(lookup_1.lit_0 >= 0.0)
    {
        return lookup_1.lit_0;
    }
    return FilterShadow_0(lookup_1.taps_0, lookup_1.uv_0, lookup_1.texel_0, lookup_1.mode_2, lookup_1.radius_1, pixel_3);
}

float ShadowVisibility_0(DeferredLight_0 light_1, float3 pos_3, float3 normal_2, float2 pixel_4)
{
    int view_0 = int(light_1.shadow_0.x + 0.5) - int(1);
    float _S36 = light_1.shadow_0.y;
    if(_S36 <= 0.0)
    {
        return 1.0;
    }
    ShadowLookup_0 first_1;
    ShadowLookup_0 second_1;
    float blend_1 = 0.0;
    if(view_0 == int(16))
    {
        bool _S37 = CascadeLookups_0(light_1, pos_3, normal_2, first_1, second_1, blend_1);
        if(!_S37)
        {
            return 1.0;
        }
    }
    else
    {
        bool _S38;
        if(view_0 < int(0))
        {
            _S38 = true;
        }
        else
        {
            _S38 = view_0 >= int(16);
        }
        if(_S38)
        {
            return 1.0;
        }
        int mode_6 = int(DeferredShadows_0.gShadowParams_0.y + 0.5);
        float3 p_1 = pos_3 + normal_2 * (light_1.shadow_0.z * NormalBiasScale_0(FilterReach_0(mode_6, DeferredShadows_0.gShadowParams_0.z)) * length(light_1.position_0.xyz - pos_3));
        int row_1 = view_0 * int(4);
        float4 c_2 = p_1.x * DeferredShadows_0.gShadowMatrix_0[row_1] + p_1.y * DeferredShadows_0.gShadowMatrix_0[row_1 + int(1)] + p_1.z * DeferredShadows_0.gShadowMatrix_0[row_1 + int(2)] + DeferredShadows_0.gShadowMatrix_0[row_1 + int(3)];
        float _S39 = c_2.w;
        if(_S39 <= 0.0)
        {
            return 1.0;
        }
        float3 s_3 = c_2.xyz / _S39;
        float4 rect_0 = DeferredShadows_0.gShadowRect_0[view_0];
        float _S40 = s_3.z;
        if(_S40 >= 1.0)
        {
            _S38 = true;
        }
        else
        {
            _S38 = s_3.x < rect_0.x;
        }
        if(_S38)
        {
            _S38 = true;
        }
        else
        {
            _S38 = s_3.y < rect_0.y;
        }
        if(_S38)
        {
            _S38 = true;
        }
        else
        {
            _S38 = s_3.x > rect_0.z;
        }
        if(_S38)
        {
            _S38 = true;
        }
        else
        {
            _S38 = s_3.y > rect_0.w;
        }
        if(_S38)
        {
            return 1.0;
        }
        float texel_4 = DeferredShadows_0.gShadowParams_0.x;
        float edge_1 = texel_4 * 0.5;
        first_1.taps_0.bounds_0 = float4(rect_0.xy + edge_1, rect_0.zw - edge_1);
        first_1.taps_0.layer_0 = -1.0;
        first_1.taps_0.depth_0 = _S40;
        first_1.uv_0 = s_3.xy;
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
    return lerp(1.0, lit_4, _S36);
}

struct VSOut_0
{
    float4 pos_4 : SV_Position;
    float2 uv_5 : TEXCOORD0;
};

float4 PSInteriorShadow(VSOut_0 i_1) : SV_TARGET
{
    float4 _S41 = float4(0.0, 0.0, 0.0, 0.0);
    DeferredLight_0 light_2;
    light_2.position_0 = _S41;
    light_2.color_0 = _S41;
    light_2.direction_0 = _S41;
    light_2.attenuation_0 = _S41;
    light_2.spot_0 = _S41;
    light_2.up_0 = _S41;
    light_2.beam_0 = _S41;
    light_2.shape_0 = _S41;
    light_2.shadow_0 = _S41;
    light_2.shadow_0 = InteriorShadow_0.gInteriorShadow_0;
    int s_4 = int(0);
    float lit_5 = 0.0;
    for(;;)
    {
        if(s_4 < int(4))
        {
        }
        else
        {
            break;
        }
        float side_0;
        if((s_4 & int(1)) != int(0))
        {
            side_0 = 1.5;
        }
        else
        {
            side_0 = -1.5;
        }
        float3 offset_1;
        if(s_4 < int(2))
        {
            offset_1 = float3(side_0, 0.0, 0.0);
        }
        else
        {
            offset_1 = float3(0.0, 0.0, side_0);
        }
        float lit_6 = lit_5 + 0.25 * ShadowVisibility_0(light_2, InteriorShadow_0.gInteriorPoint_0.xyz + offset_1, InteriorShadow_0.gInteriorToSun_0.xyz, i_1.pos_4.xy);
        s_4 = s_4 + int(1);
        lit_5 = lit_6;
    }
    return float4(lit_5, lit_5, lit_5, InteriorShadow_0.gInteriorPoint_0.w);
}

