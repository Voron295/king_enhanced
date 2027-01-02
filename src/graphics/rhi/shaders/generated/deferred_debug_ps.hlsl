// Сгенерировано tools/shaders/build_shaders.py из DeferredDebug.slang (PSDebugView), не править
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

struct SLANG_ParameterGroup_DeferredDebug_0
{
    float4 gGrid_0;
    int4 gGridSize_0;
    float4 gDepth_0;
    float4 gViewport_0;
    float4 gClusters_0;
    int4  gTiles_0[int(21)];
    float4 gShadow_0;
    float4  gShadowRect_0[int(16)];
    float4  gShadowRange_0[int(16)];
    float4 gProjection_0;
    float4 gEnv_0;
    float4  gViewToWorld_0[int(4)];
    float4 gPaint_0;
    float4 gWet_0;
    float4 gPuddle_0;
    float4 gStretch_0;
    SsrSource_0 gSsr_0;
    float4 gSsrBlur_0;
    float4 gTonemap_0;
};

cbuffer DeferredDebug_0 : register(b0)
{
    SLANG_ParameterGroup_DeferredDebug_0 DeferredDebug_0;
}
Texture2D<float4 > tex0_0 : register(t0);

SamplerState tex0Sampler_0 : register(s0);

Texture2D<float4 > tex1_0 : register(t1);

SamplerState tex1Sampler_0 : register(s1);

Texture2D<float4 > tex2_0 : register(t2);

SamplerState tex2Sampler_0 : register(s2);

Texture2D<float > tex3_0 : register(t3);

SamplerState tex3Sampler_0 : register(s3);

Texture2D<uint > tex5_0 : register(t5);

Texture2D<float > tex6_0 : register(t6);

SamplerState tex6Sampler_0 : register(s6);

Texture2DArray<float4 > tex7_0 : register(t7);

SamplerState tex7Sampler_0 : register(s7);

TextureCube<float4 > tex14_0 : register(t14);

SamplerState tex14Sampler_0 : register(s14);

TextureCube<float4 > tex10_0 : register(t10);

SamplerState tex10Sampler_0 : register(s10);

Texture2D<float4 > tex11_0 : register(t11);

SamplerState tex11Sampler_0 : register(s11);

Texture2D<float4 > tex12_0 : register(t12);

SamplerState tex12Sampler_0 : register(s12);

Texture2D<float4 > tex13_0 : register(t13);

SamplerState tex13Sampler_0 : register(s13);

Texture2D<float4 > tex4_0 : register(t4);

SamplerState tex4Sampler_0 : register(s4);

float3 LinearToSrgb_0(float3 c_0)
{
    float3 _S1 = saturate(c_0);
    float3 low_0 = _S1 * 12.92000007629394531;
    float3 high_0 = 1.0549999475479126 * pow(_S1, (float3)0.4166666567325592) - 0.05499999970197678;
    float _S2;
    if(_S1.x <= 0.00313080009073019)
    {
        _S2 = low_0.x;
    }
    else
    {
        _S2 = high_0.x;
    }
    float _S3;
    if(_S1.y <= 0.00313080009073019)
    {
        _S3 = low_0.y;
    }
    else
    {
        _S3 = high_0.y;
    }
    float _S4;
    if(_S1.z <= 0.00313080009073019)
    {
        _S4 = low_0.z;
    }
    else
    {
        _S4 = high_0.z;
    }
    return float3(_S2, _S3, _S4);
}

float3 Gray_0(float v_0)
{
    return float3(v_0, v_0, v_0);
}

float3 DecodeUpOctahedron_0(float2 e_0)
{
    float _S5 = e_0.x;
    float _S6 = e_0.y;
    float _S7 = 1.0 - abs(_S5) - abs(_S6);
    float3 n_0 = float3(_S5, _S6, _S7);
    if(_S7 < 0.0)
    {
        float2 _S8 = 1.0 - abs(n_0.yx);
        float _S9;
        if(n_0.x >= 0.0)
        {
            _S9 = 1.0;
        }
        else
        {
            _S9 = -1.0;
        }
        float _S10;
        if(n_0.y >= 0.0)
        {
            _S10 = 1.0;
        }
        else
        {
            _S10 = -1.0;
        }
        n_0.xy = _S8 * float2(_S9, _S10);
    }
    return normalize(n_0.xzy);
}

float3 DecodeOctahedron_0(float2 e_1)
{
    float2 _S11 = e_1 * 2.0 - 1.0;
    float _S12 = _S11.x;
    float _S13 = _S11.y;
    float _S14 = 1.0 - abs(_S12) - abs(_S13);
    float3 n_1 = float3(_S12, _S13, _S14);
    if(_S14 < 0.0)
    {
        float2 _S15 = 1.0 - abs(n_1.yx);
        float _S16;
        if(n_1.x >= 0.0)
        {
            _S16 = 1.0;
        }
        else
        {
            _S16 = -1.0;
        }
        float _S17;
        if(n_1.y >= 0.0)
        {
            _S17 = 1.0;
        }
        else
        {
            _S17 = -1.0;
        }
        n_1.xy = _S15 * float2(_S16, _S17);
    }
    return normalize(n_1);
}

float3 GBufferNormal_0(float4 g1_0)
{
    float3 _S18;
    if(g1_0.z >= 1.5)
    {
        _S18 = DecodeUpOctahedron_0(g1_0.xy);
    }
    else
    {
        _S18 = DecodeOctahedron_0(g1_0.xy);
    }
    return _S18;
}

float GBufferPowerCode_0(float stored_0)
{
    if(stored_0 >= 1.5)
    {
        return stored_0 - 2.0;
    }
    float _S19;
    if(stored_0 < 0.0)
    {
        _S19 = -1.0 - stored_0;
    }
    else
    {
        _S19 = stored_0;
    }
    return _S19;
}

float3 IndexColor_0(int n_2)
{
    float3 rgb_0 = saturate(abs(frac(frac(float(n_2) * 0.6180340051651001) + float3(0.0, 0.66666668653488159, 0.3333333432674408)) * 6.0 - 3.0) - 1.0);
    float _S20;
    if((n_2 & int(1)) != int(0))
    {
        _S20 = 1.0;
    }
    else
    {
        _S20 = 0.60000002384185791;
    }
    return rgb_0 * _S20;
}

int2 ClusterCell_0(float2 local_0, float z_0, float4 clusters_0)
{
    return int2(clamp(int(local_0.y * 9.0), int(0), int(8)) * int(16) + clamp(int(local_0.x * 16.0), int(0), int(15)), clamp(int(floor(log(max(z_0, 9.99999997475242708e-07) / clusters_0.y) * clusters_0.x)), int(0), int(23)));
}

float3 ClusterColor_0(float2 uv_0, bool sky_0)
{
    if(sky_0)
    {
        return Gray_0(0.0);
    }
    int2 cell_0 = ClusterCell_0((uv_0 * DeferredDebug_0.gClusters_0.zw - DeferredDebug_0.gViewport_0.xy) * DeferredDebug_0.gViewport_0.zw, DeferredDebug_0.gDepth_0.y / (tex3_0.Sample(tex3Sampler_0, uv_0) - DeferredDebug_0.gDepth_0.x), DeferredDebug_0.gClusters_0);
    uint count_0 = tex5_0.Load(int3(cell_0.x, cell_0.y, int(0))) & 4095U;
    if(count_0 == 0U)
    {
        return Gray_0(0.0);
    }
    if(count_0 >= 256U)
    {
        return float3(1.0, 0.0, 1.0);
    }
    float t_0 = saturate(float(count_0) / 32.0);
    float3 _S21;
    if(t_0 < 0.5)
    {
        _S21 = lerp(float3(0.0, 0.20000000298023224, 1.0), float3(0.0, 1.0, 0.20000000298023224), (float3)(t_0 * 2.0));
    }
    else
    {
        _S21 = lerp(float3(0.0, 1.0, 0.20000000298023224), float3(1.0, 0.0, 0.0), (float3)(t_0 * 2.0 - 1.0));
    }
    return _S21;
}

float3 ShadowAtlasColor_0(float2 uv_1)
{
    if(DeferredDebug_0.gShadow_0.x <= 0.0)
    {
        return Gray_0(0.10000000149011612);
    }
    float aspect_0 = DeferredDebug_0.gClusters_0.z / max(DeferredDebug_0.gClusters_0.w, 1.0);
    float2 p_0 = uv_1;
    if(aspect_0 > 1.0)
    {
        p_0[int(0)] = (uv_1.x - 0.5) * aspect_0 + 0.5;
    }
    else
    {
        p_0[int(1)] = (uv_1.y - 0.5) / aspect_0 + 0.5;
    }
    bool _S22;
    if(p_0.x < 0.0)
    {
        _S22 = true;
    }
    else
    {
        _S22 = p_0.y < 0.0;
    }
    if(_S22)
    {
        _S22 = true;
    }
    else
    {
        _S22 = p_0.x > 1.0;
    }
    if(_S22)
    {
        _S22 = true;
    }
    else
    {
        _S22 = p_0.y > 1.0;
    }
    if(_S22)
    {
        return Gray_0(0.0);
    }
    float2 cell_1 = frac(p_0 * 4.0);
    float border_0 = 6.0 / max(DeferredDebug_0.gGrid_0.z * min(DeferredDebug_0.gClusters_0.z, DeferredDebug_0.gClusters_0.w), 1.0);
    if(cell_1.x < border_0)
    {
        _S22 = true;
    }
    else
    {
        _S22 = cell_1.y < border_0;
    }
    if(_S22)
    {
        return float3(0.5, 0.5, 0.5);
    }
    float d_0 = tex6_0.Sample(tex6Sampler_0, p_0);
    int v_1 = int(0);
    float3 _S23 = float3(0.0, 0.0, 0.25);
    bool _S24 = d_0 < 1.0;
    bool _S25 = d_0 >= 1.0;
    float3 _S26 = float3(0.34999999403953552, 0.0, 0.0);
    for(;;)
    {
        if(v_1 < int(16))
        {
        }
        else
        {
            break;
        }
        if(v_1 >= int(DeferredDebug_0.gShadow_0.y))
        {
            break;
        }
        float4 rect_0 = DeferredDebug_0.gShadowRect_0[v_1];
        if(p_0.x >= DeferredDebug_0.gShadowRect_0[v_1].x)
        {
            _S22 = p_0.y >= rect_0.y;
        }
        else
        {
            _S22 = false;
        }
        bool _S27;
        if(_S22)
        {
            _S27 = p_0.x <= rect_0.z;
        }
        else
        {
            _S27 = false;
        }
        bool _S28;
        if(_S27)
        {
            _S28 = p_0.y <= rect_0.w;
        }
        else
        {
            _S28 = false;
        }
        if(_S28)
        {
            if(_S25)
            {
                return _S26;
            }
            float n_3 = DeferredDebug_0.gShadowRange_0[v_1].x;
            float f_0 = DeferredDebug_0.gShadowRange_0[v_1].y;
            float _S29 = f_0 - n_3;
            return Gray_0(sqrt(saturate((n_3 * f_0 / (f_0 - d_0 * _S29) - n_3) / max(_S29, 0.00009999999747379))));
        }
        v_1 = v_1 + int(1);
    }
    float _S30;
    if(_S24)
    {
        _S30 = 0.20000000298023224;
    }
    else
    {
        _S30 = 0.0;
    }
    return _S23 + Gray_0(_S30);
}

float2 TileSquare_0(float2 uv_2)
{
    float aspect_1 = DeferredDebug_0.gClusters_0.z / max(DeferredDebug_0.gClusters_0.w, 1.0);
    float2 p_1 = uv_2;
    if(aspect_1 > 1.0)
    {
        p_1[int(0)] = (uv_2.x - 0.5) * aspect_1 + 0.5;
    }
    else
    {
        p_1[int(1)] = (uv_2.y - 0.5) / aspect_1 + 0.5;
    }
    bool _S31;
    if(p_1.x < 0.0)
    {
        _S31 = true;
    }
    else
    {
        _S31 = p_1.y < 0.0;
    }
    if(_S31)
    {
        _S31 = true;
    }
    else
    {
        _S31 = p_1.x > 1.0;
    }
    if(_S31)
    {
        _S31 = true;
    }
    else
    {
        _S31 = p_1.y > 1.0;
    }
    if(_S31)
    {
        return float2(-1.0, -1.0);
    }
    return p_1;
}

float3 ShadowCascadesColor_0(float2 uv_3)
{
    int layers_0 = int(DeferredDebug_0.gShadow_0.w + 0.5);
    float2 p_2 = TileSquare_0(uv_3);
    bool _S32 = layers_0 <= int(0);
    bool _S33;
    if(_S32)
    {
        _S33 = true;
    }
    else
    {
        _S33 = p_2.x < 0.0;
    }
    if(_S33)
    {
        float _S34;
        if(_S32)
        {
            _S34 = 0.10000000149011612;
        }
        else
        {
            _S34 = 0.0;
        }
        return Gray_0(_S34);
    }
    float2 grid_0 = p_2 * 2.0;
    int layer_0 = int(floor(grid_0.y)) * int(2) + int(floor(grid_0.x));
    float2 cell_2 = frac(grid_0);
    float border_1 = 4.0 / max(DeferredDebug_0.gGrid_0.z * min(DeferredDebug_0.gClusters_0.z, DeferredDebug_0.gClusters_0.w), 1.0);
    if(cell_2.x < border_1)
    {
        _S33 = true;
    }
    else
    {
        _S33 = cell_2.y < border_1;
    }
    if(_S33)
    {
        return float3(0.5, 0.5, 0.5);
    }
    if(layer_0 >= layers_0)
    {
        return Gray_0(0.15000000596046448);
    }
    float d_1 = tex7_0.Sample(tex7Sampler_0, float3(cell_2, float(layer_0))).x;
    float3 _S35;
    if(d_1 >= 1.0)
    {
        _S35 = float3(0.34999999403953552, 0.0, 0.0);
    }
    else
    {
        _S35 = Gray_0(sqrt(saturate(d_1)));
    }
    return _S35;
}

float3 EnvFaceDirection_0(int face_0, float2 st_0)
{
    float3 _S36 = float3(1.0, 0.0, 0.0);
    float3 _S37 = float3(0.0, 1.0, 0.0);
    float3 _S38 = float3(0.0, 0.0, 1.0);
    float3 forward_0;
    float3 right_0;
    float3 up_0;
    if(face_0 == int(0))
    {
        float3 _S39 = float3(0.0, 0.0, -1.0);
        forward_0 = _S36;
        right_0 = _S39;
        up_0 = _S37;
    }
    else
    {
        if(face_0 == int(1))
        {
            forward_0 = float3(-1.0, 0.0, 0.0);
            right_0 = _S38;
            up_0 = _S37;
        }
        else
        {
            if(face_0 == int(2))
            {
                float3 _S40 = float3(0.0, 0.0, -1.0);
                forward_0 = _S37;
                right_0 = _S36;
                up_0 = _S40;
            }
            else
            {
                if(face_0 == int(3))
                {
                    forward_0 = float3(0.0, -1.0, 0.0);
                    right_0 = _S36;
                    up_0 = _S38;
                }
                else
                {
                    if(face_0 == int(5))
                    {
                        float3 _S41 = float3(-1.0, 0.0, 0.0);
                        forward_0 = float3(0.0, 0.0, -1.0);
                        right_0 = _S41;
                    }
                    else
                    {
                        forward_0 = _S38;
                        right_0 = _S36;
                    }
                    up_0 = _S37;
                }
            }
        }
    }
    return forward_0 + right_0 * st_0.x + up_0 * st_0.y;
}

float4 EnvSampleLayer_0(float3 dir_0, float level_0, bool farLayer_0)
{
    if(farLayer_0)
    {
        return tex14_0.SampleLevel(tex14Sampler_0, dir_0, level_0);
    }
    return tex10_0.SampleLevel(tex10Sampler_0, dir_0, level_0);
}

float3 CompressHighlights_0(float3 color_0, float start_0, float desaturation_0)
{
    float peak_0 = max(color_0.x, max(color_0.y, color_0.z));
    if(peak_0 <= start_0)
    {
        return color_0;
    }
    float range_0 = 1.0 - start_0;
    float compressed_0 = 1.0 - range_0 * range_0 / max(peak_0 - start_0 + range_0, 9.99999997475242708e-07);
    return lerp(color_0 * (compressed_0 / peak_0), float3(compressed_0, compressed_0, compressed_0), (float3)(1.0 - 1.0 / (desaturation_0 * (peak_0 - compressed_0) + 1.0)));
}

float3 ResolveLinear_0(float3 color_1, float4 tonemap_0)
{
    return LinearToSrgb_0(CompressHighlights_0(max(color_1, (float3)0.0) * tonemap_0.x, tonemap_0.y, tonemap_0.z));
}

float3 EnvColor_0(float3 cubeDirection_0, float mip_0, bool farLayer_1)
{
    return ResolveLinear_0(EnvSampleLayer_0(cubeDirection_0, mip_0, farLayer_1).xyz, DeferredDebug_0.gTonemap_0);
}

float3 EnvCrossColor_0(float2 uv_4, bool farLayer_2)
{
    float2 p_3 = TileSquare_0(uv_4);
    bool present_0;
    if(DeferredDebug_0.gEnv_0.x > 0.0)
    {
        if(!farLayer_2)
        {
            present_0 = true;
        }
        else
        {
            present_0 = DeferredDebug_0.gEnv_0.w > 0.0;
        }
    }
    else
    {
        present_0 = false;
    }
    bool _S42;
    if(!present_0)
    {
        _S42 = true;
    }
    else
    {
        _S42 = p_3.x < 0.0;
    }
    if(_S42)
    {
        float _S43;
        if(!present_0)
        {
            _S43 = 0.10000000149011612;
        }
        else
        {
            _S43 = 0.0;
        }
        return Gray_0(_S43);
    }
    float _S44 = p_3.x * 4.0;
    float _S45 = p_3.y * 4.0 - 0.5;
    float2 grid_1 = float2(_S44, _S45);
    int column_0 = int(floor(_S44));
    int row_0 = int(floor(_S45));
    int face_1;
    if(row_0 == int(1))
    {
        if(column_0 == int(0))
        {
            face_1 = int(1);
        }
        else
        {
            if(column_0 == int(1))
            {
                face_1 = int(4);
            }
            else
            {
                if(column_0 == int(2))
                {
                    face_1 = int(0);
                }
                else
                {
                    face_1 = int(5);
                }
            }
        }
    }
    else
    {
        bool _S46 = column_0 == int(1);
        if(_S46)
        {
            present_0 = row_0 == int(0);
        }
        else
        {
            present_0 = false;
        }
        if(present_0)
        {
            face_1 = int(2);
        }
        else
        {
            if(_S46)
            {
                present_0 = row_0 == int(2);
            }
            else
            {
                present_0 = false;
            }
            if(present_0)
            {
                face_1 = int(3);
            }
            else
            {
                face_1 = int(-1);
            }
        }
    }
    if(face_1 < int(0))
    {
        present_0 = true;
    }
    else
    {
        present_0 = _S45 < 0.0;
    }
    if(present_0)
    {
        return Gray_0(0.05000000074505806);
    }
    float2 cell_3 = frac(grid_1);
    return EnvColor_0(EnvFaceDirection_0(face_1, float2(cell_3.x * 2.0 - 1.0, 1.0 - cell_3.y * 2.0)), DeferredDebug_0.gEnv_0.y, farLayer_2);
}

float3 EnvCubeDirection_0(float3 world_0)
{
    return float3(world_0.x, world_0.z, world_0.y);
}

float3 MirrorBallColor_0(float2 uv_5)
{
    float2 p_4 = TileSquare_0(uv_5);
    bool _S47;
    if(DeferredDebug_0.gEnv_0.x <= 0.0)
    {
        _S47 = true;
    }
    else
    {
        _S47 = p_4.x < 0.0;
    }
    if(_S47)
    {
        float _S48;
        if(DeferredDebug_0.gEnv_0.x <= 0.0)
        {
            _S48 = 0.10000000149011612;
        }
        else
        {
            _S48 = 0.0;
        }
        return Gray_0(_S48);
    }
    float2 disk_0 = float2(p_4.x * 2.0 - 1.0, 1.0 - p_4.y * 2.0);
    float rr_0 = dot(disk_0, disk_0);
    if(rr_0 > 1.0)
    {
        return Gray_0(0.15000000596046448);
    }
    float3 ray_0 = reflect(float3(0.0, 0.0, 1.0), float3(disk_0, - sqrt(1.0 - rr_0)));
    return EnvColor_0(EnvCubeDirection_0(normalize(ray_0.x * DeferredDebug_0.gViewToWorld_0[int(0)].xyz + ray_0.y * DeferredDebug_0.gViewToWorld_0[int(1)].xyz + ray_0.z * DeferredDebug_0.gViewToWorld_0[int(2)].xyz)), DeferredDebug_0.gEnv_0.y, false);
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

ReflectSurface_0 DecodeReflectSurface_0(float4 g0_0, float4 g1_1, int encoded_0, float4 paint_0, float4 wet_0, float4 puddle_0, float4 stretch_1)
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
        float _S49 = wet_0.z;
        if(_S49 <= 0.0)
        {
            return r_0;
        }
        bool puddles_0 = puddle_0.x > 0.5;
        float mask_0;
        if(puddles_0)
        {
            mask_0 = saturate(GBufferPowerCode_0(g1_1.z));
        }
        else
        {
            mask_0 = 0.0;
        }
        r_0.strength_0 = lerp(saturate(g0_0.w * wet_0.x), puddle_0.w, mask_0) * wet_0.w;
        r_0.f0_0 = wet_0.y;
        float _S50;
        if(puddles_0)
        {
            _S50 = lerp(puddle_0.y, puddle_0.z, mask_0);
        }
        else
        {
            _S50 = EnvRoughness_0(_S49);
        }
        r_0.roughness_0 = _S50;
        r_0.stretch_0 = lerp(stretch_1.x, 1.0, mask_0);
        r_0.screen_0 = true;
    }
    else
    {
        float _S51 = paint_0.x;
        bool _S52;
        if(_S51 > 0.0)
        {
            _S52 = g1_1.z >= 0.0;
        }
        else
        {
            _S52 = false;
        }
        if(_S52)
        {
            r_0.strength_0 = g0_0.w;
            r_0.f0_0 = _S51;
            r_0.roughness_0 = paint_0.z;
            r_0.screen_0 = paint_0.y > 0.5;
            r_0.coat_0 = true;
        }
    }
    return r_0;
}

float3 DebugViewPosition_0(float2 uv_6)
{
    float z_1 = DeferredDebug_0.gDepth_0.y / (tex3_0.Sample(tex3Sampler_0, uv_6) - DeferredDebug_0.gDepth_0.x);
    float2 ndc_0 = (uv_6 * DeferredDebug_0.gClusters_0.zw - DeferredDebug_0.gViewport_0.xy) * DeferredDebug_0.gViewport_0.zw * 2.0 - 1.0;
    return float3((ndc_0.x - DeferredDebug_0.gProjection_0.z) * z_1 / DeferredDebug_0.gProjection_0.x, (- ndc_0.y - DeferredDebug_0.gProjection_0.w) * z_1 / DeferredDebug_0.gProjection_0.y, z_1);
}

float EnvBrdfWeight_0(float f0_1, float cosTheta_0, float roughness_1)
{
    float4 r_1 = sqrt(saturate(roughness_1)) * float4(-1.0, -0.02749999985098839, -0.57200002670288086, 0.02199999988079071) + float4(1.0, 0.04250000044703484, 1.03999996185302734, -0.03999999910593033);
    float _S53 = r_1.x;
    float2 ab_0 = float2(-1.03999996185302734, 1.03999996185302734) * (min(_S53 * _S53, (exp2((-9.27999973297119141 * saturate(cosTheta_0))))) * _S53 + r_1.y) + r_1.zw;
    return f0_1 * ab_0.x + ab_0.y;
}

float3 ReflectionWeightColor_0(float2 uv_7, float4 g0_1, float4 g1_2, int encoded_1)
{
    ReflectSurface_0 surface_0 = DecodeReflectSurface_0(g0_1, g1_2, encoded_1, DeferredDebug_0.gPaint_0, DeferredDebug_0.gWet_0, DeferredDebug_0.gPuddle_0, DeferredDebug_0.gStretch_0);
    if(surface_0.strength_0 <= 0.0)
    {
        return Gray_0(0.0);
    }
    float v_2 = sqrt(saturate(surface_0.strength_0 * EnvBrdfWeight_0(surface_0.f0_0, dot(GBufferNormal_0(g1_2), normalize(- DebugViewPosition_0(uv_7))), surface_0.roughness_0)));
    float3 _S54;
    if((encoded_1 & int(1024)) != int(0))
    {
        _S54 = float3(0.20000000298023224, 0.60000002384185791, 1.0) * v_2;
    }
    else
    {
        _S54 = float3(1.0, 0.60000002384185791, 0.20000000298023224) * v_2;
    }
    return _S54;
}

float3 SsrOriginBias_0(float3 pos_0, float3 normal_0)
{
    return pos_0 + normal_0 * (0.01999999955296516 + 0.0020000000949949 * abs(pos_0.z));
}

float SsrJitter_0(float2 pixel_0)
{
    return frac(52.98291778564453125 * frac(dot(floor(pixel_0), float2(0.06711056083440781, 0.00583714991807938))));
}

float3 SsrProject_0(float3 p_5, SsrSource_0 s_0)
{
    float _S55 = p_5.z;
    return float3((float2(p_5.x * s_0.projection_0.x / _S55 + s_0.projection_0.z, - (p_5.y * s_0.projection_0.y / _S55 + s_0.projection_0.w)) * 0.5 + 0.5) / s_0.viewport_0.zw + s_0.viewport_0.xy, 1.0 / _S55);
}

float SsrClipSegment_0(float2 h0_0, float2 d_2, float2 lo_0, float2 hi_0)
{
    float _S56 = d_2.x;
    float t_1;
    if(_S56 > 0.0)
    {
        t_1 = min(1.0, (hi_0.x - h0_0.x) / _S56);
    }
    else
    {
        if(_S56 < 0.0)
        {
            t_1 = min(1.0, (lo_0.x - h0_0.x) / _S56);
        }
        else
        {
            t_1 = 1.0;
        }
    }
    float _S57 = d_2.y;
    if(_S57 > 0.0)
    {
        t_1 = min(t_1, (hi_0.y - h0_0.y) / _S57);
    }
    else
    {
        if(_S57 < 0.0)
        {
            t_1 = min(t_1, (lo_0.y - h0_0.y) / _S57);
        }
    }
    return max(t_1, 0.0);
}

float SsrSceneDepth_0(float2 px_0)
{
    return tex11_0.Load(int3(int(px_0.x), int(px_0.y), int(0))).w;
}

float SsrSceneDepthSmooth_0(float2 px_1)
{
    float2 _S58 = px_1 - 0.5;
    float2 base_0 = floor(_S58);
    float2 f_1 = _S58 - base_0;
    float2 c_1 = base_0 + 0.5;
    float _S59 = f_1.x;
    return lerp(lerp(SsrSceneDepth_0(c_1), SsrSceneDepth_0(c_1 + float2(1.0, 0.0)), _S59), lerp(SsrSceneDepth_0(c_1 + float2(0.0, 1.0)), SsrSceneDepth_0(c_1 + float2(1.0, 1.0)), _S59), f_1.y);
}

float SsrTravel_0(float3 origin_0, float3 end_0, float h0z_0, float h1z_0, float t_2, float len_0)
{
    float z_2 = 1.0 / lerp(h0z_0, h1z_0, t_2);
    float _S60 = origin_0.z;
    float _S61 = end_0.z - _S60;
    float _S62;
    if(abs(_S61) > 0.00009999999747379)
    {
        _S62 = saturate((z_2 - _S60) / _S61);
    }
    else
    {
        _S62 = t_2;
    }
    return _S62 * len_0;
}

struct SsrHit_0
{
    float2 px_2;
    float z_3;
    float travel_0;
    float confidence_0;
    float free_0;
};

SsrHit_0 SsrMarch_0(float3 origin_1, float3 dir_1, float roughness_2, float jitter_0, SsrSource_0 s_1)
{
    SsrHit_0 miss_0;
    miss_0.px_2 = float2(0.0, 0.0);
    miss_0.z_3 = 0.0;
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
        front_0 = roughness_2 >= s_1.params_0.w;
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
    float _S63 = dir_1.z;
    float len_1;
    if(_S63 < 0.0)
    {
        len_1 = min(maxDistance_0, (origin_1.z - 0.05000000074505806) / - _S63);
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
    float3 h0_1 = SsrProject_0(origin_1, s_1);
    float3 h1_0 = SsrProject_0(end_1, s_1);
    float2 lo_1 = s_1.viewport_0.xy;
    float2 _S64 = s_1.viewport_0.zw;
    float2 hi_1 = lo_1 + 1.0 / _S64 - 1.0;
    float2 _S65 = h1_0.xy;
    float2 _S66 = h0_1.xy;
    float2 d_3 = _S65 - _S66;
    float span_0 = length(d_3);
    float tMax_0 = SsrClipSegment_0(_S66, d_3, lo_1, hi_1);
    if(span_0 * tMax_0 < 1.5)
    {
        return miss_0;
    }
    float edgeFade_0;
    float hitT_0;
    int _S67 = clamp(int(s_1.params_0.x), int(1), int(64));
    float _S68 = origin_1.z;
    float prevScene_0 = -1.0;
    front_0 = true;
    bool probed_0 = false;
    float prevZ_0 = _S68;
    float prevT_0 = 0.0;
    bool clear_0 = true;
    float freeT_0 = 0.0;
    int i_0 = int(0);
    int k_0 = int(0);
    float _S69 = h0_1.z;
    float _S70 = h1_0.z;
    float _S71 = s_1.fade_0.x;
    bool _S72 = _S71 > 0.0;
    float _S73 = float(_S67);
    float _S74 = _S63 + 0.34999999403953552;
    float _S75 = s_1.params_0.w;
    float roughFade_0 = 1.0 - smoothstep(_S75 * 0.60000002384185791, _S75, roughness_2);
    float _S76 = _S70 - _S69;
    float _S77 = s_1.params_0.y;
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
        if(k_0 >= _S67)
        {
            hitT_0 = -1.0;
            break;
        }
        float t_3 = (float(k_0) + 1.0 - jitter_0) / _S73 * tMax_0;
        float rayZ_0 = 1.0 / lerp(_S69, _S70, t_3);
        float target_1 = prevScene_0 * 1.00499999523162842 + 0.01999999955296516;
        bool _S78;
        if(front_0)
        {
            _S78 = !probed_0;
        }
        else
        {
            _S78 = false;
        }
        bool _S79;
        if(_S78)
        {
            _S79 = prevScene_0 > 0.0;
        }
        else
        {
            _S79 = false;
        }
        bool _S80;
        if(_S79)
        {
            _S80 = prevZ_0 < target_1;
        }
        else
        {
            _S80 = false;
        }
        bool probe_0;
        if(_S80)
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
            float probeT_0 = (1.0 / target_1 - _S69) / _S76;
            if(probeT_0 > prevT_0)
            {
                probe_1 = probeT_0 < t_3;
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
                hitT_0 = t_3;
                edgeFade_0 = rayZ_0;
            }
        }
        else
        {
            probe_1 = probe_0;
            hitT_0 = t_3;
            edgeFade_0 = rayZ_0;
        }
        if(!probe_1)
        {
            k_0 = k_0 + int(1);
        }
        if(hitT_0 * span_0 >= 1.5)
        {
            float scene_0 = SsrSceneDepth_0(lerp(_S66, _S65, (float2)hitT_0));
            float gap_0 = edgeFade_0 - scene_0;
            bool _S81;
            if(gap_0 > 0.0)
            {
                _S81 = front_0;
            }
            else
            {
                _S81 = false;
            }
            bool _S82;
            if(_S81)
            {
                _S82 = gap_0 < _S77 + abs(edgeFade_0 - prevZ_0);
            }
            else
            {
                _S82 = false;
            }
            if(_S82)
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
                    if(1.0 / lerp(_S69, _S70, m_0) > SsrSceneDepth_0(lerp(_S66, _S65, (float2)m_0)))
                    {
                        b_0 = m_0;
                    }
                    else
                    {
                        a_0 = m_0;
                    }
                    r_2 = r_2 + int(1);
                }
                float az_0 = 1.0 / lerp(_S69, _S70, a_0);
                float bz_0 = 1.0 / lerp(_S69, _S70, b_0);
                if(bz_0 - SsrSceneDepth_0(lerp(_S66, _S65, (float2)b_0)) <= _S77 + abs(bz_0 - az_0))
                {
                    float ga_0 = az_0 - SsrSceneDepthSmooth_0(lerp(_S66, _S65, (float2)a_0));
                    float gb_0 = bz_0 - SsrSceneDepthSmooth_0(lerp(_S66, _S65, (float2)b_0));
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
            bool _S83;
            if(clear_0)
            {
                _S83 = front_1;
            }
            else
            {
                _S83 = false;
            }
            clear_0 = _S83;
            prevScene_0 = scene_0;
            front_0 = front_1;
        }
        if(clear_0)
        {
            freeT_0 = hitT_0;
        }
        int _S84 = i_0 + int(1);
        probed_0 = probe_1;
        prevZ_0 = edgeFade_0;
        prevT_0 = hitT_0;
        i_0 = _S84;
    }
    if(hitT_0 < 0.0)
    {
        miss_0.free_0 = SsrTravel_0(origin_1, end_1, _S69, _S70, freeT_0, len_1);
        return miss_0;
    }
    SsrHit_0 hit_0;
    hit_0.px_2 = lerp(_S66, _S65, (float2)hitT_0);
    hit_0.z_3 = 1.0 / lerp(_S69, _S70, hitT_0);
    float _S85 = SsrTravel_0(origin_1, end_1, _S69, _S70, hitT_0, len_1);
    hit_0.travel_0 = _S85;
    hit_0.free_0 = _S85;
    float2 edge_0 = min(hit_0.px_2 - lo_1, hi_1 - hit_0.px_2) * _S64;
    if(_S72)
    {
        edgeFade_0 = saturate(min(edge_0.x, edge_0.y) / _S71);
    }
    else
    {
        edgeFade_0 = 1.0;
    }
    hit_0.confidence_0 = edgeFade_0 * saturate(_S74 / 0.34999999403953552) * saturate((1.0 - hit_0.travel_0 / maxDistance_0) / 0.25) * roughFade_0;
    return hit_0;
}

float SsrPixelsPerMeter_0(float z_4, SsrSource_0 s_2)
{
    return s_2.projection_0.y * 0.5 / (s_2.viewport_0.w * max(z_4, 0.05000000074505806));
}

float SsrDepthAgreement_0(float a_1, float z_5, float texel_0)
{
    float tolerance_0 = 0.25 + 0.05000000074505806 * z_5 + texel_0;
    float dev_0 = abs(a_1 - z_5);
    float _S86;
    if(dev_0 < 2.0 * tolerance_0)
    {
        _S86 = saturate(2.0 - dev_0 / tolerance_0);
    }
    else
    {
        _S86 = 0.0;
    }
    return _S86;
}

float3 SsrSourceColor_0(float2 px_3, float lod_0, float z_6, SsrSource_0 s_3)
{
    float metersPerPixel_0 = 1.0 / SsrPixelsPerMeter_0(z_6, s_3);
    float2 uv_8 = px_3 / s_3.target_0.xy;
    float3 _S87 = float3(0.0, 0.0, 0.0);
    int i_1 = int(0);
    float level_1 = lod_0;
    float rest_0 = 1.0;
    float3 color_2 = _S87;
    float4 _S88 = tex11_0.SampleLevel(tex11Sampler_0, uv_8, 0.0);
    float2 _S89 = px_3 - 0.5;
    float2 base_1 = floor(_S89);
    float2 _S90 = _S89 - base_1;
    float2 _S91 = 1.0 - _S90;
    float w_0 = SsrDepthAgreement_0(_S88.w, z_6, metersPerPixel_0);
    bool _S92 = w_0 < 1.0;
    float3 _S93 = (float3)w_0;
    for(;;)
    {
        if(i_1 < int(8))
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
        float4 c_2 = tex11_0.SampleLevel(tex11Sampler_0, uv_8, level_1);
        float w_1 = SsrDepthAgreement_0(c_2.w, z_6, (exp2((level_1))) * metersPerPixel_0) * rest_0;
        float3 color_3 = color_2 + c_2.xyz * w_1;
        float rest_1 = rest_0 - w_1;
        if(rest_1 <= 0.00100000004749745)
        {
            return color_3;
        }
        float level_2 = level_1 - 1.0;
        i_1 = i_1 + int(1);
        level_1 = level_2;
        rest_0 = rest_1;
        color_2 = color_3;
    }
    float4 c_3 = _S88;
    if(_S92)
    {
        int k_1 = int(0);
        float3 matched_0 = _S87;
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
            float4 t_4 = tex11_0.Load(int3(int(q_0.x), int(q_0.y), int(0)));
            float2 b_1 = lerp(_S91, _S90, o_0);
            float weight_0 = b_1.x * b_1.y * SsrDepthAgreement_0(t_4.w, z_6, metersPerPixel_0);
            float3 matched_1 = matched_0 + t_4.xyz * weight_0;
            float total_1 = total_0 + weight_0;
            k_1 = k_1 + int(1);
            matched_0 = matched_1;
            total_0 = total_1;
        }
        if(total_0 > 0.00100000004749745)
        {
            c_3.xyz = lerp(matched_0 / total_0, c_3.xyz, _S93);
        }
    }
    return color_2 + c_3.xyz * rest_0;
}

float4 SsrHitColor_0(SsrHit_0 hit_1, float roughness_3, float stretch_2, float jitter_1, SsrSource_0 s_4)
{
    if(hit_1.confidence_0 <= 0.0)
    {
        return float4(0.0, 0.0, 0.0, 0.0);
    }
    float footprint_0 = roughness_3 * s_4.fade_0.y * hit_1.travel_0 * SsrPixelsPerMeter_0(hit_1.z_3, s_4);
    float3 _S94 = float3(0.0, 0.0, 0.0);
    float3 color_4;
    if(stretch_2 > 1.0)
    {
        float _S95 = s_4.viewport_0.y;
        float _S96 = _S95 + 1.0 / s_4.viewport_0.w - 1.0;
        float reach_0 = footprint_0 * stretch_2;
        float _S97 = clamp(log2(max(max(footprint_0, 2.0 * reach_0 / 4.0), 1.0)), 0.0, s_4.target_0.z);
        int t_5 = int(0);
        color_4 = _S94;
        for(;;)
        {
            if(t_5 < int(4))
            {
            }
            else
            {
                break;
            }
            float3 color_5 = color_4 + SsrSourceColor_0(float2(hit_1.px_2.x, clamp(hit_1.px_2.y + ((float(t_5) + jitter_1) / 4.0 * 2.0 - 1.0) * reach_0, _S95, _S96)), _S97, hit_1.z_3, s_4);
            t_5 = t_5 + int(1);
            color_4 = color_5;
        }
        color_4 = color_4 / 4.0;
    }
    else
    {
        color_4 = SsrSourceColor_0(hit_1.px_2, clamp(log2(max(footprint_0, 1.0)), 0.0, s_4.target_0.z), hit_1.z_3, s_4);
    }
    return float4(color_4, hit_1.confidence_0);
}

float4 SsrTraceStretched_0(float3 origin_2, float3 dir_2, float roughness_4, float stretch_3, float jitter_2, SsrSource_0 s_5)
{
    return SsrHitColor_0(SsrMarch_0(origin_2, dir_2, roughness_4, jitter_2, s_5), roughness_4, stretch_3, jitter_2, s_5);
}

float4 SsrTrace_0(float3 origin_3, float3 dir_3, float roughness_5, float jitter_3, SsrSource_0 s_6)
{
    return SsrTraceStretched_0(origin_3, dir_3, roughness_5, 1.0, jitter_3, s_6);
}

float3 ScreenReflectionColor_0(float2 uv_9, float4 g0_2, float4 g1_3, int encoded_2)
{
    ReflectSurface_0 surface_1 = DecodeReflectSurface_0(g0_2, g1_3, encoded_2, DeferredDebug_0.gPaint_0, DeferredDebug_0.gWet_0, DeferredDebug_0.gPuddle_0, DeferredDebug_0.gStretch_0);
    bool _S98;
    if(surface_1.strength_0 <= 0.0)
    {
        _S98 = true;
    }
    else
    {
        _S98 = !surface_1.screen_0;
    }
    if(_S98)
    {
        return Gray_0(0.0);
    }
    if(DeferredDebug_0.gSsr_0.target_0.w <= 0.0)
    {
        return Gray_0(0.30000001192092896);
    }
    float3 pos_1 = DebugViewPosition_0(uv_9);
    float3 normal_1 = GBufferNormal_0(g1_3);
    float _S99 = SsrTrace_0(SsrOriginBias_0(pos_1, normal_1), reflect(- normalize(- pos_1), normal_1), surface_1.roughness_0, SsrJitter_0(uv_9 * DeferredDebug_0.gClusters_0.zw), DeferredDebug_0.gSsr_0).w;
    if(_S99 <= 0.0)
    {
        return float3(0.30000001192092896, 0.0, 0.0);
    }
    return lerp(float3(1.0, 0.44999998807907104, 0.0), float3(0.10000000149011612, 1.0, 0.20000000298023224), (float3)_S99);
}

float3 PuddleMaskColor_0(float4 g1_4, int encoded_3)
{
    bool _S100;
    if((encoded_3 & int(3)) != int(1))
    {
        _S100 = true;
    }
    else
    {
        _S100 = (encoded_3 & int(1024)) == int(0);
    }
    if(_S100)
    {
        return Gray_0(0.0);
    }
    if(DeferredDebug_0.gPuddle_0.x <= 0.5)
    {
        return Gray_0(0.30000001192092896);
    }
    return lerp(float3(0.11999999731779099, 0.10000000149011612, 0.07999999821186066), float3(0.20000000298023224, 0.75, 1.0), (float3)saturate(GBufferPowerCode_0(g1_4.z)));
}

float SsrBlurShare_0(float roughness_6, float4 blur_0)
{
    float _S101;
    if(blur_0.w > 0.0)
    {
        _S101 = smoothstep(0.05999999865889549, 0.10000000149011612, roughness_6);
    }
    else
    {
        _S101 = 0.0;
    }
    return _S101;
}

float2 ReflectLobe_0(float roughness_7, float stretch_4)
{
    float root_0 = sqrt(max(stretch_4, 1.0));
    return float2(roughness_7 / root_0, roughness_7 * root_0);
}

float3 SsrScreenToView_0(float2 px_4, float z_7, SsrSource_0 s_7)
{
    float2 _S102 = (px_4 - s_7.viewport_0.xy) * s_7.viewport_0.zw * 2.0 - 1.0;
    float2 ndc_1 = _S102;
    ndc_1[int(1)] = - _S102.y;
    return float3((ndc_1.x - s_7.projection_0.z) * z_7 / s_7.projection_0.x, (ndc_1.y - s_7.projection_0.w) * z_7 / s_7.projection_0.y, z_7);
}

float4 SsrGather_0(float2 px_5, float3 pos_2, float3 normal_2, bool wet_1, float roughness_8, float stretch_5, float jitter_4, float4 blur_1, SsrSource_0 s_8)
{
    float4 none_0 = float4(0.0, 0.0, 0.0, 0.0);
    float2 size_0 = s_8.target_0.xy;
    float2 _S103 = px_5 / size_0;
    int level_3 = int(0);
    float weight_1 = 1.0;
    float hits_0 = 0.0;
    float travel_1 = 0.0;
    for(;;)
    {
        if(level_3 < int(3))
        {
        }
        else
        {
            break;
        }
        float lod_1 = min(3.0 + float(level_3) * 2.0, blur_1.y);
        float hits_1 = hits_0 + tex12_0.SampleLevel(tex12Sampler_0, _S103, lod_1).w * weight_1;
        float travel_2 = travel_1 + tex13_0.SampleLevel(tex13Sampler_0, _S103, lod_1).y * weight_1;
        float weight_2 = weight_1 * 0.0625;
        level_3 = level_3 + int(1);
        weight_1 = weight_2;
        hits_0 = hits_1;
        travel_1 = travel_2;
    }
    if(hits_0 <= 9.99999997475242708e-07)
    {
        return none_0;
    }
    float travel_3 = travel_1 / hits_0 * s_8.params_0.z;
    float dist_0 = max(length(pos_2), 0.05000000074505806);
    float _S104 = pos_2.z;
    float2 sigma_0 = ReflectLobe_0(roughness_8, stretch_5) * (travel_3 * s_8.fade_0.y * SsrPixelsPerMeter_0(_S104 * (dist_0 + travel_3) / dist_0, s_8));
    float need_0 = max(sigma_0.x, sigma_0.y);
    float _S105 = blur_1.x;
    float limit_0 = _S105 * 2.0;
    float keep_0;
    if(need_0 > limit_0)
    {
        keep_0 = limit_0 / need_0;
    }
    else
    {
        keep_0 = 1.0;
    }
    float2 reach_1 = min(sigma_0, float2(_S105, _S105)) * 2.0;
    float _S106 = clamp(log2(max(sqrt(0.19634954631328583) * max(reach_1.x, reach_1.y) / blur_1.z, 1.0)), 0.0, blur_1.y);
    float2 _S107 = s_8.viewport_0.xy;
    float2 _S108 = _S107 + 1.0 / s_8.viewport_0.zw;
    float _S109 = 0.10000000149011612 + 0.01999999955296516 * _S104;
    float _S110 = jitter_4 * 2.0 * 3.14159274101257324;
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
        float angle_0 = float(k_2) * 2.3999631404876709 + _S110;
        float2 q_1 = px_5 + float2(cos(angle_0), sin(angle_0)) * (sqrt(share_0) * reach_1);
        float _S111 = q_1.x;
        bool _S112;
        if(_S111 < _S107.x)
        {
            _S112 = true;
        }
        else
        {
            _S112 = q_1.y < _S107.y;
        }
        bool _S113;
        if(_S112)
        {
            _S113 = true;
        }
        else
        {
            _S113 = _S111 >= _S108.x;
        }
        bool _S114;
        if(_S113)
        {
            _S114 = true;
        }
        else
        {
            _S114 = q_1.y >= _S108.y;
        }
        if(_S114)
        {
            k_2 = k_2 + int(1);
            continue;
        }
        float2 qi_0 = floor(q_1) + 0.5;
        float4 g1_5 = tex1_0.Load(int3(int(qi_0.x), int(qi_0.y), int(0)));
        int encoded_4 = int(g1_5.w + 0.5);
        bool _S115;
        if((encoded_4 & int(3)) != int(1))
        {
            _S115 = true;
        }
        else
        {
            _S115 = (encoded_4 & int(1024)) != int(0) != wet_1;
        }
        if(_S115)
        {
            k_2 = k_2 + int(1);
            continue;
        }
        float w_2 = exp(-2.0 * share_0) * saturate(1.0 - abs(dot(normal_2, SsrScreenToView_0(qi_0, SsrSceneDepth_0(qi_0), s_8) - pos_2)) / _S109) * saturate((dot(normal_2, GBufferNormal_0(g1_5)) - 0.80000001192092896) / 0.19999998807907104);
        float2 tuv_0 = q_1 / size_0;
        float total_3 = total_2 + tex13_0.SampleLevel(tex13Sampler_0, tuv_0, _S106).x * w_2;
        sum_0 = sum_0 + tex12_0.SampleLevel(tex12Sampler_0, tuv_0, _S106) * w_2;
        total_2 = total_3;
        k_2 = k_2 + int(1);
    }
    if(total_2 <= 0.00009999999747379)
    {
        return none_0;
    }
    return sum_0 * (keep_0 / total_2);
}

float3 ScreenReflectionBlurColor_0(float2 uv_10, float4 g0_3, float4 g1_6, int encoded_5)
{
    ReflectSurface_0 surface_2 = DecodeReflectSurface_0(g0_3, g1_6, encoded_5, DeferredDebug_0.gPaint_0, DeferredDebug_0.gWet_0, DeferredDebug_0.gPuddle_0, DeferredDebug_0.gStretch_0);
    bool _S116;
    if(surface_2.strength_0 <= 0.0)
    {
        _S116 = true;
    }
    else
    {
        _S116 = !surface_2.screen_0;
    }
    if(_S116)
    {
        return Gray_0(0.0);
    }
    if(DeferredDebug_0.gSsr_0.target_0.w <= 0.0)
    {
        return Gray_0(0.30000001192092896);
    }
    float2 px_6 = uv_10 * DeferredDebug_0.gClusters_0.zw;
    float3 pos_3 = DebugViewPosition_0(uv_10);
    float3 normal_3 = GBufferNormal_0(g1_6);
    float jitter_5 = SsrJitter_0(px_6);
    float share_1 = SsrBlurShare_0(surface_2.roughness_0, DeferredDebug_0.gSsrBlur_0);
    float4 _S117 = float4(0.0, 0.0, 0.0, 0.0);
    float4 ssr_0;
    if(share_1 < 1.0)
    {
        float4 sharp_0 = SsrTraceStretched_0(SsrOriginBias_0(pos_3, normal_3), reflect(- normalize(- pos_3), normal_3), surface_2.roughness_0, surface_2.stretch_0, jitter_5, DeferredDebug_0.gSsr_0);
        float _S118 = sharp_0.w;
        ssr_0 = float4(sharp_0.xyz * _S118, _S118) * (1.0 - share_1);
    }
    else
    {
        ssr_0 = _S117;
    }
    if(share_1 > 0.0)
    {
        ssr_0 = ssr_0 + SsrGather_0(floor(px_6) + 0.5, pos_3, normal_3, (encoded_5 & int(1024)) != int(0), surface_2.roughness_0, surface_2.stretch_0, jitter_5, DeferredDebug_0.gSsrBlur_0, DeferredDebug_0.gSsr_0) * share_1;
    }
    return float3(0.30000001192092896, 0.0, 0.0) * (1.0 - ssr_0.w) + ResolveLinear_0(ssr_0.xyz, DeferredDebug_0.gTonemap_0);
}

float3 ViewColor_0(int view_0, float2 uv_11)
{
    float4 g0_4 = tex0_0.Sample(tex0Sampler_0, uv_11);
    float4 g1_7 = tex1_0.Sample(tex1Sampler_0, uv_11);
    int encoded_6 = int(g1_7.w + 0.5);
    int kind_0 = encoded_6 & int(3);
    bool lit_0 = (kind_0 & int(1)) != int(0);
    bool sky_1 = kind_0 == int(2);
    if(view_0 == int(0))
    {
        return LinearToSrgb_0(g0_4.xyz);
    }
    if(view_0 == int(1))
    {
        return Gray_0(g0_4.w);
    }
    float3 _S119;
    if(view_0 == int(2))
    {
        if(sky_1)
        {
            _S119 = Gray_0(0.0);
        }
        else
        {
            _S119 = GBufferNormal_0(g1_7) * 0.5 + 0.5;
        }
        return _S119;
    }
    if(view_0 == int(3))
    {
        if(sky_1)
        {
            _S119 = Gray_0(0.0);
        }
        else
        {
            _S119 = Gray_0(GBufferPowerCode_0(g1_7.z));
        }
        return _S119;
    }
    if(view_0 == int(4))
    {
        if(sky_1)
        {
            return float3(0.25, 0.5, 1.0);
        }
        if(!lit_0)
        {
            return Gray_0(0.5);
        }
        if(kind_0 == int(3))
        {
            return float3(0.10000000149011612, 0.60000002384185791, 0.55000001192092896);
        }
        if((encoded_6 & int(1024)) != int(0))
        {
            return float3(0.20000000298023224, 0.40000000596046448, 1.0);
        }
        if(g0_4.w > 0.0)
        {
            _S119 = float3(1.0, 0.85000002384185791, 0.10000000149011612);
        }
        else
        {
            _S119 = float3(0.20000000298023224, 0.80000001192092896, 0.20000000298023224);
        }
        return _S119;
    }
    if(view_0 == int(5))
    {
        return tex2_0.Sample(tex2Sampler_0, uv_11).xyz;
    }
    if(view_0 == int(6))
    {
        return Gray_0(tex2_0.Sample(tex2Sampler_0, uv_11).w);
    }
    if(view_0 == int(7))
    {
        return Gray_0(sqrt(saturate(DeferredDebug_0.gDepth_0.y / (tex3_0.Sample(tex3Sampler_0, uv_11) - DeferredDebug_0.gDepth_0.x) / DeferredDebug_0.gDepth_0.z)));
    }
    if(view_0 == int(8))
    {
        if(!lit_0)
        {
            return Gray_0(0.0);
        }
        int set_0 = encoded_6 >> int(2) & int(255);
        if(set_0 == int(0))
        {
            _S119 = Gray_0(0.30000001192092896);
        }
        else
        {
            _S119 = IndexColor_0(set_0);
        }
        return _S119;
    }
    if(view_0 == int(11))
    {
        return ClusterColor_0(uv_11, sky_1);
    }
    if(view_0 == int(12))
    {
        return ShadowAtlasColor_0(uv_11);
    }
    if(view_0 == int(13))
    {
        return ShadowCascadesColor_0(uv_11);
    }
    if(view_0 == int(14))
    {
        return EnvCrossColor_0(uv_11, false);
    }
    if(view_0 == int(15))
    {
        return MirrorBallColor_0(uv_11);
    }
    if(view_0 == int(16))
    {
        return ReflectionWeightColor_0(uv_11, g0_4, g1_7, encoded_6);
    }
    if(view_0 == int(17))
    {
        return ScreenReflectionColor_0(uv_11, g0_4, g1_7, encoded_6);
    }
    if(view_0 == int(18))
    {
        return PuddleMaskColor_0(g1_7, encoded_6);
    }
    if(view_0 == int(19))
    {
        return ScreenReflectionBlurColor_0(uv_11, g0_4, g1_7, encoded_6);
    }
    if(view_0 == int(20))
    {
        return EnvCrossColor_0(uv_11, true);
    }
    if(view_0 == int(9))
    {
        return ResolveLinear_0(tex4_0.Sample(tex4Sampler_0, uv_11).xyz, DeferredDebug_0.gTonemap_0);
    }
    float3 light_0 = max(tex4_0.Sample(tex4Sampler_0, uv_11).xyz, (float3)0.0) * DeferredDebug_0.gTonemap_0.x;
    float peak_1 = max(light_0.x, max(light_0.y, light_0.z));
    if(peak_1 <= 1.0)
    {
        return Gray_0(0.40000000596046448 * dot(LinearToSrgb_0(light_0), float3(0.2125999927520752, 0.71520000696182251, 0.07220000028610229)));
    }
    if(peak_1 <= 2.0)
    {
        return float3(1.0, 1.0, 0.0);
    }
    if(peak_1 <= 4.0)
    {
        return float3(1.0, 0.5, 0.0);
    }
    if(peak_1 <= 8.0)
    {
        _S119 = float3(1.0, 0.0, 0.0);
    }
    else
    {
        _S119 = float3(1.0, 0.0, 1.0);
    }
    return _S119;
}

struct VSOut_0
{
    float4 pos_4 : SV_Position;
    float2 uv_12 : TEXCOORD0;
};

float4 PSDebugView(VSOut_0 i_2) : SV_TARGET
{
    float2 cell_4 = (i_2.uv_12 - DeferredDebug_0.gGrid_0.xy) / DeferredDebug_0.gGrid_0.z;
    float _S120 = cell_4.x;
    int column_1 = int(floor(_S120));
    float _S121 = cell_4.y;
    int row_1 = int(floor(_S121));
    int index_0 = row_1 * DeferredDebug_0.gGridSize_0.x + column_1;
    bool _S122;
    if(_S120 < 0.0)
    {
        _S122 = true;
    }
    else
    {
        _S122 = _S121 < 0.0;
    }
    if(_S122)
    {
        _S122 = true;
    }
    else
    {
        _S122 = column_1 >= DeferredDebug_0.gGridSize_0.x;
    }
    if(_S122)
    {
        _S122 = true;
    }
    else
    {
        _S122 = index_0 >= DeferredDebug_0.gGridSize_0.y;
    }
    if(_S122)
    {
        return float4(0.0, 0.0, 0.0, 1.0);
    }
    return float4(ViewColor_0(DeferredDebug_0.gTiles_0[index_0].x, cell_4 - float2(float(column_1), float(row_1))), 1.0);
}

