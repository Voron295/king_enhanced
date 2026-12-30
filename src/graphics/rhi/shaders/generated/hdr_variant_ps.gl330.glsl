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
    bool _7141 = false;
    vec3 _3117 = dFdx(vView.xyz);
    vec3 _3120 = dFdy(vView.xyz);
    vec3 _3092 = normalize(cross(_3117, _3120));
    vec3 _3086;
    if (dot(_3092, vView.xyz) > 0.0)
    {
        _3086 = -_3092;
    }
    else
    {
        _3086 = _3092;
    }
    float _3099 = length(vNormal.xyz);
    if (_3099 > 9.9999999747524270787835121154785e-07)
    {
        _3086 = vNormal.xyz / vec3(_3099);
    }
    else
    {
        _3086 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_3086, _3086) < (-0.89999997615814208984375))
    {
        _3086 = -_3086;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _3122;
    do
    {
        int _3123;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _3123 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _3123 = -1;
        }
        bool _3124;
        if (_3123 >= 0)
        {
            _3124 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _3124 = false;
        }
        if (_3124)
        {
            float _3158 = (SceneMaterial_1.gMatParams.z * float(_3123)) * 0.0039215688593685626983642578125;
            float _3125;
            if (_3158 > 0.9900000095367431640625)
            {
                _3125 = 1.0;
            }
            else
            {
                _3125 = _3158;
            }
            _3122 = _3125;
            break;
        }
        _3122 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _3122);
    bool _3183 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    bool _3184 = STAGES > 0;
    vec4 _3170;
    if (_3184)
    {
        if (S0_TEX != 0)
        {
            vec2 _3385;
            if (S0_UV == 1)
            {
                _3385 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _3385 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _3385 = vUv3;
                    }
                    else
                    {
                        _3385 = vUv0;
                    }
                }
            }
            _3170 = texture(tex0, _3385);
        }
        else
        {
            _3170 = vec4(1.0);
        }
    }
    else
    {
        _3170 = vec4(1.0);
    }
    bool _3196 = STAGES > 1;
    vec4 _3171;
    vec2 _3172;
    if (_3196)
    {
        if (S1_TEX != 0)
        {
            vec2 _3405;
            if (S1_UV == 1)
            {
                _3405 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _3405 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _3405 = vUv3;
                    }
                    else
                    {
                        _3405 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _3425;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _3444 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _3447 = cos(_3444) * SceneMaterial_1.gStageBump.data[0].x;
                        float _3449 = sin(_3444) * SceneMaterial_1.gStageBump.data[0].x;
                        _3425 = vec4(_3447, _3449, -_3449, _3447);
                    }
                    else
                    {
                        _3425 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _3461 = ((_3170.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3463 = _3461.x;
                    float _3466 = _3461.y;
                    _3172 = _3405 + vec2((_3425.x * _3463) + (_3425.z * _3466), (_3425.y * _3463) + (_3425.w * _3466));
                }
                else
                {
                    _3172 = _3405;
                }
            }
            else
            {
                _3172 = _3405;
            }
            if (BACKDROP != 0)
            {
                vec2 _3475;
                if (S0_UV == 1)
                {
                    _3475 = vUv1;
                }
                else
                {
                    if (S0_UV == 2)
                    {
                        _3475 = vUv2;
                    }
                    else
                    {
                        if (S0_UV == 3)
                        {
                            _3475 = vUv3;
                        }
                        else
                        {
                            _3475 = vUv0;
                        }
                    }
                }
                vec2 _3497 = dFdx(_3475);
                vec2 _3500 = dFdy(_3475);
                if (_3170.w > 0.0)
                {
                    uvec2 _3507 = uvec2(textureSize(tex0, 0));
                    vec2 _3514 = vec2(float(_3507.x), float(_3507.y));
                    vec2 _3523 = ((textureLod(tex0, _3475, 0.0).xy * 255.0) - vec2(128.0)) * vec2(0.0041666668839752674102783203125);
                    vec2 _3524 = _3497 * _3514;
                    vec2 _3525 = _3500 * _3514;
                    vec2 _3534 = vec2(dot(_3523, _3524), dot(_3523, _3525)) / vec2(max(max(length(_3524), length(_3525)), 9.9999999747524270787835121154785e-07));
                    vec2 _3543 = vec2(SceneFrame_1.gFrameBackdrop.x / SceneFrame_1.gFrameBackdrop.y, 1.0);
                    vec2 _3552 = (gl_FragCoord.xy * SceneFrame_1.gFrameBackdrop.xy) + ((_3534 * SceneFrame_1.gFrameRefract.x) * _3543);
                    vec2 _3555 = _3543 * SceneFrame_1.gFrameRefract.y;
                    float _3567 = _3555.x;
                    float _3568 = _3555.y;
                    _3171 = vec4((((textureLod(tex1, _3552 + _3555, 0.0).xyz + textureLod(tex1, _3552 - _3555, 0.0).xyz) + textureLod(tex1, _3552 + vec2(_3567, -_3568), 0.0).xyz) + textureLod(tex1, _3552 + vec2(-_3567, _3568), 0.0).xyz) * (0.25 * (1.0 - (SceneFrame_1.gFrameRefract.z * clamp(2.0 * length(_3534), 0.0, 1.0)))), 1.0);
                }
                else
                {
                    _3171 = vec4(1.0);
                }
            }
            else
            {
                _3171 = texture(tex1, _3172);
            }
        }
        else
        {
            _3171 = vec4(1.0);
        }
    }
    else
    {
        _3171 = vec4(1.0);
    }
    bool _3238 = STAGES > 2;
    vec4 _3173;
    if (_3238)
    {
        if (S2_TEX != 0)
        {
            vec2 _3595;
            if (S2_UV == 1)
            {
                _3595 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _3595 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _3595 = vUv3;
                    }
                    else
                    {
                        _3595 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _3615;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _3634 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _3637 = cos(_3634) * SceneMaterial_1.gStageBump.data[1].x;
                        float _3639 = sin(_3634) * SceneMaterial_1.gStageBump.data[1].x;
                        _3615 = vec4(_3637, _3639, -_3639, _3637);
                    }
                    else
                    {
                        _3615 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _3651 = ((_3171.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3653 = _3651.x;
                    float _3656 = _3651.y;
                    _3172 = _3595 + vec2((_3615.x * _3653) + (_3615.z * _3656), (_3615.y * _3653) + (_3615.w * _3656));
                }
                else
                {
                    _3172 = _3595;
                }
            }
            else
            {
                _3172 = _3595;
            }
            _3173 = texture(tex2, _3172);
        }
        else
        {
            _3173 = vec4(1.0);
        }
    }
    else
    {
        _3173 = vec4(1.0);
    }
    bool _3263 = STAGES > 3;
    vec4 _3174;
    if (_3263)
    {
        if (S3_TEX != 0)
        {
            vec2 _3665;
            if (S3_UV == 1)
            {
                _3665 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _3665 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _3665 = vUv3;
                    }
                    else
                    {
                        _3665 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _3685;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _3704 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _3707 = cos(_3704) * SceneMaterial_1.gStageBump.data[2].x;
                        float _3709 = sin(_3704) * SceneMaterial_1.gStageBump.data[2].x;
                        _3685 = vec4(_3707, _3709, -_3709, _3707);
                    }
                    else
                    {
                        _3685 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _3721 = ((_3173.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3723 = _3721.x;
                    float _3726 = _3721.y;
                    _3172 = _3665 + vec2((_3685.x * _3723) + (_3685.z * _3726), (_3685.y * _3723) + (_3685.w * _3726));
                }
                else
                {
                    _3172 = _3665;
                }
            }
            else
            {
                _3172 = _3665;
            }
            _3174 = texture(tex3, _3172);
        }
        else
        {
            _3174 = vec4(1.0);
        }
    }
    else
    {
        _3174 = vec4(1.0);
    }
    if (_3184)
    {
        if (S0_TEX == 2)
        {
            if (_3170.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3196)
    {
        if (S1_TEX == 2)
        {
            if (_3171.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3238)
    {
        if (S2_TEX == 2)
        {
            if (_3173.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3263)
    {
        if (S3_TEX == 2)
        {
            if (_3174.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _3175;
    if (_3183)
    {
        _3175 = S0_COLOR_OP != 22;
    }
    else
    {
        _3175 = false;
    }
    vec4 _3735;
    if (_3175)
    {
        vec3 _3784 = clamp(_3170.xyz, vec3(0.0), vec3(1.0));
        vec3 _3752 = _3784 * 12.9200000762939453125;
        vec3 _3756 = (pow(_3784, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3746;
        if (_3784.x <= 0.003130800090730190277099609375)
        {
            _3746 = _3752.x;
        }
        else
        {
            _3746 = _3756.x;
        }
        float _3747;
        if (_3784.y <= 0.003130800090730190277099609375)
        {
            _3747 = _3752.y;
        }
        else
        {
            _3747 = _3756.y;
        }
        float _3748;
        if (_3784.z <= 0.003130800090730190277099609375)
        {
            _3748 = _3752.z;
        }
        else
        {
            _3748 = _3756.z;
        }
        _3735 = vec4(vec3(_3746, _3747, _3748), _3170.w);
    }
    else
    {
        _3735 = _3170;
    }
    bool _3785;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3785 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _3785 = false;
    }
    vec4 _3786;
    if (_3785)
    {
        _3786 = vec4(0.0, 0.0, 0.0, _3735.w);
    }
    else
    {
        _3786 = _3735;
    }
    if (_3183)
    {
        _3175 = S1_COLOR_OP != 22;
    }
    else
    {
        _3175 = false;
    }
    vec4 _3813;
    if (_3175)
    {
        vec3 _3862 = clamp(_3171.xyz, vec3(0.0), vec3(1.0));
        vec3 _3830 = _3862 * 12.9200000762939453125;
        vec3 _3834 = (pow(_3862, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3824;
        if (_3862.x <= 0.003130800090730190277099609375)
        {
            _3824 = _3830.x;
        }
        else
        {
            _3824 = _3834.x;
        }
        float _3825;
        if (_3862.y <= 0.003130800090730190277099609375)
        {
            _3825 = _3830.y;
        }
        else
        {
            _3825 = _3834.y;
        }
        float _3826;
        if (_3862.z <= 0.003130800090730190277099609375)
        {
            _3826 = _3830.z;
        }
        else
        {
            _3826 = _3834.z;
        }
        _3813 = vec4(vec3(_3824, _3825, _3826), _3171.w);
    }
    else
    {
        _3813 = _3171;
    }
    bool _3863;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3863 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _3863 = false;
    }
    vec4 _3864;
    if (_3863)
    {
        _3864 = vec4(0.0, 0.0, 0.0, _3813.w);
    }
    else
    {
        _3864 = _3813;
    }
    if (_3183)
    {
        _3175 = S2_COLOR_OP != 22;
    }
    else
    {
        _3175 = false;
    }
    vec4 _3891;
    if (_3175)
    {
        vec3 _3940 = clamp(_3173.xyz, vec3(0.0), vec3(1.0));
        vec3 _3908 = _3940 * 12.9200000762939453125;
        vec3 _3912 = (pow(_3940, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3902;
        if (_3940.x <= 0.003130800090730190277099609375)
        {
            _3902 = _3908.x;
        }
        else
        {
            _3902 = _3912.x;
        }
        float _3903;
        if (_3940.y <= 0.003130800090730190277099609375)
        {
            _3903 = _3908.y;
        }
        else
        {
            _3903 = _3912.y;
        }
        float _3904;
        if (_3940.z <= 0.003130800090730190277099609375)
        {
            _3904 = _3908.z;
        }
        else
        {
            _3904 = _3912.z;
        }
        _3891 = vec4(vec3(_3902, _3903, _3904), _3173.w);
    }
    else
    {
        _3891 = _3173;
    }
    bool _3941;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3941 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _3941 = false;
    }
    vec4 _3942;
    if (_3941)
    {
        _3942 = vec4(0.0, 0.0, 0.0, _3891.w);
    }
    else
    {
        _3942 = _3891;
    }
    vec4 _3969;
    if (_3183)
    {
        vec3 _4018 = clamp(_3174.xyz, vec3(0.0), vec3(1.0));
        vec3 _3986 = _4018 * 12.9200000762939453125;
        vec3 _3990 = (pow(_4018, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3980;
        if (_4018.x <= 0.003130800090730190277099609375)
        {
            _3980 = _3986.x;
        }
        else
        {
            _3980 = _3990.x;
        }
        float _3981;
        if (_4018.y <= 0.003130800090730190277099609375)
        {
            _3981 = _3986.y;
        }
        else
        {
            _3981 = _3990.y;
        }
        float _3982;
        if (_4018.z <= 0.003130800090730190277099609375)
        {
            _3982 = _3986.z;
        }
        else
        {
            _3982 = _3990.z;
        }
        _3969 = vec4(vec3(_3980, _3981, _3982), _3174.w);
    }
    else
    {
        _3969 = _3174;
    }
    bool _4019;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4019 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _4019 = false;
    }
    vec4 _4020;
    if (_4019)
    {
        _4020 = vec4(0.0, 0.0, 0.0, _3969.w);
    }
    else
    {
        _4020 = _3969;
    }
    if (lit)
    {
        _3170 = _203;
    }
    else
    {
        _3170 = vDiffuse;
    }
    vec4 _4047;
    if (STAGES > 0)
    {
        int _4087 = S0_COLOR_ARG1 & 15;
        vec4 _4084;
        if (_4087 == 0)
        {
            _4084 = _3170;
        }
        else
        {
            if (_4087 == 2)
            {
                _4084 = _3786;
            }
            else
            {
                if (_4087 == 3)
                {
                    _4084 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4084 = _3170;
                }
            }
        }
        int _4104 = S0_COLOR_ARG2 & 15;
        vec4 _4101;
        if (_4104 == 0)
        {
            _4101 = _3170;
        }
        else
        {
            if (_4104 == 2)
            {
                _4101 = _3786;
            }
            else
            {
                if (_4104 == 3)
                {
                    _4101 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4101 = _3170;
                }
            }
        }
        vec4 _4118;
        if (S0_COLOR_OP == 2)
        {
            _4118 = _4084;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _4118 = _4101;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _4118 = _4084 * _4101;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _4118 = (_4084 * _4101) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _4118 = _4084 + _4101;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _4118 = mix(_4101, _4084, vec4(_3786.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _4118 = mix(_4101, _4084, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _4118 = mix(_4101, _4084, vec4(_3170.w));
                                    }
                                    else
                                    {
                                        _4118 = _3170;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4170 = S0_ALPHA_ARG1 & 15;
        vec4 _4167;
        if (_4170 == 0)
        {
            _4167 = _3170;
        }
        else
        {
            if (_4170 == 2)
            {
                _4167 = _3786;
            }
            else
            {
                if (_4170 == 3)
                {
                    _4167 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4167 = _3170;
                }
            }
        }
        int _4187 = S0_ALPHA_ARG2 & 15;
        vec4 _4184;
        if (_4187 == 0)
        {
            _4184 = _3170;
        }
        else
        {
            if (_4187 == 2)
            {
                _4184 = _3786;
            }
            else
            {
                if (_4187 == 3)
                {
                    _4184 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4184 = _3170;
                }
            }
        }
        vec4 _4201;
        if (S0_ALPHA_OP == 2)
        {
            _4201 = _4167;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _4201 = _4184;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _4201 = _4167 * _4184;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _4201 = (_4167 * _4184) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _4201 = _4167 + _4184;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _4201 = mix(_4184, _4167, vec4(_3786.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _4201 = mix(_4184, _4167, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _4201 = mix(_4184, _4167, vec4(_3170.w));
                                    }
                                    else
                                    {
                                        _4201 = _3170;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4047 = vec4(_4118.xyz, _4201.w);
    }
    else
    {
        _4047 = _3170;
    }
    if (STAGES > 1)
    {
        int _4264 = S1_COLOR_ARG1 & 15;
        vec4 _4261;
        if (_4264 == 0)
        {
            _4261 = _3170;
        }
        else
        {
            if (_4264 == 2)
            {
                _4261 = _3864;
            }
            else
            {
                if (_4264 == 3)
                {
                    _4261 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4261 = _4047;
                }
            }
        }
        int _4281 = S1_COLOR_ARG2 & 15;
        vec4 _4278;
        if (_4281 == 0)
        {
            _4278 = _3170;
        }
        else
        {
            if (_4281 == 2)
            {
                _4278 = _3864;
            }
            else
            {
                if (_4281 == 3)
                {
                    _4278 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4278 = _4047;
                }
            }
        }
        vec4 _4295;
        if (S1_COLOR_OP == 2)
        {
            _4295 = _4261;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _4295 = _4278;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _4295 = _4261 * _4278;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _4295 = (_4261 * _4278) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _4295 = _4261 + _4278;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _4295 = mix(_4278, _4261, vec4(_3864.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _4295 = mix(_4278, _4261, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _4295 = mix(_4278, _4261, vec4(_4047.w));
                                    }
                                    else
                                    {
                                        _4295 = _4047;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4347 = S1_ALPHA_ARG1 & 15;
        vec4 _4344;
        if (_4347 == 0)
        {
            _4344 = _3170;
        }
        else
        {
            if (_4347 == 2)
            {
                _4344 = _3864;
            }
            else
            {
                if (_4347 == 3)
                {
                    _4344 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4344 = _4047;
                }
            }
        }
        int _4364 = S1_ALPHA_ARG2 & 15;
        vec4 _4361;
        if (_4364 == 0)
        {
            _4361 = _3170;
        }
        else
        {
            if (_4364 == 2)
            {
                _4361 = _3864;
            }
            else
            {
                if (_4364 == 3)
                {
                    _4361 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4361 = _4047;
                }
            }
        }
        vec4 _4378;
        if (S1_ALPHA_OP == 2)
        {
            _4378 = _4344;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _4378 = _4361;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _4378 = _4344 * _4361;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _4378 = (_4344 * _4361) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _4378 = _4344 + _4361;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _4378 = mix(_4361, _4344, vec4(_3864.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _4378 = mix(_4361, _4344, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _4378 = mix(_4361, _4344, vec4(_4047.w));
                                    }
                                    else
                                    {
                                        _4378 = _4047;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4047 = vec4(_4295.xyz, _4378.w);
    }
    if (STAGES > 2)
    {
        int _4441 = S2_COLOR_ARG1 & 15;
        vec4 _4438;
        if (_4441 == 0)
        {
            _4438 = _3170;
        }
        else
        {
            if (_4441 == 2)
            {
                _4438 = _3942;
            }
            else
            {
                if (_4441 == 3)
                {
                    _4438 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4438 = _4047;
                }
            }
        }
        int _4458 = S2_COLOR_ARG2 & 15;
        vec4 _4455;
        if (_4458 == 0)
        {
            _4455 = _3170;
        }
        else
        {
            if (_4458 == 2)
            {
                _4455 = _3942;
            }
            else
            {
                if (_4458 == 3)
                {
                    _4455 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4455 = _4047;
                }
            }
        }
        vec4 _4472;
        if (S2_COLOR_OP == 2)
        {
            _4472 = _4438;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _4472 = _4455;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _4472 = _4438 * _4455;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _4472 = (_4438 * _4455) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _4472 = _4438 + _4455;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _4472 = mix(_4455, _4438, vec4(_3942.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _4472 = mix(_4455, _4438, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _4472 = mix(_4455, _4438, vec4(_4047.w));
                                    }
                                    else
                                    {
                                        _4472 = _4047;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4524 = S2_ALPHA_ARG1 & 15;
        vec4 _4521;
        if (_4524 == 0)
        {
            _4521 = _3170;
        }
        else
        {
            if (_4524 == 2)
            {
                _4521 = _3942;
            }
            else
            {
                if (_4524 == 3)
                {
                    _4521 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4521 = _4047;
                }
            }
        }
        int _4541 = S2_ALPHA_ARG2 & 15;
        vec4 _4538;
        if (_4541 == 0)
        {
            _4538 = _3170;
        }
        else
        {
            if (_4541 == 2)
            {
                _4538 = _3942;
            }
            else
            {
                if (_4541 == 3)
                {
                    _4538 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4538 = _4047;
                }
            }
        }
        vec4 _4555;
        if (S2_ALPHA_OP == 2)
        {
            _4555 = _4521;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _4555 = _4538;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _4555 = _4521 * _4538;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _4555 = (_4521 * _4538) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _4555 = _4521 + _4538;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _4555 = mix(_4538, _4521, vec4(_3942.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _4555 = mix(_4538, _4521, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _4555 = mix(_4538, _4521, vec4(_4047.w));
                                    }
                                    else
                                    {
                                        _4555 = _4047;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4047 = vec4(_4472.xyz, _4555.w);
    }
    if (STAGES > 3)
    {
        int _4618 = S3_COLOR_ARG1 & 15;
        vec4 _4615;
        if (_4618 == 0)
        {
            _4615 = _3170;
        }
        else
        {
            if (_4618 == 2)
            {
                _4615 = _4020;
            }
            else
            {
                if (_4618 == 3)
                {
                    _4615 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4615 = _4047;
                }
            }
        }
        int _4635 = S3_COLOR_ARG2 & 15;
        vec4 _4632;
        if (_4635 == 0)
        {
            _4632 = _3170;
        }
        else
        {
            if (_4635 == 2)
            {
                _4632 = _4020;
            }
            else
            {
                if (_4635 == 3)
                {
                    _4632 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4632 = _4047;
                }
            }
        }
        vec4 _4649;
        if (S3_COLOR_OP == 2)
        {
            _4649 = _4615;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _4649 = _4632;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _4649 = _4615 * _4632;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _4649 = (_4615 * _4632) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _4649 = _4615 + _4632;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _4649 = mix(_4632, _4615, vec4(_4020.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _4649 = mix(_4632, _4615, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _4649 = mix(_4632, _4615, vec4(_4047.w));
                                    }
                                    else
                                    {
                                        _4649 = _4047;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4701 = S3_ALPHA_ARG1 & 15;
        vec4 _4698;
        if (_4701 == 0)
        {
            _4698 = _3170;
        }
        else
        {
            if (_4701 == 2)
            {
                _4698 = _4020;
            }
            else
            {
                if (_4701 == 3)
                {
                    _4698 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4698 = _4047;
                }
            }
        }
        int _4718 = S3_ALPHA_ARG2 & 15;
        vec4 _4715;
        if (_4718 == 0)
        {
            _4715 = _3170;
        }
        else
        {
            if (_4718 == 2)
            {
                _4715 = _4020;
            }
            else
            {
                if (_4718 == 3)
                {
                    _4715 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4715 = _4047;
                }
            }
        }
        vec4 _4732;
        if (S3_ALPHA_OP == 2)
        {
            _4732 = _4698;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _4732 = _4715;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _4732 = _4698 * _4715;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _4732 = (_4698 * _4715) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _4732 = _4698 + _4715;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _4732 = mix(_4715, _4698, vec4(_4020.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _4732 = mix(_4715, _4698, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _4732 = mix(_4715, _4698, vec4(_4047.w));
                                    }
                                    else
                                    {
                                        _4732 = _4047;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4047 = vec4(_4649.xyz, _4732.w);
    }
    vec4 _9054 = _4047;
    vec4 _9055 = _4047;
    vec4 _9056 = _4047;
    if (lit)
    {
        vec4 _3367 = vec4(0.0, 0.0, 0.0, _3122);
        vec4 _4781;
        if (STAGES > 0)
        {
            int _4821 = S0_COLOR_ARG1 & 15;
            vec4 _4818;
            if (_4821 == 0)
            {
                _4818 = _3367;
            }
            else
            {
                if (_4821 == 2)
                {
                    _4818 = _3786;
                }
                else
                {
                    if (_4821 == 3)
                    {
                        _4818 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4818 = _3367;
                    }
                }
            }
            int _4838 = S0_COLOR_ARG2 & 15;
            vec4 _4835;
            if (_4838 == 0)
            {
                _4835 = _3367;
            }
            else
            {
                if (_4838 == 2)
                {
                    _4835 = _3786;
                }
                else
                {
                    if (_4838 == 3)
                    {
                        _4835 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4835 = _3367;
                    }
                }
            }
            vec4 _4852;
            if (S0_COLOR_OP == 2)
            {
                _4852 = _4818;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _4852 = _4835;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _4852 = _4818 * _4835;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _4852 = (_4818 * _4835) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _4852 = _4818 + _4835;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _4852 = mix(_4835, _4818, vec4(_3786.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _4852 = mix(_4835, _4818, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _4852 = mix(_4835, _4818, vec4(_3122));
                                        }
                                        else
                                        {
                                            _4852 = _3367;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4904 = S0_ALPHA_ARG1 & 15;
            vec4 _4901;
            if (_4904 == 0)
            {
                _4901 = _3367;
            }
            else
            {
                if (_4904 == 2)
                {
                    _4901 = _3786;
                }
                else
                {
                    if (_4904 == 3)
                    {
                        _4901 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4901 = _3367;
                    }
                }
            }
            int _4921 = S0_ALPHA_ARG2 & 15;
            vec4 _4918;
            if (_4921 == 0)
            {
                _4918 = _3367;
            }
            else
            {
                if (_4921 == 2)
                {
                    _4918 = _3786;
                }
                else
                {
                    if (_4921 == 3)
                    {
                        _4918 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4918 = _3367;
                    }
                }
            }
            vec4 _4935;
            if (S0_ALPHA_OP == 2)
            {
                _4935 = _4901;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _4935 = _4918;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _4935 = _4901 * _4918;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _4935 = (_4901 * _4918) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _4935 = _4901 + _4918;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _4935 = mix(_4918, _4901, vec4(_3786.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _4935 = mix(_4918, _4901, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _4935 = mix(_4918, _4901, vec4(_3122));
                                        }
                                        else
                                        {
                                            _4935 = _3367;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4781 = vec4(_4852.xyz, _4935.w);
        }
        else
        {
            _4781 = _3367;
        }
        if (STAGES > 1)
        {
            int _4998 = S1_COLOR_ARG1 & 15;
            vec4 _4995;
            if (_4998 == 0)
            {
                _4995 = _3367;
            }
            else
            {
                if (_4998 == 2)
                {
                    _4995 = _3864;
                }
                else
                {
                    if (_4998 == 3)
                    {
                        _4995 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4995 = _4781;
                    }
                }
            }
            int _5015 = S1_COLOR_ARG2 & 15;
            vec4 _5012;
            if (_5015 == 0)
            {
                _5012 = _3367;
            }
            else
            {
                if (_5015 == 2)
                {
                    _5012 = _3864;
                }
                else
                {
                    if (_5015 == 3)
                    {
                        _5012 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5012 = _4781;
                    }
                }
            }
            vec4 _5029;
            if (S1_COLOR_OP == 2)
            {
                _5029 = _4995;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _5029 = _5012;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _5029 = _4995 * _5012;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _5029 = (_4995 * _5012) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _5029 = _4995 + _5012;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _5029 = mix(_5012, _4995, vec4(_3864.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _5029 = mix(_5012, _4995, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _5029 = mix(_5012, _4995, vec4(_4781.w));
                                        }
                                        else
                                        {
                                            _5029 = _4781;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5081 = S1_ALPHA_ARG1 & 15;
            vec4 _5078;
            if (_5081 == 0)
            {
                _5078 = _3367;
            }
            else
            {
                if (_5081 == 2)
                {
                    _5078 = _3864;
                }
                else
                {
                    if (_5081 == 3)
                    {
                        _5078 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5078 = _4781;
                    }
                }
            }
            int _5098 = S1_ALPHA_ARG2 & 15;
            vec4 _5095;
            if (_5098 == 0)
            {
                _5095 = _3367;
            }
            else
            {
                if (_5098 == 2)
                {
                    _5095 = _3864;
                }
                else
                {
                    if (_5098 == 3)
                    {
                        _5095 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5095 = _4781;
                    }
                }
            }
            vec4 _5112;
            if (S1_ALPHA_OP == 2)
            {
                _5112 = _5078;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5112 = _5095;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5112 = _5078 * _5095;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5112 = (_5078 * _5095) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5112 = _5078 + _5095;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5112 = mix(_5095, _5078, vec4(_3864.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5112 = mix(_5095, _5078, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5112 = mix(_5095, _5078, vec4(_4781.w));
                                        }
                                        else
                                        {
                                            _5112 = _4781;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4781 = vec4(_5029.xyz, _5112.w);
        }
        if (STAGES > 2)
        {
            int _5175 = S2_COLOR_ARG1 & 15;
            vec4 _5172;
            if (_5175 == 0)
            {
                _5172 = _3367;
            }
            else
            {
                if (_5175 == 2)
                {
                    _5172 = _3942;
                }
                else
                {
                    if (_5175 == 3)
                    {
                        _5172 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5172 = _4781;
                    }
                }
            }
            int _5192 = S2_COLOR_ARG2 & 15;
            vec4 _5189;
            if (_5192 == 0)
            {
                _5189 = _3367;
            }
            else
            {
                if (_5192 == 2)
                {
                    _5189 = _3942;
                }
                else
                {
                    if (_5192 == 3)
                    {
                        _5189 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5189 = _4781;
                    }
                }
            }
            vec4 _5206;
            if (S2_COLOR_OP == 2)
            {
                _5206 = _5172;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _5206 = _5189;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _5206 = _5172 * _5189;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _5206 = (_5172 * _5189) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _5206 = _5172 + _5189;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _5206 = mix(_5189, _5172, vec4(_3942.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _5206 = mix(_5189, _5172, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _5206 = mix(_5189, _5172, vec4(_4781.w));
                                        }
                                        else
                                        {
                                            _5206 = _4781;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5258 = S2_ALPHA_ARG1 & 15;
            vec4 _5255;
            if (_5258 == 0)
            {
                _5255 = _3367;
            }
            else
            {
                if (_5258 == 2)
                {
                    _5255 = _3942;
                }
                else
                {
                    if (_5258 == 3)
                    {
                        _5255 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5255 = _4781;
                    }
                }
            }
            int _5275 = S2_ALPHA_ARG2 & 15;
            vec4 _5272;
            if (_5275 == 0)
            {
                _5272 = _3367;
            }
            else
            {
                if (_5275 == 2)
                {
                    _5272 = _3942;
                }
                else
                {
                    if (_5275 == 3)
                    {
                        _5272 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5272 = _4781;
                    }
                }
            }
            vec4 _5289;
            if (S2_ALPHA_OP == 2)
            {
                _5289 = _5255;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _5289 = _5272;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _5289 = _5255 * _5272;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _5289 = (_5255 * _5272) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _5289 = _5255 + _5272;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _5289 = mix(_5272, _5255, vec4(_3942.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _5289 = mix(_5272, _5255, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _5289 = mix(_5272, _5255, vec4(_4781.w));
                                        }
                                        else
                                        {
                                            _5289 = _4781;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4781 = vec4(_5206.xyz, _5289.w);
        }
        if (STAGES > 3)
        {
            int _5352 = S3_COLOR_ARG1 & 15;
            vec4 _5349;
            if (_5352 == 0)
            {
                _5349 = _3367;
            }
            else
            {
                if (_5352 == 2)
                {
                    _5349 = _4020;
                }
                else
                {
                    if (_5352 == 3)
                    {
                        _5349 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5349 = _4781;
                    }
                }
            }
            int _5369 = S3_COLOR_ARG2 & 15;
            vec4 _5366;
            if (_5369 == 0)
            {
                _5366 = _3367;
            }
            else
            {
                if (_5369 == 2)
                {
                    _5366 = _4020;
                }
                else
                {
                    if (_5369 == 3)
                    {
                        _5366 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5366 = _4781;
                    }
                }
            }
            vec4 _5383;
            if (S3_COLOR_OP == 2)
            {
                _5383 = _5349;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _5383 = _5366;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _5383 = _5349 * _5366;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _5383 = (_5349 * _5366) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _5383 = _5349 + _5366;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _5383 = mix(_5366, _5349, vec4(_4020.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _5383 = mix(_5366, _5349, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _5383 = mix(_5366, _5349, vec4(_4781.w));
                                        }
                                        else
                                        {
                                            _5383 = _4781;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5435 = S3_ALPHA_ARG1 & 15;
            vec4 _5432;
            if (_5435 == 0)
            {
                _5432 = _3367;
            }
            else
            {
                if (_5435 == 2)
                {
                    _5432 = _4020;
                }
                else
                {
                    if (_5435 == 3)
                    {
                        _5432 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5432 = _4781;
                    }
                }
            }
            int _5452 = S3_ALPHA_ARG2 & 15;
            vec4 _5449;
            if (_5452 == 0)
            {
                _5449 = _3367;
            }
            else
            {
                if (_5452 == 2)
                {
                    _5449 = _4020;
                }
                else
                {
                    if (_5452 == 3)
                    {
                        _5449 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5449 = _4781;
                    }
                }
            }
            vec4 _5466;
            if (S3_ALPHA_OP == 2)
            {
                _5466 = _5432;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _5466 = _5449;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _5466 = _5432 * _5449;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _5466 = (_5432 * _5449) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _5466 = _5432 + _5449;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _5466 = mix(_5449, _5432, vec4(_4020.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _5466 = mix(_5449, _5432, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _5466 = mix(_5449, _5432, vec4(_4781.w));
                                        }
                                        else
                                        {
                                            _5466 = _4781;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4781 = vec4(_5383.xyz, _5466.w);
        }
        _9055 = _4781;
        vec4 _5516;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _5516 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _3122);
                break;
            }
            _5516 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _3122);
            break;
        } while(false);
        vec4 _5560;
        if (STAGES > 0)
        {
            int _5600 = S0_COLOR_ARG1 & 15;
            vec4 _5597;
            if (_5600 == 0)
            {
                _5597 = _5516;
            }
            else
            {
                if (_5600 == 2)
                {
                    _5597 = _3786;
                }
                else
                {
                    if (_5600 == 3)
                    {
                        _5597 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5597 = _5516;
                    }
                }
            }
            int _5617 = S0_COLOR_ARG2 & 15;
            vec4 _5614;
            if (_5617 == 0)
            {
                _5614 = _5516;
            }
            else
            {
                if (_5617 == 2)
                {
                    _5614 = _3786;
                }
                else
                {
                    if (_5617 == 3)
                    {
                        _5614 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5614 = _5516;
                    }
                }
            }
            vec4 _5631;
            if (S0_COLOR_OP == 2)
            {
                _5631 = _5597;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _5631 = _5614;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _5631 = _5597 * _5614;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _5631 = (_5597 * _5614) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _5631 = _5597 + _5614;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _5631 = mix(_5614, _5597, vec4(_3786.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _5631 = mix(_5614, _5597, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _5631 = mix(_5614, _5597, vec4(_5516.w));
                                        }
                                        else
                                        {
                                            _5631 = _5516;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5683 = S0_ALPHA_ARG1 & 15;
            vec4 _5680;
            if (_5683 == 0)
            {
                _5680 = _5516;
            }
            else
            {
                if (_5683 == 2)
                {
                    _5680 = _3786;
                }
                else
                {
                    if (_5683 == 3)
                    {
                        _5680 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5680 = _5516;
                    }
                }
            }
            int _5700 = S0_ALPHA_ARG2 & 15;
            vec4 _5697;
            if (_5700 == 0)
            {
                _5697 = _5516;
            }
            else
            {
                if (_5700 == 2)
                {
                    _5697 = _3786;
                }
                else
                {
                    if (_5700 == 3)
                    {
                        _5697 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5697 = _5516;
                    }
                }
            }
            vec4 _5714;
            if (S0_ALPHA_OP == 2)
            {
                _5714 = _5680;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _5714 = _5697;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _5714 = _5680 * _5697;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _5714 = (_5680 * _5697) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _5714 = _5680 + _5697;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _5714 = mix(_5697, _5680, vec4(_3786.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _5714 = mix(_5697, _5680, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _5714 = mix(_5697, _5680, vec4(_5516.w));
                                        }
                                        else
                                        {
                                            _5714 = _5516;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5560 = vec4(_5631.xyz, _5714.w);
        }
        else
        {
            _5560 = _5516;
        }
        if (STAGES > 1)
        {
            int _5777 = S1_COLOR_ARG1 & 15;
            vec4 _5774;
            if (_5777 == 0)
            {
                _5774 = _5516;
            }
            else
            {
                if (_5777 == 2)
                {
                    _5774 = _3864;
                }
                else
                {
                    if (_5777 == 3)
                    {
                        _5774 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5774 = _5560;
                    }
                }
            }
            int _5794 = S1_COLOR_ARG2 & 15;
            vec4 _5791;
            if (_5794 == 0)
            {
                _5791 = _5516;
            }
            else
            {
                if (_5794 == 2)
                {
                    _5791 = _3864;
                }
                else
                {
                    if (_5794 == 3)
                    {
                        _5791 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5791 = _5560;
                    }
                }
            }
            vec4 _5808;
            if (S1_COLOR_OP == 2)
            {
                _5808 = _5774;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _5808 = _5791;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _5808 = _5774 * _5791;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _5808 = (_5774 * _5791) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _5808 = _5774 + _5791;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _5808 = mix(_5791, _5774, vec4(_3864.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _5808 = mix(_5791, _5774, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _5808 = mix(_5791, _5774, vec4(_5560.w));
                                        }
                                        else
                                        {
                                            _5808 = _5560;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5860 = S1_ALPHA_ARG1 & 15;
            vec4 _5857;
            if (_5860 == 0)
            {
                _5857 = _5516;
            }
            else
            {
                if (_5860 == 2)
                {
                    _5857 = _3864;
                }
                else
                {
                    if (_5860 == 3)
                    {
                        _5857 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5857 = _5560;
                    }
                }
            }
            int _5877 = S1_ALPHA_ARG2 & 15;
            vec4 _5874;
            if (_5877 == 0)
            {
                _5874 = _5516;
            }
            else
            {
                if (_5877 == 2)
                {
                    _5874 = _3864;
                }
                else
                {
                    if (_5877 == 3)
                    {
                        _5874 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5874 = _5560;
                    }
                }
            }
            vec4 _5891;
            if (S1_ALPHA_OP == 2)
            {
                _5891 = _5857;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5891 = _5874;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5891 = _5857 * _5874;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5891 = (_5857 * _5874) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5891 = _5857 + _5874;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5891 = mix(_5874, _5857, vec4(_3864.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5891 = mix(_5874, _5857, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5891 = mix(_5874, _5857, vec4(_5560.w));
                                        }
                                        else
                                        {
                                            _5891 = _5560;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5560 = vec4(_5808.xyz, _5891.w);
        }
        if (STAGES > 2)
        {
            int _5954 = S2_COLOR_ARG1 & 15;
            vec4 _5951;
            if (_5954 == 0)
            {
                _5951 = _5516;
            }
            else
            {
                if (_5954 == 2)
                {
                    _5951 = _3942;
                }
                else
                {
                    if (_5954 == 3)
                    {
                        _5951 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5951 = _5560;
                    }
                }
            }
            int _5971 = S2_COLOR_ARG2 & 15;
            vec4 _5968;
            if (_5971 == 0)
            {
                _5968 = _5516;
            }
            else
            {
                if (_5971 == 2)
                {
                    _5968 = _3942;
                }
                else
                {
                    if (_5971 == 3)
                    {
                        _5968 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5968 = _5560;
                    }
                }
            }
            vec4 _5985;
            if (S2_COLOR_OP == 2)
            {
                _5985 = _5951;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _5985 = _5968;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _5985 = _5951 * _5968;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _5985 = (_5951 * _5968) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _5985 = _5951 + _5968;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _5985 = mix(_5968, _5951, vec4(_3942.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _5985 = mix(_5968, _5951, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _5985 = mix(_5968, _5951, vec4(_5560.w));
                                        }
                                        else
                                        {
                                            _5985 = _5560;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _6037 = S2_ALPHA_ARG1 & 15;
            vec4 _6034;
            if (_6037 == 0)
            {
                _6034 = _5516;
            }
            else
            {
                if (_6037 == 2)
                {
                    _6034 = _3942;
                }
                else
                {
                    if (_6037 == 3)
                    {
                        _6034 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6034 = _5560;
                    }
                }
            }
            int _6054 = S2_ALPHA_ARG2 & 15;
            vec4 _6051;
            if (_6054 == 0)
            {
                _6051 = _5516;
            }
            else
            {
                if (_6054 == 2)
                {
                    _6051 = _3942;
                }
                else
                {
                    if (_6054 == 3)
                    {
                        _6051 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6051 = _5560;
                    }
                }
            }
            vec4 _6068;
            if (S2_ALPHA_OP == 2)
            {
                _6068 = _6034;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _6068 = _6051;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _6068 = _6034 * _6051;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _6068 = (_6034 * _6051) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _6068 = _6034 + _6051;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _6068 = mix(_6051, _6034, vec4(_3942.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _6068 = mix(_6051, _6034, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _6068 = mix(_6051, _6034, vec4(_5560.w));
                                        }
                                        else
                                        {
                                            _6068 = _5560;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5560 = vec4(_5985.xyz, _6068.w);
        }
        if (STAGES > 3)
        {
            int _6131 = S3_COLOR_ARG1 & 15;
            vec4 _6128;
            if (_6131 == 0)
            {
                _6128 = _5516;
            }
            else
            {
                if (_6131 == 2)
                {
                    _6128 = _4020;
                }
                else
                {
                    if (_6131 == 3)
                    {
                        _6128 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6128 = _5560;
                    }
                }
            }
            int _6148 = S3_COLOR_ARG2 & 15;
            vec4 _6145;
            if (_6148 == 0)
            {
                _6145 = _5516;
            }
            else
            {
                if (_6148 == 2)
                {
                    _6145 = _4020;
                }
                else
                {
                    if (_6148 == 3)
                    {
                        _6145 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6145 = _5560;
                    }
                }
            }
            vec4 _6162;
            if (S3_COLOR_OP == 2)
            {
                _6162 = _6128;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _6162 = _6145;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _6162 = _6128 * _6145;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _6162 = (_6128 * _6145) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _6162 = _6128 + _6145;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _6162 = mix(_6145, _6128, vec4(_4020.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _6162 = mix(_6145, _6128, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _6162 = mix(_6145, _6128, vec4(_5560.w));
                                        }
                                        else
                                        {
                                            _6162 = _5560;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _6214 = S3_ALPHA_ARG1 & 15;
            vec4 _6211;
            if (_6214 == 0)
            {
                _6211 = _5516;
            }
            else
            {
                if (_6214 == 2)
                {
                    _6211 = _4020;
                }
                else
                {
                    if (_6214 == 3)
                    {
                        _6211 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6211 = _5560;
                    }
                }
            }
            int _6231 = S3_ALPHA_ARG2 & 15;
            vec4 _6228;
            if (_6231 == 0)
            {
                _6228 = _5516;
            }
            else
            {
                if (_6231 == 2)
                {
                    _6228 = _4020;
                }
                else
                {
                    if (_6231 == 3)
                    {
                        _6228 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6228 = _5560;
                    }
                }
            }
            vec4 _6245;
            if (S3_ALPHA_OP == 2)
            {
                _6245 = _6211;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _6245 = _6228;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _6245 = _6211 * _6228;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _6245 = (_6211 * _6228) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _6245 = _6211 + _6228;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _6245 = mix(_6228, _6211, vec4(_4020.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _6245 = mix(_6228, _6211, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _6245 = mix(_6228, _6211, vec4(_5560.w));
                                        }
                                        else
                                        {
                                            _6245 = _5560;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5560 = vec4(_6162.xyz, _6245.w);
        }
        _9056 = _5560;
    }
    if (ALPHA_TEST != 0)
    {
        if (_9054.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _9061 = _9054;
    vec4 _9062 = _9055;
    vec4 _9063 = _9056;
    vec4 _6295;
    do
    {
        float _6508;
        if (vView.w != 0.0)
        {
            _6508 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _6508 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _6533 = clamp(_9061.xyz, vec3(0.0), vec3(1.0));
            vec3 _6317 = _6533 * clamp(_9061.w, 0.0, 1.0);
            vec3 _6539 = abs(_6317);
            vec3 _6541 = _6539 * vec3(0.077399380505084991455078125);
            vec3 _6546 = pow((_6539 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6534;
            if (_6539.x <= 0.040449999272823333740234375)
            {
                _6534 = _6541.x;
            }
            else
            {
                _6534 = _6546.x;
            }
            float _6535;
            if (_6539.y <= 0.040449999272823333740234375)
            {
                _6535 = _6541.y;
            }
            else
            {
                _6535 = _6546.y;
            }
            float _6536;
            if (_6539.z <= 0.040449999272823333740234375)
            {
                _6536 = _6541.z;
            }
            else
            {
                _6536 = _6546.z;
            }
            vec3 _6581 = abs(_6533);
            vec3 _6583 = _6581 * vec3(0.077399380505084991455078125);
            vec3 _6588 = pow((_6581 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6576;
            if (_6581.x <= 0.040449999272823333740234375)
            {
                _6576 = _6583.x;
            }
            else
            {
                _6576 = _6588.x;
            }
            float _6577;
            if (_6581.y <= 0.040449999272823333740234375)
            {
                _6577 = _6583.y;
            }
            else
            {
                _6577 = _6588.y;
            }
            float _6578;
            if (_6581.z <= 0.040449999272823333740234375)
            {
                _6578 = _6583.z;
            }
            else
            {
                _6578 = _6588.z;
            }
            _6295 = vec4(min((vec3(ivec3(sign(_6317))) * vec3(_6534, _6535, _6536)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_6533))) * vec3(_6576, _6577, _6578)) * _6508, 1.0);
            break;
        }
        vec3 _6620 = clamp(_9061.xyz, vec3(0.0), vec3(1.0));
        vec3 _6626 = abs(_6620);
        vec3 _6628 = _6626 * vec3(0.077399380505084991455078125);
        vec3 _6633 = pow((_6626 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _6621;
        if (_6626.x <= 0.040449999272823333740234375)
        {
            _6621 = _6628.x;
        }
        else
        {
            _6621 = _6633.x;
        }
        float _6622;
        if (_6626.y <= 0.040449999272823333740234375)
        {
            _6622 = _6628.y;
        }
        else
        {
            _6622 = _6633.y;
        }
        float _6623;
        if (_6626.z <= 0.040449999272823333740234375)
        {
            _6623 = _6628.z;
        }
        else
        {
            _6623 = _6633.z;
        }
        vec3 _6662 = vec3(ivec3(sign(_6620))) * vec3(_6621, _6622, _6623);
        vec3 _6296;
        if ((SceneObject_1.gObjectFlags.x & 262144) != 0)
        {
            vec3 _6348 = min(SceneLights_1.gInterior.xyz + (SceneLights_1.gInteriorSun.xyz * texelFetch(tex4, ivec2(0), 0).x), vec3(1.0));
            if ((SceneObject_1.gObjectFlags.x & 2) != 0)
            {
                vec3 _6710 = clamp(_9063.xyz, vec3(0.0), vec3(1.0));
                vec3 _6716 = abs(_6710);
                vec3 _6718 = _6716 * vec3(0.077399380505084991455078125);
                vec3 _6723 = pow((_6716 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _6711;
                if (_6716.x <= 0.040449999272823333740234375)
                {
                    _6711 = _6718.x;
                }
                else
                {
                    _6711 = _6723.x;
                }
                float _6712;
                if (_6716.y <= 0.040449999272823333740234375)
                {
                    _6712 = _6718.y;
                }
                else
                {
                    _6712 = _6723.y;
                }
                float _6713;
                if (_6716.z <= 0.040449999272823333740234375)
                {
                    _6713 = _6718.z;
                }
                else
                {
                    _6713 = _6723.z;
                }
                vec3 _6755 = clamp(_9062.xyz, vec3(0.0), vec3(1.0));
                vec3 _6761 = abs(_6755);
                vec3 _6763 = _6761 * vec3(0.077399380505084991455078125);
                vec3 _6768 = pow((_6761 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _6756;
                if (_6761.x <= 0.040449999272823333740234375)
                {
                    _6756 = _6763.x;
                }
                else
                {
                    _6756 = _6768.x;
                }
                float _6757;
                if (_6761.y <= 0.040449999272823333740234375)
                {
                    _6757 = _6763.y;
                }
                else
                {
                    _6757 = _6768.y;
                }
                float _6758;
                if (_6761.z <= 0.040449999272823333740234375)
                {
                    _6758 = _6763.z;
                }
                else
                {
                    _6758 = _6768.z;
                }
                _6296 = ((vec3(ivec3(sign(_6710))) * vec3(_6711, _6712, _6713)) * SceneLights_1.gInterior.w) + (max(_6662 - (vec3(ivec3(sign(_6755))) * vec3(_6756, _6757, _6758)), vec3(0.0)) * _6348);
            }
            else
            {
                vec3 _6665 = clamp(SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0));
                vec3 _6671 = abs(_6665);
                vec3 _6673 = _6671 * vec3(0.077399380505084991455078125);
                vec3 _6678 = pow((_6671 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _6666;
                if (_6671.x <= 0.040449999272823333740234375)
                {
                    _6666 = _6673.x;
                }
                else
                {
                    _6666 = _6678.x;
                }
                float _6667;
                if (_6671.y <= 0.040449999272823333740234375)
                {
                    _6667 = _6673.y;
                }
                else
                {
                    _6667 = _6678.y;
                }
                float _6668;
                if (_6671.z <= 0.040449999272823333740234375)
                {
                    _6668 = _6673.z;
                }
                else
                {
                    _6668 = _6678.z;
                }
                _6296 = _6662 * (((vec3(ivec3(sign(_6665))) * vec3(_6666, _6667, _6668)) * SceneLights_1.gInterior.w) + _6348);
            }
            vec3 _6803 = abs(SceneEnvironment_1.gFogColor.xyz);
            vec3 _6805 = _6803 * vec3(0.077399380505084991455078125);
            vec3 _6810 = pow((_6803 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6798;
            if (_6803.x <= 0.040449999272823333740234375)
            {
                _6798 = _6805.x;
            }
            else
            {
                _6798 = _6810.x;
            }
            float _6799;
            if (_6803.y <= 0.040449999272823333740234375)
            {
                _6799 = _6805.y;
            }
            else
            {
                _6799 = _6810.y;
            }
            float _6800;
            if (_6803.z <= 0.040449999272823333740234375)
            {
                _6800 = _6805.z;
            }
            else
            {
                _6800 = _6810.z;
            }
            _6295 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_6798, _6799, _6800), _6296, vec3(_6508)), _9061.w);
            break;
        }
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _6842 = clamp(_9062.xyz, vec3(0.0), vec3(1.0));
            vec3 _6848 = abs(_6842);
            vec3 _6850 = _6848 * vec3(0.077399380505084991455078125);
            vec3 _6855 = pow((_6848 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6843;
            if (_6848.x <= 0.040449999272823333740234375)
            {
                _6843 = _6850.x;
            }
            else
            {
                _6843 = _6855.x;
            }
            float _6844;
            if (_6848.y <= 0.040449999272823333740234375)
            {
                _6844 = _6850.y;
            }
            else
            {
                _6844 = _6855.y;
            }
            float _6845;
            if (_6848.z <= 0.040449999272823333740234375)
            {
                _6845 = _6850.z;
            }
            else
            {
                _6845 = _6855.z;
            }
            vec3 _6884 = vec3(ivec3(sign(_6842))) * vec3(_6843, _6844, _6845);
            vec3 _6402 = normalize(-vView.xyz);
            float _6406 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _6297 = vec3(0.0);
            vec3 _6298 = vec3(0.0);
            vec3 _6414 = (vView.xyz * SceneLights_1.gLateParams.z) + (_3086 * SceneLights_1.gLateParams.w);
            float _6299 = 1.0;
            int _6300 = 0;
            vec3 _6887 = clamp(_9063.xyz, vec3(0.0), vec3(1.0));
            vec3 _6893 = abs(_6887);
            vec3 _6895 = _6893 * vec3(0.077399380505084991455078125);
            vec3 _6900 = pow((_6893 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6888;
            if (_6893.x <= 0.040449999272823333740234375)
            {
                _6888 = _6895.x;
            }
            else
            {
                _6888 = _6900.x;
            }
            float _6889;
            if (_6893.y <= 0.040449999272823333740234375)
            {
                _6889 = _6895.y;
            }
            else
            {
                _6889 = _6900.y;
            }
            float _6890;
            if (_6893.z <= 0.040449999272823333740234375)
            {
                _6890 = _6895.z;
            }
            else
            {
                _6890 = _6900.z;
            }
            vec3 _6929 = vec3(ivec3(sign(_6887))) * vec3(_6888, _6889, _6890);
            float _6301;
            float _6944;
            bool _6948;
            float _6949;
            float _7099;
            bool _7100;
            float _7129;
            bool _7142;
            bool _7144;
            float _7145;
            float _7237;
            bool _7256;
            int _7257;
            float _7258;
            float _7343;
            bool _7344;
            float _7388;
            bool _7389;
            float _7418;
            bool _7459;
            int _7460;
            float _7461;
            float _7546;
            bool _7547;
            float _7591;
            bool _7592;
            float _7621;
            float _7663;
            float _7680;
            bool _7681;
            float _7781;
            float _7803;
            float _7825;
            float _7847;
            float _7869;
            vec4 _7890;
            vec4 _7891;
            vec4 _7892;
            vec4 _7893;
            float _8092;
            float _8166;
            float _8188;
            float _8210;
            float _8227;
            bool _8228;
            float _8328;
            float _8350;
            float _8372;
            float _8394;
            float _8416;
            vec4 _8437;
            vec4 _8438;
            vec4 _8439;
            vec4 _8440;
            float _8639;
            float _8713;
            float _8735;
            float _8757;
            float _8758;
            vec3 _8759;
            vec2 _8975;
            float _8976;
            int _8977;
            float _8978;
            float _8979;
            vec2 _9002;
            float _9003;
            int _9004;
            float _9005;
            float _9006;
            vec4 _9071;
            float _9072;
            float _9073;
            vec4 _9092;
            float _9093;
            float _9094;
            for (;;)
            {
                if (!(_6300 < 10))
                {
                    break;
                }
                if (_6300 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_6300].shadow.x > 0.5)
                {
                    do
                    {
                        int _6957 = int(SceneLights_1.gObjectLights.data[_6300].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_6300].shadow.y <= 0.0)
                        {
                            _6944 = 1.0;
                            break;
                        }
                        float _6947 = 0.0;
                        if (_6957 == 16)
                        {
                            _7141 = false;
                            do
                            {
                                int _7153 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _6947 = 0.0;
                                int _7143 = 0;
                                for (;;)
                                {
                                    bool _7161_ladder_break = false;
                                    do
                                    {
                                        if (!(_7143 < 4))
                                        {
                                            _7161_ladder_break = true;
                                            break;
                                        }
                                        if (_7143 >= _7153)
                                        {
                                            _7161_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _7237 = length(_6414 - DeferredShadows_1.gCascadeCenter.data[_7143].xyz);
                                        }
                                        else
                                        {
                                            _7237 = _6414.z;
                                        }
                                        if (_7237 > DeferredShadows_1.gCascadeSplit[_7143])
                                        {
                                            _7144 = true;
                                        }
                                        else
                                        {
                                            int _7265 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _7344 = true;
                                                }
                                                else
                                                {
                                                    _7344 = DeferredShadows_1.gCascadeTexel[_7143] <= 0.0;
                                                }
                                                if (_7344)
                                                {
                                                    _7343 = 1.0;
                                                    break;
                                                }
                                                _7343 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_7143]);
                                                break;
                                            } while(false);
                                            if (_7265 >= 3)
                                            {
                                                _7256 = _7265 <= 5;
                                            }
                                            else
                                            {
                                                _7256 = false;
                                            }
                                            if (_7256)
                                            {
                                                _7257 = clamp(int(floor((((float(3 + (2 * (_7265 - 3))) * _7343) - 1.0) * 0.5) + 0.5)), 1, _7265 + (-2)) + 2;
                                                _7258 = 1.0;
                                            }
                                            else
                                            {
                                                _7257 = _7265;
                                                _7258 = _7343;
                                            }
                                            do
                                            {
                                                if (_7257 == 1)
                                                {
                                                    _7388 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_7257 == 2)
                                                {
                                                    _7389 = true;
                                                }
                                                else
                                                {
                                                    _7389 = _7257 == 6;
                                                }
                                                if (_7389)
                                                {
                                                    _7388 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_7257 >= 3)
                                                {
                                                    _7389 = _7257 <= 5;
                                                }
                                                else
                                                {
                                                    _7389 = false;
                                                }
                                                if (_7389)
                                                {
                                                    _7388 = float(_7257 - 3) + 1.5;
                                                    break;
                                                }
                                                _7388 = 0.0;
                                                break;
                                            } while(false);
                                            float _7281 = _7258;
                                            float _7282 = _7388 * _7281;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _7418 = max(1.0, _7282);
                                            }
                                            else
                                            {
                                                _7418 = 1.0;
                                            }
                                            vec3 _7290 = _6414 + (_3086 * ((SceneLights_1.gObjectLights.data[_6300].shadow.z * _7418) * DeferredShadows_1.gCascadeTexel[_7143]));
                                            int _7432 = _7143 * 4;
                                            vec3 _7458 = (((DeferredShadows_1.gCascadeMatrix.data[_7432].xyz * _7290.x) + (DeferredShadows_1.gCascadeMatrix.data[_7432 + 1].xyz * _7290.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7432 + 2].xyz * _7290.z)) + DeferredShadows_1.gCascadeMatrix.data[_7432 + 3].xyz;
                                            float _7296 = (_7282 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _7297 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _7299 = 1.0 - _7297;
                                            float _7302 = _7458.z;
                                            _9071 = vec4(_7297, _7297, _7299, _7299);
                                            _9072 = float(_7143);
                                            _9073 = _7302;
                                            _8975 = _7458.xy;
                                            _8976 = DeferredShadows_1.gCascadeParams.z * _7258;
                                            _8977 = _7257;
                                            _8978 = DeferredShadows_1.gCascadePcf.y;
                                            if (_7302 >= 1.0)
                                            {
                                                _7258 = 1.0;
                                            }
                                            else
                                            {
                                                _7258 = -1.0;
                                            }
                                            _8979 = _7258;
                                            float _7320 = _7458.x;
                                            if (_7320 < _7296)
                                            {
                                                _7256 = true;
                                            }
                                            else
                                            {
                                                _7256 = _7458.y < _7296;
                                            }
                                            if (_7256)
                                            {
                                                _7256 = true;
                                            }
                                            else
                                            {
                                                _7256 = _7320 > (1.0 - _7296);
                                            }
                                            if (_7256)
                                            {
                                                _7256 = true;
                                            }
                                            else
                                            {
                                                _7256 = _7458.y > (1.0 - _7296);
                                            }
                                            _7144 = !(!_7256);
                                        }
                                        if (_7144)
                                        {
                                            break;
                                        }
                                        _9092 = _9071;
                                        _9093 = _9072;
                                        _9094 = _9073;
                                        _9002 = _8975;
                                        _9003 = _8976;
                                        _9004 = _8977;
                                        _9005 = _8978;
                                        _9006 = _8979;
                                        if (_7143 > 0)
                                        {
                                            _7145 = DeferredShadows_1.gCascadeSplit[_7143 - 1];
                                        }
                                        else
                                        {
                                            _7145 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _7202 = (DeferredShadows_1.gCascadeSplit[_7143] - _7145) * DeferredShadows_1.gCascadeParams.y;
                                        if (_7202 > 0.0)
                                        {
                                            _7145 = clamp((_7237 - (DeferredShadows_1.gCascadeSplit[_7143] - _7202)) / _7202, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _7145 = 0.0;
                                        }
                                        _6947 = _7145;
                                        if (_7145 > 0.0)
                                        {
                                            if ((_7143 + 1) >= _7153)
                                            {
                                                _9006 = 1.0;
                                            }
                                            else
                                            {
                                                int _7219 = _7143 + 1;
                                                int _7468 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _7547 = true;
                                                    }
                                                    else
                                                    {
                                                        _7547 = DeferredShadows_1.gCascadeTexel[_7219] <= 0.0;
                                                    }
                                                    if (_7547)
                                                    {
                                                        _7546 = 1.0;
                                                        break;
                                                    }
                                                    _7546 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_7219]);
                                                    break;
                                                } while(false);
                                                if (_7468 >= 3)
                                                {
                                                    _7459 = _7468 <= 5;
                                                }
                                                else
                                                {
                                                    _7459 = false;
                                                }
                                                if (_7459)
                                                {
                                                    _7460 = clamp(int(floor((((float(3 + (2 * (_7468 - 3))) * _7546) - 1.0) * 0.5) + 0.5)), 1, _7468 + (-2)) + 2;
                                                    _7461 = 1.0;
                                                }
                                                else
                                                {
                                                    _7460 = _7468;
                                                    _7461 = _7546;
                                                }
                                                do
                                                {
                                                    if (_7460 == 1)
                                                    {
                                                        _7591 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_7460 == 2)
                                                    {
                                                        _7592 = true;
                                                    }
                                                    else
                                                    {
                                                        _7592 = _7460 == 6;
                                                    }
                                                    if (_7592)
                                                    {
                                                        _7591 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_7460 >= 3)
                                                    {
                                                        _7592 = _7460 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _7592 = false;
                                                    }
                                                    if (_7592)
                                                    {
                                                        _7591 = float(_7460 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _7591 = 0.0;
                                                    break;
                                                } while(false);
                                                float _7484 = _7461;
                                                float _7485 = _7591 * _7484;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _7621 = max(1.0, _7485);
                                                }
                                                else
                                                {
                                                    _7621 = 1.0;
                                                }
                                                vec3 _7493 = _6414 + (_3086 * ((SceneLights_1.gObjectLights.data[_6300].shadow.z * _7621) * DeferredShadows_1.gCascadeTexel[_7219]));
                                                int _7635 = _7219 * 4;
                                                vec3 _7661 = (((DeferredShadows_1.gCascadeMatrix.data[_7635].xyz * _7493.x) + (DeferredShadows_1.gCascadeMatrix.data[_7635 + 1].xyz * _7493.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7635 + 2].xyz * _7493.z)) + DeferredShadows_1.gCascadeMatrix.data[_7635 + 3].xyz;
                                                float _7499 = (_7485 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _7500 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _7502 = 1.0 - _7500;
                                                float _7505 = _7661.z;
                                                _9092 = vec4(_7500, _7500, _7502, _7502);
                                                _9093 = float(_7219);
                                                _9094 = _7505;
                                                _9002 = _7661.xy;
                                                _9003 = DeferredShadows_1.gCascadeParams.z * _7461;
                                                _9004 = _7460;
                                                _9005 = DeferredShadows_1.gCascadePcf.y;
                                                if (_7505 >= 1.0)
                                                {
                                                    _7461 = 1.0;
                                                }
                                                else
                                                {
                                                    _7461 = -1.0;
                                                }
                                                _9006 = _7461;
                                                float _7523 = _7661.x;
                                                if (_7523 < _7499)
                                                {
                                                    _7459 = true;
                                                }
                                                else
                                                {
                                                    _7459 = _7661.y < _7499;
                                                }
                                                if (_7459)
                                                {
                                                    _7459 = true;
                                                }
                                                else
                                                {
                                                    _7459 = _7523 > (1.0 - _7499);
                                                }
                                                if (_7459)
                                                {
                                                    _7459 = true;
                                                }
                                                else
                                                {
                                                    _7459 = _7661.y > (1.0 - _7499);
                                                }
                                                if (!(!_7459))
                                                {
                                                    _6947 = 0.0;
                                                }
                                            }
                                        }
                                        _7141 = true;
                                        _7142 = true;
                                        _7161_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_7161_ladder_break)
                                    {
                                        break;
                                    }
                                    _7143++;
                                    continue;
                                }
                                if (_7141)
                                {
                                    break;
                                }
                                _7141 = true;
                                _7142 = false;
                                break;
                            } while(false);
                            if (!_7142)
                            {
                                _6944 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_6957 < 0)
                            {
                                _6948 = true;
                            }
                            else
                            {
                                _6948 = _6957 >= 16;
                            }
                            if (_6948)
                            {
                                _6944 = 1.0;
                                break;
                            }
                            int _6976 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_6976 == 1)
                                {
                                    _7099 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_6976 == 2)
                                {
                                    _7100 = true;
                                }
                                else
                                {
                                    _7100 = _6976 == 6;
                                }
                                if (_7100)
                                {
                                    _7099 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_6976 >= 3)
                                {
                                    _7100 = _6976 <= 5;
                                }
                                else
                                {
                                    _7100 = false;
                                }
                                if (_7100)
                                {
                                    _7099 = float(_6976 - 3) + 1.5;
                                    break;
                                }
                                _7099 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _7129 = max(1.0, _7099);
                            }
                            else
                            {
                                _7129 = 1.0;
                            }
                            vec3 _6989 = _6414 + (_3086 * ((SceneLights_1.gObjectLights.data[_6300].shadow.z * _7129) * length(SceneLights_1.gObjectLights.data[_6300].position.xyz - _6414)));
                            int _6990 = _6957 * 4;
                            vec4 _7012 = (((DeferredShadows_1.gShadowMatrix.data[_6990] * _6989.x) + (DeferredShadows_1.gShadowMatrix.data[_6990 + 1] * _6989.y)) + (DeferredShadows_1.gShadowMatrix.data[_6990 + 2] * _6989.z)) + DeferredShadows_1.gShadowMatrix.data[_6990 + 3];
                            float _7013 = _7012.w;
                            if (_7013 <= 0.0)
                            {
                                _6944 = 1.0;
                                break;
                            }
                            vec3 _7019 = _7012.xyz / vec3(_7013);
                            float _7024 = _7019.z;
                            if (_7024 >= 1.0)
                            {
                                _6948 = true;
                            }
                            else
                            {
                                _6948 = _7019.x < DeferredShadows_1.gShadowRect.data[_6957].x;
                            }
                            if (_6948)
                            {
                                _6948 = true;
                            }
                            else
                            {
                                _6948 = _7019.y < DeferredShadows_1.gShadowRect.data[_6957].y;
                            }
                            if (_6948)
                            {
                                _6948 = true;
                            }
                            else
                            {
                                _6948 = _7019.x > DeferredShadows_1.gShadowRect.data[_6957].z;
                            }
                            if (_6948)
                            {
                                _6948 = true;
                            }
                            else
                            {
                                _6948 = _7019.y > DeferredShadows_1.gShadowRect.data[_6957].w;
                            }
                            if (_6948)
                            {
                                _6944 = 1.0;
                                break;
                            }
                            float _7058 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _7066 = vec4(DeferredShadows_1.gShadowRect.data[_6957].xy + vec2(_7058), DeferredShadows_1.gShadowRect.data[_6957].zw - vec2(_7058));
                            _9071 = _7066;
                            _9072 = -1.0;
                            _9073 = _7024;
                            vec2 _7069 = _7019.xy;
                            _8975 = _7069;
                            _8976 = DeferredShadows_1.gShadowParams.x;
                            _8977 = _6976;
                            _8978 = DeferredShadows_1.gShadowParams.z;
                            _8979 = -1.0;
                            _9092 = _7066;
                            _9093 = -1.0;
                            _9094 = _7024;
                            _9002 = _7069;
                            _9003 = DeferredShadows_1.gShadowParams.x;
                            _9004 = _6976;
                            _9005 = DeferredShadows_1.gShadowParams.z;
                            _9006 = -1.0;
                        }
                        do
                        {
                            if (_8979 >= 0.0)
                            {
                                _7663 = _8979;
                                break;
                            }
                            do
                            {
                                if (_8977 == 1)
                                {
                                    float _7690 = _8978 * _8976;
                                    float _7691 = _7690 * 0.5;
                                    float _7692 = _7690 * (-0.5);
                                    do
                                    {
                                        vec2 _7788 = clamp(_8975 + vec2(_7692), _9071.xy, _9071.zw);
                                        if (_9072 < 0.0)
                                        {
                                            _7781 = texture(tex8, vec3(_7788, _9073));
                                            break;
                                        }
                                        _7781 = texture(tex9, vec4(vec3(_7788, _9072), _9073));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7810 = clamp(_8975 + vec2(_7691, _7692), _9071.xy, _9071.zw);
                                        if (_9072 < 0.0)
                                        {
                                            _7803 = texture(tex8, vec3(_7810, _9073));
                                            break;
                                        }
                                        _7803 = texture(tex9, vec4(vec3(_7810, _9072), _9073));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7832 = clamp(_8975 + vec2(_7692, _7691), _9071.xy, _9071.zw);
                                        if (_9072 < 0.0)
                                        {
                                            _7825 = texture(tex8, vec3(_7832, _9073));
                                            break;
                                        }
                                        _7825 = texture(tex9, vec4(vec3(_7832, _9072), _9073));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7854 = clamp(_8975 + vec2(_7691), _9071.xy, _9071.zw);
                                        if (_9072 < 0.0)
                                        {
                                            _7847 = texture(tex8, vec3(_7854, _9073));
                                            break;
                                        }
                                        _7847 = texture(tex9, vec4(vec3(_7854, _9072), _9073));
                                        break;
                                    } while(false);
                                    _7680 = (((_7781 + _7803) + _7825) + _7847) * 0.25;
                                    break;
                                }
                                if (_8977 == 2)
                                {
                                    int _7682 = -1;
                                    float _7683 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7682 <= 1))
                                        {
                                            break;
                                        }
                                        int _7684 = -1;
                                        for (;;)
                                        {
                                            if (!(_7684 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _7876 = clamp(_8975 + (vec2(float(_7684), float(_7682)) * (_8978 * _8976)), _9071.xy, _9071.zw);
                                                if (_9072 < 0.0)
                                                {
                                                    _7869 = texture(tex8, vec3(_7876, _9073));
                                                    break;
                                                }
                                                _7869 = texture(tex9, vec4(vec3(_7876, _9072), _9073));
                                                break;
                                            } while(false);
                                            _7684++;
                                            _7683 += _7869;
                                            continue;
                                        }
                                        _7682++;
                                        continue;
                                    }
                                    _7680 = _7683 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_8977 >= 3)
                                {
                                    _7681 = _8977 <= 5;
                                }
                                else
                                {
                                    _7681 = false;
                                }
                                if (_7681)
                                {
                                    int _7763 = 3 + (2 * (_8977 - 3));
                                    vec2 _7902 = (_8975 / vec2(_8976)) + vec2(0.5);
                                    vec2 _7903 = floor(_7902);
                                    vec2 _7904 = _7902 - _7903;
                                    vec2 _7907 = (_7903 - vec2(0.5)) * _8976;
                                    float _7908 = _7904.x;
                                    if (_7763 == 3)
                                    {
                                        float _8023 = 2.0 * _7908;
                                        float _8024 = 3.0 - _8023;
                                        float _8025 = 1.0 + _8023;
                                        _7890 = vec4(_8024, _8025, 0.0, 0.0);
                                        _7891 = vec4(((2.0 - _7908) / _8024) - 1.0, (_7908 / _8025) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7763 == 5)
                                        {
                                            float _8008 = 3.0 * _7908;
                                            float _8009 = 4.0 - _8008;
                                            float _8010 = 1.0 + _8008;
                                            _7890 = vec4(_8009, 7.0, _8010, 0.0);
                                            _7891 = vec4(((3.0 - (2.0 * _7908)) / _8009) - 2.0, (3.0 + _7908) * 0.14285714924335479736328125, (_7908 / _8010) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _7982 = 5.0 * _7908;
                                            float _7983 = _7982 - 6.0;
                                            float _7984 = 11.0 * _7908;
                                            float _7985 = _7984 - 28.0;
                                            float _7987 = (-17.0) - _7984;
                                            float _7989 = (-1.0) - _7982;
                                            _7890 = vec4(_7983, _7985, _7987, _7989);
                                            float _7991 = 4.0 * _7908;
                                            _7891 = vec4(((_7991 - 5.0) / _7983) - 3.0, ((_7991 - 16.0) / _7985) - 1.0, (((-5.0) - (7.0 * _7908)) / _7987) + 1.0, ((-_7908) / _7989) + 3.0);
                                        }
                                    }
                                    float _7910 = _7904.y;
                                    if (_7763 == 3)
                                    {
                                        float _8080 = 2.0 * _7910;
                                        float _8081 = 3.0 - _8080;
                                        float _8082 = 1.0 + _8080;
                                        _7892 = vec4(_8081, _8082, 0.0, 0.0);
                                        _7893 = vec4(((2.0 - _7910) / _8081) - 1.0, (_7910 / _8082) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7763 == 5)
                                        {
                                            float _8065 = 3.0 * _7910;
                                            float _8066 = 4.0 - _8065;
                                            float _8067 = 1.0 + _8065;
                                            _7892 = vec4(_8066, 7.0, _8067, 0.0);
                                            _7893 = vec4(((3.0 - (2.0 * _7910)) / _8066) - 2.0, (3.0 + _7910) * 0.14285714924335479736328125, (_7910 / _8067) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _8039 = 5.0 * _7910;
                                            float _8040 = _8039 - 6.0;
                                            float _8041 = 11.0 * _7910;
                                            float _8042 = _8041 - 28.0;
                                            float _8044 = (-17.0) - _8041;
                                            float _8046 = (-1.0) - _8039;
                                            _7892 = vec4(_8040, _8042, _8044, _8046);
                                            float _8048 = 4.0 * _7910;
                                            _7893 = vec4(((_8048 - 5.0) / _8040) - 3.0, ((_8048 - 16.0) / _8042) - 1.0, (((-5.0) - (7.0 * _7910)) / _8044) + 1.0, ((-_7910) / _8046) + 3.0);
                                        }
                                    }
                                    int _7913 = (_7763 / 2) + 1;
                                    int _7894 = 0;
                                    float _7895 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7894 < 4))
                                        {
                                            break;
                                        }
                                        if (_7894 >= _7913)
                                        {
                                            break;
                                        }
                                        int _7896 = 0;
                                        for (;;)
                                        {
                                            if (!(_7896 < 4))
                                            {
                                                break;
                                            }
                                            if (_7896 >= _7913)
                                            {
                                                break;
                                            }
                                            int _7938 = _7896;
                                            do
                                            {
                                                vec2 _8099 = clamp(_7907 + (vec2(_7891[_7938], _7893[_7894]) * _8976), _9071.xy, _9071.zw);
                                                if (_9072 < 0.0)
                                                {
                                                    _8092 = texture(tex8, vec3(_8099, _9073));
                                                    break;
                                                }
                                                _8092 = texture(tex9, vec4(vec3(_8099, _9072), _9073));
                                                break;
                                            } while(false);
                                            _7896++;
                                            _7895 += ((_7890[_7938] * _7892[_7894]) * _8092);
                                            continue;
                                        }
                                        _7894++;
                                        continue;
                                    }
                                    _7680 = _7895 / (dot(_7890, vec4(1.0)) * dot(_7892, vec4(1.0)));
                                    break;
                                }
                                if (_8977 == 6)
                                {
                                    int _7773 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _7774 = _8978 * _8976;
                                    float _8118 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _8113 = 0;
                                    float _8114 = 0.0;
                                    float _8119 = float(_7773);
                                    for (;;)
                                    {
                                        if (!(_8113 < 32))
                                        {
                                            break;
                                        }
                                        if (_8113 >= _7773)
                                        {
                                            break;
                                        }
                                        float _8140 = (float(_8113) * 2.3999631404876708984375) + _8118;
                                        do
                                        {
                                            vec2 _8173 = clamp(_8975 + (vec2(cos(_8140), sin(_8140)) * (sqrt((float(_8113) + 0.5) / _8119) * _7774)), _9071.xy, _9071.zw);
                                            if (_9072 < 0.0)
                                            {
                                                _8166 = texture(tex8, vec3(_8173, _9073));
                                                break;
                                            }
                                            _8166 = texture(tex9, vec4(vec3(_8173, _9072), _9073));
                                            break;
                                        } while(false);
                                        _8113++;
                                        _8114 += _8166;
                                        continue;
                                    }
                                    _7680 = _8114 / _8119;
                                    break;
                                }
                                do
                                {
                                    vec2 _8195 = clamp(_8975, _9071.xy, _9071.zw);
                                    if (_9072 < 0.0)
                                    {
                                        _8188 = texture(tex8, vec3(_8195, _9073));
                                        break;
                                    }
                                    _8188 = texture(tex9, vec4(vec3(_8195, _9072), _9073));
                                    break;
                                } while(false);
                                _7680 = _8188;
                                break;
                            } while(false);
                            _7663 = _7680;
                            break;
                        } while(false);
                        if (_6947 > 0.0)
                        {
                            do
                            {
                                if (_9006 >= 0.0)
                                {
                                    _8210 = _9006;
                                    break;
                                }
                                do
                                {
                                    if (_9004 == 1)
                                    {
                                        float _8237 = _9005 * _9003;
                                        float _8238 = _8237 * 0.5;
                                        float _8239 = _8237 * (-0.5);
                                        do
                                        {
                                            vec2 _8335 = clamp(_9002 + vec2(_8239), _9092.xy, _9092.zw);
                                            if (_9093 < 0.0)
                                            {
                                                _8328 = texture(tex8, vec3(_8335, _9094));
                                                break;
                                            }
                                            _8328 = texture(tex9, vec4(vec3(_8335, _9093), _9094));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8357 = clamp(_9002 + vec2(_8238, _8239), _9092.xy, _9092.zw);
                                            if (_9093 < 0.0)
                                            {
                                                _8350 = texture(tex8, vec3(_8357, _9094));
                                                break;
                                            }
                                            _8350 = texture(tex9, vec4(vec3(_8357, _9093), _9094));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8379 = clamp(_9002 + vec2(_8239, _8238), _9092.xy, _9092.zw);
                                            if (_9093 < 0.0)
                                            {
                                                _8372 = texture(tex8, vec3(_8379, _9094));
                                                break;
                                            }
                                            _8372 = texture(tex9, vec4(vec3(_8379, _9093), _9094));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8401 = clamp(_9002 + vec2(_8238), _9092.xy, _9092.zw);
                                            if (_9093 < 0.0)
                                            {
                                                _8394 = texture(tex8, vec3(_8401, _9094));
                                                break;
                                            }
                                            _8394 = texture(tex9, vec4(vec3(_8401, _9093), _9094));
                                            break;
                                        } while(false);
                                        _8227 = (((_8328 + _8350) + _8372) + _8394) * 0.25;
                                        break;
                                    }
                                    if (_9004 == 2)
                                    {
                                        int _8229 = -1;
                                        float _8230 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8229 <= 1))
                                            {
                                                break;
                                            }
                                            int _8231 = -1;
                                            for (;;)
                                            {
                                                if (!(_8231 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _8423 = clamp(_9002 + (vec2(float(_8231), float(_8229)) * (_9005 * _9003)), _9092.xy, _9092.zw);
                                                    if (_9093 < 0.0)
                                                    {
                                                        _8416 = texture(tex8, vec3(_8423, _9094));
                                                        break;
                                                    }
                                                    _8416 = texture(tex9, vec4(vec3(_8423, _9093), _9094));
                                                    break;
                                                } while(false);
                                                _8231++;
                                                _8230 += _8416;
                                                continue;
                                            }
                                            _8229++;
                                            continue;
                                        }
                                        _8227 = _8230 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_9004 >= 3)
                                    {
                                        _8228 = _9004 <= 5;
                                    }
                                    else
                                    {
                                        _8228 = false;
                                    }
                                    if (_8228)
                                    {
                                        int _8310 = 3 + (2 * (_9004 - 3));
                                        vec2 _8449 = (_9002 / vec2(_9003)) + vec2(0.5);
                                        vec2 _8450 = floor(_8449);
                                        vec2 _8451 = _8449 - _8450;
                                        vec2 _8454 = (_8450 - vec2(0.5)) * _9003;
                                        float _8455 = _8451.x;
                                        if (_8310 == 3)
                                        {
                                            float _8570 = 2.0 * _8455;
                                            float _8571 = 3.0 - _8570;
                                            float _8572 = 1.0 + _8570;
                                            _8437 = vec4(_8571, _8572, 0.0, 0.0);
                                            _8438 = vec4(((2.0 - _8455) / _8571) - 1.0, (_8455 / _8572) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_8310 == 5)
                                            {
                                                float _8555 = 3.0 * _8455;
                                                float _8556 = 4.0 - _8555;
                                                float _8557 = 1.0 + _8555;
                                                _8437 = vec4(_8556, 7.0, _8557, 0.0);
                                                _8438 = vec4(((3.0 - (2.0 * _8455)) / _8556) - 2.0, (3.0 + _8455) * 0.14285714924335479736328125, (_8455 / _8557) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _8529 = 5.0 * _8455;
                                                float _8530 = _8529 - 6.0;
                                                float _8531 = 11.0 * _8455;
                                                float _8532 = _8531 - 28.0;
                                                float _8534 = (-17.0) - _8531;
                                                float _8536 = (-1.0) - _8529;
                                                _8437 = vec4(_8530, _8532, _8534, _8536);
                                                float _8538 = 4.0 * _8455;
                                                _8438 = vec4(((_8538 - 5.0) / _8530) - 3.0, ((_8538 - 16.0) / _8532) - 1.0, (((-5.0) - (7.0 * _8455)) / _8534) + 1.0, ((-_8455) / _8536) + 3.0);
                                            }
                                        }
                                        float _8457 = _8451.y;
                                        if (_8310 == 3)
                                        {
                                            float _8627 = 2.0 * _8457;
                                            float _8628 = 3.0 - _8627;
                                            float _8629 = 1.0 + _8627;
                                            _8439 = vec4(_8628, _8629, 0.0, 0.0);
                                            _8440 = vec4(((2.0 - _8457) / _8628) - 1.0, (_8457 / _8629) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_8310 == 5)
                                            {
                                                float _8612 = 3.0 * _8457;
                                                float _8613 = 4.0 - _8612;
                                                float _8614 = 1.0 + _8612;
                                                _8439 = vec4(_8613, 7.0, _8614, 0.0);
                                                _8440 = vec4(((3.0 - (2.0 * _8457)) / _8613) - 2.0, (3.0 + _8457) * 0.14285714924335479736328125, (_8457 / _8614) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _8586 = 5.0 * _8457;
                                                float _8587 = _8586 - 6.0;
                                                float _8588 = 11.0 * _8457;
                                                float _8589 = _8588 - 28.0;
                                                float _8591 = (-17.0) - _8588;
                                                float _8593 = (-1.0) - _8586;
                                                _8439 = vec4(_8587, _8589, _8591, _8593);
                                                float _8595 = 4.0 * _8457;
                                                _8440 = vec4(((_8595 - 5.0) / _8587) - 3.0, ((_8595 - 16.0) / _8589) - 1.0, (((-5.0) - (7.0 * _8457)) / _8591) + 1.0, ((-_8457) / _8593) + 3.0);
                                            }
                                        }
                                        int _8460 = (_8310 / 2) + 1;
                                        int _8441 = 0;
                                        float _8442 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8441 < 4))
                                            {
                                                break;
                                            }
                                            if (_8441 >= _8460)
                                            {
                                                break;
                                            }
                                            int _8443 = 0;
                                            for (;;)
                                            {
                                                if (!(_8443 < 4))
                                                {
                                                    break;
                                                }
                                                if (_8443 >= _8460)
                                                {
                                                    break;
                                                }
                                                int _8485 = _8443;
                                                do
                                                {
                                                    vec2 _8646 = clamp(_8454 + (vec2(_8438[_8485], _8440[_8441]) * _9003), _9092.xy, _9092.zw);
                                                    if (_9093 < 0.0)
                                                    {
                                                        _8639 = texture(tex8, vec3(_8646, _9094));
                                                        break;
                                                    }
                                                    _8639 = texture(tex9, vec4(vec3(_8646, _9093), _9094));
                                                    break;
                                                } while(false);
                                                _8443++;
                                                _8442 += ((_8437[_8485] * _8439[_8441]) * _8639);
                                                continue;
                                            }
                                            _8441++;
                                            continue;
                                        }
                                        _8227 = _8442 / (dot(_8437, vec4(1.0)) * dot(_8439, vec4(1.0)));
                                        break;
                                    }
                                    if (_9004 == 6)
                                    {
                                        int _8320 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _8321 = _9005 * _9003;
                                        float _8665 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _8660 = 0;
                                        float _8661 = 0.0;
                                        float _8666 = float(_8320);
                                        for (;;)
                                        {
                                            if (!(_8660 < 32))
                                            {
                                                break;
                                            }
                                            if (_8660 >= _8320)
                                            {
                                                break;
                                            }
                                            float _8687 = (float(_8660) * 2.3999631404876708984375) + _8665;
                                            do
                                            {
                                                vec2 _8720 = clamp(_9002 + (vec2(cos(_8687), sin(_8687)) * (sqrt((float(_8660) + 0.5) / _8666) * _8321)), _9092.xy, _9092.zw);
                                                if (_9093 < 0.0)
                                                {
                                                    _8713 = texture(tex8, vec3(_8720, _9094));
                                                    break;
                                                }
                                                _8713 = texture(tex9, vec4(vec3(_8720, _9093), _9094));
                                                break;
                                            } while(false);
                                            _8660++;
                                            _8661 += _8713;
                                            continue;
                                        }
                                        _8227 = _8661 / _8666;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _8742 = clamp(_9002, _9092.xy, _9092.zw);
                                        if (_9093 < 0.0)
                                        {
                                            _8735 = texture(tex8, vec3(_8742, _9094));
                                            break;
                                        }
                                        _8735 = texture(tex9, vec4(vec3(_8742, _9093), _9094));
                                        break;
                                    } while(false);
                                    _8227 = _8735;
                                    break;
                                } while(false);
                                _8210 = _8227;
                                break;
                            } while(false);
                            _6949 = mix(_7663, _8210, _6947);
                        }
                        else
                        {
                            _6949 = _7663;
                        }
                        _6944 = mix(1.0, _6949, SceneLights_1.gObjectLights.data[_6300].shadow.y);
                        break;
                    } while(false);
                    _6301 = _6944;
                }
                else
                {
                    _6301 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_6300].shadow.x + 0.5) - 1) == 16)
                {
                    _6299 = _6301;
                }
                do
                {
                    int _8764 = int(SceneLights_1.gObjectLights.data[_6300].color.w);
                    if (_8764 == 3)
                    {
                        _8759 = -SceneLights_1.gObjectLights.data[_6300].direction.xyz;
                        _8757 = 0.0;
                        _8758 = 1.0;
                    }
                    else
                    {
                        vec3 _8769 = SceneLights_1.gObjectLights.data[_6300].position.xyz - _6414;
                        float _8771 = max(length(_8769), 9.9999999747524270787835121154785e-07);
                        if (_8771 >= SceneLights_1.gObjectLights.data[_6300].position.w)
                        {
                            break;
                        }
                        vec3 _8777 = _8769 / vec3(_8771);
                        float _8778 = _8771 / SceneLights_1.gObjectLights.data[_6300].position.w;
                        float _8783 = clamp(1.0 - (((_8778 * _8778) * _8778) * _8778), 0.0, 1.0);
                        float _8795 = (_8783 * _8783) / max((SceneLights_1.gObjectLights.data[_6300].attenuation.x + (SceneLights_1.gObjectLights.data[_6300].attenuation.y * _8771)) + ((SceneLights_1.gObjectLights.data[_6300].attenuation.z * _8771) * _8771), 9.9999999747524270787835121154785e-07);
                        if (_8764 == 2)
                        {
                            float _8837 = dot(-_8777, SceneLights_1.gObjectLights.data[_6300].direction.xyz);
                            if (_8837 <= SceneLights_1.gObjectLights.data[_6300].spot.y)
                            {
                                break;
                            }
                            if (_8837 < SceneLights_1.gObjectLights.data[_6300].spot.x)
                            {
                                _8758 = _8795 * pow(max((_8837 - SceneLights_1.gObjectLights.data[_6300].spot.y) / max(SceneLights_1.gObjectLights.data[_6300].spot.x - SceneLights_1.gObjectLights.data[_6300].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_6300].direction.w);
                            }
                            else
                            {
                                _8758 = _8795;
                            }
                            _8757 = 0.0;
                        }
                        else
                        {
                            if (_8764 == 4)
                            {
                                vec3 _8802 = -_8769;
                                float _8805 = dot(_8802, SceneLights_1.gObjectLights.data[_6300].direction.xyz);
                                if (_8805 <= SceneLights_1.gObjectLights.data[_6300].attenuation.w)
                                {
                                    break;
                                }
                                float _8817 = sqrt(SceneLights_1.gObjectLights.data[_6300].attenuation.w * 0.5);
                                if (_8817 > 0.0)
                                {
                                    _8757 = smoothstep(SceneLights_1.gObjectLights.data[_6300].attenuation.w, SceneLights_1.gObjectLights.data[_6300].attenuation.w + _8817, _8805);
                                }
                                else
                                {
                                    _8757 = 1.0;
                                }
                                float _8825 = dot(_8802, cross(SceneLights_1.gObjectLights.data[_6300].direction.xyz, SceneLights_1.gObjectLights.data[_6300].up.xyz) * SceneLights_1.gObjectLights.data[_6300].up.w) / _8805;
                                float _8827 = dot(_8802, SceneLights_1.gObjectLights.data[_6300].up.xyz) / _8805;
                                float _8908 = SceneLights_1.gObjectLights.data[_6300].beam.y + (SceneLights_1.gObjectLights.data[_6300].beam.w * clamp(_8825 / SceneLights_1.gObjectLights.data[_6300].shape.z, 0.0, 1.0));
                                float _8925 = SceneLights_1.gObjectLights.data[_6300].spot.y / max(abs(_8827 - SceneLights_1.gObjectLights.data[_6300].spot.x), SceneLights_1.gObjectLights.data[_6300].spot.y);
                                float _8829 = _8757;
                                _8757 = max(0.0, SceneLights_1.gObjectLights.data[_6300].direction.w);
                                _8758 = _8795 * (((((1.0 - smoothstep(SceneLights_1.gObjectLights.data[_6300].shape.x, SceneLights_1.gObjectLights.data[_6300].beam.x, abs(_8825))) * (1.0 - smoothstep(_8908 - SceneLights_1.gObjectLights.data[_6300].spot.w, _8908 + SceneLights_1.gObjectLights.data[_6300].spot.w, _8827))) * (1.0 - smoothstep(SceneLights_1.gObjectLights.data[_6300].shape.y, SceneLights_1.gObjectLights.data[_6300].beam.z, -_8827))) * mix(SceneLights_1.gObjectLights.data[_6300].shape.w, 1.0, _8925 * _8925)) * _8829);
                            }
                            else
                            {
                                _8757 = 0.0;
                                _8758 = _8795;
                            }
                        }
                        _8759 = _8777;
                    }
                    float _8863 = _8758 * _6301;
                    float _8865 = dot(_3086, _8759);
                    float _8870 = (_8865 + _8757) / (1.0 + _8757);
                    if (_8870 <= 0.0)
                    {
                        break;
                    }
                    _6297 += ((SceneLights_1.gObjectLights.data[_6300].color.xyz * _8870) * _8863);
                    if (_8865 <= 0.0)
                    {
                        break;
                    }
                    _6298 += ((SceneLights_1.gObjectLights.data[_6300].color.xyz * pow(max(dot(_3086, normalize(_8759 + _6402)), 0.0), _6406)) * _8863);
                    break;
                } while(false);
                _6300++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _6301 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _6301 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _6296 = max(_6929 - (_6884 * ((1.0 - _6299) * SceneLights_1.gLateParams.y)), vec3(0.0));
            }
            else
            {
                _6296 = _6929;
            }
            _6296 = (_6296 + (max(_6662 - _6884, vec3(0.0)) * min(_6297, vec3(1.0)))) + min(_6298 * _6301, vec3(1.0));
        }
        else
        {
            _6296 = _6662;
        }
        vec3 _8937 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _8939 = _8937 * vec3(0.077399380505084991455078125);
        vec3 _8944 = pow((_8937 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _8932;
        if (_8937.x <= 0.040449999272823333740234375)
        {
            _8932 = _8939.x;
        }
        else
        {
            _8932 = _8944.x;
        }
        float _8933;
        if (_8937.y <= 0.040449999272823333740234375)
        {
            _8933 = _8939.y;
        }
        else
        {
            _8933 = _8944.y;
        }
        float _8934;
        if (_8937.z <= 0.040449999272823333740234375)
        {
            _8934 = _8939.z;
        }
        else
        {
            _8934 = _8944.z;
        }
        _6295 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_8932, _8933, _8934), _6296, vec3(_6508)), _9061.w);
        break;
    } while(false);
    rhi_FragColor = _6295;
}

