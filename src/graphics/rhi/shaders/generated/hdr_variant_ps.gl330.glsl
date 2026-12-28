#version 330
// Сгенерировано tools/shaders/build_shaders.py из SceneForwardHdr.slang (PSForwardHdrVariant), не править

struct _MatrixStorage_float4x4_ColMajorstd140
{
    vec4 data[4];
};

struct _Array_std140_vector_float_4_4
{
    vec4 data[4];
};

struct _Array_std140_vector_int_4_4
{
    ivec4 data[4];
};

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
#ifndef SPIRV_CROSS_CONSTANT_ID_19
#define SPIRV_CROSS_CONSTANT_ID_19 0
#endif
const int S1_TEX = SPIRV_CROSS_CONSTANT_ID_19;
#ifndef SPIRV_CROSS_CONSTANT_ID_18
#define SPIRV_CROSS_CONSTANT_ID_18 0
#endif
const int S1_UV = SPIRV_CROSS_CONSTANT_ID_18;
#ifndef SPIRV_CROSS_CONSTANT_ID_4
#define SPIRV_CROSS_CONSTANT_ID_4 0
#endif
const int S0_COLOR_OP = SPIRV_CROSS_CONSTANT_ID_4;
#ifndef SPIRV_CROSS_CONSTANT_ID_36
#define SPIRV_CROSS_CONSTANT_ID_36 0
#endif
const int BACKDROP = SPIRV_CROSS_CONSTANT_ID_36;
#ifndef SPIRV_CROSS_CONSTANT_ID_27
#define SPIRV_CROSS_CONSTANT_ID_27 0
#endif
const int S2_TEX = SPIRV_CROSS_CONSTANT_ID_27;
#ifndef SPIRV_CROSS_CONSTANT_ID_26
#define SPIRV_CROSS_CONSTANT_ID_26 0
#endif
const int S2_UV = SPIRV_CROSS_CONSTANT_ID_26;
#ifndef SPIRV_CROSS_CONSTANT_ID_12
#define SPIRV_CROSS_CONSTANT_ID_12 0
#endif
const int S1_COLOR_OP = SPIRV_CROSS_CONSTANT_ID_12;
#ifndef SPIRV_CROSS_CONSTANT_ID_35
#define SPIRV_CROSS_CONSTANT_ID_35 0
#endif
const int S3_TEX = SPIRV_CROSS_CONSTANT_ID_35;
#ifndef SPIRV_CROSS_CONSTANT_ID_34
#define SPIRV_CROSS_CONSTANT_ID_34 0
#endif
const int S3_UV = SPIRV_CROSS_CONSTANT_ID_34;
#ifndef SPIRV_CROSS_CONSTANT_ID_20
#define SPIRV_CROSS_CONSTANT_ID_20 0
#endif
const int S2_COLOR_OP = SPIRV_CROSS_CONSTANT_ID_20;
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

struct Light_std140
{
    vec4 diffuse;
    vec4 specular;
    vec4 ambient;
    vec4 position;
    vec4 direction;
    vec4 attenuation;
    vec4 spot;
};

struct _Array_std140_Light8
{
    Light_std140 data[8];
};

#ifndef SPIRV_CROSS_CONSTANT_ID_1
#define SPIRV_CROSS_CONSTANT_ID_1 0
#endif
const int ALPHA_TEST = SPIRV_CROSS_CONSTANT_ID_1;

struct DeferredLight_std140
{
    vec4 position;
    vec4 color;
    vec4 direction;
    vec4 attenuation;
    vec4 spot;
    vec4 up;
    vec4 beam;
    vec4 shape;
    vec4 shadow;
};

struct _Array_std140_DeferredLight10
{
    DeferredLight_std140 data[10];
};

struct _Array_std140_vector_float_4_64
{
    vec4 data[64];
};

struct _Array_std140_vector_float_4_16
{
    vec4 data[16];
};

layout(std140) uniform SceneObject
{
    _MatrixStorage_float4x4_ColMajorstd140 gWorld;
    ivec4 gObjectFlags;
    _Array_std140_vector_float_4_4 gEnvMatrix;
    vec4 gEnvCamera;
} SceneObject_1;

layout(std140) uniform SceneMaterial
{
    vec4 gTextureFactor;
    vec4 gAlphaRef;
    _Array_std140_vector_int_4_4 gStageOp;
    _Array_std140_vector_int_4_4 gStageArg;
    _Array_std140_vector_float_4_4 gStageBump;
    vec4 gMatDiffuse;
    vec4 gMatAmbient;
    vec4 gMatSpecular;
    vec4 gMatEmissive;
    vec4 gMatParams;
    ivec4 gMatSources;
    ivec4 gMatFlags;
    ivec4 gUvMode;
    _Array_std140_vector_float_4_4 gUvMove;
    _Array_std140_vector_float_4_4 gUvParams;
} SceneMaterial_1;

layout(std140) uniform SceneFrame
{
    vec4 gFrameTime;
    vec4 gFrameBackdrop;
    vec4 gFrameRefract;
} SceneFrame_1;

layout(std140) uniform SceneEnvironment
{
    vec4 gAmbient;
    vec4 gFogColor;
    vec4 gFogRange;
    ivec4 gLightCount;
    _Array_std140_Light8 gLights;
} SceneEnvironment_1;

layout(std140) uniform SceneLights
{
    ivec4 gObjectLightCount;
    vec4 gLateParams;
    _Array_std140_DeferredLight10 gObjectLights;
} SceneLights_1;

layout(std140) uniform DeferredShadows
{
    _Array_std140_vector_float_4_64 gShadowMatrix;
    _Array_std140_vector_float_4_16 gShadowRect;
    vec4 gShadowParams;
    _Array_std140_vector_float_4_16 gCascadeMatrix;
    vec4 gCascadeSplit;
    vec4 gCascadeTexel;
    vec4 gCascadeParams;
    vec4 gCascadePcf;
    _Array_std140_vector_float_4_4 gCascadeCenter;
    vec4 gShadowFilter;
} DeferredShadows_1;

uniform sampler2D tex0;
uniform sampler2D tex1;
uniform sampler2D tex2;
uniform sampler2D tex3;
uniform sampler2DArrayShadow tex9;
uniform sampler2DShadow tex8;

in vec4 vDiffuse;
in vec4 vNormal;
in vec4 vView;
in vec2 vUv0;
in vec2 vUv1;
in vec2 vUv2;
in vec2 vUv3;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    bool _6823 = false;
    vec3 _3040 = dFdx(vView.xyz);
    vec3 _3043 = dFdy(vView.xyz);
    vec3 _3015 = normalize(cross(_3040, _3043));
    vec3 _3009;
    if (dot(_3015, vView.xyz) > 0.0)
    {
        _3009 = -_3015;
    }
    else
    {
        _3009 = _3015;
    }
    float _3022 = length(vNormal.xyz);
    if (_3022 > 9.9999999747524270787835121154785e-07)
    {
        _3009 = vNormal.xyz / vec3(_3022);
    }
    else
    {
        _3009 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_3009, _3009) < (-0.89999997615814208984375))
    {
        _3009 = -_3009;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _3045;
    do
    {
        int _3046;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _3046 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _3046 = -1;
        }
        bool _3047;
        if (_3046 >= 0)
        {
            _3047 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _3047 = false;
        }
        if (_3047)
        {
            float _3081 = (SceneMaterial_1.gMatParams.z * float(_3046)) * 0.0039215688593685626983642578125;
            float _3048;
            if (_3081 > 0.9900000095367431640625)
            {
                _3048 = 1.0;
            }
            else
            {
                _3048 = _3081;
            }
            _3045 = _3048;
            break;
        }
        _3045 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _3045);
    bool _3106 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    bool _3107 = STAGES > 0;
    vec4 _3093;
    if (_3107)
    {
        if (S0_TEX != 0)
        {
            vec2 _3308;
            if (S0_UV == 1)
            {
                _3308 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _3308 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _3308 = vUv3;
                    }
                    else
                    {
                        _3308 = vUv0;
                    }
                }
            }
            _3093 = texture(tex0, _3308);
        }
        else
        {
            _3093 = vec4(1.0);
        }
    }
    else
    {
        _3093 = vec4(1.0);
    }
    bool _3119 = STAGES > 1;
    vec4 _3094;
    vec2 _3095;
    if (_3119)
    {
        if (S1_TEX != 0)
        {
            vec2 _3328;
            if (S1_UV == 1)
            {
                _3328 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _3328 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _3328 = vUv3;
                    }
                    else
                    {
                        _3328 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _3348;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _3367 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _3370 = cos(_3367) * SceneMaterial_1.gStageBump.data[0].x;
                        float _3372 = sin(_3367) * SceneMaterial_1.gStageBump.data[0].x;
                        _3348 = vec4(_3370, _3372, -_3372, _3370);
                    }
                    else
                    {
                        _3348 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _3384 = ((_3093.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3386 = _3384.x;
                    float _3389 = _3384.y;
                    _3095 = _3328 + vec2((_3348.x * _3386) + (_3348.z * _3389), (_3348.y * _3386) + (_3348.w * _3389));
                }
                else
                {
                    _3095 = _3328;
                }
            }
            else
            {
                _3095 = _3328;
            }
            if (BACKDROP != 0)
            {
                vec2 _3398;
                if (S0_UV == 1)
                {
                    _3398 = vUv1;
                }
                else
                {
                    if (S0_UV == 2)
                    {
                        _3398 = vUv2;
                    }
                    else
                    {
                        if (S0_UV == 3)
                        {
                            _3398 = vUv3;
                        }
                        else
                        {
                            _3398 = vUv0;
                        }
                    }
                }
                vec2 _3420 = dFdx(_3398);
                vec2 _3423 = dFdy(_3398);
                if (_3093.w > 0.0)
                {
                    uvec2 _3430 = uvec2(textureSize(tex0, 0));
                    vec2 _3437 = vec2(float(_3430.x), float(_3430.y));
                    vec2 _3446 = ((textureLod(tex0, _3398, 0.0).xy * 255.0) - vec2(128.0)) * vec2(0.0041666668839752674102783203125);
                    vec2 _3447 = _3420 * _3437;
                    vec2 _3448 = _3423 * _3437;
                    vec2 _3457 = vec2(dot(_3446, _3447), dot(_3446, _3448)) / vec2(max(max(length(_3447), length(_3448)), 9.9999999747524270787835121154785e-07));
                    vec2 _3466 = vec2(SceneFrame_1.gFrameBackdrop.x / SceneFrame_1.gFrameBackdrop.y, 1.0);
                    vec2 _3475 = (gl_FragCoord.xy * SceneFrame_1.gFrameBackdrop.xy) + ((_3457 * SceneFrame_1.gFrameRefract.x) * _3466);
                    vec2 _3478 = _3466 * SceneFrame_1.gFrameRefract.y;
                    float _3490 = _3478.x;
                    float _3491 = _3478.y;
                    _3094 = vec4((((textureLod(tex1, _3475 + _3478, 0.0).xyz + textureLod(tex1, _3475 - _3478, 0.0).xyz) + textureLod(tex1, _3475 + vec2(_3490, -_3491), 0.0).xyz) + textureLod(tex1, _3475 + vec2(-_3490, _3491), 0.0).xyz) * (0.25 * (1.0 - (SceneFrame_1.gFrameRefract.z * clamp(2.0 * length(_3457), 0.0, 1.0)))), 1.0);
                }
                else
                {
                    _3094 = vec4(1.0);
                }
            }
            else
            {
                _3094 = texture(tex1, _3095);
            }
        }
        else
        {
            _3094 = vec4(1.0);
        }
    }
    else
    {
        _3094 = vec4(1.0);
    }
    bool _3161 = STAGES > 2;
    vec4 _3096;
    if (_3161)
    {
        if (S2_TEX != 0)
        {
            vec2 _3518;
            if (S2_UV == 1)
            {
                _3518 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _3518 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _3518 = vUv3;
                    }
                    else
                    {
                        _3518 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _3538;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _3557 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _3560 = cos(_3557) * SceneMaterial_1.gStageBump.data[1].x;
                        float _3562 = sin(_3557) * SceneMaterial_1.gStageBump.data[1].x;
                        _3538 = vec4(_3560, _3562, -_3562, _3560);
                    }
                    else
                    {
                        _3538 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _3574 = ((_3094.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3576 = _3574.x;
                    float _3579 = _3574.y;
                    _3095 = _3518 + vec2((_3538.x * _3576) + (_3538.z * _3579), (_3538.y * _3576) + (_3538.w * _3579));
                }
                else
                {
                    _3095 = _3518;
                }
            }
            else
            {
                _3095 = _3518;
            }
            _3096 = texture(tex2, _3095);
        }
        else
        {
            _3096 = vec4(1.0);
        }
    }
    else
    {
        _3096 = vec4(1.0);
    }
    bool _3186 = STAGES > 3;
    vec4 _3097;
    if (_3186)
    {
        if (S3_TEX != 0)
        {
            vec2 _3588;
            if (S3_UV == 1)
            {
                _3588 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _3588 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _3588 = vUv3;
                    }
                    else
                    {
                        _3588 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _3608;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _3627 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _3630 = cos(_3627) * SceneMaterial_1.gStageBump.data[2].x;
                        float _3632 = sin(_3627) * SceneMaterial_1.gStageBump.data[2].x;
                        _3608 = vec4(_3630, _3632, -_3632, _3630);
                    }
                    else
                    {
                        _3608 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _3644 = ((_3096.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3646 = _3644.x;
                    float _3649 = _3644.y;
                    _3095 = _3588 + vec2((_3608.x * _3646) + (_3608.z * _3649), (_3608.y * _3646) + (_3608.w * _3649));
                }
                else
                {
                    _3095 = _3588;
                }
            }
            else
            {
                _3095 = _3588;
            }
            _3097 = texture(tex3, _3095);
        }
        else
        {
            _3097 = vec4(1.0);
        }
    }
    else
    {
        _3097 = vec4(1.0);
    }
    if (_3107)
    {
        if (S0_TEX == 2)
        {
            if (_3093.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3119)
    {
        if (S1_TEX == 2)
        {
            if (_3094.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3161)
    {
        if (S2_TEX == 2)
        {
            if (_3096.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3186)
    {
        if (S3_TEX == 2)
        {
            if (_3097.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _3098;
    if (_3106)
    {
        _3098 = S0_COLOR_OP != 22;
    }
    else
    {
        _3098 = false;
    }
    vec4 _3658;
    if (_3098)
    {
        vec3 _3707 = clamp(_3093.xyz, vec3(0.0), vec3(1.0));
        vec3 _3675 = _3707 * 12.9200000762939453125;
        vec3 _3679 = (pow(_3707, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3669;
        if (_3707.x <= 0.003130800090730190277099609375)
        {
            _3669 = _3675.x;
        }
        else
        {
            _3669 = _3679.x;
        }
        float _3670;
        if (_3707.y <= 0.003130800090730190277099609375)
        {
            _3670 = _3675.y;
        }
        else
        {
            _3670 = _3679.y;
        }
        float _3671;
        if (_3707.z <= 0.003130800090730190277099609375)
        {
            _3671 = _3675.z;
        }
        else
        {
            _3671 = _3679.z;
        }
        _3658 = vec4(vec3(_3669, _3670, _3671), _3093.w);
    }
    else
    {
        _3658 = _3093;
    }
    bool _3708;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3708 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _3708 = false;
    }
    vec4 _3709;
    if (_3708)
    {
        _3709 = vec4(0.0, 0.0, 0.0, _3658.w);
    }
    else
    {
        _3709 = _3658;
    }
    if (_3106)
    {
        _3098 = S1_COLOR_OP != 22;
    }
    else
    {
        _3098 = false;
    }
    vec4 _3736;
    if (_3098)
    {
        vec3 _3785 = clamp(_3094.xyz, vec3(0.0), vec3(1.0));
        vec3 _3753 = _3785 * 12.9200000762939453125;
        vec3 _3757 = (pow(_3785, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3747;
        if (_3785.x <= 0.003130800090730190277099609375)
        {
            _3747 = _3753.x;
        }
        else
        {
            _3747 = _3757.x;
        }
        float _3748;
        if (_3785.y <= 0.003130800090730190277099609375)
        {
            _3748 = _3753.y;
        }
        else
        {
            _3748 = _3757.y;
        }
        float _3749;
        if (_3785.z <= 0.003130800090730190277099609375)
        {
            _3749 = _3753.z;
        }
        else
        {
            _3749 = _3757.z;
        }
        _3736 = vec4(vec3(_3747, _3748, _3749), _3094.w);
    }
    else
    {
        _3736 = _3094;
    }
    bool _3786;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3786 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _3786 = false;
    }
    vec4 _3787;
    if (_3786)
    {
        _3787 = vec4(0.0, 0.0, 0.0, _3736.w);
    }
    else
    {
        _3787 = _3736;
    }
    if (_3106)
    {
        _3098 = S2_COLOR_OP != 22;
    }
    else
    {
        _3098 = false;
    }
    vec4 _3814;
    if (_3098)
    {
        vec3 _3863 = clamp(_3096.xyz, vec3(0.0), vec3(1.0));
        vec3 _3831 = _3863 * 12.9200000762939453125;
        vec3 _3835 = (pow(_3863, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3825;
        if (_3863.x <= 0.003130800090730190277099609375)
        {
            _3825 = _3831.x;
        }
        else
        {
            _3825 = _3835.x;
        }
        float _3826;
        if (_3863.y <= 0.003130800090730190277099609375)
        {
            _3826 = _3831.y;
        }
        else
        {
            _3826 = _3835.y;
        }
        float _3827;
        if (_3863.z <= 0.003130800090730190277099609375)
        {
            _3827 = _3831.z;
        }
        else
        {
            _3827 = _3835.z;
        }
        _3814 = vec4(vec3(_3825, _3826, _3827), _3096.w);
    }
    else
    {
        _3814 = _3096;
    }
    bool _3864;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3864 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _3864 = false;
    }
    vec4 _3865;
    if (_3864)
    {
        _3865 = vec4(0.0, 0.0, 0.0, _3814.w);
    }
    else
    {
        _3865 = _3814;
    }
    vec4 _3892;
    if (_3106)
    {
        vec3 _3941 = clamp(_3097.xyz, vec3(0.0), vec3(1.0));
        vec3 _3909 = _3941 * 12.9200000762939453125;
        vec3 _3913 = (pow(_3941, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3903;
        if (_3941.x <= 0.003130800090730190277099609375)
        {
            _3903 = _3909.x;
        }
        else
        {
            _3903 = _3913.x;
        }
        float _3904;
        if (_3941.y <= 0.003130800090730190277099609375)
        {
            _3904 = _3909.y;
        }
        else
        {
            _3904 = _3913.y;
        }
        float _3905;
        if (_3941.z <= 0.003130800090730190277099609375)
        {
            _3905 = _3909.z;
        }
        else
        {
            _3905 = _3913.z;
        }
        _3892 = vec4(vec3(_3903, _3904, _3905), _3097.w);
    }
    else
    {
        _3892 = _3097;
    }
    bool _3942;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3942 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _3942 = false;
    }
    vec4 _3943;
    if (_3942)
    {
        _3943 = vec4(0.0, 0.0, 0.0, _3892.w);
    }
    else
    {
        _3943 = _3892;
    }
    if (lit)
    {
        _3093 = _203;
    }
    else
    {
        _3093 = vDiffuse;
    }
    vec4 _3970;
    if (STAGES > 0)
    {
        int _4010 = S0_COLOR_ARG1 & 15;
        vec4 _4007;
        if (_4010 == 0)
        {
            _4007 = _3093;
        }
        else
        {
            if (_4010 == 2)
            {
                _4007 = _3709;
            }
            else
            {
                if (_4010 == 3)
                {
                    _4007 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4007 = _3093;
                }
            }
        }
        int _4027 = S0_COLOR_ARG2 & 15;
        vec4 _4024;
        if (_4027 == 0)
        {
            _4024 = _3093;
        }
        else
        {
            if (_4027 == 2)
            {
                _4024 = _3709;
            }
            else
            {
                if (_4027 == 3)
                {
                    _4024 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4024 = _3093;
                }
            }
        }
        vec4 _4041;
        if (S0_COLOR_OP == 2)
        {
            _4041 = _4007;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _4041 = _4024;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _4041 = _4007 * _4024;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _4041 = (_4007 * _4024) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _4041 = _4007 + _4024;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _4041 = mix(_4024, _4007, vec4(_3709.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _4041 = mix(_4024, _4007, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _4041 = mix(_4024, _4007, vec4(_3093.w));
                                    }
                                    else
                                    {
                                        _4041 = _3093;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4093 = S0_ALPHA_ARG1 & 15;
        vec4 _4090;
        if (_4093 == 0)
        {
            _4090 = _3093;
        }
        else
        {
            if (_4093 == 2)
            {
                _4090 = _3709;
            }
            else
            {
                if (_4093 == 3)
                {
                    _4090 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4090 = _3093;
                }
            }
        }
        int _4110 = S0_ALPHA_ARG2 & 15;
        vec4 _4107;
        if (_4110 == 0)
        {
            _4107 = _3093;
        }
        else
        {
            if (_4110 == 2)
            {
                _4107 = _3709;
            }
            else
            {
                if (_4110 == 3)
                {
                    _4107 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4107 = _3093;
                }
            }
        }
        vec4 _4124;
        if (S0_ALPHA_OP == 2)
        {
            _4124 = _4090;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _4124 = _4107;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _4124 = _4090 * _4107;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _4124 = (_4090 * _4107) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _4124 = _4090 + _4107;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _4124 = mix(_4107, _4090, vec4(_3709.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _4124 = mix(_4107, _4090, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _4124 = mix(_4107, _4090, vec4(_3093.w));
                                    }
                                    else
                                    {
                                        _4124 = _3093;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3970 = vec4(_4041.xyz, _4124.w);
    }
    else
    {
        _3970 = _3093;
    }
    if (STAGES > 1)
    {
        int _4187 = S1_COLOR_ARG1 & 15;
        vec4 _4184;
        if (_4187 == 0)
        {
            _4184 = _3093;
        }
        else
        {
            if (_4187 == 2)
            {
                _4184 = _3787;
            }
            else
            {
                if (_4187 == 3)
                {
                    _4184 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4184 = _3970;
                }
            }
        }
        int _4204 = S1_COLOR_ARG2 & 15;
        vec4 _4201;
        if (_4204 == 0)
        {
            _4201 = _3093;
        }
        else
        {
            if (_4204 == 2)
            {
                _4201 = _3787;
            }
            else
            {
                if (_4204 == 3)
                {
                    _4201 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4201 = _3970;
                }
            }
        }
        vec4 _4218;
        if (S1_COLOR_OP == 2)
        {
            _4218 = _4184;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _4218 = _4201;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _4218 = _4184 * _4201;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _4218 = (_4184 * _4201) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _4218 = _4184 + _4201;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _4218 = mix(_4201, _4184, vec4(_3787.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _4218 = mix(_4201, _4184, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _4218 = mix(_4201, _4184, vec4(_3970.w));
                                    }
                                    else
                                    {
                                        _4218 = _3970;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4270 = S1_ALPHA_ARG1 & 15;
        vec4 _4267;
        if (_4270 == 0)
        {
            _4267 = _3093;
        }
        else
        {
            if (_4270 == 2)
            {
                _4267 = _3787;
            }
            else
            {
                if (_4270 == 3)
                {
                    _4267 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4267 = _3970;
                }
            }
        }
        int _4287 = S1_ALPHA_ARG2 & 15;
        vec4 _4284;
        if (_4287 == 0)
        {
            _4284 = _3093;
        }
        else
        {
            if (_4287 == 2)
            {
                _4284 = _3787;
            }
            else
            {
                if (_4287 == 3)
                {
                    _4284 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4284 = _3970;
                }
            }
        }
        vec4 _4301;
        if (S1_ALPHA_OP == 2)
        {
            _4301 = _4267;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _4301 = _4284;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _4301 = _4267 * _4284;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _4301 = (_4267 * _4284) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _4301 = _4267 + _4284;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _4301 = mix(_4284, _4267, vec4(_3787.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _4301 = mix(_4284, _4267, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _4301 = mix(_4284, _4267, vec4(_3970.w));
                                    }
                                    else
                                    {
                                        _4301 = _3970;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3970 = vec4(_4218.xyz, _4301.w);
    }
    if (STAGES > 2)
    {
        int _4364 = S2_COLOR_ARG1 & 15;
        vec4 _4361;
        if (_4364 == 0)
        {
            _4361 = _3093;
        }
        else
        {
            if (_4364 == 2)
            {
                _4361 = _3865;
            }
            else
            {
                if (_4364 == 3)
                {
                    _4361 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4361 = _3970;
                }
            }
        }
        int _4381 = S2_COLOR_ARG2 & 15;
        vec4 _4378;
        if (_4381 == 0)
        {
            _4378 = _3093;
        }
        else
        {
            if (_4381 == 2)
            {
                _4378 = _3865;
            }
            else
            {
                if (_4381 == 3)
                {
                    _4378 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4378 = _3970;
                }
            }
        }
        vec4 _4395;
        if (S2_COLOR_OP == 2)
        {
            _4395 = _4361;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _4395 = _4378;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _4395 = _4361 * _4378;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _4395 = (_4361 * _4378) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _4395 = _4361 + _4378;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _4395 = mix(_4378, _4361, vec4(_3865.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _4395 = mix(_4378, _4361, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _4395 = mix(_4378, _4361, vec4(_3970.w));
                                    }
                                    else
                                    {
                                        _4395 = _3970;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4447 = S2_ALPHA_ARG1 & 15;
        vec4 _4444;
        if (_4447 == 0)
        {
            _4444 = _3093;
        }
        else
        {
            if (_4447 == 2)
            {
                _4444 = _3865;
            }
            else
            {
                if (_4447 == 3)
                {
                    _4444 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4444 = _3970;
                }
            }
        }
        int _4464 = S2_ALPHA_ARG2 & 15;
        vec4 _4461;
        if (_4464 == 0)
        {
            _4461 = _3093;
        }
        else
        {
            if (_4464 == 2)
            {
                _4461 = _3865;
            }
            else
            {
                if (_4464 == 3)
                {
                    _4461 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4461 = _3970;
                }
            }
        }
        vec4 _4478;
        if (S2_ALPHA_OP == 2)
        {
            _4478 = _4444;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _4478 = _4461;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _4478 = _4444 * _4461;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _4478 = (_4444 * _4461) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _4478 = _4444 + _4461;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _4478 = mix(_4461, _4444, vec4(_3865.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _4478 = mix(_4461, _4444, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _4478 = mix(_4461, _4444, vec4(_3970.w));
                                    }
                                    else
                                    {
                                        _4478 = _3970;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3970 = vec4(_4395.xyz, _4478.w);
    }
    if (STAGES > 3)
    {
        int _4541 = S3_COLOR_ARG1 & 15;
        vec4 _4538;
        if (_4541 == 0)
        {
            _4538 = _3093;
        }
        else
        {
            if (_4541 == 2)
            {
                _4538 = _3943;
            }
            else
            {
                if (_4541 == 3)
                {
                    _4538 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4538 = _3970;
                }
            }
        }
        int _4558 = S3_COLOR_ARG2 & 15;
        vec4 _4555;
        if (_4558 == 0)
        {
            _4555 = _3093;
        }
        else
        {
            if (_4558 == 2)
            {
                _4555 = _3943;
            }
            else
            {
                if (_4558 == 3)
                {
                    _4555 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4555 = _3970;
                }
            }
        }
        vec4 _4572;
        if (S3_COLOR_OP == 2)
        {
            _4572 = _4538;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _4572 = _4555;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _4572 = _4538 * _4555;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _4572 = (_4538 * _4555) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _4572 = _4538 + _4555;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _4572 = mix(_4555, _4538, vec4(_3943.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _4572 = mix(_4555, _4538, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _4572 = mix(_4555, _4538, vec4(_3970.w));
                                    }
                                    else
                                    {
                                        _4572 = _3970;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4624 = S3_ALPHA_ARG1 & 15;
        vec4 _4621;
        if (_4624 == 0)
        {
            _4621 = _3093;
        }
        else
        {
            if (_4624 == 2)
            {
                _4621 = _3943;
            }
            else
            {
                if (_4624 == 3)
                {
                    _4621 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4621 = _3970;
                }
            }
        }
        int _4641 = S3_ALPHA_ARG2 & 15;
        vec4 _4638;
        if (_4641 == 0)
        {
            _4638 = _3093;
        }
        else
        {
            if (_4641 == 2)
            {
                _4638 = _3943;
            }
            else
            {
                if (_4641 == 3)
                {
                    _4638 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4638 = _3970;
                }
            }
        }
        vec4 _4655;
        if (S3_ALPHA_OP == 2)
        {
            _4655 = _4621;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _4655 = _4638;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _4655 = _4621 * _4638;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _4655 = (_4621 * _4638) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _4655 = _4621 + _4638;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _4655 = mix(_4638, _4621, vec4(_3943.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _4655 = mix(_4638, _4621, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _4655 = mix(_4638, _4621, vec4(_3970.w));
                                    }
                                    else
                                    {
                                        _4655 = _3970;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3970 = vec4(_4572.xyz, _4655.w);
    }
    vec4 _8736 = _3970;
    vec4 _8737 = _3970;
    vec4 _8738 = _3970;
    if (lit)
    {
        vec4 _3290 = vec4(0.0, 0.0, 0.0, _3045);
        vec4 _4704;
        if (STAGES > 0)
        {
            int _4744 = S0_COLOR_ARG1 & 15;
            vec4 _4741;
            if (_4744 == 0)
            {
                _4741 = _3290;
            }
            else
            {
                if (_4744 == 2)
                {
                    _4741 = _3709;
                }
                else
                {
                    if (_4744 == 3)
                    {
                        _4741 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4741 = _3290;
                    }
                }
            }
            int _4761 = S0_COLOR_ARG2 & 15;
            vec4 _4758;
            if (_4761 == 0)
            {
                _4758 = _3290;
            }
            else
            {
                if (_4761 == 2)
                {
                    _4758 = _3709;
                }
                else
                {
                    if (_4761 == 3)
                    {
                        _4758 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4758 = _3290;
                    }
                }
            }
            vec4 _4775;
            if (S0_COLOR_OP == 2)
            {
                _4775 = _4741;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _4775 = _4758;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _4775 = _4741 * _4758;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _4775 = (_4741 * _4758) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _4775 = _4741 + _4758;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _4775 = mix(_4758, _4741, vec4(_3709.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _4775 = mix(_4758, _4741, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _4775 = mix(_4758, _4741, vec4(_3045));
                                        }
                                        else
                                        {
                                            _4775 = _3290;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4827 = S0_ALPHA_ARG1 & 15;
            vec4 _4824;
            if (_4827 == 0)
            {
                _4824 = _3290;
            }
            else
            {
                if (_4827 == 2)
                {
                    _4824 = _3709;
                }
                else
                {
                    if (_4827 == 3)
                    {
                        _4824 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4824 = _3290;
                    }
                }
            }
            int _4844 = S0_ALPHA_ARG2 & 15;
            vec4 _4841;
            if (_4844 == 0)
            {
                _4841 = _3290;
            }
            else
            {
                if (_4844 == 2)
                {
                    _4841 = _3709;
                }
                else
                {
                    if (_4844 == 3)
                    {
                        _4841 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4841 = _3290;
                    }
                }
            }
            vec4 _4858;
            if (S0_ALPHA_OP == 2)
            {
                _4858 = _4824;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _4858 = _4841;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _4858 = _4824 * _4841;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _4858 = (_4824 * _4841) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _4858 = _4824 + _4841;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _4858 = mix(_4841, _4824, vec4(_3709.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _4858 = mix(_4841, _4824, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _4858 = mix(_4841, _4824, vec4(_3045));
                                        }
                                        else
                                        {
                                            _4858 = _3290;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4704 = vec4(_4775.xyz, _4858.w);
        }
        else
        {
            _4704 = _3290;
        }
        if (STAGES > 1)
        {
            int _4921 = S1_COLOR_ARG1 & 15;
            vec4 _4918;
            if (_4921 == 0)
            {
                _4918 = _3290;
            }
            else
            {
                if (_4921 == 2)
                {
                    _4918 = _3787;
                }
                else
                {
                    if (_4921 == 3)
                    {
                        _4918 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4918 = _4704;
                    }
                }
            }
            int _4938 = S1_COLOR_ARG2 & 15;
            vec4 _4935;
            if (_4938 == 0)
            {
                _4935 = _3290;
            }
            else
            {
                if (_4938 == 2)
                {
                    _4935 = _3787;
                }
                else
                {
                    if (_4938 == 3)
                    {
                        _4935 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4935 = _4704;
                    }
                }
            }
            vec4 _4952;
            if (S1_COLOR_OP == 2)
            {
                _4952 = _4918;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _4952 = _4935;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _4952 = _4918 * _4935;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _4952 = (_4918 * _4935) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _4952 = _4918 + _4935;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _4952 = mix(_4935, _4918, vec4(_3787.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _4952 = mix(_4935, _4918, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _4952 = mix(_4935, _4918, vec4(_4704.w));
                                        }
                                        else
                                        {
                                            _4952 = _4704;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5004 = S1_ALPHA_ARG1 & 15;
            vec4 _5001;
            if (_5004 == 0)
            {
                _5001 = _3290;
            }
            else
            {
                if (_5004 == 2)
                {
                    _5001 = _3787;
                }
                else
                {
                    if (_5004 == 3)
                    {
                        _5001 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5001 = _4704;
                    }
                }
            }
            int _5021 = S1_ALPHA_ARG2 & 15;
            vec4 _5018;
            if (_5021 == 0)
            {
                _5018 = _3290;
            }
            else
            {
                if (_5021 == 2)
                {
                    _5018 = _3787;
                }
                else
                {
                    if (_5021 == 3)
                    {
                        _5018 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5018 = _4704;
                    }
                }
            }
            vec4 _5035;
            if (S1_ALPHA_OP == 2)
            {
                _5035 = _5001;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5035 = _5018;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5035 = _5001 * _5018;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5035 = (_5001 * _5018) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5035 = _5001 + _5018;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5035 = mix(_5018, _5001, vec4(_3787.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5035 = mix(_5018, _5001, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5035 = mix(_5018, _5001, vec4(_4704.w));
                                        }
                                        else
                                        {
                                            _5035 = _4704;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4704 = vec4(_4952.xyz, _5035.w);
        }
        if (STAGES > 2)
        {
            int _5098 = S2_COLOR_ARG1 & 15;
            vec4 _5095;
            if (_5098 == 0)
            {
                _5095 = _3290;
            }
            else
            {
                if (_5098 == 2)
                {
                    _5095 = _3865;
                }
                else
                {
                    if (_5098 == 3)
                    {
                        _5095 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5095 = _4704;
                    }
                }
            }
            int _5115 = S2_COLOR_ARG2 & 15;
            vec4 _5112;
            if (_5115 == 0)
            {
                _5112 = _3290;
            }
            else
            {
                if (_5115 == 2)
                {
                    _5112 = _3865;
                }
                else
                {
                    if (_5115 == 3)
                    {
                        _5112 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5112 = _4704;
                    }
                }
            }
            vec4 _5129;
            if (S2_COLOR_OP == 2)
            {
                _5129 = _5095;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _5129 = _5112;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _5129 = _5095 * _5112;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _5129 = (_5095 * _5112) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _5129 = _5095 + _5112;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _5129 = mix(_5112, _5095, vec4(_3865.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _5129 = mix(_5112, _5095, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _5129 = mix(_5112, _5095, vec4(_4704.w));
                                        }
                                        else
                                        {
                                            _5129 = _4704;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5181 = S2_ALPHA_ARG1 & 15;
            vec4 _5178;
            if (_5181 == 0)
            {
                _5178 = _3290;
            }
            else
            {
                if (_5181 == 2)
                {
                    _5178 = _3865;
                }
                else
                {
                    if (_5181 == 3)
                    {
                        _5178 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5178 = _4704;
                    }
                }
            }
            int _5198 = S2_ALPHA_ARG2 & 15;
            vec4 _5195;
            if (_5198 == 0)
            {
                _5195 = _3290;
            }
            else
            {
                if (_5198 == 2)
                {
                    _5195 = _3865;
                }
                else
                {
                    if (_5198 == 3)
                    {
                        _5195 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5195 = _4704;
                    }
                }
            }
            vec4 _5212;
            if (S2_ALPHA_OP == 2)
            {
                _5212 = _5178;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _5212 = _5195;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _5212 = _5178 * _5195;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _5212 = (_5178 * _5195) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _5212 = _5178 + _5195;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _5212 = mix(_5195, _5178, vec4(_3865.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _5212 = mix(_5195, _5178, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _5212 = mix(_5195, _5178, vec4(_4704.w));
                                        }
                                        else
                                        {
                                            _5212 = _4704;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4704 = vec4(_5129.xyz, _5212.w);
        }
        if (STAGES > 3)
        {
            int _5275 = S3_COLOR_ARG1 & 15;
            vec4 _5272;
            if (_5275 == 0)
            {
                _5272 = _3290;
            }
            else
            {
                if (_5275 == 2)
                {
                    _5272 = _3943;
                }
                else
                {
                    if (_5275 == 3)
                    {
                        _5272 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5272 = _4704;
                    }
                }
            }
            int _5292 = S3_COLOR_ARG2 & 15;
            vec4 _5289;
            if (_5292 == 0)
            {
                _5289 = _3290;
            }
            else
            {
                if (_5292 == 2)
                {
                    _5289 = _3943;
                }
                else
                {
                    if (_5292 == 3)
                    {
                        _5289 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5289 = _4704;
                    }
                }
            }
            vec4 _5306;
            if (S3_COLOR_OP == 2)
            {
                _5306 = _5272;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _5306 = _5289;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _5306 = _5272 * _5289;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _5306 = (_5272 * _5289) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _5306 = _5272 + _5289;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _5306 = mix(_5289, _5272, vec4(_3943.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _5306 = mix(_5289, _5272, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _5306 = mix(_5289, _5272, vec4(_4704.w));
                                        }
                                        else
                                        {
                                            _5306 = _4704;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5358 = S3_ALPHA_ARG1 & 15;
            vec4 _5355;
            if (_5358 == 0)
            {
                _5355 = _3290;
            }
            else
            {
                if (_5358 == 2)
                {
                    _5355 = _3943;
                }
                else
                {
                    if (_5358 == 3)
                    {
                        _5355 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5355 = _4704;
                    }
                }
            }
            int _5375 = S3_ALPHA_ARG2 & 15;
            vec4 _5372;
            if (_5375 == 0)
            {
                _5372 = _3290;
            }
            else
            {
                if (_5375 == 2)
                {
                    _5372 = _3943;
                }
                else
                {
                    if (_5375 == 3)
                    {
                        _5372 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5372 = _4704;
                    }
                }
            }
            vec4 _5389;
            if (S3_ALPHA_OP == 2)
            {
                _5389 = _5355;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _5389 = _5372;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _5389 = _5355 * _5372;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _5389 = (_5355 * _5372) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _5389 = _5355 + _5372;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _5389 = mix(_5372, _5355, vec4(_3943.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _5389 = mix(_5372, _5355, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _5389 = mix(_5372, _5355, vec4(_4704.w));
                                        }
                                        else
                                        {
                                            _5389 = _4704;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4704 = vec4(_5306.xyz, _5389.w);
        }
        _8737 = _4704;
        vec4 _5439;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _5439 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _3045);
                break;
            }
            _5439 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _3045);
            break;
        } while(false);
        vec4 _5483;
        if (STAGES > 0)
        {
            int _5523 = S0_COLOR_ARG1 & 15;
            vec4 _5520;
            if (_5523 == 0)
            {
                _5520 = _5439;
            }
            else
            {
                if (_5523 == 2)
                {
                    _5520 = _3709;
                }
                else
                {
                    if (_5523 == 3)
                    {
                        _5520 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5520 = _5439;
                    }
                }
            }
            int _5540 = S0_COLOR_ARG2 & 15;
            vec4 _5537;
            if (_5540 == 0)
            {
                _5537 = _5439;
            }
            else
            {
                if (_5540 == 2)
                {
                    _5537 = _3709;
                }
                else
                {
                    if (_5540 == 3)
                    {
                        _5537 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5537 = _5439;
                    }
                }
            }
            vec4 _5554;
            if (S0_COLOR_OP == 2)
            {
                _5554 = _5520;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _5554 = _5537;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _5554 = _5520 * _5537;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _5554 = (_5520 * _5537) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _5554 = _5520 + _5537;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _5554 = mix(_5537, _5520, vec4(_3709.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _5554 = mix(_5537, _5520, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _5554 = mix(_5537, _5520, vec4(_5439.w));
                                        }
                                        else
                                        {
                                            _5554 = _5439;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5606 = S0_ALPHA_ARG1 & 15;
            vec4 _5603;
            if (_5606 == 0)
            {
                _5603 = _5439;
            }
            else
            {
                if (_5606 == 2)
                {
                    _5603 = _3709;
                }
                else
                {
                    if (_5606 == 3)
                    {
                        _5603 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5603 = _5439;
                    }
                }
            }
            int _5623 = S0_ALPHA_ARG2 & 15;
            vec4 _5620;
            if (_5623 == 0)
            {
                _5620 = _5439;
            }
            else
            {
                if (_5623 == 2)
                {
                    _5620 = _3709;
                }
                else
                {
                    if (_5623 == 3)
                    {
                        _5620 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5620 = _5439;
                    }
                }
            }
            vec4 _5637;
            if (S0_ALPHA_OP == 2)
            {
                _5637 = _5603;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _5637 = _5620;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _5637 = _5603 * _5620;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _5637 = (_5603 * _5620) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _5637 = _5603 + _5620;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _5637 = mix(_5620, _5603, vec4(_3709.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _5637 = mix(_5620, _5603, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _5637 = mix(_5620, _5603, vec4(_5439.w));
                                        }
                                        else
                                        {
                                            _5637 = _5439;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5483 = vec4(_5554.xyz, _5637.w);
        }
        else
        {
            _5483 = _5439;
        }
        if (STAGES > 1)
        {
            int _5700 = S1_COLOR_ARG1 & 15;
            vec4 _5697;
            if (_5700 == 0)
            {
                _5697 = _5439;
            }
            else
            {
                if (_5700 == 2)
                {
                    _5697 = _3787;
                }
                else
                {
                    if (_5700 == 3)
                    {
                        _5697 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5697 = _5483;
                    }
                }
            }
            int _5717 = S1_COLOR_ARG2 & 15;
            vec4 _5714;
            if (_5717 == 0)
            {
                _5714 = _5439;
            }
            else
            {
                if (_5717 == 2)
                {
                    _5714 = _3787;
                }
                else
                {
                    if (_5717 == 3)
                    {
                        _5714 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5714 = _5483;
                    }
                }
            }
            vec4 _5731;
            if (S1_COLOR_OP == 2)
            {
                _5731 = _5697;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _5731 = _5714;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _5731 = _5697 * _5714;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _5731 = (_5697 * _5714) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _5731 = _5697 + _5714;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _5731 = mix(_5714, _5697, vec4(_3787.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _5731 = mix(_5714, _5697, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _5731 = mix(_5714, _5697, vec4(_5483.w));
                                        }
                                        else
                                        {
                                            _5731 = _5483;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5783 = S1_ALPHA_ARG1 & 15;
            vec4 _5780;
            if (_5783 == 0)
            {
                _5780 = _5439;
            }
            else
            {
                if (_5783 == 2)
                {
                    _5780 = _3787;
                }
                else
                {
                    if (_5783 == 3)
                    {
                        _5780 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5780 = _5483;
                    }
                }
            }
            int _5800 = S1_ALPHA_ARG2 & 15;
            vec4 _5797;
            if (_5800 == 0)
            {
                _5797 = _5439;
            }
            else
            {
                if (_5800 == 2)
                {
                    _5797 = _3787;
                }
                else
                {
                    if (_5800 == 3)
                    {
                        _5797 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5797 = _5483;
                    }
                }
            }
            vec4 _5814;
            if (S1_ALPHA_OP == 2)
            {
                _5814 = _5780;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5814 = _5797;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5814 = _5780 * _5797;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5814 = (_5780 * _5797) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5814 = _5780 + _5797;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5814 = mix(_5797, _5780, vec4(_3787.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5814 = mix(_5797, _5780, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5814 = mix(_5797, _5780, vec4(_5483.w));
                                        }
                                        else
                                        {
                                            _5814 = _5483;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5483 = vec4(_5731.xyz, _5814.w);
        }
        if (STAGES > 2)
        {
            int _5877 = S2_COLOR_ARG1 & 15;
            vec4 _5874;
            if (_5877 == 0)
            {
                _5874 = _5439;
            }
            else
            {
                if (_5877 == 2)
                {
                    _5874 = _3865;
                }
                else
                {
                    if (_5877 == 3)
                    {
                        _5874 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5874 = _5483;
                    }
                }
            }
            int _5894 = S2_COLOR_ARG2 & 15;
            vec4 _5891;
            if (_5894 == 0)
            {
                _5891 = _5439;
            }
            else
            {
                if (_5894 == 2)
                {
                    _5891 = _3865;
                }
                else
                {
                    if (_5894 == 3)
                    {
                        _5891 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5891 = _5483;
                    }
                }
            }
            vec4 _5908;
            if (S2_COLOR_OP == 2)
            {
                _5908 = _5874;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _5908 = _5891;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _5908 = _5874 * _5891;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _5908 = (_5874 * _5891) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _5908 = _5874 + _5891;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _5908 = mix(_5891, _5874, vec4(_3865.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _5908 = mix(_5891, _5874, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _5908 = mix(_5891, _5874, vec4(_5483.w));
                                        }
                                        else
                                        {
                                            _5908 = _5483;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5960 = S2_ALPHA_ARG1 & 15;
            vec4 _5957;
            if (_5960 == 0)
            {
                _5957 = _5439;
            }
            else
            {
                if (_5960 == 2)
                {
                    _5957 = _3865;
                }
                else
                {
                    if (_5960 == 3)
                    {
                        _5957 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5957 = _5483;
                    }
                }
            }
            int _5977 = S2_ALPHA_ARG2 & 15;
            vec4 _5974;
            if (_5977 == 0)
            {
                _5974 = _5439;
            }
            else
            {
                if (_5977 == 2)
                {
                    _5974 = _3865;
                }
                else
                {
                    if (_5977 == 3)
                    {
                        _5974 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5974 = _5483;
                    }
                }
            }
            vec4 _5991;
            if (S2_ALPHA_OP == 2)
            {
                _5991 = _5957;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _5991 = _5974;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _5991 = _5957 * _5974;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _5991 = (_5957 * _5974) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _5991 = _5957 + _5974;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _5991 = mix(_5974, _5957, vec4(_3865.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _5991 = mix(_5974, _5957, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _5991 = mix(_5974, _5957, vec4(_5483.w));
                                        }
                                        else
                                        {
                                            _5991 = _5483;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5483 = vec4(_5908.xyz, _5991.w);
        }
        if (STAGES > 3)
        {
            int _6054 = S3_COLOR_ARG1 & 15;
            vec4 _6051;
            if (_6054 == 0)
            {
                _6051 = _5439;
            }
            else
            {
                if (_6054 == 2)
                {
                    _6051 = _3943;
                }
                else
                {
                    if (_6054 == 3)
                    {
                        _6051 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6051 = _5483;
                    }
                }
            }
            int _6071 = S3_COLOR_ARG2 & 15;
            vec4 _6068;
            if (_6071 == 0)
            {
                _6068 = _5439;
            }
            else
            {
                if (_6071 == 2)
                {
                    _6068 = _3943;
                }
                else
                {
                    if (_6071 == 3)
                    {
                        _6068 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6068 = _5483;
                    }
                }
            }
            vec4 _6085;
            if (S3_COLOR_OP == 2)
            {
                _6085 = _6051;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _6085 = _6068;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _6085 = _6051 * _6068;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _6085 = (_6051 * _6068) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _6085 = _6051 + _6068;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _6085 = mix(_6068, _6051, vec4(_3943.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _6085 = mix(_6068, _6051, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _6085 = mix(_6068, _6051, vec4(_5483.w));
                                        }
                                        else
                                        {
                                            _6085 = _5483;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _6137 = S3_ALPHA_ARG1 & 15;
            vec4 _6134;
            if (_6137 == 0)
            {
                _6134 = _5439;
            }
            else
            {
                if (_6137 == 2)
                {
                    _6134 = _3943;
                }
                else
                {
                    if (_6137 == 3)
                    {
                        _6134 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6134 = _5483;
                    }
                }
            }
            int _6154 = S3_ALPHA_ARG2 & 15;
            vec4 _6151;
            if (_6154 == 0)
            {
                _6151 = _5439;
            }
            else
            {
                if (_6154 == 2)
                {
                    _6151 = _3943;
                }
                else
                {
                    if (_6154 == 3)
                    {
                        _6151 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6151 = _5483;
                    }
                }
            }
            vec4 _6168;
            if (S3_ALPHA_OP == 2)
            {
                _6168 = _6134;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _6168 = _6151;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _6168 = _6134 * _6151;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _6168 = (_6134 * _6151) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _6168 = _6134 + _6151;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _6168 = mix(_6151, _6134, vec4(_3943.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _6168 = mix(_6151, _6134, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _6168 = mix(_6151, _6134, vec4(_5483.w));
                                        }
                                        else
                                        {
                                            _6168 = _5483;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5483 = vec4(_6085.xyz, _6168.w);
        }
        _8738 = _5483;
    }
    if (ALPHA_TEST != 0)
    {
        if (_8736.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _8743 = _8736;
    vec4 _8744 = _8737;
    vec4 _8745 = _8738;
    vec4 _6218;
    do
    {
        float _6367;
        if (vView.w != 0.0)
        {
            _6367 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _6367 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _6392 = clamp(_8743.xyz, vec3(0.0), vec3(1.0));
            vec3 _6240 = _6392 * clamp(_8743.w, 0.0, 1.0);
            vec3 _6398 = abs(_6240);
            vec3 _6400 = _6398 * vec3(0.077399380505084991455078125);
            vec3 _6405 = pow((_6398 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6393;
            if (_6398.x <= 0.040449999272823333740234375)
            {
                _6393 = _6400.x;
            }
            else
            {
                _6393 = _6405.x;
            }
            float _6394;
            if (_6398.y <= 0.040449999272823333740234375)
            {
                _6394 = _6400.y;
            }
            else
            {
                _6394 = _6405.y;
            }
            float _6395;
            if (_6398.z <= 0.040449999272823333740234375)
            {
                _6395 = _6400.z;
            }
            else
            {
                _6395 = _6405.z;
            }
            vec3 _6440 = abs(_6392);
            vec3 _6442 = _6440 * vec3(0.077399380505084991455078125);
            vec3 _6447 = pow((_6440 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6435;
            if (_6440.x <= 0.040449999272823333740234375)
            {
                _6435 = _6442.x;
            }
            else
            {
                _6435 = _6447.x;
            }
            float _6436;
            if (_6440.y <= 0.040449999272823333740234375)
            {
                _6436 = _6442.y;
            }
            else
            {
                _6436 = _6447.y;
            }
            float _6437;
            if (_6440.z <= 0.040449999272823333740234375)
            {
                _6437 = _6442.z;
            }
            else
            {
                _6437 = _6447.z;
            }
            _6218 = vec4(min((vec3(ivec3(sign(_6240))) * vec3(_6393, _6394, _6395)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_6392))) * vec3(_6435, _6436, _6437)) * _6367, 1.0);
            break;
        }
        vec3 _6479 = clamp(_8743.xyz, vec3(0.0), vec3(1.0));
        vec3 _6485 = abs(_6479);
        vec3 _6487 = _6485 * vec3(0.077399380505084991455078125);
        vec3 _6492 = pow((_6485 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _6480;
        if (_6485.x <= 0.040449999272823333740234375)
        {
            _6480 = _6487.x;
        }
        else
        {
            _6480 = _6492.x;
        }
        float _6481;
        if (_6485.y <= 0.040449999272823333740234375)
        {
            _6481 = _6487.y;
        }
        else
        {
            _6481 = _6492.y;
        }
        float _6482;
        if (_6485.z <= 0.040449999272823333740234375)
        {
            _6482 = _6487.z;
        }
        else
        {
            _6482 = _6492.z;
        }
        vec3 _6521 = vec3(ivec3(sign(_6479))) * vec3(_6480, _6481, _6482);
        vec3 _6219;
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _6524 = clamp(_8744.xyz, vec3(0.0), vec3(1.0));
            vec3 _6530 = abs(_6524);
            vec3 _6532 = _6530 * vec3(0.077399380505084991455078125);
            vec3 _6537 = pow((_6530 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6525;
            if (_6530.x <= 0.040449999272823333740234375)
            {
                _6525 = _6532.x;
            }
            else
            {
                _6525 = _6537.x;
            }
            float _6526;
            if (_6530.y <= 0.040449999272823333740234375)
            {
                _6526 = _6532.y;
            }
            else
            {
                _6526 = _6537.y;
            }
            float _6527;
            if (_6530.z <= 0.040449999272823333740234375)
            {
                _6527 = _6532.z;
            }
            else
            {
                _6527 = _6537.z;
            }
            vec3 _6566 = vec3(ivec3(sign(_6524))) * vec3(_6525, _6526, _6527);
            vec3 _6268 = normalize(-vView.xyz);
            float _6272 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _6220 = vec3(0.0);
            vec3 _6221 = vec3(0.0);
            float _6222 = 1.0;
            int _6223 = 0;
            vec3 _6569 = clamp(_8745.xyz, vec3(0.0), vec3(1.0));
            vec3 _6575 = abs(_6569);
            vec3 _6577 = _6575 * vec3(0.077399380505084991455078125);
            vec3 _6582 = pow((_6575 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6570;
            if (_6575.x <= 0.040449999272823333740234375)
            {
                _6570 = _6577.x;
            }
            else
            {
                _6570 = _6582.x;
            }
            float _6571;
            if (_6575.y <= 0.040449999272823333740234375)
            {
                _6571 = _6577.y;
            }
            else
            {
                _6571 = _6582.y;
            }
            float _6572;
            if (_6575.z <= 0.040449999272823333740234375)
            {
                _6572 = _6577.z;
            }
            else
            {
                _6572 = _6582.z;
            }
            vec3 _6611 = vec3(ivec3(sign(_6569))) * vec3(_6570, _6571, _6572);
            float _6224;
            float _6626;
            bool _6630;
            float _6631;
            float _6781;
            bool _6782;
            float _6811;
            bool _6824;
            bool _6826;
            float _6827;
            float _6919;
            bool _6938;
            int _6939;
            float _6940;
            float _7025;
            bool _7026;
            float _7070;
            bool _7071;
            float _7100;
            bool _7141;
            int _7142;
            float _7143;
            float _7228;
            bool _7229;
            float _7273;
            bool _7274;
            float _7303;
            float _7345;
            float _7362;
            bool _7363;
            float _7463;
            float _7485;
            float _7507;
            float _7529;
            float _7551;
            vec4 _7572;
            vec4 _7573;
            vec4 _7574;
            vec4 _7575;
            float _7774;
            float _7848;
            float _7870;
            float _7892;
            float _7909;
            bool _7910;
            float _8010;
            float _8032;
            float _8054;
            float _8076;
            float _8098;
            vec4 _8119;
            vec4 _8120;
            vec4 _8121;
            vec4 _8122;
            float _8321;
            float _8395;
            float _8417;
            float _8439;
            float _8440;
            vec3 _8441;
            vec2 _8657;
            float _8658;
            int _8659;
            float _8660;
            float _8661;
            vec2 _8684;
            float _8685;
            int _8686;
            float _8687;
            float _8688;
            vec4 _8753;
            float _8754;
            float _8755;
            vec4 _8774;
            float _8775;
            float _8776;
            for (;;)
            {
                if (!(_6223 < 10))
                {
                    break;
                }
                if (_6223 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_6223].shadow.x > 0.5)
                {
                    do
                    {
                        int _6639 = int(SceneLights_1.gObjectLights.data[_6223].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_6223].shadow.y <= 0.0)
                        {
                            _6626 = 1.0;
                            break;
                        }
                        float _6629 = 0.0;
                        if (_6639 == 16)
                        {
                            _6823 = false;
                            do
                            {
                                int _6835 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _6629 = 0.0;
                                int _6825 = 0;
                                for (;;)
                                {
                                    bool _6843_ladder_break = false;
                                    do
                                    {
                                        if (!(_6825 < 4))
                                        {
                                            _6843_ladder_break = true;
                                            break;
                                        }
                                        if (_6825 >= _6835)
                                        {
                                            _6843_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _6919 = length(vView.xyz - DeferredShadows_1.gCascadeCenter.data[_6825].xyz);
                                        }
                                        else
                                        {
                                            _6919 = vView.z;
                                        }
                                        if (_6919 > DeferredShadows_1.gCascadeSplit[_6825])
                                        {
                                            _6826 = true;
                                        }
                                        else
                                        {
                                            int _6947 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _7026 = true;
                                                }
                                                else
                                                {
                                                    _7026 = DeferredShadows_1.gCascadeTexel[_6825] <= 0.0;
                                                }
                                                if (_7026)
                                                {
                                                    _7025 = 1.0;
                                                    break;
                                                }
                                                _7025 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_6825]);
                                                break;
                                            } while(false);
                                            if (_6947 >= 3)
                                            {
                                                _6938 = _6947 <= 5;
                                            }
                                            else
                                            {
                                                _6938 = false;
                                            }
                                            if (_6938)
                                            {
                                                _6939 = clamp(int(floor((((float(3 + (2 * (_6947 - 3))) * _7025) - 1.0) * 0.5) + 0.5)), 1, _6947 + (-2)) + 2;
                                                _6940 = 1.0;
                                            }
                                            else
                                            {
                                                _6939 = _6947;
                                                _6940 = _7025;
                                            }
                                            do
                                            {
                                                if (_6939 == 1)
                                                {
                                                    _7070 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_6939 == 2)
                                                {
                                                    _7071 = true;
                                                }
                                                else
                                                {
                                                    _7071 = _6939 == 6;
                                                }
                                                if (_7071)
                                                {
                                                    _7070 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_6939 >= 3)
                                                {
                                                    _7071 = _6939 <= 5;
                                                }
                                                else
                                                {
                                                    _7071 = false;
                                                }
                                                if (_7071)
                                                {
                                                    _7070 = float(_6939 - 3) + 1.5;
                                                    break;
                                                }
                                                _7070 = 0.0;
                                                break;
                                            } while(false);
                                            float _6963 = _6940;
                                            float _6964 = _7070 * _6963;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _7100 = max(1.0, _6964);
                                            }
                                            else
                                            {
                                                _7100 = 1.0;
                                            }
                                            vec3 _6972 = vView.xyz + (_3009 * ((SceneLights_1.gObjectLights.data[_6223].shadow.z * _7100) * DeferredShadows_1.gCascadeTexel[_6825]));
                                            int _7114 = _6825 * 4;
                                            vec3 _7140 = (((DeferredShadows_1.gCascadeMatrix.data[_7114].xyz * _6972.x) + (DeferredShadows_1.gCascadeMatrix.data[_7114 + 1].xyz * _6972.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7114 + 2].xyz * _6972.z)) + DeferredShadows_1.gCascadeMatrix.data[_7114 + 3].xyz;
                                            float _6978 = (_6964 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _6979 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _6981 = 1.0 - _6979;
                                            float _6984 = _7140.z;
                                            _8753 = vec4(_6979, _6979, _6981, _6981);
                                            _8754 = float(_6825);
                                            _8755 = _6984;
                                            _8657 = _7140.xy;
                                            _8658 = DeferredShadows_1.gCascadeParams.z * _6940;
                                            _8659 = _6939;
                                            _8660 = DeferredShadows_1.gCascadePcf.y;
                                            if (_6984 >= 1.0)
                                            {
                                                _6940 = 1.0;
                                            }
                                            else
                                            {
                                                _6940 = -1.0;
                                            }
                                            _8661 = _6940;
                                            float _7002 = _7140.x;
                                            if (_7002 < _6978)
                                            {
                                                _6938 = true;
                                            }
                                            else
                                            {
                                                _6938 = _7140.y < _6978;
                                            }
                                            if (_6938)
                                            {
                                                _6938 = true;
                                            }
                                            else
                                            {
                                                _6938 = _7002 > (1.0 - _6978);
                                            }
                                            if (_6938)
                                            {
                                                _6938 = true;
                                            }
                                            else
                                            {
                                                _6938 = _7140.y > (1.0 - _6978);
                                            }
                                            _6826 = !(!_6938);
                                        }
                                        if (_6826)
                                        {
                                            break;
                                        }
                                        _8774 = _8753;
                                        _8775 = _8754;
                                        _8776 = _8755;
                                        _8684 = _8657;
                                        _8685 = _8658;
                                        _8686 = _8659;
                                        _8687 = _8660;
                                        _8688 = _8661;
                                        if (_6825 > 0)
                                        {
                                            _6827 = DeferredShadows_1.gCascadeSplit[_6825 - 1];
                                        }
                                        else
                                        {
                                            _6827 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _6884 = (DeferredShadows_1.gCascadeSplit[_6825] - _6827) * DeferredShadows_1.gCascadeParams.y;
                                        if (_6884 > 0.0)
                                        {
                                            _6827 = clamp((_6919 - (DeferredShadows_1.gCascadeSplit[_6825] - _6884)) / _6884, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _6827 = 0.0;
                                        }
                                        _6629 = _6827;
                                        if (_6827 > 0.0)
                                        {
                                            if ((_6825 + 1) >= _6835)
                                            {
                                                _8688 = 1.0;
                                            }
                                            else
                                            {
                                                int _6901 = _6825 + 1;
                                                int _7150 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _7229 = true;
                                                    }
                                                    else
                                                    {
                                                        _7229 = DeferredShadows_1.gCascadeTexel[_6901] <= 0.0;
                                                    }
                                                    if (_7229)
                                                    {
                                                        _7228 = 1.0;
                                                        break;
                                                    }
                                                    _7228 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_6901]);
                                                    break;
                                                } while(false);
                                                if (_7150 >= 3)
                                                {
                                                    _7141 = _7150 <= 5;
                                                }
                                                else
                                                {
                                                    _7141 = false;
                                                }
                                                if (_7141)
                                                {
                                                    _7142 = clamp(int(floor((((float(3 + (2 * (_7150 - 3))) * _7228) - 1.0) * 0.5) + 0.5)), 1, _7150 + (-2)) + 2;
                                                    _7143 = 1.0;
                                                }
                                                else
                                                {
                                                    _7142 = _7150;
                                                    _7143 = _7228;
                                                }
                                                do
                                                {
                                                    if (_7142 == 1)
                                                    {
                                                        _7273 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_7142 == 2)
                                                    {
                                                        _7274 = true;
                                                    }
                                                    else
                                                    {
                                                        _7274 = _7142 == 6;
                                                    }
                                                    if (_7274)
                                                    {
                                                        _7273 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_7142 >= 3)
                                                    {
                                                        _7274 = _7142 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _7274 = false;
                                                    }
                                                    if (_7274)
                                                    {
                                                        _7273 = float(_7142 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _7273 = 0.0;
                                                    break;
                                                } while(false);
                                                float _7166 = _7143;
                                                float _7167 = _7273 * _7166;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _7303 = max(1.0, _7167);
                                                }
                                                else
                                                {
                                                    _7303 = 1.0;
                                                }
                                                vec3 _7175 = vView.xyz + (_3009 * ((SceneLights_1.gObjectLights.data[_6223].shadow.z * _7303) * DeferredShadows_1.gCascadeTexel[_6901]));
                                                int _7317 = _6901 * 4;
                                                vec3 _7343 = (((DeferredShadows_1.gCascadeMatrix.data[_7317].xyz * _7175.x) + (DeferredShadows_1.gCascadeMatrix.data[_7317 + 1].xyz * _7175.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7317 + 2].xyz * _7175.z)) + DeferredShadows_1.gCascadeMatrix.data[_7317 + 3].xyz;
                                                float _7181 = (_7167 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _7182 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _7184 = 1.0 - _7182;
                                                float _7187 = _7343.z;
                                                _8774 = vec4(_7182, _7182, _7184, _7184);
                                                _8775 = float(_6901);
                                                _8776 = _7187;
                                                _8684 = _7343.xy;
                                                _8685 = DeferredShadows_1.gCascadeParams.z * _7143;
                                                _8686 = _7142;
                                                _8687 = DeferredShadows_1.gCascadePcf.y;
                                                if (_7187 >= 1.0)
                                                {
                                                    _7143 = 1.0;
                                                }
                                                else
                                                {
                                                    _7143 = -1.0;
                                                }
                                                _8688 = _7143;
                                                float _7205 = _7343.x;
                                                if (_7205 < _7181)
                                                {
                                                    _7141 = true;
                                                }
                                                else
                                                {
                                                    _7141 = _7343.y < _7181;
                                                }
                                                if (_7141)
                                                {
                                                    _7141 = true;
                                                }
                                                else
                                                {
                                                    _7141 = _7205 > (1.0 - _7181);
                                                }
                                                if (_7141)
                                                {
                                                    _7141 = true;
                                                }
                                                else
                                                {
                                                    _7141 = _7343.y > (1.0 - _7181);
                                                }
                                                if (!(!_7141))
                                                {
                                                    _6629 = 0.0;
                                                }
                                            }
                                        }
                                        _6823 = true;
                                        _6824 = true;
                                        _6843_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_6843_ladder_break)
                                    {
                                        break;
                                    }
                                    _6825++;
                                    continue;
                                }
                                if (_6823)
                                {
                                    break;
                                }
                                _6823 = true;
                                _6824 = false;
                                break;
                            } while(false);
                            if (!_6824)
                            {
                                _6626 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_6639 < 0)
                            {
                                _6630 = true;
                            }
                            else
                            {
                                _6630 = _6639 >= 16;
                            }
                            if (_6630)
                            {
                                _6626 = 1.0;
                                break;
                            }
                            int _6658 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_6658 == 1)
                                {
                                    _6781 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_6658 == 2)
                                {
                                    _6782 = true;
                                }
                                else
                                {
                                    _6782 = _6658 == 6;
                                }
                                if (_6782)
                                {
                                    _6781 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_6658 >= 3)
                                {
                                    _6782 = _6658 <= 5;
                                }
                                else
                                {
                                    _6782 = false;
                                }
                                if (_6782)
                                {
                                    _6781 = float(_6658 - 3) + 1.5;
                                    break;
                                }
                                _6781 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _6811 = max(1.0, _6781);
                            }
                            else
                            {
                                _6811 = 1.0;
                            }
                            vec3 _6671 = vView.xyz + (_3009 * ((SceneLights_1.gObjectLights.data[_6223].shadow.z * _6811) * length(SceneLights_1.gObjectLights.data[_6223].position.xyz - vView.xyz)));
                            int _6672 = _6639 * 4;
                            vec4 _6694 = (((DeferredShadows_1.gShadowMatrix.data[_6672] * _6671.x) + (DeferredShadows_1.gShadowMatrix.data[_6672 + 1] * _6671.y)) + (DeferredShadows_1.gShadowMatrix.data[_6672 + 2] * _6671.z)) + DeferredShadows_1.gShadowMatrix.data[_6672 + 3];
                            float _6695 = _6694.w;
                            if (_6695 <= 0.0)
                            {
                                _6626 = 1.0;
                                break;
                            }
                            vec3 _6701 = _6694.xyz / vec3(_6695);
                            float _6706 = _6701.z;
                            if (_6706 >= 1.0)
                            {
                                _6630 = true;
                            }
                            else
                            {
                                _6630 = _6701.x < DeferredShadows_1.gShadowRect.data[_6639].x;
                            }
                            if (_6630)
                            {
                                _6630 = true;
                            }
                            else
                            {
                                _6630 = _6701.y < DeferredShadows_1.gShadowRect.data[_6639].y;
                            }
                            if (_6630)
                            {
                                _6630 = true;
                            }
                            else
                            {
                                _6630 = _6701.x > DeferredShadows_1.gShadowRect.data[_6639].z;
                            }
                            if (_6630)
                            {
                                _6630 = true;
                            }
                            else
                            {
                                _6630 = _6701.y > DeferredShadows_1.gShadowRect.data[_6639].w;
                            }
                            if (_6630)
                            {
                                _6626 = 1.0;
                                break;
                            }
                            float _6740 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _6748 = vec4(DeferredShadows_1.gShadowRect.data[_6639].xy + vec2(_6740), DeferredShadows_1.gShadowRect.data[_6639].zw - vec2(_6740));
                            _8753 = _6748;
                            _8754 = -1.0;
                            _8755 = _6706;
                            vec2 _6751 = _6701.xy;
                            _8657 = _6751;
                            _8658 = DeferredShadows_1.gShadowParams.x;
                            _8659 = _6658;
                            _8660 = DeferredShadows_1.gShadowParams.z;
                            _8661 = -1.0;
                            _8774 = _6748;
                            _8775 = -1.0;
                            _8776 = _6706;
                            _8684 = _6751;
                            _8685 = DeferredShadows_1.gShadowParams.x;
                            _8686 = _6658;
                            _8687 = DeferredShadows_1.gShadowParams.z;
                            _8688 = -1.0;
                        }
                        do
                        {
                            if (_8661 >= 0.0)
                            {
                                _7345 = _8661;
                                break;
                            }
                            do
                            {
                                if (_8659 == 1)
                                {
                                    float _7372 = _8660 * _8658;
                                    float _7373 = _7372 * 0.5;
                                    float _7374 = _7372 * (-0.5);
                                    do
                                    {
                                        vec2 _7470 = clamp(_8657 + vec2(_7374), _8753.xy, _8753.zw);
                                        if (_8754 < 0.0)
                                        {
                                            _7463 = texture(tex8, vec3(_7470, _8755));
                                            break;
                                        }
                                        _7463 = texture(tex9, vec4(vec3(_7470, _8754), _8755));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7492 = clamp(_8657 + vec2(_7373, _7374), _8753.xy, _8753.zw);
                                        if (_8754 < 0.0)
                                        {
                                            _7485 = texture(tex8, vec3(_7492, _8755));
                                            break;
                                        }
                                        _7485 = texture(tex9, vec4(vec3(_7492, _8754), _8755));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7514 = clamp(_8657 + vec2(_7374, _7373), _8753.xy, _8753.zw);
                                        if (_8754 < 0.0)
                                        {
                                            _7507 = texture(tex8, vec3(_7514, _8755));
                                            break;
                                        }
                                        _7507 = texture(tex9, vec4(vec3(_7514, _8754), _8755));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7536 = clamp(_8657 + vec2(_7373), _8753.xy, _8753.zw);
                                        if (_8754 < 0.0)
                                        {
                                            _7529 = texture(tex8, vec3(_7536, _8755));
                                            break;
                                        }
                                        _7529 = texture(tex9, vec4(vec3(_7536, _8754), _8755));
                                        break;
                                    } while(false);
                                    _7362 = (((_7463 + _7485) + _7507) + _7529) * 0.25;
                                    break;
                                }
                                if (_8659 == 2)
                                {
                                    int _7364 = -1;
                                    float _7365 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7364 <= 1))
                                        {
                                            break;
                                        }
                                        int _7366 = -1;
                                        for (;;)
                                        {
                                            if (!(_7366 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _7558 = clamp(_8657 + (vec2(float(_7366), float(_7364)) * (_8660 * _8658)), _8753.xy, _8753.zw);
                                                if (_8754 < 0.0)
                                                {
                                                    _7551 = texture(tex8, vec3(_7558, _8755));
                                                    break;
                                                }
                                                _7551 = texture(tex9, vec4(vec3(_7558, _8754), _8755));
                                                break;
                                            } while(false);
                                            _7366++;
                                            _7365 += _7551;
                                            continue;
                                        }
                                        _7364++;
                                        continue;
                                    }
                                    _7362 = _7365 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_8659 >= 3)
                                {
                                    _7363 = _8659 <= 5;
                                }
                                else
                                {
                                    _7363 = false;
                                }
                                if (_7363)
                                {
                                    int _7445 = 3 + (2 * (_8659 - 3));
                                    vec2 _7584 = (_8657 / vec2(_8658)) + vec2(0.5);
                                    vec2 _7585 = floor(_7584);
                                    vec2 _7586 = _7584 - _7585;
                                    vec2 _7589 = (_7585 - vec2(0.5)) * _8658;
                                    float _7590 = _7586.x;
                                    if (_7445 == 3)
                                    {
                                        float _7705 = 2.0 * _7590;
                                        float _7706 = 3.0 - _7705;
                                        float _7707 = 1.0 + _7705;
                                        _7572 = vec4(_7706, _7707, 0.0, 0.0);
                                        _7573 = vec4(((2.0 - _7590) / _7706) - 1.0, (_7590 / _7707) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7445 == 5)
                                        {
                                            float _7690 = 3.0 * _7590;
                                            float _7691 = 4.0 - _7690;
                                            float _7692 = 1.0 + _7690;
                                            _7572 = vec4(_7691, 7.0, _7692, 0.0);
                                            _7573 = vec4(((3.0 - (2.0 * _7590)) / _7691) - 2.0, (3.0 + _7590) * 0.14285714924335479736328125, (_7590 / _7692) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _7664 = 5.0 * _7590;
                                            float _7665 = _7664 - 6.0;
                                            float _7666 = 11.0 * _7590;
                                            float _7667 = _7666 - 28.0;
                                            float _7669 = (-17.0) - _7666;
                                            float _7671 = (-1.0) - _7664;
                                            _7572 = vec4(_7665, _7667, _7669, _7671);
                                            float _7673 = 4.0 * _7590;
                                            _7573 = vec4(((_7673 - 5.0) / _7665) - 3.0, ((_7673 - 16.0) / _7667) - 1.0, (((-5.0) - (7.0 * _7590)) / _7669) + 1.0, ((-_7590) / _7671) + 3.0);
                                        }
                                    }
                                    float _7592 = _7586.y;
                                    if (_7445 == 3)
                                    {
                                        float _7762 = 2.0 * _7592;
                                        float _7763 = 3.0 - _7762;
                                        float _7764 = 1.0 + _7762;
                                        _7574 = vec4(_7763, _7764, 0.0, 0.0);
                                        _7575 = vec4(((2.0 - _7592) / _7763) - 1.0, (_7592 / _7764) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7445 == 5)
                                        {
                                            float _7747 = 3.0 * _7592;
                                            float _7748 = 4.0 - _7747;
                                            float _7749 = 1.0 + _7747;
                                            _7574 = vec4(_7748, 7.0, _7749, 0.0);
                                            _7575 = vec4(((3.0 - (2.0 * _7592)) / _7748) - 2.0, (3.0 + _7592) * 0.14285714924335479736328125, (_7592 / _7749) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _7721 = 5.0 * _7592;
                                            float _7722 = _7721 - 6.0;
                                            float _7723 = 11.0 * _7592;
                                            float _7724 = _7723 - 28.0;
                                            float _7726 = (-17.0) - _7723;
                                            float _7728 = (-1.0) - _7721;
                                            _7574 = vec4(_7722, _7724, _7726, _7728);
                                            float _7730 = 4.0 * _7592;
                                            _7575 = vec4(((_7730 - 5.0) / _7722) - 3.0, ((_7730 - 16.0) / _7724) - 1.0, (((-5.0) - (7.0 * _7592)) / _7726) + 1.0, ((-_7592) / _7728) + 3.0);
                                        }
                                    }
                                    int _7595 = (_7445 / 2) + 1;
                                    int _7576 = 0;
                                    float _7577 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7576 < 4))
                                        {
                                            break;
                                        }
                                        if (_7576 >= _7595)
                                        {
                                            break;
                                        }
                                        int _7578 = 0;
                                        for (;;)
                                        {
                                            if (!(_7578 < 4))
                                            {
                                                break;
                                            }
                                            if (_7578 >= _7595)
                                            {
                                                break;
                                            }
                                            int _7620 = _7578;
                                            do
                                            {
                                                vec2 _7781 = clamp(_7589 + (vec2(_7573[_7620], _7575[_7576]) * _8658), _8753.xy, _8753.zw);
                                                if (_8754 < 0.0)
                                                {
                                                    _7774 = texture(tex8, vec3(_7781, _8755));
                                                    break;
                                                }
                                                _7774 = texture(tex9, vec4(vec3(_7781, _8754), _8755));
                                                break;
                                            } while(false);
                                            _7578++;
                                            _7577 += ((_7572[_7620] * _7574[_7576]) * _7774);
                                            continue;
                                        }
                                        _7576++;
                                        continue;
                                    }
                                    _7362 = _7577 / (dot(_7572, vec4(1.0)) * dot(_7574, vec4(1.0)));
                                    break;
                                }
                                if (_8659 == 6)
                                {
                                    int _7455 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _7456 = _8660 * _8658;
                                    float _7800 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _7795 = 0;
                                    float _7796 = 0.0;
                                    float _7801 = float(_7455);
                                    for (;;)
                                    {
                                        if (!(_7795 < 32))
                                        {
                                            break;
                                        }
                                        if (_7795 >= _7455)
                                        {
                                            break;
                                        }
                                        float _7822 = (float(_7795) * 2.3999631404876708984375) + _7800;
                                        do
                                        {
                                            vec2 _7855 = clamp(_8657 + (vec2(cos(_7822), sin(_7822)) * (sqrt((float(_7795) + 0.5) / _7801) * _7456)), _8753.xy, _8753.zw);
                                            if (_8754 < 0.0)
                                            {
                                                _7848 = texture(tex8, vec3(_7855, _8755));
                                                break;
                                            }
                                            _7848 = texture(tex9, vec4(vec3(_7855, _8754), _8755));
                                            break;
                                        } while(false);
                                        _7795++;
                                        _7796 += _7848;
                                        continue;
                                    }
                                    _7362 = _7796 / _7801;
                                    break;
                                }
                                do
                                {
                                    vec2 _7877 = clamp(_8657, _8753.xy, _8753.zw);
                                    if (_8754 < 0.0)
                                    {
                                        _7870 = texture(tex8, vec3(_7877, _8755));
                                        break;
                                    }
                                    _7870 = texture(tex9, vec4(vec3(_7877, _8754), _8755));
                                    break;
                                } while(false);
                                _7362 = _7870;
                                break;
                            } while(false);
                            _7345 = _7362;
                            break;
                        } while(false);
                        if (_6629 > 0.0)
                        {
                            do
                            {
                                if (_8688 >= 0.0)
                                {
                                    _7892 = _8688;
                                    break;
                                }
                                do
                                {
                                    if (_8686 == 1)
                                    {
                                        float _7919 = _8687 * _8685;
                                        float _7920 = _7919 * 0.5;
                                        float _7921 = _7919 * (-0.5);
                                        do
                                        {
                                            vec2 _8017 = clamp(_8684 + vec2(_7921), _8774.xy, _8774.zw);
                                            if (_8775 < 0.0)
                                            {
                                                _8010 = texture(tex8, vec3(_8017, _8776));
                                                break;
                                            }
                                            _8010 = texture(tex9, vec4(vec3(_8017, _8775), _8776));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8039 = clamp(_8684 + vec2(_7920, _7921), _8774.xy, _8774.zw);
                                            if (_8775 < 0.0)
                                            {
                                                _8032 = texture(tex8, vec3(_8039, _8776));
                                                break;
                                            }
                                            _8032 = texture(tex9, vec4(vec3(_8039, _8775), _8776));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8061 = clamp(_8684 + vec2(_7921, _7920), _8774.xy, _8774.zw);
                                            if (_8775 < 0.0)
                                            {
                                                _8054 = texture(tex8, vec3(_8061, _8776));
                                                break;
                                            }
                                            _8054 = texture(tex9, vec4(vec3(_8061, _8775), _8776));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8083 = clamp(_8684 + vec2(_7920), _8774.xy, _8774.zw);
                                            if (_8775 < 0.0)
                                            {
                                                _8076 = texture(tex8, vec3(_8083, _8776));
                                                break;
                                            }
                                            _8076 = texture(tex9, vec4(vec3(_8083, _8775), _8776));
                                            break;
                                        } while(false);
                                        _7909 = (((_8010 + _8032) + _8054) + _8076) * 0.25;
                                        break;
                                    }
                                    if (_8686 == 2)
                                    {
                                        int _7911 = -1;
                                        float _7912 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_7911 <= 1))
                                            {
                                                break;
                                            }
                                            int _7913 = -1;
                                            for (;;)
                                            {
                                                if (!(_7913 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _8105 = clamp(_8684 + (vec2(float(_7913), float(_7911)) * (_8687 * _8685)), _8774.xy, _8774.zw);
                                                    if (_8775 < 0.0)
                                                    {
                                                        _8098 = texture(tex8, vec3(_8105, _8776));
                                                        break;
                                                    }
                                                    _8098 = texture(tex9, vec4(vec3(_8105, _8775), _8776));
                                                    break;
                                                } while(false);
                                                _7913++;
                                                _7912 += _8098;
                                                continue;
                                            }
                                            _7911++;
                                            continue;
                                        }
                                        _7909 = _7912 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_8686 >= 3)
                                    {
                                        _7910 = _8686 <= 5;
                                    }
                                    else
                                    {
                                        _7910 = false;
                                    }
                                    if (_7910)
                                    {
                                        int _7992 = 3 + (2 * (_8686 - 3));
                                        vec2 _8131 = (_8684 / vec2(_8685)) + vec2(0.5);
                                        vec2 _8132 = floor(_8131);
                                        vec2 _8133 = _8131 - _8132;
                                        vec2 _8136 = (_8132 - vec2(0.5)) * _8685;
                                        float _8137 = _8133.x;
                                        if (_7992 == 3)
                                        {
                                            float _8252 = 2.0 * _8137;
                                            float _8253 = 3.0 - _8252;
                                            float _8254 = 1.0 + _8252;
                                            _8119 = vec4(_8253, _8254, 0.0, 0.0);
                                            _8120 = vec4(((2.0 - _8137) / _8253) - 1.0, (_8137 / _8254) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_7992 == 5)
                                            {
                                                float _8237 = 3.0 * _8137;
                                                float _8238 = 4.0 - _8237;
                                                float _8239 = 1.0 + _8237;
                                                _8119 = vec4(_8238, 7.0, _8239, 0.0);
                                                _8120 = vec4(((3.0 - (2.0 * _8137)) / _8238) - 2.0, (3.0 + _8137) * 0.14285714924335479736328125, (_8137 / _8239) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _8211 = 5.0 * _8137;
                                                float _8212 = _8211 - 6.0;
                                                float _8213 = 11.0 * _8137;
                                                float _8214 = _8213 - 28.0;
                                                float _8216 = (-17.0) - _8213;
                                                float _8218 = (-1.0) - _8211;
                                                _8119 = vec4(_8212, _8214, _8216, _8218);
                                                float _8220 = 4.0 * _8137;
                                                _8120 = vec4(((_8220 - 5.0) / _8212) - 3.0, ((_8220 - 16.0) / _8214) - 1.0, (((-5.0) - (7.0 * _8137)) / _8216) + 1.0, ((-_8137) / _8218) + 3.0);
                                            }
                                        }
                                        float _8139 = _8133.y;
                                        if (_7992 == 3)
                                        {
                                            float _8309 = 2.0 * _8139;
                                            float _8310 = 3.0 - _8309;
                                            float _8311 = 1.0 + _8309;
                                            _8121 = vec4(_8310, _8311, 0.0, 0.0);
                                            _8122 = vec4(((2.0 - _8139) / _8310) - 1.0, (_8139 / _8311) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_7992 == 5)
                                            {
                                                float _8294 = 3.0 * _8139;
                                                float _8295 = 4.0 - _8294;
                                                float _8296 = 1.0 + _8294;
                                                _8121 = vec4(_8295, 7.0, _8296, 0.0);
                                                _8122 = vec4(((3.0 - (2.0 * _8139)) / _8295) - 2.0, (3.0 + _8139) * 0.14285714924335479736328125, (_8139 / _8296) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _8268 = 5.0 * _8139;
                                                float _8269 = _8268 - 6.0;
                                                float _8270 = 11.0 * _8139;
                                                float _8271 = _8270 - 28.0;
                                                float _8273 = (-17.0) - _8270;
                                                float _8275 = (-1.0) - _8268;
                                                _8121 = vec4(_8269, _8271, _8273, _8275);
                                                float _8277 = 4.0 * _8139;
                                                _8122 = vec4(((_8277 - 5.0) / _8269) - 3.0, ((_8277 - 16.0) / _8271) - 1.0, (((-5.0) - (7.0 * _8139)) / _8273) + 1.0, ((-_8139) / _8275) + 3.0);
                                            }
                                        }
                                        int _8142 = (_7992 / 2) + 1;
                                        int _8123 = 0;
                                        float _8124 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8123 < 4))
                                            {
                                                break;
                                            }
                                            if (_8123 >= _8142)
                                            {
                                                break;
                                            }
                                            int _8125 = 0;
                                            for (;;)
                                            {
                                                if (!(_8125 < 4))
                                                {
                                                    break;
                                                }
                                                if (_8125 >= _8142)
                                                {
                                                    break;
                                                }
                                                int _8167 = _8125;
                                                do
                                                {
                                                    vec2 _8328 = clamp(_8136 + (vec2(_8120[_8167], _8122[_8123]) * _8685), _8774.xy, _8774.zw);
                                                    if (_8775 < 0.0)
                                                    {
                                                        _8321 = texture(tex8, vec3(_8328, _8776));
                                                        break;
                                                    }
                                                    _8321 = texture(tex9, vec4(vec3(_8328, _8775), _8776));
                                                    break;
                                                } while(false);
                                                _8125++;
                                                _8124 += ((_8119[_8167] * _8121[_8123]) * _8321);
                                                continue;
                                            }
                                            _8123++;
                                            continue;
                                        }
                                        _7909 = _8124 / (dot(_8119, vec4(1.0)) * dot(_8121, vec4(1.0)));
                                        break;
                                    }
                                    if (_8686 == 6)
                                    {
                                        int _8002 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _8003 = _8687 * _8685;
                                        float _8347 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _8342 = 0;
                                        float _8343 = 0.0;
                                        float _8348 = float(_8002);
                                        for (;;)
                                        {
                                            if (!(_8342 < 32))
                                            {
                                                break;
                                            }
                                            if (_8342 >= _8002)
                                            {
                                                break;
                                            }
                                            float _8369 = (float(_8342) * 2.3999631404876708984375) + _8347;
                                            do
                                            {
                                                vec2 _8402 = clamp(_8684 + (vec2(cos(_8369), sin(_8369)) * (sqrt((float(_8342) + 0.5) / _8348) * _8003)), _8774.xy, _8774.zw);
                                                if (_8775 < 0.0)
                                                {
                                                    _8395 = texture(tex8, vec3(_8402, _8776));
                                                    break;
                                                }
                                                _8395 = texture(tex9, vec4(vec3(_8402, _8775), _8776));
                                                break;
                                            } while(false);
                                            _8342++;
                                            _8343 += _8395;
                                            continue;
                                        }
                                        _7909 = _8343 / _8348;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _8424 = clamp(_8684, _8774.xy, _8774.zw);
                                        if (_8775 < 0.0)
                                        {
                                            _8417 = texture(tex8, vec3(_8424, _8776));
                                            break;
                                        }
                                        _8417 = texture(tex9, vec4(vec3(_8424, _8775), _8776));
                                        break;
                                    } while(false);
                                    _7909 = _8417;
                                    break;
                                } while(false);
                                _7892 = _7909;
                                break;
                            } while(false);
                            _6631 = mix(_7345, _7892, _6629);
                        }
                        else
                        {
                            _6631 = _7345;
                        }
                        _6626 = mix(1.0, _6631, SceneLights_1.gObjectLights.data[_6223].shadow.y);
                        break;
                    } while(false);
                    _6224 = _6626;
                }
                else
                {
                    _6224 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_6223].shadow.x + 0.5) - 1) == 16)
                {
                    _6222 = _6224;
                }
                do
                {
                    int _8446 = int(SceneLights_1.gObjectLights.data[_6223].color.w);
                    if (_8446 == 3)
                    {
                        _8441 = -SceneLights_1.gObjectLights.data[_6223].direction.xyz;
                        _8439 = 0.0;
                        _8440 = 1.0;
                    }
                    else
                    {
                        vec3 _8451 = SceneLights_1.gObjectLights.data[_6223].position.xyz - vView.xyz;
                        float _8453 = max(length(_8451), 9.9999999747524270787835121154785e-07);
                        if (_8453 >= SceneLights_1.gObjectLights.data[_6223].position.w)
                        {
                            break;
                        }
                        vec3 _8459 = _8451 / vec3(_8453);
                        float _8460 = _8453 / SceneLights_1.gObjectLights.data[_6223].position.w;
                        float _8465 = clamp(1.0 - (((_8460 * _8460) * _8460) * _8460), 0.0, 1.0);
                        float _8477 = (_8465 * _8465) / max((SceneLights_1.gObjectLights.data[_6223].attenuation.x + (SceneLights_1.gObjectLights.data[_6223].attenuation.y * _8453)) + ((SceneLights_1.gObjectLights.data[_6223].attenuation.z * _8453) * _8453), 9.9999999747524270787835121154785e-07);
                        if (_8446 == 2)
                        {
                            float _8519 = dot(-_8459, SceneLights_1.gObjectLights.data[_6223].direction.xyz);
                            if (_8519 <= SceneLights_1.gObjectLights.data[_6223].spot.y)
                            {
                                break;
                            }
                            if (_8519 < SceneLights_1.gObjectLights.data[_6223].spot.x)
                            {
                                _8440 = _8477 * pow(max((_8519 - SceneLights_1.gObjectLights.data[_6223].spot.y) / max(SceneLights_1.gObjectLights.data[_6223].spot.x - SceneLights_1.gObjectLights.data[_6223].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_6223].direction.w);
                            }
                            else
                            {
                                _8440 = _8477;
                            }
                            _8439 = 0.0;
                        }
                        else
                        {
                            if (_8446 == 4)
                            {
                                vec3 _8484 = -_8451;
                                float _8487 = dot(_8484, SceneLights_1.gObjectLights.data[_6223].direction.xyz);
                                if (_8487 <= SceneLights_1.gObjectLights.data[_6223].attenuation.w)
                                {
                                    break;
                                }
                                float _8499 = sqrt(SceneLights_1.gObjectLights.data[_6223].attenuation.w * 0.5);
                                if (_8499 > 0.0)
                                {
                                    _8439 = smoothstep(SceneLights_1.gObjectLights.data[_6223].attenuation.w, SceneLights_1.gObjectLights.data[_6223].attenuation.w + _8499, _8487);
                                }
                                else
                                {
                                    _8439 = 1.0;
                                }
                                float _8507 = dot(_8484, cross(SceneLights_1.gObjectLights.data[_6223].direction.xyz, SceneLights_1.gObjectLights.data[_6223].up.xyz) * SceneLights_1.gObjectLights.data[_6223].up.w) / _8487;
                                float _8509 = dot(_8484, SceneLights_1.gObjectLights.data[_6223].up.xyz) / _8487;
                                float _8590 = SceneLights_1.gObjectLights.data[_6223].beam.y + (SceneLights_1.gObjectLights.data[_6223].beam.w * clamp(_8507 / SceneLights_1.gObjectLights.data[_6223].shape.z, 0.0, 1.0));
                                float _8607 = SceneLights_1.gObjectLights.data[_6223].spot.y / max(abs(_8509 - SceneLights_1.gObjectLights.data[_6223].spot.x), SceneLights_1.gObjectLights.data[_6223].spot.y);
                                float _8511 = _8439;
                                _8439 = max(0.0, SceneLights_1.gObjectLights.data[_6223].direction.w);
                                _8440 = _8477 * (((((1.0 - smoothstep(SceneLights_1.gObjectLights.data[_6223].shape.x, SceneLights_1.gObjectLights.data[_6223].beam.x, abs(_8507))) * (1.0 - smoothstep(_8590 - SceneLights_1.gObjectLights.data[_6223].spot.w, _8590 + SceneLights_1.gObjectLights.data[_6223].spot.w, _8509))) * (1.0 - smoothstep(SceneLights_1.gObjectLights.data[_6223].shape.y, SceneLights_1.gObjectLights.data[_6223].beam.z, -_8509))) * mix(SceneLights_1.gObjectLights.data[_6223].shape.w, 1.0, _8607 * _8607)) * _8511);
                            }
                            else
                            {
                                _8439 = 0.0;
                                _8440 = _8477;
                            }
                        }
                        _8441 = _8459;
                    }
                    float _8545 = _8440 * _6224;
                    float _8547 = dot(_3009, _8441);
                    float _8552 = (_8547 + _8439) / (1.0 + _8439);
                    if (_8552 <= 0.0)
                    {
                        break;
                    }
                    _6220 += ((SceneLights_1.gObjectLights.data[_6223].color.xyz * _8552) * _8545);
                    if (_8547 <= 0.0)
                    {
                        break;
                    }
                    _6221 += ((SceneLights_1.gObjectLights.data[_6223].color.xyz * pow(max(dot(_3009, normalize(_8441 + _6268)), 0.0), _6272)) * _8545);
                    break;
                } while(false);
                _6223++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _6224 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _6224 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _6219 = max(_6611 - (_6566 * ((1.0 - _6222) * SceneLights_1.gLateParams.y)), vec3(0.0));
            }
            else
            {
                _6219 = _6611;
            }
            _6219 = (_6219 + (max(_6521 - _6566, vec3(0.0)) * min(_6220, vec3(1.0)))) + min(_6221 * _6224, vec3(1.0));
        }
        else
        {
            _6219 = _6521;
        }
        vec3 _8619 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _8621 = _8619 * vec3(0.077399380505084991455078125);
        vec3 _8626 = pow((_8619 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _8614;
        if (_8619.x <= 0.040449999272823333740234375)
        {
            _8614 = _8621.x;
        }
        else
        {
            _8614 = _8626.x;
        }
        float _8615;
        if (_8619.y <= 0.040449999272823333740234375)
        {
            _8615 = _8621.y;
        }
        else
        {
            _8615 = _8626.y;
        }
        float _8616;
        if (_8619.z <= 0.040449999272823333740234375)
        {
            _8616 = _8621.z;
        }
        else
        {
            _8616 = _8626.z;
        }
        _6218 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_8614, _8615, _8616), _6219, vec3(_6367)), _8743.w);
        break;
    } while(false);
    rhi_FragColor = _6218;
}

