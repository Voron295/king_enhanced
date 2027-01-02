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
uniform sampler2D tex15;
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
    bool _7155 = false;
    vec3 _3135 = dFdx(vView.xyz);
    vec3 _3138 = dFdy(vView.xyz);
    vec3 _3110 = normalize(cross(_3135, _3138));
    vec3 _3104;
    if (dot(_3110, vView.xyz) > 0.0)
    {
        _3104 = -_3110;
    }
    else
    {
        _3104 = _3110;
    }
    float _3117 = length(vNormal.xyz);
    if (_3117 > 9.9999999747524270787835121154785e-07)
    {
        _3104 = vNormal.xyz / vec3(_3117);
    }
    else
    {
        _3104 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_3104, _3104) < (-0.89999997615814208984375))
    {
        _3104 = -_3104;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _3140;
    do
    {
        int _3141;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _3141 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _3141 = -1;
        }
        bool _3142;
        if (_3141 >= 0)
        {
            _3142 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _3142 = false;
        }
        if (_3142)
        {
            float _3176 = (SceneMaterial_1.gMatParams.z * float(_3141)) * 0.0039215688593685626983642578125;
            float _3143;
            if (_3176 > 0.9900000095367431640625)
            {
                _3143 = 1.0;
            }
            else
            {
                _3143 = _3176;
            }
            _3140 = _3143;
            break;
        }
        _3140 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _3140);
    bool _3201 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    bool _3202 = STAGES > 0;
    vec4 _3188;
    if (_3202)
    {
        if (S0_TEX != 0)
        {
            vec2 _3403;
            if (S0_UV == 1)
            {
                _3403 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _3403 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _3403 = vUv3;
                    }
                    else
                    {
                        _3403 = vUv0;
                    }
                }
            }
            _3188 = texture(tex0, _3403);
        }
        else
        {
            _3188 = vec4(1.0);
        }
    }
    else
    {
        _3188 = vec4(1.0);
    }
    bool _3214 = STAGES > 1;
    vec4 _3189;
    vec2 _3190;
    if (_3214)
    {
        if (S1_TEX != 0)
        {
            vec2 _3423;
            if (S1_UV == 1)
            {
                _3423 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _3423 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _3423 = vUv3;
                    }
                    else
                    {
                        _3423 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _3443;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _3462 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _3465 = cos(_3462) * SceneMaterial_1.gStageBump.data[0].x;
                        float _3467 = sin(_3462) * SceneMaterial_1.gStageBump.data[0].x;
                        _3443 = vec4(_3465, _3467, -_3467, _3465);
                    }
                    else
                    {
                        _3443 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _3479 = ((_3188.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3481 = _3479.x;
                    float _3484 = _3479.y;
                    _3190 = _3423 + vec2((_3443.x * _3481) + (_3443.z * _3484), (_3443.y * _3481) + (_3443.w * _3484));
                }
                else
                {
                    _3190 = _3423;
                }
            }
            else
            {
                _3190 = _3423;
            }
            if (BACKDROP != 0)
            {
                vec2 _3493;
                if (S0_UV == 1)
                {
                    _3493 = vUv1;
                }
                else
                {
                    if (S0_UV == 2)
                    {
                        _3493 = vUv2;
                    }
                    else
                    {
                        if (S0_UV == 3)
                        {
                            _3493 = vUv3;
                        }
                        else
                        {
                            _3493 = vUv0;
                        }
                    }
                }
                vec2 _3515 = dFdx(_3493);
                vec2 _3518 = dFdy(_3493);
                if (_3188.w > 0.0)
                {
                    uvec2 _3525 = uvec2(textureSize(tex0, 0));
                    vec2 _3532 = vec2(float(_3525.x), float(_3525.y));
                    vec2 _3541 = ((textureLod(tex0, _3493, 0.0).xy * 255.0) - vec2(128.0)) * vec2(0.0041666668839752674102783203125);
                    vec2 _3542 = _3515 * _3532;
                    vec2 _3543 = _3518 * _3532;
                    vec2 _3552 = vec2(dot(_3541, _3542), dot(_3541, _3543)) / vec2(max(max(length(_3542), length(_3543)), 9.9999999747524270787835121154785e-07));
                    vec2 _3561 = vec2(SceneFrame_1.gFrameBackdrop.x / SceneFrame_1.gFrameBackdrop.y, 1.0);
                    vec2 _3570 = (gl_FragCoord.xy * SceneFrame_1.gFrameBackdrop.xy) + ((_3552 * SceneFrame_1.gFrameRefract.x) * _3561);
                    vec2 _3573 = _3561 * SceneFrame_1.gFrameRefract.y;
                    float _3585 = _3573.x;
                    float _3586 = _3573.y;
                    _3189 = vec4((((textureLod(tex1, _3570 + _3573, 0.0).xyz + textureLod(tex1, _3570 - _3573, 0.0).xyz) + textureLod(tex1, _3570 + vec2(_3585, -_3586), 0.0).xyz) + textureLod(tex1, _3570 + vec2(-_3585, _3586), 0.0).xyz) * (0.25 * (1.0 - (SceneFrame_1.gFrameRefract.z * clamp(2.0 * length(_3552), 0.0, 1.0)))), 1.0);
                }
                else
                {
                    _3189 = vec4(1.0);
                }
            }
            else
            {
                _3189 = texture(tex1, _3190);
            }
        }
        else
        {
            _3189 = vec4(1.0);
        }
    }
    else
    {
        _3189 = vec4(1.0);
    }
    bool _3256 = STAGES > 2;
    vec4 _3191;
    if (_3256)
    {
        if (S2_TEX != 0)
        {
            vec2 _3613;
            if (S2_UV == 1)
            {
                _3613 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _3613 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _3613 = vUv3;
                    }
                    else
                    {
                        _3613 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _3633;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _3652 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _3655 = cos(_3652) * SceneMaterial_1.gStageBump.data[1].x;
                        float _3657 = sin(_3652) * SceneMaterial_1.gStageBump.data[1].x;
                        _3633 = vec4(_3655, _3657, -_3657, _3655);
                    }
                    else
                    {
                        _3633 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _3669 = ((_3189.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3671 = _3669.x;
                    float _3674 = _3669.y;
                    _3190 = _3613 + vec2((_3633.x * _3671) + (_3633.z * _3674), (_3633.y * _3671) + (_3633.w * _3674));
                }
                else
                {
                    _3190 = _3613;
                }
            }
            else
            {
                _3190 = _3613;
            }
            _3191 = texture(tex2, _3190);
        }
        else
        {
            _3191 = vec4(1.0);
        }
    }
    else
    {
        _3191 = vec4(1.0);
    }
    bool _3281 = STAGES > 3;
    vec4 _3192;
    if (_3281)
    {
        if (S3_TEX != 0)
        {
            vec2 _3683;
            if (S3_UV == 1)
            {
                _3683 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _3683 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _3683 = vUv3;
                    }
                    else
                    {
                        _3683 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _3703;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _3722 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _3725 = cos(_3722) * SceneMaterial_1.gStageBump.data[2].x;
                        float _3727 = sin(_3722) * SceneMaterial_1.gStageBump.data[2].x;
                        _3703 = vec4(_3725, _3727, -_3727, _3725);
                    }
                    else
                    {
                        _3703 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _3739 = ((_3191.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3741 = _3739.x;
                    float _3744 = _3739.y;
                    _3190 = _3683 + vec2((_3703.x * _3741) + (_3703.z * _3744), (_3703.y * _3741) + (_3703.w * _3744));
                }
                else
                {
                    _3190 = _3683;
                }
            }
            else
            {
                _3190 = _3683;
            }
            _3192 = texture(tex3, _3190);
        }
        else
        {
            _3192 = vec4(1.0);
        }
    }
    else
    {
        _3192 = vec4(1.0);
    }
    if (_3202)
    {
        if (S0_TEX == 2)
        {
            if (_3188.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3214)
    {
        if (S1_TEX == 2)
        {
            if (_3189.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3256)
    {
        if (S2_TEX == 2)
        {
            if (_3191.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3281)
    {
        if (S3_TEX == 2)
        {
            if (_3192.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _3193;
    if (_3201)
    {
        _3193 = S0_COLOR_OP != 22;
    }
    else
    {
        _3193 = false;
    }
    vec4 _3753;
    if (_3193)
    {
        vec3 _3802 = clamp(_3188.xyz, vec3(0.0), vec3(1.0));
        vec3 _3770 = _3802 * 12.9200000762939453125;
        vec3 _3774 = (pow(_3802, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3764;
        if (_3802.x <= 0.003130800090730190277099609375)
        {
            _3764 = _3770.x;
        }
        else
        {
            _3764 = _3774.x;
        }
        float _3765;
        if (_3802.y <= 0.003130800090730190277099609375)
        {
            _3765 = _3770.y;
        }
        else
        {
            _3765 = _3774.y;
        }
        float _3766;
        if (_3802.z <= 0.003130800090730190277099609375)
        {
            _3766 = _3770.z;
        }
        else
        {
            _3766 = _3774.z;
        }
        _3753 = vec4(vec3(_3764, _3765, _3766), _3188.w);
    }
    else
    {
        _3753 = _3188;
    }
    bool _3803;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3803 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _3803 = false;
    }
    vec4 _3804;
    if (_3803)
    {
        _3804 = vec4(0.0, 0.0, 0.0, _3753.w);
    }
    else
    {
        _3804 = _3753;
    }
    if (_3201)
    {
        _3193 = S1_COLOR_OP != 22;
    }
    else
    {
        _3193 = false;
    }
    vec4 _3831;
    if (_3193)
    {
        vec3 _3880 = clamp(_3189.xyz, vec3(0.0), vec3(1.0));
        vec3 _3848 = _3880 * 12.9200000762939453125;
        vec3 _3852 = (pow(_3880, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3842;
        if (_3880.x <= 0.003130800090730190277099609375)
        {
            _3842 = _3848.x;
        }
        else
        {
            _3842 = _3852.x;
        }
        float _3843;
        if (_3880.y <= 0.003130800090730190277099609375)
        {
            _3843 = _3848.y;
        }
        else
        {
            _3843 = _3852.y;
        }
        float _3844;
        if (_3880.z <= 0.003130800090730190277099609375)
        {
            _3844 = _3848.z;
        }
        else
        {
            _3844 = _3852.z;
        }
        _3831 = vec4(vec3(_3842, _3843, _3844), _3189.w);
    }
    else
    {
        _3831 = _3189;
    }
    bool _3881;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3881 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _3881 = false;
    }
    vec4 _3882;
    if (_3881)
    {
        _3882 = vec4(0.0, 0.0, 0.0, _3831.w);
    }
    else
    {
        _3882 = _3831;
    }
    if (_3201)
    {
        _3193 = S2_COLOR_OP != 22;
    }
    else
    {
        _3193 = false;
    }
    vec4 _3909;
    if (_3193)
    {
        vec3 _3958 = clamp(_3191.xyz, vec3(0.0), vec3(1.0));
        vec3 _3926 = _3958 * 12.9200000762939453125;
        vec3 _3930 = (pow(_3958, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3920;
        if (_3958.x <= 0.003130800090730190277099609375)
        {
            _3920 = _3926.x;
        }
        else
        {
            _3920 = _3930.x;
        }
        float _3921;
        if (_3958.y <= 0.003130800090730190277099609375)
        {
            _3921 = _3926.y;
        }
        else
        {
            _3921 = _3930.y;
        }
        float _3922;
        if (_3958.z <= 0.003130800090730190277099609375)
        {
            _3922 = _3926.z;
        }
        else
        {
            _3922 = _3930.z;
        }
        _3909 = vec4(vec3(_3920, _3921, _3922), _3191.w);
    }
    else
    {
        _3909 = _3191;
    }
    bool _3959;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3959 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _3959 = false;
    }
    vec4 _3960;
    if (_3959)
    {
        _3960 = vec4(0.0, 0.0, 0.0, _3909.w);
    }
    else
    {
        _3960 = _3909;
    }
    vec4 _3987;
    if (_3201)
    {
        vec3 _4036 = clamp(_3192.xyz, vec3(0.0), vec3(1.0));
        vec3 _4004 = _4036 * 12.9200000762939453125;
        vec3 _4008 = (pow(_4036, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3998;
        if (_4036.x <= 0.003130800090730190277099609375)
        {
            _3998 = _4004.x;
        }
        else
        {
            _3998 = _4008.x;
        }
        float _3999;
        if (_4036.y <= 0.003130800090730190277099609375)
        {
            _3999 = _4004.y;
        }
        else
        {
            _3999 = _4008.y;
        }
        float _4000;
        if (_4036.z <= 0.003130800090730190277099609375)
        {
            _4000 = _4004.z;
        }
        else
        {
            _4000 = _4008.z;
        }
        _3987 = vec4(vec3(_3998, _3999, _4000), _3192.w);
    }
    else
    {
        _3987 = _3192;
    }
    bool _4037;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4037 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _4037 = false;
    }
    vec4 _4038;
    if (_4037)
    {
        _4038 = vec4(0.0, 0.0, 0.0, _3987.w);
    }
    else
    {
        _4038 = _3987;
    }
    if (lit)
    {
        _3188 = _203;
    }
    else
    {
        _3188 = vDiffuse;
    }
    vec4 _4065;
    if (STAGES > 0)
    {
        int _4105 = S0_COLOR_ARG1 & 15;
        vec4 _4102;
        if (_4105 == 0)
        {
            _4102 = _3188;
        }
        else
        {
            if (_4105 == 2)
            {
                _4102 = _3804;
            }
            else
            {
                if (_4105 == 3)
                {
                    _4102 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4102 = _3188;
                }
            }
        }
        int _4122 = S0_COLOR_ARG2 & 15;
        vec4 _4119;
        if (_4122 == 0)
        {
            _4119 = _3188;
        }
        else
        {
            if (_4122 == 2)
            {
                _4119 = _3804;
            }
            else
            {
                if (_4122 == 3)
                {
                    _4119 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4119 = _3188;
                }
            }
        }
        vec4 _4136;
        if (S0_COLOR_OP == 2)
        {
            _4136 = _4102;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _4136 = _4119;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _4136 = _4102 * _4119;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _4136 = (_4102 * _4119) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _4136 = _4102 + _4119;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _4136 = mix(_4119, _4102, vec4(_3804.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _4136 = mix(_4119, _4102, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _4136 = mix(_4119, _4102, vec4(_3188.w));
                                    }
                                    else
                                    {
                                        _4136 = _3188;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4188 = S0_ALPHA_ARG1 & 15;
        vec4 _4185;
        if (_4188 == 0)
        {
            _4185 = _3188;
        }
        else
        {
            if (_4188 == 2)
            {
                _4185 = _3804;
            }
            else
            {
                if (_4188 == 3)
                {
                    _4185 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4185 = _3188;
                }
            }
        }
        int _4205 = S0_ALPHA_ARG2 & 15;
        vec4 _4202;
        if (_4205 == 0)
        {
            _4202 = _3188;
        }
        else
        {
            if (_4205 == 2)
            {
                _4202 = _3804;
            }
            else
            {
                if (_4205 == 3)
                {
                    _4202 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4202 = _3188;
                }
            }
        }
        vec4 _4219;
        if (S0_ALPHA_OP == 2)
        {
            _4219 = _4185;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _4219 = _4202;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _4219 = _4185 * _4202;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _4219 = (_4185 * _4202) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _4219 = _4185 + _4202;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _4219 = mix(_4202, _4185, vec4(_3804.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _4219 = mix(_4202, _4185, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _4219 = mix(_4202, _4185, vec4(_3188.w));
                                    }
                                    else
                                    {
                                        _4219 = _3188;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4065 = vec4(_4136.xyz, _4219.w);
    }
    else
    {
        _4065 = _3188;
    }
    if (STAGES > 1)
    {
        int _4282 = S1_COLOR_ARG1 & 15;
        vec4 _4279;
        if (_4282 == 0)
        {
            _4279 = _3188;
        }
        else
        {
            if (_4282 == 2)
            {
                _4279 = _3882;
            }
            else
            {
                if (_4282 == 3)
                {
                    _4279 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4279 = _4065;
                }
            }
        }
        int _4299 = S1_COLOR_ARG2 & 15;
        vec4 _4296;
        if (_4299 == 0)
        {
            _4296 = _3188;
        }
        else
        {
            if (_4299 == 2)
            {
                _4296 = _3882;
            }
            else
            {
                if (_4299 == 3)
                {
                    _4296 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4296 = _4065;
                }
            }
        }
        vec4 _4313;
        if (S1_COLOR_OP == 2)
        {
            _4313 = _4279;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _4313 = _4296;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _4313 = _4279 * _4296;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _4313 = (_4279 * _4296) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _4313 = _4279 + _4296;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _4313 = mix(_4296, _4279, vec4(_3882.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _4313 = mix(_4296, _4279, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _4313 = mix(_4296, _4279, vec4(_4065.w));
                                    }
                                    else
                                    {
                                        _4313 = _4065;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4365 = S1_ALPHA_ARG1 & 15;
        vec4 _4362;
        if (_4365 == 0)
        {
            _4362 = _3188;
        }
        else
        {
            if (_4365 == 2)
            {
                _4362 = _3882;
            }
            else
            {
                if (_4365 == 3)
                {
                    _4362 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4362 = _4065;
                }
            }
        }
        int _4382 = S1_ALPHA_ARG2 & 15;
        vec4 _4379;
        if (_4382 == 0)
        {
            _4379 = _3188;
        }
        else
        {
            if (_4382 == 2)
            {
                _4379 = _3882;
            }
            else
            {
                if (_4382 == 3)
                {
                    _4379 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4379 = _4065;
                }
            }
        }
        vec4 _4396;
        if (S1_ALPHA_OP == 2)
        {
            _4396 = _4362;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _4396 = _4379;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _4396 = _4362 * _4379;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _4396 = (_4362 * _4379) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _4396 = _4362 + _4379;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _4396 = mix(_4379, _4362, vec4(_3882.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _4396 = mix(_4379, _4362, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _4396 = mix(_4379, _4362, vec4(_4065.w));
                                    }
                                    else
                                    {
                                        _4396 = _4065;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4065 = vec4(_4313.xyz, _4396.w);
    }
    if (STAGES > 2)
    {
        int _4459 = S2_COLOR_ARG1 & 15;
        vec4 _4456;
        if (_4459 == 0)
        {
            _4456 = _3188;
        }
        else
        {
            if (_4459 == 2)
            {
                _4456 = _3960;
            }
            else
            {
                if (_4459 == 3)
                {
                    _4456 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4456 = _4065;
                }
            }
        }
        int _4476 = S2_COLOR_ARG2 & 15;
        vec4 _4473;
        if (_4476 == 0)
        {
            _4473 = _3188;
        }
        else
        {
            if (_4476 == 2)
            {
                _4473 = _3960;
            }
            else
            {
                if (_4476 == 3)
                {
                    _4473 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4473 = _4065;
                }
            }
        }
        vec4 _4490;
        if (S2_COLOR_OP == 2)
        {
            _4490 = _4456;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _4490 = _4473;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _4490 = _4456 * _4473;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _4490 = (_4456 * _4473) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _4490 = _4456 + _4473;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _4490 = mix(_4473, _4456, vec4(_3960.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _4490 = mix(_4473, _4456, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _4490 = mix(_4473, _4456, vec4(_4065.w));
                                    }
                                    else
                                    {
                                        _4490 = _4065;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4542 = S2_ALPHA_ARG1 & 15;
        vec4 _4539;
        if (_4542 == 0)
        {
            _4539 = _3188;
        }
        else
        {
            if (_4542 == 2)
            {
                _4539 = _3960;
            }
            else
            {
                if (_4542 == 3)
                {
                    _4539 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4539 = _4065;
                }
            }
        }
        int _4559 = S2_ALPHA_ARG2 & 15;
        vec4 _4556;
        if (_4559 == 0)
        {
            _4556 = _3188;
        }
        else
        {
            if (_4559 == 2)
            {
                _4556 = _3960;
            }
            else
            {
                if (_4559 == 3)
                {
                    _4556 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4556 = _4065;
                }
            }
        }
        vec4 _4573;
        if (S2_ALPHA_OP == 2)
        {
            _4573 = _4539;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _4573 = _4556;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _4573 = _4539 * _4556;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _4573 = (_4539 * _4556) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _4573 = _4539 + _4556;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _4573 = mix(_4556, _4539, vec4(_3960.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _4573 = mix(_4556, _4539, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _4573 = mix(_4556, _4539, vec4(_4065.w));
                                    }
                                    else
                                    {
                                        _4573 = _4065;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4065 = vec4(_4490.xyz, _4573.w);
    }
    if (STAGES > 3)
    {
        int _4636 = S3_COLOR_ARG1 & 15;
        vec4 _4633;
        if (_4636 == 0)
        {
            _4633 = _3188;
        }
        else
        {
            if (_4636 == 2)
            {
                _4633 = _4038;
            }
            else
            {
                if (_4636 == 3)
                {
                    _4633 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4633 = _4065;
                }
            }
        }
        int _4653 = S3_COLOR_ARG2 & 15;
        vec4 _4650;
        if (_4653 == 0)
        {
            _4650 = _3188;
        }
        else
        {
            if (_4653 == 2)
            {
                _4650 = _4038;
            }
            else
            {
                if (_4653 == 3)
                {
                    _4650 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4650 = _4065;
                }
            }
        }
        vec4 _4667;
        if (S3_COLOR_OP == 2)
        {
            _4667 = _4633;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _4667 = _4650;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _4667 = _4633 * _4650;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _4667 = (_4633 * _4650) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _4667 = _4633 + _4650;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _4667 = mix(_4650, _4633, vec4(_4038.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _4667 = mix(_4650, _4633, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _4667 = mix(_4650, _4633, vec4(_4065.w));
                                    }
                                    else
                                    {
                                        _4667 = _4065;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4719 = S3_ALPHA_ARG1 & 15;
        vec4 _4716;
        if (_4719 == 0)
        {
            _4716 = _3188;
        }
        else
        {
            if (_4719 == 2)
            {
                _4716 = _4038;
            }
            else
            {
                if (_4719 == 3)
                {
                    _4716 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4716 = _4065;
                }
            }
        }
        int _4736 = S3_ALPHA_ARG2 & 15;
        vec4 _4733;
        if (_4736 == 0)
        {
            _4733 = _3188;
        }
        else
        {
            if (_4736 == 2)
            {
                _4733 = _4038;
            }
            else
            {
                if (_4736 == 3)
                {
                    _4733 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4733 = _4065;
                }
            }
        }
        vec4 _4750;
        if (S3_ALPHA_OP == 2)
        {
            _4750 = _4716;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _4750 = _4733;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _4750 = _4716 * _4733;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _4750 = (_4716 * _4733) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _4750 = _4716 + _4733;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _4750 = mix(_4733, _4716, vec4(_4038.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _4750 = mix(_4733, _4716, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _4750 = mix(_4733, _4716, vec4(_4065.w));
                                    }
                                    else
                                    {
                                        _4750 = _4065;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _4065 = vec4(_4667.xyz, _4750.w);
    }
    vec4 _9076 = _4065;
    vec4 _9077 = _4065;
    vec4 _9078 = _4065;
    if (lit)
    {
        vec4 _3385 = vec4(0.0, 0.0, 0.0, _3140);
        vec4 _4799;
        if (STAGES > 0)
        {
            int _4839 = S0_COLOR_ARG1 & 15;
            vec4 _4836;
            if (_4839 == 0)
            {
                _4836 = _3385;
            }
            else
            {
                if (_4839 == 2)
                {
                    _4836 = _3804;
                }
                else
                {
                    if (_4839 == 3)
                    {
                        _4836 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4836 = _3385;
                    }
                }
            }
            int _4856 = S0_COLOR_ARG2 & 15;
            vec4 _4853;
            if (_4856 == 0)
            {
                _4853 = _3385;
            }
            else
            {
                if (_4856 == 2)
                {
                    _4853 = _3804;
                }
                else
                {
                    if (_4856 == 3)
                    {
                        _4853 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4853 = _3385;
                    }
                }
            }
            vec4 _4870;
            if (S0_COLOR_OP == 2)
            {
                _4870 = _4836;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _4870 = _4853;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _4870 = _4836 * _4853;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _4870 = (_4836 * _4853) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _4870 = _4836 + _4853;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _4870 = mix(_4853, _4836, vec4(_3804.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _4870 = mix(_4853, _4836, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _4870 = mix(_4853, _4836, vec4(_3140));
                                        }
                                        else
                                        {
                                            _4870 = _3385;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4922 = S0_ALPHA_ARG1 & 15;
            vec4 _4919;
            if (_4922 == 0)
            {
                _4919 = _3385;
            }
            else
            {
                if (_4922 == 2)
                {
                    _4919 = _3804;
                }
                else
                {
                    if (_4922 == 3)
                    {
                        _4919 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4919 = _3385;
                    }
                }
            }
            int _4939 = S0_ALPHA_ARG2 & 15;
            vec4 _4936;
            if (_4939 == 0)
            {
                _4936 = _3385;
            }
            else
            {
                if (_4939 == 2)
                {
                    _4936 = _3804;
                }
                else
                {
                    if (_4939 == 3)
                    {
                        _4936 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4936 = _3385;
                    }
                }
            }
            vec4 _4953;
            if (S0_ALPHA_OP == 2)
            {
                _4953 = _4919;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _4953 = _4936;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _4953 = _4919 * _4936;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _4953 = (_4919 * _4936) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _4953 = _4919 + _4936;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _4953 = mix(_4936, _4919, vec4(_3804.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _4953 = mix(_4936, _4919, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _4953 = mix(_4936, _4919, vec4(_3140));
                                        }
                                        else
                                        {
                                            _4953 = _3385;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4799 = vec4(_4870.xyz, _4953.w);
        }
        else
        {
            _4799 = _3385;
        }
        if (STAGES > 1)
        {
            int _5016 = S1_COLOR_ARG1 & 15;
            vec4 _5013;
            if (_5016 == 0)
            {
                _5013 = _3385;
            }
            else
            {
                if (_5016 == 2)
                {
                    _5013 = _3882;
                }
                else
                {
                    if (_5016 == 3)
                    {
                        _5013 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5013 = _4799;
                    }
                }
            }
            int _5033 = S1_COLOR_ARG2 & 15;
            vec4 _5030;
            if (_5033 == 0)
            {
                _5030 = _3385;
            }
            else
            {
                if (_5033 == 2)
                {
                    _5030 = _3882;
                }
                else
                {
                    if (_5033 == 3)
                    {
                        _5030 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5030 = _4799;
                    }
                }
            }
            vec4 _5047;
            if (S1_COLOR_OP == 2)
            {
                _5047 = _5013;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _5047 = _5030;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _5047 = _5013 * _5030;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _5047 = (_5013 * _5030) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _5047 = _5013 + _5030;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _5047 = mix(_5030, _5013, vec4(_3882.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _5047 = mix(_5030, _5013, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _5047 = mix(_5030, _5013, vec4(_4799.w));
                                        }
                                        else
                                        {
                                            _5047 = _4799;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5099 = S1_ALPHA_ARG1 & 15;
            vec4 _5096;
            if (_5099 == 0)
            {
                _5096 = _3385;
            }
            else
            {
                if (_5099 == 2)
                {
                    _5096 = _3882;
                }
                else
                {
                    if (_5099 == 3)
                    {
                        _5096 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5096 = _4799;
                    }
                }
            }
            int _5116 = S1_ALPHA_ARG2 & 15;
            vec4 _5113;
            if (_5116 == 0)
            {
                _5113 = _3385;
            }
            else
            {
                if (_5116 == 2)
                {
                    _5113 = _3882;
                }
                else
                {
                    if (_5116 == 3)
                    {
                        _5113 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5113 = _4799;
                    }
                }
            }
            vec4 _5130;
            if (S1_ALPHA_OP == 2)
            {
                _5130 = _5096;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5130 = _5113;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5130 = _5096 * _5113;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5130 = (_5096 * _5113) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5130 = _5096 + _5113;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5130 = mix(_5113, _5096, vec4(_3882.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5130 = mix(_5113, _5096, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5130 = mix(_5113, _5096, vec4(_4799.w));
                                        }
                                        else
                                        {
                                            _5130 = _4799;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4799 = vec4(_5047.xyz, _5130.w);
        }
        if (STAGES > 2)
        {
            int _5193 = S2_COLOR_ARG1 & 15;
            vec4 _5190;
            if (_5193 == 0)
            {
                _5190 = _3385;
            }
            else
            {
                if (_5193 == 2)
                {
                    _5190 = _3960;
                }
                else
                {
                    if (_5193 == 3)
                    {
                        _5190 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5190 = _4799;
                    }
                }
            }
            int _5210 = S2_COLOR_ARG2 & 15;
            vec4 _5207;
            if (_5210 == 0)
            {
                _5207 = _3385;
            }
            else
            {
                if (_5210 == 2)
                {
                    _5207 = _3960;
                }
                else
                {
                    if (_5210 == 3)
                    {
                        _5207 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5207 = _4799;
                    }
                }
            }
            vec4 _5224;
            if (S2_COLOR_OP == 2)
            {
                _5224 = _5190;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _5224 = _5207;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _5224 = _5190 * _5207;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _5224 = (_5190 * _5207) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _5224 = _5190 + _5207;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _5224 = mix(_5207, _5190, vec4(_3960.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _5224 = mix(_5207, _5190, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _5224 = mix(_5207, _5190, vec4(_4799.w));
                                        }
                                        else
                                        {
                                            _5224 = _4799;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5276 = S2_ALPHA_ARG1 & 15;
            vec4 _5273;
            if (_5276 == 0)
            {
                _5273 = _3385;
            }
            else
            {
                if (_5276 == 2)
                {
                    _5273 = _3960;
                }
                else
                {
                    if (_5276 == 3)
                    {
                        _5273 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5273 = _4799;
                    }
                }
            }
            int _5293 = S2_ALPHA_ARG2 & 15;
            vec4 _5290;
            if (_5293 == 0)
            {
                _5290 = _3385;
            }
            else
            {
                if (_5293 == 2)
                {
                    _5290 = _3960;
                }
                else
                {
                    if (_5293 == 3)
                    {
                        _5290 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5290 = _4799;
                    }
                }
            }
            vec4 _5307;
            if (S2_ALPHA_OP == 2)
            {
                _5307 = _5273;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _5307 = _5290;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _5307 = _5273 * _5290;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _5307 = (_5273 * _5290) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _5307 = _5273 + _5290;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _5307 = mix(_5290, _5273, vec4(_3960.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _5307 = mix(_5290, _5273, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _5307 = mix(_5290, _5273, vec4(_4799.w));
                                        }
                                        else
                                        {
                                            _5307 = _4799;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4799 = vec4(_5224.xyz, _5307.w);
        }
        if (STAGES > 3)
        {
            int _5370 = S3_COLOR_ARG1 & 15;
            vec4 _5367;
            if (_5370 == 0)
            {
                _5367 = _3385;
            }
            else
            {
                if (_5370 == 2)
                {
                    _5367 = _4038;
                }
                else
                {
                    if (_5370 == 3)
                    {
                        _5367 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5367 = _4799;
                    }
                }
            }
            int _5387 = S3_COLOR_ARG2 & 15;
            vec4 _5384;
            if (_5387 == 0)
            {
                _5384 = _3385;
            }
            else
            {
                if (_5387 == 2)
                {
                    _5384 = _4038;
                }
                else
                {
                    if (_5387 == 3)
                    {
                        _5384 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5384 = _4799;
                    }
                }
            }
            vec4 _5401;
            if (S3_COLOR_OP == 2)
            {
                _5401 = _5367;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _5401 = _5384;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _5401 = _5367 * _5384;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _5401 = (_5367 * _5384) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _5401 = _5367 + _5384;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _5401 = mix(_5384, _5367, vec4(_4038.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _5401 = mix(_5384, _5367, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _5401 = mix(_5384, _5367, vec4(_4799.w));
                                        }
                                        else
                                        {
                                            _5401 = _4799;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5453 = S3_ALPHA_ARG1 & 15;
            vec4 _5450;
            if (_5453 == 0)
            {
                _5450 = _3385;
            }
            else
            {
                if (_5453 == 2)
                {
                    _5450 = _4038;
                }
                else
                {
                    if (_5453 == 3)
                    {
                        _5450 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5450 = _4799;
                    }
                }
            }
            int _5470 = S3_ALPHA_ARG2 & 15;
            vec4 _5467;
            if (_5470 == 0)
            {
                _5467 = _3385;
            }
            else
            {
                if (_5470 == 2)
                {
                    _5467 = _4038;
                }
                else
                {
                    if (_5470 == 3)
                    {
                        _5467 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5467 = _4799;
                    }
                }
            }
            vec4 _5484;
            if (S3_ALPHA_OP == 2)
            {
                _5484 = _5450;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _5484 = _5467;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _5484 = _5450 * _5467;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _5484 = (_5450 * _5467) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _5484 = _5450 + _5467;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _5484 = mix(_5467, _5450, vec4(_4038.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _5484 = mix(_5467, _5450, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _5484 = mix(_5467, _5450, vec4(_4799.w));
                                        }
                                        else
                                        {
                                            _5484 = _4799;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4799 = vec4(_5401.xyz, _5484.w);
        }
        _9077 = _4799;
        vec4 _5534;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _5534 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _3140);
                break;
            }
            _5534 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _3140);
            break;
        } while(false);
        vec4 _5578;
        if (STAGES > 0)
        {
            int _5618 = S0_COLOR_ARG1 & 15;
            vec4 _5615;
            if (_5618 == 0)
            {
                _5615 = _5534;
            }
            else
            {
                if (_5618 == 2)
                {
                    _5615 = _3804;
                }
                else
                {
                    if (_5618 == 3)
                    {
                        _5615 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5615 = _5534;
                    }
                }
            }
            int _5635 = S0_COLOR_ARG2 & 15;
            vec4 _5632;
            if (_5635 == 0)
            {
                _5632 = _5534;
            }
            else
            {
                if (_5635 == 2)
                {
                    _5632 = _3804;
                }
                else
                {
                    if (_5635 == 3)
                    {
                        _5632 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5632 = _5534;
                    }
                }
            }
            vec4 _5649;
            if (S0_COLOR_OP == 2)
            {
                _5649 = _5615;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _5649 = _5632;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _5649 = _5615 * _5632;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _5649 = (_5615 * _5632) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _5649 = _5615 + _5632;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _5649 = mix(_5632, _5615, vec4(_3804.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _5649 = mix(_5632, _5615, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _5649 = mix(_5632, _5615, vec4(_5534.w));
                                        }
                                        else
                                        {
                                            _5649 = _5534;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5701 = S0_ALPHA_ARG1 & 15;
            vec4 _5698;
            if (_5701 == 0)
            {
                _5698 = _5534;
            }
            else
            {
                if (_5701 == 2)
                {
                    _5698 = _3804;
                }
                else
                {
                    if (_5701 == 3)
                    {
                        _5698 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5698 = _5534;
                    }
                }
            }
            int _5718 = S0_ALPHA_ARG2 & 15;
            vec4 _5715;
            if (_5718 == 0)
            {
                _5715 = _5534;
            }
            else
            {
                if (_5718 == 2)
                {
                    _5715 = _3804;
                }
                else
                {
                    if (_5718 == 3)
                    {
                        _5715 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5715 = _5534;
                    }
                }
            }
            vec4 _5732;
            if (S0_ALPHA_OP == 2)
            {
                _5732 = _5698;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _5732 = _5715;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _5732 = _5698 * _5715;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _5732 = (_5698 * _5715) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _5732 = _5698 + _5715;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _5732 = mix(_5715, _5698, vec4(_3804.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _5732 = mix(_5715, _5698, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _5732 = mix(_5715, _5698, vec4(_5534.w));
                                        }
                                        else
                                        {
                                            _5732 = _5534;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5578 = vec4(_5649.xyz, _5732.w);
        }
        else
        {
            _5578 = _5534;
        }
        if (STAGES > 1)
        {
            int _5795 = S1_COLOR_ARG1 & 15;
            vec4 _5792;
            if (_5795 == 0)
            {
                _5792 = _5534;
            }
            else
            {
                if (_5795 == 2)
                {
                    _5792 = _3882;
                }
                else
                {
                    if (_5795 == 3)
                    {
                        _5792 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5792 = _5578;
                    }
                }
            }
            int _5812 = S1_COLOR_ARG2 & 15;
            vec4 _5809;
            if (_5812 == 0)
            {
                _5809 = _5534;
            }
            else
            {
                if (_5812 == 2)
                {
                    _5809 = _3882;
                }
                else
                {
                    if (_5812 == 3)
                    {
                        _5809 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5809 = _5578;
                    }
                }
            }
            vec4 _5826;
            if (S1_COLOR_OP == 2)
            {
                _5826 = _5792;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _5826 = _5809;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _5826 = _5792 * _5809;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _5826 = (_5792 * _5809) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _5826 = _5792 + _5809;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _5826 = mix(_5809, _5792, vec4(_3882.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _5826 = mix(_5809, _5792, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _5826 = mix(_5809, _5792, vec4(_5578.w));
                                        }
                                        else
                                        {
                                            _5826 = _5578;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5878 = S1_ALPHA_ARG1 & 15;
            vec4 _5875;
            if (_5878 == 0)
            {
                _5875 = _5534;
            }
            else
            {
                if (_5878 == 2)
                {
                    _5875 = _3882;
                }
                else
                {
                    if (_5878 == 3)
                    {
                        _5875 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5875 = _5578;
                    }
                }
            }
            int _5895 = S1_ALPHA_ARG2 & 15;
            vec4 _5892;
            if (_5895 == 0)
            {
                _5892 = _5534;
            }
            else
            {
                if (_5895 == 2)
                {
                    _5892 = _3882;
                }
                else
                {
                    if (_5895 == 3)
                    {
                        _5892 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5892 = _5578;
                    }
                }
            }
            vec4 _5909;
            if (S1_ALPHA_OP == 2)
            {
                _5909 = _5875;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5909 = _5892;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5909 = _5875 * _5892;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5909 = (_5875 * _5892) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5909 = _5875 + _5892;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5909 = mix(_5892, _5875, vec4(_3882.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5909 = mix(_5892, _5875, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5909 = mix(_5892, _5875, vec4(_5578.w));
                                        }
                                        else
                                        {
                                            _5909 = _5578;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5578 = vec4(_5826.xyz, _5909.w);
        }
        if (STAGES > 2)
        {
            int _5972 = S2_COLOR_ARG1 & 15;
            vec4 _5969;
            if (_5972 == 0)
            {
                _5969 = _5534;
            }
            else
            {
                if (_5972 == 2)
                {
                    _5969 = _3960;
                }
                else
                {
                    if (_5972 == 3)
                    {
                        _5969 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5969 = _5578;
                    }
                }
            }
            int _5989 = S2_COLOR_ARG2 & 15;
            vec4 _5986;
            if (_5989 == 0)
            {
                _5986 = _5534;
            }
            else
            {
                if (_5989 == 2)
                {
                    _5986 = _3960;
                }
                else
                {
                    if (_5989 == 3)
                    {
                        _5986 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5986 = _5578;
                    }
                }
            }
            vec4 _6003;
            if (S2_COLOR_OP == 2)
            {
                _6003 = _5969;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _6003 = _5986;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _6003 = _5969 * _5986;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _6003 = (_5969 * _5986) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _6003 = _5969 + _5986;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _6003 = mix(_5986, _5969, vec4(_3960.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _6003 = mix(_5986, _5969, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _6003 = mix(_5986, _5969, vec4(_5578.w));
                                        }
                                        else
                                        {
                                            _6003 = _5578;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _6055 = S2_ALPHA_ARG1 & 15;
            vec4 _6052;
            if (_6055 == 0)
            {
                _6052 = _5534;
            }
            else
            {
                if (_6055 == 2)
                {
                    _6052 = _3960;
                }
                else
                {
                    if (_6055 == 3)
                    {
                        _6052 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6052 = _5578;
                    }
                }
            }
            int _6072 = S2_ALPHA_ARG2 & 15;
            vec4 _6069;
            if (_6072 == 0)
            {
                _6069 = _5534;
            }
            else
            {
                if (_6072 == 2)
                {
                    _6069 = _3960;
                }
                else
                {
                    if (_6072 == 3)
                    {
                        _6069 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6069 = _5578;
                    }
                }
            }
            vec4 _6086;
            if (S2_ALPHA_OP == 2)
            {
                _6086 = _6052;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _6086 = _6069;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _6086 = _6052 * _6069;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _6086 = (_6052 * _6069) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _6086 = _6052 + _6069;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _6086 = mix(_6069, _6052, vec4(_3960.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _6086 = mix(_6069, _6052, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _6086 = mix(_6069, _6052, vec4(_5578.w));
                                        }
                                        else
                                        {
                                            _6086 = _5578;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5578 = vec4(_6003.xyz, _6086.w);
        }
        if (STAGES > 3)
        {
            int _6149 = S3_COLOR_ARG1 & 15;
            vec4 _6146;
            if (_6149 == 0)
            {
                _6146 = _5534;
            }
            else
            {
                if (_6149 == 2)
                {
                    _6146 = _4038;
                }
                else
                {
                    if (_6149 == 3)
                    {
                        _6146 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6146 = _5578;
                    }
                }
            }
            int _6166 = S3_COLOR_ARG2 & 15;
            vec4 _6163;
            if (_6166 == 0)
            {
                _6163 = _5534;
            }
            else
            {
                if (_6166 == 2)
                {
                    _6163 = _4038;
                }
                else
                {
                    if (_6166 == 3)
                    {
                        _6163 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6163 = _5578;
                    }
                }
            }
            vec4 _6180;
            if (S3_COLOR_OP == 2)
            {
                _6180 = _6146;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _6180 = _6163;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _6180 = _6146 * _6163;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _6180 = (_6146 * _6163) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _6180 = _6146 + _6163;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _6180 = mix(_6163, _6146, vec4(_4038.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _6180 = mix(_6163, _6146, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _6180 = mix(_6163, _6146, vec4(_5578.w));
                                        }
                                        else
                                        {
                                            _6180 = _5578;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _6232 = S3_ALPHA_ARG1 & 15;
            vec4 _6229;
            if (_6232 == 0)
            {
                _6229 = _5534;
            }
            else
            {
                if (_6232 == 2)
                {
                    _6229 = _4038;
                }
                else
                {
                    if (_6232 == 3)
                    {
                        _6229 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6229 = _5578;
                    }
                }
            }
            int _6249 = S3_ALPHA_ARG2 & 15;
            vec4 _6246;
            if (_6249 == 0)
            {
                _6246 = _5534;
            }
            else
            {
                if (_6249 == 2)
                {
                    _6246 = _4038;
                }
                else
                {
                    if (_6249 == 3)
                    {
                        _6246 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _6246 = _5578;
                    }
                }
            }
            vec4 _6263;
            if (S3_ALPHA_OP == 2)
            {
                _6263 = _6229;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _6263 = _6246;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _6263 = _6229 * _6246;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _6263 = (_6229 * _6246) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _6263 = _6229 + _6246;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _6263 = mix(_6246, _6229, vec4(_4038.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _6263 = mix(_6246, _6229, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _6263 = mix(_6246, _6229, vec4(_5578.w));
                                        }
                                        else
                                        {
                                            _6263 = _5578;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5578 = vec4(_6180.xyz, _6263.w);
        }
        _9078 = _5578;
    }
    if (ALPHA_TEST != 0)
    {
        if (_9076.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _9083 = _9076;
    vec4 _9084 = _9077;
    vec4 _9085 = _9078;
    vec4 _6313;
    do
    {
        float _6523;
        if (vView.w != 0.0)
        {
            _6523 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _6523 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _6548 = clamp(_9083.xyz, vec3(0.0), vec3(1.0));
            vec3 _6335 = _6548 * clamp(_9083.w, 0.0, 1.0);
            vec3 _6554 = abs(_6335);
            vec3 _6556 = _6554 * vec3(0.077399380505084991455078125);
            vec3 _6561 = pow((_6554 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6549;
            if (_6554.x <= 0.040449999272823333740234375)
            {
                _6549 = _6556.x;
            }
            else
            {
                _6549 = _6561.x;
            }
            float _6550;
            if (_6554.y <= 0.040449999272823333740234375)
            {
                _6550 = _6556.y;
            }
            else
            {
                _6550 = _6561.y;
            }
            float _6551;
            if (_6554.z <= 0.040449999272823333740234375)
            {
                _6551 = _6556.z;
            }
            else
            {
                _6551 = _6561.z;
            }
            vec3 _6596 = abs(_6548);
            vec3 _6598 = _6596 * vec3(0.077399380505084991455078125);
            vec3 _6603 = pow((_6596 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6591;
            if (_6596.x <= 0.040449999272823333740234375)
            {
                _6591 = _6598.x;
            }
            else
            {
                _6591 = _6603.x;
            }
            float _6592;
            if (_6596.y <= 0.040449999272823333740234375)
            {
                _6592 = _6598.y;
            }
            else
            {
                _6592 = _6603.y;
            }
            float _6593;
            if (_6596.z <= 0.040449999272823333740234375)
            {
                _6593 = _6598.z;
            }
            else
            {
                _6593 = _6603.z;
            }
            _6313 = vec4(min((vec3(ivec3(sign(_6335))) * vec3(_6549, _6550, _6551)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_6548))) * vec3(_6591, _6592, _6593)) * _6523, 1.0);
            break;
        }
        vec3 _6635 = clamp(_9083.xyz, vec3(0.0), vec3(1.0));
        vec3 _6641 = abs(_6635);
        vec3 _6643 = _6641 * vec3(0.077399380505084991455078125);
        vec3 _6648 = pow((_6641 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _6636;
        if (_6641.x <= 0.040449999272823333740234375)
        {
            _6636 = _6643.x;
        }
        else
        {
            _6636 = _6648.x;
        }
        float _6637;
        if (_6641.y <= 0.040449999272823333740234375)
        {
            _6637 = _6643.y;
        }
        else
        {
            _6637 = _6648.y;
        }
        float _6638;
        if (_6641.z <= 0.040449999272823333740234375)
        {
            _6638 = _6643.z;
        }
        else
        {
            _6638 = _6648.z;
        }
        vec3 _6677 = vec3(ivec3(sign(_6635))) * vec3(_6636, _6637, _6638);
        vec3 _6314;
        if ((SceneObject_1.gObjectFlags.x & 262144) != 0)
        {
            vec3 _6365 = SceneLights_1.gInterior.xyz + (SceneLights_1.gInteriorSun.xyz * texelFetch(tex4, ivec2(0), 0).x);
            if ((SceneObject_1.gObjectFlags.x & 2) != 0)
            {
                vec3 _6725 = clamp(_9085.xyz, vec3(0.0), vec3(1.0));
                vec3 _6731 = abs(_6725);
                vec3 _6733 = _6731 * vec3(0.077399380505084991455078125);
                vec3 _6738 = pow((_6731 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _6726;
                if (_6731.x <= 0.040449999272823333740234375)
                {
                    _6726 = _6733.x;
                }
                else
                {
                    _6726 = _6738.x;
                }
                float _6727;
                if (_6731.y <= 0.040449999272823333740234375)
                {
                    _6727 = _6733.y;
                }
                else
                {
                    _6727 = _6738.y;
                }
                float _6728;
                if (_6731.z <= 0.040449999272823333740234375)
                {
                    _6728 = _6733.z;
                }
                else
                {
                    _6728 = _6738.z;
                }
                vec3 _6770 = clamp(_9084.xyz, vec3(0.0), vec3(1.0));
                vec3 _6776 = abs(_6770);
                vec3 _6778 = _6776 * vec3(0.077399380505084991455078125);
                vec3 _6783 = pow((_6776 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _6771;
                if (_6776.x <= 0.040449999272823333740234375)
                {
                    _6771 = _6778.x;
                }
                else
                {
                    _6771 = _6783.x;
                }
                float _6772;
                if (_6776.y <= 0.040449999272823333740234375)
                {
                    _6772 = _6778.y;
                }
                else
                {
                    _6772 = _6783.y;
                }
                float _6773;
                if (_6776.z <= 0.040449999272823333740234375)
                {
                    _6773 = _6778.z;
                }
                else
                {
                    _6773 = _6783.z;
                }
                _6314 = ((vec3(ivec3(sign(_6725))) * vec3(_6726, _6727, _6728)) * SceneLights_1.gInterior.w) + (max(_6677 - (vec3(ivec3(sign(_6770))) * vec3(_6771, _6772, _6773)), vec3(0.0)) * _6365);
            }
            else
            {
                vec3 _6680 = clamp(SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0));
                vec3 _6686 = abs(_6680);
                vec3 _6688 = _6686 * vec3(0.077399380505084991455078125);
                vec3 _6693 = pow((_6686 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _6681;
                if (_6686.x <= 0.040449999272823333740234375)
                {
                    _6681 = _6688.x;
                }
                else
                {
                    _6681 = _6693.x;
                }
                float _6682;
                if (_6686.y <= 0.040449999272823333740234375)
                {
                    _6682 = _6688.y;
                }
                else
                {
                    _6682 = _6693.y;
                }
                float _6683;
                if (_6686.z <= 0.040449999272823333740234375)
                {
                    _6683 = _6688.z;
                }
                else
                {
                    _6683 = _6693.z;
                }
                _6314 = _6677 * (((vec3(ivec3(sign(_6680))) * vec3(_6681, _6682, _6683)) * SceneLights_1.gInterior.w) + _6365);
            }
            vec3 _6818 = abs(SceneEnvironment_1.gFogColor.xyz);
            vec3 _6820 = _6818 * vec3(0.077399380505084991455078125);
            vec3 _6825 = pow((_6818 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6813;
            if (_6818.x <= 0.040449999272823333740234375)
            {
                _6813 = _6820.x;
            }
            else
            {
                _6813 = _6825.x;
            }
            float _6814;
            if (_6818.y <= 0.040449999272823333740234375)
            {
                _6814 = _6820.y;
            }
            else
            {
                _6814 = _6825.y;
            }
            float _6815;
            if (_6818.z <= 0.040449999272823333740234375)
            {
                _6815 = _6820.z;
            }
            else
            {
                _6815 = _6825.z;
            }
            _6313 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_6813, _6814, _6815), _6314, vec3(_6523)), _9083.w);
            break;
        }
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _6857 = clamp(_9084.xyz, vec3(0.0), vec3(1.0));
            vec3 _6863 = abs(_6857);
            vec3 _6865 = _6863 * vec3(0.077399380505084991455078125);
            vec3 _6870 = pow((_6863 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6858;
            if (_6863.x <= 0.040449999272823333740234375)
            {
                _6858 = _6865.x;
            }
            else
            {
                _6858 = _6870.x;
            }
            float _6859;
            if (_6863.y <= 0.040449999272823333740234375)
            {
                _6859 = _6865.y;
            }
            else
            {
                _6859 = _6870.y;
            }
            float _6860;
            if (_6863.z <= 0.040449999272823333740234375)
            {
                _6860 = _6865.z;
            }
            else
            {
                _6860 = _6870.z;
            }
            vec3 _6899 = vec3(ivec3(sign(_6857))) * vec3(_6858, _6859, _6860);
            vec3 _6419 = normalize(-vView.xyz);
            float _6423 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _6315 = vec3(0.0);
            vec3 _6316 = vec3(0.0);
            vec3 _6431 = (vView.xyz * SceneLights_1.gLateParams.z) + (_3104 * SceneLights_1.gLateParams.w);
            float _6317 = 1.0;
            int _6318 = 0;
            vec3 _6902 = clamp(_9085.xyz, vec3(0.0), vec3(1.0));
            vec3 _6908 = abs(_6902);
            vec3 _6910 = _6908 * vec3(0.077399380505084991455078125);
            vec3 _6915 = pow((_6908 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6903;
            if (_6908.x <= 0.040449999272823333740234375)
            {
                _6903 = _6910.x;
            }
            else
            {
                _6903 = _6915.x;
            }
            float _6904;
            if (_6908.y <= 0.040449999272823333740234375)
            {
                _6904 = _6910.y;
            }
            else
            {
                _6904 = _6915.y;
            }
            float _6905;
            if (_6908.z <= 0.040449999272823333740234375)
            {
                _6905 = _6910.z;
            }
            else
            {
                _6905 = _6915.z;
            }
            vec3 _6944 = vec3(ivec3(sign(_6902))) * vec3(_6903, _6904, _6905);
            float _6319;
            float _6958;
            bool _6962;
            float _6963;
            float _7113;
            bool _7114;
            float _7143;
            bool _7156;
            bool _7158;
            float _7159;
            float _7251;
            bool _7270;
            int _7271;
            float _7272;
            float _7357;
            bool _7358;
            float _7402;
            bool _7403;
            float _7432;
            bool _7473;
            int _7474;
            float _7475;
            float _7560;
            bool _7561;
            float _7605;
            bool _7606;
            float _7635;
            float _7677;
            float _7694;
            bool _7695;
            float _7795;
            float _7817;
            float _7839;
            float _7861;
            float _7883;
            vec4 _7904;
            vec4 _7905;
            vec4 _7906;
            vec4 _7907;
            float _8106;
            float _8180;
            float _8202;
            float _8224;
            float _8241;
            bool _8242;
            float _8342;
            float _8364;
            float _8386;
            float _8408;
            float _8430;
            vec4 _8451;
            vec4 _8452;
            vec4 _8453;
            vec4 _8454;
            float _8653;
            float _8727;
            float _8749;
            float _8771;
            float _8772;
            vec3 _8773;
            vec3 _8774;
            vec2 _9000;
            float _9001;
            int _9002;
            float _9003;
            float _9004;
            vec2 _9027;
            float _9028;
            int _9029;
            float _9030;
            float _9031;
            vec4 _9093;
            float _9094;
            float _9095;
            vec4 _9114;
            float _9115;
            float _9116;
            for (;;)
            {
                if (!(_6318 < 10))
                {
                    break;
                }
                if (_6318 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_6318].shadow.x > 0.5)
                {
                    do
                    {
                        int _6971 = int(SceneLights_1.gObjectLights.data[_6318].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_6318].shadow.y <= 0.0)
                        {
                            _6958 = 1.0;
                            break;
                        }
                        float _6961 = 0.0;
                        if (_6971 == 16)
                        {
                            _7155 = false;
                            do
                            {
                                int _7167 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _6961 = 0.0;
                                int _7157 = 0;
                                for (;;)
                                {
                                    bool _7175_ladder_break = false;
                                    do
                                    {
                                        if (!(_7157 < 4))
                                        {
                                            _7175_ladder_break = true;
                                            break;
                                        }
                                        if (_7157 >= _7167)
                                        {
                                            _7175_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _7251 = length(_6431 - DeferredShadows_1.gCascadeCenter.data[_7157].xyz);
                                        }
                                        else
                                        {
                                            _7251 = _6431.z;
                                        }
                                        if (_7251 > DeferredShadows_1.gCascadeSplit[_7157])
                                        {
                                            _7158 = true;
                                        }
                                        else
                                        {
                                            int _7279 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _7358 = true;
                                                }
                                                else
                                                {
                                                    _7358 = DeferredShadows_1.gCascadeTexel[_7157] <= 0.0;
                                                }
                                                if (_7358)
                                                {
                                                    _7357 = 1.0;
                                                    break;
                                                }
                                                _7357 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_7157]);
                                                break;
                                            } while(false);
                                            if (_7279 >= 3)
                                            {
                                                _7270 = _7279 <= 5;
                                            }
                                            else
                                            {
                                                _7270 = false;
                                            }
                                            if (_7270)
                                            {
                                                _7271 = clamp(int(floor((((float(3 + (2 * (_7279 - 3))) * _7357) - 1.0) * 0.5) + 0.5)), 1, _7279 + (-2)) + 2;
                                                _7272 = 1.0;
                                            }
                                            else
                                            {
                                                _7271 = _7279;
                                                _7272 = _7357;
                                            }
                                            do
                                            {
                                                if (_7271 == 1)
                                                {
                                                    _7402 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_7271 == 2)
                                                {
                                                    _7403 = true;
                                                }
                                                else
                                                {
                                                    _7403 = _7271 == 6;
                                                }
                                                if (_7403)
                                                {
                                                    _7402 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_7271 >= 3)
                                                {
                                                    _7403 = _7271 <= 5;
                                                }
                                                else
                                                {
                                                    _7403 = false;
                                                }
                                                if (_7403)
                                                {
                                                    _7402 = float(_7271 - 3) + 1.5;
                                                    break;
                                                }
                                                _7402 = 0.0;
                                                break;
                                            } while(false);
                                            float _7295 = _7272;
                                            float _7296 = _7402 * _7295;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _7432 = max(1.0, _7296);
                                            }
                                            else
                                            {
                                                _7432 = 1.0;
                                            }
                                            vec3 _7304 = _6431 + (_3104 * ((SceneLights_1.gObjectLights.data[_6318].shadow.z * _7432) * DeferredShadows_1.gCascadeTexel[_7157]));
                                            int _7446 = _7157 * 4;
                                            vec3 _7472 = (((DeferredShadows_1.gCascadeMatrix.data[_7446].xyz * _7304.x) + (DeferredShadows_1.gCascadeMatrix.data[_7446 + 1].xyz * _7304.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7446 + 2].xyz * _7304.z)) + DeferredShadows_1.gCascadeMatrix.data[_7446 + 3].xyz;
                                            float _7310 = (_7296 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _7311 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _7313 = 1.0 - _7311;
                                            float _7316 = _7472.z;
                                            _9093 = vec4(_7311, _7311, _7313, _7313);
                                            _9094 = float(_7157);
                                            _9095 = _7316;
                                            _9000 = _7472.xy;
                                            _9001 = DeferredShadows_1.gCascadeParams.z * _7272;
                                            _9002 = _7271;
                                            _9003 = DeferredShadows_1.gCascadePcf.y;
                                            if (_7316 >= 1.0)
                                            {
                                                _7272 = 1.0;
                                            }
                                            else
                                            {
                                                _7272 = -1.0;
                                            }
                                            _9004 = _7272;
                                            float _7334 = _7472.x;
                                            if (_7334 < _7310)
                                            {
                                                _7270 = true;
                                            }
                                            else
                                            {
                                                _7270 = _7472.y < _7310;
                                            }
                                            if (_7270)
                                            {
                                                _7270 = true;
                                            }
                                            else
                                            {
                                                _7270 = _7334 > (1.0 - _7310);
                                            }
                                            if (_7270)
                                            {
                                                _7270 = true;
                                            }
                                            else
                                            {
                                                _7270 = _7472.y > (1.0 - _7310);
                                            }
                                            _7158 = !(!_7270);
                                        }
                                        if (_7158)
                                        {
                                            break;
                                        }
                                        _9114 = _9093;
                                        _9115 = _9094;
                                        _9116 = _9095;
                                        _9027 = _9000;
                                        _9028 = _9001;
                                        _9029 = _9002;
                                        _9030 = _9003;
                                        _9031 = _9004;
                                        if (_7157 > 0)
                                        {
                                            _7159 = DeferredShadows_1.gCascadeSplit[_7157 - 1];
                                        }
                                        else
                                        {
                                            _7159 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _7216 = (DeferredShadows_1.gCascadeSplit[_7157] - _7159) * DeferredShadows_1.gCascadeParams.y;
                                        if (_7216 > 0.0)
                                        {
                                            _7159 = clamp((_7251 - (DeferredShadows_1.gCascadeSplit[_7157] - _7216)) / _7216, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _7159 = 0.0;
                                        }
                                        _6961 = _7159;
                                        if (_7159 > 0.0)
                                        {
                                            if ((_7157 + 1) >= _7167)
                                            {
                                                _9031 = 1.0;
                                            }
                                            else
                                            {
                                                int _7233 = _7157 + 1;
                                                int _7482 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _7561 = true;
                                                    }
                                                    else
                                                    {
                                                        _7561 = DeferredShadows_1.gCascadeTexel[_7233] <= 0.0;
                                                    }
                                                    if (_7561)
                                                    {
                                                        _7560 = 1.0;
                                                        break;
                                                    }
                                                    _7560 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_7233]);
                                                    break;
                                                } while(false);
                                                if (_7482 >= 3)
                                                {
                                                    _7473 = _7482 <= 5;
                                                }
                                                else
                                                {
                                                    _7473 = false;
                                                }
                                                if (_7473)
                                                {
                                                    _7474 = clamp(int(floor((((float(3 + (2 * (_7482 - 3))) * _7560) - 1.0) * 0.5) + 0.5)), 1, _7482 + (-2)) + 2;
                                                    _7475 = 1.0;
                                                }
                                                else
                                                {
                                                    _7474 = _7482;
                                                    _7475 = _7560;
                                                }
                                                do
                                                {
                                                    if (_7474 == 1)
                                                    {
                                                        _7605 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_7474 == 2)
                                                    {
                                                        _7606 = true;
                                                    }
                                                    else
                                                    {
                                                        _7606 = _7474 == 6;
                                                    }
                                                    if (_7606)
                                                    {
                                                        _7605 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_7474 >= 3)
                                                    {
                                                        _7606 = _7474 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _7606 = false;
                                                    }
                                                    if (_7606)
                                                    {
                                                        _7605 = float(_7474 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _7605 = 0.0;
                                                    break;
                                                } while(false);
                                                float _7498 = _7475;
                                                float _7499 = _7605 * _7498;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _7635 = max(1.0, _7499);
                                                }
                                                else
                                                {
                                                    _7635 = 1.0;
                                                }
                                                vec3 _7507 = _6431 + (_3104 * ((SceneLights_1.gObjectLights.data[_6318].shadow.z * _7635) * DeferredShadows_1.gCascadeTexel[_7233]));
                                                int _7649 = _7233 * 4;
                                                vec3 _7675 = (((DeferredShadows_1.gCascadeMatrix.data[_7649].xyz * _7507.x) + (DeferredShadows_1.gCascadeMatrix.data[_7649 + 1].xyz * _7507.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7649 + 2].xyz * _7507.z)) + DeferredShadows_1.gCascadeMatrix.data[_7649 + 3].xyz;
                                                float _7513 = (_7499 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _7514 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _7516 = 1.0 - _7514;
                                                float _7519 = _7675.z;
                                                _9114 = vec4(_7514, _7514, _7516, _7516);
                                                _9115 = float(_7233);
                                                _9116 = _7519;
                                                _9027 = _7675.xy;
                                                _9028 = DeferredShadows_1.gCascadeParams.z * _7475;
                                                _9029 = _7474;
                                                _9030 = DeferredShadows_1.gCascadePcf.y;
                                                if (_7519 >= 1.0)
                                                {
                                                    _7475 = 1.0;
                                                }
                                                else
                                                {
                                                    _7475 = -1.0;
                                                }
                                                _9031 = _7475;
                                                float _7537 = _7675.x;
                                                if (_7537 < _7513)
                                                {
                                                    _7473 = true;
                                                }
                                                else
                                                {
                                                    _7473 = _7675.y < _7513;
                                                }
                                                if (_7473)
                                                {
                                                    _7473 = true;
                                                }
                                                else
                                                {
                                                    _7473 = _7537 > (1.0 - _7513);
                                                }
                                                if (_7473)
                                                {
                                                    _7473 = true;
                                                }
                                                else
                                                {
                                                    _7473 = _7675.y > (1.0 - _7513);
                                                }
                                                if (!(!_7473))
                                                {
                                                    _6961 = 0.0;
                                                }
                                            }
                                        }
                                        _7155 = true;
                                        _7156 = true;
                                        _7175_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_7175_ladder_break)
                                    {
                                        break;
                                    }
                                    _7157++;
                                    continue;
                                }
                                if (_7155)
                                {
                                    break;
                                }
                                _7155 = true;
                                _7156 = false;
                                break;
                            } while(false);
                            if (!_7156)
                            {
                                _6958 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_6971 < 0)
                            {
                                _6962 = true;
                            }
                            else
                            {
                                _6962 = _6971 >= 16;
                            }
                            if (_6962)
                            {
                                _6958 = 1.0;
                                break;
                            }
                            int _6990 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_6990 == 1)
                                {
                                    _7113 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_6990 == 2)
                                {
                                    _7114 = true;
                                }
                                else
                                {
                                    _7114 = _6990 == 6;
                                }
                                if (_7114)
                                {
                                    _7113 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_6990 >= 3)
                                {
                                    _7114 = _6990 <= 5;
                                }
                                else
                                {
                                    _7114 = false;
                                }
                                if (_7114)
                                {
                                    _7113 = float(_6990 - 3) + 1.5;
                                    break;
                                }
                                _7113 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _7143 = max(1.0, _7113);
                            }
                            else
                            {
                                _7143 = 1.0;
                            }
                            vec3 _7003 = _6431 + (_3104 * ((SceneLights_1.gObjectLights.data[_6318].shadow.z * _7143) * length(SceneLights_1.gObjectLights.data[_6318].position.xyz - _6431)));
                            int _7004 = _6971 * 4;
                            vec4 _7026 = (((DeferredShadows_1.gShadowMatrix.data[_7004] * _7003.x) + (DeferredShadows_1.gShadowMatrix.data[_7004 + 1] * _7003.y)) + (DeferredShadows_1.gShadowMatrix.data[_7004 + 2] * _7003.z)) + DeferredShadows_1.gShadowMatrix.data[_7004 + 3];
                            float _7027 = _7026.w;
                            if (_7027 <= 0.0)
                            {
                                _6958 = 1.0;
                                break;
                            }
                            vec3 _7033 = _7026.xyz / vec3(_7027);
                            float _7038 = _7033.z;
                            if (_7038 >= 1.0)
                            {
                                _6962 = true;
                            }
                            else
                            {
                                _6962 = _7033.x < DeferredShadows_1.gShadowRect.data[_6971].x;
                            }
                            if (_6962)
                            {
                                _6962 = true;
                            }
                            else
                            {
                                _6962 = _7033.y < DeferredShadows_1.gShadowRect.data[_6971].y;
                            }
                            if (_6962)
                            {
                                _6962 = true;
                            }
                            else
                            {
                                _6962 = _7033.x > DeferredShadows_1.gShadowRect.data[_6971].z;
                            }
                            if (_6962)
                            {
                                _6962 = true;
                            }
                            else
                            {
                                _6962 = _7033.y > DeferredShadows_1.gShadowRect.data[_6971].w;
                            }
                            if (_6962)
                            {
                                _6958 = 1.0;
                                break;
                            }
                            float _7072 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _7080 = vec4(DeferredShadows_1.gShadowRect.data[_6971].xy + vec2(_7072), DeferredShadows_1.gShadowRect.data[_6971].zw - vec2(_7072));
                            _9093 = _7080;
                            _9094 = -1.0;
                            _9095 = _7038;
                            vec2 _7083 = _7033.xy;
                            _9000 = _7083;
                            _9001 = DeferredShadows_1.gShadowParams.x;
                            _9002 = _6990;
                            _9003 = DeferredShadows_1.gShadowParams.z;
                            _9004 = -1.0;
                            _9114 = _7080;
                            _9115 = -1.0;
                            _9116 = _7038;
                            _9027 = _7083;
                            _9028 = DeferredShadows_1.gShadowParams.x;
                            _9029 = _6990;
                            _9030 = DeferredShadows_1.gShadowParams.z;
                            _9031 = -1.0;
                        }
                        do
                        {
                            if (_9004 >= 0.0)
                            {
                                _7677 = _9004;
                                break;
                            }
                            do
                            {
                                if (_9002 == 1)
                                {
                                    float _7704 = _9003 * _9001;
                                    float _7705 = _7704 * 0.5;
                                    float _7706 = _7704 * (-0.5);
                                    do
                                    {
                                        vec2 _7802 = clamp(_9000 + vec2(_7706), _9093.xy, _9093.zw);
                                        if (_9094 < 0.0)
                                        {
                                            _7795 = texture(tex8, vec3(_7802, _9095));
                                            break;
                                        }
                                        _7795 = texture(tex9, vec4(vec3(_7802, _9094), _9095));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7824 = clamp(_9000 + vec2(_7705, _7706), _9093.xy, _9093.zw);
                                        if (_9094 < 0.0)
                                        {
                                            _7817 = texture(tex8, vec3(_7824, _9095));
                                            break;
                                        }
                                        _7817 = texture(tex9, vec4(vec3(_7824, _9094), _9095));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7846 = clamp(_9000 + vec2(_7706, _7705), _9093.xy, _9093.zw);
                                        if (_9094 < 0.0)
                                        {
                                            _7839 = texture(tex8, vec3(_7846, _9095));
                                            break;
                                        }
                                        _7839 = texture(tex9, vec4(vec3(_7846, _9094), _9095));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7868 = clamp(_9000 + vec2(_7705), _9093.xy, _9093.zw);
                                        if (_9094 < 0.0)
                                        {
                                            _7861 = texture(tex8, vec3(_7868, _9095));
                                            break;
                                        }
                                        _7861 = texture(tex9, vec4(vec3(_7868, _9094), _9095));
                                        break;
                                    } while(false);
                                    _7694 = (((_7795 + _7817) + _7839) + _7861) * 0.25;
                                    break;
                                }
                                if (_9002 == 2)
                                {
                                    int _7696 = -1;
                                    float _7697 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7696 <= 1))
                                        {
                                            break;
                                        }
                                        int _7698 = -1;
                                        for (;;)
                                        {
                                            if (!(_7698 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _7890 = clamp(_9000 + (vec2(float(_7698), float(_7696)) * (_9003 * _9001)), _9093.xy, _9093.zw);
                                                if (_9094 < 0.0)
                                                {
                                                    _7883 = texture(tex8, vec3(_7890, _9095));
                                                    break;
                                                }
                                                _7883 = texture(tex9, vec4(vec3(_7890, _9094), _9095));
                                                break;
                                            } while(false);
                                            _7698++;
                                            _7697 += _7883;
                                            continue;
                                        }
                                        _7696++;
                                        continue;
                                    }
                                    _7694 = _7697 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_9002 >= 3)
                                {
                                    _7695 = _9002 <= 5;
                                }
                                else
                                {
                                    _7695 = false;
                                }
                                if (_7695)
                                {
                                    int _7777 = 3 + (2 * (_9002 - 3));
                                    vec2 _7916 = (_9000 / vec2(_9001)) + vec2(0.5);
                                    vec2 _7917 = floor(_7916);
                                    vec2 _7918 = _7916 - _7917;
                                    vec2 _7921 = (_7917 - vec2(0.5)) * _9001;
                                    float _7922 = _7918.x;
                                    if (_7777 == 3)
                                    {
                                        float _8037 = 2.0 * _7922;
                                        float _8038 = 3.0 - _8037;
                                        float _8039 = 1.0 + _8037;
                                        _7904 = vec4(_8038, _8039, 0.0, 0.0);
                                        _7905 = vec4(((2.0 - _7922) / _8038) - 1.0, (_7922 / _8039) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7777 == 5)
                                        {
                                            float _8022 = 3.0 * _7922;
                                            float _8023 = 4.0 - _8022;
                                            float _8024 = 1.0 + _8022;
                                            _7904 = vec4(_8023, 7.0, _8024, 0.0);
                                            _7905 = vec4(((3.0 - (2.0 * _7922)) / _8023) - 2.0, (3.0 + _7922) * 0.14285714924335479736328125, (_7922 / _8024) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _7996 = 5.0 * _7922;
                                            float _7997 = _7996 - 6.0;
                                            float _7998 = 11.0 * _7922;
                                            float _7999 = _7998 - 28.0;
                                            float _8001 = (-17.0) - _7998;
                                            float _8003 = (-1.0) - _7996;
                                            _7904 = vec4(_7997, _7999, _8001, _8003);
                                            float _8005 = 4.0 * _7922;
                                            _7905 = vec4(((_8005 - 5.0) / _7997) - 3.0, ((_8005 - 16.0) / _7999) - 1.0, (((-5.0) - (7.0 * _7922)) / _8001) + 1.0, ((-_7922) / _8003) + 3.0);
                                        }
                                    }
                                    float _7924 = _7918.y;
                                    if (_7777 == 3)
                                    {
                                        float _8094 = 2.0 * _7924;
                                        float _8095 = 3.0 - _8094;
                                        float _8096 = 1.0 + _8094;
                                        _7906 = vec4(_8095, _8096, 0.0, 0.0);
                                        _7907 = vec4(((2.0 - _7924) / _8095) - 1.0, (_7924 / _8096) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7777 == 5)
                                        {
                                            float _8079 = 3.0 * _7924;
                                            float _8080 = 4.0 - _8079;
                                            float _8081 = 1.0 + _8079;
                                            _7906 = vec4(_8080, 7.0, _8081, 0.0);
                                            _7907 = vec4(((3.0 - (2.0 * _7924)) / _8080) - 2.0, (3.0 + _7924) * 0.14285714924335479736328125, (_7924 / _8081) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _8053 = 5.0 * _7924;
                                            float _8054 = _8053 - 6.0;
                                            float _8055 = 11.0 * _7924;
                                            float _8056 = _8055 - 28.0;
                                            float _8058 = (-17.0) - _8055;
                                            float _8060 = (-1.0) - _8053;
                                            _7906 = vec4(_8054, _8056, _8058, _8060);
                                            float _8062 = 4.0 * _7924;
                                            _7907 = vec4(((_8062 - 5.0) / _8054) - 3.0, ((_8062 - 16.0) / _8056) - 1.0, (((-5.0) - (7.0 * _7924)) / _8058) + 1.0, ((-_7924) / _8060) + 3.0);
                                        }
                                    }
                                    int _7927 = (_7777 / 2) + 1;
                                    int _7908 = 0;
                                    float _7909 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7908 < 4))
                                        {
                                            break;
                                        }
                                        if (_7908 >= _7927)
                                        {
                                            break;
                                        }
                                        int _7910 = 0;
                                        for (;;)
                                        {
                                            if (!(_7910 < 4))
                                            {
                                                break;
                                            }
                                            if (_7910 >= _7927)
                                            {
                                                break;
                                            }
                                            int _7952 = _7910;
                                            do
                                            {
                                                vec2 _8113 = clamp(_7921 + (vec2(_7905[_7952], _7907[_7908]) * _9001), _9093.xy, _9093.zw);
                                                if (_9094 < 0.0)
                                                {
                                                    _8106 = texture(tex8, vec3(_8113, _9095));
                                                    break;
                                                }
                                                _8106 = texture(tex9, vec4(vec3(_8113, _9094), _9095));
                                                break;
                                            } while(false);
                                            _7910++;
                                            _7909 += ((_7904[_7952] * _7906[_7908]) * _8106);
                                            continue;
                                        }
                                        _7908++;
                                        continue;
                                    }
                                    _7694 = _7909 / (dot(_7904, vec4(1.0)) * dot(_7906, vec4(1.0)));
                                    break;
                                }
                                if (_9002 == 6)
                                {
                                    int _7787 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _7788 = _9003 * _9001;
                                    float _8132 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _8127 = 0;
                                    float _8128 = 0.0;
                                    float _8133 = float(_7787);
                                    for (;;)
                                    {
                                        if (!(_8127 < 32))
                                        {
                                            break;
                                        }
                                        if (_8127 >= _7787)
                                        {
                                            break;
                                        }
                                        float _8154 = (float(_8127) * 2.3999631404876708984375) + _8132;
                                        do
                                        {
                                            vec2 _8187 = clamp(_9000 + (vec2(cos(_8154), sin(_8154)) * (sqrt((float(_8127) + 0.5) / _8133) * _7788)), _9093.xy, _9093.zw);
                                            if (_9094 < 0.0)
                                            {
                                                _8180 = texture(tex8, vec3(_8187, _9095));
                                                break;
                                            }
                                            _8180 = texture(tex9, vec4(vec3(_8187, _9094), _9095));
                                            break;
                                        } while(false);
                                        _8127++;
                                        _8128 += _8180;
                                        continue;
                                    }
                                    _7694 = _8128 / _8133;
                                    break;
                                }
                                do
                                {
                                    vec2 _8209 = clamp(_9000, _9093.xy, _9093.zw);
                                    if (_9094 < 0.0)
                                    {
                                        _8202 = texture(tex8, vec3(_8209, _9095));
                                        break;
                                    }
                                    _8202 = texture(tex9, vec4(vec3(_8209, _9094), _9095));
                                    break;
                                } while(false);
                                _7694 = _8202;
                                break;
                            } while(false);
                            _7677 = _7694;
                            break;
                        } while(false);
                        if (_6961 > 0.0)
                        {
                            do
                            {
                                if (_9031 >= 0.0)
                                {
                                    _8224 = _9031;
                                    break;
                                }
                                do
                                {
                                    if (_9029 == 1)
                                    {
                                        float _8251 = _9030 * _9028;
                                        float _8252 = _8251 * 0.5;
                                        float _8253 = _8251 * (-0.5);
                                        do
                                        {
                                            vec2 _8349 = clamp(_9027 + vec2(_8253), _9114.xy, _9114.zw);
                                            if (_9115 < 0.0)
                                            {
                                                _8342 = texture(tex8, vec3(_8349, _9116));
                                                break;
                                            }
                                            _8342 = texture(tex9, vec4(vec3(_8349, _9115), _9116));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8371 = clamp(_9027 + vec2(_8252, _8253), _9114.xy, _9114.zw);
                                            if (_9115 < 0.0)
                                            {
                                                _8364 = texture(tex8, vec3(_8371, _9116));
                                                break;
                                            }
                                            _8364 = texture(tex9, vec4(vec3(_8371, _9115), _9116));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8393 = clamp(_9027 + vec2(_8253, _8252), _9114.xy, _9114.zw);
                                            if (_9115 < 0.0)
                                            {
                                                _8386 = texture(tex8, vec3(_8393, _9116));
                                                break;
                                            }
                                            _8386 = texture(tex9, vec4(vec3(_8393, _9115), _9116));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _8415 = clamp(_9027 + vec2(_8252), _9114.xy, _9114.zw);
                                            if (_9115 < 0.0)
                                            {
                                                _8408 = texture(tex8, vec3(_8415, _9116));
                                                break;
                                            }
                                            _8408 = texture(tex9, vec4(vec3(_8415, _9115), _9116));
                                            break;
                                        } while(false);
                                        _8241 = (((_8342 + _8364) + _8386) + _8408) * 0.25;
                                        break;
                                    }
                                    if (_9029 == 2)
                                    {
                                        int _8243 = -1;
                                        float _8244 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8243 <= 1))
                                            {
                                                break;
                                            }
                                            int _8245 = -1;
                                            for (;;)
                                            {
                                                if (!(_8245 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _8437 = clamp(_9027 + (vec2(float(_8245), float(_8243)) * (_9030 * _9028)), _9114.xy, _9114.zw);
                                                    if (_9115 < 0.0)
                                                    {
                                                        _8430 = texture(tex8, vec3(_8437, _9116));
                                                        break;
                                                    }
                                                    _8430 = texture(tex9, vec4(vec3(_8437, _9115), _9116));
                                                    break;
                                                } while(false);
                                                _8245++;
                                                _8244 += _8430;
                                                continue;
                                            }
                                            _8243++;
                                            continue;
                                        }
                                        _8241 = _8244 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_9029 >= 3)
                                    {
                                        _8242 = _9029 <= 5;
                                    }
                                    else
                                    {
                                        _8242 = false;
                                    }
                                    if (_8242)
                                    {
                                        int _8324 = 3 + (2 * (_9029 - 3));
                                        vec2 _8463 = (_9027 / vec2(_9028)) + vec2(0.5);
                                        vec2 _8464 = floor(_8463);
                                        vec2 _8465 = _8463 - _8464;
                                        vec2 _8468 = (_8464 - vec2(0.5)) * _9028;
                                        float _8469 = _8465.x;
                                        if (_8324 == 3)
                                        {
                                            float _8584 = 2.0 * _8469;
                                            float _8585 = 3.0 - _8584;
                                            float _8586 = 1.0 + _8584;
                                            _8451 = vec4(_8585, _8586, 0.0, 0.0);
                                            _8452 = vec4(((2.0 - _8469) / _8585) - 1.0, (_8469 / _8586) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_8324 == 5)
                                            {
                                                float _8569 = 3.0 * _8469;
                                                float _8570 = 4.0 - _8569;
                                                float _8571 = 1.0 + _8569;
                                                _8451 = vec4(_8570, 7.0, _8571, 0.0);
                                                _8452 = vec4(((3.0 - (2.0 * _8469)) / _8570) - 2.0, (3.0 + _8469) * 0.14285714924335479736328125, (_8469 / _8571) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _8543 = 5.0 * _8469;
                                                float _8544 = _8543 - 6.0;
                                                float _8545 = 11.0 * _8469;
                                                float _8546 = _8545 - 28.0;
                                                float _8548 = (-17.0) - _8545;
                                                float _8550 = (-1.0) - _8543;
                                                _8451 = vec4(_8544, _8546, _8548, _8550);
                                                float _8552 = 4.0 * _8469;
                                                _8452 = vec4(((_8552 - 5.0) / _8544) - 3.0, ((_8552 - 16.0) / _8546) - 1.0, (((-5.0) - (7.0 * _8469)) / _8548) + 1.0, ((-_8469) / _8550) + 3.0);
                                            }
                                        }
                                        float _8471 = _8465.y;
                                        if (_8324 == 3)
                                        {
                                            float _8641 = 2.0 * _8471;
                                            float _8642 = 3.0 - _8641;
                                            float _8643 = 1.0 + _8641;
                                            _8453 = vec4(_8642, _8643, 0.0, 0.0);
                                            _8454 = vec4(((2.0 - _8471) / _8642) - 1.0, (_8471 / _8643) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_8324 == 5)
                                            {
                                                float _8626 = 3.0 * _8471;
                                                float _8627 = 4.0 - _8626;
                                                float _8628 = 1.0 + _8626;
                                                _8453 = vec4(_8627, 7.0, _8628, 0.0);
                                                _8454 = vec4(((3.0 - (2.0 * _8471)) / _8627) - 2.0, (3.0 + _8471) * 0.14285714924335479736328125, (_8471 / _8628) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _8600 = 5.0 * _8471;
                                                float _8601 = _8600 - 6.0;
                                                float _8602 = 11.0 * _8471;
                                                float _8603 = _8602 - 28.0;
                                                float _8605 = (-17.0) - _8602;
                                                float _8607 = (-1.0) - _8600;
                                                _8453 = vec4(_8601, _8603, _8605, _8607);
                                                float _8609 = 4.0 * _8471;
                                                _8454 = vec4(((_8609 - 5.0) / _8601) - 3.0, ((_8609 - 16.0) / _8603) - 1.0, (((-5.0) - (7.0 * _8471)) / _8605) + 1.0, ((-_8471) / _8607) + 3.0);
                                            }
                                        }
                                        int _8474 = (_8324 / 2) + 1;
                                        int _8455 = 0;
                                        float _8456 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8455 < 4))
                                            {
                                                break;
                                            }
                                            if (_8455 >= _8474)
                                            {
                                                break;
                                            }
                                            int _8457 = 0;
                                            for (;;)
                                            {
                                                if (!(_8457 < 4))
                                                {
                                                    break;
                                                }
                                                if (_8457 >= _8474)
                                                {
                                                    break;
                                                }
                                                int _8499 = _8457;
                                                do
                                                {
                                                    vec2 _8660 = clamp(_8468 + (vec2(_8452[_8499], _8454[_8455]) * _9028), _9114.xy, _9114.zw);
                                                    if (_9115 < 0.0)
                                                    {
                                                        _8653 = texture(tex8, vec3(_8660, _9116));
                                                        break;
                                                    }
                                                    _8653 = texture(tex9, vec4(vec3(_8660, _9115), _9116));
                                                    break;
                                                } while(false);
                                                _8457++;
                                                _8456 += ((_8451[_8499] * _8453[_8455]) * _8653);
                                                continue;
                                            }
                                            _8455++;
                                            continue;
                                        }
                                        _8241 = _8456 / (dot(_8451, vec4(1.0)) * dot(_8453, vec4(1.0)));
                                        break;
                                    }
                                    if (_9029 == 6)
                                    {
                                        int _8334 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _8335 = _9030 * _9028;
                                        float _8679 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _8674 = 0;
                                        float _8675 = 0.0;
                                        float _8680 = float(_8334);
                                        for (;;)
                                        {
                                            if (!(_8674 < 32))
                                            {
                                                break;
                                            }
                                            if (_8674 >= _8334)
                                            {
                                                break;
                                            }
                                            float _8701 = (float(_8674) * 2.3999631404876708984375) + _8679;
                                            do
                                            {
                                                vec2 _8734 = clamp(_9027 + (vec2(cos(_8701), sin(_8701)) * (sqrt((float(_8674) + 0.5) / _8680) * _8335)), _9114.xy, _9114.zw);
                                                if (_9115 < 0.0)
                                                {
                                                    _8727 = texture(tex8, vec3(_8734, _9116));
                                                    break;
                                                }
                                                _8727 = texture(tex9, vec4(vec3(_8734, _9115), _9116));
                                                break;
                                            } while(false);
                                            _8674++;
                                            _8675 += _8727;
                                            continue;
                                        }
                                        _8241 = _8675 / _8680;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _8756 = clamp(_9027, _9114.xy, _9114.zw);
                                        if (_9115 < 0.0)
                                        {
                                            _8749 = texture(tex8, vec3(_8756, _9116));
                                            break;
                                        }
                                        _8749 = texture(tex9, vec4(vec3(_8756, _9115), _9116));
                                        break;
                                    } while(false);
                                    _8241 = _8749;
                                    break;
                                } while(false);
                                _8224 = _8241;
                                break;
                            } while(false);
                            _6963 = mix(_7677, _8224, _6961);
                        }
                        else
                        {
                            _6963 = _7677;
                        }
                        _6958 = mix(1.0, _6963, SceneLights_1.gObjectLights.data[_6318].shadow.y);
                        break;
                    } while(false);
                    _6319 = _6958;
                }
                else
                {
                    _6319 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_6318].shadow.x + 0.5) - 1) == 16)
                {
                    _6317 = _6319;
                }
                do
                {
                    int _8779 = int(SceneLights_1.gObjectLights.data[_6318].color.w);
                    if (_8779 == 3)
                    {
                        _8773 = -SceneLights_1.gObjectLights.data[_6318].direction.xyz;
                        _8771 = 0.0;
                        _8772 = 1.0;
                        _8774 = SceneLights_1.gObjectLights.data[_6318].color.xyz;
                    }
                    else
                    {
                        vec3 _8785 = SceneLights_1.gObjectLights.data[_6318].position.xyz - _6431;
                        float _8787 = max(length(_8785), 9.9999999747524270787835121154785e-07);
                        if (_8787 >= SceneLights_1.gObjectLights.data[_6318].position.w)
                        {
                            break;
                        }
                        vec3 _8793 = _8785 / vec3(_8787);
                        float _8794 = _8787 / SceneLights_1.gObjectLights.data[_6318].position.w;
                        float _8799 = clamp(1.0 - (((_8794 * _8794) * _8794) * _8794), 0.0, 1.0);
                        float _8811 = (_8799 * _8799) / max((SceneLights_1.gObjectLights.data[_6318].attenuation.x + (SceneLights_1.gObjectLights.data[_6318].attenuation.y * _8787)) + ((SceneLights_1.gObjectLights.data[_6318].attenuation.z * _8787) * _8787), 9.9999999747524270787835121154785e-07);
                        if (_8779 == 2)
                        {
                            float _8899 = dot(-_8793, SceneLights_1.gObjectLights.data[_6318].direction.xyz);
                            if (_8899 <= SceneLights_1.gObjectLights.data[_6318].spot.y)
                            {
                                break;
                            }
                            if (_8899 < SceneLights_1.gObjectLights.data[_6318].spot.x)
                            {
                                _8772 = _8811 * pow(max((_8899 - SceneLights_1.gObjectLights.data[_6318].spot.y) / max(SceneLights_1.gObjectLights.data[_6318].spot.x - SceneLights_1.gObjectLights.data[_6318].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_6318].direction.w);
                            }
                            else
                            {
                                _8772 = _8811;
                            }
                            _8771 = 0.0;
                            _8773 = SceneLights_1.gObjectLights.data[_6318].color.xyz;
                        }
                        else
                        {
                            if (_8779 == 4)
                            {
                                vec3 _8818 = -_8785;
                                float _8821 = dot(_8818, SceneLights_1.gObjectLights.data[_6318].direction.xyz);
                                if (_8821 <= SceneLights_1.gObjectLights.data[_6318].attenuation.w)
                                {
                                    break;
                                }
                                float _8833 = sqrt(SceneLights_1.gObjectLights.data[_6318].attenuation.w * 0.5);
                                if (_8833 > 0.0)
                                {
                                    _8771 = smoothstep(SceneLights_1.gObjectLights.data[_6318].attenuation.w, SceneLights_1.gObjectLights.data[_6318].attenuation.w + _8833, _8821);
                                }
                                else
                                {
                                    _8771 = 1.0;
                                }
                                float _8846 = (dot(_8818, SceneLights_1.gObjectLights.data[_6318].up.xyz) * SceneLights_1.gObjectLights.data[_6318].beam.w) - (_8821 * SceneLights_1.gObjectLights.data[_6318].beam.z);
                                if (_8846 >= SceneLights_1.gObjectLights.data[_6318].spot.x)
                                {
                                    break;
                                }
                                vec2 _8861 = (vec2(dot(_8818, cross(SceneLights_1.gObjectLights.data[_6318].direction.xyz, SceneLights_1.gObjectLights.data[_6318].up.xyz) * SceneLights_1.gObjectLights.data[_6318].up.w), dot(_8785, SceneLights_1.gObjectLights.data[_6318].up.xyz)) / vec2(_8821)) * SceneLights_1.gObjectLights.data[_6318].beam.x;
                                if (dot(_8861, _8861) >= 1.0)
                                {
                                    break;
                                }
                                if (SceneLights_1.gObjectLights.data[_6318].beam.y >= 0.0)
                                {
                                    _8772 = 0.89999997615814208984375;
                                    _8773 = SceneLights_1.gObjectLights.data[_6318].color.xyz * textureLod(tex15, vec2((((_8861.x * 0.5) + 0.5) + SceneLights_1.gObjectLights.data[_6318].beam.y) * 0.5, (_8861.y * 0.5) + 0.5), 0.0).xyz;
                                }
                                else
                                {
                                    _8772 = 0.5;
                                    _8773 = SceneLights_1.gObjectLights.data[_6318].color.xyz;
                                }
                                float _8886 = _8772;
                                float _8891 = _8771;
                                _8771 = max(0.0, SceneLights_1.gObjectLights.data[_6318].direction.w);
                                _8772 = _8811 * (_8891 * smoothstep(0.0, SceneLights_1.gObjectLights.data[_6318].spot.y, SceneLights_1.gObjectLights.data[_6318].spot.x - _8846));
                                _8773 *= (1.0 - smoothstep(_8886, 1.0, length(_8861)));
                            }
                            else
                            {
                                _8771 = 0.0;
                                _8772 = _8811;
                                _8773 = SceneLights_1.gObjectLights.data[_6318].color.xyz;
                            }
                        }
                        vec3 _8919 = _8773;
                        _8773 = _8793;
                        _8774 = _8919;
                    }
                    float _8926 = _8772 * _6319;
                    float _8928 = dot(_3104, _8773);
                    float _8933 = (_8928 + _8771) / (1.0 + _8771);
                    if (_8933 <= 0.0)
                    {
                        break;
                    }
                    _6315 += ((_8774 * _8933) * _8926);
                    if (_8928 <= 0.0)
                    {
                        break;
                    }
                    _6316 += ((_8774 * pow(max(dot(_3104, normalize(_8773 + _6419)), 0.0), _6423)) * _8926);
                    break;
                } while(false);
                _6318++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _6319 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _6319 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _6314 = max(_6944 - (_6899 * ((1.0 - _6317) * SceneLights_1.gLateParams.y)), vec3(0.0));
            }
            else
            {
                _6314 = _6944;
            }
            _6314 = (_6314 + (max(_6677 - _6899, vec3(0.0)) * _6315)) + (_6316 * _6319);
        }
        else
        {
            _6314 = _6677;
        }
        vec3 _8962 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _8964 = _8962 * vec3(0.077399380505084991455078125);
        vec3 _8969 = pow((_8962 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _8957;
        if (_8962.x <= 0.040449999272823333740234375)
        {
            _8957 = _8964.x;
        }
        else
        {
            _8957 = _8969.x;
        }
        float _8958;
        if (_8962.y <= 0.040449999272823333740234375)
        {
            _8958 = _8964.y;
        }
        else
        {
            _8958 = _8969.y;
        }
        float _8959;
        if (_8962.z <= 0.040449999272823333740234375)
        {
            _8959 = _8964.z;
        }
        else
        {
            _8959 = _8969.z;
        }
        _6313 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_8957, _8958, _8959), _6314, vec3(_6523)), _9083.w);
        break;
    } while(false);
    rhi_FragColor = _6313;
}

