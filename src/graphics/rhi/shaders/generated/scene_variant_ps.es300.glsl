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
    highp vec4 gDialTint;
    highp vec4 gDialParams;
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
            highp vec2 _797;
            if (S0_UV == 1)
            {
                _797 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _797 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _797 = vUv3;
                    }
                    else
                    {
                        _797 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                highp vec4 sampled = texture(tex0Full, _797);
                vec4 r = sampled;
                full0 = sampled;
                t0 = r;
            }
            else
            {
                full0 = vec4(1.0);
                t0 = texture(tex0, _797);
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
    highp vec4 t1;
    highp vec2 uv;
    if (_188)
    {
        if (S1_TEX != 0)
        {
            highp vec2 _817;
            if (S1_UV == 1)
            {
                _817 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _817 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _817 = vUv3;
                    }
                    else
                    {
                        _817 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    highp vec4 _837;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        highp float _856 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        highp float _859 = cos(_856) * SceneMaterial_1.gStageBump.data[0].x;
                        highp float _861 = sin(_856) * SceneMaterial_1.gStageBump.data[0].x;
                        _837 = vec4(_859, _861, -_861, _859);
                    }
                    else
                    {
                        _837 = SceneMaterial_1.gStageBump.data[0];
                    }
                    highp vec2 _873 = ((full0.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _875 = _873.x;
                    highp float _878 = _873.y;
                    uv = _817 + vec2((_837.x * _875) + (_837.z * _878), (_837.y * _875) + (_837.w * _878));
                }
                else
                {
                    uv = _817;
                }
            }
            else
            {
                uv = _817;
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
                vec4 sampled_2 = texture(tex1, uv);
                highp vec4 _888;
                do
                {
                    if ((SceneMaterial_1.gMatFlags.w & 256) == 0)
                    {
                        _888 = sampled_2;
                        break;
                    }
                    float _899 = sampled_2.w;
                    bool _900 = _899 > 0.5;
                    highp vec3 _889;
                    if (_900)
                    {
                        _889 = vec3(SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z);
                    }
                    else
                    {
                        _889 = SceneEnvironment_1.gDialTint.xyz * SceneEnvironment_1.gDialParams.y;
                    }
                    highp vec3 _920 = _889;
                    highp vec3 _921 = sampled_2.xyz * _920;
                    highp float _927 = max(max(_921.x, _921.y), max(_921.z, 0.001000000047497451305389404296875));
                    highp vec3 _934 = _921 * ((0.800000011920928955078125 * (1.0 - exp(_927 * (-1.25)))) / _927);
                    if (!_900)
                    {
                        _889 = _934 + (SceneEnvironment_1.gDialTint.xyz * ((SceneEnvironment_1.gDialParams.x * _899) * (1.0 - dot(t0.xyz, vec3(0.2989999949932098388671875, 0.58700001239776611328125, 0.114000000059604644775390625)))));
                    }
                    else
                    {
                        _889 = _934;
                    }
                    _888 = vec4(_889 * SceneEnvironment_1.gDialTint.w, _899);
                    break;
                } while(false);
                full1 = vec4(1.0);
                t1 = _888;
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
    bool _427 = STAGES > 2;
    highp vec4 full2;
    vec4 t2;
    if (_427)
    {
        if (S2_TEX != 0)
        {
            highp vec2 _961;
            if (S2_UV == 1)
            {
                _961 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _961 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _961 = vUv3;
                    }
                    else
                    {
                        _961 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    highp vec4 _981;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        highp float _1000 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        highp float _1003 = cos(_1000) * SceneMaterial_1.gStageBump.data[1].x;
                        highp float _1005 = sin(_1000) * SceneMaterial_1.gStageBump.data[1].x;
                        _981 = vec4(_1003, _1005, -_1005, _1003);
                    }
                    else
                    {
                        _981 = SceneMaterial_1.gStageBump.data[1];
                    }
                    highp vec2 _1017 = ((full1.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _1019 = _1017.x;
                    highp float _1022 = _1017.y;
                    uv = _961 + vec2((_981.x * _1019) + (_981.z * _1022), (_981.y * _1019) + (_981.w * _1022));
                }
                else
                {
                    uv = _961;
                }
            }
            else
            {
                uv = _961;
            }
            if (S2_COLOR_OP == 22)
            {
                highp vec4 sampled_3 = texture(tex2Full, uv);
                vec4 r_2 = sampled_3;
                full2 = sampled_3;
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
    bool _478 = STAGES > 3;
    vec4 t3;
    if (_478)
    {
        if (S3_TEX != 0)
        {
            highp vec2 _1031;
            if (S3_UV == 1)
            {
                _1031 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _1031 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _1031 = vUv3;
                    }
                    else
                    {
                        _1031 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    highp vec4 _1051;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        highp float _1070 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        highp float _1073 = cos(_1070) * SceneMaterial_1.gStageBump.data[2].x;
                        highp float _1075 = sin(_1070) * SceneMaterial_1.gStageBump.data[2].x;
                        _1051 = vec4(_1073, _1075, -_1075, _1073);
                    }
                    else
                    {
                        _1051 = SceneMaterial_1.gStageBump.data[2];
                    }
                    highp vec2 _1087 = ((full2.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _1089 = _1087.x;
                    highp float _1092 = _1087.y;
                    uv = _1031 + vec2((_1051.x * _1089) + (_1051.z * _1092), (_1051.y * _1089) + (_1051.w * _1092));
                }
                else
                {
                    uv = _1031;
                }
            }
            else
            {
                uv = _1031;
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
    highp vec4 current = vDiffuse;
    vec4 r_3 = SceneMaterial_1.gTextureFactor;
    if (_105)
    {
        int _1115 = S0_COLOR_ARG1 & 15;
        highp vec4 _1112;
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
        int _1132 = S0_COLOR_ARG2 & 15;
        highp vec4 _1129;
        if (_1132 == 0)
        {
            _1129 = vDiffuse;
        }
        else
        {
            if (_1132 == 2)
            {
                _1129 = t0;
            }
            else
            {
                if (_1132 == 3)
                {
                    _1129 = r_3;
                }
                else
                {
                    _1129 = current;
                }
            }
        }
        highp vec4 _1146;
        if (S0_COLOR_OP == 2)
        {
            _1146 = _1112;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _1146 = _1129;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _1146 = _1112 * _1129;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _1146 = (_1112 * _1129) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _1146 = _1112 + _1129;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _1146 = mix(_1129, _1112, vec4(t0.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _1146 = mix(_1129, _1112, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _1146 = mix(_1129, _1112, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1146 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1198 = S0_ALPHA_ARG1 & 15;
        highp vec4 _1195;
        if (_1198 == 0)
        {
            _1195 = vDiffuse;
        }
        else
        {
            if (_1198 == 2)
            {
                _1195 = t0;
            }
            else
            {
                if (_1198 == 3)
                {
                    _1195 = r_3;
                }
                else
                {
                    _1195 = current;
                }
            }
        }
        int _1215 = S0_ALPHA_ARG2 & 15;
        highp vec4 _1212;
        if (_1215 == 0)
        {
            _1212 = vDiffuse;
        }
        else
        {
            if (_1215 == 2)
            {
                _1212 = t0;
            }
            else
            {
                if (_1215 == 3)
                {
                    _1212 = r_3;
                }
                else
                {
                    _1212 = current;
                }
            }
        }
        highp vec4 _1229;
        if (S0_ALPHA_OP == 2)
        {
            _1229 = _1195;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _1229 = _1212;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _1229 = _1195 * _1212;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _1229 = (_1195 * _1212) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _1229 = _1195 + _1212;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _1229 = mix(_1212, _1195, vec4(t0.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _1229 = mix(_1212, _1195, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _1229 = mix(_1212, _1195, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1229 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1146.xyz, _1229.w);
    }
    if (_188)
    {
        int _1292 = S1_COLOR_ARG1 & 15;
        highp vec4 _1289;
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
        int _1309 = S1_COLOR_ARG2 & 15;
        highp vec4 _1306;
        if (_1309 == 0)
        {
            _1306 = vDiffuse;
        }
        else
        {
            if (_1309 == 2)
            {
                _1306 = t1;
            }
            else
            {
                if (_1309 == 3)
                {
                    _1306 = r_3;
                }
                else
                {
                    _1306 = current;
                }
            }
        }
        highp vec4 _1323;
        if (S1_COLOR_OP == 2)
        {
            _1323 = _1289;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _1323 = _1306;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _1323 = _1289 * _1306;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _1323 = (_1289 * _1306) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _1323 = _1289 + _1306;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _1323 = mix(_1306, _1289, vec4(t1.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _1323 = mix(_1306, _1289, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _1323 = mix(_1306, _1289, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1323 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1375 = S1_ALPHA_ARG1 & 15;
        highp vec4 _1372;
        if (_1375 == 0)
        {
            _1372 = vDiffuse;
        }
        else
        {
            if (_1375 == 2)
            {
                _1372 = t1;
            }
            else
            {
                if (_1375 == 3)
                {
                    _1372 = r_3;
                }
                else
                {
                    _1372 = current;
                }
            }
        }
        int _1392 = S1_ALPHA_ARG2 & 15;
        highp vec4 _1389;
        if (_1392 == 0)
        {
            _1389 = vDiffuse;
        }
        else
        {
            if (_1392 == 2)
            {
                _1389 = t1;
            }
            else
            {
                if (_1392 == 3)
                {
                    _1389 = r_3;
                }
                else
                {
                    _1389 = current;
                }
            }
        }
        highp vec4 _1406;
        if (S1_ALPHA_OP == 2)
        {
            _1406 = _1372;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _1406 = _1389;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _1406 = _1372 * _1389;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _1406 = (_1372 * _1389) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _1406 = _1372 + _1389;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _1406 = mix(_1389, _1372, vec4(t1.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _1406 = mix(_1389, _1372, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _1406 = mix(_1389, _1372, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1406 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1323.xyz, _1406.w);
    }
    if (_427)
    {
        int _1469 = S2_COLOR_ARG1 & 15;
        highp vec4 _1466;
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
        int _1486 = S2_COLOR_ARG2 & 15;
        highp vec4 _1483;
        if (_1486 == 0)
        {
            _1483 = vDiffuse;
        }
        else
        {
            if (_1486 == 2)
            {
                _1483 = t2;
            }
            else
            {
                if (_1486 == 3)
                {
                    _1483 = r_3;
                }
                else
                {
                    _1483 = current;
                }
            }
        }
        highp vec4 _1500;
        if (S2_COLOR_OP == 2)
        {
            _1500 = _1466;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _1500 = _1483;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _1500 = _1466 * _1483;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _1500 = (_1466 * _1483) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _1500 = _1466 + _1483;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _1500 = mix(_1483, _1466, vec4(t2.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _1500 = mix(_1483, _1466, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _1500 = mix(_1483, _1466, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1500 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1552 = S2_ALPHA_ARG1 & 15;
        highp vec4 _1549;
        if (_1552 == 0)
        {
            _1549 = vDiffuse;
        }
        else
        {
            if (_1552 == 2)
            {
                _1549 = t2;
            }
            else
            {
                if (_1552 == 3)
                {
                    _1549 = r_3;
                }
                else
                {
                    _1549 = current;
                }
            }
        }
        int _1569 = S2_ALPHA_ARG2 & 15;
        highp vec4 _1566;
        if (_1569 == 0)
        {
            _1566 = vDiffuse;
        }
        else
        {
            if (_1569 == 2)
            {
                _1566 = t2;
            }
            else
            {
                if (_1569 == 3)
                {
                    _1566 = r_3;
                }
                else
                {
                    _1566 = current;
                }
            }
        }
        highp vec4 _1583;
        if (S2_ALPHA_OP == 2)
        {
            _1583 = _1549;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _1583 = _1566;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _1583 = _1549 * _1566;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _1583 = (_1549 * _1566) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _1583 = _1549 + _1566;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _1583 = mix(_1566, _1549, vec4(t2.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _1583 = mix(_1566, _1549, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _1583 = mix(_1566, _1549, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1583 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1500.xyz, _1583.w);
    }
    if (_478)
    {
        int _1646 = S3_COLOR_ARG1 & 15;
        highp vec4 _1643;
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
        int _1663 = S3_COLOR_ARG2 & 15;
        highp vec4 _1660;
        if (_1663 == 0)
        {
            _1660 = vDiffuse;
        }
        else
        {
            if (_1663 == 2)
            {
                _1660 = t3;
            }
            else
            {
                if (_1663 == 3)
                {
                    _1660 = r_3;
                }
                else
                {
                    _1660 = current;
                }
            }
        }
        highp vec4 _1677;
        if (S3_COLOR_OP == 2)
        {
            _1677 = _1643;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _1677 = _1660;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _1677 = _1643 * _1660;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _1677 = (_1643 * _1660) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _1677 = _1643 + _1660;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _1677 = mix(_1660, _1643, vec4(t3.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _1677 = mix(_1660, _1643, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _1677 = mix(_1660, _1643, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1677 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1729 = S3_ALPHA_ARG1 & 15;
        highp vec4 _1726;
        if (_1729 == 0)
        {
            _1726 = vDiffuse;
        }
        else
        {
            if (_1729 == 2)
            {
                _1726 = t3;
            }
            else
            {
                if (_1729 == 3)
                {
                    _1726 = r_3;
                }
                else
                {
                    _1726 = current;
                }
            }
        }
        int _1746 = S3_ALPHA_ARG2 & 15;
        highp vec4 _1743;
        if (_1746 == 0)
        {
            _1743 = vDiffuse;
        }
        else
        {
            if (_1746 == 2)
            {
                _1743 = t3;
            }
            else
            {
                if (_1746 == 3)
                {
                    _1743 = r_3;
                }
                else
                {
                    _1743 = current;
                }
            }
        }
        highp vec4 _1760;
        if (S3_ALPHA_OP == 2)
        {
            _1760 = _1726;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _1760 = _1743;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _1760 = _1726 * _1743;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _1760 = (_1726 * _1743) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _1760 = _1726 + _1743;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _1760 = mix(_1743, _1726, vec4(t3.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _1760 = mix(_1743, _1726, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _1760 = mix(_1743, _1726, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1760 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1677.xyz, _1760.w);
    }
    if (SPECULAR != 0)
    {
        highp vec4 _747 = current;
        highp vec3 _1814 = clamp(_747.xyz + vSpecular.xyz, vec3(0.0), vec3(1.0));
        highp vec4 _1827 = _747;
        _1827.x = _1814.x;
        _1827.y = _1814.y;
        _1827.z = _1814.z;
        current = _1827;
    }
    else
    {
        highp vec4 _726 = current;
        highp vec3 _1811 = clamp(_726.xyz, vec3(0.0), vec3(1.0));
        highp vec4 _1821 = _726;
        _1821.x = _1811.x;
        _1821.y = _1811.y;
        _1821.z = _1811.z;
        current = _1821;
    }
    if (FOG != 0)
    {
        vec3 r_4 = SceneEnvironment_1.gFogColor.xyz;
        highp vec4 _769 = current;
        highp vec3 _773 = mix(r_4, _769.xyz, vec3(vFog));
        highp vec4 _1833 = _769;
        _1833.x = _773.x;
        _1833.y = _773.y;
        _1833.z = _773.z;
        current = _1833;
    }
    rhi_FragColor = current;
}

