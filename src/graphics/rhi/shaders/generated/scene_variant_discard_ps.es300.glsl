#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Scene3D.slang (PSVariant SCENE_DISCARD=1), не править
precision mediump float;
precision highp int;

#ifndef SPIRV_CROSS_CONSTANT_ID_0
#define SPIRV_CROSS_CONSTANT_ID_0 0
#endif
const int STAGES = SPIRV_CROSS_CONSTANT_ID_0;
#ifndef SPIRV_CROSS_CONSTANT_ID_11
#define SPIRV_CROSS_CONSTANT_ID_11 0
#endif
const int S0_TEX = SPIRV_CROSS_CONSTANT_ID_11;
#ifndef SPIRV_CROSS_CONSTANT_ID_10
#define SPIRV_CROSS_CONSTANT_ID_10 0
#endif
const int S0_UV = SPIRV_CROSS_CONSTANT_ID_10;
#ifndef SPIRV_CROSS_CONSTANT_ID_4
#define SPIRV_CROSS_CONSTANT_ID_4 0
#endif
const int S0_COLOR_OP = SPIRV_CROSS_CONSTANT_ID_4;
#ifndef SPIRV_CROSS_CONSTANT_ID_19
#define SPIRV_CROSS_CONSTANT_ID_19 0
#endif
const int S1_TEX = SPIRV_CROSS_CONSTANT_ID_19;
#ifndef SPIRV_CROSS_CONSTANT_ID_18
#define SPIRV_CROSS_CONSTANT_ID_18 0
#endif
const int S1_UV = SPIRV_CROSS_CONSTANT_ID_18;

struct _Array_std140_vector_int_4_4
{
    ivec4 data[4];
};

struct _Array_std140_vector_float_4_4
{
    highp vec4 data[4];
};

#ifndef SPIRV_CROSS_CONSTANT_ID_12
#define SPIRV_CROSS_CONSTANT_ID_12 0
#endif
const int S1_COLOR_OP = SPIRV_CROSS_CONSTANT_ID_12;
#ifndef SPIRV_CROSS_CONSTANT_ID_27
#define SPIRV_CROSS_CONSTANT_ID_27 0
#endif
const int S2_TEX = SPIRV_CROSS_CONSTANT_ID_27;
#ifndef SPIRV_CROSS_CONSTANT_ID_26
#define SPIRV_CROSS_CONSTANT_ID_26 0
#endif
const int S2_UV = SPIRV_CROSS_CONSTANT_ID_26;
#ifndef SPIRV_CROSS_CONSTANT_ID_20
#define SPIRV_CROSS_CONSTANT_ID_20 0
#endif
const int S2_COLOR_OP = SPIRV_CROSS_CONSTANT_ID_20;
#ifndef SPIRV_CROSS_CONSTANT_ID_35
#define SPIRV_CROSS_CONSTANT_ID_35 0
#endif
const int S3_TEX = SPIRV_CROSS_CONSTANT_ID_35;
#ifndef SPIRV_CROSS_CONSTANT_ID_34
#define SPIRV_CROSS_CONSTANT_ID_34 0
#endif
const int S3_UV = SPIRV_CROSS_CONSTANT_ID_34;
#ifndef SPIRV_CROSS_CONSTANT_ID_5
#define SPIRV_CROSS_CONSTANT_ID_5 0
#endif
const int S0_COLOR_ARG1 = SPIRV_CROSS_CONSTANT_ID_5;
#ifndef SPIRV_CROSS_CONSTANT_ID_6
#define SPIRV_CROSS_CONSTANT_ID_6 0
#endif
const int S0_COLOR_ARG2 = SPIRV_CROSS_CONSTANT_ID_6;
#ifndef SPIRV_CROSS_CONSTANT_ID_7
#define SPIRV_CROSS_CONSTANT_ID_7 0
#endif
const int S0_ALPHA_OP = SPIRV_CROSS_CONSTANT_ID_7;
#ifndef SPIRV_CROSS_CONSTANT_ID_8
#define SPIRV_CROSS_CONSTANT_ID_8 0
#endif
const int S0_ALPHA_ARG1 = SPIRV_CROSS_CONSTANT_ID_8;
#ifndef SPIRV_CROSS_CONSTANT_ID_9
#define SPIRV_CROSS_CONSTANT_ID_9 0
#endif
const int S0_ALPHA_ARG2 = SPIRV_CROSS_CONSTANT_ID_9;
#ifndef SPIRV_CROSS_CONSTANT_ID_13
#define SPIRV_CROSS_CONSTANT_ID_13 0
#endif
const int S1_COLOR_ARG1 = SPIRV_CROSS_CONSTANT_ID_13;
#ifndef SPIRV_CROSS_CONSTANT_ID_14
#define SPIRV_CROSS_CONSTANT_ID_14 0
#endif
const int S1_COLOR_ARG2 = SPIRV_CROSS_CONSTANT_ID_14;
#ifndef SPIRV_CROSS_CONSTANT_ID_15
#define SPIRV_CROSS_CONSTANT_ID_15 0
#endif
const int S1_ALPHA_OP = SPIRV_CROSS_CONSTANT_ID_15;
#ifndef SPIRV_CROSS_CONSTANT_ID_16
#define SPIRV_CROSS_CONSTANT_ID_16 0
#endif
const int S1_ALPHA_ARG1 = SPIRV_CROSS_CONSTANT_ID_16;
#ifndef SPIRV_CROSS_CONSTANT_ID_17
#define SPIRV_CROSS_CONSTANT_ID_17 0
#endif
const int S1_ALPHA_ARG2 = SPIRV_CROSS_CONSTANT_ID_17;
#ifndef SPIRV_CROSS_CONSTANT_ID_21
#define SPIRV_CROSS_CONSTANT_ID_21 0
#endif
const int S2_COLOR_ARG1 = SPIRV_CROSS_CONSTANT_ID_21;
#ifndef SPIRV_CROSS_CONSTANT_ID_22
#define SPIRV_CROSS_CONSTANT_ID_22 0
#endif
const int S2_COLOR_ARG2 = SPIRV_CROSS_CONSTANT_ID_22;
#ifndef SPIRV_CROSS_CONSTANT_ID_23
#define SPIRV_CROSS_CONSTANT_ID_23 0
#endif
const int S2_ALPHA_OP = SPIRV_CROSS_CONSTANT_ID_23;
#ifndef SPIRV_CROSS_CONSTANT_ID_24
#define SPIRV_CROSS_CONSTANT_ID_24 0
#endif
const int S2_ALPHA_ARG1 = SPIRV_CROSS_CONSTANT_ID_24;
#ifndef SPIRV_CROSS_CONSTANT_ID_25
#define SPIRV_CROSS_CONSTANT_ID_25 0
#endif
const int S2_ALPHA_ARG2 = SPIRV_CROSS_CONSTANT_ID_25;
#ifndef SPIRV_CROSS_CONSTANT_ID_28
#define SPIRV_CROSS_CONSTANT_ID_28 0
#endif
const int S3_COLOR_OP = SPIRV_CROSS_CONSTANT_ID_28;
#ifndef SPIRV_CROSS_CONSTANT_ID_29
#define SPIRV_CROSS_CONSTANT_ID_29 0
#endif
const int S3_COLOR_ARG1 = SPIRV_CROSS_CONSTANT_ID_29;
#ifndef SPIRV_CROSS_CONSTANT_ID_30
#define SPIRV_CROSS_CONSTANT_ID_30 0
#endif
const int S3_COLOR_ARG2 = SPIRV_CROSS_CONSTANT_ID_30;
#ifndef SPIRV_CROSS_CONSTANT_ID_31
#define SPIRV_CROSS_CONSTANT_ID_31 0
#endif
const int S3_ALPHA_OP = SPIRV_CROSS_CONSTANT_ID_31;
#ifndef SPIRV_CROSS_CONSTANT_ID_32
#define SPIRV_CROSS_CONSTANT_ID_32 0
#endif
const int S3_ALPHA_ARG1 = SPIRV_CROSS_CONSTANT_ID_32;
#ifndef SPIRV_CROSS_CONSTANT_ID_33
#define SPIRV_CROSS_CONSTANT_ID_33 0
#endif
const int S3_ALPHA_ARG2 = SPIRV_CROSS_CONSTANT_ID_33;
#ifndef SPIRV_CROSS_CONSTANT_ID_1
#define SPIRV_CROSS_CONSTANT_ID_1 0
#endif
const int ALPHA_TEST = SPIRV_CROSS_CONSTANT_ID_1;
#ifndef SPIRV_CROSS_CONSTANT_ID_3
#define SPIRV_CROSS_CONSTANT_ID_3 0
#endif
const int SPECULAR = SPIRV_CROSS_CONSTANT_ID_3;
#ifndef SPIRV_CROSS_CONSTANT_ID_2
#define SPIRV_CROSS_CONSTANT_ID_2 0
#endif
const int FOG = SPIRV_CROSS_CONSTANT_ID_2;

struct Light_std140
{
    highp vec4 diffuse;
    highp vec4 specular;
    highp vec4 ambient;
    highp vec4 position;
    highp vec4 direction;
    highp vec4 attenuation;
    highp vec4 spot;
};

struct _Array_std140_Light8
{
    Light_std140 data[8];
};

layout(std140) uniform SceneMaterial
{
    highp vec4 gTextureFactor;
    highp vec4 gAlphaRef;
    _Array_std140_vector_int_4_4 gStageOp;
    _Array_std140_vector_int_4_4 gStageArg;
    _Array_std140_vector_float_4_4 gStageBump;
    highp vec4 gMatDiffuse;
    highp vec4 gMatAmbient;
    highp vec4 gMatSpecular;
    highp vec4 gMatEmissive;
    highp vec4 gMatParams;
    ivec4 gMatSources;
    ivec4 gMatFlags;
    ivec4 gUvMode;
    _Array_std140_vector_float_4_4 gUvMove;
    _Array_std140_vector_float_4_4 gUvParams;
} SceneMaterial_1;

layout(std140) uniform SceneFrame
{
    highp vec4 gFrameTime;
} SceneFrame_1;

layout(std140) uniform SceneEnvironment
{
    highp vec4 gAmbient;
    highp vec4 gFogColor;
    highp vec4 gFogRange;
    ivec4 gLightCount;
    _Array_std140_Light8 gLights;
    highp vec4 gCabDimming;
} SceneEnvironment_1;

uniform mediump sampler2D tex0;
uniform highp sampler2D tex0Full;
uniform mediump sampler2D tex1;
uniform highp sampler2D tex1Full;
uniform mediump sampler2D tex2;
uniform highp sampler2D tex2Full;
uniform mediump sampler2D tex3;

in vec4 vDiffuse;
in vec4 vSpecular;
in highp vec2 vUv0;
in highp vec2 vUv1;
in highp vec2 vUv2;
in highp vec2 vUv3;
in float vFog;
layout(location = 0) out highp vec4 rhi_FragColor;

void main()
{
    bool _133 = STAGES > 0;
    highp vec4 full0;
    vec4 t0;
    if (_133)
    {
        if (S0_TEX != 0)
        {
            highp vec2 _771;
            if (S0_UV == 1)
            {
                _771 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _771 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _771 = vUv3;
                    }
                    else
                    {
                        _771 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                highp vec4 sampled = texture(tex0Full, _771);
                vec4 r = sampled;
                full0 = sampled;
                t0 = r;
            }
            else
            {
                full0 = vec4(1.0);
                t0 = texture(tex0, _771);
            }
        }
        else
        {
            full0 = vec4(1.0);
            t0 = vec4(1.0);
        }
    }
    else
    {
        full0 = vec4(1.0);
        t0 = vec4(1.0);
    }
    bool _216 = STAGES > 1;
    highp vec4 full1;
    vec4 t1;
    highp vec2 uv;
    if (_216)
    {
        if (S1_TEX != 0)
        {
            highp vec2 _791;
            if (S1_UV == 1)
            {
                _791 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _791 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _791 = vUv3;
                    }
                    else
                    {
                        _791 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    highp vec4 _811;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        highp float _830 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        highp float _833 = cos(_830) * SceneMaterial_1.gStageBump.data[0].x;
                        highp float _835 = sin(_830) * SceneMaterial_1.gStageBump.data[0].x;
                        _811 = vec4(_833, _835, -_835, _833);
                    }
                    else
                    {
                        _811 = SceneMaterial_1.gStageBump.data[0];
                    }
                    highp vec2 _847 = ((full0.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _849 = _847.x;
                    highp float _852 = _847.y;
                    uv = _791 + vec2((_811.x * _849) + (_811.z * _852), (_811.y * _849) + (_811.w * _852));
                }
                else
                {
                    uv = _791;
                }
            }
            else
            {
                uv = _791;
            }
            if (S1_COLOR_OP == 22)
            {
                highp vec4 sampled_1 = texture(tex1Full, uv);
                vec4 r_1 = sampled_1;
                full1 = sampled_1;
                t1 = r_1;
            }
            else
            {
                full1 = vec4(1.0);
                t1 = texture(tex1, uv);
            }
        }
        else
        {
            full1 = vec4(1.0);
            t1 = vec4(1.0);
        }
    }
    else
    {
        full1 = vec4(1.0);
        t1 = vec4(1.0);
    }
    bool _349 = STAGES > 2;
    highp vec4 full2;
    vec4 t2;
    if (_349)
    {
        if (S2_TEX != 0)
        {
            highp vec2 _861;
            if (S2_UV == 1)
            {
                _861 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _861 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _861 = vUv3;
                    }
                    else
                    {
                        _861 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    highp vec4 _881;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        highp float _900 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        highp float _903 = cos(_900) * SceneMaterial_1.gStageBump.data[1].x;
                        highp float _905 = sin(_900) * SceneMaterial_1.gStageBump.data[1].x;
                        _881 = vec4(_903, _905, -_905, _903);
                    }
                    else
                    {
                        _881 = SceneMaterial_1.gStageBump.data[1];
                    }
                    highp vec2 _917 = ((full1.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _919 = _917.x;
                    highp float _922 = _917.y;
                    uv = _861 + vec2((_881.x * _919) + (_881.z * _922), (_881.y * _919) + (_881.w * _922));
                }
                else
                {
                    uv = _861;
                }
            }
            else
            {
                uv = _861;
            }
            if (S2_COLOR_OP == 22)
            {
                highp vec4 sampled_2 = texture(tex2Full, uv);
                vec4 r_2 = sampled_2;
                full2 = sampled_2;
                t2 = r_2;
            }
            else
            {
                full2 = vec4(1.0);
                t2 = texture(tex2, uv);
            }
        }
        else
        {
            full2 = vec4(1.0);
            t2 = vec4(1.0);
        }
    }
    else
    {
        full2 = vec4(1.0);
        t2 = vec4(1.0);
    }
    bool _400 = STAGES > 3;
    vec4 t3;
    if (_400)
    {
        if (S3_TEX != 0)
        {
            highp vec2 _931;
            if (S3_UV == 1)
            {
                _931 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _931 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _931 = vUv3;
                    }
                    else
                    {
                        _931 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    highp vec4 _951;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        highp float _970 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        highp float _973 = cos(_970) * SceneMaterial_1.gStageBump.data[2].x;
                        highp float _975 = sin(_970) * SceneMaterial_1.gStageBump.data[2].x;
                        _951 = vec4(_973, _975, -_975, _973);
                    }
                    else
                    {
                        _951 = SceneMaterial_1.gStageBump.data[2];
                    }
                    highp vec2 _987 = ((full2.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _989 = _987.x;
                    highp float _992 = _987.y;
                    uv = _931 + vec2((_951.x * _989) + (_951.z * _992), (_951.y * _989) + (_951.w * _992));
                }
                else
                {
                    uv = _931;
                }
            }
            else
            {
                uv = _931;
            }
            t3 = texture(tex3, uv);
        }
        else
        {
            t3 = vec4(1.0);
        }
    }
    else
    {
        t3 = vec4(1.0);
    }
    if (_133)
    {
        if (S0_TEX == 2)
        {
            if (t0.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_216)
    {
        if (S1_TEX == 2)
        {
            if (t1.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_349)
    {
        if (S2_TEX == 2)
        {
            if (t2.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_400)
    {
        if (S3_TEX == 2)
        {
            if (t3.w < 0.5)
            {
                discard;
            }
        }
    }
    vec4 current = vDiffuse;
    vec4 r_3 = SceneMaterial_1.gTextureFactor;
    if (_133)
    {
        int _1015 = S0_COLOR_ARG1 & 15;
        vec4 _1012;
        if (_1015 == 0)
        {
            _1012 = vDiffuse;
        }
        else
        {
            if (_1015 == 2)
            {
                _1012 = t0;
            }
            else
            {
                if (_1015 == 3)
                {
                    _1012 = r_3;
                }
                else
                {
                    _1012 = current;
                }
            }
        }
        int _1032 = S0_COLOR_ARG2 & 15;
        vec4 _1029;
        if (_1032 == 0)
        {
            _1029 = vDiffuse;
        }
        else
        {
            if (_1032 == 2)
            {
                _1029 = t0;
            }
            else
            {
                if (_1032 == 3)
                {
                    _1029 = r_3;
                }
                else
                {
                    _1029 = current;
                }
            }
        }
        vec4 _1046;
        if (S0_COLOR_OP == 2)
        {
            _1046 = _1012;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _1046 = _1029;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _1046 = _1012 * _1029;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _1046 = (_1012 * _1029) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _1046 = _1012 + _1029;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _1046 = mix(_1029, _1012, vec4(t0.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _1046 = mix(_1029, _1012, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _1046 = mix(_1029, _1012, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1046 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1098 = S0_ALPHA_ARG1 & 15;
        vec4 _1095;
        if (_1098 == 0)
        {
            _1095 = vDiffuse;
        }
        else
        {
            if (_1098 == 2)
            {
                _1095 = t0;
            }
            else
            {
                if (_1098 == 3)
                {
                    _1095 = r_3;
                }
                else
                {
                    _1095 = current;
                }
            }
        }
        int _1115 = S0_ALPHA_ARG2 & 15;
        vec4 _1112;
        if (_1115 == 0)
        {
            _1112 = vDiffuse;
        }
        else
        {
            if (_1115 == 2)
            {
                _1112 = t0;
            }
            else
            {
                if (_1115 == 3)
                {
                    _1112 = r_3;
                }
                else
                {
                    _1112 = current;
                }
            }
        }
        vec4 _1129;
        if (S0_ALPHA_OP == 2)
        {
            _1129 = _1095;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _1129 = _1112;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _1129 = _1095 * _1112;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _1129 = (_1095 * _1112) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _1129 = _1095 + _1112;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _1129 = mix(_1112, _1095, vec4(t0.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _1129 = mix(_1112, _1095, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _1129 = mix(_1112, _1095, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1129 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1046.xyz, _1129.w);
    }
    if (_216)
    {
        int _1192 = S1_COLOR_ARG1 & 15;
        vec4 _1189;
        if (_1192 == 0)
        {
            _1189 = vDiffuse;
        }
        else
        {
            if (_1192 == 2)
            {
                _1189 = t1;
            }
            else
            {
                if (_1192 == 3)
                {
                    _1189 = r_3;
                }
                else
                {
                    _1189 = current;
                }
            }
        }
        int _1209 = S1_COLOR_ARG2 & 15;
        vec4 _1206;
        if (_1209 == 0)
        {
            _1206 = vDiffuse;
        }
        else
        {
            if (_1209 == 2)
            {
                _1206 = t1;
            }
            else
            {
                if (_1209 == 3)
                {
                    _1206 = r_3;
                }
                else
                {
                    _1206 = current;
                }
            }
        }
        vec4 _1223;
        if (S1_COLOR_OP == 2)
        {
            _1223 = _1189;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _1223 = _1206;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _1223 = _1189 * _1206;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _1223 = (_1189 * _1206) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _1223 = _1189 + _1206;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _1223 = mix(_1206, _1189, vec4(t1.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _1223 = mix(_1206, _1189, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _1223 = mix(_1206, _1189, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1223 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1275 = S1_ALPHA_ARG1 & 15;
        vec4 _1272;
        if (_1275 == 0)
        {
            _1272 = vDiffuse;
        }
        else
        {
            if (_1275 == 2)
            {
                _1272 = t1;
            }
            else
            {
                if (_1275 == 3)
                {
                    _1272 = r_3;
                }
                else
                {
                    _1272 = current;
                }
            }
        }
        int _1292 = S1_ALPHA_ARG2 & 15;
        vec4 _1289;
        if (_1292 == 0)
        {
            _1289 = vDiffuse;
        }
        else
        {
            if (_1292 == 2)
            {
                _1289 = t1;
            }
            else
            {
                if (_1292 == 3)
                {
                    _1289 = r_3;
                }
                else
                {
                    _1289 = current;
                }
            }
        }
        vec4 _1306;
        if (S1_ALPHA_OP == 2)
        {
            _1306 = _1272;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _1306 = _1289;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _1306 = _1272 * _1289;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _1306 = (_1272 * _1289) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _1306 = _1272 + _1289;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _1306 = mix(_1289, _1272, vec4(t1.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _1306 = mix(_1289, _1272, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _1306 = mix(_1289, _1272, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1306 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1223.xyz, _1306.w);
    }
    if (_349)
    {
        int _1369 = S2_COLOR_ARG1 & 15;
        vec4 _1366;
        if (_1369 == 0)
        {
            _1366 = vDiffuse;
        }
        else
        {
            if (_1369 == 2)
            {
                _1366 = t2;
            }
            else
            {
                if (_1369 == 3)
                {
                    _1366 = r_3;
                }
                else
                {
                    _1366 = current;
                }
            }
        }
        int _1386 = S2_COLOR_ARG2 & 15;
        vec4 _1383;
        if (_1386 == 0)
        {
            _1383 = vDiffuse;
        }
        else
        {
            if (_1386 == 2)
            {
                _1383 = t2;
            }
            else
            {
                if (_1386 == 3)
                {
                    _1383 = r_3;
                }
                else
                {
                    _1383 = current;
                }
            }
        }
        vec4 _1400;
        if (S2_COLOR_OP == 2)
        {
            _1400 = _1366;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _1400 = _1383;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _1400 = _1366 * _1383;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _1400 = (_1366 * _1383) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _1400 = _1366 + _1383;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _1400 = mix(_1383, _1366, vec4(t2.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _1400 = mix(_1383, _1366, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _1400 = mix(_1383, _1366, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1400 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1452 = S2_ALPHA_ARG1 & 15;
        vec4 _1449;
        if (_1452 == 0)
        {
            _1449 = vDiffuse;
        }
        else
        {
            if (_1452 == 2)
            {
                _1449 = t2;
            }
            else
            {
                if (_1452 == 3)
                {
                    _1449 = r_3;
                }
                else
                {
                    _1449 = current;
                }
            }
        }
        int _1469 = S2_ALPHA_ARG2 & 15;
        vec4 _1466;
        if (_1469 == 0)
        {
            _1466 = vDiffuse;
        }
        else
        {
            if (_1469 == 2)
            {
                _1466 = t2;
            }
            else
            {
                if (_1469 == 3)
                {
                    _1466 = r_3;
                }
                else
                {
                    _1466 = current;
                }
            }
        }
        vec4 _1483;
        if (S2_ALPHA_OP == 2)
        {
            _1483 = _1449;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _1483 = _1466;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _1483 = _1449 * _1466;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _1483 = (_1449 * _1466) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _1483 = _1449 + _1466;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _1483 = mix(_1466, _1449, vec4(t2.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _1483 = mix(_1466, _1449, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _1483 = mix(_1466, _1449, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1483 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1400.xyz, _1483.w);
    }
    if (_400)
    {
        int _1546 = S3_COLOR_ARG1 & 15;
        vec4 _1543;
        if (_1546 == 0)
        {
            _1543 = vDiffuse;
        }
        else
        {
            if (_1546 == 2)
            {
                _1543 = t3;
            }
            else
            {
                if (_1546 == 3)
                {
                    _1543 = r_3;
                }
                else
                {
                    _1543 = current;
                }
            }
        }
        int _1563 = S3_COLOR_ARG2 & 15;
        vec4 _1560;
        if (_1563 == 0)
        {
            _1560 = vDiffuse;
        }
        else
        {
            if (_1563 == 2)
            {
                _1560 = t3;
            }
            else
            {
                if (_1563 == 3)
                {
                    _1560 = r_3;
                }
                else
                {
                    _1560 = current;
                }
            }
        }
        vec4 _1577;
        if (S3_COLOR_OP == 2)
        {
            _1577 = _1543;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _1577 = _1560;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _1577 = _1543 * _1560;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _1577 = (_1543 * _1560) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _1577 = _1543 + _1560;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _1577 = mix(_1560, _1543, vec4(t3.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _1577 = mix(_1560, _1543, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _1577 = mix(_1560, _1543, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1577 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1629 = S3_ALPHA_ARG1 & 15;
        vec4 _1626;
        if (_1629 == 0)
        {
            _1626 = vDiffuse;
        }
        else
        {
            if (_1629 == 2)
            {
                _1626 = t3;
            }
            else
            {
                if (_1629 == 3)
                {
                    _1626 = r_3;
                }
                else
                {
                    _1626 = current;
                }
            }
        }
        int _1646 = S3_ALPHA_ARG2 & 15;
        vec4 _1643;
        if (_1646 == 0)
        {
            _1643 = vDiffuse;
        }
        else
        {
            if (_1646 == 2)
            {
                _1643 = t3;
            }
            else
            {
                if (_1646 == 3)
                {
                    _1643 = r_3;
                }
                else
                {
                    _1643 = current;
                }
            }
        }
        vec4 _1660;
        if (S3_ALPHA_OP == 2)
        {
            _1660 = _1626;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _1660 = _1643;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _1660 = _1626 * _1643;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _1660 = (_1626 * _1643) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _1660 = _1626 + _1643;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _1660 = mix(_1643, _1626, vec4(t3.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _1660 = mix(_1643, _1626, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _1660 = mix(_1643, _1626, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1660 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1577.xyz, _1660.w);
    }
    if (ALPHA_TEST != 0)
    {
        if (current.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    if (SPECULAR != 0)
    {
        vec4 _724 = current;
        vec3 _1715 = clamp(_724.xyz + vSpecular.xyz, vec3(0.0), vec3(1.0));
        vec4 _1726 = _724;
        _1726.x = _1715.x;
        _1726.y = _1715.y;
        _1726.z = _1715.z;
        current = _1726;
    }
    else
    {
        vec4 _703 = current;
        vec3 _1712 = clamp(_703.xyz, vec3(0.0), vec3(1.0));
        vec4 _1720 = _703;
        _1720.x = _1712.x;
        _1720.y = _1712.y;
        _1720.z = _1712.z;
        current = _1720;
    }
    if (FOG != 0)
    {
        vec3 r_4 = SceneEnvironment_1.gFogColor.xyz;
        vec4 _753 = current;
        vec3 _757 = mix(r_4, _753.xyz, vec3(vFog));
        vec4 _1732 = _753;
        _1732.x = _757.x;
        _1732.y = _757.y;
        _1732.z = _757.z;
        current = _1732;
    }
    rhi_FragColor = current;
}

