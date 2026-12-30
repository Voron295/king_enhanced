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
    vec4 gInterior;
    vec4 gInteriorSun;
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
uniform sampler2D tex4;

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
    bool _7133 = false;
    vec3 _3112 = dFdx(vView.xyz);
    vec3 _3115 = dFdy(vView.xyz);
    vec3 _3087 = normalize(cross(_3112, _3115));
    vec3 _3081;
    if (dot(_3087, vView.xyz) > 0.0)
    {
        _3081 = -_3087;
    }
    else
    {
        _3081 = _3087;
    }
    float _3094 = length(vNormal.xyz);
    if (_3094 > 9.9999999747524270787835121154785e-07)
    {
        _3081 = vNormal.xyz / vec3(_3094);
    }
    else
    {
        _3081 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_3081, _3081) < (-0.89999997615814208984375))
    {
        _3081 = -_3081;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _3117;
    do
    {
        int _3118;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _3118 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _3118 = -1;
        }
        bool _3119;
        if (_3118 >= 0)
        {
            _3119 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _3119 = false;
        }
        if (_3119)
        {
            float _3153 = (SceneMaterial_1.gMatParams.z * float(_3118)) * 0.0039215688593685626983642578125;
            float _3120;
            if (_3153 > 0.9900000095367431640625)
            {
                _3120 = 1.0;
            }
            else
            {
                _3120 = _3153;
            }
            _3117 = _3120;
            break;
        }
        _3117 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _3117);
    bool _3178 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    bool _3179 = STAGES > 0;
    vec4 _3165;
    if (_3179)
    {
        if (S0_TEX != 0)
        {
            vec2 _3380;
            if (S0_UV == 1)
            {
                _3380 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _3380 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _3380 = vUv3;
                    }
                    else
                    {
                        _3380 = vUv0;
                    }
                }
            }
            _3165 = texture(tex0, _3380);
        }
        else
        {
            _3165 = vec4(1.0);
        }
    }
    else
    {
        _3165 = vec4(1.0);
    }
    bool _3191 = STAGES > 1;
    vec4 _3166;
    vec2 _3167;
    if (_3191)
    {
        if (S1_TEX != 0)
        {
            vec2 _3400;
            if (S1_UV == 1)
            {
                _3400 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _3400 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _3400 = vUv3;
                    }
                    else
                    {
                        _3400 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _3420;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _3439 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _3442 = cos(_3439) * SceneMaterial_1.gStageBump.data[0].x;
                        float _3444 = sin(_3439) * SceneMaterial_1.gStageBump.data[0].x;
                        _3420 = vec4(_3442, _3444, -_3444, _3442);
                    }
                    else
                    {
                        _3420 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _3456 = ((_3165.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3458 = _3456.x;
                    float _3461 = _3456.y;
                    _3167 = _3400 + vec2((_3420.x * _3458) + (_3420.z * _3461), (_3420.y * _3458) + (_3420.w * _3461));
                }
                else
                {
                    _3167 = _3400;
                }
            }
            else
            {
                _3167 = _3400;
            }
            if (BACKDROP != 0)
            {
                vec2 _3470;
                if (S0_UV == 1)
                {
                    _3470 = vUv1;
                }
                else
                {
                    if (S0_UV == 2)
                    {
                        _3470 = vUv2;
                    }
                    else
                    {
                        if (S0_UV == 3)
                        {
                            _3470 = vUv3;
                        }
                        else
                        {
                            _3470 = vUv0;
                        }
                    }
                }
                vec2 _3492 = dFdx(_3470);
                vec2 _3495 = dFdy(_3470);
                if (_3165.w > 0.0)
                {
                    uvec2 _3502 = uvec2(textureSize(tex0, 0));
                    vec2 _3509 = vec2(float(_3502.x), float(_3502.y));
                    vec2 _3518 = ((textureLod(tex0, _3470, 0.0).xy * 255.0) - vec2(128.0)) * vec2(0.0041666668839752674102783203125);
                    vec2 _3519 = _3492 * _3509;
                    vec2 _3520 = _3495 * _3509;
                    vec2 _3529 = vec2(dot(_3518, _3519), dot(_3518, _3520)) / vec2(max(max(length(_3519), length(_3520)), 9.9999999747524270787835121154785e-07));
                    vec2 _3538 = vec2(SceneFrame_1.gFrameBackdrop.x / SceneFrame_1.gFrameBackdrop.y, 1.0);
                    vec2 _3547 = (gl_FragCoord.xy * SceneFrame_1.gFrameBackdrop.xy) + ((_3529 * SceneFrame_1.gFrameRefract.x) * _3538);
                    vec2 _3550 = _3538 * SceneFrame_1.gFrameRefract.y;
                    float _3562 = _3550.x;
                    float _3563 = _3550.y;
                    _3166 = vec4((((textureLod(tex1, _3547 + _3550, 0.0).xyz + textureLod(tex1, _3547 - _3550, 0.0).xyz) + textureLod(tex1, _3547 + vec2(_3562, -_3563), 0.0).xyz) + textureLod(tex1, _3547 + vec2(-_3562, _3563), 0.0).xyz) * (0.25 * (1.0 - (SceneFrame_1.gFrameRefract.z * clamp(2.0 * length(_3529), 0.0, 1.0)))), 1.0);
                }
                else
                {
                    _3166 = vec4(1.0);
                }
            }
            else
            {
                _3166 = texture(tex1, _3167);
            }
        }
        else
        {
            _3166 = vec4(1.0);
        }
    }
    else
    {
        _3166 = vec4(1.0);
    }
    bool _3233 = STAGES > 2;
    vec4 _3168;
    if (_3233)
    {
        if (S2_TEX != 0)
        {
            vec2 _3590;
            if (S2_UV == 1)
            {
                _3590 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _3590 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _3590 = vUv3;
                    }
                    else
                    {
                        _3590 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _3610;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _3629 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _3632 = cos(_3629) * SceneMaterial_1.gStageBump.data[1].x;
                        float _3634 = sin(_3629) * SceneMaterial_1.gStageBump.data[1].x;
                        _3610 = vec4(_3632, _3634, -_3634, _3632);
                    }
                    else
                    {
                        _3610 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _3646 = ((_3166.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3648 = _3646.x;
                    float _3651 = _3646.y;
                    _3167 = _3590 + vec2((_3610.x * _3648) + (_3610.z * _3651), (_3610.y * _3648) + (_3610.w * _3651));
                }
                else
                {
                    _3167 = _3590;
                }
            }
            else
            {
                _3167 = _3590;
            }
            _3168 = texture(tex2, _3167);
        }
        else
        {
            _3168 = vec4(1.0);
        }
    }
    else
    {
        _3168 = vec4(1.0);
    }
    bool _3258 = STAGES > 3;
    vec4 _3169;
    if (_3258)
    {
        if (S3_TEX != 0)
        {
            vec2 _3660;
            if (S3_UV == 1)
            {
                _3660 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _3660 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _3660 = vUv3;
                    }
                    else
                    {
                        _3660 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _3680;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _3699 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _3702 = cos(_3699) * SceneMaterial_1.gStageBump.data[2].x;
                        float _3704 = sin(_3699) * SceneMaterial_1.gStageBump.data[2].x;
                        _3680 = vec4(_3702, _3704, -_3704, _3702);
                    }
                    else
                    {
                        _3680 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _3716 = ((_3168.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3718 = _3716.x;
                    float _3721 = _3716.y;
                    _3167 = _3660 + vec2((_3680.x * _3718) + (_3680.z * _3721), (_3680.y * _3718) + (_3680.w * _3721));
                }
                else
                {
                    _3167 = _3660;
                }
            }
            else
            {
                _3167 = _3660;
            }
            _3169 = texture(tex3, _3167);
        }
        else
        {
            _3169 = vec4(1.0);
        }
    }
    else
    {
        _3169 = vec4(1.0);
    }
    if (_3179)
    {
        if (S0_TEX == 2)
        {
            if (_3165.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3191)
    {
        if (S1_TEX == 2)
        {
            if (_3166.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3233)
    {
        if (S2_TEX == 2)
        {
            if (_3168.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3258)
    {
        if (S3_TEX == 2)
        {
            if (_3169.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _3170;
    if (_3178)
    {
        _3170 = S0_COLOR_OP != 22;
    }
    else
    {
        _3170 = false;
    }
    vec4 _3730;
    if (_3170)
    {
        vec3 _3779 = clamp(_3165.xyz, vec3(0.0), vec3(1.0));
        vec3 _3747 = _3779 * 12.9200000762939453125;
        vec3 _3751 = (pow(_3779, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3741;
        if (_3779.x <= 0.003130800090730190277099609375)
        {
            _3741 = _3747.x;
        }
        else
        {
            _3741 = _3751.x;
        }
        float _3742;
        if (_3779.y <= 0.003130800090730190277099609375)
        {
            _3742 = _3747.y;
        }
        else
        {
            _3742 = _3751.y;
        }
        float _3743;
        if (_3779.z <= 0.003130800090730190277099609375)
        {
            _3743 = _3747.z;
        }
        else
        {
            _3743 = _3751.z;
        }
        _3730 = vec4(vec3(_3741, _3742, _3743), _3165.w);
    }
    else
    {
        _3730 = _3165;
    }
    bool _3780;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3780 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _3780 = false;
    }
    vec4 _3781;
    if (_3780)
    {
        _3781 = vec4(0.0, 0.0, 0.0, _3730.w);
    }
    else
    {
        _3781 = _3730;
    }
    if (_3178)
    {
        _3170 = S1_COLOR_OP != 22;
    }
    else
    {
        _3170 = false;
    }
    vec4 _3808;
    if (_3170)
    {
        vec3 _3857 = clamp(_3166.xyz, vec3(0.0), vec3(1.0));
        vec3 _3825 = _3857 * 12.9200000762939453125;
        vec3 _3829 = (pow(_3857, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3819;
        if (_3857.x <= 0.003130800090730190277099609375)
        {
            _3819 = _3825.x;
        }
        else
        {
            _3819 = _3829.x;
        }
        float _3820;
        if (_3857.y <= 0.003130800090730190277099609375)
        {
            _3820 = _3825.y;
        }
        else
        {
            _3820 = _3829.y;
        }
        float _3821;
        if (_3857.z <= 0.003130800090730190277099609375)
        {
            _3821 = _3825.z;
        }
        else
        {
            _3821 = _3829.z;
        }
        _3808 = vec4(vec3(_3819, _3820, _3821), _3166.w);
    }
    else
    {
        _3808 = _3166;
    }
    bool _3858;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3858 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _3858 = false;
    }
    vec4 _3859;
    if (_3858)
    {
        _3859 = vec4(0.0, 0.0, 0.0, _3808.w);
    }
    else
    {
        _3859 = _3808;
    }
    if (_3178)
    {
        _3170 = S2_COLOR_OP != 22;
    }
    else
    {
        _3170 = false;
    }
    vec4 _3886;
    if (_3170)
    {
        vec3 _3935 = clamp(_3168.xyz, vec3(0.0), vec3(1.0));
        vec3 _3903 = _3935 * 12.9200000762939453125;
        vec3 _3907 = (pow(_3935, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3897;
        if (_3935.x <= 0.003130800090730190277099609375)
        {
            _3897 = _3903.x;
        }
        else
        {
            _3897 = _3907.x;
        }
        float _3898;
        if (_3935.y <= 0.003130800090730190277099609375)
        {
            _3898 = _3903.y;
        }
        else
        {
            _3898 = _3907.y;
        }
        float _3899;
        if (_3935.z <= 0.003130800090730190277099609375)
        {
            _3899 = _3903.z;
        }
        else
        {
            _3899 = _3907.z;
        }
        _3886 = vec4(vec3(_3897, _3898, _3899), _3168.w);
    }
    else
    {
        _3886 = _3168;
    }
    bool _3936;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3936 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _3936 = false;
    }
    vec4 _3937;
    if (_3936)
    {
        _3937 = vec4(0.0, 0.0, 0.0, _3886.w);
    }
    else
    {
        _3937 = _3886;
    }
    vec4 _3964;
    if (_3178)
    {
        vec3 _4013 = clamp(_3169.xyz, vec3(0.0), vec3(1.0));
        vec3 _3981 = _4013 * 12.9200000762939453125;
        vec3 _3985 = (pow(_4013, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3975;
        if (_4013.x <= 0.003130800090730190277099609375)
        {
            _3975 = _3981.x;
        }
        else
        {
            _3975 = _3985.x;
        }
        float _3976;
        if (_4013.y <= 0.003130800090730190277099609375)
        {
            _3976 = _3981.y;
        }
        else
        {
            _3976 = _3985.y;
        }
        float _3977;
        if (_4013.z <= 0.003130800090730190277099609375)
        {
            _3977 = _3981.z;
        }
        else
        {
            _3977 = _3985.z;
        }
        _3964 = vec4(vec3(_3975, _3976, _3977), _3169.w);
    }
    else
    {
        _3964 = _3169;
    }
    bool _4014;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4014 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _4014 = false;
    }
    vec4 _4015;
    if (_4014)
    {
        _4015 = vec4(0.0, 0.0, 0.0, _3964.w);
    }
    else
    {
        _4015 = _3964;
    }
    if (lit)
    {
        _3165 = _203;
    }
    else
    {
        _3165 = vDiffuse;
    }
    vec4 _4042;
    if (STAGES > 0)
    {
        int _4082 = S0_COLOR_ARG1 & 15;
        vec4 _4079;
        if (_4082 == 0)
        {
            _4079 = _3165;
        }
        else
        {
            if (_4082 == 2)
            {
                _4079 = _3781;
            }
            else
            {
                if (_4082 == 3)
                {
                    _4079 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4079 = _3165;
                }
            }
        }
        int _4099 = S0_COLOR_ARG2 & 15;
        vec4 _4096;
        if (_4099 == 0)
        {
            _4096 = _3165;
        }
        else
        {
            if (_4099 == 2)
            {
                _4096 = _3781;
            }
            else
            {
                if (_4099 == 3)
                {
                    _4096 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4096 = _3165;
                }
            }
        }
        vec4 _4113;
        if (S0_COLOR_OP == 2)
        {
            _4113 = _4079;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _4113 = _4096;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _4113 = _4079 * _4096;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _4113 = (_4079 * _4096) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _4113 = _4079 + _4096;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _4113 = mix(_4096, _4079, vec4(_3781.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _4113 = mix(_4096, _4079, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _4113 = mix(_4096, _4079, vec4(_3165.w));
                                    }
                                    else
                                    {
                                        _4113 = _3165;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4165 = S0_ALPHA_ARG1 & 15;
        vec4 _4162;
        if (_4165 == 0)
        {
            _4162 = _3165;
        }
        else
        {
            if (_4165 == 2)
            {
                _4162 = _3781;
            }
            else
            {
                if (_4165 == 3)
                {
                    _4162 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4162 = _3165;
                }
            }
        }
        int _4182 = S0_ALPHA_ARG2 & 15;
        vec4 _4179;
        if (_4182 == 0)
        {
            _4179 = _3165;
        }
        else
        {
            if (_4182 == 2)
            {
                _4179 = _3781;
            }
            else
            {
                if (_4182 == 3)
                {
                    _4179 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4179 = _3165;
                }
            }
        }
        vec4 _4196;
        if (S0_ALPHA_OP == 2)
        {
            _4196 = _4162;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _4196 = _4179;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _4196 = _4162 * _4179;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _4196 = (_4162 * _4179) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _4196 = _4162 + _4179;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _4196 = mix(_4179, _4162, vec4(_3781.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _4196 = mix(_4179, _4162, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _4196 = mix(_4179, _4162, vec4(_3165.w));
                                    }
                                    else
                                    {
                                        _4196 = _3165;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4042 = vec4(_4113.xyz, _4196.w);
    }
    else
    {
        _4042 = _3165;
    }
    if (STAGES > 1)
    {
        int _4259 = S1_COLOR_ARG1 & 15;
        vec4 _4256;
        if (_4259 == 0)
        {
            _4256 = _3165;
        }
        else
        {
            if (_4259 == 2)
            {
                _4256 = _3859;
            }
            else
            {
                if (_4259 == 3)
                {
                    _4256 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4256 = _4042;
                }
            }
        }
        int _4276 = S1_COLOR_ARG2 & 15;
        vec4 _4273;
        if (_4276 == 0)
        {
            _4273 = _3165;
        }
        else
        {
            if (_4276 == 2)
            {
                _4273 = _3859;
            }
            else
            {
                if (_4276 == 3)
                {
                    _4273 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4273 = _4042;
                }
            }
        }
        vec4 _4290;
        if (S1_COLOR_OP == 2)
        {
            _4290 = _4256;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _4290 = _4273;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _4290 = _4256 * _4273;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _4290 = (_4256 * _4273) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _4290 = _4256 + _4273;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _4290 = mix(_4273, _4256, vec4(_3859.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _4290 = mix(_4273, _4256, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _4290 = mix(_4273, _4256, vec4(_4042.w));
                                    }
                                    else
                                    {
                                        _4290 = _4042;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4342 = S1_ALPHA_ARG1 & 15;
        vec4 _4339;
        if (_4342 == 0)
        {
            _4339 = _3165;
        }
        else
        {
            if (_4342 == 2)
            {
                _4339 = _3859;
            }
            else
            {
                if (_4342 == 3)
                {
                    _4339 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4339 = _4042;
                }
            }
        }
        int _4359 = S1_ALPHA_ARG2 & 15;
        vec4 _4356;
        if (_4359 == 0)
        {
            _4356 = _3165;
        }
        else
        {
            if (_4359 == 2)
            {
                _4356 = _3859;
            }
            else
            {
                if (_4359 == 3)
                {
                    _4356 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4356 = _4042;
                }
            }
        }
        vec4 _4373;
        if (S1_ALPHA_OP == 2)
        {
            _4373 = _4339;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _4373 = _4356;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _4373 = _4339 * _4356;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _4373 = (_4339 * _4356) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _4373 = _4339 + _4356;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _4373 = mix(_4356, _4339, vec4(_3859.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _4373 = mix(_4356, _4339, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _4373 = mix(_4356, _4339, vec4(_4042.w));
                                    }
                                    else
                                    {
                                        _4373 = _4042;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4042 = vec4(_4290.xyz, _4373.w);
    }
    if (STAGES > 2)
    {
        int _4436 = S2_COLOR_ARG1 & 15;
        vec4 _4433;
        if (_4436 == 0)
        {
            _4433 = _3165;
        }
        else
        {
            if (_4436 == 2)
            {
                _4433 = _3937;
            }
            else
            {
                if (_4436 == 3)
                {
                    _4433 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4433 = _4042;
                }
            }
        }
        int _4453 = S2_COLOR_ARG2 & 15;
        vec4 _4450;
        if (_4453 == 0)
        {
            _4450 = _3165;
        }
        else
        {
            if (_4453 == 2)
            {
                _4450 = _3937;
            }
            else
            {
                if (_4453 == 3)
                {
                    _4450 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4450 = _4042;
                }
            }
        }
        vec4 _4467;
        if (S2_COLOR_OP == 2)
        {
            _4467 = _4433;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _4467 = _4450;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _4467 = _4433 * _4450;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _4467 = (_4433 * _4450) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _4467 = _4433 + _4450;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _4467 = mix(_4450, _4433, vec4(_3937.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _4467 = mix(_4450, _4433, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _4467 = mix(_4450, _4433, vec4(_4042.w));
                                    }
                                    else
                                    {
                                        _4467 = _4042;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4519 = S2_ALPHA_ARG1 & 15;
        vec4 _4516;
        if (_4519 == 0)
        {
            _4516 = _3165;
        }
        else
        {
            if (_4519 == 2)
            {
                _4516 = _3937;
            }
            else
            {
                if (_4519 == 3)
                {
                    _4516 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4516 = _4042;
                }
            }
        }
        int _4536 = S2_ALPHA_ARG2 & 15;
        vec4 _4533;
        if (_4536 == 0)
        {
            _4533 = _3165;
        }
        else
        {
            if (_4536 == 2)
            {
                _4533 = _3937;
            }
            else
            {
                if (_4536 == 3)
                {
                    _4533 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4533 = _4042;
                }
            }
        }
        vec4 _4550;
        if (S2_ALPHA_OP == 2)
        {
            _4550 = _4516;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _4550 = _4533;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _4550 = _4516 * _4533;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _4550 = (_4516 * _4533) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _4550 = _4516 + _4533;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _4550 = mix(_4533, _4516, vec4(_3937.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _4550 = mix(_4533, _4516, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _4550 = mix(_4533, _4516, vec4(_4042.w));
                                    }
                                    else
                                    {
                                        _4550 = _4042;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4042 = vec4(_4467.xyz, _4550.w);
    }
    if (STAGES > 3)
    {
        int _4613 = S3_COLOR_ARG1 & 15;
        vec4 _4610;
        if (_4613 == 0)
        {
            _4610 = _3165;
        }
        else
        {
            if (_4613 == 2)
            {
                _4610 = _4015;
            }
            else
            {
                if (_4613 == 3)
                {
                    _4610 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4610 = _4042;
                }
            }
        }
        int _4630 = S3_COLOR_ARG2 & 15;
        vec4 _4627;
        if (_4630 == 0)
        {
            _4627 = _3165;
        }
        else
        {
            if (_4630 == 2)
            {
                _4627 = _4015;
            }
            else
            {
                if (_4630 == 3)
                {
                    _4627 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4627 = _4042;
                }
            }
        }
        vec4 _4644;
        if (S3_COLOR_OP == 2)
        {
            _4644 = _4610;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _4644 = _4627;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _4644 = _4610 * _4627;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _4644 = (_4610 * _4627) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _4644 = _4610 + _4627;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _4644 = mix(_4627, _4610, vec4(_4015.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _4644 = mix(_4627, _4610, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _4644 = mix(_4627, _4610, vec4(_4042.w));
                                    }
                                    else
                                    {
                                        _4644 = _4042;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4696 = S3_ALPHA_ARG1 & 15;
        vec4 _4693;
        if (_4696 == 0)
        {
            _4693 = _3165;
        }
        else
        {
            if (_4696 == 2)
            {
                _4693 = _4015;
            }
            else
            {
                if (_4696 == 3)
                {
                    _4693 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4693 = _4042;
                }
            }
        }
        int _4713 = S3_ALPHA_ARG2 & 15;
        vec4 _4710;
        if (_4713 == 0)
        {
            _4710 = _3165;
        }
        else
        {
            if (_4713 == 2)
            {
                _4710 = _4015;
            }
            else
            {
                if (_4713 == 3)
                {
                    _4710 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4710 = _4042;
                }
            }
        }
        vec4 _4727;
        if (S3_ALPHA_OP == 2)
        {
            _4727 = _4693;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _4727 = _4710;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _4727 = _4693 * _4710;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _4727 = (_4693 * _4710) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _4727 = _4693 + _4710;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _4727 = mix(_4710, _4693, vec4(_4015.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _4727 = mix(_4710, _4693, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _4727 = mix(_4710, _4693, vec4(_4042.w));
                                    }
                                    else
                                    {
                                        _4727 = _4042;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4042 = vec4(_4644.xyz, _4727.w);
    }
    vec4 _9046 = _4042;
    vec4 _9047 = _4042;
    vec4 _9048 = _4042;
    if (lit)
    {
        vec4 _3362 = vec4(0.0, 0.0, 0.0, _3117);
        vec4 _4776;
        if (STAGES > 0)
        {
            int _4816 = S0_COLOR_ARG1 & 15;
            vec4 _4813;
            if (_4816 == 0)
            {
                _4813 = _3362;
            }
            else
            {
                if (_4816 == 2)
                {
                    _4813 = _3781;
                }
                else
                {
                    if (_4816 == 3)
                    {
                        _4813 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4813 = _3362;
                    }
                }
            }
            int _4833 = S0_COLOR_ARG2 & 15;
            vec4 _4830;
            if (_4833 == 0)
            {
                _4830 = _3362;
            }
            else
            {
                if (_4833 == 2)
                {
                    _4830 = _3781;
                }
                else
                {
                    if (_4833 == 3)
                    {
                        _4830 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4830 = _3362;
                    }
                }
            }
            vec4 _4847;
            if (S0_COLOR_OP == 2)
            {
                _4847 = _4813;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _4847 = _4830;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _4847 = _4813 * _4830;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _4847 = (_4813 * _4830) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _4847 = _4813 + _4830;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _4847 = mix(_4830, _4813, vec4(_3781.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _4847 = mix(_4830, _4813, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _4847 = mix(_4830, _4813, vec4(_3117));
                                        }
                                        else
                                        {
                                            _4847 = _3362;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4899 = S0_ALPHA_ARG1 & 15;
            vec4 _4896;
            if (_4899 == 0)
            {
                _4896 = _3362;
            }
            else
            {
                if (_4899 == 2)
                {
                    _4896 = _3781;
                }
                else
                {
                    if (_4899 == 3)
                    {
                        _4896 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4896 = _3362;
                    }
                }
            }
            int _4916 = S0_ALPHA_ARG2 & 15;
            vec4 _4913;
            if (_4916 == 0)
            {
                _4913 = _3362;
            }
            else
            {
                if (_4916 == 2)
                {
                    _4913 = _3781;
                }
                else
                {
                    if (_4916 == 3)
                    {
                        _4913 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4913 = _3362;
                    }
                }
            }
            vec4 _4930;
            if (S0_ALPHA_OP == 2)
            {
                _4930 = _4896;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _4930 = _4913;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _4930 = _4896 * _4913;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _4930 = (_4896 * _4913) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _4930 = _4896 + _4913;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _4930 = mix(_4913, _4896, vec4(_3781.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _4930 = mix(_4913, _4896, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _4930 = mix(_4913, _4896, vec4(_3117));
                                        }
                                        else
                                        {
                                            _4930 = _3362;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4776 = vec4(_4847.xyz, _4930.w);
        }
        else
        {
            _4776 = _3362;
        }
        if (STAGES > 1)
        {
            int _4993 = S1_COLOR_ARG1 & 15;
            vec4 _4990;
            if (_4993 == 0)
            {
                _4990 = _3362;
            }
            else
            {
                if (_4993 == 2)
                {
                    _4990 = _3859;
                }
                else
                {
                    if (_4993 == 3)
                    {
                        _4990 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4990 = _4776;
                    }
                }
            }
            int _5010 = S1_COLOR_ARG2 & 15;
            vec4 _5007;
            if (_5010 == 0)
            {
                _5007 = _3362;
            }
            else
            {
                if (_5010 == 2)
                {
                    _5007 = _3859;
                }
                else
                {
                    if (_5010 == 3)
                    {
                        _5007 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5007 = _4776;
                    }
                }
            }
            vec4 _5024;
            if (S1_COLOR_OP == 2)
            {
                _5024 = _4990;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _5024 = _5007;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _5024 = _4990 * _5007;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _5024 = (_4990 * _5007) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _5024 = _4990 + _5007;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _5024 = mix(_5007, _4990, vec4(_3859.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _5024 = mix(_5007, _4990, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _5024 = mix(_5007, _4990, vec4(_4776.w));
                                        }
                                        else
                                        {
                                            _5024 = _4776;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5076 = S1_ALPHA_ARG1 & 15;
            vec4 _5073;
            if (_5076 == 0)
            {
                _5073 = _3362;
            }
            else
            {
                if (_5076 == 2)
                {
                    _5073 = _3859;
                }
                else
                {
                    if (_5076 == 3)
                    {
                        _5073 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5073 = _4776;
                    }
                }
            }
            int _5093 = S1_ALPHA_ARG2 & 15;
            vec4 _5090;
            if (_5093 == 0)
            {
                _5090 = _3362;
            }
            else
            {
                if (_5093 == 2)
                {
                    _5090 = _3859;
                }
                else
                {
                    if (_5093 == 3)
                    {
                        _5090 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5090 = _4776;
                    }
                }
            }
            vec4 _5107;
            if (S1_ALPHA_OP == 2)
            {
                _5107 = _5073;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5107 = _5090;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5107 = _5073 * _5090;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5107 = (_5073 * _5090) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5107 = _5073 + _5090;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5107 = mix(_5090, _5073, vec4(_3859.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5107 = mix(_5090, _5073, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5107 = mix(_5090, _5073, vec4(_4776.w));
                                        }
                                        else
                                        {
                                            _5107 = _4776;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4776 = vec4(_5024.xyz, _5107.w);
        }
        if (STAGES > 2)
        {
            int _5170 = S2_COLOR_ARG1 & 15;
            vec4 _5167;
            if (_5170 == 0)
            {
                _5167 = _3362;
            }
            else
            {
                if (_5170 == 2)
                {
                    _5167 = _3937;
                }
                else
                {
                    if (_5170 == 3)
                    {
                        _5167 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5167 = _4776;
                    }
                }
            }
            int _5187 = S2_COLOR_ARG2 & 15;
            vec4 _5184;
            if (_5187 == 0)
            {
                _5184 = _3362;
            }
            else
            {
                if (_5187 == 2)
                {
                    _5184 = _3937;
                }
                else
                {
                    if (_5187 == 3)
                    {
                        _5184 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5184 = _4776;
                    }
                }
            }
            vec4 _5201;
            if (S2_COLOR_OP == 2)
            {
                _5201 = _5167;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _5201 = _5184;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _5201 = _5167 * _5184;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _5201 = (_5167 * _5184) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _5201 = _5167 + _5184;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _5201 = mix(_5184, _5167, vec4(_3937.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _5201 = mix(_5184, _5167, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _5201 = mix(_5184, _5167, vec4(_4776.w));
                                        }
                                        else
                                        {
                                            _5201 = _4776;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5253 = S2_ALPHA_ARG1 & 15;
            vec4 _5250;
            if (_5253 == 0)
            {
                _5250 = _3362;
            }
            else
            {
                if (_5253 == 2)
                {
                    _5250 = _3937;
                }
                else
                {
                    if (_5253 == 3)
                    {
                        _5250 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5250 = _4776;
                    }
                }
            }
            int _5270 = S2_ALPHA_ARG2 & 15;
            vec4 _5267;
            if (_5270 == 0)
            {
                _5267 = _3362;
            }
            else
            {
                if (_5270 == 2)
                {
                    _5267 = _3937;
                }
                else
                {
                    if (_5270 == 3)
                    {
                        _5267 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5267 = _4776;
                    }
                }
            }
            vec4 _5284;
            if (S2_ALPHA_OP == 2)
            {
                _5284 = _5250;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _5284 = _5267;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _5284 = _5250 * _5267;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _5284 = (_5250 * _5267) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _5284 = _5250 + _5267;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _5284 = mix(_5267, _5250, vec4(_3937.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _5284 = mix(_5267, _5250, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _5284 = mix(_5267, _5250, vec4(_4776.w));
                                        }
                                        else
                                        {
                                            _5284 = _4776;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4776 = vec4(_5201.xyz, _5284.w);
        }
        if (STAGES > 3)
        {
            int _5347 = S3_COLOR_ARG1 & 15;
            vec4 _5344;
            if (_5347 == 0)
            {
                _5344 = _3362;
            }
            else
            {
                if (_5347 == 2)
                {
                    _5344 = _4015;
                }
                else
                {
                    if (_5347 == 3)
                    {
                        _5344 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5344 = _4776;
                    }
                }
            }
            int _5364 = S3_COLOR_ARG2 & 15;
            vec4 _5361;
            if (_5364 == 0)
            {
                _5361 = _3362;
            }
            else
            {
                if (_5364 == 2)
                {
                    _5361 = _4015;
                }
                else
                {
                    if (_5364 == 3)
                    {
                        _5361 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5361 = _4776;
                    }
                }
            }
            vec4 _5378;
            if (S3_COLOR_OP == 2)
            {
                _5378 = _5344;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _5378 = _5361;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _5378 = _5344 * _5361;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _5378 = (_5344 * _5361) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _5378 = _5344 + _5361;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _5378 = mix(_5361, _5344, vec4(_4015.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _5378 = mix(_5361, _5344, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _5378 = mix(_5361, _5344, vec4(_4776.w));
                                        }
                                        else
                                        {
                                            _5378 = _4776;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5430 = S3_ALPHA_ARG1 & 15;
            vec4 _5427;
            if (_5430 == 0)
            {
                _5427 = _3362;
            }
            else
            {
                if (_5430 == 2)
                {
                    _5427 = _4015;
                }
                else
                {
                    if (_5430 == 3)
                    {
                        _5427 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5427 = _4776;
                    }
                }
            }
            int _5447 = S3_ALPHA_ARG2 & 15;
            vec4 _5444;
            if (_5447 == 0)
            {
                _5444 = _3362;
            }
            else
            {
                if (_5447 == 2)
                {
                    _5444 = _4015;
                }
                else
                {
                    if (_5447 == 3)
                    {
                        _5444 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5444 = _4776;
                    }
                }
            }
            vec4 _5461;
            if (S3_ALPHA_OP == 2)
            {
                _5461 = _5427;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _5461 = _5444;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _5461 = _5427 * _5444;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _5461 = (_5427 * _5444) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _5461 = _5427 + _5444;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _5461 = mix(_5444, _5427, vec4(_4015.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _5461 = mix(_5444, _5427, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _5461 = mix(_5444, _5427, vec4(_4776.w));
                                        }
                                        else
                                        {
                                            _5461 = _4776;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4776 = vec4(_5378.xyz, _5461.w);
        }
        _9047 = _4776;
        vec4 _5511;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _5511 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _3117);
                break;
            }
            _5511 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _3117);
            break;
        } while(false);
        vec4 _5555;
        if (STAGES > 0)
        {
            int _5595 = S0_COLOR_ARG1 & 15;
            vec4 _5592;
            if (_5595 == 0)
            {
                _5592 = _5511;
            }
            else
            {
                if (_5595 == 2)
                {
                    _5592 = _3781;
                }
                else
                {
                    if (_5595 == 3)
                    {
                        _5592 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5592 = _5511;
                    }
                }
            }
            int _5612 = S0_COLOR_ARG2 & 15;
            vec4 _5609;
            if (_5612 == 0)
            {
                _5609 = _5511;
            }
            else
            {
                if (_5612 == 2)
                {
                    _5609 = _3781;
                }
                else
                {
                    if (_5612 == 3)
                    {
                        _5609 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5609 = _5511;
                    }
                }
            }
            vec4 _5626;
            if (S0_COLOR_OP == 2)
            {
                _5626 = _5592;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _5626 = _5609;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _5626 = _5592 * _5609;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _5626 = (_5592 * _5609) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _5626 = _5592 + _5609;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _5626 = mix(_5609, _5592, vec4(_3781.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _5626 = mix(_5609, _5592, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _5626 = mix(_5609, _5592, vec4(_5511.w));
                                        }
                                        else
                                        {
                                            _5626 = _5511;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5678 = S0_ALPHA_ARG1 & 15;
            vec4 _5675;
            if (_5678 == 0)
            {
                _5675 = _5511;
            }
            else
            {
                if (_5678 == 2)
                {
                    _5675 = _3781;
                }
                else
                {
                    if (_5678 == 3)
                    {
                        _5675 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5675 = _5511;
                    }
                }
            }
            int _5695 = S0_ALPHA_ARG2 & 15;
            vec4 _5692;
            if (_5695 == 0)
            {
                _5692 = _5511;
            }
            else
            {
                if (_5695 == 2)
                {
                    _5692 = _3781;
                }
                else
                {
                    if (_5695 == 3)
                    {
                        _5692 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5692 = _5511;
                    }
                }
            }
            vec4 _5709;
            if (S0_ALPHA_OP == 2)
            {
                _5709 = _5675;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _5709 = _5692;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _5709 = _5675 * _5692;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _5709 = (_5675 * _5692) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _5709 = _5675 + _5692;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _5709 = mix(_5692, _5675, vec4(_3781.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _5709 = mix(_5692, _5675, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _5709 = mix(_5692, _5675, vec4(_5511.w));
                                        }
                                        else
                                        {
                                            _5709 = _5511;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5555 = vec4(_5626.xyz, _5709.w);
        }
        else
        {
            _5555 = _5511;
        }
        if (STAGES > 1)
        {
            int _5772 = S1_COLOR_ARG1 & 15;
            vec4 _5769;
            if (_5772 == 0)
            {
                _5769 = _5511;
            }
            else
            {
                if (_5772 == 2)
                {
                    _5769 = _3859;
                }
                else
                {
                    if (_5772 == 3)
                    {
                        _5769 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5769 = _5555;
                    }
                }
            }
            int _5789 = S1_COLOR_ARG2 & 15;
            vec4 _5786;
            if (_5789 == 0)
            {
                _5786 = _5511;
            }
            else
            {
                if (_5789 == 2)
                {
                    _5786 = _3859;
                }
                else
                {
                    if (_5789 == 3)
                    {
                        _5786 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5786 = _5555;
                    }
                }
            }
            vec4 _5803;
            if (S1_COLOR_OP == 2)
            {
                _5803 = _5769;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _5803 = _5786;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _5803 = _5769 * _5786;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _5803 = (_5769 * _5786) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _5803 = _5769 + _5786;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _5803 = mix(_5786, _5769, vec4(_3859.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _5803 = mix(_5786, _5769, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _5803 = mix(_5786, _5769, vec4(_5555.w));
                                        }
                                        else
                                        {
                                            _5803 = _5555;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5855 = S1_ALPHA_ARG1 & 15;
            vec4 _5852;
            if (_5855 == 0)
            {
                _5852 = _5511;
            }
            else
            {
                if (_5855 == 2)
                {
                    _5852 = _3859;
                }
                else
                {
                    if (_5855 == 3)
                    {
                        _5852 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5852 = _5555;
                    }
                }
            }
            int _5872 = S1_ALPHA_ARG2 & 15;
            vec4 _5869;
            if (_5872 == 0)
            {
                _5869 = _5511;
            }
            else
            {
                if (_5872 == 2)
                {
                    _5869 = _3859;
                }
                else
                {
                    if (_5872 == 3)
                    {
                        _5869 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5869 = _5555;
                    }
                }
            }
            vec4 _5886;
            if (S1_ALPHA_OP == 2)
            {
                _5886 = _5852;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5886 = _5869;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5886 = _5852 * _5869;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5886 = (_5852 * _5869) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5886 = _5852 + _5869;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5886 = mix(_5869, _5852, vec4(_3859.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5886 = mix(_5869, _5852, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5886 = mix(_5869, _5852, vec4(_5555.w));
                                        }
                                        else
                                        {
                                            _5886 = _5555;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5555 = vec4(_5803.xyz, _5886.w);
        }
        if (STAGES > 2)
        {
            int _5949 = S2_COLOR_ARG1 & 15;
            vec4 _5946;
            if (_5949 == 0)
            {
                _5946 = _5511;
            }
            else
            {
                if (_5949 == 2)
                {
                    _5946 = _3937;
                }
                else
                {
                    if (_5949 == 3)
                    {
                        _5946 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5946 = _5555;
                    }
                }
            }
            int _5966 = S2_COLOR_ARG2 & 15;
            vec4 _5963;
            if (_5966 == 0)
            {
                _5963 = _5511;
            }
            else
            {
                if (_5966 == 2)
                {
                    _5963 = _3937;
                }
                else
                {
                    if (_5966 == 3)
                    {
                        _5963 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5963 = _5555;
                    }
                }
            }
            vec4 _5980;
            if (S2_COLOR_OP == 2)
            {
                _5980 = _5946;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _5980 = _5963;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _5980 = _5946 * _5963;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _5980 = (_5946 * _5963) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _5980 = _5946 + _5963;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _5980 = mix(_5963, _5946, vec4(_3937.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _5980 = mix(_5963, _5946, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _5980 = mix(_5963, _5946, vec4(_5555.w));
                                        }
                                        else
                                        {
                                            _5980 = _5555;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _6032 = S2_ALPHA_ARG1 & 15;
            vec4 _6029;
            if (_6032 == 0)
            {
                _6029 = _5511;
            }
            else
            {
                if (_6032 == 2)
                {
                    _6029 = _3937;
                }
                else
                {
                    if (_6032 == 3)
                    {
                        _6029 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6029 = _5555;
                    }
                }
            }
            int _6049 = S2_ALPHA_ARG2 & 15;
            vec4 _6046;
            if (_6049 == 0)
            {
                _6046 = _5511;
            }
            else
            {
                if (_6049 == 2)
                {
                    _6046 = _3937;
                }
                else
                {
                    if (_6049 == 3)
                    {
                        _6046 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6046 = _5555;
                    }
                }
            }
            vec4 _6063;
            if (S2_ALPHA_OP == 2)
            {
                _6063 = _6029;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _6063 = _6046;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _6063 = _6029 * _6046;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _6063 = (_6029 * _6046) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _6063 = _6029 + _6046;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _6063 = mix(_6046, _6029, vec4(_3937.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _6063 = mix(_6046, _6029, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _6063 = mix(_6046, _6029, vec4(_5555.w));
                                        }
                                        else
                                        {
                                            _6063 = _5555;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5555 = vec4(_5980.xyz, _6063.w);
        }
        if (STAGES > 3)
        {
            int _6126 = S3_COLOR_ARG1 & 15;
            vec4 _6123;
            if (_6126 == 0)
            {
                _6123 = _5511;
            }
            else
            {
                if (_6126 == 2)
                {
                    _6123 = _4015;
                }
                else
                {
                    if (_6126 == 3)
                    {
                        _6123 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6123 = _5555;
                    }
                }
            }
            int _6143 = S3_COLOR_ARG2 & 15;
            vec4 _6140;
            if (_6143 == 0)
            {
                _6140 = _5511;
            }
            else
            {
                if (_6143 == 2)
                {
                    _6140 = _4015;
                }
                else
                {
                    if (_6143 == 3)
                    {
                        _6140 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6140 = _5555;
                    }
                }
            }
            vec4 _6157;
            if (S3_COLOR_OP == 2)
            {
                _6157 = _6123;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _6157 = _6140;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _6157 = _6123 * _6140;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _6157 = (_6123 * _6140) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _6157 = _6123 + _6140;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _6157 = mix(_6140, _6123, vec4(_4015.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _6157 = mix(_6140, _6123, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _6157 = mix(_6140, _6123, vec4(_5555.w));
                                        }
                                        else
                                        {
                                            _6157 = _5555;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _6209 = S3_ALPHA_ARG1 & 15;
            vec4 _6206;
            if (_6209 == 0)
            {
                _6206 = _5511;
            }
            else
            {
                if (_6209 == 2)
                {
                    _6206 = _4015;
                }
                else
                {
                    if (_6209 == 3)
                    {
                        _6206 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6206 = _5555;
                    }
                }
            }
            int _6226 = S3_ALPHA_ARG2 & 15;
            vec4 _6223;
            if (_6226 == 0)
            {
                _6223 = _5511;
            }
            else
            {
                if (_6226 == 2)
                {
                    _6223 = _4015;
                }
                else
                {
                    if (_6226 == 3)
                    {
                        _6223 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6223 = _5555;
                    }
                }
            }
            vec4 _6240;
            if (S3_ALPHA_OP == 2)
            {
                _6240 = _6206;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _6240 = _6223;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _6240 = _6206 * _6223;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _6240 = (_6206 * _6223) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _6240 = _6206 + _6223;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _6240 = mix(_6223, _6206, vec4(_4015.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _6240 = mix(_6223, _6206, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _6240 = mix(_6223, _6206, vec4(_5555.w));
                                        }
                                        else
                                        {
                                            _6240 = _5555;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5555 = vec4(_6157.xyz, _6240.w);
        }
        _9048 = _5555;
    }
    if (ALPHA_TEST != 0)
    {
        if (_9046.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _9053 = _9046;
    vec4 _9054 = _9047;
    vec4 _9055 = _9048;
    vec4 _6290;
    do
    {
        float _6500;
        if (vView.w != 0.0)
        {
            _6500 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _6500 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _6525 = clamp(_9053.xyz, vec3(0.0), vec3(1.0));
            vec3 _6312 = _6525 * clamp(_9053.w, 0.0, 1.0);
            vec3 _6531 = abs(_6312);
            vec3 _6533 = _6531 * vec3(0.077399380505084991455078125);
            vec3 _6538 = pow((_6531 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6526;
            if (_6531.x <= 0.040449999272823333740234375)
            {
                _6526 = _6533.x;
            }
            else
            {
                _6526 = _6538.x;
            }
            float _6527;
            if (_6531.y <= 0.040449999272823333740234375)
            {
                _6527 = _6533.y;
            }
            else
            {
                _6527 = _6538.y;
            }
            float _6528;
            if (_6531.z <= 0.040449999272823333740234375)
            {
                _6528 = _6533.z;
            }
            else
            {
                _6528 = _6538.z;
            }
            vec3 _6573 = abs(_6525);
            vec3 _6575 = _6573 * vec3(0.077399380505084991455078125);
            vec3 _6580 = pow((_6573 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6568;
            if (_6573.x <= 0.040449999272823333740234375)
            {
                _6568 = _6575.x;
            }
            else
            {
                _6568 = _6580.x;
            }
            float _6569;
            if (_6573.y <= 0.040449999272823333740234375)
            {
                _6569 = _6575.y;
            }
            else
            {
                _6569 = _6580.y;
            }
            float _6570;
            if (_6573.z <= 0.040449999272823333740234375)
            {
                _6570 = _6575.z;
            }
            else
            {
                _6570 = _6580.z;
            }
            _6290 = vec4(min((vec3(ivec3(sign(_6312))) * vec3(_6526, _6527, _6528)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_6525))) * vec3(_6568, _6569, _6570)) * _6500, 1.0);
            break;
        }
        vec3 _6612 = clamp(_9053.xyz, vec3(0.0), vec3(1.0));
        vec3 _6618 = abs(_6612);
        vec3 _6620 = _6618 * vec3(0.077399380505084991455078125);
        vec3 _6625 = pow((_6618 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _6613;
        if (_6618.x <= 0.040449999272823333740234375)
        {
            _6613 = _6620.x;
        }
        else
        {
            _6613 = _6625.x;
        }
        float _6614;
        if (_6618.y <= 0.040449999272823333740234375)
        {
            _6614 = _6620.y;
        }
        else
        {
            _6614 = _6625.y;
        }
        float _6615;
        if (_6618.z <= 0.040449999272823333740234375)
        {
            _6615 = _6620.z;
        }
        else
        {
            _6615 = _6625.z;
        }
        vec3 _6654 = vec3(ivec3(sign(_6612))) * vec3(_6613, _6614, _6615);
        vec3 _6291;
        if ((SceneObject_1.gObjectFlags.x & 262144) != 0)
        {
            vec3 _6342 = SceneLights_1.gInterior.xyz + (SceneLights_1.gInteriorSun.xyz * texelFetch(tex4, ivec2(0), 0).x);
            if ((SceneObject_1.gObjectFlags.x & 2) != 0)
            {
                vec3 _6702 = clamp(_9055.xyz, vec3(0.0), vec3(1.0));
                vec3 _6708 = abs(_6702);
                vec3 _6710 = _6708 * vec3(0.077399380505084991455078125);
                vec3 _6715 = pow((_6708 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _6703;
                if (_6708.x <= 0.040449999272823333740234375)
                {
                    _6703 = _6710.x;
                }
                else
                {
                    _6703 = _6715.x;
                }
                float _6704;
                if (_6708.y <= 0.040449999272823333740234375)
                {
                    _6704 = _6710.y;
                }
                else
                {
                    _6704 = _6715.y;
                }
                float _6705;
                if (_6708.z <= 0.040449999272823333740234375)
                {
                    _6705 = _6710.z;
                }
                else
                {
                    _6705 = _6715.z;
                }
                vec3 _6747 = clamp(_9054.xyz, vec3(0.0), vec3(1.0));
                vec3 _6753 = abs(_6747);
                vec3 _6755 = _6753 * vec3(0.077399380505084991455078125);
                vec3 _6760 = pow((_6753 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _6748;
                if (_6753.x <= 0.040449999272823333740234375)
                {
                    _6748 = _6755.x;
                }
                else
                {
                    _6748 = _6760.x;
                }
                float _6749;
                if (_6753.y <= 0.040449999272823333740234375)
                {
                    _6749 = _6755.y;
                }
                else
                {
                    _6749 = _6760.y;
                }
                float _6750;
                if (_6753.z <= 0.040449999272823333740234375)
                {
                    _6750 = _6755.z;
                }
                else
                {
                    _6750 = _6760.z;
                }
                _6291 = ((vec3(ivec3(sign(_6702))) * vec3(_6703, _6704, _6705)) * SceneLights_1.gInterior.w) + (max(_6654 - (vec3(ivec3(sign(_6747))) * vec3(_6748, _6749, _6750)), vec3(0.0)) * _6342);
            }
            else
            {
                vec3 _6657 = clamp(SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0));
                vec3 _6663 = abs(_6657);
                vec3 _6665 = _6663 * vec3(0.077399380505084991455078125);
                vec3 _6670 = pow((_6663 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _6658;
                if (_6663.x <= 0.040449999272823333740234375)
                {
                    _6658 = _6665.x;
                }
                else
                {
                    _6658 = _6670.x;
                }
                float _6659;
                if (_6663.y <= 0.040449999272823333740234375)
                {
                    _6659 = _6665.y;
                }
                else
                {
                    _6659 = _6670.y;
                }
                float _6660;
                if (_6663.z <= 0.040449999272823333740234375)
                {
                    _6660 = _6665.z;
                }
                else
                {
                    _6660 = _6670.z;
                }
                _6291 = _6654 * (((vec3(ivec3(sign(_6657))) * vec3(_6658, _6659, _6660)) * SceneLights_1.gInterior.w) + _6342);
            }
            vec3 _6795 = abs(SceneEnvironment_1.gFogColor.xyz);
            vec3 _6797 = _6795 * vec3(0.077399380505084991455078125);
            vec3 _6802 = pow((_6795 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6790;
            if (_6795.x <= 0.040449999272823333740234375)
            {
                _6790 = _6797.x;
            }
            else
            {
                _6790 = _6802.x;
            }
            float _6791;
            if (_6795.y <= 0.040449999272823333740234375)
            {
                _6791 = _6797.y;
            }
            else
            {
                _6791 = _6802.y;
            }
            float _6792;
            if (_6795.z <= 0.040449999272823333740234375)
            {
                _6792 = _6797.z;
            }
            else
            {
                _6792 = _6802.z;
            }
            _6290 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_6790, _6791, _6792), _6291, vec3(_6500)), _9053.w);
            break;
        }
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _6834 = clamp(_9054.xyz, vec3(0.0), vec3(1.0));
            vec3 _6840 = abs(_6834);
            vec3 _6842 = _6840 * vec3(0.077399380505084991455078125);
            vec3 _6847 = pow((_6840 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6835;
            if (_6840.x <= 0.040449999272823333740234375)
            {
                _6835 = _6842.x;
            }
            else
            {
                _6835 = _6847.x;
            }
            float _6836;
            if (_6840.y <= 0.040449999272823333740234375)
            {
                _6836 = _6842.y;
            }
            else
            {
                _6836 = _6847.y;
            }
            float _6837;
            if (_6840.z <= 0.040449999272823333740234375)
            {
                _6837 = _6842.z;
            }
            else
            {
                _6837 = _6847.z;
            }
            vec3 _6876 = vec3(ivec3(sign(_6834))) * vec3(_6835, _6836, _6837);
            vec3 _6396 = normalize(-vView.xyz);
            float _6400 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _6292 = vec3(0.0);
            vec3 _6293 = vec3(0.0);
            vec3 _6408 = (vView.xyz * SceneLights_1.gLateParams.z) + (_3081 * SceneLights_1.gLateParams.w);
            float _6294 = 1.0;
            int _6295 = 0;
            vec3 _6879 = clamp(_9055.xyz, vec3(0.0), vec3(1.0));
            vec3 _6885 = abs(_6879);
            vec3 _6887 = _6885 * vec3(0.077399380505084991455078125);
            vec3 _6892 = pow((_6885 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6880;
            if (_6885.x <= 0.040449999272823333740234375)
            {
                _6880 = _6887.x;
            }
            else
            {
                _6880 = _6892.x;
            }
            float _6881;
            if (_6885.y <= 0.040449999272823333740234375)
            {
                _6881 = _6887.y;
            }
            else
            {
                _6881 = _6892.y;
            }
            float _6882;
            if (_6885.z <= 0.040449999272823333740234375)
            {
                _6882 = _6887.z;
            }
            else
            {
                _6882 = _6892.z;
            }
            vec3 _6921 = vec3(ivec3(sign(_6879))) * vec3(_6880, _6881, _6882);
            float _6296;
            float _6936;
            bool _6940;
            float _6941;
            float _7091;
            bool _7092;
            float _7121;
            bool _7134;
            bool _7136;
            float _7137;
            float _7229;
            bool _7248;
            int _7249;
            float _7250;
            float _7335;
            bool _7336;
            float _7380;
            bool _7381;
            float _7410;
            bool _7451;
            int _7452;
            float _7453;
            float _7538;
            bool _7539;
            float _7583;
            bool _7584;
            float _7613;
            float _7655;
            float _7672;
            bool _7673;
            float _7773;
            float _7795;
            float _7817;
            float _7839;
            float _7861;
            vec4 _7882;
            vec4 _7883;
            vec4 _7884;
            vec4 _7885;
            float _8084;
            float _8158;
            float _8180;
            float _8202;
            float _8219;
            bool _8220;
            float _8320;
            float _8342;
            float _8364;
            float _8386;
            float _8408;
            vec4 _8429;
            vec4 _8430;
            vec4 _8431;
            vec4 _8432;
            float _8631;
            float _8705;
            float _8727;
            float _8749;
            float _8750;
            vec3 _8751;
            vec2 _8967;
            float _8968;
            int _8969;
            float _8970;
            float _8971;
            vec2 _8994;
            float _8995;
            int _8996;
            float _8997;
            float _8998;
            vec4 _9063;
            float _9064;
            float _9065;
            vec4 _9084;
            float _9085;
            float _9086;
            for (;;)
            {
                if (!(_6295 < 10))
                {
                    break;
                }
                if (_6295 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_6295].shadow.x > 0.5)
                {
                    do
                    {
                        int _6949 = int(SceneLights_1.gObjectLights.data[_6295].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_6295].shadow.y <= 0.0)
                        {
                            _6936 = 1.0;
                            break;
                        }
                        float _6939 = 0.0;
                        if (_6949 == 16)
                        {
                            _7133 = false;
                            do
                            {
                                int _7145 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _6939 = 0.0;
                                int _7135 = 0;
                                for (;;)
                                {
                                    bool _7153_ladder_break = false;
                                    do
                                    {
                                        if (!(_7135 < 4))
                                        {
                                            _7153_ladder_break = true;
                                            break;
                                        }
                                        if (_7135 >= _7145)
                                        {
                                            _7153_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _7229 = length(_6408 - DeferredShadows_1.gCascadeCenter.data[_7135].xyz);
                                        }
                                        else
                                        {
                                            _7229 = _6408.z;
                                        }
                                        if (_7229 > DeferredShadows_1.gCascadeSplit[_7135])
                                        {
                                            _7136 = true;
                                        }
                                        else
                                        {
                                            int _7257 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _7336 = true;
                                                }
                                                else
                                                {
                                                    _7336 = DeferredShadows_1.gCascadeTexel[_7135] <= 0.0;
                                                }
                                                if (_7336)
                                                {
                                                    _7335 = 1.0;
                                                    break;
                                                }
                                                _7335 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_7135]);
                                                break;
                                            } while(false);
                                            if (_7257 >= 3)
                                            {
                                                _7248 = _7257 <= 5;
                                            }
                                            else
                                            {
                                                _7248 = false;
                                            }
                                            if (_7248)
                                            {
                                                _7249 = clamp(int(floor((((float(3 + (2 * (_7257 - 3))) * _7335) - 1.0) * 0.5) + 0.5)), 1, _7257 + (-2)) + 2;
                                                _7250 = 1.0;
                                            }
                                            else
                                            {
                                                _7249 = _7257;
                                                _7250 = _7335;
                                            }
                                            do
                                            {
                                                if (_7249 == 1)
                                                {
                                                    _7380 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_7249 == 2)
                                                {
                                                    _7381 = true;
                                                }
                                                else
                                                {
                                                    _7381 = _7249 == 6;
                                                }
                                                if (_7381)
                                                {
                                                    _7380 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_7249 >= 3)
                                                {
                                                    _7381 = _7249 <= 5;
                                                }
                                                else
                                                {
                                                    _7381 = false;
                                                }
                                                if (_7381)
                                                {
                                                    _7380 = float(_7249 - 3) + 1.5;
                                                    break;
                                                }
                                                _7380 = 0.0;
                                                break;
                                            } while(false);
                                            float _7273 = _7250;
                                            float _7274 = _7380 * _7273;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _7410 = max(1.0, _7274);
                                            }
                                            else
                                            {
                                                _7410 = 1.0;
                                            }
                                            vec3 _7282 = _6408 + (_3081 * ((SceneLights_1.gObjectLights.data[_6295].shadow.z * _7410) * DeferredShadows_1.gCascadeTexel[_7135]));
                                            int _7424 = _7135 * 4;
                                            vec3 _7450 = (((DeferredShadows_1.gCascadeMatrix.data[_7424].xyz * _7282.x) + (DeferredShadows_1.gCascadeMatrix.data[_7424 + 1].xyz * _7282.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7424 + 2].xyz * _7282.z)) + DeferredShadows_1.gCascadeMatrix.data[_7424 + 3].xyz;
                                            float _7288 = (_7274 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _7289 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _7291 = 1.0 - _7289;
                                            float _7294 = _7450.z;
                                            _9063 = vec4(_7289, _7289, _7291, _7291);
                                            _9064 = float(_7135);
                                            _9065 = _7294;
                                            _8967 = _7450.xy;
                                            _8968 = DeferredShadows_1.gCascadeParams.z * _7250;
                                            _8969 = _7249;
                                            _8970 = DeferredShadows_1.gCascadePcf.y;
                                            if (_7294 >= 1.0)
                                            {
                                                _7250 = 1.0;
                                            }
                                            else
                                            {
                                                _7250 = -1.0;
                                            }
                                            _8971 = _7250;
                                            float _7312 = _7450.x;
                                            if (_7312 < _7288)
                                            {
                                                _7248 = true;
                                            }
                                            else
                                            {
                                                _7248 = _7450.y < _7288;
                                            }
                                            if (_7248)
                                            {
                                                _7248 = true;
                                            }
                                            else
                                            {
                                                _7248 = _7312 > (1.0 - _7288);
                                            }
                                            if (_7248)
                                            {
                                                _7248 = true;
                                            }
                                            else
                                            {
                                                _7248 = _7450.y > (1.0 - _7288);
                                            }
                                            _7136 = !(!_7248);
                                        }
                                        if (_7136)
                                        {
                                            break;
                                        }
                                        _9084 = _9063;
                                        _9085 = _9064;
                                        _9086 = _9065;
                                        _8994 = _8967;
                                        _8995 = _8968;
                                        _8996 = _8969;
                                        _8997 = _8970;
                                        _8998 = _8971;
                                        if (_7135 > 0)
                                        {
                                            _7137 = DeferredShadows_1.gCascadeSplit[_7135 - 1];
                                        }
                                        else
                                        {
                                            _7137 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _7194 = (DeferredShadows_1.gCascadeSplit[_7135] - _7137) * DeferredShadows_1.gCascadeParams.y;
                                        if (_7194 > 0.0)
                                        {
                                            _7137 = clamp((_7229 - (DeferredShadows_1.gCascadeSplit[_7135] - _7194)) / _7194, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _7137 = 0.0;
                                        }
                                        _6939 = _7137;
                                        if (_7137 > 0.0)
                                        {
                                            if ((_7135 + 1) >= _7145)
                                            {
                                                _8998 = 1.0;
                                            }
                                            else
                                            {
                                                int _7211 = _7135 + 1;
                                                int _7460 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _7539 = true;
                                                    }
                                                    else
                                                    {
                                                        _7539 = DeferredShadows_1.gCascadeTexel[_7211] <= 0.0;
                                                    }
                                                    if (_7539)
                                                    {
                                                        _7538 = 1.0;
                                                        break;
                                                    }
                                                    _7538 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_7211]);
                                                    break;
                                                } while(false);
                                                if (_7460 >= 3)
                                                {
                                                    _7451 = _7460 <= 5;
                                                }
                                                else
                                                {
                                                    _7451 = false;
                                                }
                                                if (_7451)
                                                {
                                                    _7452 = clamp(int(floor((((float(3 + (2 * (_7460 - 3))) * _7538) - 1.0) * 0.5) + 0.5)), 1, _7460 + (-2)) + 2;
                                                    _7453 = 1.0;
                                                }
                                                else
                                                {
                                                    _7452 = _7460;
                                                    _7453 = _7538;
                                                }
                                                do
                                                {
                                                    if (_7452 == 1)
                                                    {
                                                        _7583 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_7452 == 2)
                                                    {
                                                        _7584 = true;
                                                    }
                                                    else
                                                    {
                                                        _7584 = _7452 == 6;
                                                    }
                                                    if (_7584)
                                                    {
                                                        _7583 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_7452 >= 3)
                                                    {
                                                        _7584 = _7452 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _7584 = false;
                                                    }
                                                    if (_7584)
                                                    {
                                                        _7583 = float(_7452 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _7583 = 0.0;
                                                    break;
                                                } while(false);
                                                float _7476 = _7453;
                                                float _7477 = _7583 * _7476;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _7613 = max(1.0, _7477);
                                                }
                                                else
                                                {
                                                    _7613 = 1.0;
                                                }
                                                vec3 _7485 = _6408 + (_3081 * ((SceneLights_1.gObjectLights.data[_6295].shadow.z * _7613) * DeferredShadows_1.gCascadeTexel[_7211]));
                                                int _7627 = _7211 * 4;
                                                vec3 _7653 = (((DeferredShadows_1.gCascadeMatrix.data[_7627].xyz * _7485.x) + (DeferredShadows_1.gCascadeMatrix.data[_7627 + 1].xyz * _7485.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7627 + 2].xyz * _7485.z)) + DeferredShadows_1.gCascadeMatrix.data[_7627 + 3].xyz;
                                                float _7491 = (_7477 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _7492 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _7494 = 1.0 - _7492;
                                                float _7497 = _7653.z;
                                                _9084 = vec4(_7492, _7492, _7494, _7494);
                                                _9085 = float(_7211);
                                                _9086 = _7497;
                                                _8994 = _7653.xy;
                                                _8995 = DeferredShadows_1.gCascadeParams.z * _7453;
                                                _8996 = _7452;
                                                _8997 = DeferredShadows_1.gCascadePcf.y;
                                                if (_7497 >= 1.0)
                                                {
                                                    _7453 = 1.0;
                                                }
                                                else
                                                {
                                                    _7453 = -1.0;
                                                }
                                                _8998 = _7453;
                                                float _7515 = _7653.x;
                                                if (_7515 < _7491)
                                                {
                                                    _7451 = true;
                                                }
                                                else
                                                {
                                                    _7451 = _7653.y < _7491;
                                                }
                                                if (_7451)
                                                {
                                                    _7451 = true;
                                                }
                                                else
                                                {
                                                    _7451 = _7515 > (1.0 - _7491);
                                                }
                                                if (_7451)
                                                {
                                                    _7451 = true;
                                                }
                                                else
                                                {
                                                    _7451 = _7653.y > (1.0 - _7491);
                                                }
                                                if (!(!_7451))
                                                {
                                                    _6939 = 0.0;
                                                }
                                            }
                                        }
                                        _7133 = true;
                                        _7134 = true;
                                        _7153_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_7153_ladder_break)
                                    {
                                        break;
                                    }
                                    _7135++;
                                    continue;
                                }
                                if (_7133)
                                {
                                    break;
                                }
                                _7133 = true;
                                _7134 = false;
                                break;
                            } while(false);
                            if (!_7134)
                            {
                                _6936 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_6949 < 0)
                            {
                                _6940 = true;
                            }
                            else
                            {
                                _6940 = _6949 >= 16;
                            }
                            if (_6940)
                            {
                                _6936 = 1.0;
                                break;
                            }
                            int _6968 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_6968 == 1)
                                {
                                    _7091 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_6968 == 2)
                                {
                                    _7092 = true;
                                }
                                else
                                {
                                    _7092 = _6968 == 6;
                                }
                                if (_7092)
                                {
                                    _7091 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_6968 >= 3)
                                {
                                    _7092 = _6968 <= 5;
                                }
                                else
                                {
                                    _7092 = false;
                                }
                                if (_7092)
                                {
                                    _7091 = float(_6968 - 3) + 1.5;
                                    break;
                                }
                                _7091 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _7121 = max(1.0, _7091);
                            }
                            else
                            {
                                _7121 = 1.0;
                            }
                            vec3 _6981 = _6408 + (_3081 * ((SceneLights_1.gObjectLights.data[_6295].shadow.z * _7121) * length(SceneLights_1.gObjectLights.data[_6295].position.xyz - _6408)));
                            int _6982 = _6949 * 4;
                            vec4 _7004 = (((DeferredShadows_1.gShadowMatrix.data[_6982] * _6981.x) + (DeferredShadows_1.gShadowMatrix.data[_6982 + 1] * _6981.y)) + (DeferredShadows_1.gShadowMatrix.data[_6982 + 2] * _6981.z)) + DeferredShadows_1.gShadowMatrix.data[_6982 + 3];
                            float _7005 = _7004.w;
                            if (_7005 <= 0.0)
                            {
                                _6936 = 1.0;
                                break;
                            }
                            vec3 _7011 = _7004.xyz / vec3(_7005);
                            float _7016 = _7011.z;
                            if (_7016 >= 1.0)
                            {
                                _6940 = true;
                            }
                            else
                            {
                                _6940 = _7011.x < DeferredShadows_1.gShadowRect.data[_6949].x;
                            }
                            if (_6940)
                            {
                                _6940 = true;
                            }
                            else
                            {
                                _6940 = _7011.y < DeferredShadows_1.gShadowRect.data[_6949].y;
                            }
                            if (_6940)
                            {
                                _6940 = true;
                            }
                            else
                            {
                                _6940 = _7011.x > DeferredShadows_1.gShadowRect.data[_6949].z;
                            }
                            if (_6940)
                            {
                                _6940 = true;
                            }
                            else
                            {
                                _6940 = _7011.y > DeferredShadows_1.gShadowRect.data[_6949].w;
                            }
                            if (_6940)
                            {
                                _6936 = 1.0;
                                break;
                            }
                            float _7050 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _7058 = vec4(DeferredShadows_1.gShadowRect.data[_6949].xy + vec2(_7050), DeferredShadows_1.gShadowRect.data[_6949].zw - vec2(_7050));
                            _9063 = _7058;
                            _9064 = -1.0;
                            _9065 = _7016;
                            vec2 _7061 = _7011.xy;
                            _8967 = _7061;
                            _8968 = DeferredShadows_1.gShadowParams.x;
                            _8969 = _6968;
                            _8970 = DeferredShadows_1.gShadowParams.z;
                            _8971 = -1.0;
                            _9084 = _7058;
                            _9085 = -1.0;
                            _9086 = _7016;
                            _8994 = _7061;
                            _8995 = DeferredShadows_1.gShadowParams.x;
                            _8996 = _6968;
                            _8997 = DeferredShadows_1.gShadowParams.z;
                            _8998 = -1.0;
                        }
                        do
                        {
                            if (_8971 >= 0.0)
                            {
                                _7655 = _8971;
                                break;
                            }
                            do
                            {
                                if (_8969 == 1)
                                {
                                    float _7682 = _8970 * _8968;
                                    float _7683 = _7682 * 0.5;
                                    float _7684 = _7682 * (-0.5);
                                    do
                                    {
                                        vec2 _7780 = clamp(_8967 + vec2(_7684), _9063.xy, _9063.zw);
                                        if (_9064 < 0.0)
                                        {
                                            _7773 = texture(tex8, vec3(_7780, _9065));
                                            break;
                                        }
                                        _7773 = texture(tex9, vec4(vec3(_7780, _9064), _9065));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7802 = clamp(_8967 + vec2(_7683, _7684), _9063.xy, _9063.zw);
                                        if (_9064 < 0.0)
                                        {
                                            _7795 = texture(tex8, vec3(_7802, _9065));
                                            break;
                                        }
                                        _7795 = texture(tex9, vec4(vec3(_7802, _9064), _9065));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7824 = clamp(_8967 + vec2(_7684, _7683), _9063.xy, _9063.zw);
                                        if (_9064 < 0.0)
                                        {
                                            _7817 = texture(tex8, vec3(_7824, _9065));
                                            break;
                                        }
                                        _7817 = texture(tex9, vec4(vec3(_7824, _9064), _9065));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7846 = clamp(_8967 + vec2(_7683), _9063.xy, _9063.zw);
                                        if (_9064 < 0.0)
                                        {
                                            _7839 = texture(tex8, vec3(_7846, _9065));
                                            break;
                                        }
                                        _7839 = texture(tex9, vec4(vec3(_7846, _9064), _9065));
                                        break;
                                    } while(false);
                                    _7672 = (((_7773 + _7795) + _7817) + _7839) * 0.25;
                                    break;
                                }
                                if (_8969 == 2)
                                {
                                    int _7674 = -1;
                                    float _7675 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7674 <= 1))
                                        {
                                            break;
                                        }
                                        int _7676 = -1;
                                        for (;;)
                                        {
                                            if (!(_7676 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _7868 = clamp(_8967 + (vec2(float(_7676), float(_7674)) * (_8970 * _8968)), _9063.xy, _9063.zw);
                                                if (_9064 < 0.0)
                                                {
                                                    _7861 = texture(tex8, vec3(_7868, _9065));
                                                    break;
                                                }
                                                _7861 = texture(tex9, vec4(vec3(_7868, _9064), _9065));
                                                break;
                                            } while(false);
                                            _7676++;
                                            _7675 += _7861;
                                            continue;
                                        }
                                        _7674++;
                                        continue;
                                    }
                                    _7672 = _7675 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_8969 >= 3)
                                {
                                    _7673 = _8969 <= 5;
                                }
                                else
                                {
                                    _7673 = false;
                                }
                                if (_7673)
                                {
                                    int _7755 = 3 + (2 * (_8969 - 3));
                                    vec2 _7894 = (_8967 / vec2(_8968)) + vec2(0.5);
                                    vec2 _7895 = floor(_7894);
                                    vec2 _7896 = _7894 - _7895;
                                    vec2 _7899 = (_7895 - vec2(0.5)) * _8968;
                                    float _7900 = _7896.x;
                                    if (_7755 == 3)
                                    {
                                        float _8015 = 2.0 * _7900;
                                        float _8016 = 3.0 - _8015;
                                        float _8017 = 1.0 + _8015;
                                        _7882 = vec4(_8016, _8017, 0.0, 0.0);
                                        _7883 = vec4(((2.0 - _7900) / _8016) - 1.0, (_7900 / _8017) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7755 == 5)
                                        {
                                            float _8000 = 3.0 * _7900;
                                            float _8001 = 4.0 - _8000;
                                            float _8002 = 1.0 + _8000;
                                            _7882 = vec4(_8001, 7.0, _8002, 0.0);
                                            _7883 = vec4(((3.0 - (2.0 * _7900)) / _8001) - 2.0, (3.0 + _7900) * 0.14285714924335479736328125, (_7900 / _8002) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _7974 = 5.0 * _7900;
                                            float _7975 = _7974 - 6.0;
                                            float _7976 = 11.0 * _7900;
                                            float _7977 = _7976 - 28.0;
                                            float _7979 = (-17.0) - _7976;
                                            float _7981 = (-1.0) - _7974;
                                            _7882 = vec4(_7975, _7977, _7979, _7981);
                                            float _7983 = 4.0 * _7900;
                                            _7883 = vec4(((_7983 - 5.0) / _7975) - 3.0, ((_7983 - 16.0) / _7977) - 1.0, (((-5.0) - (7.0 * _7900)) / _7979) + 1.0, ((-_7900) / _7981) + 3.0);
                                        }
                                    }
                                    float _7902 = _7896.y;
                                    if (_7755 == 3)
                                    {
                                        float _8072 = 2.0 * _7902;
                                        float _8073 = 3.0 - _8072;
                                        float _8074 = 1.0 + _8072;
                                        _7884 = vec4(_8073, _8074, 0.0, 0.0);
                                        _7885 = vec4(((2.0 - _7902) / _8073) - 1.0, (_7902 / _8074) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7755 == 5)
                                        {
                                            float _8057 = 3.0 * _7902;
                                            float _8058 = 4.0 - _8057;
                                            float _8059 = 1.0 + _8057;
                                            _7884 = vec4(_8058, 7.0, _8059, 0.0);
                                            _7885 = vec4(((3.0 - (2.0 * _7902)) / _8058) - 2.0, (3.0 + _7902) * 0.14285714924335479736328125, (_7902 / _8059) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _8031 = 5.0 * _7902;
                                            float _8032 = _8031 - 6.0;
                                            float _8033 = 11.0 * _7902;
                                            float _8034 = _8033 - 28.0;
                                            float _8036 = (-17.0) - _8033;
                                            float _8038 = (-1.0) - _8031;
                                            _7884 = vec4(_8032, _8034, _8036, _8038);
                                            float _8040 = 4.0 * _7902;
                                            _7885 = vec4(((_8040 - 5.0) / _8032) - 3.0, ((_8040 - 16.0) / _8034) - 1.0, (((-5.0) - (7.0 * _7902)) / _8036) + 1.0, ((-_7902) / _8038) + 3.0);
                                        }
                                    }
                                    int _7905 = (_7755 / 2) + 1;
                                    int _7886 = 0;
                                    float _7887 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7886 < 4))
                                        {
                                            break;
                                        }
                                        if (_7886 >= _7905)
                                        {
                                            break;
                                        }
                                        int _7888 = 0;
                                        for (;;)
                                        {
                                            if (!(_7888 < 4))
                                            {
                                                break;
                                            }
                                            if (_7888 >= _7905)
                                            {
                                                break;
                                            }
                                            int _7930 = _7888;
                                            do
                                            {
                                                vec2 _8091 = clamp(_7899 + (vec2(_7883[_7930], _7885[_7886]) * _8968), _9063.xy, _9063.zw);
                                                if (_9064 < 0.0)
                                                {
                                                    _8084 = texture(tex8, vec3(_8091, _9065));
                                                    break;
                                                }
                                                _8084 = texture(tex9, vec4(vec3(_8091, _9064), _9065));
                                                break;
                                            } while(false);
                                            _7888++;
                                            _7887 += ((_7882[_7930] * _7884[_7886]) * _8084);
                                            continue;
                                        }
                                        _7886++;
                                        continue;
                                    }
                                    _7672 = _7887 / (dot(_7882, vec4(1.0)) * dot(_7884, vec4(1.0)));
                                    break;
                                }
                                if (_8969 == 6)
                                {
                                    int _7765 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _7766 = _8970 * _8968;
                                    float _8110 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _8105 = 0;
                                    float _8106 = 0.0;
                                    float _8111 = float(_7765);
                                    for (;;)
                                    {
                                        if (!(_8105 < 32))
                                        {
                                            break;
                                        }
                                        if (_8105 >= _7765)
                                        {
                                            break;
                                        }
                                        float _8132 = (float(_8105) * 2.3999631404876708984375) + _8110;
                                        do
                                        {
                                            vec2 _8165 = clamp(_8967 + (vec2(cos(_8132), sin(_8132)) * (sqrt((float(_8105) + 0.5) / _8111) * _7766)), _9063.xy, _9063.zw);
                                            if (_9064 < 0.0)
                                            {
                                                _8158 = texture(tex8, vec3(_8165, _9065));
                                                break;
                                            }
                                            _8158 = texture(tex9, vec4(vec3(_8165, _9064), _9065));
                                            break;
                                        } while(false);
                                        _8105++;
                                        _8106 += _8158;
                                        continue;
                                    }
                                    _7672 = _8106 / _8111;
                                    break;
                                }
                                do
                                {
                                    vec2 _8187 = clamp(_8967, _9063.xy, _9063.zw);
                                    if (_9064 < 0.0)
                                    {
                                        _8180 = texture(tex8, vec3(_8187, _9065));
                                        break;
                                    }
                                    _8180 = texture(tex9, vec4(vec3(_8187, _9064), _9065));
                                    break;
                                } while(false);
                                _7672 = _8180;
                                break;
                            } while(false);
                            _7655 = _7672;
                            break;
                        } while(false);
                        if (_6939 > 0.0)
                        {
                            do
                            {
                                if (_8998 >= 0.0)
                                {
                                    _8202 = _8998;
                                    break;
                                }
                                do
                                {
                                    if (_8996 == 1)
                                    {
                                        float _8229 = _8997 * _8995;
                                        float _8230 = _8229 * 0.5;
                                        float _8231 = _8229 * (-0.5);
                                        do
                                        {
                                            vec2 _8327 = clamp(_8994 + vec2(_8231), _9084.xy, _9084.zw);
                                            if (_9085 < 0.0)
                                            {
                                                _8320 = texture(tex8, vec3(_8327, _9086));
                                                break;
                                            }
                                            _8320 = texture(tex9, vec4(vec3(_8327, _9085), _9086));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8349 = clamp(_8994 + vec2(_8230, _8231), _9084.xy, _9084.zw);
                                            if (_9085 < 0.0)
                                            {
                                                _8342 = texture(tex8, vec3(_8349, _9086));
                                                break;
                                            }
                                            _8342 = texture(tex9, vec4(vec3(_8349, _9085), _9086));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8371 = clamp(_8994 + vec2(_8231, _8230), _9084.xy, _9084.zw);
                                            if (_9085 < 0.0)
                                            {
                                                _8364 = texture(tex8, vec3(_8371, _9086));
                                                break;
                                            }
                                            _8364 = texture(tex9, vec4(vec3(_8371, _9085), _9086));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8393 = clamp(_8994 + vec2(_8230), _9084.xy, _9084.zw);
                                            if (_9085 < 0.0)
                                            {
                                                _8386 = texture(tex8, vec3(_8393, _9086));
                                                break;
                                            }
                                            _8386 = texture(tex9, vec4(vec3(_8393, _9085), _9086));
                                            break;
                                        } while(false);
                                        _8219 = (((_8320 + _8342) + _8364) + _8386) * 0.25;
                                        break;
                                    }
                                    if (_8996 == 2)
                                    {
                                        int _8221 = -1;
                                        float _8222 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8221 <= 1))
                                            {
                                                break;
                                            }
                                            int _8223 = -1;
                                            for (;;)
                                            {
                                                if (!(_8223 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _8415 = clamp(_8994 + (vec2(float(_8223), float(_8221)) * (_8997 * _8995)), _9084.xy, _9084.zw);
                                                    if (_9085 < 0.0)
                                                    {
                                                        _8408 = texture(tex8, vec3(_8415, _9086));
                                                        break;
                                                    }
                                                    _8408 = texture(tex9, vec4(vec3(_8415, _9085), _9086));
                                                    break;
                                                } while(false);
                                                _8223++;
                                                _8222 += _8408;
                                                continue;
                                            }
                                            _8221++;
                                            continue;
                                        }
                                        _8219 = _8222 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_8996 >= 3)
                                    {
                                        _8220 = _8996 <= 5;
                                    }
                                    else
                                    {
                                        _8220 = false;
                                    }
                                    if (_8220)
                                    {
                                        int _8302 = 3 + (2 * (_8996 - 3));
                                        vec2 _8441 = (_8994 / vec2(_8995)) + vec2(0.5);
                                        vec2 _8442 = floor(_8441);
                                        vec2 _8443 = _8441 - _8442;
                                        vec2 _8446 = (_8442 - vec2(0.5)) * _8995;
                                        float _8447 = _8443.x;
                                        if (_8302 == 3)
                                        {
                                            float _8562 = 2.0 * _8447;
                                            float _8563 = 3.0 - _8562;
                                            float _8564 = 1.0 + _8562;
                                            _8429 = vec4(_8563, _8564, 0.0, 0.0);
                                            _8430 = vec4(((2.0 - _8447) / _8563) - 1.0, (_8447 / _8564) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_8302 == 5)
                                            {
                                                float _8547 = 3.0 * _8447;
                                                float _8548 = 4.0 - _8547;
                                                float _8549 = 1.0 + _8547;
                                                _8429 = vec4(_8548, 7.0, _8549, 0.0);
                                                _8430 = vec4(((3.0 - (2.0 * _8447)) / _8548) - 2.0, (3.0 + _8447) * 0.14285714924335479736328125, (_8447 / _8549) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _8521 = 5.0 * _8447;
                                                float _8522 = _8521 - 6.0;
                                                float _8523 = 11.0 * _8447;
                                                float _8524 = _8523 - 28.0;
                                                float _8526 = (-17.0) - _8523;
                                                float _8528 = (-1.0) - _8521;
                                                _8429 = vec4(_8522, _8524, _8526, _8528);
                                                float _8530 = 4.0 * _8447;
                                                _8430 = vec4(((_8530 - 5.0) / _8522) - 3.0, ((_8530 - 16.0) / _8524) - 1.0, (((-5.0) - (7.0 * _8447)) / _8526) + 1.0, ((-_8447) / _8528) + 3.0);
                                            }
                                        }
                                        float _8449 = _8443.y;
                                        if (_8302 == 3)
                                        {
                                            float _8619 = 2.0 * _8449;
                                            float _8620 = 3.0 - _8619;
                                            float _8621 = 1.0 + _8619;
                                            _8431 = vec4(_8620, _8621, 0.0, 0.0);
                                            _8432 = vec4(((2.0 - _8449) / _8620) - 1.0, (_8449 / _8621) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_8302 == 5)
                                            {
                                                float _8604 = 3.0 * _8449;
                                                float _8605 = 4.0 - _8604;
                                                float _8606 = 1.0 + _8604;
                                                _8431 = vec4(_8605, 7.0, _8606, 0.0);
                                                _8432 = vec4(((3.0 - (2.0 * _8449)) / _8605) - 2.0, (3.0 + _8449) * 0.14285714924335479736328125, (_8449 / _8606) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _8578 = 5.0 * _8449;
                                                float _8579 = _8578 - 6.0;
                                                float _8580 = 11.0 * _8449;
                                                float _8581 = _8580 - 28.0;
                                                float _8583 = (-17.0) - _8580;
                                                float _8585 = (-1.0) - _8578;
                                                _8431 = vec4(_8579, _8581, _8583, _8585);
                                                float _8587 = 4.0 * _8449;
                                                _8432 = vec4(((_8587 - 5.0) / _8579) - 3.0, ((_8587 - 16.0) / _8581) - 1.0, (((-5.0) - (7.0 * _8449)) / _8583) + 1.0, ((-_8449) / _8585) + 3.0);
                                            }
                                        }
                                        int _8452 = (_8302 / 2) + 1;
                                        int _8433 = 0;
                                        float _8434 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8433 < 4))
                                            {
                                                break;
                                            }
                                            if (_8433 >= _8452)
                                            {
                                                break;
                                            }
                                            int _8435 = 0;
                                            for (;;)
                                            {
                                                if (!(_8435 < 4))
                                                {
                                                    break;
                                                }
                                                if (_8435 >= _8452)
                                                {
                                                    break;
                                                }
                                                int _8477 = _8435;
                                                do
                                                {
                                                    vec2 _8638 = clamp(_8446 + (vec2(_8430[_8477], _8432[_8433]) * _8995), _9084.xy, _9084.zw);
                                                    if (_9085 < 0.0)
                                                    {
                                                        _8631 = texture(tex8, vec3(_8638, _9086));
                                                        break;
                                                    }
                                                    _8631 = texture(tex9, vec4(vec3(_8638, _9085), _9086));
                                                    break;
                                                } while(false);
                                                _8435++;
                                                _8434 += ((_8429[_8477] * _8431[_8433]) * _8631);
                                                continue;
                                            }
                                            _8433++;
                                            continue;
                                        }
                                        _8219 = _8434 / (dot(_8429, vec4(1.0)) * dot(_8431, vec4(1.0)));
                                        break;
                                    }
                                    if (_8996 == 6)
                                    {
                                        int _8312 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _8313 = _8997 * _8995;
                                        float _8657 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _8652 = 0;
                                        float _8653 = 0.0;
                                        float _8658 = float(_8312);
                                        for (;;)
                                        {
                                            if (!(_8652 < 32))
                                            {
                                                break;
                                            }
                                            if (_8652 >= _8312)
                                            {
                                                break;
                                            }
                                            float _8679 = (float(_8652) * 2.3999631404876708984375) + _8657;
                                            do
                                            {
                                                vec2 _8712 = clamp(_8994 + (vec2(cos(_8679), sin(_8679)) * (sqrt((float(_8652) + 0.5) / _8658) * _8313)), _9084.xy, _9084.zw);
                                                if (_9085 < 0.0)
                                                {
                                                    _8705 = texture(tex8, vec3(_8712, _9086));
                                                    break;
                                                }
                                                _8705 = texture(tex9, vec4(vec3(_8712, _9085), _9086));
                                                break;
                                            } while(false);
                                            _8652++;
                                            _8653 += _8705;
                                            continue;
                                        }
                                        _8219 = _8653 / _8658;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _8734 = clamp(_8994, _9084.xy, _9084.zw);
                                        if (_9085 < 0.0)
                                        {
                                            _8727 = texture(tex8, vec3(_8734, _9086));
                                            break;
                                        }
                                        _8727 = texture(tex9, vec4(vec3(_8734, _9085), _9086));
                                        break;
                                    } while(false);
                                    _8219 = _8727;
                                    break;
                                } while(false);
                                _8202 = _8219;
                                break;
                            } while(false);
                            _6941 = mix(_7655, _8202, _6939);
                        }
                        else
                        {
                            _6941 = _7655;
                        }
                        _6936 = mix(1.0, _6941, SceneLights_1.gObjectLights.data[_6295].shadow.y);
                        break;
                    } while(false);
                    _6296 = _6936;
                }
                else
                {
                    _6296 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_6295].shadow.x + 0.5) - 1) == 16)
                {
                    _6294 = _6296;
                }
                do
                {
                    int _8756 = int(SceneLights_1.gObjectLights.data[_6295].color.w);
                    if (_8756 == 3)
                    {
                        _8751 = -SceneLights_1.gObjectLights.data[_6295].direction.xyz;
                        _8749 = 0.0;
                        _8750 = 1.0;
                    }
                    else
                    {
                        vec3 _8761 = SceneLights_1.gObjectLights.data[_6295].position.xyz - _6408;
                        float _8763 = max(length(_8761), 9.9999999747524270787835121154785e-07);
                        if (_8763 >= SceneLights_1.gObjectLights.data[_6295].position.w)
                        {
                            break;
                        }
                        vec3 _8769 = _8761 / vec3(_8763);
                        float _8770 = _8763 / SceneLights_1.gObjectLights.data[_6295].position.w;
                        float _8775 = clamp(1.0 - (((_8770 * _8770) * _8770) * _8770), 0.0, 1.0);
                        float _8787 = (_8775 * _8775) / max((SceneLights_1.gObjectLights.data[_6295].attenuation.x + (SceneLights_1.gObjectLights.data[_6295].attenuation.y * _8763)) + ((SceneLights_1.gObjectLights.data[_6295].attenuation.z * _8763) * _8763), 9.9999999747524270787835121154785e-07);
                        if (_8756 == 2)
                        {
                            float _8829 = dot(-_8769, SceneLights_1.gObjectLights.data[_6295].direction.xyz);
                            if (_8829 <= SceneLights_1.gObjectLights.data[_6295].spot.y)
                            {
                                break;
                            }
                            if (_8829 < SceneLights_1.gObjectLights.data[_6295].spot.x)
                            {
                                _8750 = _8787 * pow(max((_8829 - SceneLights_1.gObjectLights.data[_6295].spot.y) / max(SceneLights_1.gObjectLights.data[_6295].spot.x - SceneLights_1.gObjectLights.data[_6295].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_6295].direction.w);
                            }
                            else
                            {
                                _8750 = _8787;
                            }
                            _8749 = 0.0;
                        }
                        else
                        {
                            if (_8756 == 4)
                            {
                                vec3 _8794 = -_8761;
                                float _8797 = dot(_8794, SceneLights_1.gObjectLights.data[_6295].direction.xyz);
                                if (_8797 <= SceneLights_1.gObjectLights.data[_6295].attenuation.w)
                                {
                                    break;
                                }
                                float _8809 = sqrt(SceneLights_1.gObjectLights.data[_6295].attenuation.w * 0.5);
                                if (_8809 > 0.0)
                                {
                                    _8749 = smoothstep(SceneLights_1.gObjectLights.data[_6295].attenuation.w, SceneLights_1.gObjectLights.data[_6295].attenuation.w + _8809, _8797);
                                }
                                else
                                {
                                    _8749 = 1.0;
                                }
                                float _8817 = dot(_8794, cross(SceneLights_1.gObjectLights.data[_6295].direction.xyz, SceneLights_1.gObjectLights.data[_6295].up.xyz) * SceneLights_1.gObjectLights.data[_6295].up.w) / _8797;
                                float _8819 = dot(_8794, SceneLights_1.gObjectLights.data[_6295].up.xyz) / _8797;
                                float _8900 = SceneLights_1.gObjectLights.data[_6295].beam.y + (SceneLights_1.gObjectLights.data[_6295].beam.w * clamp(_8817 / SceneLights_1.gObjectLights.data[_6295].shape.z, 0.0, 1.0));
                                float _8917 = SceneLights_1.gObjectLights.data[_6295].spot.y / max(abs(_8819 - SceneLights_1.gObjectLights.data[_6295].spot.x), SceneLights_1.gObjectLights.data[_6295].spot.y);
                                float _8821 = _8749;
                                _8749 = max(0.0, SceneLights_1.gObjectLights.data[_6295].direction.w);
                                _8750 = _8787 * (((((1.0 - smoothstep(SceneLights_1.gObjectLights.data[_6295].shape.x, SceneLights_1.gObjectLights.data[_6295].beam.x, abs(_8817))) * (1.0 - smoothstep(_8900 - SceneLights_1.gObjectLights.data[_6295].spot.w, _8900 + SceneLights_1.gObjectLights.data[_6295].spot.w, _8819))) * (1.0 - smoothstep(SceneLights_1.gObjectLights.data[_6295].shape.y, SceneLights_1.gObjectLights.data[_6295].beam.z, -_8819))) * mix(SceneLights_1.gObjectLights.data[_6295].shape.w, 1.0, _8917 * _8917)) * _8821);
                            }
                            else
                            {
                                _8749 = 0.0;
                                _8750 = _8787;
                            }
                        }
                        _8751 = _8769;
                    }
                    float _8855 = _8750 * _6296;
                    float _8857 = dot(_3081, _8751);
                    float _8862 = (_8857 + _8749) / (1.0 + _8749);
                    if (_8862 <= 0.0)
                    {
                        break;
                    }
                    _6292 += ((SceneLights_1.gObjectLights.data[_6295].color.xyz * _8862) * _8855);
                    if (_8857 <= 0.0)
                    {
                        break;
                    }
                    _6293 += ((SceneLights_1.gObjectLights.data[_6295].color.xyz * pow(max(dot(_3081, normalize(_8751 + _6396)), 0.0), _6400)) * _8855);
                    break;
                } while(false);
                _6295++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _6296 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _6296 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _6291 = max(_6921 - (_6876 * ((1.0 - _6294) * SceneLights_1.gLateParams.y)), vec3(0.0));
            }
            else
            {
                _6291 = _6921;
            }
            _6291 = (_6291 + (max(_6654 - _6876, vec3(0.0)) * _6292)) + (_6293 * _6296);
        }
        else
        {
            _6291 = _6654;
        }
        vec3 _8929 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _8931 = _8929 * vec3(0.077399380505084991455078125);
        vec3 _8936 = pow((_8929 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _8924;
        if (_8929.x <= 0.040449999272823333740234375)
        {
            _8924 = _8931.x;
        }
        else
        {
            _8924 = _8936.x;
        }
        float _8925;
        if (_8929.y <= 0.040449999272823333740234375)
        {
            _8925 = _8931.y;
        }
        else
        {
            _8925 = _8936.y;
        }
        float _8926;
        if (_8929.z <= 0.040449999272823333740234375)
        {
            _8926 = _8931.z;
        }
        else
        {
            _8926 = _8936.z;
        }
        _6290 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_8924, _8925, _8926), _6291, vec3(_6500)), _9053.w);
        break;
    } while(false);
    rhi_FragColor = _6290;
}

