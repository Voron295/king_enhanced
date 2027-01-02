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

#ifndef SPIRV_CROSS_CONSTANT_ID_36
#define SPIRV_CROSS_CONSTANT_ID_36 0
#endif
const int BACKDROP = SPIRV_CROSS_CONSTANT_ID_36;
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
    highp vec4 gFrameBackdrop;
    highp vec4 gFrameRefract;
} SceneFrame_1;

layout(std140) uniform SceneEnvironment
{
    highp vec4 gAmbient;
    highp vec4 gFogColor;
    highp vec4 gFogRange;
    ivec4 gLightCount;
    _Array_std140_Light8 gLights;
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
    bool _139 = STAGES > 0;
    highp vec4 full0;
    vec4 t0;
    if (_139)
    {
        if (S0_TEX != 0)
        {
            highp vec2 _919;
            if (S0_UV == 1)
            {
                _919 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _919 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _919 = vUv3;
                    }
                    else
                    {
                        _919 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                highp vec4 sampled = texture(tex0Full, _919);
                vec4 r = sampled;
                full0 = sampled;
                t0 = r;
            }
            else
            {
                full0 = vec4(1.0);
                t0 = texture(tex0, _919);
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
    bool _222 = STAGES > 1;
    highp vec4 full1;
    highp vec4 t1;
    highp vec2 uv;
    if (_222)
    {
        if (S1_TEX != 0)
        {
            highp vec2 _939;
            if (S1_UV == 1)
            {
                _939 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _939 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _939 = vUv3;
                    }
                    else
                    {
                        _939 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    highp vec4 _959;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        highp float _978 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        highp float _981 = cos(_978) * SceneMaterial_1.gStageBump.data[0].x;
                        highp float _983 = sin(_978) * SceneMaterial_1.gStageBump.data[0].x;
                        _959 = vec4(_981, _983, -_983, _981);
                    }
                    else
                    {
                        _959 = SceneMaterial_1.gStageBump.data[0];
                    }
                    highp vec2 _995 = ((full0.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _997 = _995.x;
                    highp float _1000 = _995.y;
                    uv = _939 + vec2((_959.x * _997) + (_959.z * _1000), (_959.y * _997) + (_959.w * _1000));
                }
                else
                {
                    uv = _939;
                }
            }
            else
            {
                uv = _939;
            }
            if (BACKDROP != 0)
            {
                highp vec2 _1009;
                if (S0_UV == 1)
                {
                    _1009 = vUv1;
                }
                else
                {
                    if (S0_UV == 2)
                    {
                        _1009 = vUv2;
                    }
                    else
                    {
                        if (S0_UV == 3)
                        {
                            _1009 = vUv3;
                        }
                        else
                        {
                            _1009 = vUv0;
                        }
                    }
                }
                highp vec2 _1031 = dFdx(_1009);
                highp vec2 _1034 = dFdy(_1009);
                if (t0.w > 0.0)
                {
                    uvec2 _1041 = uvec2(textureSize(tex0, 0));
                    highp vec2 _1048 = vec2(float(_1041.x), float(_1041.y));
                    vec2 _1057 = ((textureLod(tex0, _1009, 0.0).xy * 255.0) - vec2(128.0)) * vec2(0.0041666668839752674102783203125);
                    highp vec2 _1058 = _1031 * _1048;
                    highp vec2 _1059 = _1034 * _1048;
                    highp vec2 _1068 = vec2(dot(_1057, _1058), dot(_1057, _1059)) / vec2(max(max(length(_1058), length(_1059)), 9.9999999747524270787835121154785e-07));
                    highp vec2 _1077 = vec2(SceneFrame_1.gFrameBackdrop.x / SceneFrame_1.gFrameBackdrop.y, 1.0);
                    highp vec2 _1086 = (gl_FragCoord.xy * SceneFrame_1.gFrameBackdrop.xy) + ((_1068 * SceneFrame_1.gFrameRefract.x) * _1077);
                    highp vec2 _1089 = _1077 * SceneFrame_1.gFrameRefract.y;
                    highp float _1101 = _1089.x;
                    highp float _1102 = _1089.y;
                    t1 = vec4((((textureLod(tex1, _1086 + _1089, 0.0).xyz + textureLod(tex1, _1086 - _1089, 0.0).xyz) + textureLod(tex1, _1086 + vec2(_1101, -_1102), 0.0).xyz) + textureLod(tex1, _1086 + vec2(-_1101, _1102), 0.0).xyz) * (0.25 * (1.0 - (SceneFrame_1.gFrameRefract.z * clamp(2.0 * length(_1068), 0.0, 1.0)))), 1.0);
                }
                else
                {
                    t1 = vec4(1.0);
                }
                full1 = vec4(1.0);
            }
            else
            {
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
    bool _500 = STAGES > 2;
    highp vec4 full2;
    vec4 t2;
    if (_500)
    {
        if (S2_TEX != 0)
        {
            highp vec2 _1129;
            if (S2_UV == 1)
            {
                _1129 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _1129 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _1129 = vUv3;
                    }
                    else
                    {
                        _1129 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    highp vec4 _1149;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        highp float _1168 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        highp float _1171 = cos(_1168) * SceneMaterial_1.gStageBump.data[1].x;
                        highp float _1173 = sin(_1168) * SceneMaterial_1.gStageBump.data[1].x;
                        _1149 = vec4(_1171, _1173, -_1173, _1171);
                    }
                    else
                    {
                        _1149 = SceneMaterial_1.gStageBump.data[1];
                    }
                    highp vec2 _1185 = ((full1.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _1187 = _1185.x;
                    highp float _1190 = _1185.y;
                    uv = _1129 + vec2((_1149.x * _1187) + (_1149.z * _1190), (_1149.y * _1187) + (_1149.w * _1190));
                }
                else
                {
                    uv = _1129;
                }
            }
            else
            {
                uv = _1129;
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
    bool _551 = STAGES > 3;
    vec4 t3;
    if (_551)
    {
        if (S3_TEX != 0)
        {
            highp vec2 _1199;
            if (S3_UV == 1)
            {
                _1199 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _1199 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _1199 = vUv3;
                    }
                    else
                    {
                        _1199 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    highp vec4 _1219;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        highp float _1238 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        highp float _1241 = cos(_1238) * SceneMaterial_1.gStageBump.data[2].x;
                        highp float _1243 = sin(_1238) * SceneMaterial_1.gStageBump.data[2].x;
                        _1219 = vec4(_1241, _1243, -_1243, _1241);
                    }
                    else
                    {
                        _1219 = SceneMaterial_1.gStageBump.data[2];
                    }
                    highp vec2 _1255 = ((full2.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    highp float _1257 = _1255.x;
                    highp float _1260 = _1255.y;
                    uv = _1199 + vec2((_1219.x * _1257) + (_1219.z * _1260), (_1219.y * _1257) + (_1219.w * _1260));
                }
                else
                {
                    uv = _1199;
                }
            }
            else
            {
                uv = _1199;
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
    if (_139)
    {
        if (S0_TEX == 2)
        {
            if (t0.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_222)
    {
        if (S1_TEX == 2)
        {
            if (t1.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_500)
    {
        if (S2_TEX == 2)
        {
            if (t2.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_551)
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
    if (_139)
    {
        int _1283 = S0_COLOR_ARG1 & 15;
        highp vec4 _1280;
        if (_1283 == 0)
        {
            _1280 = vDiffuse;
        }
        else
        {
            if (_1283 == 2)
            {
                _1280 = t0;
            }
            else
            {
                if (_1283 == 3)
                {
                    _1280 = r_3;
                }
                else
                {
                    _1280 = current;
                }
            }
        }
        int _1300 = S0_COLOR_ARG2 & 15;
        highp vec4 _1297;
        if (_1300 == 0)
        {
            _1297 = vDiffuse;
        }
        else
        {
            if (_1300 == 2)
            {
                _1297 = t0;
            }
            else
            {
                if (_1300 == 3)
                {
                    _1297 = r_3;
                }
                else
                {
                    _1297 = current;
                }
            }
        }
        highp vec4 _1314;
        if (S0_COLOR_OP == 2)
        {
            _1314 = _1280;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _1314 = _1297;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _1314 = _1280 * _1297;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _1314 = (_1280 * _1297) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _1314 = _1280 + _1297;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _1314 = mix(_1297, _1280, vec4(t0.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _1314 = mix(_1297, _1280, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _1314 = mix(_1297, _1280, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1314 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1366 = S0_ALPHA_ARG1 & 15;
        highp vec4 _1363;
        if (_1366 == 0)
        {
            _1363 = vDiffuse;
        }
        else
        {
            if (_1366 == 2)
            {
                _1363 = t0;
            }
            else
            {
                if (_1366 == 3)
                {
                    _1363 = r_3;
                }
                else
                {
                    _1363 = current;
                }
            }
        }
        int _1383 = S0_ALPHA_ARG2 & 15;
        highp vec4 _1380;
        if (_1383 == 0)
        {
            _1380 = vDiffuse;
        }
        else
        {
            if (_1383 == 2)
            {
                _1380 = t0;
            }
            else
            {
                if (_1383 == 3)
                {
                    _1380 = r_3;
                }
                else
                {
                    _1380 = current;
                }
            }
        }
        highp vec4 _1397;
        if (S0_ALPHA_OP == 2)
        {
            _1397 = _1363;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _1397 = _1380;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _1397 = _1363 * _1380;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _1397 = (_1363 * _1380) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _1397 = _1363 + _1380;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _1397 = mix(_1380, _1363, vec4(t0.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _1397 = mix(_1380, _1363, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _1397 = mix(_1380, _1363, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1397 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1314.xyz, _1397.w);
    }
    if (_222)
    {
        int _1460 = S1_COLOR_ARG1 & 15;
        highp vec4 _1457;
        if (_1460 == 0)
        {
            _1457 = vDiffuse;
        }
        else
        {
            if (_1460 == 2)
            {
                _1457 = t1;
            }
            else
            {
                if (_1460 == 3)
                {
                    _1457 = r_3;
                }
                else
                {
                    _1457 = current;
                }
            }
        }
        int _1477 = S1_COLOR_ARG2 & 15;
        highp vec4 _1474;
        if (_1477 == 0)
        {
            _1474 = vDiffuse;
        }
        else
        {
            if (_1477 == 2)
            {
                _1474 = t1;
            }
            else
            {
                if (_1477 == 3)
                {
                    _1474 = r_3;
                }
                else
                {
                    _1474 = current;
                }
            }
        }
        highp vec4 _1491;
        if (S1_COLOR_OP == 2)
        {
            _1491 = _1457;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _1491 = _1474;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _1491 = _1457 * _1474;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _1491 = (_1457 * _1474) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _1491 = _1457 + _1474;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _1491 = mix(_1474, _1457, vec4(t1.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _1491 = mix(_1474, _1457, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _1491 = mix(_1474, _1457, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1491 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1543 = S1_ALPHA_ARG1 & 15;
        highp vec4 _1540;
        if (_1543 == 0)
        {
            _1540 = vDiffuse;
        }
        else
        {
            if (_1543 == 2)
            {
                _1540 = t1;
            }
            else
            {
                if (_1543 == 3)
                {
                    _1540 = r_3;
                }
                else
                {
                    _1540 = current;
                }
            }
        }
        int _1560 = S1_ALPHA_ARG2 & 15;
        highp vec4 _1557;
        if (_1560 == 0)
        {
            _1557 = vDiffuse;
        }
        else
        {
            if (_1560 == 2)
            {
                _1557 = t1;
            }
            else
            {
                if (_1560 == 3)
                {
                    _1557 = r_3;
                }
                else
                {
                    _1557 = current;
                }
            }
        }
        highp vec4 _1574;
        if (S1_ALPHA_OP == 2)
        {
            _1574 = _1540;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _1574 = _1557;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _1574 = _1540 * _1557;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _1574 = (_1540 * _1557) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _1574 = _1540 + _1557;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _1574 = mix(_1557, _1540, vec4(t1.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _1574 = mix(_1557, _1540, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _1574 = mix(_1557, _1540, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1574 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1491.xyz, _1574.w);
    }
    if (_500)
    {
        int _1637 = S2_COLOR_ARG1 & 15;
        highp vec4 _1634;
        if (_1637 == 0)
        {
            _1634 = vDiffuse;
        }
        else
        {
            if (_1637 == 2)
            {
                _1634 = t2;
            }
            else
            {
                if (_1637 == 3)
                {
                    _1634 = r_3;
                }
                else
                {
                    _1634 = current;
                }
            }
        }
        int _1654 = S2_COLOR_ARG2 & 15;
        highp vec4 _1651;
        if (_1654 == 0)
        {
            _1651 = vDiffuse;
        }
        else
        {
            if (_1654 == 2)
            {
                _1651 = t2;
            }
            else
            {
                if (_1654 == 3)
                {
                    _1651 = r_3;
                }
                else
                {
                    _1651 = current;
                }
            }
        }
        highp vec4 _1668;
        if (S2_COLOR_OP == 2)
        {
            _1668 = _1634;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _1668 = _1651;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _1668 = _1634 * _1651;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _1668 = (_1634 * _1651) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _1668 = _1634 + _1651;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _1668 = mix(_1651, _1634, vec4(t2.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _1668 = mix(_1651, _1634, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _1668 = mix(_1651, _1634, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1668 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1720 = S2_ALPHA_ARG1 & 15;
        highp vec4 _1717;
        if (_1720 == 0)
        {
            _1717 = vDiffuse;
        }
        else
        {
            if (_1720 == 2)
            {
                _1717 = t2;
            }
            else
            {
                if (_1720 == 3)
                {
                    _1717 = r_3;
                }
                else
                {
                    _1717 = current;
                }
            }
        }
        int _1737 = S2_ALPHA_ARG2 & 15;
        highp vec4 _1734;
        if (_1737 == 0)
        {
            _1734 = vDiffuse;
        }
        else
        {
            if (_1737 == 2)
            {
                _1734 = t2;
            }
            else
            {
                if (_1737 == 3)
                {
                    _1734 = r_3;
                }
                else
                {
                    _1734 = current;
                }
            }
        }
        highp vec4 _1751;
        if (S2_ALPHA_OP == 2)
        {
            _1751 = _1717;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _1751 = _1734;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _1751 = _1717 * _1734;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _1751 = (_1717 * _1734) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _1751 = _1717 + _1734;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _1751 = mix(_1734, _1717, vec4(t2.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _1751 = mix(_1734, _1717, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _1751 = mix(_1734, _1717, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1751 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1668.xyz, _1751.w);
    }
    if (_551)
    {
        int _1814 = S3_COLOR_ARG1 & 15;
        highp vec4 _1811;
        if (_1814 == 0)
        {
            _1811 = vDiffuse;
        }
        else
        {
            if (_1814 == 2)
            {
                _1811 = t3;
            }
            else
            {
                if (_1814 == 3)
                {
                    _1811 = r_3;
                }
                else
                {
                    _1811 = current;
                }
            }
        }
        int _1831 = S3_COLOR_ARG2 & 15;
        highp vec4 _1828;
        if (_1831 == 0)
        {
            _1828 = vDiffuse;
        }
        else
        {
            if (_1831 == 2)
            {
                _1828 = t3;
            }
            else
            {
                if (_1831 == 3)
                {
                    _1828 = r_3;
                }
                else
                {
                    _1828 = current;
                }
            }
        }
        highp vec4 _1845;
        if (S3_COLOR_OP == 2)
        {
            _1845 = _1811;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _1845 = _1828;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _1845 = _1811 * _1828;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _1845 = (_1811 * _1828) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _1845 = _1811 + _1828;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _1845 = mix(_1828, _1811, vec4(t3.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _1845 = mix(_1828, _1811, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _1845 = mix(_1828, _1811, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1845 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _1897 = S3_ALPHA_ARG1 & 15;
        highp vec4 _1894;
        if (_1897 == 0)
        {
            _1894 = vDiffuse;
        }
        else
        {
            if (_1897 == 2)
            {
                _1894 = t3;
            }
            else
            {
                if (_1897 == 3)
                {
                    _1894 = r_3;
                }
                else
                {
                    _1894 = current;
                }
            }
        }
        int _1914 = S3_ALPHA_ARG2 & 15;
        highp vec4 _1911;
        if (_1914 == 0)
        {
            _1911 = vDiffuse;
        }
        else
        {
            if (_1914 == 2)
            {
                _1911 = t3;
            }
            else
            {
                if (_1914 == 3)
                {
                    _1911 = r_3;
                }
                else
                {
                    _1911 = current;
                }
            }
        }
        highp vec4 _1928;
        if (S3_ALPHA_OP == 2)
        {
            _1928 = _1894;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _1928 = _1911;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _1928 = _1894 * _1911;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _1928 = (_1894 * _1911) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _1928 = _1894 + _1911;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _1928 = mix(_1911, _1894, vec4(t3.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _1928 = mix(_1911, _1894, vec4(r_3.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _1928 = mix(_1911, _1894, vec4(current.w));
                                    }
                                    else
                                    {
                                        _1928 = current;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        current = vec4(_1845.xyz, _1928.w);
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
        highp vec4 _872 = current;
        highp vec3 _1983 = clamp(_872.xyz + vSpecular.xyz, vec3(0.0), vec3(1.0));
        highp vec4 _1997 = _872;
        _1997.x = _1983.x;
        _1997.y = _1983.y;
        _1997.z = _1983.z;
        current = _1997;
    }
    else
    {
        highp vec4 _852 = current;
        highp vec3 _1980 = clamp(_852.xyz, vec3(0.0), vec3(1.0));
        highp vec4 _1991 = _852;
        _1991.x = _1980.x;
        _1991.y = _1980.y;
        _1991.z = _1980.z;
        current = _1991;
    }
    if (FOG != 0)
    {
        vec3 r_4 = SceneEnvironment_1.gFogColor.xyz;
        highp vec4 _901 = current;
        highp vec3 _905 = mix(r_4, _901.xyz, vec3(vFog));
        highp vec4 _2003 = _901;
        _2003.x = _905.x;
        _2003.y = _905.y;
        _2003.z = _905.z;
        current = _2003;
    }
    rhi_FragColor = current;
}

