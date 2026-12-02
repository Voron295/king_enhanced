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
    bool _133 = STAGES > 0;
    highp vec4 full0;
    vec4 t0;
    if (_133)
    {
        if (S0_TEX != 0)
        {
            highp vec2 _877;
            if (S0_UV == 1)
            {
                _877 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _877 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _877 = vUv3;
                    }
                    else
                    {
                        _877 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                highp vec4 sampled = texture(tex0Full, _877);
                vec4 r = sampled;
                full0 = sampled;
                t0 = r;
            }
            else
            {
                full0 = vec4(1.0);
                t0 = texture(tex0, _877);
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
    highp vec4 t1;
    highp vec2 uv;
    if (_216)
    {
        if (S1_TEX != 0)
        {
            highp vec2 _897;
            if (S1_UV == 1)
            {
                _897 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _897 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _897 = vUv3;
                    }
                    else
                    {
                        _897 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    highp vec4 _917;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        highp float _936 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        highp float _939 = cos(_936) * SceneMaterial_1.gStageBump.data[0].x;
                        highp float _941 = sin(_936) * SceneMaterial_1.gStageBump.data[0].x;
                        _917 = vec4(_939, _941, -_941, _939);
                    }
                    else
                    {
                        _917 = SceneMaterial_1.gStageBump.data[0];
                    }
                    highp vec2 _953 = ((full0.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _955 = _953.x;
                    highp float _958 = _953.y;
                    uv = _897 + vec2((_917.x * _955) + (_917.z * _958), (_917.y * _955) + (_917.w * _958));
                }
                else
                {
                    uv = _897;
                }
            }
            else
            {
                uv = _897;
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
                highp vec4 _968;
                do
                {
                    if ((SceneMaterial_1.gMatFlags.w & 256) == 0)
                    {
                        _968 = sampled_2;
                        break;
                    }
                    float _979 = sampled_2.w;
                    bool _980 = _979 > 0.5;
                    highp vec3 _969;
                    if (_980)
                    {
                        _969 = vec3(SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z);
                    }
                    else
                    {
                        _969 = SceneEnvironment_1.gDialTint.xyz * SceneEnvironment_1.gDialParams.y;
                    }
                    highp vec3 _1000 = _969;
                    highp vec3 _1001 = sampled_2.xyz * _1000;
                    highp float _1007 = max(max(_1001.x, _1001.y), max(_1001.z, 0.001000000047497451305389404296875));
                    highp vec3 _1014 = _1001 * ((0.800000011920928955078125 * (1.0 - exp(_1007 * (-1.25)))) / _1007);
                    if (!_980)
                    {
                        _969 = _1014 + (SceneEnvironment_1.gDialTint.xyz * ((SceneEnvironment_1.gDialParams.x * _979) * (1.0 - dot(t0.xyz, vec3(0.2989999949932098388671875, 0.58700001239776611328125, 0.114000000059604644775390625)))));
                    }
                    else
                    {
                        _969 = _1014;
                    }
                    _968 = vec4(_969 * SceneEnvironment_1.gDialTint.w, _979);
                    break;
                } while(false);
                full1 = vec4(1.0);
                t1 = _968;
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
    bool _455 = STAGES > 2;
    highp vec4 full2;
    vec4 t2;
    if (_455)
    {
        if (S2_TEX != 0)
        {
            highp vec2 _1041;
            if (S2_UV == 1)
            {
                _1041 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _1041 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _1041 = vUv3;
                    }
                    else
                    {
                        _1041 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    highp vec4 _1061;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        highp float _1080 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        highp float _1083 = cos(_1080) * SceneMaterial_1.gStageBump.data[1].x;
                        highp float _1085 = sin(_1080) * SceneMaterial_1.gStageBump.data[1].x;
                        _1061 = vec4(_1083, _1085, -_1085, _1083);
                    }
                    else
                    {
                        _1061 = SceneMaterial_1.gStageBump.data[1];
                    }
                    highp vec2 _1097 = ((full1.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _1099 = _1097.x;
                    highp float _1102 = _1097.y;
                    uv = _1041 + vec2((_1061.x * _1099) + (_1061.z * _1102), (_1061.y * _1099) + (_1061.w * _1102));
                }
                else
                {
                    uv = _1041;
                }
            }
            else
            {
                uv = _1041;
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
    bool _506 = STAGES > 3;
    vec4 t3;
    if (_506)
    {
        if (S3_TEX != 0)
        {
            highp vec2 _1111;
            if (S3_UV == 1)
            {
                _1111 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _1111 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _1111 = vUv3;
                    }
                    else
                    {
                        _1111 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    highp vec4 _1131;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        highp float _1150 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        highp float _1153 = cos(_1150) * SceneMaterial_1.gStageBump.data[2].x;
                        highp float _1155 = sin(_1150) * SceneMaterial_1.gStageBump.data[2].x;
                        _1131 = vec4(_1153, _1155, -_1155, _1153);
                    }
                    else
                    {
                        _1131 = SceneMaterial_1.gStageBump.data[2];
                    }
                    highp vec2 _1167 = ((full2.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _1169 = _1167.x;
                    highp float _1172 = _1167.y;
                    uv = _1111 + vec2((_1131.x * _1169) + (_1131.z * _1172), (_1131.y * _1169) + (_1131.w * _1172));
                }
                else
                {
                    uv = _1111;
                }
            }
            else
            {
                uv = _1111;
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
    if (_455)
    {
        if (S2_TEX == 2)
        {
            if (t2.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_506)
    {
        if (S3_TEX == 2)
        {
            if (t3.w < 0.5)
            {
                discard;
            }
        }
    }
    highp vec4 current = vDiffuse;
    vec4 r_3 = SceneMaterial_1.gTextureFactor;
    if (_133)
    {
        int _1195 = S0_COLOR_ARG1 & 15;
        highp vec4 _1192;
        if (_1195 == 0)
        {
            _1192 = vDiffuse;
        }
        else
        {
            if (_1195 == 2)
            {
                _1192 = t0;
            }
            else
            {
                if (_1195 == 3)
                {
                    _1192 = r_3;
                }
                else
                {
                    _1192 = current;
                }
            }
        }
        int _1212 = S0_COLOR_ARG2 & 15;
        highp vec4 _1209;
        if (_1212 == 0)
        {
            _1209 = vDiffuse;
        }
        else
        {
            if (_1212 == 2)
            {
                _1209 = t0;
            }
            else
            {
                if (_1212 == 3)
                {
                    _1209 = r_3;
                }
                else
                {
                    _1209 = current;
                }
            }
        }
        highp vec4 _1226;
        if (S0_COLOR_OP == 2)
        {
            _1226 = _1192;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _1226 = _1209;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _1226 = _1192 * _1209;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _1226 = (_1192 * _1209) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _1226 = _1192 + _1209;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _1226 = mix(_1209, _1192, vec4(t0.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _1226 = mix(_1209, _1192, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _1226 = mix(_1209, _1192, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1226 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1278 = S0_ALPHA_ARG1 & 15;
        highp vec4 _1275;
        if (_1278 == 0)
        {
            _1275 = vDiffuse;
        }
        else
        {
            if (_1278 == 2)
            {
                _1275 = t0;
            }
            else
            {
                if (_1278 == 3)
                {
                    _1275 = r_3;
                }
                else
                {
                    _1275 = current;
                }
            }
        }
        int _1295 = S0_ALPHA_ARG2 & 15;
        highp vec4 _1292;
        if (_1295 == 0)
        {
            _1292 = vDiffuse;
        }
        else
        {
            if (_1295 == 2)
            {
                _1292 = t0;
            }
            else
            {
                if (_1295 == 3)
                {
                    _1292 = r_3;
                }
                else
                {
                    _1292 = current;
                }
            }
        }
        highp vec4 _1309;
        if (S0_ALPHA_OP == 2)
        {
            _1309 = _1275;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _1309 = _1292;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _1309 = _1275 * _1292;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _1309 = (_1275 * _1292) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _1309 = _1275 + _1292;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _1309 = mix(_1292, _1275, vec4(t0.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _1309 = mix(_1292, _1275, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _1309 = mix(_1292, _1275, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1309 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1226.xyz, _1309.w);
    }
    if (_216)
    {
        int _1372 = S1_COLOR_ARG1 & 15;
        highp vec4 _1369;
        if (_1372 == 0)
        {
            _1369 = vDiffuse;
        }
        else
        {
            if (_1372 == 2)
            {
                _1369 = t1;
            }
            else
            {
                if (_1372 == 3)
                {
                    _1369 = r_3;
                }
                else
                {
                    _1369 = current;
                }
            }
        }
        int _1389 = S1_COLOR_ARG2 & 15;
        highp vec4 _1386;
        if (_1389 == 0)
        {
            _1386 = vDiffuse;
        }
        else
        {
            if (_1389 == 2)
            {
                _1386 = t1;
            }
            else
            {
                if (_1389 == 3)
                {
                    _1386 = r_3;
                }
                else
                {
                    _1386 = current;
                }
            }
        }
        highp vec4 _1403;
        if (S1_COLOR_OP == 2)
        {
            _1403 = _1369;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _1403 = _1386;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _1403 = _1369 * _1386;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _1403 = (_1369 * _1386) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _1403 = _1369 + _1386;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _1403 = mix(_1386, _1369, vec4(t1.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _1403 = mix(_1386, _1369, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _1403 = mix(_1386, _1369, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1403 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1455 = S1_ALPHA_ARG1 & 15;
        highp vec4 _1452;
        if (_1455 == 0)
        {
            _1452 = vDiffuse;
        }
        else
        {
            if (_1455 == 2)
            {
                _1452 = t1;
            }
            else
            {
                if (_1455 == 3)
                {
                    _1452 = r_3;
                }
                else
                {
                    _1452 = current;
                }
            }
        }
        int _1472 = S1_ALPHA_ARG2 & 15;
        highp vec4 _1469;
        if (_1472 == 0)
        {
            _1469 = vDiffuse;
        }
        else
        {
            if (_1472 == 2)
            {
                _1469 = t1;
            }
            else
            {
                if (_1472 == 3)
                {
                    _1469 = r_3;
                }
                else
                {
                    _1469 = current;
                }
            }
        }
        highp vec4 _1486;
        if (S1_ALPHA_OP == 2)
        {
            _1486 = _1452;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _1486 = _1469;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _1486 = _1452 * _1469;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _1486 = (_1452 * _1469) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _1486 = _1452 + _1469;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _1486 = mix(_1469, _1452, vec4(t1.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _1486 = mix(_1469, _1452, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _1486 = mix(_1469, _1452, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1486 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1403.xyz, _1486.w);
    }
    if (_455)
    {
        int _1549 = S2_COLOR_ARG1 & 15;
        highp vec4 _1546;
        if (_1549 == 0)
        {
            _1546 = vDiffuse;
        }
        else
        {
            if (_1549 == 2)
            {
                _1546 = t2;
            }
            else
            {
                if (_1549 == 3)
                {
                    _1546 = r_3;
                }
                else
                {
                    _1546 = current;
                }
            }
        }
        int _1566 = S2_COLOR_ARG2 & 15;
        highp vec4 _1563;
        if (_1566 == 0)
        {
            _1563 = vDiffuse;
        }
        else
        {
            if (_1566 == 2)
            {
                _1563 = t2;
            }
            else
            {
                if (_1566 == 3)
                {
                    _1563 = r_3;
                }
                else
                {
                    _1563 = current;
                }
            }
        }
        highp vec4 _1580;
        if (S2_COLOR_OP == 2)
        {
            _1580 = _1546;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _1580 = _1563;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _1580 = _1546 * _1563;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _1580 = (_1546 * _1563) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _1580 = _1546 + _1563;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _1580 = mix(_1563, _1546, vec4(t2.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _1580 = mix(_1563, _1546, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _1580 = mix(_1563, _1546, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1580 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1632 = S2_ALPHA_ARG1 & 15;
        highp vec4 _1629;
        if (_1632 == 0)
        {
            _1629 = vDiffuse;
        }
        else
        {
            if (_1632 == 2)
            {
                _1629 = t2;
            }
            else
            {
                if (_1632 == 3)
                {
                    _1629 = r_3;
                }
                else
                {
                    _1629 = current;
                }
            }
        }
        int _1649 = S2_ALPHA_ARG2 & 15;
        highp vec4 _1646;
        if (_1649 == 0)
        {
            _1646 = vDiffuse;
        }
        else
        {
            if (_1649 == 2)
            {
                _1646 = t2;
            }
            else
            {
                if (_1649 == 3)
                {
                    _1646 = r_3;
                }
                else
                {
                    _1646 = current;
                }
            }
        }
        highp vec4 _1663;
        if (S2_ALPHA_OP == 2)
        {
            _1663 = _1629;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _1663 = _1646;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _1663 = _1629 * _1646;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _1663 = (_1629 * _1646) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _1663 = _1629 + _1646;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _1663 = mix(_1646, _1629, vec4(t2.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _1663 = mix(_1646, _1629, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _1663 = mix(_1646, _1629, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1663 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1580.xyz, _1663.w);
    }
    if (_506)
    {
        int _1726 = S3_COLOR_ARG1 & 15;
        highp vec4 _1723;
        if (_1726 == 0)
        {
            _1723 = vDiffuse;
        }
        else
        {
            if (_1726 == 2)
            {
                _1723 = t3;
            }
            else
            {
                if (_1726 == 3)
                {
                    _1723 = r_3;
                }
                else
                {
                    _1723 = current;
                }
            }
        }
        int _1743 = S3_COLOR_ARG2 & 15;
        highp vec4 _1740;
        if (_1743 == 0)
        {
            _1740 = vDiffuse;
        }
        else
        {
            if (_1743 == 2)
            {
                _1740 = t3;
            }
            else
            {
                if (_1743 == 3)
                {
                    _1740 = r_3;
                }
                else
                {
                    _1740 = current;
                }
            }
        }
        highp vec4 _1757;
        if (S3_COLOR_OP == 2)
        {
            _1757 = _1723;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _1757 = _1740;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _1757 = _1723 * _1740;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _1757 = (_1723 * _1740) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _1757 = _1723 + _1740;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _1757 = mix(_1740, _1723, vec4(t3.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _1757 = mix(_1740, _1723, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _1757 = mix(_1740, _1723, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1757 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1809 = S3_ALPHA_ARG1 & 15;
        highp vec4 _1806;
        if (_1809 == 0)
        {
            _1806 = vDiffuse;
        }
        else
        {
            if (_1809 == 2)
            {
                _1806 = t3;
            }
            else
            {
                if (_1809 == 3)
                {
                    _1806 = r_3;
                }
                else
                {
                    _1806 = current;
                }
            }
        }
        int _1826 = S3_ALPHA_ARG2 & 15;
        highp vec4 _1823;
        if (_1826 == 0)
        {
            _1823 = vDiffuse;
        }
        else
        {
            if (_1826 == 2)
            {
                _1823 = t3;
            }
            else
            {
                if (_1826 == 3)
                {
                    _1823 = r_3;
                }
                else
                {
                    _1823 = current;
                }
            }
        }
        highp vec4 _1840;
        if (S3_ALPHA_OP == 2)
        {
            _1840 = _1806;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _1840 = _1823;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _1840 = _1806 * _1823;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _1840 = (_1806 * _1823) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _1840 = _1806 + _1823;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _1840 = mix(_1823, _1806, vec4(t3.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _1840 = mix(_1823, _1806, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _1840 = mix(_1823, _1806, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1840 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1757.xyz, _1840.w);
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
        highp vec4 _827 = current;
        highp vec3 _1894 = clamp(_827.xyz + vSpecular.xyz, vec3(0.0), vec3(1.0));
        highp vec4 _1907 = _827;
        _1907.x = _1894.x;
        _1907.y = _1894.y;
        _1907.z = _1894.z;
        current = _1907;
    }
    else
    {
        highp vec4 _806 = current;
        highp vec3 _1891 = clamp(_806.xyz, vec3(0.0), vec3(1.0));
        highp vec4 _1901 = _806;
        _1901.x = _1891.x;
        _1901.y = _1891.y;
        _1901.z = _1891.z;
        current = _1901;
    }
    if (FOG != 0)
    {
        vec3 r_4 = SceneEnvironment_1.gFogColor.xyz;
        highp vec4 _849 = current;
        highp vec3 _853 = mix(r_4, _849.xyz, vec3(vFog));
        highp vec4 _1913 = _849;
        _1913.x = _853.x;
        _1913.y = _853.y;
        _1913.z = _853.z;
        current = _1913;
    }
    rhi_FragColor = current;
}

