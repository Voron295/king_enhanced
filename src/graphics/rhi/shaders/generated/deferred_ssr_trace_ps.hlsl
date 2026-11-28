// Сгенерировано tools/shaders/build_shaders.py из DeferredReflect.slang (PSSsrTrace), не править
#pragma pack_matrix(column_major)
#ifdef SLANG_HLSL_ENABLE_NVAPI
#include "nvHLSLExtns.h"
#endif

#ifndef __DXC_VERSION_MAJOR
    // warning X3557: loop doesn't seem to do anything, forcing loop to unroll
    #pragma warning(disable: 3557)
#endif

struct SsrSource_0
{
    float4  worldToView_0[int(3)];
    float4 projection_0;
    float4 viewport_0;
    float4 target_0;
    float4 params_0;
    float4 fade_0;
};

struct SLANG_ParameterGroup_DeferredReflect_0
{
    float4 gProjection_0;
    float4 gDepthParams_0;
    float4 gViewport_0;
    float4 gTargetSize_0;
    float4  gViewToWorld_0[int(4)];
    float4 gProbe_0;
    float4 gBoxMin_0;
    float4 gBoxMax_0;
    float4 gFarProbe_0;
    float4 gPaint_0;
    float4 gWet_0;
    float4 gPuddle_0;
    float4 gStretch_0;
    SsrSource_0 gSsr_0;
    float4 gSsrBlur_0;
};

cbuffer DeferredReflect_0 : register(b0)
{
    SLANG_ParameterGroup_DeferredReflect_0 DeferredReflect_0;
}
Texture2D<float4 > tex1_0 : register(t1);

SamplerState tex1Sampler_0 : register(s1);

Texture2D<float4 > tex0_0 : register(t0);

SamplerState tex0Sampler_0 : register(s0);

Texture2D<float > tex3_0 : register(t3);

SamplerState tex3Sampler_0 : register(s3);

Texture2D<float4 > tex11_0 : register(t11);

SamplerState tex11Sampler_0 : register(s11);

float GBufferPowerCode_0(float stored_0)
{
    if(stored_0 >= 1.5)
    {
        return stored_0 - 2.0;
    }
    float _S1;
    if(stored_0 < 0.0)
    {
        _S1 = -1.0 - stored_0;
    }
    else
    {
        _S1 = stored_0;
    }
    return _S1;
}

float EnvRoughness_0(float power_0)
{
    return sqrt(2.0 / (max(power_0, 0.0) + 2.0));
}

struct ReflectSurface_0
{
    float strength_0;
    float f0_0;
    float roughness_0;
    float stretch_0;
    bool screen_0;
    bool coat_0;
};

ReflectSurface_0 DecodeReflectSurface_0(float4 g0_0, float4 g1_0, int encoded_0, float4 paint_0, float4 wet_0, float4 puddle_0, float4 stretch_1)
{
    ReflectSurface_0 r_0;
    r_0.strength_0 = 0.0;
    r_0.f0_0 = 0.0;
    r_0.roughness_0 = 1.0;
    r_0.stretch_0 = 1.0;
    r_0.screen_0 = false;
    r_0.coat_0 = false;
    if((encoded_0 & int(3)) != int(1))
    {
        return r_0;
    }
    if((encoded_0 & int(1024)) != int(0))
    {
        float _S2 = wet_0.z;
        if(_S2 <= 0.0)
        {
            return r_0;
        }
        bool puddles_0 = puddle_0.x > 0.5;
        float mask_0;
        if(puddles_0)
        {
            mask_0 = saturate(GBufferPowerCode_0(g1_0.z));
        }
        else
        {
            mask_0 = 0.0;
        }
        r_0.strength_0 = lerp(saturate(g0_0.w * wet_0.x), puddle_0.w, mask_0) * wet_0.w;
        r_0.f0_0 = wet_0.y;
        float _S3;
        if(puddles_0)
        {
            _S3 = lerp(puddle_0.y, puddle_0.z, mask_0);
        }
        else
        {
            _S3 = EnvRoughness_0(_S2);
        }
        r_0.roughness_0 = _S3;
        r_0.stretch_0 = lerp(stretch_1.x, 1.0, mask_0);
        r_0.screen_0 = true;
    }
    else
    {
        float _S4 = paint_0.x;
        bool _S5;
        if(_S4 > 0.0)
        {
            _S5 = g1_0.z >= 0.0;
        }
        else
        {
            _S5 = false;
        }
        if(_S5)
        {
            r_0.strength_0 = g0_0.w;
            r_0.f0_0 = _S4;
            r_0.roughness_0 = paint_0.z;
            r_0.screen_0 = paint_0.y > 0.5;
            r_0.coat_0 = true;
        }
    }
    return r_0;
}

float3 ReflectViewPosition_0(float2 uv_0, float depth_0)
{
    float z_0 = DeferredReflect_0.gDepthParams_0.y / (depth_0 - DeferredReflect_0.gDepthParams_0.x);
    float2 _S6 = (uv_0 * DeferredReflect_0.gTargetSize_0.xy - DeferredReflect_0.gViewport_0.xy) * DeferredReflect_0.gViewport_0.zw * 2.0 - 1.0;
    float2 ndc_0 = _S6;
    ndc_0[int(1)] = - _S6.y;
    return float3((ndc_0.x - DeferredReflect_0.gProjection_0.z) * z_0 / DeferredReflect_0.gProjection_0.x, (ndc_0.y - DeferredReflect_0.gProjection_0.w) * z_0 / DeferredReflect_0.gProjection_0.y, z_0);
}

float3 DecodeUpOctahedron_0(float2 e_0)
{
    float _S7 = e_0.x;
    float _S8 = e_0.y;
    float _S9 = 1.0 - abs(_S7) - abs(_S8);
    float3 n_0 = float3(_S7, _S8, _S9);
    if(_S9 < 0.0)
    {
        float2 _S10 = 1.0 - abs(n_0.yx);
        float _S11;
        if(n_0.x >= 0.0)
        {
            _S11 = 1.0;
        }
        else
        {
            _S11 = -1.0;
        }
        float _S12;
        if(n_0.y >= 0.0)
        {
            _S12 = 1.0;
        }
        else
        {
            _S12 = -1.0;
        }
        n_0.xy = _S10 * float2(_S11, _S12);
    }
    return normalize(n_0.xzy);
}

float3 DecodeOctahedron_0(float2 e_1)
{
    float2 _S13 = e_1 * 2.0 - 1.0;
    float _S14 = _S13.x;
    float _S15 = _S13.y;
    float _S16 = 1.0 - abs(_S14) - abs(_S15);
    float3 n_1 = float3(_S14, _S15, _S16);
    if(_S16 < 0.0)
    {
        float2 _S17 = 1.0 - abs(n_1.yx);
        float _S18;
        if(n_1.x >= 0.0)
        {
            _S18 = 1.0;
        }
        else
        {
            _S18 = -1.0;
        }
        float _S19;
        if(n_1.y >= 0.0)
        {
            _S19 = 1.0;
        }
        else
        {
            _S19 = -1.0;
        }
        n_1.xy = _S17 * float2(_S18, _S19);
    }
    return normalize(n_1);
}

float3 GBufferNormal_0(float4 g1_1)
{
    float3 _S20;
    if(g1_1.z >= 1.5)
    {
        _S20 = DecodeUpOctahedron_0(g1_1.xy);
    }
    else
    {
        _S20 = DecodeOctahedron_0(g1_1.xy);
    }
    return _S20;
}

float3 SsrOriginBias_0(float3 pos_0, float3 normal_0)
{
    return pos_0 + normal_0 * (0.01999999955296516 + 0.0020000000949949 * abs(pos_0.z));
}

float SsrJitter_0(float2 pixel_0)
{
    return frac(52.98291778564453125 * frac(dot(floor(pixel_0), float2(0.06711056083440781, 0.00583714991807938))));
}

float3 SsrProject_0(float3 p_0, SsrSource_0 s_0)
{
    float _S21 = p_0.z;
    return float3((float2(p_0.x * s_0.projection_0.x / _S21 + s_0.projection_0.z, - (p_0.y * s_0.projection_0.y / _S21 + s_0.projection_0.w)) * 0.5 + 0.5) / s_0.viewport_0.zw + s_0.viewport_0.xy, 1.0 / _S21);
}

float SsrClipSegment_0(float2 h0_0, float2 d_0, float2 lo_0, float2 hi_0)
{
    float _S22 = d_0.x;
    float t_0;
    if(_S22 > 0.0)
    {
        t_0 = min(1.0, (hi_0.x - h0_0.x) / _S22);
    }
    else
    {
        if(_S22 < 0.0)
        {
            t_0 = min(1.0, (lo_0.x - h0_0.x) / _S22);
        }
        else
        {
            t_0 = 1.0;
        }
    }
    float _S23 = d_0.y;
    if(_S23 > 0.0)
    {
        t_0 = min(t_0, (hi_0.y - h0_0.y) / _S23);
    }
    else
    {
        if(_S23 < 0.0)
        {
            t_0 = min(t_0, (lo_0.y - h0_0.y) / _S23);
        }
    }
    return max(t_0, 0.0);
}

float SsrBufferDepth_0(float2 px_0)
{
    return DeferredReflect_0.gDepthParams_0.y / (tex3_0.Load(int3(int(px_0.x), int(px_0.y), int(0))) - DeferredReflect_0.gDepthParams_0.x);
}

float SsrSceneDepth_0(float2 px_1)
{
    return SsrBufferDepth_0(px_1);
}

float SsrSceneDepthSmooth_0(float2 px_2)
{
    float2 _S24 = px_2 - 0.5;
    float2 base_0 = floor(_S24);
    float2 f_0 = _S24 - base_0;
    float2 c_0 = base_0 + 0.5;
    float _S25 = f_0.x;
    return lerp(lerp(SsrSceneDepth_0(c_0), SsrSceneDepth_0(c_0 + float2(1.0, 0.0)), _S25), lerp(SsrSceneDepth_0(c_0 + float2(0.0, 1.0)), SsrSceneDepth_0(c_0 + float2(1.0, 1.0)), _S25), f_0.y);
}

float SsrTravel_0(float3 origin_0, float3 end_0, float h0z_0, float h1z_0, float t_1, float len_0)
{
    float z_1 = 1.0 / lerp(h0z_0, h1z_0, t_1);
    float _S26 = origin_0.z;
    float _S27 = end_0.z - _S26;
    float _S28;
    if(abs(_S27) > 0.00009999999747379)
    {
        _S28 = saturate((z_1 - _S26) / _S27);
    }
    else
    {
        _S28 = t_1;
    }
    return _S28 * len_0;
}

struct SsrHit_0
{
    float2 px_3;
    float z_2;
    float travel_0;
    float confidence_0;
    float free_0;
};

SsrHit_0 SsrMarch_0(float3 origin_1, float3 dir_0, float roughness_1, float jitter_0, SsrSource_0 s_1)
{
    SsrHit_0 miss_0;
    miss_0.px_3 = float2(0.0, 0.0);
    miss_0.z_2 = 0.0;
    miss_0.travel_0 = 0.0;
    miss_0.confidence_0 = 0.0;
    miss_0.free_0 = 0.0;
    bool front_0;
    if(s_1.target_0.w <= 0.0)
    {
        front_0 = true;
    }
    else
    {
        front_0 = roughness_1 >= s_1.params_0.w;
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
    float maxDistance_0 = s_1.params_0.z;
    float _S29 = dir_0.z;
    float len_1;
    if(_S29 < 0.0)
    {
        len_1 = min(maxDistance_0, (origin_1.z - 0.05000000074505806) / - _S29);
    }
    else
    {
        len_1 = maxDistance_0;
    }
    if(len_1 <= 0.0)
    {
        return miss_0;
    }
    float3 end_1 = origin_1 + dir_0 * len_1;
    float3 h0_1 = SsrProject_0(origin_1, s_1);
    float3 h1_0 = SsrProject_0(end_1, s_1);
    float2 lo_1 = s_1.viewport_0.xy;
    float2 _S30 = s_1.viewport_0.zw;
    float2 hi_1 = lo_1 + 1.0 / _S30 - 1.0;
    float2 _S31 = h1_0.xy;
    float2 _S32 = h0_1.xy;
    float2 d_1 = _S31 - _S32;
    float span_0 = length(d_1);
    float tMax_0 = SsrClipSegment_0(_S32, d_1, lo_1, hi_1);
    if(span_0 * tMax_0 < 1.5)
    {
        return miss_0;
    }
    float edgeFade_0;
    float hitT_0;
    int _S33 = clamp(int(s_1.params_0.x), int(1), int(64));
    float _S34 = origin_1.z;
    float prevScene_0 = -1.0;
    front_0 = true;
    bool probed_0 = false;
    float prevZ_0 = _S34;
    float prevT_0 = 0.0;
    bool clear_0 = true;
    float freeT_0 = 0.0;
    int i_0 = int(0);
    int k_0 = int(0);
    float _S35 = h0_1.z;
    float _S36 = h1_0.z;
    float _S37 = s_1.fade_0.x;
    bool _S38 = _S37 > 0.0;
    float _S39 = float(_S33);
    float _S40 = _S29 + 0.34999999403953552;
    float _S41 = s_1.params_0.w;
    float roughFade_0 = 1.0 - smoothstep(_S41 * 0.60000002384185791, _S41, roughness_1);
    float _S42 = _S36 - _S35;
    float _S43 = s_1.params_0.y;
    for(;;)
    {
        if(i_0 < int(128))
        {
        }
        else
        {
            hitT_0 = -1.0;
            break;
        }
        if(k_0 >= _S33)
        {
            hitT_0 = -1.0;
            break;
        }
        float t_2 = (float(k_0) + 1.0 - jitter_0) / _S39 * tMax_0;
        float rayZ_0 = 1.0 / lerp(_S35, _S36, t_2);
        float target_1 = prevScene_0 * 1.00499999523162842 + 0.01999999955296516;
        bool _S44;
        if(front_0)
        {
            _S44 = !probed_0;
        }
        else
        {
            _S44 = false;
        }
        bool _S45;
        if(_S44)
        {
            _S45 = prevScene_0 > 0.0;
        }
        else
        {
            _S45 = false;
        }
        bool _S46;
        if(_S45)
        {
            _S46 = prevZ_0 < target_1;
        }
        else
        {
            _S46 = false;
        }
        bool probe_0;
        if(_S46)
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
            float probeT_0 = (1.0 / target_1 - _S35) / _S42;
            if(probeT_0 > prevT_0)
            {
                probe_1 = probeT_0 < t_2;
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
                hitT_0 = t_2;
                edgeFade_0 = rayZ_0;
            }
        }
        else
        {
            probe_1 = probe_0;
            hitT_0 = t_2;
            edgeFade_0 = rayZ_0;
        }
        if(!probe_1)
        {
            k_0 = k_0 + int(1);
        }
        if(hitT_0 * span_0 >= 1.5)
        {
            float scene_0 = SsrSceneDepth_0(lerp(_S32, _S31, (float2)hitT_0));
            float gap_0 = edgeFade_0 - scene_0;
            bool _S47;
            if(gap_0 > 0.0)
            {
                _S47 = front_0;
            }
            else
            {
                _S47 = false;
            }
            bool _S48;
            if(_S47)
            {
                _S48 = gap_0 < _S43 + abs(edgeFade_0 - prevZ_0);
            }
            else
            {
                _S48 = false;
            }
            if(_S48)
            {
                float a_0 = prevT_0;
                float b_0 = hitT_0;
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
                    float m_0 = (a_0 + b_0) * 0.5;
                    if(1.0 / lerp(_S35, _S36, m_0) > SsrSceneDepth_0(lerp(_S32, _S31, (float2)m_0)))
                    {
                        b_0 = m_0;
                    }
                    else
                    {
                        a_0 = m_0;
                    }
                    r_1 = r_1 + int(1);
                }
                float az_0 = 1.0 / lerp(_S35, _S36, a_0);
                float bz_0 = 1.0 / lerp(_S35, _S36, b_0);
                if(bz_0 - SsrSceneDepth_0(lerp(_S32, _S31, (float2)b_0)) <= _S43 + abs(bz_0 - az_0))
                {
                    float ga_0 = az_0 - SsrSceneDepthSmooth_0(lerp(_S32, _S31, (float2)a_0));
                    float gb_0 = bz_0 - SsrSceneDepthSmooth_0(lerp(_S32, _S31, (float2)b_0));
                    if(gb_0 > ga_0)
                    {
                        prevScene_0 = max(a_0 + (b_0 - a_0) * clamp(- ga_0 / (gb_0 - ga_0), -1.0, 2.0), 0.0);
                    }
                    else
                    {
                        prevScene_0 = b_0;
                    }
                    hitT_0 = prevScene_0;
                    break;
                }
            }
            bool front_1 = gap_0 <= 0.0;
            bool _S49;
            if(clear_0)
            {
                _S49 = front_1;
            }
            else
            {
                _S49 = false;
            }
            clear_0 = _S49;
            prevScene_0 = scene_0;
            front_0 = front_1;
        }
        if(clear_0)
        {
            freeT_0 = hitT_0;
        }
        int _S50 = i_0 + int(1);
        probed_0 = probe_1;
        prevZ_0 = edgeFade_0;
        prevT_0 = hitT_0;
        i_0 = _S50;
    }
    if(hitT_0 < 0.0)
    {
        miss_0.free_0 = SsrTravel_0(origin_1, end_1, _S35, _S36, freeT_0, len_1);
        return miss_0;
    }
    SsrHit_0 hit_0;
    hit_0.px_3 = lerp(_S32, _S31, (float2)hitT_0);
    hit_0.z_2 = 1.0 / lerp(_S35, _S36, hitT_0);
    float _S51 = SsrTravel_0(origin_1, end_1, _S35, _S36, hitT_0, len_1);
    hit_0.travel_0 = _S51;
    hit_0.free_0 = _S51;
    float2 edge_0 = min(hit_0.px_3 - lo_1, hi_1 - hit_0.px_3) * _S30;
    if(_S38)
    {
        edgeFade_0 = saturate(min(edge_0.x, edge_0.y) / _S37);
    }
    else
    {
        edgeFade_0 = 1.0;
    }
    hit_0.confidence_0 = edgeFade_0 * saturate(_S40 / 0.34999999403953552) * saturate((1.0 - hit_0.travel_0 / maxDistance_0) / 0.25) * roughFade_0;
    return hit_0;
}

float SsrPixelsPerMeter_0(float z_3, SsrSource_0 s_2)
{
    return s_2.projection_0.y * 0.5 / (s_2.viewport_0.w * max(z_3, 0.05000000074505806));
}

float SsrDepthAgreement_0(float a_1, float z_4, float texel_0)
{
    float tolerance_0 = 0.25 + 0.05000000074505806 * z_4 + texel_0;
    float dev_0 = abs(a_1 - z_4);
    float _S52;
    if(dev_0 < 2.0 * tolerance_0)
    {
        _S52 = saturate(2.0 - dev_0 / tolerance_0);
    }
    else
    {
        _S52 = 0.0;
    }
    return _S52;
}

float3 SsrSourceColor_0(float2 px_4, float lod_0, float z_5, SsrSource_0 s_3)
{
    float metersPerPixel_0 = 1.0 / SsrPixelsPerMeter_0(z_5, s_3);
    float2 uv_1 = px_4 / s_3.target_0.xy;
    float3 _S53 = float3(0.0, 0.0, 0.0);
    int i_1 = int(0);
    float level_0 = lod_0;
    float rest_0 = 1.0;
    float3 color_0 = _S53;
    float4 _S54 = tex11_0.SampleLevel(tex11Sampler_0, uv_1, 0.0);
    float2 _S55 = px_4 - 0.5;
    float2 base_1 = floor(_S55);
    float2 _S56 = _S55 - base_1;
    float2 _S57 = 1.0 - _S56;
    float w_0 = SsrDepthAgreement_0(_S54.w, z_5, metersPerPixel_0);
    bool _S58 = w_0 < 1.0;
    float3 _S59 = (float3)w_0;
    for(;;)
    {
        if(i_1 < int(8))
        {
        }
        else
        {
            break;
        }
        if(level_0 <= 0.0)
        {
            break;
        }
        float4 c_1 = tex11_0.SampleLevel(tex11Sampler_0, uv_1, level_0);
        float w_1 = SsrDepthAgreement_0(c_1.w, z_5, (exp2((level_0))) * metersPerPixel_0) * rest_0;
        float3 color_1 = color_0 + c_1.xyz * w_1;
        float rest_1 = rest_0 - w_1;
        if(rest_1 <= 0.00100000004749745)
        {
            return color_1;
        }
        float level_1 = level_0 - 1.0;
        i_1 = i_1 + int(1);
        level_0 = level_1;
        rest_0 = rest_1;
        color_0 = color_1;
    }
    float4 c_2 = _S54;
    if(_S58)
    {
        int k_1 = int(0);
        float3 matched_0 = _S53;
        float total_0 = 0.0;
        for(;;)
        {
            if(k_1 < int(4))
            {
            }
            else
            {
                break;
            }
            float2 o_0 = float2(float(k_1 & int(1)), float(k_1 >> int(1)));
            float2 q_0 = base_1 + o_0 + 0.5;
            float4 t_3 = tex11_0.Load(int3(int(q_0.x), int(q_0.y), int(0)));
            float2 b_1 = lerp(_S57, _S56, o_0);
            float weight_0 = b_1.x * b_1.y * SsrDepthAgreement_0(t_3.w, z_5, metersPerPixel_0);
            float3 matched_1 = matched_0 + t_3.xyz * weight_0;
            float total_1 = total_0 + weight_0;
            k_1 = k_1 + int(1);
            matched_0 = matched_1;
            total_0 = total_1;
        }
        if(total_0 > 0.00100000004749745)
        {
            c_2.xyz = lerp(matched_0 / total_0, c_2.xyz, _S59);
        }
    }
    return color_0 + c_2.xyz * rest_0;
}

struct SsrTraceOut_0
{
    float4 color_2 : SV_Target0;
    float4 info_0 : SV_Target1;
};

struct VSOut_0
{
    float4 pos_1 : SV_Position;
    float2 uv_2 : TEXCOORD0;
};

SsrTraceOut_0 PSSsrTrace(VSOut_0 i_2)
{
    SsrTraceOut_0 o_1;
    float4 _S60 = float4(0.0, 0.0, 0.0, 0.0);
    o_1.color_2 = _S60;
    o_1.info_0 = _S60;
    float2 px_5 = floor(i_2.pos_1.xy) * DeferredReflect_0.gSsrBlur_0.z + 0.5;
    float2 uv_3 = px_5 / DeferredReflect_0.gTargetSize_0.xy;
    float4 g1_2 = tex1_0.Sample(tex1Sampler_0, uv_3);
    int encoded_1 = int(g1_2.w + 0.5);
    if((encoded_1 & int(3)) != int(1))
    {
        return o_1;
    }
    ReflectSurface_0 surface_0 = DecodeReflectSurface_0(tex0_0.Sample(tex0Sampler_0, uv_3), g1_2, encoded_1, DeferredReflect_0.gPaint_0, DeferredReflect_0.gWet_0, DeferredReflect_0.gPuddle_0, DeferredReflect_0.gStretch_0);
    bool wet_1 = (encoded_1 & int(1024)) != int(0);
    bool _S61;
    if(surface_0.strength_0 <= 0.0)
    {
        _S61 = true;
    }
    else
    {
        _S61 = !surface_0.screen_0;
    }
    if(_S61)
    {
        _S61 = true;
    }
    else
    {
        if(!wet_1)
        {
            _S61 = surface_0.roughness_0 < 0.05999999865889549;
        }
        else
        {
            _S61 = false;
        }
    }
    if(_S61)
    {
        return o_1;
    }
    float3 pos_2 = ReflectViewPosition_0(uv_3, tex3_0.Sample(tex3Sampler_0, uv_3));
    float3 normal_1 = GBufferNormal_0(g1_2);
    SsrHit_0 hit_1 = SsrMarch_0(SsrOriginBias_0(pos_2, normal_1), reflect(- normalize(- pos_2), normal_1), surface_0.roughness_0, SsrJitter_0(px_5), DeferredReflect_0.gSsr_0);
    o_1.info_0[int(0)] = 1.0;
    o_1.info_0[int(2)] = sqrt(saturate(hit_1.free_0 / DeferredReflect_0.gSsr_0.params_0.z));
    if(hit_1.confidence_0 > 0.0)
    {
        o_1.color_2 = float4(SsrSourceColor_0(hit_1.px_3, 0.0, hit_1.z_2, DeferredReflect_0.gSsr_0) * hit_1.confidence_0, hit_1.confidence_0);
        o_1.info_0[int(1)] = saturate(hit_1.travel_0 / DeferredReflect_0.gSsr_0.params_0.z) * hit_1.confidence_0;
    }
    return o_1;
}

