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
} SceneFrame_1;

layout(std140) uniform SceneEnvironment
{
    vec4 gAmbient;
    vec4 gFogColor;
    vec4 gFogRange;
    ivec4 gLightCount;
    _Array_std140_Light8 gLights;
    vec4 gCabDimming;
    vec4 gDialTint;
    vec4 gDialParams;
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
    bool _6789 = false;
    vec3 _3041 = dFdx(vView.xyz);
    vec3 _3044 = dFdy(vView.xyz);
    vec3 _3016 = normalize(cross(_3041, _3044));
    vec3 _3010;
    if (dot(_3016, vView.xyz) > 0.0)
    {
        _3010 = -_3016;
    }
    else
    {
        _3010 = _3016;
    }
    float _3023 = length(vNormal.xyz);
    if (_3023 > 9.9999999747524270787835121154785e-07)
    {
        _3010 = vNormal.xyz / vec3(_3023);
    }
    else
    {
        _3010 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_3010, _3010) < (-0.89999997615814208984375))
    {
        _3010 = -_3010;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _3046;
    do
    {
        int _3047;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _3047 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _3047 = -1;
        }
        bool _3048;
        if (_3047 >= 0)
        {
            _3048 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _3048 = false;
        }
        if (_3048)
        {
            float _3082 = (SceneMaterial_1.gMatParams.z * float(_3047)) * 0.0039215688593685626983642578125;
            float _3049;
            if (_3082 > 0.9900000095367431640625)
            {
                _3049 = 1.0;
            }
            else
            {
                _3049 = _3082;
            }
            _3046 = _3049;
            break;
        }
        _3046 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _3046);
    bool _3108 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    bool _3109 = STAGES > 0;
    vec4 _3094;
    if (_3109)
    {
        if (S0_TEX != 0)
        {
            vec2 _3320;
            if (S0_UV == 1)
            {
                _3320 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _3320 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _3320 = vUv3;
                    }
                    else
                    {
                        _3320 = vUv0;
                    }
                }
            }
            _3094 = texture(tex0, _3320);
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
    bool _3121 = STAGES > 1;
    vec4 _3095;
    vec2 _3096;
    if (_3121)
    {
        if (S1_TEX != 0)
        {
            vec2 _3340;
            if (S1_UV == 1)
            {
                _3340 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _3340 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _3340 = vUv3;
                    }
                    else
                    {
                        _3340 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _3360;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _3379 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _3382 = cos(_3379) * SceneMaterial_1.gStageBump.data[0].x;
                        float _3384 = sin(_3379) * SceneMaterial_1.gStageBump.data[0].x;
                        _3360 = vec4(_3382, _3384, -_3384, _3382);
                    }
                    else
                    {
                        _3360 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _3396 = ((_3094.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3398 = _3396.x;
                    float _3401 = _3396.y;
                    _3096 = _3340 + vec2((_3360.x * _3398) + (_3360.z * _3401), (_3360.y * _3398) + (_3360.w * _3401));
                }
                else
                {
                    _3096 = _3340;
                }
            }
            else
            {
                _3096 = _3340;
            }
            _3095 = texture(tex1, _3096);
        }
        else
        {
            _3095 = vec4(1.0);
        }
    }
    else
    {
        _3095 = vec4(1.0);
    }
    bool _3146 = STAGES > 2;
    vec4 _3097;
    if (_3146)
    {
        if (S2_TEX != 0)
        {
            vec2 _3410;
            if (S2_UV == 1)
            {
                _3410 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _3410 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _3410 = vUv3;
                    }
                    else
                    {
                        _3410 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _3430;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _3449 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _3452 = cos(_3449) * SceneMaterial_1.gStageBump.data[1].x;
                        float _3454 = sin(_3449) * SceneMaterial_1.gStageBump.data[1].x;
                        _3430 = vec4(_3452, _3454, -_3454, _3452);
                    }
                    else
                    {
                        _3430 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _3466 = ((_3095.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3468 = _3466.x;
                    float _3471 = _3466.y;
                    _3096 = _3410 + vec2((_3430.x * _3468) + (_3430.z * _3471), (_3430.y * _3468) + (_3430.w * _3471));
                }
                else
                {
                    _3096 = _3410;
                }
            }
            else
            {
                _3096 = _3410;
            }
            _3097 = texture(tex2, _3096);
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
    bool _3171 = STAGES > 3;
    vec4 _3098;
    if (_3171)
    {
        if (S3_TEX != 0)
        {
            vec2 _3480;
            if (S3_UV == 1)
            {
                _3480 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _3480 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _3480 = vUv3;
                    }
                    else
                    {
                        _3480 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _3500;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _3519 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _3522 = cos(_3519) * SceneMaterial_1.gStageBump.data[2].x;
                        float _3524 = sin(_3519) * SceneMaterial_1.gStageBump.data[2].x;
                        _3500 = vec4(_3522, _3524, -_3524, _3522);
                    }
                    else
                    {
                        _3500 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _3536 = ((_3097.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3538 = _3536.x;
                    float _3541 = _3536.y;
                    _3096 = _3480 + vec2((_3500.x * _3538) + (_3500.z * _3541), (_3500.y * _3538) + (_3500.w * _3541));
                }
                else
                {
                    _3096 = _3480;
                }
            }
            else
            {
                _3096 = _3480;
            }
            _3098 = texture(tex3, _3096);
        }
        else
        {
            _3098 = vec4(1.0);
        }
    }
    else
    {
        _3098 = vec4(1.0);
    }
    if (_3109)
    {
        if (S0_TEX == 2)
        {
            if (_3094.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3121)
    {
        if (S1_TEX == 2)
        {
            if (_3095.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3146)
    {
        if (S2_TEX == 2)
        {
            if (_3097.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3171)
    {
        if (S3_TEX == 2)
        {
            if (_3098.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _3099;
    if (_3108)
    {
        _3099 = S0_COLOR_OP != 22;
    }
    else
    {
        _3099 = false;
    }
    vec4 _3550;
    if (_3099)
    {
        vec3 _3599 = clamp(_3094.xyz, vec3(0.0), vec3(1.0));
        vec3 _3567 = _3599 * 12.9200000762939453125;
        vec3 _3571 = (pow(_3599, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3561;
        if (_3599.x <= 0.003130800090730190277099609375)
        {
            _3561 = _3567.x;
        }
        else
        {
            _3561 = _3571.x;
        }
        float _3562;
        if (_3599.y <= 0.003130800090730190277099609375)
        {
            _3562 = _3567.y;
        }
        else
        {
            _3562 = _3571.y;
        }
        float _3563;
        if (_3599.z <= 0.003130800090730190277099609375)
        {
            _3563 = _3567.z;
        }
        else
        {
            _3563 = _3571.z;
        }
        _3550 = vec4(vec3(_3561, _3562, _3563), _3094.w);
    }
    else
    {
        _3550 = _3094;
    }
    bool _3600;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3600 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _3600 = false;
    }
    vec4 _3601;
    if (_3600)
    {
        _3601 = vec4(0.0, 0.0, 0.0, _3550.w);
    }
    else
    {
        _3601 = _3550;
    }
    if (_3108)
    {
        _3099 = S1_COLOR_OP != 22;
    }
    else
    {
        _3099 = false;
    }
    vec4 _3628;
    if (_3099)
    {
        vec3 _3677 = clamp(_3095.xyz, vec3(0.0), vec3(1.0));
        vec3 _3645 = _3677 * 12.9200000762939453125;
        vec3 _3649 = (pow(_3677, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3639;
        if (_3677.x <= 0.003130800090730190277099609375)
        {
            _3639 = _3645.x;
        }
        else
        {
            _3639 = _3649.x;
        }
        float _3640;
        if (_3677.y <= 0.003130800090730190277099609375)
        {
            _3640 = _3645.y;
        }
        else
        {
            _3640 = _3649.y;
        }
        float _3641;
        if (_3677.z <= 0.003130800090730190277099609375)
        {
            _3641 = _3645.z;
        }
        else
        {
            _3641 = _3649.z;
        }
        _3628 = vec4(vec3(_3639, _3640, _3641), _3095.w);
    }
    else
    {
        _3628 = _3095;
    }
    bool _3678;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3678 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _3678 = false;
    }
    vec4 _3679;
    if (_3678)
    {
        _3679 = vec4(0.0, 0.0, 0.0, _3628.w);
    }
    else
    {
        _3679 = _3628;
    }
    if (_3108)
    {
        _3099 = S2_COLOR_OP != 22;
    }
    else
    {
        _3099 = false;
    }
    vec4 _3706;
    if (_3099)
    {
        vec3 _3755 = clamp(_3097.xyz, vec3(0.0), vec3(1.0));
        vec3 _3723 = _3755 * 12.9200000762939453125;
        vec3 _3727 = (pow(_3755, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3717;
        if (_3755.x <= 0.003130800090730190277099609375)
        {
            _3717 = _3723.x;
        }
        else
        {
            _3717 = _3727.x;
        }
        float _3718;
        if (_3755.y <= 0.003130800090730190277099609375)
        {
            _3718 = _3723.y;
        }
        else
        {
            _3718 = _3727.y;
        }
        float _3719;
        if (_3755.z <= 0.003130800090730190277099609375)
        {
            _3719 = _3723.z;
        }
        else
        {
            _3719 = _3727.z;
        }
        _3706 = vec4(vec3(_3717, _3718, _3719), _3097.w);
    }
    else
    {
        _3706 = _3097;
    }
    bool _3756;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3756 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _3756 = false;
    }
    vec4 _3757;
    if (_3756)
    {
        _3757 = vec4(0.0, 0.0, 0.0, _3706.w);
    }
    else
    {
        _3757 = _3706;
    }
    vec4 _3784;
    if (_3108)
    {
        vec3 _3833 = clamp(_3098.xyz, vec3(0.0), vec3(1.0));
        vec3 _3801 = _3833 * 12.9200000762939453125;
        vec3 _3805 = (pow(_3833, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3795;
        if (_3833.x <= 0.003130800090730190277099609375)
        {
            _3795 = _3801.x;
        }
        else
        {
            _3795 = _3805.x;
        }
        float _3796;
        if (_3833.y <= 0.003130800090730190277099609375)
        {
            _3796 = _3801.y;
        }
        else
        {
            _3796 = _3805.y;
        }
        float _3797;
        if (_3833.z <= 0.003130800090730190277099609375)
        {
            _3797 = _3801.z;
        }
        else
        {
            _3797 = _3805.z;
        }
        _3784 = vec4(vec3(_3795, _3796, _3797), _3098.w);
    }
    else
    {
        _3784 = _3098;
    }
    bool _3834;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3834 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _3834 = false;
    }
    vec4 _3835;
    if (_3834)
    {
        _3835 = vec4(0.0, 0.0, 0.0, _3784.w);
    }
    else
    {
        _3835 = _3784;
    }
    if (_3121)
    {
        _3099 = S1_TEX != 0;
    }
    else
    {
        _3099 = false;
    }
    if (_3099)
    {
        _3099 = S1_COLOR_OP != 22;
    }
    else
    {
        _3099 = false;
    }
    if (_3099)
    {
        _3099 = (SceneMaterial_1.gMatFlags.w & 256) != 0;
    }
    else
    {
        _3099 = false;
    }
    vec4 _3100;
    if (_3099)
    {
        vec4 _3863;
        do
        {
            if ((SceneMaterial_1.gMatFlags.w & 256) == 0)
            {
                _3863 = _3095;
                break;
            }
            bool _3876 = _3095.w > 0.5;
            vec3 _3864;
            if (_3876)
            {
                _3864 = vec3(SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z);
            }
            else
            {
                _3864 = SceneEnvironment_1.gDialTint.xyz * SceneEnvironment_1.gDialParams.y;
            }
            vec3 _3896 = _3864;
            vec3 _3897 = _3095.xyz * _3896;
            float _3903 = max(max(_3897.x, _3897.y), max(_3897.z, 0.001000000047497451305389404296875));
            vec3 _3910 = _3897 * ((0.800000011920928955078125 * (1.0 - exp(_3903 * (-1.25)))) / _3903);
            if (!_3876)
            {
                _3864 = _3910 + (SceneEnvironment_1.gDialTint.xyz * ((SceneEnvironment_1.gDialParams.x * _3095.w) * (1.0 - dot(_3601.xyz, vec3(0.2989999949932098388671875, 0.58700001239776611328125, 0.114000000059604644775390625)))));
            }
            else
            {
                _3864 = _3910;
            }
            _3863 = vec4(_3864 * SceneEnvironment_1.gDialTint.w, _3095.w);
            break;
        } while(false);
        _3100 = _3863;
    }
    else
    {
        _3100 = _3679;
    }
    if (lit)
    {
        _3094 = _203;
    }
    else
    {
        _3094 = vDiffuse;
    }
    vec4 _3936;
    if (STAGES > 0)
    {
        int _3976 = S0_COLOR_ARG1 & 15;
        vec4 _3973;
        if (_3976 == 0)
        {
            _3973 = _3094;
        }
        else
        {
            if (_3976 == 2)
            {
                _3973 = _3601;
            }
            else
            {
                if (_3976 == 3)
                {
                    _3973 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3973 = _3094;
                }
            }
        }
        int _3993 = S0_COLOR_ARG2 & 15;
        vec4 _3990;
        if (_3993 == 0)
        {
            _3990 = _3094;
        }
        else
        {
            if (_3993 == 2)
            {
                _3990 = _3601;
            }
            else
            {
                if (_3993 == 3)
                {
                    _3990 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3990 = _3094;
                }
            }
        }
        vec4 _4007;
        if (S0_COLOR_OP == 2)
        {
            _4007 = _3973;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _4007 = _3990;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _4007 = _3973 * _3990;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _4007 = (_3973 * _3990) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _4007 = _3973 + _3990;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _4007 = mix(_3990, _3973, vec4(_3601.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _4007 = mix(_3990, _3973, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _4007 = mix(_3990, _3973, vec4(_3094.w));
                                    }
                                    else
                                    {
                                        _4007 = _3094;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4059 = S0_ALPHA_ARG1 & 15;
        vec4 _4056;
        if (_4059 == 0)
        {
            _4056 = _3094;
        }
        else
        {
            if (_4059 == 2)
            {
                _4056 = _3601;
            }
            else
            {
                if (_4059 == 3)
                {
                    _4056 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4056 = _3094;
                }
            }
        }
        int _4076 = S0_ALPHA_ARG2 & 15;
        vec4 _4073;
        if (_4076 == 0)
        {
            _4073 = _3094;
        }
        else
        {
            if (_4076 == 2)
            {
                _4073 = _3601;
            }
            else
            {
                if (_4076 == 3)
                {
                    _4073 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4073 = _3094;
                }
            }
        }
        vec4 _4090;
        if (S0_ALPHA_OP == 2)
        {
            _4090 = _4056;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _4090 = _4073;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _4090 = _4056 * _4073;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _4090 = (_4056 * _4073) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _4090 = _4056 + _4073;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _4090 = mix(_4073, _4056, vec4(_3601.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _4090 = mix(_4073, _4056, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _4090 = mix(_4073, _4056, vec4(_3094.w));
                                    }
                                    else
                                    {
                                        _4090 = _3094;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3936 = vec4(_4007.xyz, _4090.w);
    }
    else
    {
        _3936 = _3094;
    }
    if (STAGES > 1)
    {
        int _4153 = S1_COLOR_ARG1 & 15;
        vec4 _4150;
        if (_4153 == 0)
        {
            _4150 = _3094;
        }
        else
        {
            if (_4153 == 2)
            {
                _4150 = _3100;
            }
            else
            {
                if (_4153 == 3)
                {
                    _4150 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4150 = _3936;
                }
            }
        }
        int _4170 = S1_COLOR_ARG2 & 15;
        vec4 _4167;
        if (_4170 == 0)
        {
            _4167 = _3094;
        }
        else
        {
            if (_4170 == 2)
            {
                _4167 = _3100;
            }
            else
            {
                if (_4170 == 3)
                {
                    _4167 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4167 = _3936;
                }
            }
        }
        vec4 _4184;
        if (S1_COLOR_OP == 2)
        {
            _4184 = _4150;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _4184 = _4167;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _4184 = _4150 * _4167;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _4184 = (_4150 * _4167) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _4184 = _4150 + _4167;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _4184 = mix(_4167, _4150, vec4(_3100.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _4184 = mix(_4167, _4150, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _4184 = mix(_4167, _4150, vec4(_3936.w));
                                    }
                                    else
                                    {
                                        _4184 = _3936;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4236 = S1_ALPHA_ARG1 & 15;
        vec4 _4233;
        if (_4236 == 0)
        {
            _4233 = _3094;
        }
        else
        {
            if (_4236 == 2)
            {
                _4233 = _3100;
            }
            else
            {
                if (_4236 == 3)
                {
                    _4233 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4233 = _3936;
                }
            }
        }
        int _4253 = S1_ALPHA_ARG2 & 15;
        vec4 _4250;
        if (_4253 == 0)
        {
            _4250 = _3094;
        }
        else
        {
            if (_4253 == 2)
            {
                _4250 = _3100;
            }
            else
            {
                if (_4253 == 3)
                {
                    _4250 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4250 = _3936;
                }
            }
        }
        vec4 _4267;
        if (S1_ALPHA_OP == 2)
        {
            _4267 = _4233;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _4267 = _4250;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _4267 = _4233 * _4250;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _4267 = (_4233 * _4250) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _4267 = _4233 + _4250;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _4267 = mix(_4250, _4233, vec4(_3100.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _4267 = mix(_4250, _4233, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _4267 = mix(_4250, _4233, vec4(_3936.w));
                                    }
                                    else
                                    {
                                        _4267 = _3936;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3936 = vec4(_4184.xyz, _4267.w);
    }
    if (STAGES > 2)
    {
        int _4330 = S2_COLOR_ARG1 & 15;
        vec4 _4327;
        if (_4330 == 0)
        {
            _4327 = _3094;
        }
        else
        {
            if (_4330 == 2)
            {
                _4327 = _3757;
            }
            else
            {
                if (_4330 == 3)
                {
                    _4327 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4327 = _3936;
                }
            }
        }
        int _4347 = S2_COLOR_ARG2 & 15;
        vec4 _4344;
        if (_4347 == 0)
        {
            _4344 = _3094;
        }
        else
        {
            if (_4347 == 2)
            {
                _4344 = _3757;
            }
            else
            {
                if (_4347 == 3)
                {
                    _4344 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4344 = _3936;
                }
            }
        }
        vec4 _4361;
        if (S2_COLOR_OP == 2)
        {
            _4361 = _4327;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _4361 = _4344;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _4361 = _4327 * _4344;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _4361 = (_4327 * _4344) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _4361 = _4327 + _4344;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _4361 = mix(_4344, _4327, vec4(_3757.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _4361 = mix(_4344, _4327, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _4361 = mix(_4344, _4327, vec4(_3936.w));
                                    }
                                    else
                                    {
                                        _4361 = _3936;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4413 = S2_ALPHA_ARG1 & 15;
        vec4 _4410;
        if (_4413 == 0)
        {
            _4410 = _3094;
        }
        else
        {
            if (_4413 == 2)
            {
                _4410 = _3757;
            }
            else
            {
                if (_4413 == 3)
                {
                    _4410 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4410 = _3936;
                }
            }
        }
        int _4430 = S2_ALPHA_ARG2 & 15;
        vec4 _4427;
        if (_4430 == 0)
        {
            _4427 = _3094;
        }
        else
        {
            if (_4430 == 2)
            {
                _4427 = _3757;
            }
            else
            {
                if (_4430 == 3)
                {
                    _4427 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4427 = _3936;
                }
            }
        }
        vec4 _4444;
        if (S2_ALPHA_OP == 2)
        {
            _4444 = _4410;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _4444 = _4427;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _4444 = _4410 * _4427;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _4444 = (_4410 * _4427) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _4444 = _4410 + _4427;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _4444 = mix(_4427, _4410, vec4(_3757.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _4444 = mix(_4427, _4410, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _4444 = mix(_4427, _4410, vec4(_3936.w));
                                    }
                                    else
                                    {
                                        _4444 = _3936;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3936 = vec4(_4361.xyz, _4444.w);
    }
    if (STAGES > 3)
    {
        int _4507 = S3_COLOR_ARG1 & 15;
        vec4 _4504;
        if (_4507 == 0)
        {
            _4504 = _3094;
        }
        else
        {
            if (_4507 == 2)
            {
                _4504 = _3835;
            }
            else
            {
                if (_4507 == 3)
                {
                    _4504 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4504 = _3936;
                }
            }
        }
        int _4524 = S3_COLOR_ARG2 & 15;
        vec4 _4521;
        if (_4524 == 0)
        {
            _4521 = _3094;
        }
        else
        {
            if (_4524 == 2)
            {
                _4521 = _3835;
            }
            else
            {
                if (_4524 == 3)
                {
                    _4521 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4521 = _3936;
                }
            }
        }
        vec4 _4538;
        if (S3_COLOR_OP == 2)
        {
            _4538 = _4504;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _4538 = _4521;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _4538 = _4504 * _4521;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _4538 = (_4504 * _4521) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _4538 = _4504 + _4521;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _4538 = mix(_4521, _4504, vec4(_3835.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _4538 = mix(_4521, _4504, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _4538 = mix(_4521, _4504, vec4(_3936.w));
                                    }
                                    else
                                    {
                                        _4538 = _3936;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4590 = S3_ALPHA_ARG1 & 15;
        vec4 _4587;
        if (_4590 == 0)
        {
            _4587 = _3094;
        }
        else
        {
            if (_4590 == 2)
            {
                _4587 = _3835;
            }
            else
            {
                if (_4590 == 3)
                {
                    _4587 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4587 = _3936;
                }
            }
        }
        int _4607 = S3_ALPHA_ARG2 & 15;
        vec4 _4604;
        if (_4607 == 0)
        {
            _4604 = _3094;
        }
        else
        {
            if (_4607 == 2)
            {
                _4604 = _3835;
            }
            else
            {
                if (_4607 == 3)
                {
                    _4604 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4604 = _3936;
                }
            }
        }
        vec4 _4621;
        if (S3_ALPHA_OP == 2)
        {
            _4621 = _4587;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _4621 = _4604;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _4621 = _4587 * _4604;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _4621 = (_4587 * _4604) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _4621 = _4587 + _4604;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _4621 = mix(_4604, _4587, vec4(_3835.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _4621 = mix(_4604, _4587, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _4621 = mix(_4604, _4587, vec4(_3936.w));
                                    }
                                    else
                                    {
                                        _4621 = _3936;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3936 = vec4(_4538.xyz, _4621.w);
    }
    vec4 _8702 = _3936;
    vec4 _8703 = _3936;
    vec4 _8704 = _3936;
    if (lit)
    {
        vec4 _3300 = vec4(0.0, 0.0, 0.0, _3046);
        vec4 _4670;
        if (STAGES > 0)
        {
            int _4710 = S0_COLOR_ARG1 & 15;
            vec4 _4707;
            if (_4710 == 0)
            {
                _4707 = _3300;
            }
            else
            {
                if (_4710 == 2)
                {
                    _4707 = _3601;
                }
                else
                {
                    if (_4710 == 3)
                    {
                        _4707 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4707 = _3300;
                    }
                }
            }
            int _4727 = S0_COLOR_ARG2 & 15;
            vec4 _4724;
            if (_4727 == 0)
            {
                _4724 = _3300;
            }
            else
            {
                if (_4727 == 2)
                {
                    _4724 = _3601;
                }
                else
                {
                    if (_4727 == 3)
                    {
                        _4724 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4724 = _3300;
                    }
                }
            }
            vec4 _4741;
            if (S0_COLOR_OP == 2)
            {
                _4741 = _4707;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _4741 = _4724;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _4741 = _4707 * _4724;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _4741 = (_4707 * _4724) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _4741 = _4707 + _4724;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _4741 = mix(_4724, _4707, vec4(_3601.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _4741 = mix(_4724, _4707, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _4741 = mix(_4724, _4707, vec4(_3046));
                                        }
                                        else
                                        {
                                            _4741 = _3300;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4793 = S0_ALPHA_ARG1 & 15;
            vec4 _4790;
            if (_4793 == 0)
            {
                _4790 = _3300;
            }
            else
            {
                if (_4793 == 2)
                {
                    _4790 = _3601;
                }
                else
                {
                    if (_4793 == 3)
                    {
                        _4790 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4790 = _3300;
                    }
                }
            }
            int _4810 = S0_ALPHA_ARG2 & 15;
            vec4 _4807;
            if (_4810 == 0)
            {
                _4807 = _3300;
            }
            else
            {
                if (_4810 == 2)
                {
                    _4807 = _3601;
                }
                else
                {
                    if (_4810 == 3)
                    {
                        _4807 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4807 = _3300;
                    }
                }
            }
            vec4 _4824;
            if (S0_ALPHA_OP == 2)
            {
                _4824 = _4790;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _4824 = _4807;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _4824 = _4790 * _4807;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _4824 = (_4790 * _4807) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _4824 = _4790 + _4807;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _4824 = mix(_4807, _4790, vec4(_3601.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _4824 = mix(_4807, _4790, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _4824 = mix(_4807, _4790, vec4(_3046));
                                        }
                                        else
                                        {
                                            _4824 = _3300;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4670 = vec4(_4741.xyz, _4824.w);
        }
        else
        {
            _4670 = _3300;
        }
        if (STAGES > 1)
        {
            int _4887 = S1_COLOR_ARG1 & 15;
            vec4 _4884;
            if (_4887 == 0)
            {
                _4884 = _3300;
            }
            else
            {
                if (_4887 == 2)
                {
                    _4884 = _3100;
                }
                else
                {
                    if (_4887 == 3)
                    {
                        _4884 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4884 = _4670;
                    }
                }
            }
            int _4904 = S1_COLOR_ARG2 & 15;
            vec4 _4901;
            if (_4904 == 0)
            {
                _4901 = _3300;
            }
            else
            {
                if (_4904 == 2)
                {
                    _4901 = _3100;
                }
                else
                {
                    if (_4904 == 3)
                    {
                        _4901 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4901 = _4670;
                    }
                }
            }
            vec4 _4918;
            if (S1_COLOR_OP == 2)
            {
                _4918 = _4884;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _4918 = _4901;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _4918 = _4884 * _4901;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _4918 = (_4884 * _4901) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _4918 = _4884 + _4901;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _4918 = mix(_4901, _4884, vec4(_3100.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _4918 = mix(_4901, _4884, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _4918 = mix(_4901, _4884, vec4(_4670.w));
                                        }
                                        else
                                        {
                                            _4918 = _4670;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4970 = S1_ALPHA_ARG1 & 15;
            vec4 _4967;
            if (_4970 == 0)
            {
                _4967 = _3300;
            }
            else
            {
                if (_4970 == 2)
                {
                    _4967 = _3100;
                }
                else
                {
                    if (_4970 == 3)
                    {
                        _4967 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4967 = _4670;
                    }
                }
            }
            int _4987 = S1_ALPHA_ARG2 & 15;
            vec4 _4984;
            if (_4987 == 0)
            {
                _4984 = _3300;
            }
            else
            {
                if (_4987 == 2)
                {
                    _4984 = _3100;
                }
                else
                {
                    if (_4987 == 3)
                    {
                        _4984 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4984 = _4670;
                    }
                }
            }
            vec4 _5001;
            if (S1_ALPHA_OP == 2)
            {
                _5001 = _4967;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5001 = _4984;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5001 = _4967 * _4984;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5001 = (_4967 * _4984) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5001 = _4967 + _4984;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5001 = mix(_4984, _4967, vec4(_3100.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5001 = mix(_4984, _4967, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5001 = mix(_4984, _4967, vec4(_4670.w));
                                        }
                                        else
                                        {
                                            _5001 = _4670;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4670 = vec4(_4918.xyz, _5001.w);
        }
        if (STAGES > 2)
        {
            int _5064 = S2_COLOR_ARG1 & 15;
            vec4 _5061;
            if (_5064 == 0)
            {
                _5061 = _3300;
            }
            else
            {
                if (_5064 == 2)
                {
                    _5061 = _3757;
                }
                else
                {
                    if (_5064 == 3)
                    {
                        _5061 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5061 = _4670;
                    }
                }
            }
            int _5081 = S2_COLOR_ARG2 & 15;
            vec4 _5078;
            if (_5081 == 0)
            {
                _5078 = _3300;
            }
            else
            {
                if (_5081 == 2)
                {
                    _5078 = _3757;
                }
                else
                {
                    if (_5081 == 3)
                    {
                        _5078 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5078 = _4670;
                    }
                }
            }
            vec4 _5095;
            if (S2_COLOR_OP == 2)
            {
                _5095 = _5061;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _5095 = _5078;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _5095 = _5061 * _5078;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _5095 = (_5061 * _5078) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _5095 = _5061 + _5078;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _5095 = mix(_5078, _5061, vec4(_3757.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _5095 = mix(_5078, _5061, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _5095 = mix(_5078, _5061, vec4(_4670.w));
                                        }
                                        else
                                        {
                                            _5095 = _4670;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5147 = S2_ALPHA_ARG1 & 15;
            vec4 _5144;
            if (_5147 == 0)
            {
                _5144 = _3300;
            }
            else
            {
                if (_5147 == 2)
                {
                    _5144 = _3757;
                }
                else
                {
                    if (_5147 == 3)
                    {
                        _5144 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5144 = _4670;
                    }
                }
            }
            int _5164 = S2_ALPHA_ARG2 & 15;
            vec4 _5161;
            if (_5164 == 0)
            {
                _5161 = _3300;
            }
            else
            {
                if (_5164 == 2)
                {
                    _5161 = _3757;
                }
                else
                {
                    if (_5164 == 3)
                    {
                        _5161 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5161 = _4670;
                    }
                }
            }
            vec4 _5178;
            if (S2_ALPHA_OP == 2)
            {
                _5178 = _5144;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _5178 = _5161;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _5178 = _5144 * _5161;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _5178 = (_5144 * _5161) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _5178 = _5144 + _5161;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _5178 = mix(_5161, _5144, vec4(_3757.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _5178 = mix(_5161, _5144, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _5178 = mix(_5161, _5144, vec4(_4670.w));
                                        }
                                        else
                                        {
                                            _5178 = _4670;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4670 = vec4(_5095.xyz, _5178.w);
        }
        if (STAGES > 3)
        {
            int _5241 = S3_COLOR_ARG1 & 15;
            vec4 _5238;
            if (_5241 == 0)
            {
                _5238 = _3300;
            }
            else
            {
                if (_5241 == 2)
                {
                    _5238 = _3835;
                }
                else
                {
                    if (_5241 == 3)
                    {
                        _5238 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5238 = _4670;
                    }
                }
            }
            int _5258 = S3_COLOR_ARG2 & 15;
            vec4 _5255;
            if (_5258 == 0)
            {
                _5255 = _3300;
            }
            else
            {
                if (_5258 == 2)
                {
                    _5255 = _3835;
                }
                else
                {
                    if (_5258 == 3)
                    {
                        _5255 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5255 = _4670;
                    }
                }
            }
            vec4 _5272;
            if (S3_COLOR_OP == 2)
            {
                _5272 = _5238;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _5272 = _5255;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _5272 = _5238 * _5255;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _5272 = (_5238 * _5255) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _5272 = _5238 + _5255;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _5272 = mix(_5255, _5238, vec4(_3835.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _5272 = mix(_5255, _5238, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _5272 = mix(_5255, _5238, vec4(_4670.w));
                                        }
                                        else
                                        {
                                            _5272 = _4670;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5324 = S3_ALPHA_ARG1 & 15;
            vec4 _5321;
            if (_5324 == 0)
            {
                _5321 = _3300;
            }
            else
            {
                if (_5324 == 2)
                {
                    _5321 = _3835;
                }
                else
                {
                    if (_5324 == 3)
                    {
                        _5321 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5321 = _4670;
                    }
                }
            }
            int _5341 = S3_ALPHA_ARG2 & 15;
            vec4 _5338;
            if (_5341 == 0)
            {
                _5338 = _3300;
            }
            else
            {
                if (_5341 == 2)
                {
                    _5338 = _3835;
                }
                else
                {
                    if (_5341 == 3)
                    {
                        _5338 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5338 = _4670;
                    }
                }
            }
            vec4 _5355;
            if (S3_ALPHA_OP == 2)
            {
                _5355 = _5321;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _5355 = _5338;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _5355 = _5321 * _5338;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _5355 = (_5321 * _5338) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _5355 = _5321 + _5338;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _5355 = mix(_5338, _5321, vec4(_3835.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _5355 = mix(_5338, _5321, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _5355 = mix(_5338, _5321, vec4(_4670.w));
                                        }
                                        else
                                        {
                                            _5355 = _4670;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4670 = vec4(_5272.xyz, _5355.w);
        }
        _8703 = _4670;
        vec4 _5405;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _5405 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _3046);
                break;
            }
            _5405 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _3046);
            break;
        } while(false);
        vec4 _5449;
        if (STAGES > 0)
        {
            int _5489 = S0_COLOR_ARG1 & 15;
            vec4 _5486;
            if (_5489 == 0)
            {
                _5486 = _5405;
            }
            else
            {
                if (_5489 == 2)
                {
                    _5486 = _3601;
                }
                else
                {
                    if (_5489 == 3)
                    {
                        _5486 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5486 = _5405;
                    }
                }
            }
            int _5506 = S0_COLOR_ARG2 & 15;
            vec4 _5503;
            if (_5506 == 0)
            {
                _5503 = _5405;
            }
            else
            {
                if (_5506 == 2)
                {
                    _5503 = _3601;
                }
                else
                {
                    if (_5506 == 3)
                    {
                        _5503 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5503 = _5405;
                    }
                }
            }
            vec4 _5520;
            if (S0_COLOR_OP == 2)
            {
                _5520 = _5486;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _5520 = _5503;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _5520 = _5486 * _5503;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _5520 = (_5486 * _5503) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _5520 = _5486 + _5503;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _5520 = mix(_5503, _5486, vec4(_3601.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _5520 = mix(_5503, _5486, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _5520 = mix(_5503, _5486, vec4(_5405.w));
                                        }
                                        else
                                        {
                                            _5520 = _5405;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5572 = S0_ALPHA_ARG1 & 15;
            vec4 _5569;
            if (_5572 == 0)
            {
                _5569 = _5405;
            }
            else
            {
                if (_5572 == 2)
                {
                    _5569 = _3601;
                }
                else
                {
                    if (_5572 == 3)
                    {
                        _5569 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5569 = _5405;
                    }
                }
            }
            int _5589 = S0_ALPHA_ARG2 & 15;
            vec4 _5586;
            if (_5589 == 0)
            {
                _5586 = _5405;
            }
            else
            {
                if (_5589 == 2)
                {
                    _5586 = _3601;
                }
                else
                {
                    if (_5589 == 3)
                    {
                        _5586 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5586 = _5405;
                    }
                }
            }
            vec4 _5603;
            if (S0_ALPHA_OP == 2)
            {
                _5603 = _5569;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _5603 = _5586;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _5603 = _5569 * _5586;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _5603 = (_5569 * _5586) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _5603 = _5569 + _5586;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _5603 = mix(_5586, _5569, vec4(_3601.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _5603 = mix(_5586, _5569, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _5603 = mix(_5586, _5569, vec4(_5405.w));
                                        }
                                        else
                                        {
                                            _5603 = _5405;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5449 = vec4(_5520.xyz, _5603.w);
        }
        else
        {
            _5449 = _5405;
        }
        if (STAGES > 1)
        {
            int _5666 = S1_COLOR_ARG1 & 15;
            vec4 _5663;
            if (_5666 == 0)
            {
                _5663 = _5405;
            }
            else
            {
                if (_5666 == 2)
                {
                    _5663 = _3100;
                }
                else
                {
                    if (_5666 == 3)
                    {
                        _5663 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5663 = _5449;
                    }
                }
            }
            int _5683 = S1_COLOR_ARG2 & 15;
            vec4 _5680;
            if (_5683 == 0)
            {
                _5680 = _5405;
            }
            else
            {
                if (_5683 == 2)
                {
                    _5680 = _3100;
                }
                else
                {
                    if (_5683 == 3)
                    {
                        _5680 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5680 = _5449;
                    }
                }
            }
            vec4 _5697;
            if (S1_COLOR_OP == 2)
            {
                _5697 = _5663;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _5697 = _5680;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _5697 = _5663 * _5680;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _5697 = (_5663 * _5680) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _5697 = _5663 + _5680;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _5697 = mix(_5680, _5663, vec4(_3100.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _5697 = mix(_5680, _5663, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _5697 = mix(_5680, _5663, vec4(_5449.w));
                                        }
                                        else
                                        {
                                            _5697 = _5449;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5749 = S1_ALPHA_ARG1 & 15;
            vec4 _5746;
            if (_5749 == 0)
            {
                _5746 = _5405;
            }
            else
            {
                if (_5749 == 2)
                {
                    _5746 = _3100;
                }
                else
                {
                    if (_5749 == 3)
                    {
                        _5746 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5746 = _5449;
                    }
                }
            }
            int _5766 = S1_ALPHA_ARG2 & 15;
            vec4 _5763;
            if (_5766 == 0)
            {
                _5763 = _5405;
            }
            else
            {
                if (_5766 == 2)
                {
                    _5763 = _3100;
                }
                else
                {
                    if (_5766 == 3)
                    {
                        _5763 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5763 = _5449;
                    }
                }
            }
            vec4 _5780;
            if (S1_ALPHA_OP == 2)
            {
                _5780 = _5746;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5780 = _5763;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5780 = _5746 * _5763;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5780 = (_5746 * _5763) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5780 = _5746 + _5763;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5780 = mix(_5763, _5746, vec4(_3100.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5780 = mix(_5763, _5746, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5780 = mix(_5763, _5746, vec4(_5449.w));
                                        }
                                        else
                                        {
                                            _5780 = _5449;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5449 = vec4(_5697.xyz, _5780.w);
        }
        if (STAGES > 2)
        {
            int _5843 = S2_COLOR_ARG1 & 15;
            vec4 _5840;
            if (_5843 == 0)
            {
                _5840 = _5405;
            }
            else
            {
                if (_5843 == 2)
                {
                    _5840 = _3757;
                }
                else
                {
                    if (_5843 == 3)
                    {
                        _5840 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5840 = _5449;
                    }
                }
            }
            int _5860 = S2_COLOR_ARG2 & 15;
            vec4 _5857;
            if (_5860 == 0)
            {
                _5857 = _5405;
            }
            else
            {
                if (_5860 == 2)
                {
                    _5857 = _3757;
                }
                else
                {
                    if (_5860 == 3)
                    {
                        _5857 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5857 = _5449;
                    }
                }
            }
            vec4 _5874;
            if (S2_COLOR_OP == 2)
            {
                _5874 = _5840;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _5874 = _5857;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _5874 = _5840 * _5857;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _5874 = (_5840 * _5857) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _5874 = _5840 + _5857;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _5874 = mix(_5857, _5840, vec4(_3757.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _5874 = mix(_5857, _5840, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _5874 = mix(_5857, _5840, vec4(_5449.w));
                                        }
                                        else
                                        {
                                            _5874 = _5449;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5926 = S2_ALPHA_ARG1 & 15;
            vec4 _5923;
            if (_5926 == 0)
            {
                _5923 = _5405;
            }
            else
            {
                if (_5926 == 2)
                {
                    _5923 = _3757;
                }
                else
                {
                    if (_5926 == 3)
                    {
                        _5923 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5923 = _5449;
                    }
                }
            }
            int _5943 = S2_ALPHA_ARG2 & 15;
            vec4 _5940;
            if (_5943 == 0)
            {
                _5940 = _5405;
            }
            else
            {
                if (_5943 == 2)
                {
                    _5940 = _3757;
                }
                else
                {
                    if (_5943 == 3)
                    {
                        _5940 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5940 = _5449;
                    }
                }
            }
            vec4 _5957;
            if (S2_ALPHA_OP == 2)
            {
                _5957 = _5923;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _5957 = _5940;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _5957 = _5923 * _5940;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _5957 = (_5923 * _5940) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _5957 = _5923 + _5940;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _5957 = mix(_5940, _5923, vec4(_3757.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _5957 = mix(_5940, _5923, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _5957 = mix(_5940, _5923, vec4(_5449.w));
                                        }
                                        else
                                        {
                                            _5957 = _5449;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5449 = vec4(_5874.xyz, _5957.w);
        }
        if (STAGES > 3)
        {
            int _6020 = S3_COLOR_ARG1 & 15;
            vec4 _6017;
            if (_6020 == 0)
            {
                _6017 = _5405;
            }
            else
            {
                if (_6020 == 2)
                {
                    _6017 = _3835;
                }
                else
                {
                    if (_6020 == 3)
                    {
                        _6017 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6017 = _5449;
                    }
                }
            }
            int _6037 = S3_COLOR_ARG2 & 15;
            vec4 _6034;
            if (_6037 == 0)
            {
                _6034 = _5405;
            }
            else
            {
                if (_6037 == 2)
                {
                    _6034 = _3835;
                }
                else
                {
                    if (_6037 == 3)
                    {
                        _6034 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6034 = _5449;
                    }
                }
            }
            vec4 _6051;
            if (S3_COLOR_OP == 2)
            {
                _6051 = _6017;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _6051 = _6034;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _6051 = _6017 * _6034;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _6051 = (_6017 * _6034) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _6051 = _6017 + _6034;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _6051 = mix(_6034, _6017, vec4(_3835.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _6051 = mix(_6034, _6017, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _6051 = mix(_6034, _6017, vec4(_5449.w));
                                        }
                                        else
                                        {
                                            _6051 = _5449;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _6103 = S3_ALPHA_ARG1 & 15;
            vec4 _6100;
            if (_6103 == 0)
            {
                _6100 = _5405;
            }
            else
            {
                if (_6103 == 2)
                {
                    _6100 = _3835;
                }
                else
                {
                    if (_6103 == 3)
                    {
                        _6100 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6100 = _5449;
                    }
                }
            }
            int _6120 = S3_ALPHA_ARG2 & 15;
            vec4 _6117;
            if (_6120 == 0)
            {
                _6117 = _5405;
            }
            else
            {
                if (_6120 == 2)
                {
                    _6117 = _3835;
                }
                else
                {
                    if (_6120 == 3)
                    {
                        _6117 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6117 = _5449;
                    }
                }
            }
            vec4 _6134;
            if (S3_ALPHA_OP == 2)
            {
                _6134 = _6100;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _6134 = _6117;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _6134 = _6100 * _6117;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _6134 = (_6100 * _6117) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _6134 = _6100 + _6117;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _6134 = mix(_6117, _6100, vec4(_3835.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _6134 = mix(_6117, _6100, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _6134 = mix(_6117, _6100, vec4(_5449.w));
                                        }
                                        else
                                        {
                                            _6134 = _5449;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5449 = vec4(_6051.xyz, _6134.w);
        }
        _8704 = _5449;
    }
    if (ALPHA_TEST != 0)
    {
        if (_8702.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _8709 = _8702;
    vec4 _8710 = _8703;
    vec4 _8711 = _8704;
    vec4 _6184;
    do
    {
        float _6333;
        if (vView.w != 0.0)
        {
            _6333 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _6333 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _6358 = clamp(_8709.xyz, vec3(0.0), vec3(1.0));
            vec3 _6206 = _6358 * clamp(_8709.w, 0.0, 1.0);
            vec3 _6364 = abs(_6206);
            vec3 _6366 = _6364 * vec3(0.077399380505084991455078125);
            vec3 _6371 = pow((_6364 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6359;
            if (_6364.x <= 0.040449999272823333740234375)
            {
                _6359 = _6366.x;
            }
            else
            {
                _6359 = _6371.x;
            }
            float _6360;
            if (_6364.y <= 0.040449999272823333740234375)
            {
                _6360 = _6366.y;
            }
            else
            {
                _6360 = _6371.y;
            }
            float _6361;
            if (_6364.z <= 0.040449999272823333740234375)
            {
                _6361 = _6366.z;
            }
            else
            {
                _6361 = _6371.z;
            }
            vec3 _6406 = abs(_6358);
            vec3 _6408 = _6406 * vec3(0.077399380505084991455078125);
            vec3 _6413 = pow((_6406 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6401;
            if (_6406.x <= 0.040449999272823333740234375)
            {
                _6401 = _6408.x;
            }
            else
            {
                _6401 = _6413.x;
            }
            float _6402;
            if (_6406.y <= 0.040449999272823333740234375)
            {
                _6402 = _6408.y;
            }
            else
            {
                _6402 = _6413.y;
            }
            float _6403;
            if (_6406.z <= 0.040449999272823333740234375)
            {
                _6403 = _6408.z;
            }
            else
            {
                _6403 = _6413.z;
            }
            _6184 = vec4(min((vec3(ivec3(sign(_6206))) * vec3(_6359, _6360, _6361)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_6358))) * vec3(_6401, _6402, _6403)) * _6333, 1.0);
            break;
        }
        vec3 _6445 = clamp(_8709.xyz, vec3(0.0), vec3(1.0));
        vec3 _6451 = abs(_6445);
        vec3 _6453 = _6451 * vec3(0.077399380505084991455078125);
        vec3 _6458 = pow((_6451 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _6446;
        if (_6451.x <= 0.040449999272823333740234375)
        {
            _6446 = _6453.x;
        }
        else
        {
            _6446 = _6458.x;
        }
        float _6447;
        if (_6451.y <= 0.040449999272823333740234375)
        {
            _6447 = _6453.y;
        }
        else
        {
            _6447 = _6458.y;
        }
        float _6448;
        if (_6451.z <= 0.040449999272823333740234375)
        {
            _6448 = _6453.z;
        }
        else
        {
            _6448 = _6458.z;
        }
        vec3 _6487 = vec3(ivec3(sign(_6445))) * vec3(_6446, _6447, _6448);
        vec3 _6185;
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _6490 = clamp(_8710.xyz, vec3(0.0), vec3(1.0));
            vec3 _6496 = abs(_6490);
            vec3 _6498 = _6496 * vec3(0.077399380505084991455078125);
            vec3 _6503 = pow((_6496 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6491;
            if (_6496.x <= 0.040449999272823333740234375)
            {
                _6491 = _6498.x;
            }
            else
            {
                _6491 = _6503.x;
            }
            float _6492;
            if (_6496.y <= 0.040449999272823333740234375)
            {
                _6492 = _6498.y;
            }
            else
            {
                _6492 = _6503.y;
            }
            float _6493;
            if (_6496.z <= 0.040449999272823333740234375)
            {
                _6493 = _6498.z;
            }
            else
            {
                _6493 = _6503.z;
            }
            vec3 _6532 = vec3(ivec3(sign(_6490))) * vec3(_6491, _6492, _6493);
            vec3 _6234 = normalize(-vView.xyz);
            float _6238 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _6186 = vec3(0.0);
            vec3 _6187 = vec3(0.0);
            float _6188 = 1.0;
            int _6189 = 0;
            vec3 _6535 = clamp(_8711.xyz, vec3(0.0), vec3(1.0));
            vec3 _6541 = abs(_6535);
            vec3 _6543 = _6541 * vec3(0.077399380505084991455078125);
            vec3 _6548 = pow((_6541 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6536;
            if (_6541.x <= 0.040449999272823333740234375)
            {
                _6536 = _6543.x;
            }
            else
            {
                _6536 = _6548.x;
            }
            float _6537;
            if (_6541.y <= 0.040449999272823333740234375)
            {
                _6537 = _6543.y;
            }
            else
            {
                _6537 = _6548.y;
            }
            float _6538;
            if (_6541.z <= 0.040449999272823333740234375)
            {
                _6538 = _6543.z;
            }
            else
            {
                _6538 = _6548.z;
            }
            vec3 _6577 = vec3(ivec3(sign(_6535))) * vec3(_6536, _6537, _6538);
            float _6190;
            float _6592;
            bool _6596;
            float _6597;
            float _6747;
            bool _6748;
            float _6777;
            bool _6790;
            bool _6792;
            float _6793;
            float _6885;
            bool _6904;
            int _6905;
            float _6906;
            float _6991;
            bool _6992;
            float _7036;
            bool _7037;
            float _7066;
            bool _7107;
            int _7108;
            float _7109;
            float _7194;
            bool _7195;
            float _7239;
            bool _7240;
            float _7269;
            float _7311;
            float _7328;
            bool _7329;
            float _7429;
            float _7451;
            float _7473;
            float _7495;
            float _7517;
            vec4 _7538;
            vec4 _7539;
            vec4 _7540;
            vec4 _7541;
            float _7740;
            float _7814;
            float _7836;
            float _7858;
            float _7875;
            bool _7876;
            float _7976;
            float _7998;
            float _8020;
            float _8042;
            float _8064;
            vec4 _8085;
            vec4 _8086;
            vec4 _8087;
            vec4 _8088;
            float _8287;
            float _8361;
            float _8383;
            float _8405;
            float _8406;
            vec3 _8407;
            vec2 _8623;
            float _8624;
            int _8625;
            float _8626;
            float _8627;
            vec2 _8650;
            float _8651;
            int _8652;
            float _8653;
            float _8654;
            vec4 _8719;
            float _8720;
            float _8721;
            vec4 _8740;
            float _8741;
            float _8742;
            for (;;)
            {
                if (!(_6189 < 10))
                {
                    break;
                }
                if (_6189 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_6189].shadow.x > 0.5)
                {
                    do
                    {
                        int _6605 = int(SceneLights_1.gObjectLights.data[_6189].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_6189].shadow.y <= 0.0)
                        {
                            _6592 = 1.0;
                            break;
                        }
                        float _6595 = 0.0;
                        if (_6605 == 16)
                        {
                            _6789 = false;
                            do
                            {
                                int _6801 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _6595 = 0.0;
                                int _6791 = 0;
                                for (;;)
                                {
                                    bool _6809_ladder_break = false;
                                    do
                                    {
                                        if (!(_6791 < 4))
                                        {
                                            _6809_ladder_break = true;
                                            break;
                                        }
                                        if (_6791 >= _6801)
                                        {
                                            _6809_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _6885 = length(vView.xyz - DeferredShadows_1.gCascadeCenter.data[_6791].xyz);
                                        }
                                        else
                                        {
                                            _6885 = vView.z;
                                        }
                                        if (_6885 > DeferredShadows_1.gCascadeSplit[_6791])
                                        {
                                            _6792 = true;
                                        }
                                        else
                                        {
                                            int _6913 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _6992 = true;
                                                }
                                                else
                                                {
                                                    _6992 = DeferredShadows_1.gCascadeTexel[_6791] <= 0.0;
                                                }
                                                if (_6992)
                                                {
                                                    _6991 = 1.0;
                                                    break;
                                                }
                                                _6991 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_6791]);
                                                break;
                                            } while(false);
                                            if (_6913 >= 3)
                                            {
                                                _6904 = _6913 <= 5;
                                            }
                                            else
                                            {
                                                _6904 = false;
                                            }
                                            if (_6904)
                                            {
                                                _6905 = clamp(int(floor((((float(3 + (2 * (_6913 - 3))) * _6991) - 1.0) * 0.5) + 0.5)), 1, _6913 + (-2)) + 2;
                                                _6906 = 1.0;
                                            }
                                            else
                                            {
                                                _6905 = _6913;
                                                _6906 = _6991;
                                            }
                                            do
                                            {
                                                if (_6905 == 1)
                                                {
                                                    _7036 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_6905 == 2)
                                                {
                                                    _7037 = true;
                                                }
                                                else
                                                {
                                                    _7037 = _6905 == 6;
                                                }
                                                if (_7037)
                                                {
                                                    _7036 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_6905 >= 3)
                                                {
                                                    _7037 = _6905 <= 5;
                                                }
                                                else
                                                {
                                                    _7037 = false;
                                                }
                                                if (_7037)
                                                {
                                                    _7036 = float(_6905 - 3) + 1.5;
                                                    break;
                                                }
                                                _7036 = 0.0;
                                                break;
                                            } while(false);
                                            float _6929 = _6906;
                                            float _6930 = _7036 * _6929;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _7066 = max(1.0, _6930);
                                            }
                                            else
                                            {
                                                _7066 = 1.0;
                                            }
                                            vec3 _6938 = vView.xyz + (_3010 * ((SceneLights_1.gObjectLights.data[_6189].shadow.z * _7066) * DeferredShadows_1.gCascadeTexel[_6791]));
                                            int _7080 = _6791 * 4;
                                            vec3 _7106 = (((DeferredShadows_1.gCascadeMatrix.data[_7080].xyz * _6938.x) + (DeferredShadows_1.gCascadeMatrix.data[_7080 + 1].xyz * _6938.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7080 + 2].xyz * _6938.z)) + DeferredShadows_1.gCascadeMatrix.data[_7080 + 3].xyz;
                                            float _6944 = (_6930 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _6945 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _6947 = 1.0 - _6945;
                                            float _6950 = _7106.z;
                                            _8719 = vec4(_6945, _6945, _6947, _6947);
                                            _8720 = float(_6791);
                                            _8721 = _6950;
                                            _8623 = _7106.xy;
                                            _8624 = DeferredShadows_1.gCascadeParams.z * _6906;
                                            _8625 = _6905;
                                            _8626 = DeferredShadows_1.gCascadePcf.y;
                                            if (_6950 >= 1.0)
                                            {
                                                _6906 = 1.0;
                                            }
                                            else
                                            {
                                                _6906 = -1.0;
                                            }
                                            _8627 = _6906;
                                            float _6968 = _7106.x;
                                            if (_6968 < _6944)
                                            {
                                                _6904 = true;
                                            }
                                            else
                                            {
                                                _6904 = _7106.y < _6944;
                                            }
                                            if (_6904)
                                            {
                                                _6904 = true;
                                            }
                                            else
                                            {
                                                _6904 = _6968 > (1.0 - _6944);
                                            }
                                            if (_6904)
                                            {
                                                _6904 = true;
                                            }
                                            else
                                            {
                                                _6904 = _7106.y > (1.0 - _6944);
                                            }
                                            _6792 = !(!_6904);
                                        }
                                        if (_6792)
                                        {
                                            break;
                                        }
                                        _8740 = _8719;
                                        _8741 = _8720;
                                        _8742 = _8721;
                                        _8650 = _8623;
                                        _8651 = _8624;
                                        _8652 = _8625;
                                        _8653 = _8626;
                                        _8654 = _8627;
                                        if (_6791 > 0)
                                        {
                                            _6793 = DeferredShadows_1.gCascadeSplit[_6791 - 1];
                                        }
                                        else
                                        {
                                            _6793 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _6850 = (DeferredShadows_1.gCascadeSplit[_6791] - _6793) * DeferredShadows_1.gCascadeParams.y;
                                        if (_6850 > 0.0)
                                        {
                                            _6793 = clamp((_6885 - (DeferredShadows_1.gCascadeSplit[_6791] - _6850)) / _6850, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _6793 = 0.0;
                                        }
                                        _6595 = _6793;
                                        if (_6793 > 0.0)
                                        {
                                            if ((_6791 + 1) >= _6801)
                                            {
                                                _8654 = 1.0;
                                            }
                                            else
                                            {
                                                int _6867 = _6791 + 1;
                                                int _7116 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _7195 = true;
                                                    }
                                                    else
                                                    {
                                                        _7195 = DeferredShadows_1.gCascadeTexel[_6867] <= 0.0;
                                                    }
                                                    if (_7195)
                                                    {
                                                        _7194 = 1.0;
                                                        break;
                                                    }
                                                    _7194 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_6867]);
                                                    break;
                                                } while(false);
                                                if (_7116 >= 3)
                                                {
                                                    _7107 = _7116 <= 5;
                                                }
                                                else
                                                {
                                                    _7107 = false;
                                                }
                                                if (_7107)
                                                {
                                                    _7108 = clamp(int(floor((((float(3 + (2 * (_7116 - 3))) * _7194) - 1.0) * 0.5) + 0.5)), 1, _7116 + (-2)) + 2;
                                                    _7109 = 1.0;
                                                }
                                                else
                                                {
                                                    _7108 = _7116;
                                                    _7109 = _7194;
                                                }
                                                do
                                                {
                                                    if (_7108 == 1)
                                                    {
                                                        _7239 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_7108 == 2)
                                                    {
                                                        _7240 = true;
                                                    }
                                                    else
                                                    {
                                                        _7240 = _7108 == 6;
                                                    }
                                                    if (_7240)
                                                    {
                                                        _7239 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_7108 >= 3)
                                                    {
                                                        _7240 = _7108 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _7240 = false;
                                                    }
                                                    if (_7240)
                                                    {
                                                        _7239 = float(_7108 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _7239 = 0.0;
                                                    break;
                                                } while(false);
                                                float _7132 = _7109;
                                                float _7133 = _7239 * _7132;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _7269 = max(1.0, _7133);
                                                }
                                                else
                                                {
                                                    _7269 = 1.0;
                                                }
                                                vec3 _7141 = vView.xyz + (_3010 * ((SceneLights_1.gObjectLights.data[_6189].shadow.z * _7269) * DeferredShadows_1.gCascadeTexel[_6867]));
                                                int _7283 = _6867 * 4;
                                                vec3 _7309 = (((DeferredShadows_1.gCascadeMatrix.data[_7283].xyz * _7141.x) + (DeferredShadows_1.gCascadeMatrix.data[_7283 + 1].xyz * _7141.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7283 + 2].xyz * _7141.z)) + DeferredShadows_1.gCascadeMatrix.data[_7283 + 3].xyz;
                                                float _7147 = (_7133 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _7148 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _7150 = 1.0 - _7148;
                                                float _7153 = _7309.z;
                                                _8740 = vec4(_7148, _7148, _7150, _7150);
                                                _8741 = float(_6867);
                                                _8742 = _7153;
                                                _8650 = _7309.xy;
                                                _8651 = DeferredShadows_1.gCascadeParams.z * _7109;
                                                _8652 = _7108;
                                                _8653 = DeferredShadows_1.gCascadePcf.y;
                                                if (_7153 >= 1.0)
                                                {
                                                    _7109 = 1.0;
                                                }
                                                else
                                                {
                                                    _7109 = -1.0;
                                                }
                                                _8654 = _7109;
                                                float _7171 = _7309.x;
                                                if (_7171 < _7147)
                                                {
                                                    _7107 = true;
                                                }
                                                else
                                                {
                                                    _7107 = _7309.y < _7147;
                                                }
                                                if (_7107)
                                                {
                                                    _7107 = true;
                                                }
                                                else
                                                {
                                                    _7107 = _7171 > (1.0 - _7147);
                                                }
                                                if (_7107)
                                                {
                                                    _7107 = true;
                                                }
                                                else
                                                {
                                                    _7107 = _7309.y > (1.0 - _7147);
                                                }
                                                if (!(!_7107))
                                                {
                                                    _6595 = 0.0;
                                                }
                                            }
                                        }
                                        _6789 = true;
                                        _6790 = true;
                                        _6809_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_6809_ladder_break)
                                    {
                                        break;
                                    }
                                    _6791++;
                                    continue;
                                }
                                if (_6789)
                                {
                                    break;
                                }
                                _6789 = true;
                                _6790 = false;
                                break;
                            } while(false);
                            if (!_6790)
                            {
                                _6592 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_6605 < 0)
                            {
                                _6596 = true;
                            }
                            else
                            {
                                _6596 = _6605 >= 16;
                            }
                            if (_6596)
                            {
                                _6592 = 1.0;
                                break;
                            }
                            int _6624 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_6624 == 1)
                                {
                                    _6747 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_6624 == 2)
                                {
                                    _6748 = true;
                                }
                                else
                                {
                                    _6748 = _6624 == 6;
                                }
                                if (_6748)
                                {
                                    _6747 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_6624 >= 3)
                                {
                                    _6748 = _6624 <= 5;
                                }
                                else
                                {
                                    _6748 = false;
                                }
                                if (_6748)
                                {
                                    _6747 = float(_6624 - 3) + 1.5;
                                    break;
                                }
                                _6747 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _6777 = max(1.0, _6747);
                            }
                            else
                            {
                                _6777 = 1.0;
                            }
                            vec3 _6637 = vView.xyz + (_3010 * ((SceneLights_1.gObjectLights.data[_6189].shadow.z * _6777) * length(SceneLights_1.gObjectLights.data[_6189].position.xyz - vView.xyz)));
                            int _6638 = _6605 * 4;
                            vec4 _6660 = (((DeferredShadows_1.gShadowMatrix.data[_6638] * _6637.x) + (DeferredShadows_1.gShadowMatrix.data[_6638 + 1] * _6637.y)) + (DeferredShadows_1.gShadowMatrix.data[_6638 + 2] * _6637.z)) + DeferredShadows_1.gShadowMatrix.data[_6638 + 3];
                            float _6661 = _6660.w;
                            if (_6661 <= 0.0)
                            {
                                _6592 = 1.0;
                                break;
                            }
                            vec3 _6667 = _6660.xyz / vec3(_6661);
                            float _6672 = _6667.z;
                            if (_6672 >= 1.0)
                            {
                                _6596 = true;
                            }
                            else
                            {
                                _6596 = _6667.x < DeferredShadows_1.gShadowRect.data[_6605].x;
                            }
                            if (_6596)
                            {
                                _6596 = true;
                            }
                            else
                            {
                                _6596 = _6667.y < DeferredShadows_1.gShadowRect.data[_6605].y;
                            }
                            if (_6596)
                            {
                                _6596 = true;
                            }
                            else
                            {
                                _6596 = _6667.x > DeferredShadows_1.gShadowRect.data[_6605].z;
                            }
                            if (_6596)
                            {
                                _6596 = true;
                            }
                            else
                            {
                                _6596 = _6667.y > DeferredShadows_1.gShadowRect.data[_6605].w;
                            }
                            if (_6596)
                            {
                                _6592 = 1.0;
                                break;
                            }
                            float _6706 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _6714 = vec4(DeferredShadows_1.gShadowRect.data[_6605].xy + vec2(_6706), DeferredShadows_1.gShadowRect.data[_6605].zw - vec2(_6706));
                            _8719 = _6714;
                            _8720 = -1.0;
                            _8721 = _6672;
                            vec2 _6717 = _6667.xy;
                            _8623 = _6717;
                            _8624 = DeferredShadows_1.gShadowParams.x;
                            _8625 = _6624;
                            _8626 = DeferredShadows_1.gShadowParams.z;
                            _8627 = -1.0;
                            _8740 = _6714;
                            _8741 = -1.0;
                            _8742 = _6672;
                            _8650 = _6717;
                            _8651 = DeferredShadows_1.gShadowParams.x;
                            _8652 = _6624;
                            _8653 = DeferredShadows_1.gShadowParams.z;
                            _8654 = -1.0;
                        }
                        do
                        {
                            if (_8627 >= 0.0)
                            {
                                _7311 = _8627;
                                break;
                            }
                            do
                            {
                                if (_8625 == 1)
                                {
                                    float _7338 = _8626 * _8624;
                                    float _7339 = _7338 * 0.5;
                                    float _7340 = _7338 * (-0.5);
                                    do
                                    {
                                        vec2 _7436 = clamp(_8623 + vec2(_7340), _8719.xy, _8719.zw);
                                        if (_8720 < 0.0)
                                        {
                                            _7429 = texture(tex8, vec3(_7436, _8721));
                                            break;
                                        }
                                        _7429 = texture(tex9, vec4(vec3(_7436, _8720), _8721));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7458 = clamp(_8623 + vec2(_7339, _7340), _8719.xy, _8719.zw);
                                        if (_8720 < 0.0)
                                        {
                                            _7451 = texture(tex8, vec3(_7458, _8721));
                                            break;
                                        }
                                        _7451 = texture(tex9, vec4(vec3(_7458, _8720), _8721));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7480 = clamp(_8623 + vec2(_7340, _7339), _8719.xy, _8719.zw);
                                        if (_8720 < 0.0)
                                        {
                                            _7473 = texture(tex8, vec3(_7480, _8721));
                                            break;
                                        }
                                        _7473 = texture(tex9, vec4(vec3(_7480, _8720), _8721));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7502 = clamp(_8623 + vec2(_7339), _8719.xy, _8719.zw);
                                        if (_8720 < 0.0)
                                        {
                                            _7495 = texture(tex8, vec3(_7502, _8721));
                                            break;
                                        }
                                        _7495 = texture(tex9, vec4(vec3(_7502, _8720), _8721));
                                        break;
                                    } while(false);
                                    _7328 = (((_7429 + _7451) + _7473) + _7495) * 0.25;
                                    break;
                                }
                                if (_8625 == 2)
                                {
                                    int _7330 = -1;
                                    float _7331 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7330 <= 1))
                                        {
                                            break;
                                        }
                                        int _7332 = -1;
                                        for (;;)
                                        {
                                            if (!(_7332 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _7524 = clamp(_8623 + (vec2(float(_7332), float(_7330)) * (_8626 * _8624)), _8719.xy, _8719.zw);
                                                if (_8720 < 0.0)
                                                {
                                                    _7517 = texture(tex8, vec3(_7524, _8721));
                                                    break;
                                                }
                                                _7517 = texture(tex9, vec4(vec3(_7524, _8720), _8721));
                                                break;
                                            } while(false);
                                            _7332++;
                                            _7331 += _7517;
                                            continue;
                                        }
                                        _7330++;
                                        continue;
                                    }
                                    _7328 = _7331 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_8625 >= 3)
                                {
                                    _7329 = _8625 <= 5;
                                }
                                else
                                {
                                    _7329 = false;
                                }
                                if (_7329)
                                {
                                    int _7411 = 3 + (2 * (_8625 - 3));
                                    vec2 _7550 = (_8623 / vec2(_8624)) + vec2(0.5);
                                    vec2 _7551 = floor(_7550);
                                    vec2 _7552 = _7550 - _7551;
                                    vec2 _7555 = (_7551 - vec2(0.5)) * _8624;
                                    float _7556 = _7552.x;
                                    if (_7411 == 3)
                                    {
                                        float _7671 = 2.0 * _7556;
                                        float _7672 = 3.0 - _7671;
                                        float _7673 = 1.0 + _7671;
                                        _7538 = vec4(_7672, _7673, 0.0, 0.0);
                                        _7539 = vec4(((2.0 - _7556) / _7672) - 1.0, (_7556 / _7673) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7411 == 5)
                                        {
                                            float _7656 = 3.0 * _7556;
                                            float _7657 = 4.0 - _7656;
                                            float _7658 = 1.0 + _7656;
                                            _7538 = vec4(_7657, 7.0, _7658, 0.0);
                                            _7539 = vec4(((3.0 - (2.0 * _7556)) / _7657) - 2.0, (3.0 + _7556) * 0.14285714924335479736328125, (_7556 / _7658) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _7630 = 5.0 * _7556;
                                            float _7631 = _7630 - 6.0;
                                            float _7632 = 11.0 * _7556;
                                            float _7633 = _7632 - 28.0;
                                            float _7635 = (-17.0) - _7632;
                                            float _7637 = (-1.0) - _7630;
                                            _7538 = vec4(_7631, _7633, _7635, _7637);
                                            float _7639 = 4.0 * _7556;
                                            _7539 = vec4(((_7639 - 5.0) / _7631) - 3.0, ((_7639 - 16.0) / _7633) - 1.0, (((-5.0) - (7.0 * _7556)) / _7635) + 1.0, ((-_7556) / _7637) + 3.0);
                                        }
                                    }
                                    float _7558 = _7552.y;
                                    if (_7411 == 3)
                                    {
                                        float _7728 = 2.0 * _7558;
                                        float _7729 = 3.0 - _7728;
                                        float _7730 = 1.0 + _7728;
                                        _7540 = vec4(_7729, _7730, 0.0, 0.0);
                                        _7541 = vec4(((2.0 - _7558) / _7729) - 1.0, (_7558 / _7730) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7411 == 5)
                                        {
                                            float _7713 = 3.0 * _7558;
                                            float _7714 = 4.0 - _7713;
                                            float _7715 = 1.0 + _7713;
                                            _7540 = vec4(_7714, 7.0, _7715, 0.0);
                                            _7541 = vec4(((3.0 - (2.0 * _7558)) / _7714) - 2.0, (3.0 + _7558) * 0.14285714924335479736328125, (_7558 / _7715) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _7687 = 5.0 * _7558;
                                            float _7688 = _7687 - 6.0;
                                            float _7689 = 11.0 * _7558;
                                            float _7690 = _7689 - 28.0;
                                            float _7692 = (-17.0) - _7689;
                                            float _7694 = (-1.0) - _7687;
                                            _7540 = vec4(_7688, _7690, _7692, _7694);
                                            float _7696 = 4.0 * _7558;
                                            _7541 = vec4(((_7696 - 5.0) / _7688) - 3.0, ((_7696 - 16.0) / _7690) - 1.0, (((-5.0) - (7.0 * _7558)) / _7692) + 1.0, ((-_7558) / _7694) + 3.0);
                                        }
                                    }
                                    int _7561 = (_7411 / 2) + 1;
                                    int _7542 = 0;
                                    float _7543 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7542 < 4))
                                        {
                                            break;
                                        }
                                        if (_7542 >= _7561)
                                        {
                                            break;
                                        }
                                        int _7544 = 0;
                                        for (;;)
                                        {
                                            if (!(_7544 < 4))
                                            {
                                                break;
                                            }
                                            if (_7544 >= _7561)
                                            {
                                                break;
                                            }
                                            int _7586 = _7544;
                                            do
                                            {
                                                vec2 _7747 = clamp(_7555 + (vec2(_7539[_7586], _7541[_7542]) * _8624), _8719.xy, _8719.zw);
                                                if (_8720 < 0.0)
                                                {
                                                    _7740 = texture(tex8, vec3(_7747, _8721));
                                                    break;
                                                }
                                                _7740 = texture(tex9, vec4(vec3(_7747, _8720), _8721));
                                                break;
                                            } while(false);
                                            _7544++;
                                            _7543 += ((_7538[_7586] * _7540[_7542]) * _7740);
                                            continue;
                                        }
                                        _7542++;
                                        continue;
                                    }
                                    _7328 = _7543 / (dot(_7538, vec4(1.0)) * dot(_7540, vec4(1.0)));
                                    break;
                                }
                                if (_8625 == 6)
                                {
                                    int _7421 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _7422 = _8626 * _8624;
                                    float _7766 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _7761 = 0;
                                    float _7762 = 0.0;
                                    float _7767 = float(_7421);
                                    for (;;)
                                    {
                                        if (!(_7761 < 32))
                                        {
                                            break;
                                        }
                                        if (_7761 >= _7421)
                                        {
                                            break;
                                        }
                                        float _7788 = (float(_7761) * 2.3999631404876708984375) + _7766;
                                        do
                                        {
                                            vec2 _7821 = clamp(_8623 + (vec2(cos(_7788), sin(_7788)) * (sqrt((float(_7761) + 0.5) / _7767) * _7422)), _8719.xy, _8719.zw);
                                            if (_8720 < 0.0)
                                            {
                                                _7814 = texture(tex8, vec3(_7821, _8721));
                                                break;
                                            }
                                            _7814 = texture(tex9, vec4(vec3(_7821, _8720), _8721));
                                            break;
                                        } while(false);
                                        _7761++;
                                        _7762 += _7814;
                                        continue;
                                    }
                                    _7328 = _7762 / _7767;
                                    break;
                                }
                                do
                                {
                                    vec2 _7843 = clamp(_8623, _8719.xy, _8719.zw);
                                    if (_8720 < 0.0)
                                    {
                                        _7836 = texture(tex8, vec3(_7843, _8721));
                                        break;
                                    }
                                    _7836 = texture(tex9, vec4(vec3(_7843, _8720), _8721));
                                    break;
                                } while(false);
                                _7328 = _7836;
                                break;
                            } while(false);
                            _7311 = _7328;
                            break;
                        } while(false);
                        if (_6595 > 0.0)
                        {
                            do
                            {
                                if (_8654 >= 0.0)
                                {
                                    _7858 = _8654;
                                    break;
                                }
                                do
                                {
                                    if (_8652 == 1)
                                    {
                                        float _7885 = _8653 * _8651;
                                        float _7886 = _7885 * 0.5;
                                        float _7887 = _7885 * (-0.5);
                                        do
                                        {
                                            vec2 _7983 = clamp(_8650 + vec2(_7887), _8740.xy, _8740.zw);
                                            if (_8741 < 0.0)
                                            {
                                                _7976 = texture(tex8, vec3(_7983, _8742));
                                                break;
                                            }
                                            _7976 = texture(tex9, vec4(vec3(_7983, _8741), _8742));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8005 = clamp(_8650 + vec2(_7886, _7887), _8740.xy, _8740.zw);
                                            if (_8741 < 0.0)
                                            {
                                                _7998 = texture(tex8, vec3(_8005, _8742));
                                                break;
                                            }
                                            _7998 = texture(tex9, vec4(vec3(_8005, _8741), _8742));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8027 = clamp(_8650 + vec2(_7887, _7886), _8740.xy, _8740.zw);
                                            if (_8741 < 0.0)
                                            {
                                                _8020 = texture(tex8, vec3(_8027, _8742));
                                                break;
                                            }
                                            _8020 = texture(tex9, vec4(vec3(_8027, _8741), _8742));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8049 = clamp(_8650 + vec2(_7886), _8740.xy, _8740.zw);
                                            if (_8741 < 0.0)
                                            {
                                                _8042 = texture(tex8, vec3(_8049, _8742));
                                                break;
                                            }
                                            _8042 = texture(tex9, vec4(vec3(_8049, _8741), _8742));
                                            break;
                                        } while(false);
                                        _7875 = (((_7976 + _7998) + _8020) + _8042) * 0.25;
                                        break;
                                    }
                                    if (_8652 == 2)
                                    {
                                        int _7877 = -1;
                                        float _7878 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_7877 <= 1))
                                            {
                                                break;
                                            }
                                            int _7879 = -1;
                                            for (;;)
                                            {
                                                if (!(_7879 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _8071 = clamp(_8650 + (vec2(float(_7879), float(_7877)) * (_8653 * _8651)), _8740.xy, _8740.zw);
                                                    if (_8741 < 0.0)
                                                    {
                                                        _8064 = texture(tex8, vec3(_8071, _8742));
                                                        break;
                                                    }
                                                    _8064 = texture(tex9, vec4(vec3(_8071, _8741), _8742));
                                                    break;
                                                } while(false);
                                                _7879++;
                                                _7878 += _8064;
                                                continue;
                                            }
                                            _7877++;
                                            continue;
                                        }
                                        _7875 = _7878 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_8652 >= 3)
                                    {
                                        _7876 = _8652 <= 5;
                                    }
                                    else
                                    {
                                        _7876 = false;
                                    }
                                    if (_7876)
                                    {
                                        int _7958 = 3 + (2 * (_8652 - 3));
                                        vec2 _8097 = (_8650 / vec2(_8651)) + vec2(0.5);
                                        vec2 _8098 = floor(_8097);
                                        vec2 _8099 = _8097 - _8098;
                                        vec2 _8102 = (_8098 - vec2(0.5)) * _8651;
                                        float _8103 = _8099.x;
                                        if (_7958 == 3)
                                        {
                                            float _8218 = 2.0 * _8103;
                                            float _8219 = 3.0 - _8218;
                                            float _8220 = 1.0 + _8218;
                                            _8085 = vec4(_8219, _8220, 0.0, 0.0);
                                            _8086 = vec4(((2.0 - _8103) / _8219) - 1.0, (_8103 / _8220) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_7958 == 5)
                                            {
                                                float _8203 = 3.0 * _8103;
                                                float _8204 = 4.0 - _8203;
                                                float _8205 = 1.0 + _8203;
                                                _8085 = vec4(_8204, 7.0, _8205, 0.0);
                                                _8086 = vec4(((3.0 - (2.0 * _8103)) / _8204) - 2.0, (3.0 + _8103) * 0.14285714924335479736328125, (_8103 / _8205) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _8177 = 5.0 * _8103;
                                                float _8178 = _8177 - 6.0;
                                                float _8179 = 11.0 * _8103;
                                                float _8180 = _8179 - 28.0;
                                                float _8182 = (-17.0) - _8179;
                                                float _8184 = (-1.0) - _8177;
                                                _8085 = vec4(_8178, _8180, _8182, _8184);
                                                float _8186 = 4.0 * _8103;
                                                _8086 = vec4(((_8186 - 5.0) / _8178) - 3.0, ((_8186 - 16.0) / _8180) - 1.0, (((-5.0) - (7.0 * _8103)) / _8182) + 1.0, ((-_8103) / _8184) + 3.0);
                                            }
                                        }
                                        float _8105 = _8099.y;
                                        if (_7958 == 3)
                                        {
                                            float _8275 = 2.0 * _8105;
                                            float _8276 = 3.0 - _8275;
                                            float _8277 = 1.0 + _8275;
                                            _8087 = vec4(_8276, _8277, 0.0, 0.0);
                                            _8088 = vec4(((2.0 - _8105) / _8276) - 1.0, (_8105 / _8277) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_7958 == 5)
                                            {
                                                float _8260 = 3.0 * _8105;
                                                float _8261 = 4.0 - _8260;
                                                float _8262 = 1.0 + _8260;
                                                _8087 = vec4(_8261, 7.0, _8262, 0.0);
                                                _8088 = vec4(((3.0 - (2.0 * _8105)) / _8261) - 2.0, (3.0 + _8105) * 0.14285714924335479736328125, (_8105 / _8262) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _8234 = 5.0 * _8105;
                                                float _8235 = _8234 - 6.0;
                                                float _8236 = 11.0 * _8105;
                                                float _8237 = _8236 - 28.0;
                                                float _8239 = (-17.0) - _8236;
                                                float _8241 = (-1.0) - _8234;
                                                _8087 = vec4(_8235, _8237, _8239, _8241);
                                                float _8243 = 4.0 * _8105;
                                                _8088 = vec4(((_8243 - 5.0) / _8235) - 3.0, ((_8243 - 16.0) / _8237) - 1.0, (((-5.0) - (7.0 * _8105)) / _8239) + 1.0, ((-_8105) / _8241) + 3.0);
                                            }
                                        }
                                        int _8108 = (_7958 / 2) + 1;
                                        int _8089 = 0;
                                        float _8090 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8089 < 4))
                                            {
                                                break;
                                            }
                                            if (_8089 >= _8108)
                                            {
                                                break;
                                            }
                                            int _8091 = 0;
                                            for (;;)
                                            {
                                                if (!(_8091 < 4))
                                                {
                                                    break;
                                                }
                                                if (_8091 >= _8108)
                                                {
                                                    break;
                                                }
                                                int _8133 = _8091;
                                                do
                                                {
                                                    vec2 _8294 = clamp(_8102 + (vec2(_8086[_8133], _8088[_8089]) * _8651), _8740.xy, _8740.zw);
                                                    if (_8741 < 0.0)
                                                    {
                                                        _8287 = texture(tex8, vec3(_8294, _8742));
                                                        break;
                                                    }
                                                    _8287 = texture(tex9, vec4(vec3(_8294, _8741), _8742));
                                                    break;
                                                } while(false);
                                                _8091++;
                                                _8090 += ((_8085[_8133] * _8087[_8089]) * _8287);
                                                continue;
                                            }
                                            _8089++;
                                            continue;
                                        }
                                        _7875 = _8090 / (dot(_8085, vec4(1.0)) * dot(_8087, vec4(1.0)));
                                        break;
                                    }
                                    if (_8652 == 6)
                                    {
                                        int _7968 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _7969 = _8653 * _8651;
                                        float _8313 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _8308 = 0;
                                        float _8309 = 0.0;
                                        float _8314 = float(_7968);
                                        for (;;)
                                        {
                                            if (!(_8308 < 32))
                                            {
                                                break;
                                            }
                                            if (_8308 >= _7968)
                                            {
                                                break;
                                            }
                                            float _8335 = (float(_8308) * 2.3999631404876708984375) + _8313;
                                            do
                                            {
                                                vec2 _8368 = clamp(_8650 + (vec2(cos(_8335), sin(_8335)) * (sqrt((float(_8308) + 0.5) / _8314) * _7969)), _8740.xy, _8740.zw);
                                                if (_8741 < 0.0)
                                                {
                                                    _8361 = texture(tex8, vec3(_8368, _8742));
                                                    break;
                                                }
                                                _8361 = texture(tex9, vec4(vec3(_8368, _8741), _8742));
                                                break;
                                            } while(false);
                                            _8308++;
                                            _8309 += _8361;
                                            continue;
                                        }
                                        _7875 = _8309 / _8314;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _8390 = clamp(_8650, _8740.xy, _8740.zw);
                                        if (_8741 < 0.0)
                                        {
                                            _8383 = texture(tex8, vec3(_8390, _8742));
                                            break;
                                        }
                                        _8383 = texture(tex9, vec4(vec3(_8390, _8741), _8742));
                                        break;
                                    } while(false);
                                    _7875 = _8383;
                                    break;
                                } while(false);
                                _7858 = _7875;
                                break;
                            } while(false);
                            _6597 = mix(_7311, _7858, _6595);
                        }
                        else
                        {
                            _6597 = _7311;
                        }
                        _6592 = mix(1.0, _6597, SceneLights_1.gObjectLights.data[_6189].shadow.y);
                        break;
                    } while(false);
                    _6190 = _6592;
                }
                else
                {
                    _6190 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_6189].shadow.x + 0.5) - 1) == 16)
                {
                    _6188 = _6190;
                }
                do
                {
                    int _8412 = int(SceneLights_1.gObjectLights.data[_6189].color.w);
                    if (_8412 == 3)
                    {
                        _8407 = -SceneLights_1.gObjectLights.data[_6189].direction.xyz;
                        _8405 = 0.0;
                        _8406 = 1.0;
                    }
                    else
                    {
                        vec3 _8417 = SceneLights_1.gObjectLights.data[_6189].position.xyz - vView.xyz;
                        float _8419 = max(length(_8417), 9.9999999747524270787835121154785e-07);
                        if (_8419 >= SceneLights_1.gObjectLights.data[_6189].position.w)
                        {
                            break;
                        }
                        vec3 _8425 = _8417 / vec3(_8419);
                        float _8426 = _8419 / SceneLights_1.gObjectLights.data[_6189].position.w;
                        float _8431 = clamp(1.0 - (((_8426 * _8426) * _8426) * _8426), 0.0, 1.0);
                        float _8443 = (_8431 * _8431) / max((SceneLights_1.gObjectLights.data[_6189].attenuation.x + (SceneLights_1.gObjectLights.data[_6189].attenuation.y * _8419)) + ((SceneLights_1.gObjectLights.data[_6189].attenuation.z * _8419) * _8419), 9.9999999747524270787835121154785e-07);
                        if (_8412 == 2)
                        {
                            float _8485 = dot(-_8425, SceneLights_1.gObjectLights.data[_6189].direction.xyz);
                            if (_8485 <= SceneLights_1.gObjectLights.data[_6189].spot.y)
                            {
                                break;
                            }
                            if (_8485 < SceneLights_1.gObjectLights.data[_6189].spot.x)
                            {
                                _8406 = _8443 * pow(max((_8485 - SceneLights_1.gObjectLights.data[_6189].spot.y) / max(SceneLights_1.gObjectLights.data[_6189].spot.x - SceneLights_1.gObjectLights.data[_6189].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_6189].direction.w);
                            }
                            else
                            {
                                _8406 = _8443;
                            }
                            _8405 = 0.0;
                        }
                        else
                        {
                            if (_8412 == 4)
                            {
                                vec3 _8450 = -_8417;
                                float _8453 = dot(_8450, SceneLights_1.gObjectLights.data[_6189].direction.xyz);
                                if (_8453 <= SceneLights_1.gObjectLights.data[_6189].attenuation.w)
                                {
                                    break;
                                }
                                float _8465 = sqrt(SceneLights_1.gObjectLights.data[_6189].attenuation.w * 0.5);
                                if (_8465 > 0.0)
                                {
                                    _8405 = smoothstep(SceneLights_1.gObjectLights.data[_6189].attenuation.w, SceneLights_1.gObjectLights.data[_6189].attenuation.w + _8465, _8453);
                                }
                                else
                                {
                                    _8405 = 1.0;
                                }
                                float _8473 = dot(_8450, cross(SceneLights_1.gObjectLights.data[_6189].direction.xyz, SceneLights_1.gObjectLights.data[_6189].up.xyz) * SceneLights_1.gObjectLights.data[_6189].up.w) / _8453;
                                float _8475 = dot(_8450, SceneLights_1.gObjectLights.data[_6189].up.xyz) / _8453;
                                float _8556 = SceneLights_1.gObjectLights.data[_6189].beam.y + (SceneLights_1.gObjectLights.data[_6189].beam.w * clamp(_8473 / SceneLights_1.gObjectLights.data[_6189].shape.z, 0.0, 1.0));
                                float _8573 = SceneLights_1.gObjectLights.data[_6189].spot.y / max(abs(_8475 - SceneLights_1.gObjectLights.data[_6189].spot.x), SceneLights_1.gObjectLights.data[_6189].spot.y);
                                float _8477 = _8405;
                                _8405 = max(0.0, SceneLights_1.gObjectLights.data[_6189].direction.w);
                                _8406 = _8443 * (((((1.0 - smoothstep(SceneLights_1.gObjectLights.data[_6189].shape.x, SceneLights_1.gObjectLights.data[_6189].beam.x, abs(_8473))) * (1.0 - smoothstep(_8556 - SceneLights_1.gObjectLights.data[_6189].spot.w, _8556 + SceneLights_1.gObjectLights.data[_6189].spot.w, _8475))) * (1.0 - smoothstep(SceneLights_1.gObjectLights.data[_6189].shape.y, SceneLights_1.gObjectLights.data[_6189].beam.z, -_8475))) * mix(SceneLights_1.gObjectLights.data[_6189].shape.w, 1.0, _8573 * _8573)) * _8477);
                            }
                            else
                            {
                                _8405 = 0.0;
                                _8406 = _8443;
                            }
                        }
                        _8407 = _8425;
                    }
                    float _8511 = _8406 * _6190;
                    float _8513 = dot(_3010, _8407);
                    float _8518 = (_8513 + _8405) / (1.0 + _8405);
                    if (_8518 <= 0.0)
                    {
                        break;
                    }
                    _6186 += ((SceneLights_1.gObjectLights.data[_6189].color.xyz * _8518) * _8511);
                    if (_8513 <= 0.0)
                    {
                        break;
                    }
                    _6187 += ((SceneLights_1.gObjectLights.data[_6189].color.xyz * pow(max(dot(_3010, normalize(_8407 + _6234)), 0.0), _6238)) * _8511);
                    break;
                } while(false);
                _6189++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _6190 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _6190 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _6185 = max(_6577 - (_6532 * ((1.0 - _6188) * SceneLights_1.gLateParams.y)), vec3(0.0));
            }
            else
            {
                _6185 = _6577;
            }
            _6185 = (_6185 + (max(_6487 - _6532, vec3(0.0)) * min(_6186, vec3(1.0)))) + min(_6187 * _6190, vec3(1.0));
        }
        else
        {
            _6185 = _6487;
        }
        vec3 _8585 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _8587 = _8585 * vec3(0.077399380505084991455078125);
        vec3 _8592 = pow((_8585 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _8580;
        if (_8585.x <= 0.040449999272823333740234375)
        {
            _8580 = _8587.x;
        }
        else
        {
            _8580 = _8592.x;
        }
        float _8581;
        if (_8585.y <= 0.040449999272823333740234375)
        {
            _8581 = _8587.y;
        }
        else
        {
            _8581 = _8592.y;
        }
        float _8582;
        if (_8585.z <= 0.040449999272823333740234375)
        {
            _8582 = _8587.z;
        }
        else
        {
            _8582 = _8592.z;
        }
        _6184 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_8580, _8581, _8582), _6185, vec3(_6333)), _8709.w);
        break;
    } while(false);
    rhi_FragColor = _6184;
}

