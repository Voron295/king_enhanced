#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Scene3D.slang (PSVariant SCENE_DISCARD=0), не править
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
    bool _105 = STAGES > 0;
    highp vec4 full0;
    vec4 t0;
    if (_105)
    {
        if (S0_TEX != 0)
        {
            highp vec2 _690;
            if (S0_UV == 1)
            {
                _690 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _690 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _690 = vUv3;
                    }
                    else
                    {
                        _690 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                highp vec4 sampled = texture(tex0Full, _690);
                vec4 r = sampled;
                full0 = sampled;
                t0 = r;
            }
            else
            {
                full0 = vec4(1.0);
                t0 = texture(tex0, _690);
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
    bool _188 = STAGES > 1;
    highp vec4 full1;
    vec4 t1;
    highp vec2 uv;
    if (_188)
    {
        if (S1_TEX != 0)
        {
            highp vec2 _710;
            if (S1_UV == 1)
            {
                _710 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _710 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _710 = vUv3;
                    }
                    else
                    {
                        _710 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    highp vec4 _730;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        highp float _749 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        highp float _752 = cos(_749) * SceneMaterial_1.gStageBump.data[0].x;
                        highp float _754 = sin(_749) * SceneMaterial_1.gStageBump.data[0].x;
                        _730 = vec4(_752, _754, -_754, _752);
                    }
                    else
                    {
                        _730 = SceneMaterial_1.gStageBump.data[0];
                    }
                    highp vec2 _766 = ((full0.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _768 = _766.x;
                    highp float _771 = _766.y;
                    uv = _710 + vec2((_730.x * _768) + (_730.z * _771), (_730.y * _768) + (_730.w * _771));
                }
                else
                {
                    uv = _710;
                }
            }
            else
            {
                uv = _710;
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
    bool _321 = STAGES > 2;
    highp vec4 full2;
    vec4 t2;
    if (_321)
    {
        if (S2_TEX != 0)
        {
            highp vec2 _780;
            if (S2_UV == 1)
            {
                _780 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _780 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _780 = vUv3;
                    }
                    else
                    {
                        _780 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    highp vec4 _800;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        highp float _819 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        highp float _822 = cos(_819) * SceneMaterial_1.gStageBump.data[1].x;
                        highp float _824 = sin(_819) * SceneMaterial_1.gStageBump.data[1].x;
                        _800 = vec4(_822, _824, -_824, _822);
                    }
                    else
                    {
                        _800 = SceneMaterial_1.gStageBump.data[1];
                    }
                    highp vec2 _836 = ((full1.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _838 = _836.x;
                    highp float _841 = _836.y;
                    uv = _780 + vec2((_800.x * _838) + (_800.z * _841), (_800.y * _838) + (_800.w * _841));
                }
                else
                {
                    uv = _780;
                }
            }
            else
            {
                uv = _780;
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
    bool _372 = STAGES > 3;
    vec4 t3;
    if (_372)
    {
        if (S3_TEX != 0)
        {
            highp vec2 _850;
            if (S3_UV == 1)
            {
                _850 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _850 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _850 = vUv3;
                    }
                    else
                    {
                        _850 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    highp vec4 _870;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        highp float _889 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        highp float _892 = cos(_889) * SceneMaterial_1.gStageBump.data[2].x;
                        highp float _894 = sin(_889) * SceneMaterial_1.gStageBump.data[2].x;
                        _870 = vec4(_892, _894, -_894, _892);
                    }
                    else
                    {
                        _870 = SceneMaterial_1.gStageBump.data[2];
                    }
                    highp vec2 _906 = ((full2.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _908 = _906.x;
                    highp float _911 = _906.y;
                    uv = _850 + vec2((_870.x * _908) + (_870.z * _911), (_870.y * _908) + (_870.w * _911));
                }
                else
                {
                    uv = _850;
                }
            }
            else
            {
                uv = _850;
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
    vec4 current = vDiffuse;
    vec4 r_3 = SceneMaterial_1.gTextureFactor;
    if (_105)
    {
        int _934 = S0_COLOR_ARG1 & 15;
        vec4 _931;
        if (_934 == 0)
        {
            _931 = vDiffuse;
        }
        else
        {
            if (_934 == 2)
            {
                _931 = t0;
            }
            else
            {
                if (_934 == 3)
                {
                    _931 = r_3;
                }
                else
                {
                    _931 = current;
                }
            }
        }
        int _951 = S0_COLOR_ARG2 & 15;
        vec4 _948;
        if (_951 == 0)
        {
            _948 = vDiffuse;
        }
        else
        {
            if (_951 == 2)
            {
                _948 = t0;
            }
            else
            {
                if (_951 == 3)
                {
                    _948 = r_3;
                }
                else
                {
                    _948 = current;
                }
            }
        }
        vec4 _965;
        if (S0_COLOR_OP == 2)
        {
            _965 = _931;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _965 = _948;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _965 = _931 * _948;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _965 = (_931 * _948) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _965 = _931 + _948;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _965 = mix(_948, _931, vec4(t0.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _965 = mix(_948, _931, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _965 = mix(_948, _931, vec4(current.w));
                                    }
                                    else
                                    {
                                        _965 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1017 = S0_ALPHA_ARG1 & 15;
        vec4 _1014;
        if (_1017 == 0)
        {
            _1014 = vDiffuse;
        }
        else
        {
            if (_1017 == 2)
            {
                _1014 = t0;
            }
            else
            {
                if (_1017 == 3)
                {
                    _1014 = r_3;
                }
                else
                {
                    _1014 = current;
                }
            }
        }
        int _1034 = S0_ALPHA_ARG2 & 15;
        vec4 _1031;
        if (_1034 == 0)
        {
            _1031 = vDiffuse;
        }
        else
        {
            if (_1034 == 2)
            {
                _1031 = t0;
            }
            else
            {
                if (_1034 == 3)
                {
                    _1031 = r_3;
                }
                else
                {
                    _1031 = current;
                }
            }
        }
        vec4 _1048;
        if (S0_ALPHA_OP == 2)
        {
            _1048 = _1014;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _1048 = _1031;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _1048 = _1014 * _1031;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _1048 = (_1014 * _1031) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _1048 = _1014 + _1031;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _1048 = mix(_1031, _1014, vec4(t0.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _1048 = mix(_1031, _1014, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _1048 = mix(_1031, _1014, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1048 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_965.xyz, _1048.w);
    }
    if (_188)
    {
        int _1111 = S1_COLOR_ARG1 & 15;
        vec4 _1108;
        if (_1111 == 0)
        {
            _1108 = vDiffuse;
        }
        else
        {
            if (_1111 == 2)
            {
                _1108 = t1;
            }
            else
            {
                if (_1111 == 3)
                {
                    _1108 = r_3;
                }
                else
                {
                    _1108 = current;
                }
            }
        }
        int _1128 = S1_COLOR_ARG2 & 15;
        vec4 _1125;
        if (_1128 == 0)
        {
            _1125 = vDiffuse;
        }
        else
        {
            if (_1128 == 2)
            {
                _1125 = t1;
            }
            else
            {
                if (_1128 == 3)
                {
                    _1125 = r_3;
                }
                else
                {
                    _1125 = current;
                }
            }
        }
        vec4 _1142;
        if (S1_COLOR_OP == 2)
        {
            _1142 = _1108;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _1142 = _1125;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _1142 = _1108 * _1125;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _1142 = (_1108 * _1125) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _1142 = _1108 + _1125;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _1142 = mix(_1125, _1108, vec4(t1.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _1142 = mix(_1125, _1108, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _1142 = mix(_1125, _1108, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1142 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1194 = S1_ALPHA_ARG1 & 15;
        vec4 _1191;
        if (_1194 == 0)
        {
            _1191 = vDiffuse;
        }
        else
        {
            if (_1194 == 2)
            {
                _1191 = t1;
            }
            else
            {
                if (_1194 == 3)
                {
                    _1191 = r_3;
                }
                else
                {
                    _1191 = current;
                }
            }
        }
        int _1211 = S1_ALPHA_ARG2 & 15;
        vec4 _1208;
        if (_1211 == 0)
        {
            _1208 = vDiffuse;
        }
        else
        {
            if (_1211 == 2)
            {
                _1208 = t1;
            }
            else
            {
                if (_1211 == 3)
                {
                    _1208 = r_3;
                }
                else
                {
                    _1208 = current;
                }
            }
        }
        vec4 _1225;
        if (S1_ALPHA_OP == 2)
        {
            _1225 = _1191;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _1225 = _1208;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _1225 = _1191 * _1208;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _1225 = (_1191 * _1208) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _1225 = _1191 + _1208;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _1225 = mix(_1208, _1191, vec4(t1.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _1225 = mix(_1208, _1191, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _1225 = mix(_1208, _1191, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1225 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1142.xyz, _1225.w);
    }
    if (_321)
    {
        int _1288 = S2_COLOR_ARG1 & 15;
        vec4 _1285;
        if (_1288 == 0)
        {
            _1285 = vDiffuse;
        }
        else
        {
            if (_1288 == 2)
            {
                _1285 = t2;
            }
            else
            {
                if (_1288 == 3)
                {
                    _1285 = r_3;
                }
                else
                {
                    _1285 = current;
                }
            }
        }
        int _1305 = S2_COLOR_ARG2 & 15;
        vec4 _1302;
        if (_1305 == 0)
        {
            _1302 = vDiffuse;
        }
        else
        {
            if (_1305 == 2)
            {
                _1302 = t2;
            }
            else
            {
                if (_1305 == 3)
                {
                    _1302 = r_3;
                }
                else
                {
                    _1302 = current;
                }
            }
        }
        vec4 _1319;
        if (S2_COLOR_OP == 2)
        {
            _1319 = _1285;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _1319 = _1302;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _1319 = _1285 * _1302;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _1319 = (_1285 * _1302) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _1319 = _1285 + _1302;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _1319 = mix(_1302, _1285, vec4(t2.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _1319 = mix(_1302, _1285, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _1319 = mix(_1302, _1285, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1319 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1371 = S2_ALPHA_ARG1 & 15;
        vec4 _1368;
        if (_1371 == 0)
        {
            _1368 = vDiffuse;
        }
        else
        {
            if (_1371 == 2)
            {
                _1368 = t2;
            }
            else
            {
                if (_1371 == 3)
                {
                    _1368 = r_3;
                }
                else
                {
                    _1368 = current;
                }
            }
        }
        int _1388 = S2_ALPHA_ARG2 & 15;
        vec4 _1385;
        if (_1388 == 0)
        {
            _1385 = vDiffuse;
        }
        else
        {
            if (_1388 == 2)
            {
                _1385 = t2;
            }
            else
            {
                if (_1388 == 3)
                {
                    _1385 = r_3;
                }
                else
                {
                    _1385 = current;
                }
            }
        }
        vec4 _1402;
        if (S2_ALPHA_OP == 2)
        {
            _1402 = _1368;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _1402 = _1385;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _1402 = _1368 * _1385;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _1402 = (_1368 * _1385) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _1402 = _1368 + _1385;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _1402 = mix(_1385, _1368, vec4(t2.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _1402 = mix(_1385, _1368, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _1402 = mix(_1385, _1368, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1402 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1319.xyz, _1402.w);
    }
    if (_372)
    {
        int _1465 = S3_COLOR_ARG1 & 15;
        vec4 _1462;
        if (_1465 == 0)
        {
            _1462 = vDiffuse;
        }
        else
        {
            if (_1465 == 2)
            {
                _1462 = t3;
            }
            else
            {
                if (_1465 == 3)
                {
                    _1462 = r_3;
                }
                else
                {
                    _1462 = current;
                }
            }
        }
        int _1482 = S3_COLOR_ARG2 & 15;
        vec4 _1479;
        if (_1482 == 0)
        {
            _1479 = vDiffuse;
        }
        else
        {
            if (_1482 == 2)
            {
                _1479 = t3;
            }
            else
            {
                if (_1482 == 3)
                {
                    _1479 = r_3;
                }
                else
                {
                    _1479 = current;
                }
            }
        }
        vec4 _1496;
        if (S3_COLOR_OP == 2)
        {
            _1496 = _1462;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _1496 = _1479;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _1496 = _1462 * _1479;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _1496 = (_1462 * _1479) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _1496 = _1462 + _1479;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _1496 = mix(_1479, _1462, vec4(t3.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _1496 = mix(_1479, _1462, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _1496 = mix(_1479, _1462, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1496 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1548 = S3_ALPHA_ARG1 & 15;
        vec4 _1545;
        if (_1548 == 0)
        {
            _1545 = vDiffuse;
        }
        else
        {
            if (_1548 == 2)
            {
                _1545 = t3;
            }
            else
            {
                if (_1548 == 3)
                {
                    _1545 = r_3;
                }
                else
                {
                    _1545 = current;
                }
            }
        }
        int _1565 = S3_ALPHA_ARG2 & 15;
        vec4 _1562;
        if (_1565 == 0)
        {
            _1562 = vDiffuse;
        }
        else
        {
            if (_1565 == 2)
            {
                _1562 = t3;
            }
            else
            {
                if (_1565 == 3)
                {
                    _1562 = r_3;
                }
                else
                {
                    _1562 = current;
                }
            }
        }
        vec4 _1579;
        if (S3_ALPHA_OP == 2)
        {
            _1579 = _1545;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _1579 = _1562;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _1579 = _1545 * _1562;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _1579 = (_1545 * _1562) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _1579 = _1545 + _1562;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _1579 = mix(_1562, _1545, vec4(t3.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _1579 = mix(_1562, _1545, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _1579 = mix(_1562, _1545, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1579 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1496.xyz, _1579.w);
    }
    if (SPECULAR != 0)
    {
        vec4 _643 = current;
        vec3 _1634 = clamp(_643.xyz + vSpecular.xyz, vec3(0.0), vec3(1.0));
        vec4 _1645 = _643;
        _1645.x = _1634.x;
        _1645.y = _1634.y;
        _1645.z = _1634.z;
        current = _1645;
    }
    else
    {
        vec4 _622 = current;
        vec3 _1631 = clamp(_622.xyz, vec3(0.0), vec3(1.0));
        vec4 _1639 = _622;
        _1639.x = _1631.x;
        _1639.y = _1631.y;
        _1639.z = _1631.z;
        current = _1639;
    }
    if (FOG != 0)
    {
        vec3 r_4 = SceneEnvironment_1.gFogColor.xyz;
        vec4 _672 = current;
        vec3 _676 = mix(r_4, _672.xyz, vec3(vFog));
        vec4 _1651 = _672;
        _1651.x = _676.x;
        _1651.y = _676.y;
        _1651.z = _676.z;
        current = _1651;
    }
    rhi_FragColor = current;
}

