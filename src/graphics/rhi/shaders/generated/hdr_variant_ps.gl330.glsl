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
    bool _6542 = false;
    vec3 _2896 = dFdx(vView.xyz);
    vec3 _2899 = dFdy(vView.xyz);
    vec3 _2871 = normalize(cross(_2896, _2899));
    vec3 _2865;
    if (dot(_2871, vView.xyz) > 0.0)
    {
        _2865 = -_2871;
    }
    else
    {
        _2865 = _2871;
    }
    float _2878 = length(vNormal.xyz);
    if (_2878 > 9.9999999747524270787835121154785e-07)
    {
        _2865 = vNormal.xyz / vec3(_2878);
    }
    else
    {
        _2865 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_2865, _2865) < (-0.89999997615814208984375))
    {
        _2865 = -_2865;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _2901;
    do
    {
        int _2902;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _2902 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _2902 = -1;
        }
        bool _2903;
        if (_2902 >= 0)
        {
            _2903 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _2903 = false;
        }
        if (_2903)
        {
            float _2937 = (SceneMaterial_1.gMatParams.z * float(_2902)) * 0.0039215688593685626983642578125;
            float _2904;
            if (_2937 > 0.9900000095367431640625)
            {
                _2904 = 1.0;
            }
            else
            {
                _2904 = _2937;
            }
            _2901 = _2904;
            break;
        }
        _2901 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _2901);
    bool _2962 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    bool _2963 = STAGES > 0;
    vec4 _2949;
    if (_2963)
    {
        if (S0_TEX != 0)
        {
            vec2 _3147;
            if (S0_UV == 1)
            {
                _3147 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _3147 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _3147 = vUv3;
                    }
                    else
                    {
                        _3147 = vUv0;
                    }
                }
            }
            _2949 = texture(tex0, _3147);
        }
        else
        {
            _2949 = vec4(1.0);
        }
    }
    else
    {
        _2949 = vec4(1.0);
    }
    bool _2975 = STAGES > 1;
    vec4 _2950;
    vec2 _2951;
    if (_2975)
    {
        if (S1_TEX != 0)
        {
            vec2 _3167;
            if (S1_UV == 1)
            {
                _3167 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _3167 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _3167 = vUv3;
                    }
                    else
                    {
                        _3167 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _3187;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _3206 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _3209 = cos(_3206) * SceneMaterial_1.gStageBump.data[0].x;
                        float _3211 = sin(_3206) * SceneMaterial_1.gStageBump.data[0].x;
                        _3187 = vec4(_3209, _3211, -_3211, _3209);
                    }
                    else
                    {
                        _3187 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _3223 = ((_2949.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3225 = _3223.x;
                    float _3228 = _3223.y;
                    _2951 = _3167 + vec2((_3187.x * _3225) + (_3187.z * _3228), (_3187.y * _3225) + (_3187.w * _3228));
                }
                else
                {
                    _2951 = _3167;
                }
            }
            else
            {
                _2951 = _3167;
            }
            _2950 = texture(tex1, _2951);
        }
        else
        {
            _2950 = vec4(1.0);
        }
    }
    else
    {
        _2950 = vec4(1.0);
    }
    bool _3000 = STAGES > 2;
    vec4 _2952;
    if (_3000)
    {
        if (S2_TEX != 0)
        {
            vec2 _3237;
            if (S2_UV == 1)
            {
                _3237 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _3237 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _3237 = vUv3;
                    }
                    else
                    {
                        _3237 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _3257;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _3276 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _3279 = cos(_3276) * SceneMaterial_1.gStageBump.data[1].x;
                        float _3281 = sin(_3276) * SceneMaterial_1.gStageBump.data[1].x;
                        _3257 = vec4(_3279, _3281, -_3281, _3279);
                    }
                    else
                    {
                        _3257 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _3293 = ((_2950.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3295 = _3293.x;
                    float _3298 = _3293.y;
                    _2951 = _3237 + vec2((_3257.x * _3295) + (_3257.z * _3298), (_3257.y * _3295) + (_3257.w * _3298));
                }
                else
                {
                    _2951 = _3237;
                }
            }
            else
            {
                _2951 = _3237;
            }
            _2952 = texture(tex2, _2951);
        }
        else
        {
            _2952 = vec4(1.0);
        }
    }
    else
    {
        _2952 = vec4(1.0);
    }
    bool _3025 = STAGES > 3;
    vec4 _2953;
    if (_3025)
    {
        if (S3_TEX != 0)
        {
            vec2 _3307;
            if (S3_UV == 1)
            {
                _3307 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _3307 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _3307 = vUv3;
                    }
                    else
                    {
                        _3307 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _3327;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _3346 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _3349 = cos(_3346) * SceneMaterial_1.gStageBump.data[2].x;
                        float _3351 = sin(_3346) * SceneMaterial_1.gStageBump.data[2].x;
                        _3327 = vec4(_3349, _3351, -_3351, _3349);
                    }
                    else
                    {
                        _3327 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _3363 = ((_2952.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _3365 = _3363.x;
                    float _3368 = _3363.y;
                    _2951 = _3307 + vec2((_3327.x * _3365) + (_3327.z * _3368), (_3327.y * _3365) + (_3327.w * _3368));
                }
                else
                {
                    _2951 = _3307;
                }
            }
            else
            {
                _2951 = _3307;
            }
            _2953 = texture(tex3, _2951);
        }
        else
        {
            _2953 = vec4(1.0);
        }
    }
    else
    {
        _2953 = vec4(1.0);
    }
    if (_2963)
    {
        if (S0_TEX == 2)
        {
            if (_2949.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_2975)
    {
        if (S1_TEX == 2)
        {
            if (_2950.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3000)
    {
        if (S2_TEX == 2)
        {
            if (_2952.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3025)
    {
        if (S3_TEX == 2)
        {
            if (_2953.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _2954;
    if (_2962)
    {
        _2954 = S0_COLOR_OP != 22;
    }
    else
    {
        _2954 = false;
    }
    vec4 _3377;
    if (_2954)
    {
        vec3 _3426 = clamp(_2949.xyz, vec3(0.0), vec3(1.0));
        vec3 _3394 = _3426 * 12.9200000762939453125;
        vec3 _3398 = (pow(_3426, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3388;
        if (_3426.x <= 0.003130800090730190277099609375)
        {
            _3388 = _3394.x;
        }
        else
        {
            _3388 = _3398.x;
        }
        float _3389;
        if (_3426.y <= 0.003130800090730190277099609375)
        {
            _3389 = _3394.y;
        }
        else
        {
            _3389 = _3398.y;
        }
        float _3390;
        if (_3426.z <= 0.003130800090730190277099609375)
        {
            _3390 = _3394.z;
        }
        else
        {
            _3390 = _3398.z;
        }
        _3377 = vec4(vec3(_3388, _3389, _3390), _2949.w);
    }
    else
    {
        _3377 = _2949;
    }
    bool _3427;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3427 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _3427 = false;
    }
    vec4 _3428;
    if (_3427)
    {
        _3428 = vec4(0.0, 0.0, 0.0, _3377.w);
    }
    else
    {
        _3428 = _3377;
    }
    if (_2962)
    {
        _2954 = S1_COLOR_OP != 22;
    }
    else
    {
        _2954 = false;
    }
    vec4 _3455;
    if (_2954)
    {
        vec3 _3504 = clamp(_2950.xyz, vec3(0.0), vec3(1.0));
        vec3 _3472 = _3504 * 12.9200000762939453125;
        vec3 _3476 = (pow(_3504, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3466;
        if (_3504.x <= 0.003130800090730190277099609375)
        {
            _3466 = _3472.x;
        }
        else
        {
            _3466 = _3476.x;
        }
        float _3467;
        if (_3504.y <= 0.003130800090730190277099609375)
        {
            _3467 = _3472.y;
        }
        else
        {
            _3467 = _3476.y;
        }
        float _3468;
        if (_3504.z <= 0.003130800090730190277099609375)
        {
            _3468 = _3472.z;
        }
        else
        {
            _3468 = _3476.z;
        }
        _3455 = vec4(vec3(_3466, _3467, _3468), _2950.w);
    }
    else
    {
        _3455 = _2950;
    }
    bool _3505;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3505 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _3505 = false;
    }
    vec4 _3506;
    if (_3505)
    {
        _3506 = vec4(0.0, 0.0, 0.0, _3455.w);
    }
    else
    {
        _3506 = _3455;
    }
    if (_2962)
    {
        _2954 = S2_COLOR_OP != 22;
    }
    else
    {
        _2954 = false;
    }
    vec4 _3533;
    if (_2954)
    {
        vec3 _3582 = clamp(_2952.xyz, vec3(0.0), vec3(1.0));
        vec3 _3550 = _3582 * 12.9200000762939453125;
        vec3 _3554 = (pow(_3582, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3544;
        if (_3582.x <= 0.003130800090730190277099609375)
        {
            _3544 = _3550.x;
        }
        else
        {
            _3544 = _3554.x;
        }
        float _3545;
        if (_3582.y <= 0.003130800090730190277099609375)
        {
            _3545 = _3550.y;
        }
        else
        {
            _3545 = _3554.y;
        }
        float _3546;
        if (_3582.z <= 0.003130800090730190277099609375)
        {
            _3546 = _3550.z;
        }
        else
        {
            _3546 = _3554.z;
        }
        _3533 = vec4(vec3(_3544, _3545, _3546), _2952.w);
    }
    else
    {
        _3533 = _2952;
    }
    bool _3583;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3583 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _3583 = false;
    }
    vec4 _3584;
    if (_3583)
    {
        _3584 = vec4(0.0, 0.0, 0.0, _3533.w);
    }
    else
    {
        _3584 = _3533;
    }
    vec4 _3611;
    if (_2962)
    {
        vec3 _3660 = clamp(_2953.xyz, vec3(0.0), vec3(1.0));
        vec3 _3628 = _3660 * 12.9200000762939453125;
        vec3 _3632 = (pow(_3660, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _3622;
        if (_3660.x <= 0.003130800090730190277099609375)
        {
            _3622 = _3628.x;
        }
        else
        {
            _3622 = _3632.x;
        }
        float _3623;
        if (_3660.y <= 0.003130800090730190277099609375)
        {
            _3623 = _3628.y;
        }
        else
        {
            _3623 = _3632.y;
        }
        float _3624;
        if (_3660.z <= 0.003130800090730190277099609375)
        {
            _3624 = _3628.z;
        }
        else
        {
            _3624 = _3632.z;
        }
        _3611 = vec4(vec3(_3622, _3623, _3624), _2953.w);
    }
    else
    {
        _3611 = _2953;
    }
    bool _3661;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _3661 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _3661 = false;
    }
    vec4 _3662;
    if (_3661)
    {
        _3662 = vec4(0.0, 0.0, 0.0, _3611.w);
    }
    else
    {
        _3662 = _3611;
    }
    if (lit)
    {
        _2949 = _203;
    }
    else
    {
        _2949 = vDiffuse;
    }
    vec4 _3689;
    if (STAGES > 0)
    {
        int _3729 = S0_COLOR_ARG1 & 15;
        vec4 _3726;
        if (_3729 == 0)
        {
            _3726 = _2949;
        }
        else
        {
            if (_3729 == 2)
            {
                _3726 = _3428;
            }
            else
            {
                if (_3729 == 3)
                {
                    _3726 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3726 = _2949;
                }
            }
        }
        int _3746 = S0_COLOR_ARG2 & 15;
        vec4 _3743;
        if (_3746 == 0)
        {
            _3743 = _2949;
        }
        else
        {
            if (_3746 == 2)
            {
                _3743 = _3428;
            }
            else
            {
                if (_3746 == 3)
                {
                    _3743 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3743 = _2949;
                }
            }
        }
        vec4 _3760;
        if (S0_COLOR_OP == 2)
        {
            _3760 = _3726;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _3760 = _3743;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _3760 = _3726 * _3743;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _3760 = (_3726 * _3743) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _3760 = _3726 + _3743;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _3760 = mix(_3743, _3726, vec4(_3428.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _3760 = mix(_3743, _3726, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _3760 = mix(_3743, _3726, vec4(_2949.w));
                                    }
                                    else
                                    {
                                        _3760 = _2949;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _3812 = S0_ALPHA_ARG1 & 15;
        vec4 _3809;
        if (_3812 == 0)
        {
            _3809 = _2949;
        }
        else
        {
            if (_3812 == 2)
            {
                _3809 = _3428;
            }
            else
            {
                if (_3812 == 3)
                {
                    _3809 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3809 = _2949;
                }
            }
        }
        int _3829 = S0_ALPHA_ARG2 & 15;
        vec4 _3826;
        if (_3829 == 0)
        {
            _3826 = _2949;
        }
        else
        {
            if (_3829 == 2)
            {
                _3826 = _3428;
            }
            else
            {
                if (_3829 == 3)
                {
                    _3826 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3826 = _2949;
                }
            }
        }
        vec4 _3843;
        if (S0_ALPHA_OP == 2)
        {
            _3843 = _3809;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _3843 = _3826;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _3843 = _3809 * _3826;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _3843 = (_3809 * _3826) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _3843 = _3809 + _3826;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _3843 = mix(_3826, _3809, vec4(_3428.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _3843 = mix(_3826, _3809, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _3843 = mix(_3826, _3809, vec4(_2949.w));
                                    }
                                    else
                                    {
                                        _3843 = _2949;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3689 = vec4(_3760.xyz, _3843.w);
    }
    else
    {
        _3689 = _2949;
    }
    if (STAGES > 1)
    {
        int _3906 = S1_COLOR_ARG1 & 15;
        vec4 _3903;
        if (_3906 == 0)
        {
            _3903 = _2949;
        }
        else
        {
            if (_3906 == 2)
            {
                _3903 = _3506;
            }
            else
            {
                if (_3906 == 3)
                {
                    _3903 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3903 = _3689;
                }
            }
        }
        int _3923 = S1_COLOR_ARG2 & 15;
        vec4 _3920;
        if (_3923 == 0)
        {
            _3920 = _2949;
        }
        else
        {
            if (_3923 == 2)
            {
                _3920 = _3506;
            }
            else
            {
                if (_3923 == 3)
                {
                    _3920 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3920 = _3689;
                }
            }
        }
        vec4 _3937;
        if (S1_COLOR_OP == 2)
        {
            _3937 = _3903;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _3937 = _3920;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _3937 = _3903 * _3920;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _3937 = (_3903 * _3920) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _3937 = _3903 + _3920;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _3937 = mix(_3920, _3903, vec4(_3506.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _3937 = mix(_3920, _3903, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _3937 = mix(_3920, _3903, vec4(_3689.w));
                                    }
                                    else
                                    {
                                        _3937 = _3689;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _3989 = S1_ALPHA_ARG1 & 15;
        vec4 _3986;
        if (_3989 == 0)
        {
            _3986 = _2949;
        }
        else
        {
            if (_3989 == 2)
            {
                _3986 = _3506;
            }
            else
            {
                if (_3989 == 3)
                {
                    _3986 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3986 = _3689;
                }
            }
        }
        int _4006 = S1_ALPHA_ARG2 & 15;
        vec4 _4003;
        if (_4006 == 0)
        {
            _4003 = _2949;
        }
        else
        {
            if (_4006 == 2)
            {
                _4003 = _3506;
            }
            else
            {
                if (_4006 == 3)
                {
                    _4003 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4003 = _3689;
                }
            }
        }
        vec4 _4020;
        if (S1_ALPHA_OP == 2)
        {
            _4020 = _3986;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _4020 = _4003;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _4020 = _3986 * _4003;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _4020 = (_3986 * _4003) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _4020 = _3986 + _4003;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _4020 = mix(_4003, _3986, vec4(_3506.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _4020 = mix(_4003, _3986, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _4020 = mix(_4003, _3986, vec4(_3689.w));
                                    }
                                    else
                                    {
                                        _4020 = _3689;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3689 = vec4(_3937.xyz, _4020.w);
    }
    if (STAGES > 2)
    {
        int _4083 = S2_COLOR_ARG1 & 15;
        vec4 _4080;
        if (_4083 == 0)
        {
            _4080 = _2949;
        }
        else
        {
            if (_4083 == 2)
            {
                _4080 = _3584;
            }
            else
            {
                if (_4083 == 3)
                {
                    _4080 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4080 = _3689;
                }
            }
        }
        int _4100 = S2_COLOR_ARG2 & 15;
        vec4 _4097;
        if (_4100 == 0)
        {
            _4097 = _2949;
        }
        else
        {
            if (_4100 == 2)
            {
                _4097 = _3584;
            }
            else
            {
                if (_4100 == 3)
                {
                    _4097 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4097 = _3689;
                }
            }
        }
        vec4 _4114;
        if (S2_COLOR_OP == 2)
        {
            _4114 = _4080;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _4114 = _4097;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _4114 = _4080 * _4097;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _4114 = (_4080 * _4097) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _4114 = _4080 + _4097;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _4114 = mix(_4097, _4080, vec4(_3584.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _4114 = mix(_4097, _4080, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _4114 = mix(_4097, _4080, vec4(_3689.w));
                                    }
                                    else
                                    {
                                        _4114 = _3689;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4166 = S2_ALPHA_ARG1 & 15;
        vec4 _4163;
        if (_4166 == 0)
        {
            _4163 = _2949;
        }
        else
        {
            if (_4166 == 2)
            {
                _4163 = _3584;
            }
            else
            {
                if (_4166 == 3)
                {
                    _4163 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4163 = _3689;
                }
            }
        }
        int _4183 = S2_ALPHA_ARG2 & 15;
        vec4 _4180;
        if (_4183 == 0)
        {
            _4180 = _2949;
        }
        else
        {
            if (_4183 == 2)
            {
                _4180 = _3584;
            }
            else
            {
                if (_4183 == 3)
                {
                    _4180 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4180 = _3689;
                }
            }
        }
        vec4 _4197;
        if (S2_ALPHA_OP == 2)
        {
            _4197 = _4163;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _4197 = _4180;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _4197 = _4163 * _4180;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _4197 = (_4163 * _4180) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _4197 = _4163 + _4180;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _4197 = mix(_4180, _4163, vec4(_3584.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _4197 = mix(_4180, _4163, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _4197 = mix(_4180, _4163, vec4(_3689.w));
                                    }
                                    else
                                    {
                                        _4197 = _3689;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3689 = vec4(_4114.xyz, _4197.w);
    }
    if (STAGES > 3)
    {
        int _4260 = S3_COLOR_ARG1 & 15;
        vec4 _4257;
        if (_4260 == 0)
        {
            _4257 = _2949;
        }
        else
        {
            if (_4260 == 2)
            {
                _4257 = _3662;
            }
            else
            {
                if (_4260 == 3)
                {
                    _4257 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4257 = _3689;
                }
            }
        }
        int _4277 = S3_COLOR_ARG2 & 15;
        vec4 _4274;
        if (_4277 == 0)
        {
            _4274 = _2949;
        }
        else
        {
            if (_4277 == 2)
            {
                _4274 = _3662;
            }
            else
            {
                if (_4277 == 3)
                {
                    _4274 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4274 = _3689;
                }
            }
        }
        vec4 _4291;
        if (S3_COLOR_OP == 2)
        {
            _4291 = _4257;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _4291 = _4274;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _4291 = _4257 * _4274;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _4291 = (_4257 * _4274) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _4291 = _4257 + _4274;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _4291 = mix(_4274, _4257, vec4(_3662.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _4291 = mix(_4274, _4257, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _4291 = mix(_4274, _4257, vec4(_3689.w));
                                    }
                                    else
                                    {
                                        _4291 = _3689;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _4343 = S3_ALPHA_ARG1 & 15;
        vec4 _4340;
        if (_4343 == 0)
        {
            _4340 = _2949;
        }
        else
        {
            if (_4343 == 2)
            {
                _4340 = _3662;
            }
            else
            {
                if (_4343 == 3)
                {
                    _4340 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4340 = _3689;
                }
            }
        }
        int _4360 = S3_ALPHA_ARG2 & 15;
        vec4 _4357;
        if (_4360 == 0)
        {
            _4357 = _2949;
        }
        else
        {
            if (_4360 == 2)
            {
                _4357 = _3662;
            }
            else
            {
                if (_4360 == 3)
                {
                    _4357 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _4357 = _3689;
                }
            }
        }
        vec4 _4374;
        if (S3_ALPHA_OP == 2)
        {
            _4374 = _4340;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _4374 = _4357;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _4374 = _4340 * _4357;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _4374 = (_4340 * _4357) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _4374 = _4340 + _4357;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _4374 = mix(_4357, _4340, vec4(_3662.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _4374 = mix(_4357, _4340, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _4374 = mix(_4357, _4340, vec4(_3689.w));
                                    }
                                    else
                                    {
                                        _4374 = _3689;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _3689 = vec4(_4291.xyz, _4374.w);
    }
    vec4 _8455 = _3689;
    vec4 _8456 = _3689;
    vec4 _8457 = _3689;
    if (lit)
    {
        vec4 _3129 = vec4(0.0, 0.0, 0.0, _2901);
        vec4 _4423;
        if (STAGES > 0)
        {
            int _4463 = S0_COLOR_ARG1 & 15;
            vec4 _4460;
            if (_4463 == 0)
            {
                _4460 = _3129;
            }
            else
            {
                if (_4463 == 2)
                {
                    _4460 = _3428;
                }
                else
                {
                    if (_4463 == 3)
                    {
                        _4460 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4460 = _3129;
                    }
                }
            }
            int _4480 = S0_COLOR_ARG2 & 15;
            vec4 _4477;
            if (_4480 == 0)
            {
                _4477 = _3129;
            }
            else
            {
                if (_4480 == 2)
                {
                    _4477 = _3428;
                }
                else
                {
                    if (_4480 == 3)
                    {
                        _4477 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4477 = _3129;
                    }
                }
            }
            vec4 _4494;
            if (S0_COLOR_OP == 2)
            {
                _4494 = _4460;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _4494 = _4477;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _4494 = _4460 * _4477;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _4494 = (_4460 * _4477) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _4494 = _4460 + _4477;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _4494 = mix(_4477, _4460, vec4(_3428.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _4494 = mix(_4477, _4460, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _4494 = mix(_4477, _4460, vec4(_2901));
                                        }
                                        else
                                        {
                                            _4494 = _3129;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4546 = S0_ALPHA_ARG1 & 15;
            vec4 _4543;
            if (_4546 == 0)
            {
                _4543 = _3129;
            }
            else
            {
                if (_4546 == 2)
                {
                    _4543 = _3428;
                }
                else
                {
                    if (_4546 == 3)
                    {
                        _4543 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4543 = _3129;
                    }
                }
            }
            int _4563 = S0_ALPHA_ARG2 & 15;
            vec4 _4560;
            if (_4563 == 0)
            {
                _4560 = _3129;
            }
            else
            {
                if (_4563 == 2)
                {
                    _4560 = _3428;
                }
                else
                {
                    if (_4563 == 3)
                    {
                        _4560 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4560 = _3129;
                    }
                }
            }
            vec4 _4577;
            if (S0_ALPHA_OP == 2)
            {
                _4577 = _4543;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _4577 = _4560;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _4577 = _4543 * _4560;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _4577 = (_4543 * _4560) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _4577 = _4543 + _4560;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _4577 = mix(_4560, _4543, vec4(_3428.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _4577 = mix(_4560, _4543, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _4577 = mix(_4560, _4543, vec4(_2901));
                                        }
                                        else
                                        {
                                            _4577 = _3129;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4423 = vec4(_4494.xyz, _4577.w);
        }
        else
        {
            _4423 = _3129;
        }
        if (STAGES > 1)
        {
            int _4640 = S1_COLOR_ARG1 & 15;
            vec4 _4637;
            if (_4640 == 0)
            {
                _4637 = _3129;
            }
            else
            {
                if (_4640 == 2)
                {
                    _4637 = _3506;
                }
                else
                {
                    if (_4640 == 3)
                    {
                        _4637 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4637 = _4423;
                    }
                }
            }
            int _4657 = S1_COLOR_ARG2 & 15;
            vec4 _4654;
            if (_4657 == 0)
            {
                _4654 = _3129;
            }
            else
            {
                if (_4657 == 2)
                {
                    _4654 = _3506;
                }
                else
                {
                    if (_4657 == 3)
                    {
                        _4654 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4654 = _4423;
                    }
                }
            }
            vec4 _4671;
            if (S1_COLOR_OP == 2)
            {
                _4671 = _4637;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _4671 = _4654;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _4671 = _4637 * _4654;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _4671 = (_4637 * _4654) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _4671 = _4637 + _4654;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _4671 = mix(_4654, _4637, vec4(_3506.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _4671 = mix(_4654, _4637, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _4671 = mix(_4654, _4637, vec4(_4423.w));
                                        }
                                        else
                                        {
                                            _4671 = _4423;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4723 = S1_ALPHA_ARG1 & 15;
            vec4 _4720;
            if (_4723 == 0)
            {
                _4720 = _3129;
            }
            else
            {
                if (_4723 == 2)
                {
                    _4720 = _3506;
                }
                else
                {
                    if (_4723 == 3)
                    {
                        _4720 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4720 = _4423;
                    }
                }
            }
            int _4740 = S1_ALPHA_ARG2 & 15;
            vec4 _4737;
            if (_4740 == 0)
            {
                _4737 = _3129;
            }
            else
            {
                if (_4740 == 2)
                {
                    _4737 = _3506;
                }
                else
                {
                    if (_4740 == 3)
                    {
                        _4737 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4737 = _4423;
                    }
                }
            }
            vec4 _4754;
            if (S1_ALPHA_OP == 2)
            {
                _4754 = _4720;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _4754 = _4737;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _4754 = _4720 * _4737;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _4754 = (_4720 * _4737) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _4754 = _4720 + _4737;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _4754 = mix(_4737, _4720, vec4(_3506.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _4754 = mix(_4737, _4720, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _4754 = mix(_4737, _4720, vec4(_4423.w));
                                        }
                                        else
                                        {
                                            _4754 = _4423;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4423 = vec4(_4671.xyz, _4754.w);
        }
        if (STAGES > 2)
        {
            int _4817 = S2_COLOR_ARG1 & 15;
            vec4 _4814;
            if (_4817 == 0)
            {
                _4814 = _3129;
            }
            else
            {
                if (_4817 == 2)
                {
                    _4814 = _3584;
                }
                else
                {
                    if (_4817 == 3)
                    {
                        _4814 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4814 = _4423;
                    }
                }
            }
            int _4834 = S2_COLOR_ARG2 & 15;
            vec4 _4831;
            if (_4834 == 0)
            {
                _4831 = _3129;
            }
            else
            {
                if (_4834 == 2)
                {
                    _4831 = _3584;
                }
                else
                {
                    if (_4834 == 3)
                    {
                        _4831 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4831 = _4423;
                    }
                }
            }
            vec4 _4848;
            if (S2_COLOR_OP == 2)
            {
                _4848 = _4814;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _4848 = _4831;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _4848 = _4814 * _4831;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _4848 = (_4814 * _4831) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _4848 = _4814 + _4831;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _4848 = mix(_4831, _4814, vec4(_3584.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _4848 = mix(_4831, _4814, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _4848 = mix(_4831, _4814, vec4(_4423.w));
                                        }
                                        else
                                        {
                                            _4848 = _4423;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4900 = S2_ALPHA_ARG1 & 15;
            vec4 _4897;
            if (_4900 == 0)
            {
                _4897 = _3129;
            }
            else
            {
                if (_4900 == 2)
                {
                    _4897 = _3584;
                }
                else
                {
                    if (_4900 == 3)
                    {
                        _4897 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4897 = _4423;
                    }
                }
            }
            int _4917 = S2_ALPHA_ARG2 & 15;
            vec4 _4914;
            if (_4917 == 0)
            {
                _4914 = _3129;
            }
            else
            {
                if (_4917 == 2)
                {
                    _4914 = _3584;
                }
                else
                {
                    if (_4917 == 3)
                    {
                        _4914 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4914 = _4423;
                    }
                }
            }
            vec4 _4931;
            if (S2_ALPHA_OP == 2)
            {
                _4931 = _4897;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _4931 = _4914;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _4931 = _4897 * _4914;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _4931 = (_4897 * _4914) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _4931 = _4897 + _4914;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _4931 = mix(_4914, _4897, vec4(_3584.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _4931 = mix(_4914, _4897, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _4931 = mix(_4914, _4897, vec4(_4423.w));
                                        }
                                        else
                                        {
                                            _4931 = _4423;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4423 = vec4(_4848.xyz, _4931.w);
        }
        if (STAGES > 3)
        {
            int _4994 = S3_COLOR_ARG1 & 15;
            vec4 _4991;
            if (_4994 == 0)
            {
                _4991 = _3129;
            }
            else
            {
                if (_4994 == 2)
                {
                    _4991 = _3662;
                }
                else
                {
                    if (_4994 == 3)
                    {
                        _4991 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4991 = _4423;
                    }
                }
            }
            int _5011 = S3_COLOR_ARG2 & 15;
            vec4 _5008;
            if (_5011 == 0)
            {
                _5008 = _3129;
            }
            else
            {
                if (_5011 == 2)
                {
                    _5008 = _3662;
                }
                else
                {
                    if (_5011 == 3)
                    {
                        _5008 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5008 = _4423;
                    }
                }
            }
            vec4 _5025;
            if (S3_COLOR_OP == 2)
            {
                _5025 = _4991;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _5025 = _5008;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _5025 = _4991 * _5008;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _5025 = (_4991 * _5008) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _5025 = _4991 + _5008;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _5025 = mix(_5008, _4991, vec4(_3662.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _5025 = mix(_5008, _4991, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _5025 = mix(_5008, _4991, vec4(_4423.w));
                                        }
                                        else
                                        {
                                            _5025 = _4423;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5077 = S3_ALPHA_ARG1 & 15;
            vec4 _5074;
            if (_5077 == 0)
            {
                _5074 = _3129;
            }
            else
            {
                if (_5077 == 2)
                {
                    _5074 = _3662;
                }
                else
                {
                    if (_5077 == 3)
                    {
                        _5074 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5074 = _4423;
                    }
                }
            }
            int _5094 = S3_ALPHA_ARG2 & 15;
            vec4 _5091;
            if (_5094 == 0)
            {
                _5091 = _3129;
            }
            else
            {
                if (_5094 == 2)
                {
                    _5091 = _3662;
                }
                else
                {
                    if (_5094 == 3)
                    {
                        _5091 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5091 = _4423;
                    }
                }
            }
            vec4 _5108;
            if (S3_ALPHA_OP == 2)
            {
                _5108 = _5074;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _5108 = _5091;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _5108 = _5074 * _5091;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _5108 = (_5074 * _5091) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _5108 = _5074 + _5091;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _5108 = mix(_5091, _5074, vec4(_3662.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _5108 = mix(_5091, _5074, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _5108 = mix(_5091, _5074, vec4(_4423.w));
                                        }
                                        else
                                        {
                                            _5108 = _4423;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4423 = vec4(_5025.xyz, _5108.w);
        }
        _8456 = _4423;
        vec4 _5158;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _5158 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _2901);
                break;
            }
            _5158 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _2901);
            break;
        } while(false);
        vec4 _5202;
        if (STAGES > 0)
        {
            int _5242 = S0_COLOR_ARG1 & 15;
            vec4 _5239;
            if (_5242 == 0)
            {
                _5239 = _5158;
            }
            else
            {
                if (_5242 == 2)
                {
                    _5239 = _3428;
                }
                else
                {
                    if (_5242 == 3)
                    {
                        _5239 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5239 = _5158;
                    }
                }
            }
            int _5259 = S0_COLOR_ARG2 & 15;
            vec4 _5256;
            if (_5259 == 0)
            {
                _5256 = _5158;
            }
            else
            {
                if (_5259 == 2)
                {
                    _5256 = _3428;
                }
                else
                {
                    if (_5259 == 3)
                    {
                        _5256 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5256 = _5158;
                    }
                }
            }
            vec4 _5273;
            if (S0_COLOR_OP == 2)
            {
                _5273 = _5239;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _5273 = _5256;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _5273 = _5239 * _5256;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _5273 = (_5239 * _5256) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _5273 = _5239 + _5256;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _5273 = mix(_5256, _5239, vec4(_3428.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _5273 = mix(_5256, _5239, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _5273 = mix(_5256, _5239, vec4(_5158.w));
                                        }
                                        else
                                        {
                                            _5273 = _5158;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5325 = S0_ALPHA_ARG1 & 15;
            vec4 _5322;
            if (_5325 == 0)
            {
                _5322 = _5158;
            }
            else
            {
                if (_5325 == 2)
                {
                    _5322 = _3428;
                }
                else
                {
                    if (_5325 == 3)
                    {
                        _5322 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5322 = _5158;
                    }
                }
            }
            int _5342 = S0_ALPHA_ARG2 & 15;
            vec4 _5339;
            if (_5342 == 0)
            {
                _5339 = _5158;
            }
            else
            {
                if (_5342 == 2)
                {
                    _5339 = _3428;
                }
                else
                {
                    if (_5342 == 3)
                    {
                        _5339 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5339 = _5158;
                    }
                }
            }
            vec4 _5356;
            if (S0_ALPHA_OP == 2)
            {
                _5356 = _5322;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _5356 = _5339;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _5356 = _5322 * _5339;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _5356 = (_5322 * _5339) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _5356 = _5322 + _5339;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _5356 = mix(_5339, _5322, vec4(_3428.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _5356 = mix(_5339, _5322, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _5356 = mix(_5339, _5322, vec4(_5158.w));
                                        }
                                        else
                                        {
                                            _5356 = _5158;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5202 = vec4(_5273.xyz, _5356.w);
        }
        else
        {
            _5202 = _5158;
        }
        if (STAGES > 1)
        {
            int _5419 = S1_COLOR_ARG1 & 15;
            vec4 _5416;
            if (_5419 == 0)
            {
                _5416 = _5158;
            }
            else
            {
                if (_5419 == 2)
                {
                    _5416 = _3506;
                }
                else
                {
                    if (_5419 == 3)
                    {
                        _5416 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5416 = _5202;
                    }
                }
            }
            int _5436 = S1_COLOR_ARG2 & 15;
            vec4 _5433;
            if (_5436 == 0)
            {
                _5433 = _5158;
            }
            else
            {
                if (_5436 == 2)
                {
                    _5433 = _3506;
                }
                else
                {
                    if (_5436 == 3)
                    {
                        _5433 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5433 = _5202;
                    }
                }
            }
            vec4 _5450;
            if (S1_COLOR_OP == 2)
            {
                _5450 = _5416;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _5450 = _5433;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _5450 = _5416 * _5433;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _5450 = (_5416 * _5433) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _5450 = _5416 + _5433;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _5450 = mix(_5433, _5416, vec4(_3506.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _5450 = mix(_5433, _5416, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _5450 = mix(_5433, _5416, vec4(_5202.w));
                                        }
                                        else
                                        {
                                            _5450 = _5202;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5502 = S1_ALPHA_ARG1 & 15;
            vec4 _5499;
            if (_5502 == 0)
            {
                _5499 = _5158;
            }
            else
            {
                if (_5502 == 2)
                {
                    _5499 = _3506;
                }
                else
                {
                    if (_5502 == 3)
                    {
                        _5499 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5499 = _5202;
                    }
                }
            }
            int _5519 = S1_ALPHA_ARG2 & 15;
            vec4 _5516;
            if (_5519 == 0)
            {
                _5516 = _5158;
            }
            else
            {
                if (_5519 == 2)
                {
                    _5516 = _3506;
                }
                else
                {
                    if (_5519 == 3)
                    {
                        _5516 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5516 = _5202;
                    }
                }
            }
            vec4 _5533;
            if (S1_ALPHA_OP == 2)
            {
                _5533 = _5499;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _5533 = _5516;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _5533 = _5499 * _5516;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _5533 = (_5499 * _5516) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _5533 = _5499 + _5516;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _5533 = mix(_5516, _5499, vec4(_3506.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _5533 = mix(_5516, _5499, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _5533 = mix(_5516, _5499, vec4(_5202.w));
                                        }
                                        else
                                        {
                                            _5533 = _5202;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5202 = vec4(_5450.xyz, _5533.w);
        }
        if (STAGES > 2)
        {
            int _5596 = S2_COLOR_ARG1 & 15;
            vec4 _5593;
            if (_5596 == 0)
            {
                _5593 = _5158;
            }
            else
            {
                if (_5596 == 2)
                {
                    _5593 = _3584;
                }
                else
                {
                    if (_5596 == 3)
                    {
                        _5593 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5593 = _5202;
                    }
                }
            }
            int _5613 = S2_COLOR_ARG2 & 15;
            vec4 _5610;
            if (_5613 == 0)
            {
                _5610 = _5158;
            }
            else
            {
                if (_5613 == 2)
                {
                    _5610 = _3584;
                }
                else
                {
                    if (_5613 == 3)
                    {
                        _5610 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5610 = _5202;
                    }
                }
            }
            vec4 _5627;
            if (S2_COLOR_OP == 2)
            {
                _5627 = _5593;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _5627 = _5610;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _5627 = _5593 * _5610;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _5627 = (_5593 * _5610) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _5627 = _5593 + _5610;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _5627 = mix(_5610, _5593, vec4(_3584.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _5627 = mix(_5610, _5593, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _5627 = mix(_5610, _5593, vec4(_5202.w));
                                        }
                                        else
                                        {
                                            _5627 = _5202;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5679 = S2_ALPHA_ARG1 & 15;
            vec4 _5676;
            if (_5679 == 0)
            {
                _5676 = _5158;
            }
            else
            {
                if (_5679 == 2)
                {
                    _5676 = _3584;
                }
                else
                {
                    if (_5679 == 3)
                    {
                        _5676 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5676 = _5202;
                    }
                }
            }
            int _5696 = S2_ALPHA_ARG2 & 15;
            vec4 _5693;
            if (_5696 == 0)
            {
                _5693 = _5158;
            }
            else
            {
                if (_5696 == 2)
                {
                    _5693 = _3584;
                }
                else
                {
                    if (_5696 == 3)
                    {
                        _5693 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5693 = _5202;
                    }
                }
            }
            vec4 _5710;
            if (S2_ALPHA_OP == 2)
            {
                _5710 = _5676;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _5710 = _5693;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _5710 = _5676 * _5693;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _5710 = (_5676 * _5693) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _5710 = _5676 + _5693;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _5710 = mix(_5693, _5676, vec4(_3584.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _5710 = mix(_5693, _5676, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _5710 = mix(_5693, _5676, vec4(_5202.w));
                                        }
                                        else
                                        {
                                            _5710 = _5202;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5202 = vec4(_5627.xyz, _5710.w);
        }
        if (STAGES > 3)
        {
            int _5773 = S3_COLOR_ARG1 & 15;
            vec4 _5770;
            if (_5773 == 0)
            {
                _5770 = _5158;
            }
            else
            {
                if (_5773 == 2)
                {
                    _5770 = _3662;
                }
                else
                {
                    if (_5773 == 3)
                    {
                        _5770 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5770 = _5202;
                    }
                }
            }
            int _5790 = S3_COLOR_ARG2 & 15;
            vec4 _5787;
            if (_5790 == 0)
            {
                _5787 = _5158;
            }
            else
            {
                if (_5790 == 2)
                {
                    _5787 = _3662;
                }
                else
                {
                    if (_5790 == 3)
                    {
                        _5787 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5787 = _5202;
                    }
                }
            }
            vec4 _5804;
            if (S3_COLOR_OP == 2)
            {
                _5804 = _5770;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _5804 = _5787;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _5804 = _5770 * _5787;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _5804 = (_5770 * _5787) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _5804 = _5770 + _5787;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _5804 = mix(_5787, _5770, vec4(_3662.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _5804 = mix(_5787, _5770, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _5804 = mix(_5787, _5770, vec4(_5202.w));
                                        }
                                        else
                                        {
                                            _5804 = _5202;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _5856 = S3_ALPHA_ARG1 & 15;
            vec4 _5853;
            if (_5856 == 0)
            {
                _5853 = _5158;
            }
            else
            {
                if (_5856 == 2)
                {
                    _5853 = _3662;
                }
                else
                {
                    if (_5856 == 3)
                    {
                        _5853 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5853 = _5202;
                    }
                }
            }
            int _5873 = S3_ALPHA_ARG2 & 15;
            vec4 _5870;
            if (_5873 == 0)
            {
                _5870 = _5158;
            }
            else
            {
                if (_5873 == 2)
                {
                    _5870 = _3662;
                }
                else
                {
                    if (_5873 == 3)
                    {
                        _5870 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _5870 = _5202;
                    }
                }
            }
            vec4 _5887;
            if (S3_ALPHA_OP == 2)
            {
                _5887 = _5853;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _5887 = _5870;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _5887 = _5853 * _5870;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _5887 = (_5853 * _5870) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _5887 = _5853 + _5870;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _5887 = mix(_5870, _5853, vec4(_3662.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _5887 = mix(_5870, _5853, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _5887 = mix(_5870, _5853, vec4(_5202.w));
                                        }
                                        else
                                        {
                                            _5887 = _5202;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _5202 = vec4(_5804.xyz, _5887.w);
        }
        _8457 = _5202;
    }
    if (ALPHA_TEST != 0)
    {
        if (_8455.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _8462 = _8455;
    vec4 _8463 = _8456;
    vec4 _8464 = _8457;
    vec4 _5937;
    do
    {
        float _6086;
        if (vView.w != 0.0)
        {
            _6086 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _6086 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _6111 = clamp(_8462.xyz, vec3(0.0), vec3(1.0));
            vec3 _5959 = _6111 * clamp(_8462.w, 0.0, 1.0);
            vec3 _6117 = abs(_5959);
            vec3 _6119 = _6117 * vec3(0.077399380505084991455078125);
            vec3 _6124 = pow((_6117 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6112;
            if (_6117.x <= 0.040449999272823333740234375)
            {
                _6112 = _6119.x;
            }
            else
            {
                _6112 = _6124.x;
            }
            float _6113;
            if (_6117.y <= 0.040449999272823333740234375)
            {
                _6113 = _6119.y;
            }
            else
            {
                _6113 = _6124.y;
            }
            float _6114;
            if (_6117.z <= 0.040449999272823333740234375)
            {
                _6114 = _6119.z;
            }
            else
            {
                _6114 = _6124.z;
            }
            vec3 _6159 = abs(_6111);
            vec3 _6161 = _6159 * vec3(0.077399380505084991455078125);
            vec3 _6166 = pow((_6159 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6154;
            if (_6159.x <= 0.040449999272823333740234375)
            {
                _6154 = _6161.x;
            }
            else
            {
                _6154 = _6166.x;
            }
            float _6155;
            if (_6159.y <= 0.040449999272823333740234375)
            {
                _6155 = _6161.y;
            }
            else
            {
                _6155 = _6166.y;
            }
            float _6156;
            if (_6159.z <= 0.040449999272823333740234375)
            {
                _6156 = _6161.z;
            }
            else
            {
                _6156 = _6166.z;
            }
            _5937 = vec4(min((vec3(ivec3(sign(_5959))) * vec3(_6112, _6113, _6114)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_6111))) * vec3(_6154, _6155, _6156)) * _6086, 1.0);
            break;
        }
        vec3 _6198 = clamp(_8462.xyz, vec3(0.0), vec3(1.0));
        vec3 _6204 = abs(_6198);
        vec3 _6206 = _6204 * vec3(0.077399380505084991455078125);
        vec3 _6211 = pow((_6204 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _6199;
        if (_6204.x <= 0.040449999272823333740234375)
        {
            _6199 = _6206.x;
        }
        else
        {
            _6199 = _6211.x;
        }
        float _6200;
        if (_6204.y <= 0.040449999272823333740234375)
        {
            _6200 = _6206.y;
        }
        else
        {
            _6200 = _6211.y;
        }
        float _6201;
        if (_6204.z <= 0.040449999272823333740234375)
        {
            _6201 = _6206.z;
        }
        else
        {
            _6201 = _6211.z;
        }
        vec3 _6240 = vec3(ivec3(sign(_6198))) * vec3(_6199, _6200, _6201);
        vec3 _5938;
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _6243 = clamp(_8463.xyz, vec3(0.0), vec3(1.0));
            vec3 _6249 = abs(_6243);
            vec3 _6251 = _6249 * vec3(0.077399380505084991455078125);
            vec3 _6256 = pow((_6249 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6244;
            if (_6249.x <= 0.040449999272823333740234375)
            {
                _6244 = _6251.x;
            }
            else
            {
                _6244 = _6256.x;
            }
            float _6245;
            if (_6249.y <= 0.040449999272823333740234375)
            {
                _6245 = _6251.y;
            }
            else
            {
                _6245 = _6256.y;
            }
            float _6246;
            if (_6249.z <= 0.040449999272823333740234375)
            {
                _6246 = _6251.z;
            }
            else
            {
                _6246 = _6256.z;
            }
            vec3 _6285 = vec3(ivec3(sign(_6243))) * vec3(_6244, _6245, _6246);
            vec3 _5987 = normalize(-vView.xyz);
            float _5991 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _5939 = vec3(0.0);
            vec3 _5940 = vec3(0.0);
            float _5941 = 1.0;
            int _5942 = 0;
            vec3 _6288 = clamp(_8464.xyz, vec3(0.0), vec3(1.0));
            vec3 _6294 = abs(_6288);
            vec3 _6296 = _6294 * vec3(0.077399380505084991455078125);
            vec3 _6301 = pow((_6294 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _6289;
            if (_6294.x <= 0.040449999272823333740234375)
            {
                _6289 = _6296.x;
            }
            else
            {
                _6289 = _6301.x;
            }
            float _6290;
            if (_6294.y <= 0.040449999272823333740234375)
            {
                _6290 = _6296.y;
            }
            else
            {
                _6290 = _6301.y;
            }
            float _6291;
            if (_6294.z <= 0.040449999272823333740234375)
            {
                _6291 = _6296.z;
            }
            else
            {
                _6291 = _6301.z;
            }
            vec3 _6330 = vec3(ivec3(sign(_6288))) * vec3(_6289, _6290, _6291);
            float _5943;
            float _6345;
            bool _6349;
            float _6350;
            float _6500;
            bool _6501;
            float _6530;
            bool _6543;
            bool _6545;
            float _6546;
            float _6638;
            bool _6657;
            int _6658;
            float _6659;
            float _6744;
            bool _6745;
            float _6789;
            bool _6790;
            float _6819;
            bool _6860;
            int _6861;
            float _6862;
            float _6947;
            bool _6948;
            float _6992;
            bool _6993;
            float _7022;
            float _7064;
            float _7081;
            bool _7082;
            float _7182;
            float _7204;
            float _7226;
            float _7248;
            float _7270;
            vec4 _7291;
            vec4 _7292;
            vec4 _7293;
            vec4 _7294;
            float _7493;
            float _7567;
            float _7589;
            float _7611;
            float _7628;
            bool _7629;
            float _7729;
            float _7751;
            float _7773;
            float _7795;
            float _7817;
            vec4 _7838;
            vec4 _7839;
            vec4 _7840;
            vec4 _7841;
            float _8040;
            float _8114;
            float _8136;
            float _8158;
            float _8159;
            vec3 _8160;
            vec2 _8376;
            float _8377;
            int _8378;
            float _8379;
            float _8380;
            vec2 _8403;
            float _8404;
            int _8405;
            float _8406;
            float _8407;
            vec4 _8472;
            float _8473;
            float _8474;
            vec4 _8493;
            float _8494;
            float _8495;
            for (;;)
            {
                if (!(_5942 < 10))
                {
                    break;
                }
                if (_5942 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_5942].shadow.x > 0.5)
                {
                    do
                    {
                        int _6358 = int(SceneLights_1.gObjectLights.data[_5942].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_5942].shadow.y <= 0.0)
                        {
                            _6345 = 1.0;
                            break;
                        }
                        float _6348 = 0.0;
                        if (_6358 == 16)
                        {
                            _6542 = false;
                            do
                            {
                                int _6554 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _6348 = 0.0;
                                int _6544 = 0;
                                for (;;)
                                {
                                    bool _6562_ladder_break = false;
                                    do
                                    {
                                        if (!(_6544 < 4))
                                        {
                                            _6562_ladder_break = true;
                                            break;
                                        }
                                        if (_6544 >= _6554)
                                        {
                                            _6562_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _6638 = length(vView.xyz - DeferredShadows_1.gCascadeCenter.data[_6544].xyz);
                                        }
                                        else
                                        {
                                            _6638 = vView.z;
                                        }
                                        if (_6638 > DeferredShadows_1.gCascadeSplit[_6544])
                                        {
                                            _6545 = true;
                                        }
                                        else
                                        {
                                            int _6666 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _6745 = true;
                                                }
                                                else
                                                {
                                                    _6745 = DeferredShadows_1.gCascadeTexel[_6544] <= 0.0;
                                                }
                                                if (_6745)
                                                {
                                                    _6744 = 1.0;
                                                    break;
                                                }
                                                _6744 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_6544]);
                                                break;
                                            } while(false);
                                            if (_6666 >= 3)
                                            {
                                                _6657 = _6666 <= 5;
                                            }
                                            else
                                            {
                                                _6657 = false;
                                            }
                                            if (_6657)
                                            {
                                                _6658 = clamp(int(floor((((float(3 + (2 * (_6666 - 3))) * _6744) - 1.0) * 0.5) + 0.5)), 1, _6666 + (-2)) + 2;
                                                _6659 = 1.0;
                                            }
                                            else
                                            {
                                                _6658 = _6666;
                                                _6659 = _6744;
                                            }
                                            do
                                            {
                                                if (_6658 == 1)
                                                {
                                                    _6789 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_6658 == 2)
                                                {
                                                    _6790 = true;
                                                }
                                                else
                                                {
                                                    _6790 = _6658 == 6;
                                                }
                                                if (_6790)
                                                {
                                                    _6789 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_6658 >= 3)
                                                {
                                                    _6790 = _6658 <= 5;
                                                }
                                                else
                                                {
                                                    _6790 = false;
                                                }
                                                if (_6790)
                                                {
                                                    _6789 = float(_6658 - 3) + 1.5;
                                                    break;
                                                }
                                                _6789 = 0.0;
                                                break;
                                            } while(false);
                                            float _6682 = _6659;
                                            float _6683 = _6789 * _6682;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _6819 = max(1.0, _6683);
                                            }
                                            else
                                            {
                                                _6819 = 1.0;
                                            }
                                            vec3 _6691 = vView.xyz + (_2865 * ((SceneLights_1.gObjectLights.data[_5942].shadow.z * _6819) * DeferredShadows_1.gCascadeTexel[_6544]));
                                            int _6833 = _6544 * 4;
                                            vec3 _6859 = (((DeferredShadows_1.gCascadeMatrix.data[_6833].xyz * _6691.x) + (DeferredShadows_1.gCascadeMatrix.data[_6833 + 1].xyz * _6691.y)) + (DeferredShadows_1.gCascadeMatrix.data[_6833 + 2].xyz * _6691.z)) + DeferredShadows_1.gCascadeMatrix.data[_6833 + 3].xyz;
                                            float _6697 = (_6683 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _6698 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _6700 = 1.0 - _6698;
                                            float _6703 = _6859.z;
                                            _8472 = vec4(_6698, _6698, _6700, _6700);
                                            _8473 = float(_6544);
                                            _8474 = _6703;
                                            _8376 = _6859.xy;
                                            _8377 = DeferredShadows_1.gCascadeParams.z * _6659;
                                            _8378 = _6658;
                                            _8379 = DeferredShadows_1.gCascadePcf.y;
                                            if (_6703 >= 1.0)
                                            {
                                                _6659 = 1.0;
                                            }
                                            else
                                            {
                                                _6659 = -1.0;
                                            }
                                            _8380 = _6659;
                                            float _6721 = _6859.x;
                                            if (_6721 < _6697)
                                            {
                                                _6657 = true;
                                            }
                                            else
                                            {
                                                _6657 = _6859.y < _6697;
                                            }
                                            if (_6657)
                                            {
                                                _6657 = true;
                                            }
                                            else
                                            {
                                                _6657 = _6721 > (1.0 - _6697);
                                            }
                                            if (_6657)
                                            {
                                                _6657 = true;
                                            }
                                            else
                                            {
                                                _6657 = _6859.y > (1.0 - _6697);
                                            }
                                            _6545 = !(!_6657);
                                        }
                                        if (_6545)
                                        {
                                            break;
                                        }
                                        _8493 = _8472;
                                        _8494 = _8473;
                                        _8495 = _8474;
                                        _8403 = _8376;
                                        _8404 = _8377;
                                        _8405 = _8378;
                                        _8406 = _8379;
                                        _8407 = _8380;
                                        if (_6544 > 0)
                                        {
                                            _6546 = DeferredShadows_1.gCascadeSplit[_6544 - 1];
                                        }
                                        else
                                        {
                                            _6546 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _6603 = (DeferredShadows_1.gCascadeSplit[_6544] - _6546) * DeferredShadows_1.gCascadeParams.y;
                                        if (_6603 > 0.0)
                                        {
                                            _6546 = clamp((_6638 - (DeferredShadows_1.gCascadeSplit[_6544] - _6603)) / _6603, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _6546 = 0.0;
                                        }
                                        _6348 = _6546;
                                        if (_6546 > 0.0)
                                        {
                                            if ((_6544 + 1) >= _6554)
                                            {
                                                _8407 = 1.0;
                                            }
                                            else
                                            {
                                                int _6620 = _6544 + 1;
                                                int _6869 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _6948 = true;
                                                    }
                                                    else
                                                    {
                                                        _6948 = DeferredShadows_1.gCascadeTexel[_6620] <= 0.0;
                                                    }
                                                    if (_6948)
                                                    {
                                                        _6947 = 1.0;
                                                        break;
                                                    }
                                                    _6947 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_6620]);
                                                    break;
                                                } while(false);
                                                if (_6869 >= 3)
                                                {
                                                    _6860 = _6869 <= 5;
                                                }
                                                else
                                                {
                                                    _6860 = false;
                                                }
                                                if (_6860)
                                                {
                                                    _6861 = clamp(int(floor((((float(3 + (2 * (_6869 - 3))) * _6947) - 1.0) * 0.5) + 0.5)), 1, _6869 + (-2)) + 2;
                                                    _6862 = 1.0;
                                                }
                                                else
                                                {
                                                    _6861 = _6869;
                                                    _6862 = _6947;
                                                }
                                                do
                                                {
                                                    if (_6861 == 1)
                                                    {
                                                        _6992 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_6861 == 2)
                                                    {
                                                        _6993 = true;
                                                    }
                                                    else
                                                    {
                                                        _6993 = _6861 == 6;
                                                    }
                                                    if (_6993)
                                                    {
                                                        _6992 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_6861 >= 3)
                                                    {
                                                        _6993 = _6861 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _6993 = false;
                                                    }
                                                    if (_6993)
                                                    {
                                                        _6992 = float(_6861 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _6992 = 0.0;
                                                    break;
                                                } while(false);
                                                float _6885 = _6862;
                                                float _6886 = _6992 * _6885;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _7022 = max(1.0, _6886);
                                                }
                                                else
                                                {
                                                    _7022 = 1.0;
                                                }
                                                vec3 _6894 = vView.xyz + (_2865 * ((SceneLights_1.gObjectLights.data[_5942].shadow.z * _7022) * DeferredShadows_1.gCascadeTexel[_6620]));
                                                int _7036 = _6620 * 4;
                                                vec3 _7062 = (((DeferredShadows_1.gCascadeMatrix.data[_7036].xyz * _6894.x) + (DeferredShadows_1.gCascadeMatrix.data[_7036 + 1].xyz * _6894.y)) + (DeferredShadows_1.gCascadeMatrix.data[_7036 + 2].xyz * _6894.z)) + DeferredShadows_1.gCascadeMatrix.data[_7036 + 3].xyz;
                                                float _6900 = (_6886 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _6901 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _6903 = 1.0 - _6901;
                                                float _6906 = _7062.z;
                                                _8493 = vec4(_6901, _6901, _6903, _6903);
                                                _8494 = float(_6620);
                                                _8495 = _6906;
                                                _8403 = _7062.xy;
                                                _8404 = DeferredShadows_1.gCascadeParams.z * _6862;
                                                _8405 = _6861;
                                                _8406 = DeferredShadows_1.gCascadePcf.y;
                                                if (_6906 >= 1.0)
                                                {
                                                    _6862 = 1.0;
                                                }
                                                else
                                                {
                                                    _6862 = -1.0;
                                                }
                                                _8407 = _6862;
                                                float _6924 = _7062.x;
                                                if (_6924 < _6900)
                                                {
                                                    _6860 = true;
                                                }
                                                else
                                                {
                                                    _6860 = _7062.y < _6900;
                                                }
                                                if (_6860)
                                                {
                                                    _6860 = true;
                                                }
                                                else
                                                {
                                                    _6860 = _6924 > (1.0 - _6900);
                                                }
                                                if (_6860)
                                                {
                                                    _6860 = true;
                                                }
                                                else
                                                {
                                                    _6860 = _7062.y > (1.0 - _6900);
                                                }
                                                if (!(!_6860))
                                                {
                                                    _6348 = 0.0;
                                                }
                                            }
                                        }
                                        _6542 = true;
                                        _6543 = true;
                                        _6562_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_6562_ladder_break)
                                    {
                                        break;
                                    }
                                    _6544++;
                                    continue;
                                }
                                if (_6542)
                                {
                                    break;
                                }
                                _6542 = true;
                                _6543 = false;
                                break;
                            } while(false);
                            if (!_6543)
                            {
                                _6345 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_6358 < 0)
                            {
                                _6349 = true;
                            }
                            else
                            {
                                _6349 = _6358 >= 16;
                            }
                            if (_6349)
                            {
                                _6345 = 1.0;
                                break;
                            }
                            int _6377 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_6377 == 1)
                                {
                                    _6500 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_6377 == 2)
                                {
                                    _6501 = true;
                                }
                                else
                                {
                                    _6501 = _6377 == 6;
                                }
                                if (_6501)
                                {
                                    _6500 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_6377 >= 3)
                                {
                                    _6501 = _6377 <= 5;
                                }
                                else
                                {
                                    _6501 = false;
                                }
                                if (_6501)
                                {
                                    _6500 = float(_6377 - 3) + 1.5;
                                    break;
                                }
                                _6500 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _6530 = max(1.0, _6500);
                            }
                            else
                            {
                                _6530 = 1.0;
                            }
                            vec3 _6390 = vView.xyz + (_2865 * ((SceneLights_1.gObjectLights.data[_5942].shadow.z * _6530) * length(SceneLights_1.gObjectLights.data[_5942].position.xyz - vView.xyz)));
                            int _6391 = _6358 * 4;
                            vec4 _6413 = (((DeferredShadows_1.gShadowMatrix.data[_6391] * _6390.x) + (DeferredShadows_1.gShadowMatrix.data[_6391 + 1] * _6390.y)) + (DeferredShadows_1.gShadowMatrix.data[_6391 + 2] * _6390.z)) + DeferredShadows_1.gShadowMatrix.data[_6391 + 3];
                            float _6414 = _6413.w;
                            if (_6414 <= 0.0)
                            {
                                _6345 = 1.0;
                                break;
                            }
                            vec3 _6420 = _6413.xyz / vec3(_6414);
                            float _6425 = _6420.z;
                            if (_6425 >= 1.0)
                            {
                                _6349 = true;
                            }
                            else
                            {
                                _6349 = _6420.x < DeferredShadows_1.gShadowRect.data[_6358].x;
                            }
                            if (_6349)
                            {
                                _6349 = true;
                            }
                            else
                            {
                                _6349 = _6420.y < DeferredShadows_1.gShadowRect.data[_6358].y;
                            }
                            if (_6349)
                            {
                                _6349 = true;
                            }
                            else
                            {
                                _6349 = _6420.x > DeferredShadows_1.gShadowRect.data[_6358].z;
                            }
                            if (_6349)
                            {
                                _6349 = true;
                            }
                            else
                            {
                                _6349 = _6420.y > DeferredShadows_1.gShadowRect.data[_6358].w;
                            }
                            if (_6349)
                            {
                                _6345 = 1.0;
                                break;
                            }
                            float _6459 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _6467 = vec4(DeferredShadows_1.gShadowRect.data[_6358].xy + vec2(_6459), DeferredShadows_1.gShadowRect.data[_6358].zw - vec2(_6459));
                            _8472 = _6467;
                            _8473 = -1.0;
                            _8474 = _6425;
                            vec2 _6470 = _6420.xy;
                            _8376 = _6470;
                            _8377 = DeferredShadows_1.gShadowParams.x;
                            _8378 = _6377;
                            _8379 = DeferredShadows_1.gShadowParams.z;
                            _8380 = -1.0;
                            _8493 = _6467;
                            _8494 = -1.0;
                            _8495 = _6425;
                            _8403 = _6470;
                            _8404 = DeferredShadows_1.gShadowParams.x;
                            _8405 = _6377;
                            _8406 = DeferredShadows_1.gShadowParams.z;
                            _8407 = -1.0;
                        }
                        do
                        {
                            if (_8380 >= 0.0)
                            {
                                _7064 = _8380;
                                break;
                            }
                            do
                            {
                                if (_8378 == 1)
                                {
                                    float _7091 = _8379 * _8377;
                                    float _7092 = _7091 * 0.5;
                                    float _7093 = _7091 * (-0.5);
                                    do
                                    {
                                        vec2 _7189 = clamp(_8376 + vec2(_7093), _8472.xy, _8472.zw);
                                        if (_8473 < 0.0)
                                        {
                                            _7182 = texture(tex8, vec3(_7189, _8474));
                                            break;
                                        }
                                        _7182 = texture(tex9, vec4(vec3(_7189, _8473), _8474));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7211 = clamp(_8376 + vec2(_7092, _7093), _8472.xy, _8472.zw);
                                        if (_8473 < 0.0)
                                        {
                                            _7204 = texture(tex8, vec3(_7211, _8474));
                                            break;
                                        }
                                        _7204 = texture(tex9, vec4(vec3(_7211, _8473), _8474));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7233 = clamp(_8376 + vec2(_7093, _7092), _8472.xy, _8472.zw);
                                        if (_8473 < 0.0)
                                        {
                                            _7226 = texture(tex8, vec3(_7233, _8474));
                                            break;
                                        }
                                        _7226 = texture(tex9, vec4(vec3(_7233, _8473), _8474));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _7255 = clamp(_8376 + vec2(_7092), _8472.xy, _8472.zw);
                                        if (_8473 < 0.0)
                                        {
                                            _7248 = texture(tex8, vec3(_7255, _8474));
                                            break;
                                        }
                                        _7248 = texture(tex9, vec4(vec3(_7255, _8473), _8474));
                                        break;
                                    } while(false);
                                    _7081 = (((_7182 + _7204) + _7226) + _7248) * 0.25;
                                    break;
                                }
                                if (_8378 == 2)
                                {
                                    int _7083 = -1;
                                    float _7084 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7083 <= 1))
                                        {
                                            break;
                                        }
                                        int _7085 = -1;
                                        for (;;)
                                        {
                                            if (!(_7085 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _7277 = clamp(_8376 + (vec2(float(_7085), float(_7083)) * (_8379 * _8377)), _8472.xy, _8472.zw);
                                                if (_8473 < 0.0)
                                                {
                                                    _7270 = texture(tex8, vec3(_7277, _8474));
                                                    break;
                                                }
                                                _7270 = texture(tex9, vec4(vec3(_7277, _8473), _8474));
                                                break;
                                            } while(false);
                                            _7085++;
                                            _7084 += _7270;
                                            continue;
                                        }
                                        _7083++;
                                        continue;
                                    }
                                    _7081 = _7084 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_8378 >= 3)
                                {
                                    _7082 = _8378 <= 5;
                                }
                                else
                                {
                                    _7082 = false;
                                }
                                if (_7082)
                                {
                                    int _7164 = 3 + (2 * (_8378 - 3));
                                    vec2 _7303 = (_8376 / vec2(_8377)) + vec2(0.5);
                                    vec2 _7304 = floor(_7303);
                                    vec2 _7305 = _7303 - _7304;
                                    vec2 _7308 = (_7304 - vec2(0.5)) * _8377;
                                    float _7309 = _7305.x;
                                    if (_7164 == 3)
                                    {
                                        float _7424 = 2.0 * _7309;
                                        float _7425 = 3.0 - _7424;
                                        float _7426 = 1.0 + _7424;
                                        _7291 = vec4(_7425, _7426, 0.0, 0.0);
                                        _7292 = vec4(((2.0 - _7309) / _7425) - 1.0, (_7309 / _7426) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7164 == 5)
                                        {
                                            float _7409 = 3.0 * _7309;
                                            float _7410 = 4.0 - _7409;
                                            float _7411 = 1.0 + _7409;
                                            _7291 = vec4(_7410, 7.0, _7411, 0.0);
                                            _7292 = vec4(((3.0 - (2.0 * _7309)) / _7410) - 2.0, (3.0 + _7309) * 0.14285714924335479736328125, (_7309 / _7411) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _7383 = 5.0 * _7309;
                                            float _7384 = _7383 - 6.0;
                                            float _7385 = 11.0 * _7309;
                                            float _7386 = _7385 - 28.0;
                                            float _7388 = (-17.0) - _7385;
                                            float _7390 = (-1.0) - _7383;
                                            _7291 = vec4(_7384, _7386, _7388, _7390);
                                            float _7392 = 4.0 * _7309;
                                            _7292 = vec4(((_7392 - 5.0) / _7384) - 3.0, ((_7392 - 16.0) / _7386) - 1.0, (((-5.0) - (7.0 * _7309)) / _7388) + 1.0, ((-_7309) / _7390) + 3.0);
                                        }
                                    }
                                    float _7311 = _7305.y;
                                    if (_7164 == 3)
                                    {
                                        float _7481 = 2.0 * _7311;
                                        float _7482 = 3.0 - _7481;
                                        float _7483 = 1.0 + _7481;
                                        _7293 = vec4(_7482, _7483, 0.0, 0.0);
                                        _7294 = vec4(((2.0 - _7311) / _7482) - 1.0, (_7311 / _7483) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_7164 == 5)
                                        {
                                            float _7466 = 3.0 * _7311;
                                            float _7467 = 4.0 - _7466;
                                            float _7468 = 1.0 + _7466;
                                            _7293 = vec4(_7467, 7.0, _7468, 0.0);
                                            _7294 = vec4(((3.0 - (2.0 * _7311)) / _7467) - 2.0, (3.0 + _7311) * 0.14285714924335479736328125, (_7311 / _7468) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _7440 = 5.0 * _7311;
                                            float _7441 = _7440 - 6.0;
                                            float _7442 = 11.0 * _7311;
                                            float _7443 = _7442 - 28.0;
                                            float _7445 = (-17.0) - _7442;
                                            float _7447 = (-1.0) - _7440;
                                            _7293 = vec4(_7441, _7443, _7445, _7447);
                                            float _7449 = 4.0 * _7311;
                                            _7294 = vec4(((_7449 - 5.0) / _7441) - 3.0, ((_7449 - 16.0) / _7443) - 1.0, (((-5.0) - (7.0 * _7311)) / _7445) + 1.0, ((-_7311) / _7447) + 3.0);
                                        }
                                    }
                                    int _7314 = (_7164 / 2) + 1;
                                    int _7295 = 0;
                                    float _7296 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_7295 < 4))
                                        {
                                            break;
                                        }
                                        if (_7295 >= _7314)
                                        {
                                            break;
                                        }
                                        int _7297 = 0;
                                        for (;;)
                                        {
                                            if (!(_7297 < 4))
                                            {
                                                break;
                                            }
                                            if (_7297 >= _7314)
                                            {
                                                break;
                                            }
                                            int _7339 = _7297;
                                            do
                                            {
                                                vec2 _7500 = clamp(_7308 + (vec2(_7292[_7339], _7294[_7295]) * _8377), _8472.xy, _8472.zw);
                                                if (_8473 < 0.0)
                                                {
                                                    _7493 = texture(tex8, vec3(_7500, _8474));
                                                    break;
                                                }
                                                _7493 = texture(tex9, vec4(vec3(_7500, _8473), _8474));
                                                break;
                                            } while(false);
                                            _7297++;
                                            _7296 += ((_7291[_7339] * _7293[_7295]) * _7493);
                                            continue;
                                        }
                                        _7295++;
                                        continue;
                                    }
                                    _7081 = _7296 / (dot(_7291, vec4(1.0)) * dot(_7293, vec4(1.0)));
                                    break;
                                }
                                if (_8378 == 6)
                                {
                                    int _7174 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _7175 = _8379 * _8377;
                                    float _7519 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _7514 = 0;
                                    float _7515 = 0.0;
                                    float _7520 = float(_7174);
                                    for (;;)
                                    {
                                        if (!(_7514 < 32))
                                        {
                                            break;
                                        }
                                        if (_7514 >= _7174)
                                        {
                                            break;
                                        }
                                        float _7541 = (float(_7514) * 2.3999631404876708984375) + _7519;
                                        do
                                        {
                                            vec2 _7574 = clamp(_8376 + (vec2(cos(_7541), sin(_7541)) * (sqrt((float(_7514) + 0.5) / _7520) * _7175)), _8472.xy, _8472.zw);
                                            if (_8473 < 0.0)
                                            {
                                                _7567 = texture(tex8, vec3(_7574, _8474));
                                                break;
                                            }
                                            _7567 = texture(tex9, vec4(vec3(_7574, _8473), _8474));
                                            break;
                                        } while(false);
                                        _7514++;
                                        _7515 += _7567;
                                        continue;
                                    }
                                    _7081 = _7515 / _7520;
                                    break;
                                }
                                do
                                {
                                    vec2 _7596 = clamp(_8376, _8472.xy, _8472.zw);
                                    if (_8473 < 0.0)
                                    {
                                        _7589 = texture(tex8, vec3(_7596, _8474));
                                        break;
                                    }
                                    _7589 = texture(tex9, vec4(vec3(_7596, _8473), _8474));
                                    break;
                                } while(false);
                                _7081 = _7589;
                                break;
                            } while(false);
                            _7064 = _7081;
                            break;
                        } while(false);
                        if (_6348 > 0.0)
                        {
                            do
                            {
                                if (_8407 >= 0.0)
                                {
                                    _7611 = _8407;
                                    break;
                                }
                                do
                                {
                                    if (_8405 == 1)
                                    {
                                        float _7638 = _8406 * _8404;
                                        float _7639 = _7638 * 0.5;
                                        float _7640 = _7638 * (-0.5);
                                        do
                                        {
                                            vec2 _7736 = clamp(_8403 + vec2(_7640), _8493.xy, _8493.zw);
                                            if (_8494 < 0.0)
                                            {
                                                _7729 = texture(tex8, vec3(_7736, _8495));
                                                break;
                                            }
                                            _7729 = texture(tex9, vec4(vec3(_7736, _8494), _8495));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _7758 = clamp(_8403 + vec2(_7639, _7640), _8493.xy, _8493.zw);
                                            if (_8494 < 0.0)
                                            {
                                                _7751 = texture(tex8, vec3(_7758, _8495));
                                                break;
                                            }
                                            _7751 = texture(tex9, vec4(vec3(_7758, _8494), _8495));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _7780 = clamp(_8403 + vec2(_7640, _7639), _8493.xy, _8493.zw);
                                            if (_8494 < 0.0)
                                            {
                                                _7773 = texture(tex8, vec3(_7780, _8495));
                                                break;
                                            }
                                            _7773 = texture(tex9, vec4(vec3(_7780, _8494), _8495));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _7802 = clamp(_8403 + vec2(_7639), _8493.xy, _8493.zw);
                                            if (_8494 < 0.0)
                                            {
                                                _7795 = texture(tex8, vec3(_7802, _8495));
                                                break;
                                            }
                                            _7795 = texture(tex9, vec4(vec3(_7802, _8494), _8495));
                                            break;
                                        } while(false);
                                        _7628 = (((_7729 + _7751) + _7773) + _7795) * 0.25;
                                        break;
                                    }
                                    if (_8405 == 2)
                                    {
                                        int _7630 = -1;
                                        float _7631 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_7630 <= 1))
                                            {
                                                break;
                                            }
                                            int _7632 = -1;
                                            for (;;)
                                            {
                                                if (!(_7632 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _7824 = clamp(_8403 + (vec2(float(_7632), float(_7630)) * (_8406 * _8404)), _8493.xy, _8493.zw);
                                                    if (_8494 < 0.0)
                                                    {
                                                        _7817 = texture(tex8, vec3(_7824, _8495));
                                                        break;
                                                    }
                                                    _7817 = texture(tex9, vec4(vec3(_7824, _8494), _8495));
                                                    break;
                                                } while(false);
                                                _7632++;
                                                _7631 += _7817;
                                                continue;
                                            }
                                            _7630++;
                                            continue;
                                        }
                                        _7628 = _7631 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_8405 >= 3)
                                    {
                                        _7629 = _8405 <= 5;
                                    }
                                    else
                                    {
                                        _7629 = false;
                                    }
                                    if (_7629)
                                    {
                                        int _7711 = 3 + (2 * (_8405 - 3));
                                        vec2 _7850 = (_8403 / vec2(_8404)) + vec2(0.5);
                                        vec2 _7851 = floor(_7850);
                                        vec2 _7852 = _7850 - _7851;
                                        vec2 _7855 = (_7851 - vec2(0.5)) * _8404;
                                        float _7856 = _7852.x;
                                        if (_7711 == 3)
                                        {
                                            float _7971 = 2.0 * _7856;
                                            float _7972 = 3.0 - _7971;
                                            float _7973 = 1.0 + _7971;
                                            _7838 = vec4(_7972, _7973, 0.0, 0.0);
                                            _7839 = vec4(((2.0 - _7856) / _7972) - 1.0, (_7856 / _7973) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_7711 == 5)
                                            {
                                                float _7956 = 3.0 * _7856;
                                                float _7957 = 4.0 - _7956;
                                                float _7958 = 1.0 + _7956;
                                                _7838 = vec4(_7957, 7.0, _7958, 0.0);
                                                _7839 = vec4(((3.0 - (2.0 * _7856)) / _7957) - 2.0, (3.0 + _7856) * 0.14285714924335479736328125, (_7856 / _7958) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _7930 = 5.0 * _7856;
                                                float _7931 = _7930 - 6.0;
                                                float _7932 = 11.0 * _7856;
                                                float _7933 = _7932 - 28.0;
                                                float _7935 = (-17.0) - _7932;
                                                float _7937 = (-1.0) - _7930;
                                                _7838 = vec4(_7931, _7933, _7935, _7937);
                                                float _7939 = 4.0 * _7856;
                                                _7839 = vec4(((_7939 - 5.0) / _7931) - 3.0, ((_7939 - 16.0) / _7933) - 1.0, (((-5.0) - (7.0 * _7856)) / _7935) + 1.0, ((-_7856) / _7937) + 3.0);
                                            }
                                        }
                                        float _7858 = _7852.y;
                                        if (_7711 == 3)
                                        {
                                            float _8028 = 2.0 * _7858;
                                            float _8029 = 3.0 - _8028;
                                            float _8030 = 1.0 + _8028;
                                            _7840 = vec4(_8029, _8030, 0.0, 0.0);
                                            _7841 = vec4(((2.0 - _7858) / _8029) - 1.0, (_7858 / _8030) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_7711 == 5)
                                            {
                                                float _8013 = 3.0 * _7858;
                                                float _8014 = 4.0 - _8013;
                                                float _8015 = 1.0 + _8013;
                                                _7840 = vec4(_8014, 7.0, _8015, 0.0);
                                                _7841 = vec4(((3.0 - (2.0 * _7858)) / _8014) - 2.0, (3.0 + _7858) * 0.14285714924335479736328125, (_7858 / _8015) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _7987 = 5.0 * _7858;
                                                float _7988 = _7987 - 6.0;
                                                float _7989 = 11.0 * _7858;
                                                float _7990 = _7989 - 28.0;
                                                float _7992 = (-17.0) - _7989;
                                                float _7994 = (-1.0) - _7987;
                                                _7840 = vec4(_7988, _7990, _7992, _7994);
                                                float _7996 = 4.0 * _7858;
                                                _7841 = vec4(((_7996 - 5.0) / _7988) - 3.0, ((_7996 - 16.0) / _7990) - 1.0, (((-5.0) - (7.0 * _7858)) / _7992) + 1.0, ((-_7858) / _7994) + 3.0);
                                            }
                                        }
                                        int _7861 = (_7711 / 2) + 1;
                                        int _7842 = 0;
                                        float _7843 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_7842 < 4))
                                            {
                                                break;
                                            }
                                            if (_7842 >= _7861)
                                            {
                                                break;
                                            }
                                            int _7844 = 0;
                                            for (;;)
                                            {
                                                if (!(_7844 < 4))
                                                {
                                                    break;
                                                }
                                                if (_7844 >= _7861)
                                                {
                                                    break;
                                                }
                                                int _7886 = _7844;
                                                do
                                                {
                                                    vec2 _8047 = clamp(_7855 + (vec2(_7839[_7886], _7841[_7842]) * _8404), _8493.xy, _8493.zw);
                                                    if (_8494 < 0.0)
                                                    {
                                                        _8040 = texture(tex8, vec3(_8047, _8495));
                                                        break;
                                                    }
                                                    _8040 = texture(tex9, vec4(vec3(_8047, _8494), _8495));
                                                    break;
                                                } while(false);
                                                _7844++;
                                                _7843 += ((_7838[_7886] * _7840[_7842]) * _8040);
                                                continue;
                                            }
                                            _7842++;
                                            continue;
                                        }
                                        _7628 = _7843 / (dot(_7838, vec4(1.0)) * dot(_7840, vec4(1.0)));
                                        break;
                                    }
                                    if (_8405 == 6)
                                    {
                                        int _7721 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _7722 = _8406 * _8404;
                                        float _8066 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _8061 = 0;
                                        float _8062 = 0.0;
                                        float _8067 = float(_7721);
                                        for (;;)
                                        {
                                            if (!(_8061 < 32))
                                            {
                                                break;
                                            }
                                            if (_8061 >= _7721)
                                            {
                                                break;
                                            }
                                            float _8088 = (float(_8061) * 2.3999631404876708984375) + _8066;
                                            do
                                            {
                                                vec2 _8121 = clamp(_8403 + (vec2(cos(_8088), sin(_8088)) * (sqrt((float(_8061) + 0.5) / _8067) * _7722)), _8493.xy, _8493.zw);
                                                if (_8494 < 0.0)
                                                {
                                                    _8114 = texture(tex8, vec3(_8121, _8495));
                                                    break;
                                                }
                                                _8114 = texture(tex9, vec4(vec3(_8121, _8494), _8495));
                                                break;
                                            } while(false);
                                            _8061++;
                                            _8062 += _8114;
                                            continue;
                                        }
                                        _7628 = _8062 / _8067;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _8143 = clamp(_8403, _8493.xy, _8493.zw);
                                        if (_8494 < 0.0)
                                        {
                                            _8136 = texture(tex8, vec3(_8143, _8495));
                                            break;
                                        }
                                        _8136 = texture(tex9, vec4(vec3(_8143, _8494), _8495));
                                        break;
                                    } while(false);
                                    _7628 = _8136;
                                    break;
                                } while(false);
                                _7611 = _7628;
                                break;
                            } while(false);
                            _6350 = mix(_7064, _7611, _6348);
                        }
                        else
                        {
                            _6350 = _7064;
                        }
                        _6345 = mix(1.0, _6350, SceneLights_1.gObjectLights.data[_5942].shadow.y);
                        break;
                    } while(false);
                    _5943 = _6345;
                }
                else
                {
                    _5943 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_5942].shadow.x + 0.5) - 1) == 16)
                {
                    _5941 = _5943;
                }
                do
                {
                    int _8165 = int(SceneLights_1.gObjectLights.data[_5942].color.w);
                    if (_8165 == 3)
                    {
                        _8160 = -SceneLights_1.gObjectLights.data[_5942].direction.xyz;
                        _8158 = 0.0;
                        _8159 = 1.0;
                    }
                    else
                    {
                        vec3 _8170 = SceneLights_1.gObjectLights.data[_5942].position.xyz - vView.xyz;
                        float _8172 = max(length(_8170), 9.9999999747524270787835121154785e-07);
                        if (_8172 >= SceneLights_1.gObjectLights.data[_5942].position.w)
                        {
                            break;
                        }
                        vec3 _8178 = _8170 / vec3(_8172);
                        float _8179 = _8172 / SceneLights_1.gObjectLights.data[_5942].position.w;
                        float _8184 = clamp(1.0 - (((_8179 * _8179) * _8179) * _8179), 0.0, 1.0);
                        float _8196 = (_8184 * _8184) / max((SceneLights_1.gObjectLights.data[_5942].attenuation.x + (SceneLights_1.gObjectLights.data[_5942].attenuation.y * _8172)) + ((SceneLights_1.gObjectLights.data[_5942].attenuation.z * _8172) * _8172), 9.9999999747524270787835121154785e-07);
                        if (_8165 == 2)
                        {
                            float _8238 = dot(-_8178, SceneLights_1.gObjectLights.data[_5942].direction.xyz);
                            if (_8238 <= SceneLights_1.gObjectLights.data[_5942].spot.y)
                            {
                                break;
                            }
                            if (_8238 < SceneLights_1.gObjectLights.data[_5942].spot.x)
                            {
                                _8159 = _8196 * pow(max((_8238 - SceneLights_1.gObjectLights.data[_5942].spot.y) / max(SceneLights_1.gObjectLights.data[_5942].spot.x - SceneLights_1.gObjectLights.data[_5942].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_5942].direction.w);
                            }
                            else
                            {
                                _8159 = _8196;
                            }
                            _8158 = 0.0;
                        }
                        else
                        {
                            if (_8165 == 4)
                            {
                                vec3 _8203 = -_8170;
                                float _8206 = dot(_8203, SceneLights_1.gObjectLights.data[_5942].direction.xyz);
                                if (_8206 <= SceneLights_1.gObjectLights.data[_5942].attenuation.w)
                                {
                                    break;
                                }
                                float _8218 = sqrt(SceneLights_1.gObjectLights.data[_5942].attenuation.w * 0.5);
                                if (_8218 > 0.0)
                                {
                                    _8158 = smoothstep(SceneLights_1.gObjectLights.data[_5942].attenuation.w, SceneLights_1.gObjectLights.data[_5942].attenuation.w + _8218, _8206);
                                }
                                else
                                {
                                    _8158 = 1.0;
                                }
                                float _8226 = dot(_8203, cross(SceneLights_1.gObjectLights.data[_5942].direction.xyz, SceneLights_1.gObjectLights.data[_5942].up.xyz) * SceneLights_1.gObjectLights.data[_5942].up.w) / _8206;
                                float _8228 = dot(_8203, SceneLights_1.gObjectLights.data[_5942].up.xyz) / _8206;
                                float _8309 = SceneLights_1.gObjectLights.data[_5942].beam.y + (SceneLights_1.gObjectLights.data[_5942].beam.w * clamp(_8226 / SceneLights_1.gObjectLights.data[_5942].shape.z, 0.0, 1.0));
                                float _8326 = SceneLights_1.gObjectLights.data[_5942].spot.y / max(abs(_8228 - SceneLights_1.gObjectLights.data[_5942].spot.x), SceneLights_1.gObjectLights.data[_5942].spot.y);
                                float _8230 = _8158;
                                _8158 = max(0.0, SceneLights_1.gObjectLights.data[_5942].direction.w);
                                _8159 = _8196 * (((((1.0 - smoothstep(SceneLights_1.gObjectLights.data[_5942].shape.x, SceneLights_1.gObjectLights.data[_5942].beam.x, abs(_8226))) * (1.0 - smoothstep(_8309 - SceneLights_1.gObjectLights.data[_5942].spot.w, _8309 + SceneLights_1.gObjectLights.data[_5942].spot.w, _8228))) * (1.0 - smoothstep(SceneLights_1.gObjectLights.data[_5942].shape.y, SceneLights_1.gObjectLights.data[_5942].beam.z, -_8228))) * mix(SceneLights_1.gObjectLights.data[_5942].shape.w, 1.0, _8326 * _8326)) * _8230);
                            }
                            else
                            {
                                _8158 = 0.0;
                                _8159 = _8196;
                            }
                        }
                        _8160 = _8178;
                    }
                    float _8264 = _8159 * _5943;
                    float _8266 = dot(_2865, _8160);
                    float _8271 = (_8266 + _8158) / (1.0 + _8158);
                    if (_8271 <= 0.0)
                    {
                        break;
                    }
                    _5939 += ((SceneLights_1.gObjectLights.data[_5942].color.xyz * _8271) * _8264);
                    if (_8266 <= 0.0)
                    {
                        break;
                    }
                    _5940 += ((SceneLights_1.gObjectLights.data[_5942].color.xyz * pow(max(dot(_2865, normalize(_8160 + _5987)), 0.0), _5991)) * _8264);
                    break;
                } while(false);
                _5942++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _5943 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _5943 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _5938 = max(_6330 - (_6285 * ((1.0 - _5941) * SceneLights_1.gLateParams.y)), vec3(0.0));
            }
            else
            {
                _5938 = _6330;
            }
            _5938 = (_5938 + (max(_6240 - _6285, vec3(0.0)) * min(_5939, vec3(1.0)))) + min(_5940 * _5943, vec3(1.0));
        }
        else
        {
            _5938 = _6240;
        }
        vec3 _8338 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _8340 = _8338 * vec3(0.077399380505084991455078125);
        vec3 _8345 = pow((_8338 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _8333;
        if (_8338.x <= 0.040449999272823333740234375)
        {
            _8333 = _8340.x;
        }
        else
        {
            _8333 = _8345.x;
        }
        float _8334;
        if (_8338.y <= 0.040449999272823333740234375)
        {
            _8334 = _8340.y;
        }
        else
        {
            _8334 = _8345.y;
        }
        float _8335;
        if (_8338.z <= 0.040449999272823333740234375)
        {
            _8335 = _8340.z;
        }
        else
        {
            _8335 = _8345.z;
        }
        _5937 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_8333, _8334, _8335), _5938, vec3(_6086)), _8462.w);
        break;
    } while(false);
    rhi_FragColor = _5937;
}

