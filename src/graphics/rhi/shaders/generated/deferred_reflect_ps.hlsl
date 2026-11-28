// Сгенерировано tools/shaders/build_shaders.py из DeferredReflect.slang (PSReflect), не править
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

Texture2D<float4 > tex0_0 : register(t0);

SamplerState tex0Sampler_0 : register(s0);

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
Texture2D<float > tex3_0 : register(t3);

SamplerState tex3Sampler_0 : register(s3);

Texture2D<float4 > tex11_0 : register(t11);

SamplerState tex11Sampler_0 : register(s11);

Texture2D<float4 > tex12_0 : register(t12);

Texture2D<float4 > tex13_0 : register(t13);

SamplerState tex12Sampler_0 : register(s12);

SamplerState tex13Sampler_0 : register(s13);

TextureCube<float4 > tex10_0 : register(t10);

SamplerState tex10Sampler_0 : register(s10);

TextureCube<float4 > tex14_0 : register(t14);

SamplerState tex14Sampler_0 : register(s14);

struct SLANG_ParameterGroup_EnvReflectLights_0
{
    int4 gEnvLightCount_0;
    float4  gEnvLights_0[int(32)];
    float4  gEnvLightColors_0[int(32)];
};

cbuffer EnvReflectLights_0 : register(b1)
{
    SLANG_ParameterGroup_EnvReflectLights_0 EnvReflectLights_0;
}
Texture2D<float4 > tex2_0 : register(t2);

SamplerState tex2Sampler_0 : register(s2);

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

float EnvBrdfWeight_0(float f0_1, float cosTheta_0, float roughness_1)
{
    float4 r_1 = sqrt(saturate(roughness_1)) * float4(-1.0, -0.02749999985098839, -0.57200002670288086, 0.02199999988079071) + float4(1.0, 0.04250000044703484, 1.03999996185302734, -0.03999999910593033);
    float _S21 = r_1.x;
    float2 ab_0 = float2(-1.03999996185302734, 1.03999996185302734) * (min(_S21 * _S21, (exp2((-9.27999973297119141 * saturate(cosTheta_0))))) * _S21 + r_1.y) + r_1.zw;
    return f0_1 * ab_0.x + ab_0.y;
}

float3 ViewToWorldDirection_0(float3 v_0)
{
    return v_0.x * DeferredReflect_0.gViewToWorld_0[int(0)].xyz + v_0.y * DeferredReflect_0.gViewToWorld_0[int(1)].xyz + v_0.z * DeferredReflect_0.gViewToWorld_0[int(2)].xyz;
}

float SsrJitter_0(float2 pixel_0)
{
    return frac(52.98291778564453125 * frac(dot(floor(pixel_0), float2(0.06711056083440781, 0.00583714991807938))));
}

float SsrBlurShare_0(float roughness_2, float4 blur_0)
{
    float _S22;
    if(blur_0.w > 0.0)
    {
        _S22 = smoothstep(0.05999999865889549, 0.10000000149011612, roughness_2);
    }
    else
    {
        _S22 = 0.0;
    }
    return _S22;
}

float3 SsrOriginBias_0(float3 pos_0, float3 normal_0)
{
    return pos_0 + normal_0 * (0.01999999955296516 + 0.0020000000949949 * abs(pos_0.z));
}

float3 SsrProject_0(float3 p_0, SsrSource_0 s_0)
{
    float _S23 = p_0.z;
    return float3((float2(p_0.x * s_0.projection_0.x / _S23 + s_0.projection_0.z, - (p_0.y * s_0.projection_0.y / _S23 + s_0.projection_0.w)) * 0.5 + 0.5) / s_0.viewport_0.zw + s_0.viewport_0.xy, 1.0 / _S23);
}

float SsrClipSegment_0(float2 h0_0, float2 d_0, float2 lo_0, float2 hi_0)
{
    float _S24 = d_0.x;
    float t_0;
    if(_S24 > 0.0)
    {
        t_0 = min(1.0, (hi_0.x - h0_0.x) / _S24);
    }
    else
    {
        if(_S24 < 0.0)
        {
            t_0 = min(1.0, (lo_0.x - h0_0.x) / _S24);
        }
        else
        {
            t_0 = 1.0;
        }
    }
    float _S25 = d_0.y;
    if(_S25 > 0.0)
    {
        t_0 = min(t_0, (hi_0.y - h0_0.y) / _S25);
    }
    else
    {
        if(_S25 < 0.0)
        {
            t_0 = min(t_0, (lo_0.y - h0_0.y) / _S25);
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
    float2 _S26 = px_2 - 0.5;
    float2 base_0 = floor(_S26);
    float2 f_0 = _S26 - base_0;
    float2 c_0 = base_0 + 0.5;
    float _S27 = f_0.x;
    return lerp(lerp(SsrSceneDepth_0(c_0), SsrSceneDepth_0(c_0 + float2(1.0, 0.0)), _S27), lerp(SsrSceneDepth_0(c_0 + float2(0.0, 1.0)), SsrSceneDepth_0(c_0 + float2(1.0, 1.0)), _S27), f_0.y);
}

float SsrTravel_0(float3 origin_0, float3 end_0, float h0z_0, float h1z_0, float t_1, float len_0)
{
    float z_1 = 1.0 / lerp(h0z_0, h1z_0, t_1);
    float _S28 = origin_0.z;
    float _S29 = end_0.z - _S28;
    float _S30;
    if(abs(_S29) > 0.00009999999747379)
    {
        _S30 = saturate((z_1 - _S28) / _S29);
    }
    else
    {
        _S30 = t_1;
    }
    return _S30 * len_0;
}

struct SsrHit_0
{
    float2 px_3;
    float z_2;
    float travel_0;
    float confidence_0;
    float free_0;
};

SsrHit_0 SsrMarch_0(float3 origin_1, float3 dir_0, float roughness_3, float jitter_0, SsrSource_0 s_1)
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
        front_0 = roughness_3 >= s_1.params_0.w;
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
    float _S31 = dir_0.z;
    float len_1;
    if(_S31 < 0.0)
    {
        len_1 = min(maxDistance_0, (origin_1.z - 0.05000000074505806) / - _S31);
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
    float2 _S32 = s_1.viewport_0.zw;
    float2 hi_1 = lo_1 + 1.0 / _S32 - 1.0;
    float2 _S33 = h1_0.xy;
    float2 _S34 = h0_1.xy;
    float2 d_1 = _S33 - _S34;
    float span_0 = length(d_1);
    float tMax_0 = SsrClipSegment_0(_S34, d_1, lo_1, hi_1);
    if(span_0 * tMax_0 < 1.5)
    {
        return miss_0;
    }
    float edgeFade_0;
    float hitT_0;
    int _S35 = clamp(int(s_1.params_0.x), int(1), int(64));
    float _S36 = origin_1.z;
    float prevScene_0 = -1.0;
    front_0 = true;
    bool probed_0 = false;
    float prevZ_0 = _S36;
    float prevT_0 = 0.0;
    bool clear_0 = true;
    float freeT_0 = 0.0;
    int i_0 = int(0);
    int k_0 = int(0);
    float _S37 = h0_1.z;
    float _S38 = h1_0.z;
    float _S39 = s_1.fade_0.x;
    bool _S40 = _S39 > 0.0;
    float _S41 = float(_S35);
    float _S42 = _S31 + 0.34999999403953552;
    float _S43 = s_1.params_0.w;
    float roughFade_0 = 1.0 - smoothstep(_S43 * 0.60000002384185791, _S43, roughness_3);
    float _S44 = _S38 - _S37;
    float _S45 = s_1.params_0.y;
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
        if(k_0 >= _S35)
        {
            hitT_0 = -1.0;
            break;
        }
        float t_2 = (float(k_0) + 1.0 - jitter_0) / _S41 * tMax_0;
        float rayZ_0 = 1.0 / lerp(_S37, _S38, t_2);
        float target_1 = prevScene_0 * 1.00499999523162842 + 0.01999999955296516;
        bool _S46;
        if(front_0)
        {
            _S46 = !probed_0;
        }
        else
        {
            _S46 = false;
        }
        bool _S47;
        if(_S46)
        {
            _S47 = prevScene_0 > 0.0;
        }
        else
        {
            _S47 = false;
        }
        bool _S48;
        if(_S47)
        {
            _S48 = prevZ_0 < target_1;
        }
        else
        {
            _S48 = false;
        }
        bool probe_0;
        if(_S48)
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
            float probeT_0 = (1.0 / target_1 - _S37) / _S44;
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
            float scene_0 = SsrSceneDepth_0(lerp(_S34, _S33, (float2)hitT_0));
            float gap_0 = edgeFade_0 - scene_0;
            bool _S49;
            if(gap_0 > 0.0)
            {
                _S49 = front_0;
            }
            else
            {
                _S49 = false;
            }
            bool _S50;
            if(_S49)
            {
                _S50 = gap_0 < _S45 + abs(edgeFade_0 - prevZ_0);
            }
            else
            {
                _S50 = false;
            }
            if(_S50)
            {
                float a_0 = prevT_0;
                float b_0 = hitT_0;
                int r_2 = int(0);
                for(;;)
                {
                    if(r_2 < int(5))
                    {
                    }
                    else
                    {
                        break;
                    }
                    float m_0 = (a_0 + b_0) * 0.5;
                    if(1.0 / lerp(_S37, _S38, m_0) > SsrSceneDepth_0(lerp(_S34, _S33, (float2)m_0)))
                    {
                        b_0 = m_0;
                    }
                    else
                    {
                        a_0 = m_0;
                    }
                    r_2 = r_2 + int(1);
                }
                float az_0 = 1.0 / lerp(_S37, _S38, a_0);
                float bz_0 = 1.0 / lerp(_S37, _S38, b_0);
                if(bz_0 - SsrSceneDepth_0(lerp(_S34, _S33, (float2)b_0)) <= _S45 + abs(bz_0 - az_0))
                {
                    float ga_0 = az_0 - SsrSceneDepthSmooth_0(lerp(_S34, _S33, (float2)a_0));
                    float gb_0 = bz_0 - SsrSceneDepthSmooth_0(lerp(_S34, _S33, (float2)b_0));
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
            bool _S51;
            if(clear_0)
            {
                _S51 = front_1;
            }
            else
            {
                _S51 = false;
            }
            clear_0 = _S51;
            prevScene_0 = scene_0;
            front_0 = front_1;
        }
        if(clear_0)
        {
            freeT_0 = hitT_0;
        }
        int _S52 = i_0 + int(1);
        probed_0 = probe_1;
        prevZ_0 = edgeFade_0;
        prevT_0 = hitT_0;
        i_0 = _S52;
    }
    if(hitT_0 < 0.0)
    {
        miss_0.free_0 = SsrTravel_0(origin_1, end_1, _S37, _S38, freeT_0, len_1);
        return miss_0;
    }
    SsrHit_0 hit_0;
    hit_0.px_3 = lerp(_S34, _S33, (float2)hitT_0);
    hit_0.z_2 = 1.0 / lerp(_S37, _S38, hitT_0);
    float _S53 = SsrTravel_0(origin_1, end_1, _S37, _S38, hitT_0, len_1);
    hit_0.travel_0 = _S53;
    hit_0.free_0 = _S53;
    float2 edge_0 = min(hit_0.px_3 - lo_1, hi_1 - hit_0.px_3) * _S32;
    if(_S40)
    {
        edgeFade_0 = saturate(min(edge_0.x, edge_0.y) / _S39);
    }
    else
    {
        edgeFade_0 = 1.0;
    }
    hit_0.confidence_0 = edgeFade_0 * saturate(_S42 / 0.34999999403953552) * saturate((1.0 - hit_0.travel_0 / maxDistance_0) / 0.25) * roughFade_0;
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
    float _S54;
    if(dev_0 < 2.0 * tolerance_0)
    {
        _S54 = saturate(2.0 - dev_0 / tolerance_0);
    }
    else
    {
        _S54 = 0.0;
    }
    return _S54;
}

float3 SsrSourceColor_0(float2 px_4, float lod_0, float z_5, SsrSource_0 s_3)
{
    float metersPerPixel_0 = 1.0 / SsrPixelsPerMeter_0(z_5, s_3);
    float2 uv_1 = px_4 / s_3.target_0.xy;
    float3 _S55 = float3(0.0, 0.0, 0.0);
    int i_1 = int(0);
    float level_0 = lod_0;
    float rest_0 = 1.0;
    float3 color_0 = _S55;
    float4 _S56 = tex11_0.SampleLevel(tex11Sampler_0, uv_1, 0.0);
    float2 _S57 = px_4 - 0.5;
    float2 base_1 = floor(_S57);
    float2 _S58 = _S57 - base_1;
    float2 _S59 = 1.0 - _S58;
    float w_0 = SsrDepthAgreement_0(_S56.w, z_5, metersPerPixel_0);
    bool _S60 = w_0 < 1.0;
    float3 _S61 = (float3)w_0;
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
    float4 c_2 = _S56;
    if(_S60)
    {
        int k_1 = int(0);
        float3 matched_0 = _S55;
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
            float2 b_1 = lerp(_S59, _S58, o_0);
            float weight_0 = b_1.x * b_1.y * SsrDepthAgreement_0(t_3.w, z_5, metersPerPixel_0);
            float3 matched_1 = matched_0 + t_3.xyz * weight_0;
            float total_1 = total_0 + weight_0;
            k_1 = k_1 + int(1);
            matched_0 = matched_1;
            total_0 = total_1;
        }
        if(total_0 > 0.00100000004749745)
        {
            c_2.xyz = lerp(matched_0 / total_0, c_2.xyz, _S61);
        }
    }
    return color_0 + c_2.xyz * rest_0;
}

float4 SsrHitColor_0(SsrHit_0 hit_1, float roughness_4, float stretch_2, float jitter_1, SsrSource_0 s_4)
{
    if(hit_1.confidence_0 <= 0.0)
    {
        return float4(0.0, 0.0, 0.0, 0.0);
    }
    float footprint_0 = roughness_4 * s_4.fade_0.y * hit_1.travel_0 * SsrPixelsPerMeter_0(hit_1.z_2, s_4);
    float3 _S62 = float3(0.0, 0.0, 0.0);
    float3 color_2;
    if(stretch_2 > 1.0)
    {
        float _S63 = s_4.viewport_0.y;
        float _S64 = _S63 + 1.0 / s_4.viewport_0.w - 1.0;
        float reach_0 = footprint_0 * stretch_2;
        float _S65 = clamp(log2(max(max(footprint_0, 2.0 * reach_0 / 4.0), 1.0)), 0.0, s_4.target_0.z);
        int t_4 = int(0);
        color_2 = _S62;
        for(;;)
        {
            if(t_4 < int(4))
            {
            }
            else
            {
                break;
            }
            float3 color_3 = color_2 + SsrSourceColor_0(float2(hit_1.px_3.x, clamp(hit_1.px_3.y + ((float(t_4) + jitter_1) / 4.0 * 2.0 - 1.0) * reach_0, _S63, _S64)), _S65, hit_1.z_2, s_4);
            t_4 = t_4 + int(1);
            color_2 = color_3;
        }
        color_2 = color_2 / 4.0;
    }
    else
    {
        color_2 = SsrSourceColor_0(hit_1.px_3, clamp(log2(max(footprint_0, 1.0)), 0.0, s_4.target_0.z), hit_1.z_2, s_4);
    }
    return float4(color_2, hit_1.confidence_0);
}

float2 ReflectLobe_0(float roughness_5, float stretch_3)
{
    float root_0 = sqrt(max(stretch_3, 1.0));
    return float2(roughness_5 / root_0, roughness_5 * root_0);
}

float3 SsrScreenToView_0(float2 px_5, float z_6, SsrSource_0 s_5)
{
    float2 _S66 = (px_5 - s_5.viewport_0.xy) * s_5.viewport_0.zw * 2.0 - 1.0;
    float2 ndc_1 = _S66;
    ndc_1[int(1)] = - _S66.y;
    return float3((ndc_1.x - s_5.projection_0.z) * z_6 / s_5.projection_0.x, (ndc_1.y - s_5.projection_0.w) * z_6 / s_5.projection_0.y, z_6);
}

float4 SsrGather_0(float2 px_6, float3 pos_1, float3 normal_1, bool wet_1, float roughness_6, float stretch_4, float jitter_2, float4 blur_1, SsrSource_0 s_6)
{
    float4 none_0 = float4(0.0, 0.0, 0.0, 0.0);
    float2 size_0 = s_6.target_0.xy;
    float2 _S67 = px_6 / size_0;
    int level_2 = int(0);
    float weight_1 = 1.0;
    float hits_0 = 0.0;
    float travel_1 = 0.0;
    for(;;)
    {
        if(level_2 < int(3))
        {
        }
        else
        {
            break;
        }
        float lod_1 = min(3.0 + float(level_2) * 2.0, blur_1.y);
        float hits_1 = hits_0 + tex12_0.SampleLevel(tex12Sampler_0, _S67, lod_1).w * weight_1;
        float travel_2 = travel_1 + tex13_0.SampleLevel(tex13Sampler_0, _S67, lod_1).y * weight_1;
        float weight_2 = weight_1 * 0.0625;
        level_2 = level_2 + int(1);
        weight_1 = weight_2;
        hits_0 = hits_1;
        travel_1 = travel_2;
    }
    if(hits_0 <= 9.99999997475242708e-07)
    {
        return none_0;
    }
    float travel_3 = travel_1 / hits_0 * s_6.params_0.z;
    float dist_0 = max(length(pos_1), 0.05000000074505806);
    float _S68 = pos_1.z;
    float2 sigma_0 = ReflectLobe_0(roughness_6, stretch_4) * (travel_3 * s_6.fade_0.y * SsrPixelsPerMeter_0(_S68 * (dist_0 + travel_3) / dist_0, s_6));
    float need_0 = max(sigma_0.x, sigma_0.y);
    float _S69 = blur_1.x;
    float limit_0 = _S69 * 2.0;
    float keep_0;
    if(need_0 > limit_0)
    {
        keep_0 = limit_0 / need_0;
    }
    else
    {
        keep_0 = 1.0;
    }
    float2 reach_1 = min(sigma_0, float2(_S69, _S69)) * 2.0;
    float _S70 = clamp(log2(max(sqrt(0.19634954631328583) * max(reach_1.x, reach_1.y) / blur_1.z, 1.0)), 0.0, blur_1.y);
    float2 _S71 = s_6.viewport_0.xy;
    float2 _S72 = _S71 + 1.0 / s_6.viewport_0.zw;
    float _S73 = 0.10000000149011612 + 0.01999999955296516 * _S68;
    float _S74 = jitter_2 * 2.0 * 3.14159274101257324;
    int k_2 = int(0);
    float4 sum_0 = none_0;
    float total_2 = 0.0;
    for(;;)
    {
        if(k_2 < int(16))
        {
        }
        else
        {
            break;
        }
        float share_0 = (float(k_2) + 0.5) / 16.0;
        float angle_0 = float(k_2) * 2.3999631404876709 + _S74;
        float2 q_1 = px_6 + float2(cos(angle_0), sin(angle_0)) * (sqrt(share_0) * reach_1);
        float _S75 = q_1.x;
        bool _S76;
        if(_S75 < _S71.x)
        {
            _S76 = true;
        }
        else
        {
            _S76 = q_1.y < _S71.y;
        }
        bool _S77;
        if(_S76)
        {
            _S77 = true;
        }
        else
        {
            _S77 = _S75 >= _S72.x;
        }
        bool _S78;
        if(_S77)
        {
            _S78 = true;
        }
        else
        {
            _S78 = q_1.y >= _S72.y;
        }
        if(_S78)
        {
            k_2 = k_2 + int(1);
            continue;
        }
        float2 qi_0 = floor(q_1) + 0.5;
        float4 g1_2 = tex1_0.Load(int3(int(qi_0.x), int(qi_0.y), int(0)));
        int encoded_1 = int(g1_2.w + 0.5);
        bool _S79;
        if((encoded_1 & int(3)) != int(1))
        {
            _S79 = true;
        }
        else
        {
            _S79 = (encoded_1 & int(1024)) != int(0) != wet_1;
        }
        if(_S79)
        {
            k_2 = k_2 + int(1);
            continue;
        }
        float w_2 = exp(-2.0 * share_0) * saturate(1.0 - abs(dot(normal_1, SsrScreenToView_0(qi_0, SsrSceneDepth_0(qi_0), s_6) - pos_1)) / _S73) * saturate((dot(normal_1, GBufferNormal_0(g1_2)) - 0.80000001192092896) / 0.19999998807907104);
        float2 tuv_0 = q_1 / size_0;
        float total_3 = total_2 + tex13_0.SampleLevel(tex13Sampler_0, tuv_0, _S70).x * w_2;
        sum_0 = sum_0 + tex12_0.SampleLevel(tex12Sampler_0, tuv_0, _S70) * w_2;
        total_2 = total_3;
        k_2 = k_2 + int(1);
    }
    if(total_2 <= 0.00009999999747379)
    {
        return none_0;
    }
    return sum_0 * (keep_0 / total_2);
}

float3 EnvSphereDirection_0(float3 pos_2, float3 ray_0, float3 center_0, float radius_0)
{
    float3 d_2 = pos_2 - center_0;
    float b_2 = dot(d_2, ray_0);
    float c_3 = dot(d_2, d_2) - radius_0 * radius_0;
    if(c_3 >= 0.0)
    {
        return ray_0;
    }
    return normalize(d_2 + ray_0 * (- b_2 + sqrt(max(b_2 * b_2 - c_3, 0.0))));
}

float3 EnvProxyDirection_0(float3 pos_3, float3 ray_1, float3 probe_2, float4 boxMin_0, float4 boxMax_0)
{
    float3 _S80 = pos_3;
    int mode_0 = int(boxMin_0.w + 0.5);
    if(mode_0 == int(1))
    {
        float3 _S81 = boxMin_0.xyz;
        float3 _S82 = boxMax_0.xyz;
        float2 inside_0 = abs(_S80.xy - ((_S81 + _S82) * 0.5).xy) / max((_S82 - _S81) * 0.5, (float3)0.00000999999974738).xy;
        float weight_3 = 1.0 - smoothstep(0.34999999403953552, 1.0, max(inside_0.x, inside_0.y));
        if(weight_3 <= 0.0)
        {
            return ray_1;
        }
        _S80[int(2)] = clamp(_S80.z, boxMin_0.z + 0.00999999977648258, boxMax_0.z - 0.00999999977648258);
        float _S83 = ray_1.x;
        float weight_4;
        if(abs(_S83) > 0.00000999999974738)
        {
            weight_4 = _S83;
        }
        else
        {
            weight_4 = 0.00000999999974738;
        }
        float _S84 = ray_1.y;
        float _S85;
        if(abs(_S84) > 0.00000999999974738)
        {
            _S85 = _S84;
        }
        else
        {
            _S85 = 0.00000999999974738;
        }
        float _S86 = ray_1.z;
        float _S87;
        if(abs(_S86) > 0.00000999999974738)
        {
            _S87 = _S86;
        }
        else
        {
            _S87 = 0.00000999999974738;
        }
        float3 safe_0 = float3(weight_4, _S85, _S87);
        float3 exits_0 = max((_S82 - _S80) / safe_0, (_S81 - _S80) / safe_0);
        float t_5 = min(exits_0.x, min(exits_0.y, exits_0.z));
        if(t_5 <= 0.0)
        {
            return ray_1;
        }
        float3 corrected_0 = normalize(_S80 + ray_1 * t_5 - probe_2);
        if(_S86 > 0.0)
        {
            weight_4 = weight_3 * saturate((corrected_0.z + 0.10000000149011612) / 0.10000000149011612);
        }
        else
        {
            weight_4 = weight_3;
        }
        return normalize(lerp(ray_1, corrected_0, (float3)weight_4));
    }
    if(mode_0 == int(2))
    {
        return EnvSphereDirection_0(_S80, ray_1, probe_2, boxMax_0.w);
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

float3 EnvCubeDirection_0(float3 world_0)
{
    return float3(world_0.x, world_0.z, world_0.y);
}

float EnvDepthGap_0(float3 p_1)
{
    return length(p_1) - tex10_0.SampleLevel(tex10Sampler_0, EnvCubeDirection_0(p_1), 0.0).w;
}

float3 EnvTexelCenter_0(float3 dir_1, float size_1)
{
    float3 a_2 = abs(dir_1);
    float _S88 = a_2.x;
    float _S89 = a_2.y;
    float major_0 = max(_S88, max(_S89, a_2.z));
    float3 st_0 = dir_1 / major_0;
    float3 snapped_0 = (min(floor((st_0 * 0.5 + 0.5) * size_1), (float3)(size_1 - 1.0)) + 0.5) / size_1 * 2.0 - 1.0;
    if(_S88 >= major_0)
    {
        return float3(st_0.x, snapped_0.y, snapped_0.z);
    }
    if(_S89 >= major_0)
    {
        return float3(snapped_0.x, st_0.y, snapped_0.z);
    }
    return float3(snapped_0.x, snapped_0.y, st_0.z);
}

float EnvDepthTexelGap_0(float3 p_2, float size_2)
{
    return length(p_2) - tex10_0.SampleLevel(tex10Sampler_0, EnvTexelCenter_0(EnvCubeDirection_0(p_2), size_2), 0.0).w;
}

bool EnvDepthCrossing_0(float3 pos_4, float3 ray_2, float3 probe_3, float free_1, out float3 crossing_0)
{
    crossing_0 = ray_2;
    float size_3 = EnvCubeSize_0();
    float3 x_0 = pos_4 - probe_3;
    float _S90 = length(x_0);
    float _S91 = max(_S90, 0.5);
    float prevT_1;
    if(_S90 > 0.5)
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
        float _S92 = EnvDepthTexelGap_0(x_0 + ray_2 * free_1, size_3);
        prevT_1 = free_1;
        prevGap_0 = _S92;
    }
    else
    {
        float _S93 = prevT_1;
        prevT_1 = 0.0;
        prevGap_0 = _S93;
    }
    int k_3 = int(1);
    for(;;)
    {
        if(k_3 <= int(12))
        {
        }
        else
        {
            break;
        }
        float s_7 = 0.94999998807907104 * float(k_3) / 12.0;
        float t_6 = _S91 * s_7 / (1.0 - s_7);
        if(t_6 <= prevT_1)
        {
            k_3 = k_3 + int(1);
            continue;
        }
        float gap_1 = EnvDepthTexelGap_0(x_0 + ray_2 * t_6, size_3);
        bool _S94;
        if(gap_1 >= 0.0)
        {
            _S94 = prevGap_0 < 0.0;
        }
        else
        {
            _S94 = false;
        }
        if(_S94)
        {
            float a_3 = prevT_1;
            float b_3 = t_6;
            float gb_1 = gap_1;
            int r_3 = int(0);
            for(;;)
            {
                if(r_3 < int(5))
                {
                }
                else
                {
                    break;
                }
                float m_1 = (a_3 + b_3) * 0.5;
                float gm_0 = EnvDepthTexelGap_0(x_0 + ray_2 * m_1, size_3);
                if(gm_0 >= 0.0)
                {
                    b_3 = m_1;
                    gb_1 = gm_0;
                }
                else
                {
                    a_3 = m_1;
                }
                r_3 = r_3 + int(1);
            }
            float3 back_0 = x_0 + ray_2 * b_3;
            if(gb_1 <= 0.5 + length(back_0) * 6.0 * 2.0 / size_3 + (b_3 - a_3))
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
        k_3 = k_3 + int(1);
    }
    return false;
}

struct EnvPick_0
{
    float3 dir_2;
    bool farLayer_0;
};

EnvPick_0 EnvParallaxPick_0(float3 pos_5, float3 ray_3, float3 probe_4, float4 boxMin_1, float4 boxMax_1, float4 farProbe_0, float hit_2, float free_2)
{
    EnvPick_0 pick_0;
    pick_0.dir_2 = ray_3;
    pick_0.farLayer_0 = false;
    if(hit_2 > 0.0)
    {
        float3 target_2 = pos_5 + ray_3 * hit_2 - probe_4;
        float len_2 = length(target_2);
        if(len_2 > 0.5)
        {
            pick_0.dir_2 = target_2 / len_2;
            return pick_0;
        }
    }
    if(int(boxMin_1.w + 0.5) != int(3))
    {
        pick_0.dir_2 = EnvProxyDirection_0(pos_5, ray_3, probe_4, boxMin_1, boxMax_1);
        return pick_0;
    }
    float3 crossing_1;
    bool _S95 = EnvDepthCrossing_0(pos_5, ray_3, probe_4, free_2, crossing_1);
    if(_S95)
    {
        pick_0.dir_2 = normalize(crossing_1);
        return pick_0;
    }
    float _S96 = farProbe_0.w;
    if(_S96 > 0.0)
    {
        pick_0.farLayer_0 = true;
        pick_0.dir_2 = EnvSphereDirection_0(pos_5, ray_3, farProbe_0.xyz, _S96);
    }
    return pick_0;
}

float EnvRoughnessMip_0(float roughness_7, float maxMip_0)
{
    return sqrt(saturate(roughness_7)) * maxMip_0;
}

float4 EnvSampleLayer_0(float3 dir_3, float level_3, bool farLayer_1)
{
    if(farLayer_1)
    {
        return tex14_0.SampleLevel(tex14Sampler_0, dir_3, level_3);
    }
    return tex10_0.SampleLevel(tex10Sampler_0, dir_3, level_3);
}

float3 EnvSampleStretched_0(float3 dir_4, float3 normal_2, float roughness_8, float stretch_5, float maxMip_1, bool farLayer_2)
{
    float2 lobe_0 = ReflectLobe_0(roughness_8, stretch_5);
    float _S97 = lobe_0.x;
    float level_4 = EnvRoughnessMip_0(_S97, maxMip_1);
    float3 axis_0 = normal_2 - dir_4 * dot(normal_2, dir_4);
    float len_3 = length(axis_0);
    bool _S98;
    if(stretch_5 <= 1.0)
    {
        _S98 = true;
    }
    else
    {
        _S98 = len_3 < 0.00000999999974738;
    }
    if(_S98)
    {
        return EnvSampleLayer_0(dir_4, level_4, farLayer_2).xyz;
    }
    float3 axis_1 = axis_0 / len_3;
    float _S99 = lobe_0.y;
    float _S100 = sqrt(max(_S99 * _S99 - _S97 * _S97, 0.0)) * 1.78999996185302734;
    float3 _S101 = float3(0.0, 0.0, 0.0);
    int t_7 = int(0);
    float3 sum_1 = _S101;
    float total_4 = 0.0;
    for(;;)
    {
        if(t_7 < int(4))
        {
        }
        else
        {
            break;
        }
        float3 tap_0 = normalize(dir_4 + axis_1 * (((float(t_7) + 0.5) / 4.0 * 2.0 - 1.0) * _S100));
        float w_3 = saturate(dot(tap_0, normal_2) / 0.05000000074505806);
        float3 sum_2 = sum_1 + EnvSampleLayer_0(tap_0, level_4, farLayer_2).xyz * w_3;
        float total_5 = total_4 + w_3;
        t_7 = t_7 + int(1);
        sum_1 = sum_2;
        total_4 = total_5;
    }
    if(total_4 <= 0.0)
    {
        return EnvSampleLayer_0(dir_4, level_4, farLayer_2).xyz;
    }
    return sum_1 / total_4;
}

struct EnvLightLobe_0
{
    float3 ray_4;
    float3 normal_3;
    float3 across_0;
    float3 along_0;
    float2 width2_0;
};

EnvLightLobe_0 MakeEnvLightLobe_0(float3 ray_5, float3 normal_4, float roughness_9, float stretch_6)
{
    float2 width_1 = ReflectLobe_0(max(roughness_9, 0.0020000000949949), stretch_6) * 2.0;
    EnvLightLobe_0 lobe_1;
    lobe_1.ray_4 = ray_5;
    lobe_1.normal_3 = normal_4;
    lobe_1.width2_0 = width_1 * width_1;
    float3 along_1 = normal_4 - ray_5 * dot(normal_4, ray_5);
    float len_4 = length(along_1);
    float3 along_2;
    if(len_4 < 0.00000999999974738)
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
        along_2 = along_1 / len_4;
    }
    lobe_1.along_0 = along_2;
    lobe_1.across_0 = cross(ray_5, along_2);
    return lobe_1;
}

float3 EnvLightReflection_0(EnvLightLobe_0 lobe_2, float3 pos_6, float3 probe_5, float4 light_0, float4 color_4)
{
    float3 _S102 = light_0.xyz;
    float3 toLight_0 = _S102 - pos_6;
    float distance_0 = length(toLight_0);
    if(distance_0 < 0.00999999977648258)
    {
        return float3(0.0, 0.0, 0.0);
    }
    float3 l_0 = toLight_0 / distance_0;
    float c_4 = dot(l_0, lobe_2.ray_4);
    float horizon_0 = saturate(dot(l_0, lobe_2.normal_3) / 0.05000000074505806);
    bool _S103;
    if(c_4 < 0.00100000004749745)
    {
        _S103 = true;
    }
    else
    {
        _S103 = horizon_0 <= 0.0;
    }
    if(_S103)
    {
        return float3(0.0, 0.0, 0.0);
    }
    float angle_1 = atan(light_0.w / max(distance_0, 5.0));
    float angle2_0 = angle_1 * angle_1;
    float2 width2_1 = lobe_2.width2_0 + angle2_0;
    float2 offset_0 = float2(dot(l_0, lobe_2.across_0), dot(l_0, lobe_2.along_0)) / c_4;
    float _S104 = offset_0.x;
    float _S105 = width2_1.x;
    float _S106 = offset_0.y;
    float _S107 = width2_1.y;
    float q_2 = 1.0 + _S104 * _S104 / _S105 + _S106 * _S106 / _S107;
    float3 radiance_0 = color_4.xyz * (angle2_0 * horizon_0 / (sqrt(_S105 * _S107) * q_2 * q_2 * c_4 * c_4 * c_4));
    if(max(radiance_0.x, max(radiance_0.y, radiance_0.z)) < 0.00009999999747379)
    {
        return float3(0.0, 0.0, 0.0);
    }
    float3 fromProbe_0 = _S102 - probe_5;
    float probeDistance_0 = length(fromProbe_0);
    float3 radiance_1;
    if(probeDistance_0 > 0.00999999977648258)
    {
        radiance_1 = radiance_0 * saturate((tex10_0.SampleLevel(tex10Sampler_0, EnvCubeDirection_0(fromProbe_0 / probeDistance_0), 0.0).w - probeDistance_0) / max(color_4.w, 0.00999999977648258) + 1.0);
    }
    else
    {
        radiance_1 = radiance_0;
    }
    return radiance_1;
}

float3 SsrBlendPremultiplied_0(float3 env_0, float4 ssr_0, SsrSource_0 s_8)
{
    if(s_8.fade_0.z > 0.5)
    {
        return ssr_0.xyz;
    }
    return env_0 * (1.0 - ssr_0.w) + ssr_0.xyz;
}

struct VSOut_0
{
    float4 pos_7 : SV_Position;
    float2 uv_2 : TEXCOORD0;
};

float4 PSReflect(VSOut_0 i_2) : SV_TARGET
{
    float4 g1_3 = tex1_0.Sample(tex1Sampler_0, i_2.uv_2);
    int encoded_2 = int(g1_3.w + 0.5);
    if((encoded_2 & int(3)) != int(1))
    {
        return float4(0.0, 0.0, 0.0, 0.0);
    }
    ReflectSurface_0 surface_0 = DecodeReflectSurface_0(tex0_0.Sample(tex0Sampler_0, i_2.uv_2), g1_3, encoded_2, DeferredReflect_0.gPaint_0, DeferredReflect_0.gWet_0, DeferredReflect_0.gPuddle_0, DeferredReflect_0.gStretch_0);
    if(surface_0.strength_0 <= 0.0)
    {
        return float4(0.0, 0.0, 0.0, 0.0);
    }
    float3 pos_8 = ReflectViewPosition_0(i_2.uv_2, tex3_0.Sample(tex3Sampler_0, i_2.uv_2));
    float3 normal_5 = GBufferNormal_0(g1_3);
    float3 toEye_0 = normalize(- pos_8);
    float weight_5 = surface_0.strength_0 * EnvBrdfWeight_0(surface_0.f0_0, dot(normal_5, toEye_0), surface_0.roughness_0);
    float3 viewRay_0 = reflect(- toEye_0, normal_5);
    float3 ray_6 = normalize(ViewToWorldDirection_0(viewRay_0));
    float3 world_1 = ViewToWorldDirection_0(pos_8) + DeferredReflect_0.gViewToWorld_0[int(3)].xyz;
    float4 _S108 = float4(0.0, 0.0, 0.0, 0.0);
    float hitTravel_0;
    float free_3;
    float4 ssr_1;
    if(surface_0.screen_0)
    {
        float2 _S109 = i_2.pos_7.xy;
        float jitter_3 = SsrJitter_0(_S109);
        float share_1 = SsrBlurShare_0(surface_0.roughness_0, DeferredReflect_0.gSsrBlur_0);
        if(share_1 < 1.0)
        {
            SsrHit_0 hit_3 = SsrMarch_0(SsrOriginBias_0(pos_8, normal_5), viewRay_0, surface_0.roughness_0, jitter_3, DeferredReflect_0.gSsr_0);
            float4 sharp_0 = SsrHitColor_0(hit_3, surface_0.roughness_0, surface_0.stretch_0, jitter_3, DeferredReflect_0.gSsr_0);
            float _S110 = sharp_0.w;
            float4 _S111 = float4(sharp_0.xyz * _S110, _S110) * (1.0 - share_1);
            hitTravel_0 = hit_3.travel_0;
            free_3 = hit_3.free_0;
            ssr_1 = _S111;
        }
        else
        {
            float2 texel_1 = floor(_S109 / DeferredReflect_0.gSsrBlur_0.z) + 0.5;
            int3 _S112 = int3(int(texel_1.x), int(texel_1.y), int(0));
            float found_0 = tex12_0.Load(_S112).w;
            float3 info_0 = tex13_0.Load(_S112).xyz;
            if(found_0 > 0.05000000074505806)
            {
                hitTravel_0 = info_0.y / found_0 * DeferredReflect_0.gSsr_0.params_0.z;
            }
            else
            {
                hitTravel_0 = 0.0;
            }
            float _S113 = info_0.z;
            free_3 = _S113 * _S113 * DeferredReflect_0.gSsr_0.params_0.z;
            ssr_1 = _S108;
        }
        if(share_1 > 0.0)
        {
            ssr_1 = ssr_1 + SsrGather_0(_S109, pos_8, normal_5, (encoded_2 & int(1024)) != int(0), surface_0.roughness_0, surface_0.stretch_0, jitter_3, DeferredReflect_0.gSsrBlur_0, DeferredReflect_0.gSsr_0) * share_1;
        }
    }
    else
    {
        hitTravel_0 = 0.0;
        free_3 = 0.0;
        ssr_1 = _S108;
    }
    EnvPick_0 pick_1;
    if(surface_0.coat_0)
    {
        pick_1.dir_2 = ray_6;
        pick_1.farLayer_0 = false;
    }
    else
    {
        pick_1 = EnvParallaxPick_0(world_1, ray_6, DeferredReflect_0.gProbe_0.xyz, DeferredReflect_0.gBoxMin_0, DeferredReflect_0.gBoxMax_0, DeferredReflect_0.gFarProbe_0, hitTravel_0, free_3);
    }
    float3 surfaceNormal_0 = ViewToWorldDirection_0(normal_5);
    float3 _S114 = EnvSampleStretched_0(EnvCubeDirection_0(pick_1.dir_2), EnvCubeDirection_0(surfaceNormal_0), surface_0.roughness_0, surface_0.stretch_0, DeferredReflect_0.gProbe_0.w, pick_1.farLayer_0);
    float3 env_1;
    if(EnvReflectLights_0.gEnvLightCount_0.x > int(0))
    {
        EnvLightLobe_0 _S115 = MakeEnvLightLobe_0(ray_6, surfaceNormal_0, surface_0.roughness_0, surface_0.stretch_0);
        int k_4 = int(0);
        env_1 = _S114;
        for(;;)
        {
            if(k_4 < int(32))
            {
            }
            else
            {
                break;
            }
            if(k_4 >= EnvReflectLights_0.gEnvLightCount_0.x)
            {
                break;
            }
            float3 env_2 = env_1 + EnvLightReflection_0(_S115, world_1, DeferredReflect_0.gProbe_0.xyz, EnvReflectLights_0.gEnvLights_0[k_4], EnvReflectLights_0.gEnvLightColors_0[k_4]);
            k_4 = k_4 + int(1);
            env_1 = env_2;
        }
    }
    else
    {
        env_1 = _S114;
    }
    float _S116 = weight_5 * tex2_0.Sample(tex2Sampler_0, i_2.uv_2).w;
    float3 _S117 = SsrBlendPremultiplied_0(env_1, ssr_1, DeferredReflect_0.gSsr_0) * _S116;
    if(surface_0.coat_0)
    {
        hitTravel_0 = _S116;
    }
    else
    {
        hitTravel_0 = 0.0;
    }
    return float4(_S117, hitTravel_0);
}

