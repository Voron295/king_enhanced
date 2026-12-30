#version 330
// Сгенерировано tools/shaders/build_shaders.py из SceneForwardHdr.slang (PSForwardHdrVariant SCENE_SURFACE=2), не править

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

struct _Array_std140_vector_float_4_3
{
    vec4 data[3];
};

struct SsrSource_std140
{
    _Array_std140_vector_float_4_3 worldToView;
    vec4 projection;
    vec4 viewport;
    vec4 target;
    vec4 params;
    vec4 fade;
};

struct _Array_std140_vector_float_4_32
{
    vec4 data[32];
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

layout(std140) uniform SceneWater
{
    vec4 gWaterProbe;
    vec4 gWaterBoxMin;
    vec4 gWaterBoxMax;
    vec4 gWaterFarProbe;
    vec4 gWaterParams;
    vec4 gWaterDebug;
    SsrSource_std140 gWaterSsr;
    ivec4 gWaterLightCount;
    _Array_std140_vector_float_4_32 gWaterLights;
    _Array_std140_vector_float_4_32 gWaterLightColors;
} SceneWater_1;

layout(std140) uniform SceneView
{
    _MatrixStorage_float4x4_ColMajorstd140 gView;
    _MatrixStorage_float4x4_ColMajorstd140 gProj;
} SceneView_1;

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
uniform sampler2D tex11;
uniform samplerCube tex10;
uniform samplerCube tex14;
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
    bool _17796 = false;
    bool _14411 = false;
    bool _14204 = false;
    bool _13499 = false;
    bool _11682 = false;
    bool _11475 = false;
    bool _10770 = false;
    bool _8953 = false;
    bool _8746 = false;
    bool _8041 = false;
    vec3 _5448 = dFdx(vView.xyz);
    vec3 _5451 = dFdy(vView.xyz);
    vec3 _5423 = normalize(cross(_5448, _5451));
    vec3 _5417;
    if (dot(_5423, vView.xyz) > 0.0)
    {
        _5417 = -_5423;
    }
    else
    {
        _5417 = _5423;
    }
    float _5430 = length(vNormal.xyz);
    if (_5430 > 9.9999999747524270787835121154785e-07)
    {
        _5417 = vNormal.xyz / vec3(_5430);
    }
    else
    {
        _5417 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_5417, _5417) < (-0.89999997615814208984375))
    {
        _5417 = -_5417;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _5453;
    do
    {
        int _5454;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _5454 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _5454 = -1;
        }
        bool _5455;
        if (_5454 >= 0)
        {
            _5455 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _5455 = false;
        }
        if (_5455)
        {
            float _5489 = (SceneMaterial_1.gMatParams.z * float(_5454)) * 0.0039215688593685626983642578125;
            float _5456;
            if (_5489 > 0.9900000095367431640625)
            {
                _5456 = 1.0;
            }
            else
            {
                _5456 = _5489;
            }
            _5453 = _5456;
            break;
        }
        _5453 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _5453);
    bool _5518 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    vec3 _5725 = dFdx(vView.xyz);
    vec3 _5728 = dFdy(vView.xyz);
    vec3 _5523 = cross(_5725, _5728);
    bool _5524 = STAGES > 0;
    vec4 _5501;
    if (_5524)
    {
        if (S0_TEX != 0)
        {
            vec2 _5729;
            if (S0_UV == 1)
            {
                _5729 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _5729 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _5729 = vUv3;
                    }
                    else
                    {
                        _5729 = vUv0;
                    }
                }
            }
            _5501 = texture(tex0, _5729);
        }
        else
        {
            _5501 = vec4(1.0);
        }
    }
    else
    {
        _5501 = vec4(1.0);
    }
    bool _5536 = STAGES > 1;
    vec4 _5502;
    vec2 _5503;
    if (_5536)
    {
        if (S1_TEX != 0)
        {
            vec2 _5749;
            if (S1_UV == 1)
            {
                _5749 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _5749 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _5749 = vUv3;
                    }
                    else
                    {
                        _5749 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _5769;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _5788 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _5791 = cos(_5788) * SceneMaterial_1.gStageBump.data[0].x;
                        float _5793 = sin(_5788) * SceneMaterial_1.gStageBump.data[0].x;
                        _5769 = vec4(_5791, _5793, -_5793, _5791);
                    }
                    else
                    {
                        _5769 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _5805 = ((_5501.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5807 = _5805.x;
                    float _5810 = _5805.y;
                    _5503 = _5749 + vec2((_5769.x * _5807) + (_5769.z * _5810), (_5769.y * _5807) + (_5769.w * _5810));
                }
                else
                {
                    _5503 = _5749;
                }
            }
            else
            {
                _5503 = _5749;
            }
            _5502 = texture(tex1, _5503);
        }
        else
        {
            _5502 = vec4(1.0);
        }
    }
    else
    {
        _5502 = vec4(1.0);
    }
    bool _5561 = STAGES > 2;
    vec4 _5504;
    if (_5561)
    {
        if (S2_TEX != 0)
        {
            vec2 _5819;
            if (S2_UV == 1)
            {
                _5819 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _5819 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _5819 = vUv3;
                    }
                    else
                    {
                        _5819 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _5839;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _5858 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _5861 = cos(_5858) * SceneMaterial_1.gStageBump.data[1].x;
                        float _5863 = sin(_5858) * SceneMaterial_1.gStageBump.data[1].x;
                        _5839 = vec4(_5861, _5863, -_5863, _5861);
                    }
                    else
                    {
                        _5839 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _5875 = ((_5502.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5877 = _5875.x;
                    float _5880 = _5875.y;
                    _5503 = _5819 + vec2((_5839.x * _5877) + (_5839.z * _5880), (_5839.y * _5877) + (_5839.w * _5880));
                }
                else
                {
                    _5503 = _5819;
                }
            }
            else
            {
                _5503 = _5819;
            }
            _5504 = texture(tex2, _5503);
        }
        else
        {
            _5504 = vec4(1.0);
        }
    }
    else
    {
        _5504 = vec4(1.0);
    }
    bool _5586 = STAGES > 3;
    vec4 _5505;
    if (_5586)
    {
        if (S3_TEX != 0)
        {
            vec2 _5889;
            if (S3_UV == 1)
            {
                _5889 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _5889 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _5889 = vUv3;
                    }
                    else
                    {
                        _5889 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _5909;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _5928 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _5931 = cos(_5928) * SceneMaterial_1.gStageBump.data[2].x;
                        float _5933 = sin(_5928) * SceneMaterial_1.gStageBump.data[2].x;
                        _5909 = vec4(_5931, _5933, -_5933, _5931);
                    }
                    else
                    {
                        _5909 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _5945 = ((_5504.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5947 = _5945.x;
                    float _5950 = _5945.y;
                    _5503 = _5889 + vec2((_5909.x * _5947) + (_5909.z * _5950), (_5909.y * _5947) + (_5909.w * _5950));
                }
                else
                {
                    _5503 = _5889;
                }
            }
            else
            {
                _5503 = _5889;
            }
            _5505 = texture(tex3, _5503);
        }
        else
        {
            _5505 = vec4(1.0);
        }
    }
    else
    {
        _5505 = vec4(1.0);
    }
    if (_5524)
    {
        if (S0_TEX == 2)
        {
            if (_5501.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5536)
    {
        if (S1_TEX == 2)
        {
            if (_5502.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5561)
    {
        if (S2_TEX == 2)
        {
            if (_5504.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5586)
    {
        if (S3_TEX == 2)
        {
            if (_5505.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _5506;
    if (_5518)
    {
        _5506 = S0_COLOR_OP != 22;
    }
    else
    {
        _5506 = false;
    }
    vec4 _5959;
    if (_5506)
    {
        vec3 _6008 = clamp(_5501.xyz, vec3(0.0), vec3(1.0));
        vec3 _5976 = _6008 * 12.9200000762939453125;
        vec3 _5980 = (pow(_6008, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _5970;
        if (_6008.x <= 0.003130800090730190277099609375)
        {
            _5970 = _5976.x;
        }
        else
        {
            _5970 = _5980.x;
        }
        float _5971;
        if (_6008.y <= 0.003130800090730190277099609375)
        {
            _5971 = _5976.y;
        }
        else
        {
            _5971 = _5980.y;
        }
        float _5972;
        if (_6008.z <= 0.003130800090730190277099609375)
        {
            _5972 = _5976.z;
        }
        else
        {
            _5972 = _5980.z;
        }
        _5959 = vec4(vec3(_5970, _5971, _5972), _5501.w);
    }
    else
    {
        _5959 = _5501;
    }
    bool _6009;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6009 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _6009 = false;
    }
    vec4 _6010;
    if (_6009)
    {
        _6010 = vec4(0.0, 0.0, 0.0, _5959.w);
    }
    else
    {
        _6010 = _5959;
    }
    if (_5518)
    {
        _5506 = S1_COLOR_OP != 22;
    }
    else
    {
        _5506 = false;
    }
    vec4 _6037;
    if (_5506)
    {
        vec3 _6086 = clamp(_5502.xyz, vec3(0.0), vec3(1.0));
        vec3 _6054 = _6086 * 12.9200000762939453125;
        vec3 _6058 = (pow(_6086, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6048;
        if (_6086.x <= 0.003130800090730190277099609375)
        {
            _6048 = _6054.x;
        }
        else
        {
            _6048 = _6058.x;
        }
        float _6049;
        if (_6086.y <= 0.003130800090730190277099609375)
        {
            _6049 = _6054.y;
        }
        else
        {
            _6049 = _6058.y;
        }
        float _6050;
        if (_6086.z <= 0.003130800090730190277099609375)
        {
            _6050 = _6054.z;
        }
        else
        {
            _6050 = _6058.z;
        }
        _6037 = vec4(vec3(_6048, _6049, _6050), _5502.w);
    }
    else
    {
        _6037 = _5502;
    }
    bool _6087;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6087 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _6087 = false;
    }
    vec4 _6088;
    if (_6087)
    {
        _6088 = vec4(0.0, 0.0, 0.0, _6037.w);
    }
    else
    {
        _6088 = _6037;
    }
    vec4 _5507 = _6088;
    if (_5518)
    {
        _5506 = S2_COLOR_OP != 22;
    }
    else
    {
        _5506 = false;
    }
    vec4 _6115;
    if (_5506)
    {
        vec3 _6164 = clamp(_5504.xyz, vec3(0.0), vec3(1.0));
        vec3 _6132 = _6164 * 12.9200000762939453125;
        vec3 _6136 = (pow(_6164, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6126;
        if (_6164.x <= 0.003130800090730190277099609375)
        {
            _6126 = _6132.x;
        }
        else
        {
            _6126 = _6136.x;
        }
        float _6127;
        if (_6164.y <= 0.003130800090730190277099609375)
        {
            _6127 = _6132.y;
        }
        else
        {
            _6127 = _6136.y;
        }
        float _6128;
        if (_6164.z <= 0.003130800090730190277099609375)
        {
            _6128 = _6132.z;
        }
        else
        {
            _6128 = _6136.z;
        }
        _6115 = vec4(vec3(_6126, _6127, _6128), _5504.w);
    }
    else
    {
        _6115 = _5504;
    }
    bool _6165;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6165 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _6165 = false;
    }
    vec4 _6166;
    if (_6165)
    {
        _6166 = vec4(0.0, 0.0, 0.0, _6115.w);
    }
    else
    {
        _6166 = _6115;
    }
    vec4 _5508 = _6166;
    vec4 _6193;
    if (_5518)
    {
        vec3 _6242 = clamp(_5505.xyz, vec3(0.0), vec3(1.0));
        vec3 _6210 = _6242 * 12.9200000762939453125;
        vec3 _6214 = (pow(_6242, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6204;
        if (_6242.x <= 0.003130800090730190277099609375)
        {
            _6204 = _6210.x;
        }
        else
        {
            _6204 = _6214.x;
        }
        float _6205;
        if (_6242.y <= 0.003130800090730190277099609375)
        {
            _6205 = _6210.y;
        }
        else
        {
            _6205 = _6214.y;
        }
        float _6206;
        if (_6242.z <= 0.003130800090730190277099609375)
        {
            _6206 = _6210.z;
        }
        else
        {
            _6206 = _6214.z;
        }
        _6193 = vec4(vec3(_6204, _6205, _6206), _5505.w);
    }
    else
    {
        _6193 = _5505;
    }
    bool _6243;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6243 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _6243 = false;
    }
    vec4 _6244;
    if (_6243)
    {
        _6244 = vec4(0.0, 0.0, 0.0, _6193.w);
    }
    else
    {
        _6244 = _6193;
    }
    vec4 _5509 = _6244;
    vec3 _5510 = vec3(0.0);
    do
    {
        if (SceneWater_1.gWaterProbe.w < 0.0)
        {
            break;
        }
        int _6287 = (SceneObject_1.gObjectFlags.x >> 16) & 3;
        vec2 _6272;
        if (S0_COLOR_OP == 22)
        {
            if (S0_TEX != 0)
            {
                vec4 _6355;
                if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                {
                    float _6374 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                    float _6377 = cos(_6374) * SceneMaterial_1.gStageBump.data[0].x;
                    float _6379 = sin(_6374) * SceneMaterial_1.gStageBump.data[0].x;
                    _6355 = vec4(_6377, _6379, -_6379, _6377);
                }
                else
                {
                    _6355 = SceneMaterial_1.gStageBump.data[0];
                }
                vec2 _6391 = ((_5501.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6393 = _6391.x;
                float _6396 = _6391.y;
                _6272 = vec2((_6355.x * _6393) + (_6355.z * _6396), (_6355.y * _6393) + (_6355.w * _6396));
            }
            else
            {
                _6272 = vec2(0.0);
            }
        }
        else
        {
            _6272 = vec2(0.0);
        }
        vec2 _6273;
        if (S1_COLOR_OP == 22)
        {
            if (S1_TEX != 0)
            {
                vec4 _6405;
                if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                {
                    float _6424 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                    float _6427 = cos(_6424) * SceneMaterial_1.gStageBump.data[1].x;
                    float _6429 = sin(_6424) * SceneMaterial_1.gStageBump.data[1].x;
                    _6405 = vec4(_6427, _6429, -_6429, _6427);
                }
                else
                {
                    _6405 = SceneMaterial_1.gStageBump.data[1];
                }
                vec2 _6441 = ((_5502.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6443 = _6441.x;
                float _6446 = _6441.y;
                _6273 = vec2((_6405.x * _6443) + (_6405.z * _6446), (_6405.y * _6443) + (_6405.w * _6446));
            }
            else
            {
                _6273 = vec2(0.0);
            }
        }
        else
        {
            _6273 = vec2(0.0);
        }
        vec2 _6274;
        if (S2_COLOR_OP == 22)
        {
            if (S2_TEX != 0)
            {
                vec4 _6455;
                if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                {
                    float _6474 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                    float _6477 = cos(_6474) * SceneMaterial_1.gStageBump.data[2].x;
                    float _6479 = sin(_6474) * SceneMaterial_1.gStageBump.data[2].x;
                    _6455 = vec4(_6477, _6479, -_6479, _6477);
                }
                else
                {
                    _6455 = SceneMaterial_1.gStageBump.data[2];
                }
                vec2 _6491 = ((_5504.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6493 = _6491.x;
                float _6496 = _6491.y;
                _6274 = vec2((_6455.x * _6493) + (_6455.z * _6496), (_6455.y * _6493) + (_6455.w * _6496));
            }
            else
            {
                _6274 = vec2(0.0);
            }
        }
        else
        {
            _6274 = vec2(0.0);
        }
        if (STAGES > 1)
        {
            if (S1_TEX != 0)
            {
                if (_6287 == 1)
                {
                    vec3 _6505;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _6505 = vNormal.xyz;
                    }
                    else
                    {
                        _6505 = _5523;
                    }
                    if (dot(_6505, vView.xyz) > 0.0)
                    {
                        _6505 = -_6505;
                    }
                    vec3 _6709 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6746 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6750 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6754 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6755 = cross(_6750, _6754);
                    vec3 _6764 = vec3(dot(_6709, _6755), dot(_6709, cross(_6754, _6746)), dot(_6709, cross(_6746, _6750))) / vec3(dot(_6746, _6755));
                    vec3 _6530 = -vView.xyz;
                    vec3 _6855 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6859 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6863 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6864 = cross(_6859, _6863);
                    vec3 _6532 = normalize(vec3(dot(_6530, _6864), dot(_6530, cross(_6863, _6855)), dot(_6530, cross(_6855, _6859))) / vec3(dot(_6855, _6864)));
                    vec3 _6964 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6968 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6972 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6973 = cross(_6968, _6972);
                    vec3 _6535 = normalize(vec3(dot(_6505, _6973), dot(_6505, cross(_6972, _6964)), dot(_6505, cross(_6964, _6968))) / vec3(dot(_6964, _6973)));
                    vec3 _6540 = normalize(vec3(_6535.xy * 0.00999999977648258209228515625, _6535.z));
                    vec3 _6506;
                    if (abs(_6540.z) < 0.89999997615814208984375)
                    {
                        _6506 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _6506 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _6549 = normalize(cross(_6506, _6540));
                    vec2 _6553 = _6272 * SceneWater_1.gWaterParams.x;
                    vec3 _6561 = normalize((_6540 + (_6549 * _6553.x)) + (cross(_6540, _6549) * _6553.y));
                    vec3 _6563 = reflect(-_6532, _6561);
                    float _6564 = dot(_6563, _6540);
                    vec3 _6507;
                    if (_6564 < 0.0)
                    {
                        _6507 = normalize(_6563 - (_6540 * (2.0 * _6564)));
                    }
                    else
                    {
                        _6507 = _6563;
                    }
                    float _7072 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _7094 = vec4(_6764, 1.0);
                    vec3 _7102 = vec3(dot(_7094, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_7094, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_7094, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _7141 = _7102 + (vec3(dot(_6540, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_6540, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_6540, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_7102.z))));
                    vec3 _6588 = normalize(vec3(dot(_6507, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_6507, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_6507, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _7179 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _20325;
                    float _20326;
                    float _20327;
                    float _20328;
                    float _20329;
                    do
                    {
                        vec2 _20361 = vec2(0.0);
                        float _20362 = 0.0;
                        float _20363 = 0.0;
                        float _20364 = 0.0;
                        float _20365 = 0.0;
                        bool _7201;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _7201 = true;
                        }
                        else
                        {
                            _7201 = _7072 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_7201)
                        {
                            _7201 = true;
                        }
                        else
                        {
                            _7201 = _7141.z <= 0.0500000007450580596923828125;
                        }
                        if (_7201)
                        {
                            _20325 = _20361;
                            _20326 = _20362;
                            _20327 = _20363;
                            _20328 = _20364;
                            _20329 = _20365;
                            break;
                        }
                        float _7256 = _6588.z;
                        float _7202;
                        if (_7256 < 0.0)
                        {
                            _7202 = min(SceneWater_1.gWaterSsr.params.z, (_7141.z - 0.0500000007450580596923828125) / (-_7256));
                        }
                        else
                        {
                            _7202 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_7202 <= 0.0)
                        {
                            _20325 = _20361;
                            _20326 = _20362;
                            _20327 = _20363;
                            _20328 = _20364;
                            _20329 = _20365;
                            break;
                        }
                        vec3 _7273 = _7141 + (_6588 * _7202);
                        float _7562 = _7141.z;
                        vec3 _7583 = vec3((((vec2(((_7141.x * SceneWater_1.gWaterSsr.projection.x) / _7562) + SceneWater_1.gWaterSsr.projection.z, -(((_7141.y * SceneWater_1.gWaterSsr.projection.y) / _7562) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _7562);
                        float _7590 = _7273.z;
                        vec3 _7611 = vec3((((vec2(((_7273.x * SceneWater_1.gWaterSsr.projection.x) / _7590) + SceneWater_1.gWaterSsr.projection.z, -(((_7273.y * SceneWater_1.gWaterSsr.projection.y) / _7590) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _7590);
                        vec2 _7283 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _7285 = _7583.xy;
                        vec2 _7286 = _7611.xy - _7285;
                        float _7287 = length(_7286);
                        float _7615 = _7286.x;
                        float _7612;
                        if (_7615 > 0.0)
                        {
                            _7612 = min(1.0, (_7283.x - _7583.x) / _7615);
                        }
                        else
                        {
                            if (_7615 < 0.0)
                            {
                                _7612 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _7583.x) / _7615);
                            }
                            else
                            {
                                _7612 = 1.0;
                            }
                        }
                        float _7634 = _7286.y;
                        if (_7634 > 0.0)
                        {
                            _7612 = min(_7612, (_7283.y - _7583.y) / _7634);
                        }
                        else
                        {
                            if (_7634 < 0.0)
                            {
                                _7612 = min(_7612, (SceneWater_1.gWaterSsr.viewport.y - _7583.y) / _7634);
                            }
                        }
                        float _7655 = max(_7612, 0.0);
                        if ((_7287 * _7655) < 1.5)
                        {
                            _20325 = _20361;
                            _20326 = _20362;
                            _20327 = _20363;
                            _20328 = _20364;
                            _20329 = _20365;
                            break;
                        }
                        int _7296 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _7205 = -1.0;
                        _7201 = true;
                        bool _7203 = false;
                        float _7206 = _7141.z;
                        float _7207 = 0.0;
                        bool _7204 = true;
                        float _7208 = 0.0;
                        int _7209 = 0;
                        int _7210 = 0;
                        float _7298 = _7583.z;
                        float _7303 = float(_7296);
                        float _7307 = _7611.z - _7298;
                        float _7211;
                        float _7212;
                        bool _7213;
                        bool _7214;
                        bool _7215;
                        bool _7216;
                        bool _7217;
                        bool _7218;
                        bool _7219;
                        bool _7223;
                        float _7224;
                        float _7225;
                        for (;;)
                        {
                            if (!(_7209 < 128))
                            {
                                _7211 = -1.0;
                                break;
                            }
                            if (_7210 >= _7296)
                            {
                                _7211 = -1.0;
                                break;
                            }
                            float _7326 = (((float(_7210) + 1.0) - _7179) / _7303) * _7655;
                            float _7328 = 1.0 / mix(_7298, _7611.z, _7326);
                            float _7331 = (_7205 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_7201)
                            {
                                _7213 = !_7203;
                            }
                            else
                            {
                                _7213 = false;
                            }
                            if (_7213)
                            {
                                _7214 = _7205 > 0.0;
                            }
                            else
                            {
                                _7214 = false;
                            }
                            if (_7214)
                            {
                                _7215 = _7206 < _7331;
                            }
                            else
                            {
                                _7215 = false;
                            }
                            if (_7215)
                            {
                                _7216 = _7331 < _7328;
                            }
                            else
                            {
                                _7216 = false;
                            }
                            if (_7216)
                            {
                                float _7361 = ((1.0 / _7331) - _7298) / _7307;
                                if (_7361 > _7207)
                                {
                                    _7217 = _7361 < _7326;
                                }
                                else
                                {
                                    _7217 = false;
                                }
                                if (_7217)
                                {
                                    _7211 = _7361;
                                    _7212 = _7331;
                                }
                                else
                                {
                                    _7211 = _7326;
                                    _7212 = _7328;
                                }
                            }
                            else
                            {
                                _7217 = _7216;
                                _7211 = _7326;
                                _7212 = _7328;
                            }
                            if (!_7217)
                            {
                                _7210++;
                            }
                            if ((_7211 * _7287) >= 1.5)
                            {
                                float _7383 = _7211;
                                vec2 _7385 = mix(_7285, _7611.xy, vec2(_7383));
                                vec4 _7665 = texelFetch(tex11, ivec2(int(_7385.x), int(_7385.y)), 0);
                                float _7667 = _7665.w;
                                float _7388 = _7212 - _7667;
                                if (_7388 > 0.0)
                                {
                                    _7218 = _7201;
                                }
                                else
                                {
                                    _7218 = false;
                                }
                                if (_7218)
                                {
                                    _7219 = _7388 < (SceneWater_1.gWaterSsr.params.y + abs(_7212 - _7206));
                                }
                                else
                                {
                                    _7219 = false;
                                }
                                if (_7219)
                                {
                                    float _7220 = _7207;
                                    float _7221 = _7211;
                                    int _7222 = 0;
                                    for (;;)
                                    {
                                        if (!(_7222 < 5))
                                        {
                                            break;
                                        }
                                        float _7419 = (_7220 + _7221) * 0.5;
                                        vec2 _7423 = mix(_7285, _7611.xy, vec2(_7419));
                                        if ((1.0 / mix(_7298, _7611.z, _7419)) > texelFetch(tex11, ivec2(int(_7423.x), int(_7423.y)), 0).w)
                                        {
                                            _7224 = _7220;
                                            _7225 = _7419;
                                        }
                                        else
                                        {
                                            _7224 = _7419;
                                            _7225 = _7221;
                                        }
                                        _7220 = _7224;
                                        _7221 = _7225;
                                        _7222++;
                                        continue;
                                    }
                                    float _7441 = 1.0 / mix(_7298, _7611.z, _7220);
                                    float _7444 = 1.0 / mix(_7298, _7611.z, _7221);
                                    vec2 _7449 = mix(_7285, _7611.xy, vec2(_7221));
                                    if ((_7444 - texelFetch(tex11, ivec2(int(_7449.x), int(_7449.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_7444 - _7441)))
                                    {
                                        vec2 _7695 = mix(_7285, _7611.xy, vec2(_7220)) - vec2(0.5);
                                        vec2 _7696 = floor(_7695);
                                        vec2 _7697 = _7695 - _7696;
                                        vec2 _7699 = _7696 + vec2(0.5);
                                        vec2 _7701 = _7696 + vec2(1.5, 0.5);
                                        float _7703 = _7697.x;
                                        vec2 _7705 = _7696 + vec2(0.5, 1.5);
                                        vec2 _7707 = _7696 + vec2(1.5);
                                        float _7459 = _7441 - mix(mix(texelFetch(tex11, ivec2(int(_7699.x), int(_7699.y)), 0).w, texelFetch(tex11, ivec2(int(_7701.x), int(_7701.y)), 0).w, _7703), mix(texelFetch(tex11, ivec2(int(_7705.x), int(_7705.y)), 0).w, texelFetch(tex11, ivec2(int(_7707.x), int(_7707.y)), 0).w, _7703), _7697.y);
                                        vec2 _7763 = mix(_7285, _7611.xy, vec2(_7221)) - vec2(0.5);
                                        vec2 _7764 = floor(_7763);
                                        vec2 _7765 = _7763 - _7764;
                                        vec2 _7767 = _7764 + vec2(0.5);
                                        vec2 _7769 = _7764 + vec2(1.5, 0.5);
                                        float _7771 = _7765.x;
                                        vec2 _7773 = _7764 + vec2(0.5, 1.5);
                                        vec2 _7775 = _7764 + vec2(1.5);
                                        float _7464 = _7444 - mix(mix(texelFetch(tex11, ivec2(int(_7767.x), int(_7767.y)), 0).w, texelFetch(tex11, ivec2(int(_7769.x), int(_7769.y)), 0).w, _7771), mix(texelFetch(tex11, ivec2(int(_7773.x), int(_7773.y)), 0).w, texelFetch(tex11, ivec2(int(_7775.x), int(_7775.y)), 0).w, _7771), _7765.y);
                                        if (_7464 > _7459)
                                        {
                                            _7205 = max(_7220 + ((_7221 - _7220) * clamp((-_7459) / (_7464 - _7459), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _7205 = _7221;
                                        }
                                        _7211 = _7205;
                                        break;
                                    }
                                }
                                bool _7484 = _7388 <= 0.0;
                                if (_7204)
                                {
                                    _7223 = _7484;
                                }
                                else
                                {
                                    _7223 = false;
                                }
                                _7204 = _7223;
                                _7205 = _7667;
                                _7201 = _7484;
                            }
                            if (_7204)
                            {
                                _7208 = _7211;
                            }
                            _7203 = _7217;
                            _7206 = _7212;
                            _7207 = _7211;
                            _7209++;
                            continue;
                        }
                        if (_7211 < 0.0)
                        {
                            float _7834 = _7141.z;
                            float _7835 = _7273.z - _7834;
                            float _7828;
                            if (abs(_7835) > 9.9999997473787516355514526367188e-05)
                            {
                                _7828 = clamp(((1.0 / mix(_7298, _7611.z, _7208)) - _7834) / _7835, 0.0, 1.0);
                            }
                            else
                            {
                                _7828 = _7208;
                            }
                            float _7845 = _7828 * _7202;
                            _20365 = _7845;
                            _20325 = _20361;
                            _20326 = _20362;
                            _20327 = _20363;
                            _20328 = _20364;
                            _20329 = _7845;
                            break;
                        }
                        vec2 _20390 = mix(_7285, _7611.xy, vec2(_7211));
                        float _20391 = 1.0 / mix(_7298, _7611.z, _7211);
                        float _7852 = _7141.z;
                        float _7853 = _7273.z - _7852;
                        float _7846;
                        if (abs(_7853) > 9.9999997473787516355514526367188e-05)
                        {
                            _7846 = clamp(((1.0 / mix(_7298, _7611.z, _7211)) - _7852) / _7853, 0.0, 1.0);
                        }
                        else
                        {
                            _7846 = _7211;
                        }
                        float _7863 = _7846 * _7202;
                        float _20392 = _7863;
                        float _20394 = _7863;
                        vec2 _7530 = min(_20390 - SceneWater_1.gWaterSsr.viewport.xy, _7283 - _20390) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _7212 = clamp(min(_7530.x, _7530.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _7212 = 1.0;
                        }
                        _20325 = _20390;
                        _20326 = _20391;
                        _20327 = _20392;
                        _20328 = ((_7212 * clamp((_7256 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_20392 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _7072));
                        _20329 = _20394;
                        break;
                    } while(false);
                    vec3 _20291;
                    bool _20292;
                    do
                    {
                        vec3 _20304 = _6507;
                        bool _20305 = false;
                        if (_20327 > 0.0)
                        {
                            vec3 _7877 = (_6764 + (_6507 * _20327)) - SceneWater_1.gWaterProbe.xyz;
                            float _7878 = length(_7877);
                            if (_7878 > 0.5)
                            {
                                vec3 _7882 = _7877 / vec3(_7878);
                                _20304 = _7882;
                                _20291 = _7882;
                                _20292 = _20305;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _7910;
                            do
                            {
                                vec3 _7911 = _6764;
                                int _7920 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_7920 == 1)
                                {
                                    vec3 _7930 = _7911;
                                    vec2 _7936 = abs(_7930.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _7941 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_7936.x, _7936.y));
                                    if (_7941 <= 0.0)
                                    {
                                        _7910 = _6507;
                                        break;
                                    }
                                    vec3 _7946 = _7911;
                                    _7946.z = clamp(_7946.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _7911 = _7946;
                                    float _7912;
                                    if (abs(_6507.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7912 = _6507.x;
                                    }
                                    else
                                    {
                                        _7912 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7913;
                                    if (abs(_6507.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7913 = _6507.y;
                                    }
                                    else
                                    {
                                        _7913 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7914;
                                    if (abs(_6507.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7914 = _6507.z;
                                    }
                                    else
                                    {
                                        _7914 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7971 = _7912;
                                    vec3 _7974 = vec3(_7971, _7913, _7914);
                                    vec3 _7981 = max((SceneWater_1.gWaterBoxMax.xyz - _7911) / _7974, (SceneWater_1.gWaterBoxMin.xyz - _7911) / _7974);
                                    float _7986 = min(_7981.x, min(_7981.y, _7981.z));
                                    if (_7986 <= 0.0)
                                    {
                                        _7910 = _6507;
                                        break;
                                    }
                                    vec3 _7994 = normalize((_7911 + (_6507 * _7986)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_6507.z > 0.0)
                                    {
                                        _7912 = _7941 * clamp((_7994.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _7912 = _7941;
                                    }
                                    _7910 = normalize(mix(_6507, _7994, vec3(_7912)));
                                    break;
                                }
                                if (_7920 == 2)
                                {
                                    vec3 _8018;
                                    do
                                    {
                                        vec3 _8022 = _7911 - SceneWater_1.gWaterProbe.xyz;
                                        float _8023 = dot(_8022, _6507);
                                        float _8026 = dot(_8022, _8022) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_8026 >= 0.0)
                                        {
                                            _8018 = _6507;
                                            break;
                                        }
                                        _8018 = normalize(_8022 + (_6507 * ((-_8023) + sqrt(max((_8023 * _8023) - _8026, 0.0)))));
                                        break;
                                    } while(false);
                                    _7910 = _8018;
                                    break;
                                }
                                _7910 = _6507;
                                break;
                            } while(false);
                            _20304 = _7910;
                            _20291 = _7910;
                            _20292 = _20305;
                            break;
                        }
                        _8041 = false;
                        vec3 _7867;
                        bool _8042;
                        do
                        {
                            _7867 = _6507;
                            float _8192 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _8056 = _6764 - SceneWater_1.gWaterProbe.xyz;
                            float _8058 = max(length(_8056), 0.5);
                            float _8043;
                            if (length(_8056) > 0.5)
                            {
                                _8043 = length(_8056) - textureLod(tex10, vec3(_8056.xzy), 0.0).w;
                            }
                            else
                            {
                                _8043 = -1.0;
                            }
                            float _8044;
                            if (_20329 > 0.0)
                            {
                                vec3 _8070 = _8056 + (_6507 * _20329);
                                vec3 _8223 = vec3(_8070.xzy);
                                vec3 _8225;
                                do
                                {
                                    vec3 _8229 = abs(_8223);
                                    float _8230 = _8229.x;
                                    float _8231 = _8229.y;
                                    float _8234 = max(_8230, max(_8231, _8229.z));
                                    vec3 _8236 = _8223 / vec3(_8234);
                                    vec3 _8251 = (((min(floor(((_8236 * 0.5) + vec3(0.5)) * _8192), vec3(_8192 - 1.0)) + vec3(0.5)) / vec3(_8192)) * 2.0) - vec3(1.0);
                                    if (_8230 >= _8234)
                                    {
                                        _8225 = vec3(_8236.x, _8251.yz);
                                        break;
                                    }
                                    if (_8231 >= _8234)
                                    {
                                        _8225 = vec3(_8251.x, _8236.y, _8251.z);
                                        break;
                                    }
                                    _8225 = vec3(_8251.xy, _8236.z);
                                    break;
                                } while(false);
                                _8043 = _20329;
                                _8044 = length(_8070) - textureLod(tex10, _8225, 0.0).w;
                            }
                            else
                            {
                                float _8067 = _8043;
                                _8043 = 0.0;
                                _8044 = _8067;
                            }
                            int _8045 = 1;
                            bool _8046;
                            float _8051;
                            vec3 _8289;
                            vec3 _8353;
                            for (;;)
                            {
                                bool _8075_ladder_break = false;
                                do
                                {
                                    if (!(_8045 <= 12))
                                    {
                                        _8075_ladder_break = true;
                                        break;
                                    }
                                    float _8084 = float(_8045) * 0.07916666567325592041015625;
                                    float _8087 = (_8058 * _8084) / (1.0 - _8084);
                                    if (_8087 <= _8043)
                                    {
                                        break;
                                    }
                                    vec3 _8093 = _8056 + (_6507 * _8087);
                                    vec3 _8287 = vec3(_8093.xzy);
                                    do
                                    {
                                        vec3 _8293 = abs(_8287);
                                        float _8294 = _8293.x;
                                        float _8295 = _8293.y;
                                        float _8298 = max(_8294, max(_8295, _8293.z));
                                        vec3 _8300 = _8287 / vec3(_8298);
                                        vec3 _8315 = (((min(floor(((_8300 * 0.5) + vec3(0.5)) * _8192), vec3(_8192 - 1.0)) + vec3(0.5)) / vec3(_8192)) * 2.0) - vec3(1.0);
                                        if (_8294 >= _8298)
                                        {
                                            _8289 = vec3(_8300.x, _8315.yz);
                                            break;
                                        }
                                        if (_8295 >= _8298)
                                        {
                                            _8289 = vec3(_8315.x, _8300.y, _8315.z);
                                            break;
                                        }
                                        _8289 = vec3(_8315.xy, _8300.z);
                                        break;
                                    } while(false);
                                    float _8281 = length(_8093) - textureLod(tex10, _8289, 0.0).w;
                                    if (_8281 >= 0.0)
                                    {
                                        _8046 = _8044 < 0.0;
                                    }
                                    else
                                    {
                                        _8046 = false;
                                    }
                                    if (_8046)
                                    {
                                        float _8047 = _8043;
                                        float _8048 = _8087;
                                        float _8049 = _8281;
                                        int _8050 = 0;
                                        for (;;)
                                        {
                                            if (!(_8050 < 5))
                                            {
                                                break;
                                            }
                                            float _8113 = _8048;
                                            float _8115 = (_8047 + _8113) * 0.5;
                                            vec3 _8117 = _8056 + (_6507 * _8115);
                                            vec3 _8351 = vec3(_8117.xzy);
                                            do
                                            {
                                                vec3 _8357 = abs(_8351);
                                                float _8358 = _8357.x;
                                                float _8359 = _8357.y;
                                                float _8362 = max(_8358, max(_8359, _8357.z));
                                                vec3 _8364 = _8351 / vec3(_8362);
                                                vec3 _8379 = (((min(floor(((_8364 * 0.5) + vec3(0.5)) * _8192), vec3(_8192 - 1.0)) + vec3(0.5)) / vec3(_8192)) * 2.0) - vec3(1.0);
                                                if (_8358 >= _8362)
                                                {
                                                    _8353 = vec3(_8364.x, _8379.yz);
                                                    break;
                                                }
                                                if (_8359 >= _8362)
                                                {
                                                    _8353 = vec3(_8379.x, _8364.y, _8379.z);
                                                    break;
                                                }
                                                _8353 = vec3(_8379.xy, _8364.z);
                                                break;
                                            } while(false);
                                            float _8345 = length(_8117) - textureLod(tex10, _8353, 0.0).w;
                                            if (_8345 >= 0.0)
                                            {
                                                _8048 = _8115;
                                                _8049 = _8345;
                                            }
                                            else
                                            {
                                                _8047 = _8115;
                                            }
                                            _8050++;
                                            continue;
                                        }
                                        vec3 _8131 = _8056 + (_6507 * _8048);
                                        if (_8049 <= ((0.5 + ((length(_8131) * 12.0) / _8192)) + (_8048 - _8047)))
                                        {
                                            vec3 _8146 = _8056 + (_6507 * _8047);
                                            float _8408 = length(_8146) - textureLod(tex10, vec3(_8146.xzy), 0.0).w;
                                            float _8423 = length(_8131) - textureLod(tex10, vec3(_8131.xzy), 0.0).w;
                                            if (_8423 > _8408)
                                            {
                                                _8051 = max(_8047 + ((_8048 - _8047) * clamp((-_8408) / (_8423 - _8408), -1.0, 2.0)), 0.5 * _8048);
                                            }
                                            else
                                            {
                                                _8051 = _8048;
                                            }
                                            _7867 = _8056 + (_6507 * _8051);
                                            _8041 = true;
                                            _8042 = true;
                                            _8075_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _8043 = _8087;
                                    _8044 = _8281;
                                    break;
                                } while(false);
                                if (_8075_ladder_break)
                                {
                                    break;
                                }
                                _8045++;
                                continue;
                            }
                            if (_8041)
                            {
                                break;
                            }
                            _8041 = true;
                            _8042 = false;
                            break;
                        } while(false);
                        if (_8042)
                        {
                            vec3 _7897 = normalize(_7867);
                            _20304 = _7897;
                            _20291 = _7897;
                            _20292 = _20305;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _20305 = true;
                            vec3 _8431;
                            do
                            {
                                vec3 _8435 = _6764 - SceneWater_1.gWaterFarProbe.xyz;
                                float _8436 = dot(_8435, _6507);
                                float _8439 = dot(_8435, _8435) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_8439 >= 0.0)
                                {
                                    _8431 = _6507;
                                    break;
                                }
                                _8431 = normalize(_8435 + (_6507 * ((-_8436) + sqrt(max((_8436 * _8436) - _8439, 0.0)))));
                                break;
                            } while(false);
                            _20304 = _8431;
                        }
                        _20291 = _20304;
                        _20292 = _20305;
                        break;
                    } while(false);
                    vec3 _8459 = vec3(_20291.xzy);
                    float _8474 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _8476;
                    do
                    {
                        if (_20292)
                        {
                            _8476 = textureLod(tex14, _8459, _8474);
                            break;
                        }
                        _8476 = textureLod(tex10, _8459, _8474);
                        break;
                    } while(false);
                    vec3 _6508;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _8496 = vec2(max(_7072, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _20264 = _6507;
                        vec3 _20265 = _6540;
                        vec2 _20268 = _8496 * _8496;
                        vec3 _8503 = _6540 - (_6507 * dot(_6540, _6507));
                        float _8504 = length(_8503);
                        vec3 _8491;
                        if (_8504 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_6507.z) < 0.89999997615814208984375)
                            {
                                _8491 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _8491 = vec3(1.0, 0.0, 0.0);
                            }
                            _8491 = normalize(cross(cross(_6507, _8491), _6507));
                        }
                        else
                        {
                            _8491 = _8503 / vec3(_8504);
                        }
                        vec3 _8525 = cross(_6507, _8491);
                        int _6509 = 0;
                        _6508 = _8476.xyz;
                        vec3 _8535;
                        bool _8536;
                        vec3 _8537;
                        for (;;)
                        {
                            if (!(_6509 < 32))
                            {
                                break;
                            }
                            if (_6509 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _8542 = SceneWater_1.gWaterLights.data[_6509].xyz - _6764;
                                float _8543 = length(_8542);
                                if (_8543 < 0.00999999977648258209228515625)
                                {
                                    _8535 = vec3(0.0);
                                    break;
                                }
                                vec3 _8548 = _8542 / vec3(_8543);
                                float _8550 = dot(_8548, _20264);
                                float _8554 = clamp(dot(_8548, _20265) * 20.0, 0.0, 1.0);
                                if (_8550 < 0.001000000047497451305389404296875)
                                {
                                    _8536 = true;
                                }
                                else
                                {
                                    _8536 = _8554 <= 0.0;
                                }
                                if (_8536)
                                {
                                    _8535 = vec3(0.0);
                                    break;
                                }
                                float _8566 = atan(SceneWater_1.gWaterLights.data[_6509].w / max(_8543, 5.0));
                                float _8567 = _8566 * _8566;
                                vec2 _8570 = _20268 + vec2(_8567);
                                vec2 _8577 = vec2(dot(_8548, _8525), dot(_8548, _8491)) / vec2(_8550);
                                float _8578 = _8577.x;
                                float _8580 = _8570.x;
                                float _8583 = _8577.y;
                                float _8585 = _8570.y;
                                float _8587 = (1.0 + ((_8578 * _8578) / _8580)) + ((_8583 * _8583) / _8585);
                                vec3 _8598 = SceneWater_1.gWaterLightColors.data[_6509].xyz * ((_8567 * _8554) / (((((sqrt(_8580 * _8585) * _8587) * _8587) * _8550) * _8550) * _8550));
                                if (max(_8598.x, max(_8598.y, _8598.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _8535 = vec3(0.0);
                                    break;
                                }
                                vec3 _8607 = SceneWater_1.gWaterLights.data[_6509].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _8608 = length(_8607);
                                if (_8608 > 0.00999999977648258209228515625)
                                {
                                    _8537 = _8598 * clamp(((textureLod(tex10, vec3((_8607 / vec3(_8608)).xzy), 0.0).w - _8608) / max(SceneWater_1.gWaterLightColors.data[_6509].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _8537 = _8598;
                                }
                                _8535 = _8537;
                                break;
                            } while(false);
                            _6509++;
                            _6508 += _8535;
                            continue;
                        }
                    }
                    else
                    {
                        _6508 = _8476.xyz;
                    }
                    vec4 _8655;
                    do
                    {
                        if (_20328 <= 0.0)
                        {
                            _8655 = vec4(0.0);
                            break;
                        }
                        float _8672 = ((_7072 * SceneWater_1.gWaterSsr.fade.y) * _20327) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20326, 0.0500000007450580596923828125)));
                        vec3 _8656;
                        if (false)
                        {
                            float _8688 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _8697 = clamp(log2(max(max(_8672, _8672 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _8657 = 0;
                            _8656 = vec3(0.0);
                            vec3 _8954;
                            float _9109;
                            float _9126;
                            float _9143;
                            for (;;)
                            {
                                if (!(_8657 < 4))
                                {
                                    break;
                                }
                                vec2 _8718 = vec2(_20325.x, clamp(_20325.y + ((((float(_8657) + _7179) * 0.5) - 1.0) * _8672), SceneWater_1.gWaterSsr.viewport.y, _8688));
                                _8953 = false;
                                do
                                {
                                    float _8967 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20326, 0.0500000007450580596923828125)));
                                    vec2 _8970 = _8718 / SceneWater_1.gWaterSsr.target.xy;
                                    int _8955 = 0;
                                    float _8956 = _8697;
                                    float _8957 = 1.0;
                                    vec3 _8958 = vec3(0.0);
                                    vec2 _8972 = _8718 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_8955 < 8))
                                        {
                                            break;
                                        }
                                        if (_8956 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _8986 = _8956;
                                        vec4 _8987 = textureLod(tex11, _8970, _8986);
                                        float _9114 = (0.25 + (0.0500000007450580596923828125 * _20326)) + (exp2(_8986) * _8967);
                                        float _9116 = abs(_8987.w - _20326);
                                        if (_9116 < (2.0 * _9114))
                                        {
                                            _9109 = clamp(2.0 - (_9116 / _9114), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _9109 = 0.0;
                                        }
                                        float _8994 = _8957;
                                        float _8995 = _9109 * _8994;
                                        vec3 _8999 = _8958 + (_8987.xyz * _8995);
                                        float _9001 = _8994 - _8995;
                                        if (_9001 <= 0.001000000047497451305389404296875)
                                        {
                                            _8953 = true;
                                            _8954 = _8999;
                                            break;
                                        }
                                        _8955++;
                                        _8956 -= 1.0;
                                        _8957 = _9001;
                                        _8958 = _8999;
                                        continue;
                                    }
                                    if (_8953)
                                    {
                                        break;
                                    }
                                    vec4 _9016 = textureLod(tex11, _8970, 0.0);
                                    vec4 _8959 = _9016;
                                    float _9131 = (0.25 + (0.0500000007450580596923828125 * _20326)) + _8967;
                                    float _9133 = abs(_9016.w - _20326);
                                    if (_9133 < (2.0 * _9131))
                                    {
                                        _9126 = clamp(2.0 - (_9133 / _9131), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _9126 = 0.0;
                                    }
                                    if (_9126 < 1.0)
                                    {
                                        vec2 _9022 = floor(_8972);
                                        vec2 _9023 = _8972 - _9022;
                                        int _8960 = 0;
                                        vec3 _8962 = vec3(0.0);
                                        float _8961 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8960 < 4))
                                            {
                                                break;
                                            }
                                            int _9032 = _8960;
                                            vec2 _9038 = vec2(float(_9032 & 1), float(_9032 >> 1));
                                            vec2 _9041 = (_9022 + _9038) + vec2(0.5);
                                            vec4 _9049 = texelFetch(tex11, ivec2(int(_9041.x), int(_9041.y)), 0);
                                            vec2 _9053 = mix(vec2(1.0) - _9023, _9023, _9038);
                                            float _9148 = (0.25 + (0.0500000007450580596923828125 * _20326)) + _8967;
                                            float _9150 = abs(_9049.w - _20326);
                                            if (_9150 < (2.0 * _9148))
                                            {
                                                _9143 = clamp(2.0 - (_9150 / _9148), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _9143 = 0.0;
                                            }
                                            float _9059 = (_9053.x * _9053.y) * _9143;
                                            _8960++;
                                            _8962 += (_9049.xyz * _9059);
                                            _8961 += _9059;
                                            continue;
                                        }
                                        if (_8961 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _9079 = _8959;
                                            vec3 _9082 = mix(_8962 / vec3(_8961), _9079.xyz, vec3(_9126));
                                            vec4 _20670 = _9079;
                                            _20670.x = _9082.x;
                                            _20670.y = _9082.y;
                                            _20670.z = _9082.z;
                                            _8959 = _20670;
                                        }
                                    }
                                    _8953 = true;
                                    _8954 = _8958 + (_8959.xyz * _8957);
                                    break;
                                } while(false);
                                _8657++;
                                _8656 += _8954;
                                continue;
                            }
                            _8656 *= vec3(0.25);
                        }
                        else
                        {
                            _8746 = false;
                            vec3 _8747;
                            do
                            {
                                float _8760 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20326, 0.0500000007450580596923828125)));
                                vec2 _8763 = _20325 / SceneWater_1.gWaterSsr.target.xy;
                                int _8748 = 0;
                                float _8749 = clamp(log2(max(_8672, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _8750 = 1.0;
                                vec3 _8751 = vec3(0.0);
                                vec2 _8765 = _20325 - vec2(0.5);
                                float _8902;
                                for (;;)
                                {
                                    if (!(_8748 < 8))
                                    {
                                        break;
                                    }
                                    if (_8749 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _8779 = _8749;
                                    vec4 _8780 = textureLod(tex11, _8763, _8779);
                                    float _8907 = (0.25 + (0.0500000007450580596923828125 * _20326)) + (exp2(_8779) * _8760);
                                    float _8909 = abs(_8780.w - _20326);
                                    if (_8909 < (2.0 * _8907))
                                    {
                                        _8902 = clamp(2.0 - (_8909 / _8907), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _8902 = 0.0;
                                    }
                                    float _8787 = _8750;
                                    float _8788 = _8902 * _8787;
                                    vec3 _8792 = _8751 + (_8780.xyz * _8788);
                                    float _8794 = _8787 - _8788;
                                    if (_8794 <= 0.001000000047497451305389404296875)
                                    {
                                        _8746 = true;
                                        _8747 = _8792;
                                        break;
                                    }
                                    _8748++;
                                    _8749 -= 1.0;
                                    _8750 = _8794;
                                    _8751 = _8792;
                                    continue;
                                }
                                if (_8746)
                                {
                                    break;
                                }
                                vec4 _8809 = textureLod(tex11, _8763, 0.0);
                                vec4 _8752 = _8809;
                                float _8924 = (0.25 + (0.0500000007450580596923828125 * _20326)) + _8760;
                                float _8926 = abs(_8809.w - _20326);
                                float _8919;
                                if (_8926 < (2.0 * _8924))
                                {
                                    _8919 = clamp(2.0 - (_8926 / _8924), 0.0, 1.0);
                                }
                                else
                                {
                                    _8919 = 0.0;
                                }
                                if (_8919 < 1.0)
                                {
                                    vec2 _8815 = floor(_8765);
                                    vec2 _8816 = _8765 - _8815;
                                    int _8753 = 0;
                                    vec3 _8755 = vec3(0.0);
                                    float _8754 = 0.0;
                                    float _8936;
                                    for (;;)
                                    {
                                        if (!(_8753 < 4))
                                        {
                                            break;
                                        }
                                        int _8825 = _8753;
                                        vec2 _8831 = vec2(float(_8825 & 1), float(_8825 >> 1));
                                        vec2 _8834 = (_8815 + _8831) + vec2(0.5);
                                        vec4 _8842 = texelFetch(tex11, ivec2(int(_8834.x), int(_8834.y)), 0);
                                        vec2 _8846 = mix(vec2(1.0) - _8816, _8816, _8831);
                                        float _8941 = (0.25 + (0.0500000007450580596923828125 * _20326)) + _8760;
                                        float _8943 = abs(_8842.w - _20326);
                                        if (_8943 < (2.0 * _8941))
                                        {
                                            _8936 = clamp(2.0 - (_8943 / _8941), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _8936 = 0.0;
                                        }
                                        float _8852 = (_8846.x * _8846.y) * _8936;
                                        _8753++;
                                        _8755 += (_8842.xyz * _8852);
                                        _8754 += _8852;
                                        continue;
                                    }
                                    if (_8754 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _8872 = _8752;
                                        vec3 _8875 = mix(_8755 / vec3(_8754), _8872.xyz, vec3(_8919));
                                        vec4 _20664 = _8872;
                                        _20664.x = _8875.x;
                                        _20664.y = _8875.y;
                                        _20664.z = _8875.z;
                                        _8752 = _20664;
                                    }
                                }
                                _8746 = true;
                                _8747 = _8751 + (_8752.xyz * _8750);
                                break;
                            } while(false);
                            _8656 = _8747;
                        }
                        _8655 = vec4(_8656, _20328);
                        break;
                    } while(false);
                    vec3 _9179;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _9179 = _8655.xyz * _8655.w;
                            break;
                        }
                        _9179 = mix(_6508, _8655.xyz, vec3(_8655.w));
                        break;
                    } while(false);
                    float _6671 = 1.0 - clamp(dot(_6561, _6532), 0.0, 1.0);
                    float _6672 = _6671 * _6671;
                    float _6510;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _6510 = 1.0;
                    }
                    else
                    {
                        _6510 = _5507.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _6672) * _6672) * _6671), SceneWater_1.gWaterParams.y);
                    }
                    _5510 = max(_9179 - vec3(1.0), vec3(0.0)) * _6510;
                    vec3 _9235 = clamp(_9179, vec3(0.0), vec3(1.0));
                    vec3 _9203 = _9235 * 12.9200000762939453125;
                    vec3 _9207 = (pow(_9235, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _9197;
                    if (_9235.x <= 0.003130800090730190277099609375)
                    {
                        _9197 = _9203.x;
                    }
                    else
                    {
                        _9197 = _9207.x;
                    }
                    float _9198;
                    if (_9235.y <= 0.003130800090730190277099609375)
                    {
                        _9198 = _9203.y;
                    }
                    else
                    {
                        _9198 = _9207.y;
                    }
                    float _9199;
                    if (_9235.z <= 0.003130800090730190277099609375)
                    {
                        _9199 = _9203.z;
                    }
                    else
                    {
                        _9199 = _9207.z;
                    }
                    _5507 = vec4(vec3(_9197, _9198, _9199), _6510);
                }
            }
        }
        if (STAGES > 2)
        {
            if (S2_TEX != 0)
            {
                if (_6287 == 2)
                {
                    vec3 _9236;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _9236 = vNormal.xyz;
                    }
                    else
                    {
                        _9236 = _5523;
                    }
                    if (dot(_9236, vView.xyz) > 0.0)
                    {
                        _9236 = -_9236;
                    }
                    vec3 _9440 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9476 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9480 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9484 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9485 = cross(_9480, _9484);
                    vec3 _9494 = vec3(dot(_9440, _9485), dot(_9440, cross(_9484, _9476)), dot(_9440, cross(_9476, _9480))) / vec3(dot(_9476, _9485));
                    vec3 _9261 = -vView.xyz;
                    vec3 _9585 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9589 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9593 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9594 = cross(_9589, _9593);
                    vec3 _9263 = normalize(vec3(dot(_9261, _9594), dot(_9261, cross(_9593, _9585)), dot(_9261, cross(_9585, _9589))) / vec3(dot(_9585, _9594)));
                    vec3 _9694 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9698 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9702 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9703 = cross(_9698, _9702);
                    vec3 _9266 = normalize(vec3(dot(_9236, _9703), dot(_9236, cross(_9702, _9694)), dot(_9236, cross(_9694, _9698))) / vec3(dot(_9694, _9703)));
                    vec3 _9271 = normalize(vec3(_9266.xy * 0.00999999977648258209228515625, _9266.z));
                    vec3 _9237;
                    if (abs(_9271.z) < 0.89999997615814208984375)
                    {
                        _9237 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _9237 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _9280 = normalize(cross(_9237, _9271));
                    vec2 _9284 = _6273 * SceneWater_1.gWaterParams.x;
                    vec3 _9292 = normalize((_9271 + (_9280 * _9284.x)) + (cross(_9271, _9280) * _9284.y));
                    vec3 _9294 = reflect(-_9263, _9292);
                    float _9295 = dot(_9294, _9271);
                    vec3 _9238;
                    if (_9295 < 0.0)
                    {
                        _9238 = normalize(_9294 - (_9271 * (2.0 * _9295)));
                    }
                    else
                    {
                        _9238 = _9294;
                    }
                    float _9802 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _9823 = vec4(_9494, 1.0);
                    vec3 _9831 = vec3(dot(_9823, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_9823, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_9823, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _9870 = _9831 + (vec3(dot(_9271, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_9271, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_9271, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_9831.z))));
                    vec3 _9319 = normalize(vec3(dot(_9238, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_9238, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_9238, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _9908 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _20067;
                    float _20068;
                    float _20069;
                    float _20070;
                    float _20071;
                    do
                    {
                        vec2 _20103 = vec2(0.0);
                        float _20104 = 0.0;
                        float _20105 = 0.0;
                        float _20106 = 0.0;
                        float _20107 = 0.0;
                        bool _9930;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _9930 = true;
                        }
                        else
                        {
                            _9930 = _9802 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_9930)
                        {
                            _9930 = true;
                        }
                        else
                        {
                            _9930 = _9870.z <= 0.0500000007450580596923828125;
                        }
                        if (_9930)
                        {
                            _20067 = _20103;
                            _20068 = _20104;
                            _20069 = _20105;
                            _20070 = _20106;
                            _20071 = _20107;
                            break;
                        }
                        float _9985 = _9319.z;
                        float _9931;
                        if (_9985 < 0.0)
                        {
                            _9931 = min(SceneWater_1.gWaterSsr.params.z, (_9870.z - 0.0500000007450580596923828125) / (-_9985));
                        }
                        else
                        {
                            _9931 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_9931 <= 0.0)
                        {
                            _20067 = _20103;
                            _20068 = _20104;
                            _20069 = _20105;
                            _20070 = _20106;
                            _20071 = _20107;
                            break;
                        }
                        vec3 _10002 = _9870 + (_9319 * _9931);
                        float _10291 = _9870.z;
                        vec3 _10312 = vec3((((vec2(((_9870.x * SceneWater_1.gWaterSsr.projection.x) / _10291) + SceneWater_1.gWaterSsr.projection.z, -(((_9870.y * SceneWater_1.gWaterSsr.projection.y) / _10291) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _10291);
                        float _10319 = _10002.z;
                        vec3 _10340 = vec3((((vec2(((_10002.x * SceneWater_1.gWaterSsr.projection.x) / _10319) + SceneWater_1.gWaterSsr.projection.z, -(((_10002.y * SceneWater_1.gWaterSsr.projection.y) / _10319) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _10319);
                        vec2 _10012 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _10014 = _10312.xy;
                        vec2 _10015 = _10340.xy - _10014;
                        float _10016 = length(_10015);
                        float _10344 = _10015.x;
                        float _10341;
                        if (_10344 > 0.0)
                        {
                            _10341 = min(1.0, (_10012.x - _10312.x) / _10344);
                        }
                        else
                        {
                            if (_10344 < 0.0)
                            {
                                _10341 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _10312.x) / _10344);
                            }
                            else
                            {
                                _10341 = 1.0;
                            }
                        }
                        float _10363 = _10015.y;
                        if (_10363 > 0.0)
                        {
                            _10341 = min(_10341, (_10012.y - _10312.y) / _10363);
                        }
                        else
                        {
                            if (_10363 < 0.0)
                            {
                                _10341 = min(_10341, (SceneWater_1.gWaterSsr.viewport.y - _10312.y) / _10363);
                            }
                        }
                        float _10384 = max(_10341, 0.0);
                        if ((_10016 * _10384) < 1.5)
                        {
                            _20067 = _20103;
                            _20068 = _20104;
                            _20069 = _20105;
                            _20070 = _20106;
                            _20071 = _20107;
                            break;
                        }
                        int _10025 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _9934 = -1.0;
                        _9930 = true;
                        bool _9932 = false;
                        float _9935 = _9870.z;
                        float _9936 = 0.0;
                        bool _9933 = true;
                        float _9937 = 0.0;
                        int _9938 = 0;
                        int _9939 = 0;
                        float _10027 = _10312.z;
                        float _10032 = float(_10025);
                        float _10036 = _10340.z - _10027;
                        float _9940;
                        float _9941;
                        bool _9942;
                        bool _9943;
                        bool _9944;
                        bool _9945;
                        bool _9946;
                        bool _9947;
                        bool _9948;
                        bool _9952;
                        float _9953;
                        float _9954;
                        for (;;)
                        {
                            if (!(_9938 < 128))
                            {
                                _9940 = -1.0;
                                break;
                            }
                            if (_9939 >= _10025)
                            {
                                _9940 = -1.0;
                                break;
                            }
                            float _10055 = (((float(_9939) + 1.0) - _9908) / _10032) * _10384;
                            float _10057 = 1.0 / mix(_10027, _10340.z, _10055);
                            float _10060 = (_9934 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_9930)
                            {
                                _9942 = !_9932;
                            }
                            else
                            {
                                _9942 = false;
                            }
                            if (_9942)
                            {
                                _9943 = _9934 > 0.0;
                            }
                            else
                            {
                                _9943 = false;
                            }
                            if (_9943)
                            {
                                _9944 = _9935 < _10060;
                            }
                            else
                            {
                                _9944 = false;
                            }
                            if (_9944)
                            {
                                _9945 = _10060 < _10057;
                            }
                            else
                            {
                                _9945 = false;
                            }
                            if (_9945)
                            {
                                float _10090 = ((1.0 / _10060) - _10027) / _10036;
                                if (_10090 > _9936)
                                {
                                    _9946 = _10090 < _10055;
                                }
                                else
                                {
                                    _9946 = false;
                                }
                                if (_9946)
                                {
                                    _9940 = _10090;
                                    _9941 = _10060;
                                }
                                else
                                {
                                    _9940 = _10055;
                                    _9941 = _10057;
                                }
                            }
                            else
                            {
                                _9946 = _9945;
                                _9940 = _10055;
                                _9941 = _10057;
                            }
                            if (!_9946)
                            {
                                _9939++;
                            }
                            if ((_9940 * _10016) >= 1.5)
                            {
                                float _10112 = _9940;
                                vec2 _10114 = mix(_10014, _10340.xy, vec2(_10112));
                                vec4 _10394 = texelFetch(tex11, ivec2(int(_10114.x), int(_10114.y)), 0);
                                float _10396 = _10394.w;
                                float _10117 = _9941 - _10396;
                                if (_10117 > 0.0)
                                {
                                    _9947 = _9930;
                                }
                                else
                                {
                                    _9947 = false;
                                }
                                if (_9947)
                                {
                                    _9948 = _10117 < (SceneWater_1.gWaterSsr.params.y + abs(_9941 - _9935));
                                }
                                else
                                {
                                    _9948 = false;
                                }
                                if (_9948)
                                {
                                    float _9949 = _9936;
                                    float _9950 = _9940;
                                    int _9951 = 0;
                                    for (;;)
                                    {
                                        if (!(_9951 < 5))
                                        {
                                            break;
                                        }
                                        float _10148 = (_9949 + _9950) * 0.5;
                                        vec2 _10152 = mix(_10014, _10340.xy, vec2(_10148));
                                        if ((1.0 / mix(_10027, _10340.z, _10148)) > texelFetch(tex11, ivec2(int(_10152.x), int(_10152.y)), 0).w)
                                        {
                                            _9953 = _9949;
                                            _9954 = _10148;
                                        }
                                        else
                                        {
                                            _9953 = _10148;
                                            _9954 = _9950;
                                        }
                                        _9949 = _9953;
                                        _9950 = _9954;
                                        _9951++;
                                        continue;
                                    }
                                    float _10170 = 1.0 / mix(_10027, _10340.z, _9949);
                                    float _10173 = 1.0 / mix(_10027, _10340.z, _9950);
                                    vec2 _10178 = mix(_10014, _10340.xy, vec2(_9950));
                                    if ((_10173 - texelFetch(tex11, ivec2(int(_10178.x), int(_10178.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_10173 - _10170)))
                                    {
                                        vec2 _10424 = mix(_10014, _10340.xy, vec2(_9949)) - vec2(0.5);
                                        vec2 _10425 = floor(_10424);
                                        vec2 _10426 = _10424 - _10425;
                                        vec2 _10428 = _10425 + vec2(0.5);
                                        vec2 _10430 = _10425 + vec2(1.5, 0.5);
                                        float _10432 = _10426.x;
                                        vec2 _10434 = _10425 + vec2(0.5, 1.5);
                                        vec2 _10436 = _10425 + vec2(1.5);
                                        float _10188 = _10170 - mix(mix(texelFetch(tex11, ivec2(int(_10428.x), int(_10428.y)), 0).w, texelFetch(tex11, ivec2(int(_10430.x), int(_10430.y)), 0).w, _10432), mix(texelFetch(tex11, ivec2(int(_10434.x), int(_10434.y)), 0).w, texelFetch(tex11, ivec2(int(_10436.x), int(_10436.y)), 0).w, _10432), _10426.y);
                                        vec2 _10492 = mix(_10014, _10340.xy, vec2(_9950)) - vec2(0.5);
                                        vec2 _10493 = floor(_10492);
                                        vec2 _10494 = _10492 - _10493;
                                        vec2 _10496 = _10493 + vec2(0.5);
                                        vec2 _10498 = _10493 + vec2(1.5, 0.5);
                                        float _10500 = _10494.x;
                                        vec2 _10502 = _10493 + vec2(0.5, 1.5);
                                        vec2 _10504 = _10493 + vec2(1.5);
                                        float _10193 = _10173 - mix(mix(texelFetch(tex11, ivec2(int(_10496.x), int(_10496.y)), 0).w, texelFetch(tex11, ivec2(int(_10498.x), int(_10498.y)), 0).w, _10500), mix(texelFetch(tex11, ivec2(int(_10502.x), int(_10502.y)), 0).w, texelFetch(tex11, ivec2(int(_10504.x), int(_10504.y)), 0).w, _10500), _10494.y);
                                        if (_10193 > _10188)
                                        {
                                            _9934 = max(_9949 + ((_9950 - _9949) * clamp((-_10188) / (_10193 - _10188), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _9934 = _9950;
                                        }
                                        _9940 = _9934;
                                        break;
                                    }
                                }
                                bool _10213 = _10117 <= 0.0;
                                if (_9933)
                                {
                                    _9952 = _10213;
                                }
                                else
                                {
                                    _9952 = false;
                                }
                                _9933 = _9952;
                                _9934 = _10396;
                                _9930 = _10213;
                            }
                            if (_9933)
                            {
                                _9937 = _9940;
                            }
                            _9932 = _9946;
                            _9935 = _9941;
                            _9936 = _9940;
                            _9938++;
                            continue;
                        }
                        if (_9940 < 0.0)
                        {
                            float _10563 = _9870.z;
                            float _10564 = _10002.z - _10563;
                            float _10557;
                            if (abs(_10564) > 9.9999997473787516355514526367188e-05)
                            {
                                _10557 = clamp(((1.0 / mix(_10027, _10340.z, _9937)) - _10563) / _10564, 0.0, 1.0);
                            }
                            else
                            {
                                _10557 = _9937;
                            }
                            float _10574 = _10557 * _9931;
                            _20107 = _10574;
                            _20067 = _20103;
                            _20068 = _20104;
                            _20069 = _20105;
                            _20070 = _20106;
                            _20071 = _10574;
                            break;
                        }
                        vec2 _20132 = mix(_10014, _10340.xy, vec2(_9940));
                        float _20133 = 1.0 / mix(_10027, _10340.z, _9940);
                        float _10581 = _9870.z;
                        float _10582 = _10002.z - _10581;
                        float _10575;
                        if (abs(_10582) > 9.9999997473787516355514526367188e-05)
                        {
                            _10575 = clamp(((1.0 / mix(_10027, _10340.z, _9940)) - _10581) / _10582, 0.0, 1.0);
                        }
                        else
                        {
                            _10575 = _9940;
                        }
                        float _10592 = _10575 * _9931;
                        float _20134 = _10592;
                        float _20136 = _10592;
                        vec2 _10259 = min(_20132 - SceneWater_1.gWaterSsr.viewport.xy, _10012 - _20132) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _9941 = clamp(min(_10259.x, _10259.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _9941 = 1.0;
                        }
                        _20067 = _20132;
                        _20068 = _20133;
                        _20069 = _20134;
                        _20070 = ((_9941 * clamp((_9985 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_20134 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _9802));
                        _20071 = _20136;
                        break;
                    } while(false);
                    vec3 _20033;
                    bool _20034;
                    do
                    {
                        vec3 _20046 = _9238;
                        bool _20047 = false;
                        if (_20069 > 0.0)
                        {
                            vec3 _10606 = (_9494 + (_9238 * _20069)) - SceneWater_1.gWaterProbe.xyz;
                            float _10607 = length(_10606);
                            if (_10607 > 0.5)
                            {
                                vec3 _10611 = _10606 / vec3(_10607);
                                _20046 = _10611;
                                _20033 = _10611;
                                _20034 = _20047;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _10639;
                            do
                            {
                                vec3 _10640 = _9494;
                                int _10649 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_10649 == 1)
                                {
                                    vec3 _10659 = _10640;
                                    vec2 _10665 = abs(_10659.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _10670 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_10665.x, _10665.y));
                                    if (_10670 <= 0.0)
                                    {
                                        _10639 = _9238;
                                        break;
                                    }
                                    vec3 _10675 = _10640;
                                    _10675.z = clamp(_10675.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _10640 = _10675;
                                    float _10641;
                                    if (abs(_9238.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10641 = _9238.x;
                                    }
                                    else
                                    {
                                        _10641 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10642;
                                    if (abs(_9238.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10642 = _9238.y;
                                    }
                                    else
                                    {
                                        _10642 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10643;
                                    if (abs(_9238.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10643 = _9238.z;
                                    }
                                    else
                                    {
                                        _10643 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10700 = _10641;
                                    vec3 _10703 = vec3(_10700, _10642, _10643);
                                    vec3 _10710 = max((SceneWater_1.gWaterBoxMax.xyz - _10640) / _10703, (SceneWater_1.gWaterBoxMin.xyz - _10640) / _10703);
                                    float _10715 = min(_10710.x, min(_10710.y, _10710.z));
                                    if (_10715 <= 0.0)
                                    {
                                        _10639 = _9238;
                                        break;
                                    }
                                    vec3 _10723 = normalize((_10640 + (_9238 * _10715)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_9238.z > 0.0)
                                    {
                                        _10641 = _10670 * clamp((_10723.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _10641 = _10670;
                                    }
                                    _10639 = normalize(mix(_9238, _10723, vec3(_10641)));
                                    break;
                                }
                                if (_10649 == 2)
                                {
                                    vec3 _10747;
                                    do
                                    {
                                        vec3 _10751 = _10640 - SceneWater_1.gWaterProbe.xyz;
                                        float _10752 = dot(_10751, _9238);
                                        float _10755 = dot(_10751, _10751) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_10755 >= 0.0)
                                        {
                                            _10747 = _9238;
                                            break;
                                        }
                                        _10747 = normalize(_10751 + (_9238 * ((-_10752) + sqrt(max((_10752 * _10752) - _10755, 0.0)))));
                                        break;
                                    } while(false);
                                    _10639 = _10747;
                                    break;
                                }
                                _10639 = _9238;
                                break;
                            } while(false);
                            _20046 = _10639;
                            _20033 = _10639;
                            _20034 = _20047;
                            break;
                        }
                        _10770 = false;
                        vec3 _10596;
                        bool _10771;
                        do
                        {
                            _10596 = _9238;
                            float _10921 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _10785 = _9494 - SceneWater_1.gWaterProbe.xyz;
                            float _10787 = max(length(_10785), 0.5);
                            float _10772;
                            if (length(_10785) > 0.5)
                            {
                                _10772 = length(_10785) - textureLod(tex10, vec3(_10785.xzy), 0.0).w;
                            }
                            else
                            {
                                _10772 = -1.0;
                            }
                            float _10773;
                            if (_20071 > 0.0)
                            {
                                vec3 _10799 = _10785 + (_9238 * _20071);
                                vec3 _10952 = vec3(_10799.xzy);
                                vec3 _10954;
                                do
                                {
                                    vec3 _10958 = abs(_10952);
                                    float _10959 = _10958.x;
                                    float _10960 = _10958.y;
                                    float _10963 = max(_10959, max(_10960, _10958.z));
                                    vec3 _10965 = _10952 / vec3(_10963);
                                    vec3 _10980 = (((min(floor(((_10965 * 0.5) + vec3(0.5)) * _10921), vec3(_10921 - 1.0)) + vec3(0.5)) / vec3(_10921)) * 2.0) - vec3(1.0);
                                    if (_10959 >= _10963)
                                    {
                                        _10954 = vec3(_10965.x, _10980.yz);
                                        break;
                                    }
                                    if (_10960 >= _10963)
                                    {
                                        _10954 = vec3(_10980.x, _10965.y, _10980.z);
                                        break;
                                    }
                                    _10954 = vec3(_10980.xy, _10965.z);
                                    break;
                                } while(false);
                                _10772 = _20071;
                                _10773 = length(_10799) - textureLod(tex10, _10954, 0.0).w;
                            }
                            else
                            {
                                float _10796 = _10772;
                                _10772 = 0.0;
                                _10773 = _10796;
                            }
                            int _10774 = 1;
                            bool _10775;
                            float _10780;
                            vec3 _11018;
                            vec3 _11082;
                            for (;;)
                            {
                                bool _10804_ladder_break = false;
                                do
                                {
                                    if (!(_10774 <= 12))
                                    {
                                        _10804_ladder_break = true;
                                        break;
                                    }
                                    float _10813 = float(_10774) * 0.07916666567325592041015625;
                                    float _10816 = (_10787 * _10813) / (1.0 - _10813);
                                    if (_10816 <= _10772)
                                    {
                                        break;
                                    }
                                    vec3 _10822 = _10785 + (_9238 * _10816);
                                    vec3 _11016 = vec3(_10822.xzy);
                                    do
                                    {
                                        vec3 _11022 = abs(_11016);
                                        float _11023 = _11022.x;
                                        float _11024 = _11022.y;
                                        float _11027 = max(_11023, max(_11024, _11022.z));
                                        vec3 _11029 = _11016 / vec3(_11027);
                                        vec3 _11044 = (((min(floor(((_11029 * 0.5) + vec3(0.5)) * _10921), vec3(_10921 - 1.0)) + vec3(0.5)) / vec3(_10921)) * 2.0) - vec3(1.0);
                                        if (_11023 >= _11027)
                                        {
                                            _11018 = vec3(_11029.x, _11044.yz);
                                            break;
                                        }
                                        if (_11024 >= _11027)
                                        {
                                            _11018 = vec3(_11044.x, _11029.y, _11044.z);
                                            break;
                                        }
                                        _11018 = vec3(_11044.xy, _11029.z);
                                        break;
                                    } while(false);
                                    float _11010 = length(_10822) - textureLod(tex10, _11018, 0.0).w;
                                    if (_11010 >= 0.0)
                                    {
                                        _10775 = _10773 < 0.0;
                                    }
                                    else
                                    {
                                        _10775 = false;
                                    }
                                    if (_10775)
                                    {
                                        float _10776 = _10772;
                                        float _10777 = _10816;
                                        float _10778 = _11010;
                                        int _10779 = 0;
                                        for (;;)
                                        {
                                            if (!(_10779 < 5))
                                            {
                                                break;
                                            }
                                            float _10842 = _10777;
                                            float _10844 = (_10776 + _10842) * 0.5;
                                            vec3 _10846 = _10785 + (_9238 * _10844);
                                            vec3 _11080 = vec3(_10846.xzy);
                                            do
                                            {
                                                vec3 _11086 = abs(_11080);
                                                float _11087 = _11086.x;
                                                float _11088 = _11086.y;
                                                float _11091 = max(_11087, max(_11088, _11086.z));
                                                vec3 _11093 = _11080 / vec3(_11091);
                                                vec3 _11108 = (((min(floor(((_11093 * 0.5) + vec3(0.5)) * _10921), vec3(_10921 - 1.0)) + vec3(0.5)) / vec3(_10921)) * 2.0) - vec3(1.0);
                                                if (_11087 >= _11091)
                                                {
                                                    _11082 = vec3(_11093.x, _11108.yz);
                                                    break;
                                                }
                                                if (_11088 >= _11091)
                                                {
                                                    _11082 = vec3(_11108.x, _11093.y, _11108.z);
                                                    break;
                                                }
                                                _11082 = vec3(_11108.xy, _11093.z);
                                                break;
                                            } while(false);
                                            float _11074 = length(_10846) - textureLod(tex10, _11082, 0.0).w;
                                            if (_11074 >= 0.0)
                                            {
                                                _10777 = _10844;
                                                _10778 = _11074;
                                            }
                                            else
                                            {
                                                _10776 = _10844;
                                            }
                                            _10779++;
                                            continue;
                                        }
                                        vec3 _10860 = _10785 + (_9238 * _10777);
                                        if (_10778 <= ((0.5 + ((length(_10860) * 12.0) / _10921)) + (_10777 - _10776)))
                                        {
                                            vec3 _10875 = _10785 + (_9238 * _10776);
                                            float _11137 = length(_10875) - textureLod(tex10, vec3(_10875.xzy), 0.0).w;
                                            float _11152 = length(_10860) - textureLod(tex10, vec3(_10860.xzy), 0.0).w;
                                            if (_11152 > _11137)
                                            {
                                                _10780 = max(_10776 + ((_10777 - _10776) * clamp((-_11137) / (_11152 - _11137), -1.0, 2.0)), 0.5 * _10777);
                                            }
                                            else
                                            {
                                                _10780 = _10777;
                                            }
                                            _10596 = _10785 + (_9238 * _10780);
                                            _10770 = true;
                                            _10771 = true;
                                            _10804_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _10772 = _10816;
                                    _10773 = _11010;
                                    break;
                                } while(false);
                                if (_10804_ladder_break)
                                {
                                    break;
                                }
                                _10774++;
                                continue;
                            }
                            if (_10770)
                            {
                                break;
                            }
                            _10770 = true;
                            _10771 = false;
                            break;
                        } while(false);
                        if (_10771)
                        {
                            vec3 _10626 = normalize(_10596);
                            _20046 = _10626;
                            _20033 = _10626;
                            _20034 = _20047;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _20047 = true;
                            vec3 _11160;
                            do
                            {
                                vec3 _11164 = _9494 - SceneWater_1.gWaterFarProbe.xyz;
                                float _11165 = dot(_11164, _9238);
                                float _11168 = dot(_11164, _11164) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_11168 >= 0.0)
                                {
                                    _11160 = _9238;
                                    break;
                                }
                                _11160 = normalize(_11164 + (_9238 * ((-_11165) + sqrt(max((_11165 * _11165) - _11168, 0.0)))));
                                break;
                            } while(false);
                            _20046 = _11160;
                        }
                        _20033 = _20046;
                        _20034 = _20047;
                        break;
                    } while(false);
                    vec3 _11188 = vec3(_20033.xzy);
                    float _11203 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _11205;
                    do
                    {
                        if (_20034)
                        {
                            _11205 = textureLod(tex14, _11188, _11203);
                            break;
                        }
                        _11205 = textureLod(tex10, _11188, _11203);
                        break;
                    } while(false);
                    vec3 _9239;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _11225 = vec2(max(_9802, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _20006 = _9238;
                        vec3 _20007 = _9271;
                        vec2 _20010 = _11225 * _11225;
                        vec3 _11232 = _9271 - (_9238 * dot(_9271, _9238));
                        float _11233 = length(_11232);
                        vec3 _11220;
                        if (_11233 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_9238.z) < 0.89999997615814208984375)
                            {
                                _11220 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _11220 = vec3(1.0, 0.0, 0.0);
                            }
                            _11220 = normalize(cross(cross(_9238, _11220), _9238));
                        }
                        else
                        {
                            _11220 = _11232 / vec3(_11233);
                        }
                        vec3 _11254 = cross(_9238, _11220);
                        int _9240 = 0;
                        _9239 = _11205.xyz;
                        vec3 _11264;
                        bool _11265;
                        vec3 _11266;
                        for (;;)
                        {
                            if (!(_9240 < 32))
                            {
                                break;
                            }
                            if (_9240 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _11271 = SceneWater_1.gWaterLights.data[_9240].xyz - _9494;
                                float _11272 = length(_11271);
                                if (_11272 < 0.00999999977648258209228515625)
                                {
                                    _11264 = vec3(0.0);
                                    break;
                                }
                                vec3 _11277 = _11271 / vec3(_11272);
                                float _11279 = dot(_11277, _20006);
                                float _11283 = clamp(dot(_11277, _20007) * 20.0, 0.0, 1.0);
                                if (_11279 < 0.001000000047497451305389404296875)
                                {
                                    _11265 = true;
                                }
                                else
                                {
                                    _11265 = _11283 <= 0.0;
                                }
                                if (_11265)
                                {
                                    _11264 = vec3(0.0);
                                    break;
                                }
                                float _11295 = atan(SceneWater_1.gWaterLights.data[_9240].w / max(_11272, 5.0));
                                float _11296 = _11295 * _11295;
                                vec2 _11299 = _20010 + vec2(_11296);
                                vec2 _11306 = vec2(dot(_11277, _11254), dot(_11277, _11220)) / vec2(_11279);
                                float _11307 = _11306.x;
                                float _11309 = _11299.x;
                                float _11312 = _11306.y;
                                float _11314 = _11299.y;
                                float _11316 = (1.0 + ((_11307 * _11307) / _11309)) + ((_11312 * _11312) / _11314);
                                vec3 _11327 = SceneWater_1.gWaterLightColors.data[_9240].xyz * ((_11296 * _11283) / (((((sqrt(_11309 * _11314) * _11316) * _11316) * _11279) * _11279) * _11279));
                                if (max(_11327.x, max(_11327.y, _11327.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _11264 = vec3(0.0);
                                    break;
                                }
                                vec3 _11336 = SceneWater_1.gWaterLights.data[_9240].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _11337 = length(_11336);
                                if (_11337 > 0.00999999977648258209228515625)
                                {
                                    _11266 = _11327 * clamp(((textureLod(tex10, vec3((_11336 / vec3(_11337)).xzy), 0.0).w - _11337) / max(SceneWater_1.gWaterLightColors.data[_9240].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _11266 = _11327;
                                }
                                _11264 = _11266;
                                break;
                            } while(false);
                            _9240++;
                            _9239 += _11264;
                            continue;
                        }
                    }
                    else
                    {
                        _9239 = _11205.xyz;
                    }
                    vec4 _11384;
                    do
                    {
                        if (_20070 <= 0.0)
                        {
                            _11384 = vec4(0.0);
                            break;
                        }
                        float _11401 = ((_9802 * SceneWater_1.gWaterSsr.fade.y) * _20069) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20068, 0.0500000007450580596923828125)));
                        vec3 _11385;
                        if (false)
                        {
                            float _11417 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _11426 = clamp(log2(max(max(_11401, _11401 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _11386 = 0;
                            _11385 = vec3(0.0);
                            vec3 _11683;
                            float _11838;
                            float _11855;
                            float _11872;
                            for (;;)
                            {
                                if (!(_11386 < 4))
                                {
                                    break;
                                }
                                vec2 _11447 = vec2(_20067.x, clamp(_20067.y + ((((float(_11386) + _9908) * 0.5) - 1.0) * _11401), SceneWater_1.gWaterSsr.viewport.y, _11417));
                                _11682 = false;
                                do
                                {
                                    float _11696 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20068, 0.0500000007450580596923828125)));
                                    vec2 _11699 = _11447 / SceneWater_1.gWaterSsr.target.xy;
                                    int _11684 = 0;
                                    float _11685 = _11426;
                                    float _11686 = 1.0;
                                    vec3 _11687 = vec3(0.0);
                                    vec2 _11701 = _11447 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_11684 < 8))
                                        {
                                            break;
                                        }
                                        if (_11685 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _11715 = _11685;
                                        vec4 _11716 = textureLod(tex11, _11699, _11715);
                                        float _11843 = (0.25 + (0.0500000007450580596923828125 * _20068)) + (exp2(_11715) * _11696);
                                        float _11845 = abs(_11716.w - _20068);
                                        if (_11845 < (2.0 * _11843))
                                        {
                                            _11838 = clamp(2.0 - (_11845 / _11843), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _11838 = 0.0;
                                        }
                                        float _11723 = _11686;
                                        float _11724 = _11838 * _11723;
                                        vec3 _11728 = _11687 + (_11716.xyz * _11724);
                                        float _11730 = _11723 - _11724;
                                        if (_11730 <= 0.001000000047497451305389404296875)
                                        {
                                            _11682 = true;
                                            _11683 = _11728;
                                            break;
                                        }
                                        _11684++;
                                        _11685 -= 1.0;
                                        _11686 = _11730;
                                        _11687 = _11728;
                                        continue;
                                    }
                                    if (_11682)
                                    {
                                        break;
                                    }
                                    vec4 _11745 = textureLod(tex11, _11699, 0.0);
                                    vec4 _11688 = _11745;
                                    float _11860 = (0.25 + (0.0500000007450580596923828125 * _20068)) + _11696;
                                    float _11862 = abs(_11745.w - _20068);
                                    if (_11862 < (2.0 * _11860))
                                    {
                                        _11855 = clamp(2.0 - (_11862 / _11860), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11855 = 0.0;
                                    }
                                    if (_11855 < 1.0)
                                    {
                                        vec2 _11751 = floor(_11701);
                                        vec2 _11752 = _11701 - _11751;
                                        int _11689 = 0;
                                        vec3 _11691 = vec3(0.0);
                                        float _11690 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_11689 < 4))
                                            {
                                                break;
                                            }
                                            int _11761 = _11689;
                                            vec2 _11767 = vec2(float(_11761 & 1), float(_11761 >> 1));
                                            vec2 _11770 = (_11751 + _11767) + vec2(0.5);
                                            vec4 _11778 = texelFetch(tex11, ivec2(int(_11770.x), int(_11770.y)), 0);
                                            vec2 _11782 = mix(vec2(1.0) - _11752, _11752, _11767);
                                            float _11877 = (0.25 + (0.0500000007450580596923828125 * _20068)) + _11696;
                                            float _11879 = abs(_11778.w - _20068);
                                            if (_11879 < (2.0 * _11877))
                                            {
                                                _11872 = clamp(2.0 - (_11879 / _11877), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _11872 = 0.0;
                                            }
                                            float _11788 = (_11782.x * _11782.y) * _11872;
                                            _11689++;
                                            _11691 += (_11778.xyz * _11788);
                                            _11690 += _11788;
                                            continue;
                                        }
                                        if (_11690 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _11808 = _11688;
                                            vec3 _11811 = mix(_11691 / vec3(_11690), _11808.xyz, vec3(_11855));
                                            vec4 _20684 = _11808;
                                            _20684.x = _11811.x;
                                            _20684.y = _11811.y;
                                            _20684.z = _11811.z;
                                            _11688 = _20684;
                                        }
                                    }
                                    _11682 = true;
                                    _11683 = _11687 + (_11688.xyz * _11686);
                                    break;
                                } while(false);
                                _11386++;
                                _11385 += _11683;
                                continue;
                            }
                            _11385 *= vec3(0.25);
                        }
                        else
                        {
                            _11475 = false;
                            vec3 _11476;
                            do
                            {
                                float _11489 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20068, 0.0500000007450580596923828125)));
                                vec2 _11492 = _20067 / SceneWater_1.gWaterSsr.target.xy;
                                int _11477 = 0;
                                float _11478 = clamp(log2(max(_11401, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _11479 = 1.0;
                                vec3 _11480 = vec3(0.0);
                                vec2 _11494 = _20067 - vec2(0.5);
                                float _11631;
                                for (;;)
                                {
                                    if (!(_11477 < 8))
                                    {
                                        break;
                                    }
                                    if (_11478 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _11508 = _11478;
                                    vec4 _11509 = textureLod(tex11, _11492, _11508);
                                    float _11636 = (0.25 + (0.0500000007450580596923828125 * _20068)) + (exp2(_11508) * _11489);
                                    float _11638 = abs(_11509.w - _20068);
                                    if (_11638 < (2.0 * _11636))
                                    {
                                        _11631 = clamp(2.0 - (_11638 / _11636), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11631 = 0.0;
                                    }
                                    float _11516 = _11479;
                                    float _11517 = _11631 * _11516;
                                    vec3 _11521 = _11480 + (_11509.xyz * _11517);
                                    float _11523 = _11516 - _11517;
                                    if (_11523 <= 0.001000000047497451305389404296875)
                                    {
                                        _11475 = true;
                                        _11476 = _11521;
                                        break;
                                    }
                                    _11477++;
                                    _11478 -= 1.0;
                                    _11479 = _11523;
                                    _11480 = _11521;
                                    continue;
                                }
                                if (_11475)
                                {
                                    break;
                                }
                                vec4 _11538 = textureLod(tex11, _11492, 0.0);
                                vec4 _11481 = _11538;
                                float _11653 = (0.25 + (0.0500000007450580596923828125 * _20068)) + _11489;
                                float _11655 = abs(_11538.w - _20068);
                                float _11648;
                                if (_11655 < (2.0 * _11653))
                                {
                                    _11648 = clamp(2.0 - (_11655 / _11653), 0.0, 1.0);
                                }
                                else
                                {
                                    _11648 = 0.0;
                                }
                                if (_11648 < 1.0)
                                {
                                    vec2 _11544 = floor(_11494);
                                    vec2 _11545 = _11494 - _11544;
                                    int _11482 = 0;
                                    vec3 _11484 = vec3(0.0);
                                    float _11483 = 0.0;
                                    float _11665;
                                    for (;;)
                                    {
                                        if (!(_11482 < 4))
                                        {
                                            break;
                                        }
                                        int _11554 = _11482;
                                        vec2 _11560 = vec2(float(_11554 & 1), float(_11554 >> 1));
                                        vec2 _11563 = (_11544 + _11560) + vec2(0.5);
                                        vec4 _11571 = texelFetch(tex11, ivec2(int(_11563.x), int(_11563.y)), 0);
                                        vec2 _11575 = mix(vec2(1.0) - _11545, _11545, _11560);
                                        float _11670 = (0.25 + (0.0500000007450580596923828125 * _20068)) + _11489;
                                        float _11672 = abs(_11571.w - _20068);
                                        if (_11672 < (2.0 * _11670))
                                        {
                                            _11665 = clamp(2.0 - (_11672 / _11670), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _11665 = 0.0;
                                        }
                                        float _11581 = (_11575.x * _11575.y) * _11665;
                                        _11482++;
                                        _11484 += (_11571.xyz * _11581);
                                        _11483 += _11581;
                                        continue;
                                    }
                                    if (_11483 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _11601 = _11481;
                                        vec3 _11604 = mix(_11484 / vec3(_11483), _11601.xyz, vec3(_11648));
                                        vec4 _20678 = _11601;
                                        _20678.x = _11604.x;
                                        _20678.y = _11604.y;
                                        _20678.z = _11604.z;
                                        _11481 = _20678;
                                    }
                                }
                                _11475 = true;
                                _11476 = _11480 + (_11481.xyz * _11479);
                                break;
                            } while(false);
                            _11385 = _11476;
                        }
                        _11384 = vec4(_11385, _20070);
                        break;
                    } while(false);
                    vec3 _11908;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _11908 = _11384.xyz * _11384.w;
                            break;
                        }
                        _11908 = mix(_9239, _11384.xyz, vec3(_11384.w));
                        break;
                    } while(false);
                    float _9402 = 1.0 - clamp(dot(_9292, _9263), 0.0, 1.0);
                    float _9403 = _9402 * _9402;
                    float _9241;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _9241 = 1.0;
                    }
                    else
                    {
                        _9241 = _5508.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _9403) * _9403) * _9402), SceneWater_1.gWaterParams.y);
                    }
                    _5510 = max(_11908 - vec3(1.0), vec3(0.0)) * _9241;
                    vec3 _11964 = clamp(_11908, vec3(0.0), vec3(1.0));
                    vec3 _11932 = _11964 * 12.9200000762939453125;
                    vec3 _11936 = (pow(_11964, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _11926;
                    if (_11964.x <= 0.003130800090730190277099609375)
                    {
                        _11926 = _11932.x;
                    }
                    else
                    {
                        _11926 = _11936.x;
                    }
                    float _11927;
                    if (_11964.y <= 0.003130800090730190277099609375)
                    {
                        _11927 = _11932.y;
                    }
                    else
                    {
                        _11927 = _11936.y;
                    }
                    float _11928;
                    if (_11964.z <= 0.003130800090730190277099609375)
                    {
                        _11928 = _11932.z;
                    }
                    else
                    {
                        _11928 = _11936.z;
                    }
                    _5508 = vec4(vec3(_11926, _11927, _11928), _9241);
                }
            }
        }
        if (STAGES > 3)
        {
            if (S3_TEX != 0)
            {
                if (_6287 == 3)
                {
                    vec3 _11965;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _11965 = vNormal.xyz;
                    }
                    else
                    {
                        _11965 = _5523;
                    }
                    if (dot(_11965, vView.xyz) > 0.0)
                    {
                        _11965 = -_11965;
                    }
                    vec3 _12169 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12205 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12209 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12213 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12214 = cross(_12209, _12213);
                    vec3 _12223 = vec3(dot(_12169, _12214), dot(_12169, cross(_12213, _12205)), dot(_12169, cross(_12205, _12209))) / vec3(dot(_12205, _12214));
                    vec3 _11990 = -vView.xyz;
                    vec3 _12314 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12318 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12322 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12323 = cross(_12318, _12322);
                    vec3 _11992 = normalize(vec3(dot(_11990, _12323), dot(_11990, cross(_12322, _12314)), dot(_11990, cross(_12314, _12318))) / vec3(dot(_12314, _12323)));
                    vec3 _12423 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12427 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12431 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12432 = cross(_12427, _12431);
                    vec3 _11995 = normalize(vec3(dot(_11965, _12432), dot(_11965, cross(_12431, _12423)), dot(_11965, cross(_12423, _12427))) / vec3(dot(_12423, _12432)));
                    vec3 _12000 = normalize(vec3(_11995.xy * 0.00999999977648258209228515625, _11995.z));
                    vec3 _11966;
                    if (abs(_12000.z) < 0.89999997615814208984375)
                    {
                        _11966 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _11966 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _12009 = normalize(cross(_11966, _12000));
                    vec2 _12013 = _6274 * SceneWater_1.gWaterParams.x;
                    vec3 _12021 = normalize((_12000 + (_12009 * _12013.x)) + (cross(_12000, _12009) * _12013.y));
                    vec3 _12023 = reflect(-_11992, _12021);
                    float _12024 = dot(_12023, _12000);
                    vec3 _11967;
                    if (_12024 < 0.0)
                    {
                        _11967 = normalize(_12023 - (_12000 * (2.0 * _12024)));
                    }
                    else
                    {
                        _11967 = _12023;
                    }
                    float _12531 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _12552 = vec4(_12223, 1.0);
                    vec3 _12560 = vec3(dot(_12552, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_12552, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_12552, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _12599 = _12560 + (vec3(dot(_12000, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_12000, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_12000, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_12560.z))));
                    vec3 _12048 = normalize(vec3(dot(_11967, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_11967, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_11967, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _12637 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _19809;
                    float _19810;
                    float _19811;
                    float _19812;
                    float _19813;
                    do
                    {
                        vec2 _19845 = vec2(0.0);
                        float _19846 = 0.0;
                        float _19847 = 0.0;
                        float _19848 = 0.0;
                        float _19849 = 0.0;
                        bool _12659;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _12659 = true;
                        }
                        else
                        {
                            _12659 = _12531 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_12659)
                        {
                            _12659 = true;
                        }
                        else
                        {
                            _12659 = _12599.z <= 0.0500000007450580596923828125;
                        }
                        if (_12659)
                        {
                            _19809 = _19845;
                            _19810 = _19846;
                            _19811 = _19847;
                            _19812 = _19848;
                            _19813 = _19849;
                            break;
                        }
                        float _12714 = _12048.z;
                        float _12660;
                        if (_12714 < 0.0)
                        {
                            _12660 = min(SceneWater_1.gWaterSsr.params.z, (_12599.z - 0.0500000007450580596923828125) / (-_12714));
                        }
                        else
                        {
                            _12660 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_12660 <= 0.0)
                        {
                            _19809 = _19845;
                            _19810 = _19846;
                            _19811 = _19847;
                            _19812 = _19848;
                            _19813 = _19849;
                            break;
                        }
                        vec3 _12731 = _12599 + (_12048 * _12660);
                        float _13020 = _12599.z;
                        vec3 _13041 = vec3((((vec2(((_12599.x * SceneWater_1.gWaterSsr.projection.x) / _13020) + SceneWater_1.gWaterSsr.projection.z, -(((_12599.y * SceneWater_1.gWaterSsr.projection.y) / _13020) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _13020);
                        float _13048 = _12731.z;
                        vec3 _13069 = vec3((((vec2(((_12731.x * SceneWater_1.gWaterSsr.projection.x) / _13048) + SceneWater_1.gWaterSsr.projection.z, -(((_12731.y * SceneWater_1.gWaterSsr.projection.y) / _13048) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _13048);
                        vec2 _12741 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _12743 = _13041.xy;
                        vec2 _12744 = _13069.xy - _12743;
                        float _12745 = length(_12744);
                        float _13073 = _12744.x;
                        float _13070;
                        if (_13073 > 0.0)
                        {
                            _13070 = min(1.0, (_12741.x - _13041.x) / _13073);
                        }
                        else
                        {
                            if (_13073 < 0.0)
                            {
                                _13070 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _13041.x) / _13073);
                            }
                            else
                            {
                                _13070 = 1.0;
                            }
                        }
                        float _13092 = _12744.y;
                        if (_13092 > 0.0)
                        {
                            _13070 = min(_13070, (_12741.y - _13041.y) / _13092);
                        }
                        else
                        {
                            if (_13092 < 0.0)
                            {
                                _13070 = min(_13070, (SceneWater_1.gWaterSsr.viewport.y - _13041.y) / _13092);
                            }
                        }
                        float _13113 = max(_13070, 0.0);
                        if ((_12745 * _13113) < 1.5)
                        {
                            _19809 = _19845;
                            _19810 = _19846;
                            _19811 = _19847;
                            _19812 = _19848;
                            _19813 = _19849;
                            break;
                        }
                        int _12754 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _12663 = -1.0;
                        _12659 = true;
                        bool _12661 = false;
                        float _12664 = _12599.z;
                        float _12665 = 0.0;
                        bool _12662 = true;
                        float _12666 = 0.0;
                        int _12667 = 0;
                        int _12668 = 0;
                        float _12756 = _13041.z;
                        float _12761 = float(_12754);
                        float _12765 = _13069.z - _12756;
                        float _12669;
                        float _12670;
                        bool _12671;
                        bool _12672;
                        bool _12673;
                        bool _12674;
                        bool _12675;
                        bool _12676;
                        bool _12677;
                        bool _12681;
                        float _12682;
                        float _12683;
                        for (;;)
                        {
                            if (!(_12667 < 128))
                            {
                                _12669 = -1.0;
                                break;
                            }
                            if (_12668 >= _12754)
                            {
                                _12669 = -1.0;
                                break;
                            }
                            float _12784 = (((float(_12668) + 1.0) - _12637) / _12761) * _13113;
                            float _12786 = 1.0 / mix(_12756, _13069.z, _12784);
                            float _12789 = (_12663 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_12659)
                            {
                                _12671 = !_12661;
                            }
                            else
                            {
                                _12671 = false;
                            }
                            if (_12671)
                            {
                                _12672 = _12663 > 0.0;
                            }
                            else
                            {
                                _12672 = false;
                            }
                            if (_12672)
                            {
                                _12673 = _12664 < _12789;
                            }
                            else
                            {
                                _12673 = false;
                            }
                            if (_12673)
                            {
                                _12674 = _12789 < _12786;
                            }
                            else
                            {
                                _12674 = false;
                            }
                            if (_12674)
                            {
                                float _12819 = ((1.0 / _12789) - _12756) / _12765;
                                if (_12819 > _12665)
                                {
                                    _12675 = _12819 < _12784;
                                }
                                else
                                {
                                    _12675 = false;
                                }
                                if (_12675)
                                {
                                    _12669 = _12819;
                                    _12670 = _12789;
                                }
                                else
                                {
                                    _12669 = _12784;
                                    _12670 = _12786;
                                }
                            }
                            else
                            {
                                _12675 = _12674;
                                _12669 = _12784;
                                _12670 = _12786;
                            }
                            if (!_12675)
                            {
                                _12668++;
                            }
                            if ((_12669 * _12745) >= 1.5)
                            {
                                float _12841 = _12669;
                                vec2 _12843 = mix(_12743, _13069.xy, vec2(_12841));
                                vec4 _13123 = texelFetch(tex11, ivec2(int(_12843.x), int(_12843.y)), 0);
                                float _13125 = _13123.w;
                                float _12846 = _12670 - _13125;
                                if (_12846 > 0.0)
                                {
                                    _12676 = _12659;
                                }
                                else
                                {
                                    _12676 = false;
                                }
                                if (_12676)
                                {
                                    _12677 = _12846 < (SceneWater_1.gWaterSsr.params.y + abs(_12670 - _12664));
                                }
                                else
                                {
                                    _12677 = false;
                                }
                                if (_12677)
                                {
                                    float _12678 = _12665;
                                    float _12679 = _12669;
                                    int _12680 = 0;
                                    for (;;)
                                    {
                                        if (!(_12680 < 5))
                                        {
                                            break;
                                        }
                                        float _12877 = (_12678 + _12679) * 0.5;
                                        vec2 _12881 = mix(_12743, _13069.xy, vec2(_12877));
                                        if ((1.0 / mix(_12756, _13069.z, _12877)) > texelFetch(tex11, ivec2(int(_12881.x), int(_12881.y)), 0).w)
                                        {
                                            _12682 = _12678;
                                            _12683 = _12877;
                                        }
                                        else
                                        {
                                            _12682 = _12877;
                                            _12683 = _12679;
                                        }
                                        _12678 = _12682;
                                        _12679 = _12683;
                                        _12680++;
                                        continue;
                                    }
                                    float _12899 = 1.0 / mix(_12756, _13069.z, _12678);
                                    float _12902 = 1.0 / mix(_12756, _13069.z, _12679);
                                    vec2 _12907 = mix(_12743, _13069.xy, vec2(_12679));
                                    if ((_12902 - texelFetch(tex11, ivec2(int(_12907.x), int(_12907.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_12902 - _12899)))
                                    {
                                        vec2 _13153 = mix(_12743, _13069.xy, vec2(_12678)) - vec2(0.5);
                                        vec2 _13154 = floor(_13153);
                                        vec2 _13155 = _13153 - _13154;
                                        vec2 _13157 = _13154 + vec2(0.5);
                                        vec2 _13159 = _13154 + vec2(1.5, 0.5);
                                        float _13161 = _13155.x;
                                        vec2 _13163 = _13154 + vec2(0.5, 1.5);
                                        vec2 _13165 = _13154 + vec2(1.5);
                                        float _12917 = _12899 - mix(mix(texelFetch(tex11, ivec2(int(_13157.x), int(_13157.y)), 0).w, texelFetch(tex11, ivec2(int(_13159.x), int(_13159.y)), 0).w, _13161), mix(texelFetch(tex11, ivec2(int(_13163.x), int(_13163.y)), 0).w, texelFetch(tex11, ivec2(int(_13165.x), int(_13165.y)), 0).w, _13161), _13155.y);
                                        vec2 _13221 = mix(_12743, _13069.xy, vec2(_12679)) - vec2(0.5);
                                        vec2 _13222 = floor(_13221);
                                        vec2 _13223 = _13221 - _13222;
                                        vec2 _13225 = _13222 + vec2(0.5);
                                        vec2 _13227 = _13222 + vec2(1.5, 0.5);
                                        float _13229 = _13223.x;
                                        vec2 _13231 = _13222 + vec2(0.5, 1.5);
                                        vec2 _13233 = _13222 + vec2(1.5);
                                        float _12922 = _12902 - mix(mix(texelFetch(tex11, ivec2(int(_13225.x), int(_13225.y)), 0).w, texelFetch(tex11, ivec2(int(_13227.x), int(_13227.y)), 0).w, _13229), mix(texelFetch(tex11, ivec2(int(_13231.x), int(_13231.y)), 0).w, texelFetch(tex11, ivec2(int(_13233.x), int(_13233.y)), 0).w, _13229), _13223.y);
                                        if (_12922 > _12917)
                                        {
                                            _12663 = max(_12678 + ((_12679 - _12678) * clamp((-_12917) / (_12922 - _12917), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _12663 = _12679;
                                        }
                                        _12669 = _12663;
                                        break;
                                    }
                                }
                                bool _12942 = _12846 <= 0.0;
                                if (_12662)
                                {
                                    _12681 = _12942;
                                }
                                else
                                {
                                    _12681 = false;
                                }
                                _12662 = _12681;
                                _12663 = _13125;
                                _12659 = _12942;
                            }
                            if (_12662)
                            {
                                _12666 = _12669;
                            }
                            _12661 = _12675;
                            _12664 = _12670;
                            _12665 = _12669;
                            _12667++;
                            continue;
                        }
                        if (_12669 < 0.0)
                        {
                            float _13292 = _12599.z;
                            float _13293 = _12731.z - _13292;
                            float _13286;
                            if (abs(_13293) > 9.9999997473787516355514526367188e-05)
                            {
                                _13286 = clamp(((1.0 / mix(_12756, _13069.z, _12666)) - _13292) / _13293, 0.0, 1.0);
                            }
                            else
                            {
                                _13286 = _12666;
                            }
                            float _13303 = _13286 * _12660;
                            _19849 = _13303;
                            _19809 = _19845;
                            _19810 = _19846;
                            _19811 = _19847;
                            _19812 = _19848;
                            _19813 = _13303;
                            break;
                        }
                        vec2 _19874 = mix(_12743, _13069.xy, vec2(_12669));
                        float _19875 = 1.0 / mix(_12756, _13069.z, _12669);
                        float _13310 = _12599.z;
                        float _13311 = _12731.z - _13310;
                        float _13304;
                        if (abs(_13311) > 9.9999997473787516355514526367188e-05)
                        {
                            _13304 = clamp(((1.0 / mix(_12756, _13069.z, _12669)) - _13310) / _13311, 0.0, 1.0);
                        }
                        else
                        {
                            _13304 = _12669;
                        }
                        float _13321 = _13304 * _12660;
                        float _19876 = _13321;
                        float _19878 = _13321;
                        vec2 _12988 = min(_19874 - SceneWater_1.gWaterSsr.viewport.xy, _12741 - _19874) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _12670 = clamp(min(_12988.x, _12988.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _12670 = 1.0;
                        }
                        _19809 = _19874;
                        _19810 = _19875;
                        _19811 = _19876;
                        _19812 = ((_12670 * clamp((_12714 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_19876 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _12531));
                        _19813 = _19878;
                        break;
                    } while(false);
                    vec3 _19775;
                    bool _19776;
                    do
                    {
                        vec3 _19788 = _11967;
                        bool _19789 = false;
                        if (_19811 > 0.0)
                        {
                            vec3 _13335 = (_12223 + (_11967 * _19811)) - SceneWater_1.gWaterProbe.xyz;
                            float _13336 = length(_13335);
                            if (_13336 > 0.5)
                            {
                                vec3 _13340 = _13335 / vec3(_13336);
                                _19788 = _13340;
                                _19775 = _13340;
                                _19776 = _19789;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _13368;
                            do
                            {
                                vec3 _13369 = _12223;
                                int _13378 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_13378 == 1)
                                {
                                    vec3 _13388 = _13369;
                                    vec2 _13394 = abs(_13388.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _13399 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_13394.x, _13394.y));
                                    if (_13399 <= 0.0)
                                    {
                                        _13368 = _11967;
                                        break;
                                    }
                                    vec3 _13404 = _13369;
                                    _13404.z = clamp(_13404.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _13369 = _13404;
                                    float _13370;
                                    if (abs(_11967.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13370 = _11967.x;
                                    }
                                    else
                                    {
                                        _13370 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13371;
                                    if (abs(_11967.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13371 = _11967.y;
                                    }
                                    else
                                    {
                                        _13371 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13372;
                                    if (abs(_11967.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13372 = _11967.z;
                                    }
                                    else
                                    {
                                        _13372 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13429 = _13370;
                                    vec3 _13432 = vec3(_13429, _13371, _13372);
                                    vec3 _13439 = max((SceneWater_1.gWaterBoxMax.xyz - _13369) / _13432, (SceneWater_1.gWaterBoxMin.xyz - _13369) / _13432);
                                    float _13444 = min(_13439.x, min(_13439.y, _13439.z));
                                    if (_13444 <= 0.0)
                                    {
                                        _13368 = _11967;
                                        break;
                                    }
                                    vec3 _13452 = normalize((_13369 + (_11967 * _13444)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_11967.z > 0.0)
                                    {
                                        _13370 = _13399 * clamp((_13452.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _13370 = _13399;
                                    }
                                    _13368 = normalize(mix(_11967, _13452, vec3(_13370)));
                                    break;
                                }
                                if (_13378 == 2)
                                {
                                    vec3 _13476;
                                    do
                                    {
                                        vec3 _13480 = _13369 - SceneWater_1.gWaterProbe.xyz;
                                        float _13481 = dot(_13480, _11967);
                                        float _13484 = dot(_13480, _13480) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_13484 >= 0.0)
                                        {
                                            _13476 = _11967;
                                            break;
                                        }
                                        _13476 = normalize(_13480 + (_11967 * ((-_13481) + sqrt(max((_13481 * _13481) - _13484, 0.0)))));
                                        break;
                                    } while(false);
                                    _13368 = _13476;
                                    break;
                                }
                                _13368 = _11967;
                                break;
                            } while(false);
                            _19788 = _13368;
                            _19775 = _13368;
                            _19776 = _19789;
                            break;
                        }
                        _13499 = false;
                        vec3 _13325;
                        bool _13500;
                        do
                        {
                            _13325 = _11967;
                            float _13650 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _13514 = _12223 - SceneWater_1.gWaterProbe.xyz;
                            float _13516 = max(length(_13514), 0.5);
                            float _13501;
                            if (length(_13514) > 0.5)
                            {
                                _13501 = length(_13514) - textureLod(tex10, vec3(_13514.xzy), 0.0).w;
                            }
                            else
                            {
                                _13501 = -1.0;
                            }
                            float _13502;
                            if (_19813 > 0.0)
                            {
                                vec3 _13528 = _13514 + (_11967 * _19813);
                                vec3 _13681 = vec3(_13528.xzy);
                                vec3 _13683;
                                do
                                {
                                    vec3 _13687 = abs(_13681);
                                    float _13688 = _13687.x;
                                    float _13689 = _13687.y;
                                    float _13692 = max(_13688, max(_13689, _13687.z));
                                    vec3 _13694 = _13681 / vec3(_13692);
                                    vec3 _13709 = (((min(floor(((_13694 * 0.5) + vec3(0.5)) * _13650), vec3(_13650 - 1.0)) + vec3(0.5)) / vec3(_13650)) * 2.0) - vec3(1.0);
                                    if (_13688 >= _13692)
                                    {
                                        _13683 = vec3(_13694.x, _13709.yz);
                                        break;
                                    }
                                    if (_13689 >= _13692)
                                    {
                                        _13683 = vec3(_13709.x, _13694.y, _13709.z);
                                        break;
                                    }
                                    _13683 = vec3(_13709.xy, _13694.z);
                                    break;
                                } while(false);
                                _13501 = _19813;
                                _13502 = length(_13528) - textureLod(tex10, _13683, 0.0).w;
                            }
                            else
                            {
                                float _13525 = _13501;
                                _13501 = 0.0;
                                _13502 = _13525;
                            }
                            int _13503 = 1;
                            bool _13504;
                            float _13509;
                            vec3 _13747;
                            vec3 _13811;
                            for (;;)
                            {
                                bool _13533_ladder_break = false;
                                do
                                {
                                    if (!(_13503 <= 12))
                                    {
                                        _13533_ladder_break = true;
                                        break;
                                    }
                                    float _13542 = float(_13503) * 0.07916666567325592041015625;
                                    float _13545 = (_13516 * _13542) / (1.0 - _13542);
                                    if (_13545 <= _13501)
                                    {
                                        break;
                                    }
                                    vec3 _13551 = _13514 + (_11967 * _13545);
                                    vec3 _13745 = vec3(_13551.xzy);
                                    do
                                    {
                                        vec3 _13751 = abs(_13745);
                                        float _13752 = _13751.x;
                                        float _13753 = _13751.y;
                                        float _13756 = max(_13752, max(_13753, _13751.z));
                                        vec3 _13758 = _13745 / vec3(_13756);
                                        vec3 _13773 = (((min(floor(((_13758 * 0.5) + vec3(0.5)) * _13650), vec3(_13650 - 1.0)) + vec3(0.5)) / vec3(_13650)) * 2.0) - vec3(1.0);
                                        if (_13752 >= _13756)
                                        {
                                            _13747 = vec3(_13758.x, _13773.yz);
                                            break;
                                        }
                                        if (_13753 >= _13756)
                                        {
                                            _13747 = vec3(_13773.x, _13758.y, _13773.z);
                                            break;
                                        }
                                        _13747 = vec3(_13773.xy, _13758.z);
                                        break;
                                    } while(false);
                                    float _13739 = length(_13551) - textureLod(tex10, _13747, 0.0).w;
                                    if (_13739 >= 0.0)
                                    {
                                        _13504 = _13502 < 0.0;
                                    }
                                    else
                                    {
                                        _13504 = false;
                                    }
                                    if (_13504)
                                    {
                                        float _13505 = _13501;
                                        float _13506 = _13545;
                                        float _13507 = _13739;
                                        int _13508 = 0;
                                        for (;;)
                                        {
                                            if (!(_13508 < 5))
                                            {
                                                break;
                                            }
                                            float _13571 = _13506;
                                            float _13573 = (_13505 + _13571) * 0.5;
                                            vec3 _13575 = _13514 + (_11967 * _13573);
                                            vec3 _13809 = vec3(_13575.xzy);
                                            do
                                            {
                                                vec3 _13815 = abs(_13809);
                                                float _13816 = _13815.x;
                                                float _13817 = _13815.y;
                                                float _13820 = max(_13816, max(_13817, _13815.z));
                                                vec3 _13822 = _13809 / vec3(_13820);
                                                vec3 _13837 = (((min(floor(((_13822 * 0.5) + vec3(0.5)) * _13650), vec3(_13650 - 1.0)) + vec3(0.5)) / vec3(_13650)) * 2.0) - vec3(1.0);
                                                if (_13816 >= _13820)
                                                {
                                                    _13811 = vec3(_13822.x, _13837.yz);
                                                    break;
                                                }
                                                if (_13817 >= _13820)
                                                {
                                                    _13811 = vec3(_13837.x, _13822.y, _13837.z);
                                                    break;
                                                }
                                                _13811 = vec3(_13837.xy, _13822.z);
                                                break;
                                            } while(false);
                                            float _13803 = length(_13575) - textureLod(tex10, _13811, 0.0).w;
                                            if (_13803 >= 0.0)
                                            {
                                                _13506 = _13573;
                                                _13507 = _13803;
                                            }
                                            else
                                            {
                                                _13505 = _13573;
                                            }
                                            _13508++;
                                            continue;
                                        }
                                        vec3 _13589 = _13514 + (_11967 * _13506);
                                        if (_13507 <= ((0.5 + ((length(_13589) * 12.0) / _13650)) + (_13506 - _13505)))
                                        {
                                            vec3 _13604 = _13514 + (_11967 * _13505);
                                            float _13866 = length(_13604) - textureLod(tex10, vec3(_13604.xzy), 0.0).w;
                                            float _13881 = length(_13589) - textureLod(tex10, vec3(_13589.xzy), 0.0).w;
                                            if (_13881 > _13866)
                                            {
                                                _13509 = max(_13505 + ((_13506 - _13505) * clamp((-_13866) / (_13881 - _13866), -1.0, 2.0)), 0.5 * _13506);
                                            }
                                            else
                                            {
                                                _13509 = _13506;
                                            }
                                            _13325 = _13514 + (_11967 * _13509);
                                            _13499 = true;
                                            _13500 = true;
                                            _13533_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _13501 = _13545;
                                    _13502 = _13739;
                                    break;
                                } while(false);
                                if (_13533_ladder_break)
                                {
                                    break;
                                }
                                _13503++;
                                continue;
                            }
                            if (_13499)
                            {
                                break;
                            }
                            _13499 = true;
                            _13500 = false;
                            break;
                        } while(false);
                        if (_13500)
                        {
                            vec3 _13355 = normalize(_13325);
                            _19788 = _13355;
                            _19775 = _13355;
                            _19776 = _19789;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _19789 = true;
                            vec3 _13889;
                            do
                            {
                                vec3 _13893 = _12223 - SceneWater_1.gWaterFarProbe.xyz;
                                float _13894 = dot(_13893, _11967);
                                float _13897 = dot(_13893, _13893) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_13897 >= 0.0)
                                {
                                    _13889 = _11967;
                                    break;
                                }
                                _13889 = normalize(_13893 + (_11967 * ((-_13894) + sqrt(max((_13894 * _13894) - _13897, 0.0)))));
                                break;
                            } while(false);
                            _19788 = _13889;
                        }
                        _19775 = _19788;
                        _19776 = _19789;
                        break;
                    } while(false);
                    vec3 _13917 = vec3(_19775.xzy);
                    float _13932 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _13934;
                    do
                    {
                        if (_19776)
                        {
                            _13934 = textureLod(tex14, _13917, _13932);
                            break;
                        }
                        _13934 = textureLod(tex10, _13917, _13932);
                        break;
                    } while(false);
                    vec3 _11968;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _13954 = vec2(max(_12531, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _19748 = _11967;
                        vec3 _19749 = _12000;
                        vec2 _19752 = _13954 * _13954;
                        vec3 _13961 = _12000 - (_11967 * dot(_12000, _11967));
                        float _13962 = length(_13961);
                        vec3 _13949;
                        if (_13962 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_11967.z) < 0.89999997615814208984375)
                            {
                                _13949 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _13949 = vec3(1.0, 0.0, 0.0);
                            }
                            _13949 = normalize(cross(cross(_11967, _13949), _11967));
                        }
                        else
                        {
                            _13949 = _13961 / vec3(_13962);
                        }
                        vec3 _13983 = cross(_11967, _13949);
                        int _11969 = 0;
                        _11968 = _13934.xyz;
                        vec3 _13993;
                        bool _13994;
                        vec3 _13995;
                        for (;;)
                        {
                            if (!(_11969 < 32))
                            {
                                break;
                            }
                            if (_11969 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _14000 = SceneWater_1.gWaterLights.data[_11969].xyz - _12223;
                                float _14001 = length(_14000);
                                if (_14001 < 0.00999999977648258209228515625)
                                {
                                    _13993 = vec3(0.0);
                                    break;
                                }
                                vec3 _14006 = _14000 / vec3(_14001);
                                float _14008 = dot(_14006, _19748);
                                float _14012 = clamp(dot(_14006, _19749) * 20.0, 0.0, 1.0);
                                if (_14008 < 0.001000000047497451305389404296875)
                                {
                                    _13994 = true;
                                }
                                else
                                {
                                    _13994 = _14012 <= 0.0;
                                }
                                if (_13994)
                                {
                                    _13993 = vec3(0.0);
                                    break;
                                }
                                float _14024 = atan(SceneWater_1.gWaterLights.data[_11969].w / max(_14001, 5.0));
                                float _14025 = _14024 * _14024;
                                vec2 _14028 = _19752 + vec2(_14025);
                                vec2 _14035 = vec2(dot(_14006, _13983), dot(_14006, _13949)) / vec2(_14008);
                                float _14036 = _14035.x;
                                float _14038 = _14028.x;
                                float _14041 = _14035.y;
                                float _14043 = _14028.y;
                                float _14045 = (1.0 + ((_14036 * _14036) / _14038)) + ((_14041 * _14041) / _14043);
                                vec3 _14056 = SceneWater_1.gWaterLightColors.data[_11969].xyz * ((_14025 * _14012) / (((((sqrt(_14038 * _14043) * _14045) * _14045) * _14008) * _14008) * _14008));
                                if (max(_14056.x, max(_14056.y, _14056.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _13993 = vec3(0.0);
                                    break;
                                }
                                vec3 _14065 = SceneWater_1.gWaterLights.data[_11969].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _14066 = length(_14065);
                                if (_14066 > 0.00999999977648258209228515625)
                                {
                                    _13995 = _14056 * clamp(((textureLod(tex10, vec3((_14065 / vec3(_14066)).xzy), 0.0).w - _14066) / max(SceneWater_1.gWaterLightColors.data[_11969].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _13995 = _14056;
                                }
                                _13993 = _13995;
                                break;
                            } while(false);
                            _11969++;
                            _11968 += _13993;
                            continue;
                        }
                    }
                    else
                    {
                        _11968 = _13934.xyz;
                    }
                    vec4 _14113;
                    do
                    {
                        if (_19812 <= 0.0)
                        {
                            _14113 = vec4(0.0);
                            break;
                        }
                        float _14130 = ((_12531 * SceneWater_1.gWaterSsr.fade.y) * _19811) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19810, 0.0500000007450580596923828125)));
                        vec3 _14114;
                        if (false)
                        {
                            float _14146 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _14155 = clamp(log2(max(max(_14130, _14130 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _14115 = 0;
                            _14114 = vec3(0.0);
                            vec3 _14412;
                            float _14567;
                            float _14584;
                            float _14601;
                            for (;;)
                            {
                                if (!(_14115 < 4))
                                {
                                    break;
                                }
                                vec2 _14176 = vec2(_19809.x, clamp(_19809.y + ((((float(_14115) + _12637) * 0.5) - 1.0) * _14130), SceneWater_1.gWaterSsr.viewport.y, _14146));
                                _14411 = false;
                                do
                                {
                                    float _14425 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19810, 0.0500000007450580596923828125)));
                                    vec2 _14428 = _14176 / SceneWater_1.gWaterSsr.target.xy;
                                    int _14413 = 0;
                                    float _14414 = _14155;
                                    float _14415 = 1.0;
                                    vec3 _14416 = vec3(0.0);
                                    vec2 _14430 = _14176 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_14413 < 8))
                                        {
                                            break;
                                        }
                                        if (_14414 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _14444 = _14414;
                                        vec4 _14445 = textureLod(tex11, _14428, _14444);
                                        float _14572 = (0.25 + (0.0500000007450580596923828125 * _19810)) + (exp2(_14444) * _14425);
                                        float _14574 = abs(_14445.w - _19810);
                                        if (_14574 < (2.0 * _14572))
                                        {
                                            _14567 = clamp(2.0 - (_14574 / _14572), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _14567 = 0.0;
                                        }
                                        float _14452 = _14415;
                                        float _14453 = _14567 * _14452;
                                        vec3 _14457 = _14416 + (_14445.xyz * _14453);
                                        float _14459 = _14452 - _14453;
                                        if (_14459 <= 0.001000000047497451305389404296875)
                                        {
                                            _14411 = true;
                                            _14412 = _14457;
                                            break;
                                        }
                                        _14413++;
                                        _14414 -= 1.0;
                                        _14415 = _14459;
                                        _14416 = _14457;
                                        continue;
                                    }
                                    if (_14411)
                                    {
                                        break;
                                    }
                                    vec4 _14474 = textureLod(tex11, _14428, 0.0);
                                    vec4 _14417 = _14474;
                                    float _14589 = (0.25 + (0.0500000007450580596923828125 * _19810)) + _14425;
                                    float _14591 = abs(_14474.w - _19810);
                                    if (_14591 < (2.0 * _14589))
                                    {
                                        _14584 = clamp(2.0 - (_14591 / _14589), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _14584 = 0.0;
                                    }
                                    if (_14584 < 1.0)
                                    {
                                        vec2 _14480 = floor(_14430);
                                        vec2 _14481 = _14430 - _14480;
                                        int _14418 = 0;
                                        vec3 _14420 = vec3(0.0);
                                        float _14419 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_14418 < 4))
                                            {
                                                break;
                                            }
                                            int _14490 = _14418;
                                            vec2 _14496 = vec2(float(_14490 & 1), float(_14490 >> 1));
                                            vec2 _14499 = (_14480 + _14496) + vec2(0.5);
                                            vec4 _14507 = texelFetch(tex11, ivec2(int(_14499.x), int(_14499.y)), 0);
                                            vec2 _14511 = mix(vec2(1.0) - _14481, _14481, _14496);
                                            float _14606 = (0.25 + (0.0500000007450580596923828125 * _19810)) + _14425;
                                            float _14608 = abs(_14507.w - _19810);
                                            if (_14608 < (2.0 * _14606))
                                            {
                                                _14601 = clamp(2.0 - (_14608 / _14606), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _14601 = 0.0;
                                            }
                                            float _14517 = (_14511.x * _14511.y) * _14601;
                                            _14418++;
                                            _14420 += (_14507.xyz * _14517);
                                            _14419 += _14517;
                                            continue;
                                        }
                                        if (_14419 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _14537 = _14417;
                                            vec3 _14540 = mix(_14420 / vec3(_14419), _14537.xyz, vec3(_14584));
                                            vec4 _20698 = _14537;
                                            _20698.x = _14540.x;
                                            _20698.y = _14540.y;
                                            _20698.z = _14540.z;
                                            _14417 = _20698;
                                        }
                                    }
                                    _14411 = true;
                                    _14412 = _14416 + (_14417.xyz * _14415);
                                    break;
                                } while(false);
                                _14115++;
                                _14114 += _14412;
                                continue;
                            }
                            _14114 *= vec3(0.25);
                        }
                        else
                        {
                            _14204 = false;
                            vec3 _14205;
                            do
                            {
                                float _14218 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19810, 0.0500000007450580596923828125)));
                                vec2 _14221 = _19809 / SceneWater_1.gWaterSsr.target.xy;
                                int _14206 = 0;
                                float _14207 = clamp(log2(max(_14130, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _14208 = 1.0;
                                vec3 _14209 = vec3(0.0);
                                vec2 _14223 = _19809 - vec2(0.5);
                                float _14360;
                                for (;;)
                                {
                                    if (!(_14206 < 8))
                                    {
                                        break;
                                    }
                                    if (_14207 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _14237 = _14207;
                                    vec4 _14238 = textureLod(tex11, _14221, _14237);
                                    float _14365 = (0.25 + (0.0500000007450580596923828125 * _19810)) + (exp2(_14237) * _14218);
                                    float _14367 = abs(_14238.w - _19810);
                                    if (_14367 < (2.0 * _14365))
                                    {
                                        _14360 = clamp(2.0 - (_14367 / _14365), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _14360 = 0.0;
                                    }
                                    float _14245 = _14208;
                                    float _14246 = _14360 * _14245;
                                    vec3 _14250 = _14209 + (_14238.xyz * _14246);
                                    float _14252 = _14245 - _14246;
                                    if (_14252 <= 0.001000000047497451305389404296875)
                                    {
                                        _14204 = true;
                                        _14205 = _14250;
                                        break;
                                    }
                                    _14206++;
                                    _14207 -= 1.0;
                                    _14208 = _14252;
                                    _14209 = _14250;
                                    continue;
                                }
                                if (_14204)
                                {
                                    break;
                                }
                                vec4 _14267 = textureLod(tex11, _14221, 0.0);
                                vec4 _14210 = _14267;
                                float _14382 = (0.25 + (0.0500000007450580596923828125 * _19810)) + _14218;
                                float _14384 = abs(_14267.w - _19810);
                                float _14377;
                                if (_14384 < (2.0 * _14382))
                                {
                                    _14377 = clamp(2.0 - (_14384 / _14382), 0.0, 1.0);
                                }
                                else
                                {
                                    _14377 = 0.0;
                                }
                                if (_14377 < 1.0)
                                {
                                    vec2 _14273 = floor(_14223);
                                    vec2 _14274 = _14223 - _14273;
                                    int _14211 = 0;
                                    vec3 _14213 = vec3(0.0);
                                    float _14212 = 0.0;
                                    float _14394;
                                    for (;;)
                                    {
                                        if (!(_14211 < 4))
                                        {
                                            break;
                                        }
                                        int _14283 = _14211;
                                        vec2 _14289 = vec2(float(_14283 & 1), float(_14283 >> 1));
                                        vec2 _14292 = (_14273 + _14289) + vec2(0.5);
                                        vec4 _14300 = texelFetch(tex11, ivec2(int(_14292.x), int(_14292.y)), 0);
                                        vec2 _14304 = mix(vec2(1.0) - _14274, _14274, _14289);
                                        float _14399 = (0.25 + (0.0500000007450580596923828125 * _19810)) + _14218;
                                        float _14401 = abs(_14300.w - _19810);
                                        if (_14401 < (2.0 * _14399))
                                        {
                                            _14394 = clamp(2.0 - (_14401 / _14399), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _14394 = 0.0;
                                        }
                                        float _14310 = (_14304.x * _14304.y) * _14394;
                                        _14211++;
                                        _14213 += (_14300.xyz * _14310);
                                        _14212 += _14310;
                                        continue;
                                    }
                                    if (_14212 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _14330 = _14210;
                                        vec3 _14333 = mix(_14213 / vec3(_14212), _14330.xyz, vec3(_14377));
                                        vec4 _20692 = _14330;
                                        _20692.x = _14333.x;
                                        _20692.y = _14333.y;
                                        _20692.z = _14333.z;
                                        _14210 = _20692;
                                    }
                                }
                                _14204 = true;
                                _14205 = _14209 + (_14210.xyz * _14208);
                                break;
                            } while(false);
                            _14114 = _14205;
                        }
                        _14113 = vec4(_14114, _19812);
                        break;
                    } while(false);
                    vec3 _14637;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _14637 = _14113.xyz * _14113.w;
                            break;
                        }
                        _14637 = mix(_11968, _14113.xyz, vec3(_14113.w));
                        break;
                    } while(false);
                    float _12131 = 1.0 - clamp(dot(_12021, _11992), 0.0, 1.0);
                    float _12132 = _12131 * _12131;
                    float _11970;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _11970 = 1.0;
                    }
                    else
                    {
                        _11970 = _5509.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _12132) * _12132) * _12131), SceneWater_1.gWaterParams.y);
                    }
                    _5510 = max(_14637 - vec3(1.0), vec3(0.0)) * _11970;
                    vec3 _14693 = clamp(_14637, vec3(0.0), vec3(1.0));
                    vec3 _14661 = _14693 * 12.9200000762939453125;
                    vec3 _14665 = (pow(_14693, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _14655;
                    if (_14693.x <= 0.003130800090730190277099609375)
                    {
                        _14655 = _14661.x;
                    }
                    else
                    {
                        _14655 = _14665.x;
                    }
                    float _14656;
                    if (_14693.y <= 0.003130800090730190277099609375)
                    {
                        _14656 = _14661.y;
                    }
                    else
                    {
                        _14656 = _14665.y;
                    }
                    float _14657;
                    if (_14693.z <= 0.003130800090730190277099609375)
                    {
                        _14657 = _14661.z;
                    }
                    else
                    {
                        _14657 = _14665.z;
                    }
                    _5509 = vec4(vec3(_14655, _14656, _14657), _11970);
                }
            }
        }
        break;
    } while(false);
    if (lit)
    {
        _5501 = _203;
    }
    else
    {
        _5501 = vDiffuse;
    }
    vec4 _14694;
    if (STAGES > 0)
    {
        int _14734 = S0_COLOR_ARG1 & 15;
        vec4 _14731;
        if (_14734 == 0)
        {
            _14731 = _5501;
        }
        else
        {
            if (_14734 == 2)
            {
                _14731 = _6010;
            }
            else
            {
                if (_14734 == 3)
                {
                    _14731 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14731 = _5501;
                }
            }
        }
        int _14751 = S0_COLOR_ARG2 & 15;
        vec4 _14748;
        if (_14751 == 0)
        {
            _14748 = _5501;
        }
        else
        {
            if (_14751 == 2)
            {
                _14748 = _6010;
            }
            else
            {
                if (_14751 == 3)
                {
                    _14748 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14748 = _5501;
                }
            }
        }
        vec4 _14765;
        if (S0_COLOR_OP == 2)
        {
            _14765 = _14731;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _14765 = _14748;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _14765 = _14731 * _14748;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _14765 = (_14731 * _14748) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _14765 = _14731 + _14748;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _14765 = mix(_14748, _14731, vec4(_6010.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _14765 = mix(_14748, _14731, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _14765 = mix(_14748, _14731, vec4(_5501.w));
                                    }
                                    else
                                    {
                                        _14765 = _5501;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _14817 = S0_ALPHA_ARG1 & 15;
        vec4 _14814;
        if (_14817 == 0)
        {
            _14814 = _5501;
        }
        else
        {
            if (_14817 == 2)
            {
                _14814 = _6010;
            }
            else
            {
                if (_14817 == 3)
                {
                    _14814 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14814 = _5501;
                }
            }
        }
        int _14834 = S0_ALPHA_ARG2 & 15;
        vec4 _14831;
        if (_14834 == 0)
        {
            _14831 = _5501;
        }
        else
        {
            if (_14834 == 2)
            {
                _14831 = _6010;
            }
            else
            {
                if (_14834 == 3)
                {
                    _14831 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14831 = _5501;
                }
            }
        }
        vec4 _14848;
        if (S0_ALPHA_OP == 2)
        {
            _14848 = _14814;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _14848 = _14831;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _14848 = _14814 * _14831;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _14848 = (_14814 * _14831) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _14848 = _14814 + _14831;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _14848 = mix(_14831, _14814, vec4(_6010.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _14848 = mix(_14831, _14814, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _14848 = mix(_14831, _14814, vec4(_5501.w));
                                    }
                                    else
                                    {
                                        _14848 = _5501;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14694 = vec4(_14765.xyz, _14848.w);
    }
    else
    {
        _14694 = _5501;
    }
    if (STAGES > 1)
    {
        int _14911 = S1_COLOR_ARG1 & 15;
        vec4 _14908;
        if (_14911 == 0)
        {
            _14908 = _5501;
        }
        else
        {
            if (_14911 == 2)
            {
                _14908 = _5507;
            }
            else
            {
                if (_14911 == 3)
                {
                    _14908 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14908 = _14694;
                }
            }
        }
        int _14928 = S1_COLOR_ARG2 & 15;
        vec4 _14925;
        if (_14928 == 0)
        {
            _14925 = _5501;
        }
        else
        {
            if (_14928 == 2)
            {
                _14925 = _5507;
            }
            else
            {
                if (_14928 == 3)
                {
                    _14925 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14925 = _14694;
                }
            }
        }
        vec4 _14942;
        if (S1_COLOR_OP == 2)
        {
            _14942 = _14908;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _14942 = _14925;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _14942 = _14908 * _14925;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _14942 = (_14908 * _14925) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _14942 = _14908 + _14925;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _14942 = mix(_14925, _14908, vec4(_5507.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _14942 = mix(_14925, _14908, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _14942 = mix(_14925, _14908, vec4(_14694.w));
                                    }
                                    else
                                    {
                                        _14942 = _14694;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _14994 = S1_ALPHA_ARG1 & 15;
        vec4 _14991;
        if (_14994 == 0)
        {
            _14991 = _5501;
        }
        else
        {
            if (_14994 == 2)
            {
                _14991 = _5507;
            }
            else
            {
                if (_14994 == 3)
                {
                    _14991 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14991 = _14694;
                }
            }
        }
        int _15011 = S1_ALPHA_ARG2 & 15;
        vec4 _15008;
        if (_15011 == 0)
        {
            _15008 = _5501;
        }
        else
        {
            if (_15011 == 2)
            {
                _15008 = _5507;
            }
            else
            {
                if (_15011 == 3)
                {
                    _15008 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15008 = _14694;
                }
            }
        }
        vec4 _15025;
        if (S1_ALPHA_OP == 2)
        {
            _15025 = _14991;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _15025 = _15008;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _15025 = _14991 * _15008;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _15025 = (_14991 * _15008) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _15025 = _14991 + _15008;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _15025 = mix(_15008, _14991, vec4(_5507.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _15025 = mix(_15008, _14991, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _15025 = mix(_15008, _14991, vec4(_14694.w));
                                    }
                                    else
                                    {
                                        _15025 = _14694;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14694 = vec4(_14942.xyz, _15025.w);
    }
    if (STAGES > 2)
    {
        int _15088 = S2_COLOR_ARG1 & 15;
        vec4 _15085;
        if (_15088 == 0)
        {
            _15085 = _5501;
        }
        else
        {
            if (_15088 == 2)
            {
                _15085 = _5508;
            }
            else
            {
                if (_15088 == 3)
                {
                    _15085 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15085 = _14694;
                }
            }
        }
        int _15105 = S2_COLOR_ARG2 & 15;
        vec4 _15102;
        if (_15105 == 0)
        {
            _15102 = _5501;
        }
        else
        {
            if (_15105 == 2)
            {
                _15102 = _5508;
            }
            else
            {
                if (_15105 == 3)
                {
                    _15102 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15102 = _14694;
                }
            }
        }
        vec4 _15119;
        if (S2_COLOR_OP == 2)
        {
            _15119 = _15085;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _15119 = _15102;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _15119 = _15085 * _15102;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _15119 = (_15085 * _15102) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _15119 = _15085 + _15102;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _15119 = mix(_15102, _15085, vec4(_5508.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _15119 = mix(_15102, _15085, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _15119 = mix(_15102, _15085, vec4(_14694.w));
                                    }
                                    else
                                    {
                                        _15119 = _14694;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15171 = S2_ALPHA_ARG1 & 15;
        vec4 _15168;
        if (_15171 == 0)
        {
            _15168 = _5501;
        }
        else
        {
            if (_15171 == 2)
            {
                _15168 = _5508;
            }
            else
            {
                if (_15171 == 3)
                {
                    _15168 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15168 = _14694;
                }
            }
        }
        int _15188 = S2_ALPHA_ARG2 & 15;
        vec4 _15185;
        if (_15188 == 0)
        {
            _15185 = _5501;
        }
        else
        {
            if (_15188 == 2)
            {
                _15185 = _5508;
            }
            else
            {
                if (_15188 == 3)
                {
                    _15185 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15185 = _14694;
                }
            }
        }
        vec4 _15202;
        if (S2_ALPHA_OP == 2)
        {
            _15202 = _15168;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _15202 = _15185;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _15202 = _15168 * _15185;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _15202 = (_15168 * _15185) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _15202 = _15168 + _15185;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _15202 = mix(_15185, _15168, vec4(_5508.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _15202 = mix(_15185, _15168, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _15202 = mix(_15185, _15168, vec4(_14694.w));
                                    }
                                    else
                                    {
                                        _15202 = _14694;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14694 = vec4(_15119.xyz, _15202.w);
    }
    if (STAGES > 3)
    {
        int _15265 = S3_COLOR_ARG1 & 15;
        vec4 _15262;
        if (_15265 == 0)
        {
            _15262 = _5501;
        }
        else
        {
            if (_15265 == 2)
            {
                _15262 = _5509;
            }
            else
            {
                if (_15265 == 3)
                {
                    _15262 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15262 = _14694;
                }
            }
        }
        int _15282 = S3_COLOR_ARG2 & 15;
        vec4 _15279;
        if (_15282 == 0)
        {
            _15279 = _5501;
        }
        else
        {
            if (_15282 == 2)
            {
                _15279 = _5509;
            }
            else
            {
                if (_15282 == 3)
                {
                    _15279 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15279 = _14694;
                }
            }
        }
        vec4 _15296;
        if (S3_COLOR_OP == 2)
        {
            _15296 = _15262;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _15296 = _15279;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _15296 = _15262 * _15279;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _15296 = (_15262 * _15279) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _15296 = _15262 + _15279;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _15296 = mix(_15279, _15262, vec4(_5509.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _15296 = mix(_15279, _15262, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _15296 = mix(_15279, _15262, vec4(_14694.w));
                                    }
                                    else
                                    {
                                        _15296 = _14694;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15348 = S3_ALPHA_ARG1 & 15;
        vec4 _15345;
        if (_15348 == 0)
        {
            _15345 = _5501;
        }
        else
        {
            if (_15348 == 2)
            {
                _15345 = _5509;
            }
            else
            {
                if (_15348 == 3)
                {
                    _15345 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15345 = _14694;
                }
            }
        }
        int _15365 = S3_ALPHA_ARG2 & 15;
        vec4 _15362;
        if (_15365 == 0)
        {
            _15362 = _5501;
        }
        else
        {
            if (_15365 == 2)
            {
                _15362 = _5509;
            }
            else
            {
                if (_15365 == 3)
                {
                    _15362 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15362 = _14694;
                }
            }
        }
        vec4 _15379;
        if (S3_ALPHA_OP == 2)
        {
            _15379 = _15345;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _15379 = _15362;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _15379 = _15345 * _15362;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _15379 = (_15345 * _15362) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _15379 = _15345 + _15362;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _15379 = mix(_15362, _15345, vec4(_5509.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _15379 = mix(_15362, _15345, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _15379 = mix(_15362, _15345, vec4(_14694.w));
                                    }
                                    else
                                    {
                                        _15379 = _14694;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14694 = vec4(_15296.xyz, _15379.w);
    }
    vec4 _20485 = _14694;
    vec4 _20486 = _14694;
    vec4 _20487 = _14694;
    vec3 _20488 = _5510;
    if (lit)
    {
        vec4 _5699 = vec4(0.0, 0.0, 0.0, _5453);
        vec4 _15428;
        if (STAGES > 0)
        {
            int _15468 = S0_COLOR_ARG1 & 15;
            vec4 _15465;
            if (_15468 == 0)
            {
                _15465 = _5699;
            }
            else
            {
                if (_15468 == 2)
                {
                    _15465 = _6010;
                }
                else
                {
                    if (_15468 == 3)
                    {
                        _15465 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15465 = _5699;
                    }
                }
            }
            int _15485 = S0_COLOR_ARG2 & 15;
            vec4 _15482;
            if (_15485 == 0)
            {
                _15482 = _5699;
            }
            else
            {
                if (_15485 == 2)
                {
                    _15482 = _6010;
                }
                else
                {
                    if (_15485 == 3)
                    {
                        _15482 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15482 = _5699;
                    }
                }
            }
            vec4 _15499;
            if (S0_COLOR_OP == 2)
            {
                _15499 = _15465;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _15499 = _15482;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _15499 = _15465 * _15482;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _15499 = (_15465 * _15482) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _15499 = _15465 + _15482;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _15499 = mix(_15482, _15465, vec4(_6010.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _15499 = mix(_15482, _15465, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _15499 = mix(_15482, _15465, vec4(_5453));
                                        }
                                        else
                                        {
                                            _15499 = _5699;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15551 = S0_ALPHA_ARG1 & 15;
            vec4 _15548;
            if (_15551 == 0)
            {
                _15548 = _5699;
            }
            else
            {
                if (_15551 == 2)
                {
                    _15548 = _6010;
                }
                else
                {
                    if (_15551 == 3)
                    {
                        _15548 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15548 = _5699;
                    }
                }
            }
            int _15568 = S0_ALPHA_ARG2 & 15;
            vec4 _15565;
            if (_15568 == 0)
            {
                _15565 = _5699;
            }
            else
            {
                if (_15568 == 2)
                {
                    _15565 = _6010;
                }
                else
                {
                    if (_15568 == 3)
                    {
                        _15565 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15565 = _5699;
                    }
                }
            }
            vec4 _15582;
            if (S0_ALPHA_OP == 2)
            {
                _15582 = _15548;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _15582 = _15565;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _15582 = _15548 * _15565;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _15582 = (_15548 * _15565) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _15582 = _15548 + _15565;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _15582 = mix(_15565, _15548, vec4(_6010.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _15582 = mix(_15565, _15548, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _15582 = mix(_15565, _15548, vec4(_5453));
                                        }
                                        else
                                        {
                                            _15582 = _5699;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15428 = vec4(_15499.xyz, _15582.w);
        }
        else
        {
            _15428 = _5699;
        }
        if (STAGES > 1)
        {
            int _15645 = S1_COLOR_ARG1 & 15;
            vec4 _15642;
            if (_15645 == 0)
            {
                _15642 = _5699;
            }
            else
            {
                if (_15645 == 2)
                {
                    _15642 = _5507;
                }
                else
                {
                    if (_15645 == 3)
                    {
                        _15642 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15642 = _15428;
                    }
                }
            }
            int _15662 = S1_COLOR_ARG2 & 15;
            vec4 _15659;
            if (_15662 == 0)
            {
                _15659 = _5699;
            }
            else
            {
                if (_15662 == 2)
                {
                    _15659 = _5507;
                }
                else
                {
                    if (_15662 == 3)
                    {
                        _15659 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15659 = _15428;
                    }
                }
            }
            vec4 _15676;
            if (S1_COLOR_OP == 2)
            {
                _15676 = _15642;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _15676 = _15659;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _15676 = _15642 * _15659;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _15676 = (_15642 * _15659) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _15676 = _15642 + _15659;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _15676 = mix(_15659, _15642, vec4(_5507.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _15676 = mix(_15659, _15642, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _15676 = mix(_15659, _15642, vec4(_15428.w));
                                        }
                                        else
                                        {
                                            _15676 = _15428;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15728 = S1_ALPHA_ARG1 & 15;
            vec4 _15725;
            if (_15728 == 0)
            {
                _15725 = _5699;
            }
            else
            {
                if (_15728 == 2)
                {
                    _15725 = _5507;
                }
                else
                {
                    if (_15728 == 3)
                    {
                        _15725 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15725 = _15428;
                    }
                }
            }
            int _15745 = S1_ALPHA_ARG2 & 15;
            vec4 _15742;
            if (_15745 == 0)
            {
                _15742 = _5699;
            }
            else
            {
                if (_15745 == 2)
                {
                    _15742 = _5507;
                }
                else
                {
                    if (_15745 == 3)
                    {
                        _15742 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15742 = _15428;
                    }
                }
            }
            vec4 _15759;
            if (S1_ALPHA_OP == 2)
            {
                _15759 = _15725;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _15759 = _15742;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _15759 = _15725 * _15742;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _15759 = (_15725 * _15742) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _15759 = _15725 + _15742;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _15759 = mix(_15742, _15725, vec4(_5507.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _15759 = mix(_15742, _15725, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _15759 = mix(_15742, _15725, vec4(_15428.w));
                                        }
                                        else
                                        {
                                            _15759 = _15428;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15428 = vec4(_15676.xyz, _15759.w);
        }
        if (STAGES > 2)
        {
            int _15822 = S2_COLOR_ARG1 & 15;
            vec4 _15819;
            if (_15822 == 0)
            {
                _15819 = _5699;
            }
            else
            {
                if (_15822 == 2)
                {
                    _15819 = _5508;
                }
                else
                {
                    if (_15822 == 3)
                    {
                        _15819 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15819 = _15428;
                    }
                }
            }
            int _15839 = S2_COLOR_ARG2 & 15;
            vec4 _15836;
            if (_15839 == 0)
            {
                _15836 = _5699;
            }
            else
            {
                if (_15839 == 2)
                {
                    _15836 = _5508;
                }
                else
                {
                    if (_15839 == 3)
                    {
                        _15836 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15836 = _15428;
                    }
                }
            }
            vec4 _15853;
            if (S2_COLOR_OP == 2)
            {
                _15853 = _15819;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _15853 = _15836;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _15853 = _15819 * _15836;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _15853 = (_15819 * _15836) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _15853 = _15819 + _15836;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _15853 = mix(_15836, _15819, vec4(_5508.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _15853 = mix(_15836, _15819, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _15853 = mix(_15836, _15819, vec4(_15428.w));
                                        }
                                        else
                                        {
                                            _15853 = _15428;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15905 = S2_ALPHA_ARG1 & 15;
            vec4 _15902;
            if (_15905 == 0)
            {
                _15902 = _5699;
            }
            else
            {
                if (_15905 == 2)
                {
                    _15902 = _5508;
                }
                else
                {
                    if (_15905 == 3)
                    {
                        _15902 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15902 = _15428;
                    }
                }
            }
            int _15922 = S2_ALPHA_ARG2 & 15;
            vec4 _15919;
            if (_15922 == 0)
            {
                _15919 = _5699;
            }
            else
            {
                if (_15922 == 2)
                {
                    _15919 = _5508;
                }
                else
                {
                    if (_15922 == 3)
                    {
                        _15919 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15919 = _15428;
                    }
                }
            }
            vec4 _15936;
            if (S2_ALPHA_OP == 2)
            {
                _15936 = _15902;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _15936 = _15919;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _15936 = _15902 * _15919;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _15936 = (_15902 * _15919) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _15936 = _15902 + _15919;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _15936 = mix(_15919, _15902, vec4(_5508.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _15936 = mix(_15919, _15902, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _15936 = mix(_15919, _15902, vec4(_15428.w));
                                        }
                                        else
                                        {
                                            _15936 = _15428;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15428 = vec4(_15853.xyz, _15936.w);
        }
        if (STAGES > 3)
        {
            int _15999 = S3_COLOR_ARG1 & 15;
            vec4 _15996;
            if (_15999 == 0)
            {
                _15996 = _5699;
            }
            else
            {
                if (_15999 == 2)
                {
                    _15996 = _5509;
                }
                else
                {
                    if (_15999 == 3)
                    {
                        _15996 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15996 = _15428;
                    }
                }
            }
            int _16016 = S3_COLOR_ARG2 & 15;
            vec4 _16013;
            if (_16016 == 0)
            {
                _16013 = _5699;
            }
            else
            {
                if (_16016 == 2)
                {
                    _16013 = _5509;
                }
                else
                {
                    if (_16016 == 3)
                    {
                        _16013 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16013 = _15428;
                    }
                }
            }
            vec4 _16030;
            if (S3_COLOR_OP == 2)
            {
                _16030 = _15996;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _16030 = _16013;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _16030 = _15996 * _16013;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _16030 = (_15996 * _16013) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _16030 = _15996 + _16013;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _16030 = mix(_16013, _15996, vec4(_5509.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _16030 = mix(_16013, _15996, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _16030 = mix(_16013, _15996, vec4(_15428.w));
                                        }
                                        else
                                        {
                                            _16030 = _15428;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16082 = S3_ALPHA_ARG1 & 15;
            vec4 _16079;
            if (_16082 == 0)
            {
                _16079 = _5699;
            }
            else
            {
                if (_16082 == 2)
                {
                    _16079 = _5509;
                }
                else
                {
                    if (_16082 == 3)
                    {
                        _16079 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16079 = _15428;
                    }
                }
            }
            int _16099 = S3_ALPHA_ARG2 & 15;
            vec4 _16096;
            if (_16099 == 0)
            {
                _16096 = _5699;
            }
            else
            {
                if (_16099 == 2)
                {
                    _16096 = _5509;
                }
                else
                {
                    if (_16099 == 3)
                    {
                        _16096 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16096 = _15428;
                    }
                }
            }
            vec4 _16113;
            if (S3_ALPHA_OP == 2)
            {
                _16113 = _16079;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _16113 = _16096;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _16113 = _16079 * _16096;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _16113 = (_16079 * _16096) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _16113 = _16079 + _16096;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _16113 = mix(_16096, _16079, vec4(_5509.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _16113 = mix(_16096, _16079, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _16113 = mix(_16096, _16079, vec4(_15428.w));
                                        }
                                        else
                                        {
                                            _16113 = _15428;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15428 = vec4(_16030.xyz, _16113.w);
        }
        _20486 = _15428;
        vec4 _16163;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _16163 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _5453);
                break;
            }
            _16163 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _5453);
            break;
        } while(false);
        vec4 _16207;
        if (STAGES > 0)
        {
            int _16247 = S0_COLOR_ARG1 & 15;
            vec4 _16244;
            if (_16247 == 0)
            {
                _16244 = _16163;
            }
            else
            {
                if (_16247 == 2)
                {
                    _16244 = _6010;
                }
                else
                {
                    if (_16247 == 3)
                    {
                        _16244 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16244 = _16163;
                    }
                }
            }
            int _16264 = S0_COLOR_ARG2 & 15;
            vec4 _16261;
            if (_16264 == 0)
            {
                _16261 = _16163;
            }
            else
            {
                if (_16264 == 2)
                {
                    _16261 = _6010;
                }
                else
                {
                    if (_16264 == 3)
                    {
                        _16261 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16261 = _16163;
                    }
                }
            }
            vec4 _16278;
            if (S0_COLOR_OP == 2)
            {
                _16278 = _16244;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _16278 = _16261;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _16278 = _16244 * _16261;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _16278 = (_16244 * _16261) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _16278 = _16244 + _16261;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _16278 = mix(_16261, _16244, vec4(_6010.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _16278 = mix(_16261, _16244, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _16278 = mix(_16261, _16244, vec4(_16163.w));
                                        }
                                        else
                                        {
                                            _16278 = _16163;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16330 = S0_ALPHA_ARG1 & 15;
            vec4 _16327;
            if (_16330 == 0)
            {
                _16327 = _16163;
            }
            else
            {
                if (_16330 == 2)
                {
                    _16327 = _6010;
                }
                else
                {
                    if (_16330 == 3)
                    {
                        _16327 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16327 = _16163;
                    }
                }
            }
            int _16347 = S0_ALPHA_ARG2 & 15;
            vec4 _16344;
            if (_16347 == 0)
            {
                _16344 = _16163;
            }
            else
            {
                if (_16347 == 2)
                {
                    _16344 = _6010;
                }
                else
                {
                    if (_16347 == 3)
                    {
                        _16344 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16344 = _16163;
                    }
                }
            }
            vec4 _16361;
            if (S0_ALPHA_OP == 2)
            {
                _16361 = _16327;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _16361 = _16344;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _16361 = _16327 * _16344;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _16361 = (_16327 * _16344) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _16361 = _16327 + _16344;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _16361 = mix(_16344, _16327, vec4(_6010.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _16361 = mix(_16344, _16327, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _16361 = mix(_16344, _16327, vec4(_16163.w));
                                        }
                                        else
                                        {
                                            _16361 = _16163;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16207 = vec4(_16278.xyz, _16361.w);
        }
        else
        {
            _16207 = _16163;
        }
        if (STAGES > 1)
        {
            int _16424 = S1_COLOR_ARG1 & 15;
            vec4 _16421;
            if (_16424 == 0)
            {
                _16421 = _16163;
            }
            else
            {
                if (_16424 == 2)
                {
                    _16421 = _5507;
                }
                else
                {
                    if (_16424 == 3)
                    {
                        _16421 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16421 = _16207;
                    }
                }
            }
            int _16441 = S1_COLOR_ARG2 & 15;
            vec4 _16438;
            if (_16441 == 0)
            {
                _16438 = _16163;
            }
            else
            {
                if (_16441 == 2)
                {
                    _16438 = _5507;
                }
                else
                {
                    if (_16441 == 3)
                    {
                        _16438 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16438 = _16207;
                    }
                }
            }
            vec4 _16455;
            if (S1_COLOR_OP == 2)
            {
                _16455 = _16421;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _16455 = _16438;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _16455 = _16421 * _16438;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _16455 = (_16421 * _16438) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _16455 = _16421 + _16438;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _16455 = mix(_16438, _16421, vec4(_5507.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _16455 = mix(_16438, _16421, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _16455 = mix(_16438, _16421, vec4(_16207.w));
                                        }
                                        else
                                        {
                                            _16455 = _16207;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16507 = S1_ALPHA_ARG1 & 15;
            vec4 _16504;
            if (_16507 == 0)
            {
                _16504 = _16163;
            }
            else
            {
                if (_16507 == 2)
                {
                    _16504 = _5507;
                }
                else
                {
                    if (_16507 == 3)
                    {
                        _16504 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16504 = _16207;
                    }
                }
            }
            int _16524 = S1_ALPHA_ARG2 & 15;
            vec4 _16521;
            if (_16524 == 0)
            {
                _16521 = _16163;
            }
            else
            {
                if (_16524 == 2)
                {
                    _16521 = _5507;
                }
                else
                {
                    if (_16524 == 3)
                    {
                        _16521 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16521 = _16207;
                    }
                }
            }
            vec4 _16538;
            if (S1_ALPHA_OP == 2)
            {
                _16538 = _16504;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _16538 = _16521;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _16538 = _16504 * _16521;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _16538 = (_16504 * _16521) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _16538 = _16504 + _16521;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _16538 = mix(_16521, _16504, vec4(_5507.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _16538 = mix(_16521, _16504, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _16538 = mix(_16521, _16504, vec4(_16207.w));
                                        }
                                        else
                                        {
                                            _16538 = _16207;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16207 = vec4(_16455.xyz, _16538.w);
        }
        if (STAGES > 2)
        {
            int _16601 = S2_COLOR_ARG1 & 15;
            vec4 _16598;
            if (_16601 == 0)
            {
                _16598 = _16163;
            }
            else
            {
                if (_16601 == 2)
                {
                    _16598 = _5508;
                }
                else
                {
                    if (_16601 == 3)
                    {
                        _16598 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16598 = _16207;
                    }
                }
            }
            int _16618 = S2_COLOR_ARG2 & 15;
            vec4 _16615;
            if (_16618 == 0)
            {
                _16615 = _16163;
            }
            else
            {
                if (_16618 == 2)
                {
                    _16615 = _5508;
                }
                else
                {
                    if (_16618 == 3)
                    {
                        _16615 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16615 = _16207;
                    }
                }
            }
            vec4 _16632;
            if (S2_COLOR_OP == 2)
            {
                _16632 = _16598;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _16632 = _16615;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _16632 = _16598 * _16615;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _16632 = (_16598 * _16615) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _16632 = _16598 + _16615;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _16632 = mix(_16615, _16598, vec4(_5508.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _16632 = mix(_16615, _16598, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _16632 = mix(_16615, _16598, vec4(_16207.w));
                                        }
                                        else
                                        {
                                            _16632 = _16207;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16684 = S2_ALPHA_ARG1 & 15;
            vec4 _16681;
            if (_16684 == 0)
            {
                _16681 = _16163;
            }
            else
            {
                if (_16684 == 2)
                {
                    _16681 = _5508;
                }
                else
                {
                    if (_16684 == 3)
                    {
                        _16681 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16681 = _16207;
                    }
                }
            }
            int _16701 = S2_ALPHA_ARG2 & 15;
            vec4 _16698;
            if (_16701 == 0)
            {
                _16698 = _16163;
            }
            else
            {
                if (_16701 == 2)
                {
                    _16698 = _5508;
                }
                else
                {
                    if (_16701 == 3)
                    {
                        _16698 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16698 = _16207;
                    }
                }
            }
            vec4 _16715;
            if (S2_ALPHA_OP == 2)
            {
                _16715 = _16681;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _16715 = _16698;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _16715 = _16681 * _16698;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _16715 = (_16681 * _16698) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _16715 = _16681 + _16698;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _16715 = mix(_16698, _16681, vec4(_5508.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _16715 = mix(_16698, _16681, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _16715 = mix(_16698, _16681, vec4(_16207.w));
                                        }
                                        else
                                        {
                                            _16715 = _16207;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16207 = vec4(_16632.xyz, _16715.w);
        }
        if (STAGES > 3)
        {
            int _16778 = S3_COLOR_ARG1 & 15;
            vec4 _16775;
            if (_16778 == 0)
            {
                _16775 = _16163;
            }
            else
            {
                if (_16778 == 2)
                {
                    _16775 = _5509;
                }
                else
                {
                    if (_16778 == 3)
                    {
                        _16775 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16775 = _16207;
                    }
                }
            }
            int _16795 = S3_COLOR_ARG2 & 15;
            vec4 _16792;
            if (_16795 == 0)
            {
                _16792 = _16163;
            }
            else
            {
                if (_16795 == 2)
                {
                    _16792 = _5509;
                }
                else
                {
                    if (_16795 == 3)
                    {
                        _16792 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16792 = _16207;
                    }
                }
            }
            vec4 _16809;
            if (S3_COLOR_OP == 2)
            {
                _16809 = _16775;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _16809 = _16792;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _16809 = _16775 * _16792;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _16809 = (_16775 * _16792) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _16809 = _16775 + _16792;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _16809 = mix(_16792, _16775, vec4(_5509.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _16809 = mix(_16792, _16775, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _16809 = mix(_16792, _16775, vec4(_16207.w));
                                        }
                                        else
                                        {
                                            _16809 = _16207;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16861 = S3_ALPHA_ARG1 & 15;
            vec4 _16858;
            if (_16861 == 0)
            {
                _16858 = _16163;
            }
            else
            {
                if (_16861 == 2)
                {
                    _16858 = _5509;
                }
                else
                {
                    if (_16861 == 3)
                    {
                        _16858 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16858 = _16207;
                    }
                }
            }
            int _16878 = S3_ALPHA_ARG2 & 15;
            vec4 _16875;
            if (_16878 == 0)
            {
                _16875 = _16163;
            }
            else
            {
                if (_16878 == 2)
                {
                    _16875 = _5509;
                }
                else
                {
                    if (_16878 == 3)
                    {
                        _16875 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16875 = _16207;
                    }
                }
            }
            vec4 _16892;
            if (S3_ALPHA_OP == 2)
            {
                _16892 = _16858;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _16892 = _16875;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _16892 = _16858 * _16875;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _16892 = (_16858 * _16875) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _16892 = _16858 + _16875;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _16892 = mix(_16875, _16858, vec4(_5509.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _16892 = mix(_16875, _16858, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _16892 = mix(_16875, _16858, vec4(_16207.w));
                                        }
                                        else
                                        {
                                            _16892 = _16207;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16207 = vec4(_16809.xyz, _16892.w);
        }
        _20487 = _16207;
    }
    if (ALPHA_TEST != 0)
    {
        if (_20485.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _20494 = _20485;
    vec4 _20495 = _20486;
    vec4 _20496 = _20487;
    vec3 _20497 = _20488;
    vec4 _16942;
    do
    {
        float _17163;
        if (vView.w != 0.0)
        {
            _17163 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _17163 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _17188 = clamp(_20494.xyz, vec3(0.0), vec3(1.0));
            vec3 _16965 = _17188 * clamp(_20494.w, 0.0, 1.0);
            vec3 _17194 = abs(_16965);
            vec3 _17196 = _17194 * vec3(0.077399380505084991455078125);
            vec3 _17201 = pow((_17194 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17189;
            if (_17194.x <= 0.040449999272823333740234375)
            {
                _17189 = _17196.x;
            }
            else
            {
                _17189 = _17201.x;
            }
            float _17190;
            if (_17194.y <= 0.040449999272823333740234375)
            {
                _17190 = _17196.y;
            }
            else
            {
                _17190 = _17201.y;
            }
            float _17191;
            if (_17194.z <= 0.040449999272823333740234375)
            {
                _17191 = _17196.z;
            }
            else
            {
                _17191 = _17201.z;
            }
            vec3 _17236 = abs(_17188);
            vec3 _17238 = _17236 * vec3(0.077399380505084991455078125);
            vec3 _17243 = pow((_17236 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17231;
            if (_17236.x <= 0.040449999272823333740234375)
            {
                _17231 = _17238.x;
            }
            else
            {
                _17231 = _17243.x;
            }
            float _17232;
            if (_17236.y <= 0.040449999272823333740234375)
            {
                _17232 = _17238.y;
            }
            else
            {
                _17232 = _17243.y;
            }
            float _17233;
            if (_17236.z <= 0.040449999272823333740234375)
            {
                _17233 = _17238.z;
            }
            else
            {
                _17233 = _17243.z;
            }
            _16942 = vec4(min((vec3(ivec3(sign(_16965))) * vec3(_17189, _17190, _17191)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_17188))) * vec3(_17231, _17232, _17233)) * _17163, 1.0);
            break;
        }
        vec3 _17275 = clamp(_20494.xyz, vec3(0.0), vec3(1.0));
        vec3 _17281 = abs(_17275);
        vec3 _17283 = _17281 * vec3(0.077399380505084991455078125);
        vec3 _17288 = pow((_17281 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _17276;
        if (_17281.x <= 0.040449999272823333740234375)
        {
            _17276 = _17283.x;
        }
        else
        {
            _17276 = _17288.x;
        }
        float _17277;
        if (_17281.y <= 0.040449999272823333740234375)
        {
            _17277 = _17283.y;
        }
        else
        {
            _17277 = _17288.y;
        }
        float _17278;
        if (_17281.z <= 0.040449999272823333740234375)
        {
            _17278 = _17283.z;
        }
        else
        {
            _17278 = _17288.z;
        }
        vec3 _17317 = vec3(ivec3(sign(_17275))) * vec3(_17276, _17277, _17278);
        vec3 _16943;
        if ((SceneObject_1.gObjectFlags.x & 262144) != 0)
        {
            vec3 _16996 = SceneLights_1.gInterior.xyz + (SceneLights_1.gInteriorSun.xyz * texelFetch(tex4, ivec2(0), 0).x);
            if ((SceneObject_1.gObjectFlags.x & 2) != 0)
            {
                vec3 _17365 = clamp(_20496.xyz, vec3(0.0), vec3(1.0));
                vec3 _17371 = abs(_17365);
                vec3 _17373 = _17371 * vec3(0.077399380505084991455078125);
                vec3 _17378 = pow((_17371 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _17366;
                if (_17371.x <= 0.040449999272823333740234375)
                {
                    _17366 = _17373.x;
                }
                else
                {
                    _17366 = _17378.x;
                }
                float _17367;
                if (_17371.y <= 0.040449999272823333740234375)
                {
                    _17367 = _17373.y;
                }
                else
                {
                    _17367 = _17378.y;
                }
                float _17368;
                if (_17371.z <= 0.040449999272823333740234375)
                {
                    _17368 = _17373.z;
                }
                else
                {
                    _17368 = _17378.z;
                }
                vec3 _17410 = clamp(_20495.xyz, vec3(0.0), vec3(1.0));
                vec3 _17416 = abs(_17410);
                vec3 _17418 = _17416 * vec3(0.077399380505084991455078125);
                vec3 _17423 = pow((_17416 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _17411;
                if (_17416.x <= 0.040449999272823333740234375)
                {
                    _17411 = _17418.x;
                }
                else
                {
                    _17411 = _17423.x;
                }
                float _17412;
                if (_17416.y <= 0.040449999272823333740234375)
                {
                    _17412 = _17418.y;
                }
                else
                {
                    _17412 = _17423.y;
                }
                float _17413;
                if (_17416.z <= 0.040449999272823333740234375)
                {
                    _17413 = _17418.z;
                }
                else
                {
                    _17413 = _17423.z;
                }
                _16943 = ((vec3(ivec3(sign(_17365))) * vec3(_17366, _17367, _17368)) * SceneLights_1.gInterior.w) + (max(_17317 - (vec3(ivec3(sign(_17410))) * vec3(_17411, _17412, _17413)), vec3(0.0)) * _16996);
            }
            else
            {
                vec3 _17320 = clamp(SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0));
                vec3 _17326 = abs(_17320);
                vec3 _17328 = _17326 * vec3(0.077399380505084991455078125);
                vec3 _17333 = pow((_17326 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _17321;
                if (_17326.x <= 0.040449999272823333740234375)
                {
                    _17321 = _17328.x;
                }
                else
                {
                    _17321 = _17333.x;
                }
                float _17322;
                if (_17326.y <= 0.040449999272823333740234375)
                {
                    _17322 = _17328.y;
                }
                else
                {
                    _17322 = _17333.y;
                }
                float _17323;
                if (_17326.z <= 0.040449999272823333740234375)
                {
                    _17323 = _17328.z;
                }
                else
                {
                    _17323 = _17333.z;
                }
                _16943 = _17317 * (((vec3(ivec3(sign(_17320))) * vec3(_17321, _17322, _17323)) * SceneLights_1.gInterior.w) + _16996);
            }
            vec3 _17458 = abs(SceneEnvironment_1.gFogColor.xyz);
            vec3 _17460 = _17458 * vec3(0.077399380505084991455078125);
            vec3 _17465 = pow((_17458 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17453;
            if (_17458.x <= 0.040449999272823333740234375)
            {
                _17453 = _17460.x;
            }
            else
            {
                _17453 = _17465.x;
            }
            float _17454;
            if (_17458.y <= 0.040449999272823333740234375)
            {
                _17454 = _17460.y;
            }
            else
            {
                _17454 = _17465.y;
            }
            float _17455;
            if (_17458.z <= 0.040449999272823333740234375)
            {
                _17455 = _17460.z;
            }
            else
            {
                _17455 = _17465.z;
            }
            _16942 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_17453, _17454, _17455), _16943, vec3(_17163)), _20494.w);
            break;
        }
        vec3 _16944;
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _17497 = clamp(_20495.xyz, vec3(0.0), vec3(1.0));
            vec3 _17503 = abs(_17497);
            vec3 _17505 = _17503 * vec3(0.077399380505084991455078125);
            vec3 _17510 = pow((_17503 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17498;
            if (_17503.x <= 0.040449999272823333740234375)
            {
                _17498 = _17505.x;
            }
            else
            {
                _17498 = _17510.x;
            }
            float _17499;
            if (_17503.y <= 0.040449999272823333740234375)
            {
                _17499 = _17505.y;
            }
            else
            {
                _17499 = _17510.y;
            }
            float _17500;
            if (_17503.z <= 0.040449999272823333740234375)
            {
                _17500 = _17505.z;
            }
            else
            {
                _17500 = _17510.z;
            }
            vec3 _17539 = vec3(ivec3(sign(_17497))) * vec3(_17498, _17499, _17500);
            vec3 _17050 = normalize(-vView.xyz);
            float _17054 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _16945 = vec3(0.0);
            vec3 _16946 = vec3(0.0);
            vec3 _17062 = (vView.xyz * SceneLights_1.gLateParams.z) + (_5417 * SceneLights_1.gLateParams.w);
            float _16947 = 1.0;
            int _16948 = 0;
            vec3 _17542 = clamp(_20496.xyz, vec3(0.0), vec3(1.0));
            vec3 _17548 = abs(_17542);
            vec3 _17550 = _17548 * vec3(0.077399380505084991455078125);
            vec3 _17555 = pow((_17548 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17543;
            if (_17548.x <= 0.040449999272823333740234375)
            {
                _17543 = _17550.x;
            }
            else
            {
                _17543 = _17555.x;
            }
            float _17544;
            if (_17548.y <= 0.040449999272823333740234375)
            {
                _17544 = _17550.y;
            }
            else
            {
                _17544 = _17555.y;
            }
            float _17545;
            if (_17548.z <= 0.040449999272823333740234375)
            {
                _17545 = _17550.z;
            }
            else
            {
                _17545 = _17555.z;
            }
            vec3 _17584 = vec3(ivec3(sign(_17542))) * vec3(_17543, _17544, _17545);
            float _16949;
            float _17599;
            bool _17603;
            float _17604;
            float _17754;
            bool _17755;
            float _17784;
            bool _17797;
            bool _17799;
            float _17800;
            float _17892;
            bool _17911;
            int _17912;
            float _17913;
            float _17998;
            bool _17999;
            float _18043;
            bool _18044;
            float _18073;
            bool _18114;
            int _18115;
            float _18116;
            float _18201;
            bool _18202;
            float _18246;
            bool _18247;
            float _18276;
            float _18318;
            float _18335;
            bool _18336;
            float _18436;
            float _18458;
            float _18480;
            float _18502;
            float _18524;
            vec4 _18545;
            vec4 _18546;
            vec4 _18547;
            vec4 _18548;
            float _18747;
            float _18821;
            float _18843;
            float _18865;
            float _18882;
            bool _18883;
            float _18983;
            float _19005;
            float _19027;
            float _19049;
            float _19071;
            vec4 _19092;
            vec4 _19093;
            vec4 _19094;
            vec4 _19095;
            float _19294;
            float _19368;
            float _19390;
            float _19412;
            float _19413;
            vec3 _19414;
            vec2 _19630;
            float _19631;
            int _19632;
            float _19633;
            float _19634;
            vec2 _19657;
            float _19658;
            int _19659;
            float _19660;
            float _19661;
            vec4 _20507;
            float _20508;
            float _20509;
            vec4 _20528;
            float _20529;
            float _20530;
            for (;;)
            {
                if (!(_16948 < 10))
                {
                    break;
                }
                if (_16948 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_16948].shadow.x > 0.5)
                {
                    do
                    {
                        int _17612 = int(SceneLights_1.gObjectLights.data[_16948].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_16948].shadow.y <= 0.0)
                        {
                            _17599 = 1.0;
                            break;
                        }
                        float _17602 = 0.0;
                        if (_17612 == 16)
                        {
                            _17796 = false;
                            do
                            {
                                int _17808 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _17602 = 0.0;
                                int _17798 = 0;
                                for (;;)
                                {
                                    bool _17816_ladder_break = false;
                                    do
                                    {
                                        if (!(_17798 < 4))
                                        {
                                            _17816_ladder_break = true;
                                            break;
                                        }
                                        if (_17798 >= _17808)
                                        {
                                            _17816_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _17892 = length(_17062 - DeferredShadows_1.gCascadeCenter.data[_17798].xyz);
                                        }
                                        else
                                        {
                                            _17892 = _17062.z;
                                        }
                                        if (_17892 > DeferredShadows_1.gCascadeSplit[_17798])
                                        {
                                            _17799 = true;
                                        }
                                        else
                                        {
                                            int _17920 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _17999 = true;
                                                }
                                                else
                                                {
                                                    _17999 = DeferredShadows_1.gCascadeTexel[_17798] <= 0.0;
                                                }
                                                if (_17999)
                                                {
                                                    _17998 = 1.0;
                                                    break;
                                                }
                                                _17998 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_17798]);
                                                break;
                                            } while(false);
                                            if (_17920 >= 3)
                                            {
                                                _17911 = _17920 <= 5;
                                            }
                                            else
                                            {
                                                _17911 = false;
                                            }
                                            if (_17911)
                                            {
                                                _17912 = clamp(int(floor((((float(3 + (2 * (_17920 - 3))) * _17998) - 1.0) * 0.5) + 0.5)), 1, _17920 + (-2)) + 2;
                                                _17913 = 1.0;
                                            }
                                            else
                                            {
                                                _17912 = _17920;
                                                _17913 = _17998;
                                            }
                                            do
                                            {
                                                if (_17912 == 1)
                                                {
                                                    _18043 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_17912 == 2)
                                                {
                                                    _18044 = true;
                                                }
                                                else
                                                {
                                                    _18044 = _17912 == 6;
                                                }
                                                if (_18044)
                                                {
                                                    _18043 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_17912 >= 3)
                                                {
                                                    _18044 = _17912 <= 5;
                                                }
                                                else
                                                {
                                                    _18044 = false;
                                                }
                                                if (_18044)
                                                {
                                                    _18043 = float(_17912 - 3) + 1.5;
                                                    break;
                                                }
                                                _18043 = 0.0;
                                                break;
                                            } while(false);
                                            float _17936 = _17913;
                                            float _17937 = _18043 * _17936;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _18073 = max(1.0, _17937);
                                            }
                                            else
                                            {
                                                _18073 = 1.0;
                                            }
                                            vec3 _17945 = _17062 + (_5417 * ((SceneLights_1.gObjectLights.data[_16948].shadow.z * _18073) * DeferredShadows_1.gCascadeTexel[_17798]));
                                            int _18087 = _17798 * 4;
                                            vec3 _18113 = (((DeferredShadows_1.gCascadeMatrix.data[_18087].xyz * _17945.x) + (DeferredShadows_1.gCascadeMatrix.data[_18087 + 1].xyz * _17945.y)) + (DeferredShadows_1.gCascadeMatrix.data[_18087 + 2].xyz * _17945.z)) + DeferredShadows_1.gCascadeMatrix.data[_18087 + 3].xyz;
                                            float _17951 = (_17937 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _17952 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _17954 = 1.0 - _17952;
                                            float _17957 = _18113.z;
                                            _20507 = vec4(_17952, _17952, _17954, _17954);
                                            _20508 = float(_17798);
                                            _20509 = _17957;
                                            _19630 = _18113.xy;
                                            _19631 = DeferredShadows_1.gCascadeParams.z * _17913;
                                            _19632 = _17912;
                                            _19633 = DeferredShadows_1.gCascadePcf.y;
                                            if (_17957 >= 1.0)
                                            {
                                                _17913 = 1.0;
                                            }
                                            else
                                            {
                                                _17913 = -1.0;
                                            }
                                            _19634 = _17913;
                                            float _17975 = _18113.x;
                                            if (_17975 < _17951)
                                            {
                                                _17911 = true;
                                            }
                                            else
                                            {
                                                _17911 = _18113.y < _17951;
                                            }
                                            if (_17911)
                                            {
                                                _17911 = true;
                                            }
                                            else
                                            {
                                                _17911 = _17975 > (1.0 - _17951);
                                            }
                                            if (_17911)
                                            {
                                                _17911 = true;
                                            }
                                            else
                                            {
                                                _17911 = _18113.y > (1.0 - _17951);
                                            }
                                            _17799 = !(!_17911);
                                        }
                                        if (_17799)
                                        {
                                            break;
                                        }
                                        _20528 = _20507;
                                        _20529 = _20508;
                                        _20530 = _20509;
                                        _19657 = _19630;
                                        _19658 = _19631;
                                        _19659 = _19632;
                                        _19660 = _19633;
                                        _19661 = _19634;
                                        if (_17798 > 0)
                                        {
                                            _17800 = DeferredShadows_1.gCascadeSplit[_17798 - 1];
                                        }
                                        else
                                        {
                                            _17800 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _17857 = (DeferredShadows_1.gCascadeSplit[_17798] - _17800) * DeferredShadows_1.gCascadeParams.y;
                                        if (_17857 > 0.0)
                                        {
                                            _17800 = clamp((_17892 - (DeferredShadows_1.gCascadeSplit[_17798] - _17857)) / _17857, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _17800 = 0.0;
                                        }
                                        _17602 = _17800;
                                        if (_17800 > 0.0)
                                        {
                                            if ((_17798 + 1) >= _17808)
                                            {
                                                _19661 = 1.0;
                                            }
                                            else
                                            {
                                                int _17874 = _17798 + 1;
                                                int _18123 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _18202 = true;
                                                    }
                                                    else
                                                    {
                                                        _18202 = DeferredShadows_1.gCascadeTexel[_17874] <= 0.0;
                                                    }
                                                    if (_18202)
                                                    {
                                                        _18201 = 1.0;
                                                        break;
                                                    }
                                                    _18201 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_17874]);
                                                    break;
                                                } while(false);
                                                if (_18123 >= 3)
                                                {
                                                    _18114 = _18123 <= 5;
                                                }
                                                else
                                                {
                                                    _18114 = false;
                                                }
                                                if (_18114)
                                                {
                                                    _18115 = clamp(int(floor((((float(3 + (2 * (_18123 - 3))) * _18201) - 1.0) * 0.5) + 0.5)), 1, _18123 + (-2)) + 2;
                                                    _18116 = 1.0;
                                                }
                                                else
                                                {
                                                    _18115 = _18123;
                                                    _18116 = _18201;
                                                }
                                                do
                                                {
                                                    if (_18115 == 1)
                                                    {
                                                        _18246 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_18115 == 2)
                                                    {
                                                        _18247 = true;
                                                    }
                                                    else
                                                    {
                                                        _18247 = _18115 == 6;
                                                    }
                                                    if (_18247)
                                                    {
                                                        _18246 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_18115 >= 3)
                                                    {
                                                        _18247 = _18115 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _18247 = false;
                                                    }
                                                    if (_18247)
                                                    {
                                                        _18246 = float(_18115 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _18246 = 0.0;
                                                    break;
                                                } while(false);
                                                float _18139 = _18116;
                                                float _18140 = _18246 * _18139;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _18276 = max(1.0, _18140);
                                                }
                                                else
                                                {
                                                    _18276 = 1.0;
                                                }
                                                vec3 _18148 = _17062 + (_5417 * ((SceneLights_1.gObjectLights.data[_16948].shadow.z * _18276) * DeferredShadows_1.gCascadeTexel[_17874]));
                                                int _18290 = _17874 * 4;
                                                vec3 _18316 = (((DeferredShadows_1.gCascadeMatrix.data[_18290].xyz * _18148.x) + (DeferredShadows_1.gCascadeMatrix.data[_18290 + 1].xyz * _18148.y)) + (DeferredShadows_1.gCascadeMatrix.data[_18290 + 2].xyz * _18148.z)) + DeferredShadows_1.gCascadeMatrix.data[_18290 + 3].xyz;
                                                float _18154 = (_18140 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _18155 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _18157 = 1.0 - _18155;
                                                float _18160 = _18316.z;
                                                _20528 = vec4(_18155, _18155, _18157, _18157);
                                                _20529 = float(_17874);
                                                _20530 = _18160;
                                                _19657 = _18316.xy;
                                                _19658 = DeferredShadows_1.gCascadeParams.z * _18116;
                                                _19659 = _18115;
                                                _19660 = DeferredShadows_1.gCascadePcf.y;
                                                if (_18160 >= 1.0)
                                                {
                                                    _18116 = 1.0;
                                                }
                                                else
                                                {
                                                    _18116 = -1.0;
                                                }
                                                _19661 = _18116;
                                                float _18178 = _18316.x;
                                                if (_18178 < _18154)
                                                {
                                                    _18114 = true;
                                                }
                                                else
                                                {
                                                    _18114 = _18316.y < _18154;
                                                }
                                                if (_18114)
                                                {
                                                    _18114 = true;
                                                }
                                                else
                                                {
                                                    _18114 = _18178 > (1.0 - _18154);
                                                }
                                                if (_18114)
                                                {
                                                    _18114 = true;
                                                }
                                                else
                                                {
                                                    _18114 = _18316.y > (1.0 - _18154);
                                                }
                                                if (!(!_18114))
                                                {
                                                    _17602 = 0.0;
                                                }
                                            }
                                        }
                                        _17796 = true;
                                        _17797 = true;
                                        _17816_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_17816_ladder_break)
                                    {
                                        break;
                                    }
                                    _17798++;
                                    continue;
                                }
                                if (_17796)
                                {
                                    break;
                                }
                                _17796 = true;
                                _17797 = false;
                                break;
                            } while(false);
                            if (!_17797)
                            {
                                _17599 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_17612 < 0)
                            {
                                _17603 = true;
                            }
                            else
                            {
                                _17603 = _17612 >= 16;
                            }
                            if (_17603)
                            {
                                _17599 = 1.0;
                                break;
                            }
                            int _17631 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_17631 == 1)
                                {
                                    _17754 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_17631 == 2)
                                {
                                    _17755 = true;
                                }
                                else
                                {
                                    _17755 = _17631 == 6;
                                }
                                if (_17755)
                                {
                                    _17754 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_17631 >= 3)
                                {
                                    _17755 = _17631 <= 5;
                                }
                                else
                                {
                                    _17755 = false;
                                }
                                if (_17755)
                                {
                                    _17754 = float(_17631 - 3) + 1.5;
                                    break;
                                }
                                _17754 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _17784 = max(1.0, _17754);
                            }
                            else
                            {
                                _17784 = 1.0;
                            }
                            vec3 _17644 = _17062 + (_5417 * ((SceneLights_1.gObjectLights.data[_16948].shadow.z * _17784) * length(SceneLights_1.gObjectLights.data[_16948].position.xyz - _17062)));
                            int _17645 = _17612 * 4;
                            vec4 _17667 = (((DeferredShadows_1.gShadowMatrix.data[_17645] * _17644.x) + (DeferredShadows_1.gShadowMatrix.data[_17645 + 1] * _17644.y)) + (DeferredShadows_1.gShadowMatrix.data[_17645 + 2] * _17644.z)) + DeferredShadows_1.gShadowMatrix.data[_17645 + 3];
                            float _17668 = _17667.w;
                            if (_17668 <= 0.0)
                            {
                                _17599 = 1.0;
                                break;
                            }
                            vec3 _17674 = _17667.xyz / vec3(_17668);
                            float _17679 = _17674.z;
                            if (_17679 >= 1.0)
                            {
                                _17603 = true;
                            }
                            else
                            {
                                _17603 = _17674.x < DeferredShadows_1.gShadowRect.data[_17612].x;
                            }
                            if (_17603)
                            {
                                _17603 = true;
                            }
                            else
                            {
                                _17603 = _17674.y < DeferredShadows_1.gShadowRect.data[_17612].y;
                            }
                            if (_17603)
                            {
                                _17603 = true;
                            }
                            else
                            {
                                _17603 = _17674.x > DeferredShadows_1.gShadowRect.data[_17612].z;
                            }
                            if (_17603)
                            {
                                _17603 = true;
                            }
                            else
                            {
                                _17603 = _17674.y > DeferredShadows_1.gShadowRect.data[_17612].w;
                            }
                            if (_17603)
                            {
                                _17599 = 1.0;
                                break;
                            }
                            float _17713 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _17721 = vec4(DeferredShadows_1.gShadowRect.data[_17612].xy + vec2(_17713), DeferredShadows_1.gShadowRect.data[_17612].zw - vec2(_17713));
                            _20507 = _17721;
                            _20508 = -1.0;
                            _20509 = _17679;
                            vec2 _17724 = _17674.xy;
                            _19630 = _17724;
                            _19631 = DeferredShadows_1.gShadowParams.x;
                            _19632 = _17631;
                            _19633 = DeferredShadows_1.gShadowParams.z;
                            _19634 = -1.0;
                            _20528 = _17721;
                            _20529 = -1.0;
                            _20530 = _17679;
                            _19657 = _17724;
                            _19658 = DeferredShadows_1.gShadowParams.x;
                            _19659 = _17631;
                            _19660 = DeferredShadows_1.gShadowParams.z;
                            _19661 = -1.0;
                        }
                        do
                        {
                            if (_19634 >= 0.0)
                            {
                                _18318 = _19634;
                                break;
                            }
                            do
                            {
                                if (_19632 == 1)
                                {
                                    float _18345 = _19633 * _19631;
                                    float _18346 = _18345 * 0.5;
                                    float _18347 = _18345 * (-0.5);
                                    do
                                    {
                                        vec2 _18443 = clamp(_19630 + vec2(_18347), _20507.xy, _20507.zw);
                                        if (_20508 < 0.0)
                                        {
                                            _18436 = texture(tex8, vec3(_18443, _20509));
                                            break;
                                        }
                                        _18436 = texture(tex9, vec4(vec3(_18443, _20508), _20509));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18465 = clamp(_19630 + vec2(_18346, _18347), _20507.xy, _20507.zw);
                                        if (_20508 < 0.0)
                                        {
                                            _18458 = texture(tex8, vec3(_18465, _20509));
                                            break;
                                        }
                                        _18458 = texture(tex9, vec4(vec3(_18465, _20508), _20509));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18487 = clamp(_19630 + vec2(_18347, _18346), _20507.xy, _20507.zw);
                                        if (_20508 < 0.0)
                                        {
                                            _18480 = texture(tex8, vec3(_18487, _20509));
                                            break;
                                        }
                                        _18480 = texture(tex9, vec4(vec3(_18487, _20508), _20509));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18509 = clamp(_19630 + vec2(_18346), _20507.xy, _20507.zw);
                                        if (_20508 < 0.0)
                                        {
                                            _18502 = texture(tex8, vec3(_18509, _20509));
                                            break;
                                        }
                                        _18502 = texture(tex9, vec4(vec3(_18509, _20508), _20509));
                                        break;
                                    } while(false);
                                    _18335 = (((_18436 + _18458) + _18480) + _18502) * 0.25;
                                    break;
                                }
                                if (_19632 == 2)
                                {
                                    int _18337 = -1;
                                    float _18338 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_18337 <= 1))
                                        {
                                            break;
                                        }
                                        int _18339 = -1;
                                        for (;;)
                                        {
                                            if (!(_18339 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _18531 = clamp(_19630 + (vec2(float(_18339), float(_18337)) * (_19633 * _19631)), _20507.xy, _20507.zw);
                                                if (_20508 < 0.0)
                                                {
                                                    _18524 = texture(tex8, vec3(_18531, _20509));
                                                    break;
                                                }
                                                _18524 = texture(tex9, vec4(vec3(_18531, _20508), _20509));
                                                break;
                                            } while(false);
                                            _18339++;
                                            _18338 += _18524;
                                            continue;
                                        }
                                        _18337++;
                                        continue;
                                    }
                                    _18335 = _18338 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_19632 >= 3)
                                {
                                    _18336 = _19632 <= 5;
                                }
                                else
                                {
                                    _18336 = false;
                                }
                                if (_18336)
                                {
                                    int _18418 = 3 + (2 * (_19632 - 3));
                                    vec2 _18557 = (_19630 / vec2(_19631)) + vec2(0.5);
                                    vec2 _18558 = floor(_18557);
                                    vec2 _18559 = _18557 - _18558;
                                    vec2 _18562 = (_18558 - vec2(0.5)) * _19631;
                                    float _18563 = _18559.x;
                                    if (_18418 == 3)
                                    {
                                        float _18678 = 2.0 * _18563;
                                        float _18679 = 3.0 - _18678;
                                        float _18680 = 1.0 + _18678;
                                        _18545 = vec4(_18679, _18680, 0.0, 0.0);
                                        _18546 = vec4(((2.0 - _18563) / _18679) - 1.0, (_18563 / _18680) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_18418 == 5)
                                        {
                                            float _18663 = 3.0 * _18563;
                                            float _18664 = 4.0 - _18663;
                                            float _18665 = 1.0 + _18663;
                                            _18545 = vec4(_18664, 7.0, _18665, 0.0);
                                            _18546 = vec4(((3.0 - (2.0 * _18563)) / _18664) - 2.0, (3.0 + _18563) * 0.14285714924335479736328125, (_18563 / _18665) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _18637 = 5.0 * _18563;
                                            float _18638 = _18637 - 6.0;
                                            float _18639 = 11.0 * _18563;
                                            float _18640 = _18639 - 28.0;
                                            float _18642 = (-17.0) - _18639;
                                            float _18644 = (-1.0) - _18637;
                                            _18545 = vec4(_18638, _18640, _18642, _18644);
                                            float _18646 = 4.0 * _18563;
                                            _18546 = vec4(((_18646 - 5.0) / _18638) - 3.0, ((_18646 - 16.0) / _18640) - 1.0, (((-5.0) - (7.0 * _18563)) / _18642) + 1.0, ((-_18563) / _18644) + 3.0);
                                        }
                                    }
                                    float _18565 = _18559.y;
                                    if (_18418 == 3)
                                    {
                                        float _18735 = 2.0 * _18565;
                                        float _18736 = 3.0 - _18735;
                                        float _18737 = 1.0 + _18735;
                                        _18547 = vec4(_18736, _18737, 0.0, 0.0);
                                        _18548 = vec4(((2.0 - _18565) / _18736) - 1.0, (_18565 / _18737) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_18418 == 5)
                                        {
                                            float _18720 = 3.0 * _18565;
                                            float _18721 = 4.0 - _18720;
                                            float _18722 = 1.0 + _18720;
                                            _18547 = vec4(_18721, 7.0, _18722, 0.0);
                                            _18548 = vec4(((3.0 - (2.0 * _18565)) / _18721) - 2.0, (3.0 + _18565) * 0.14285714924335479736328125, (_18565 / _18722) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _18694 = 5.0 * _18565;
                                            float _18695 = _18694 - 6.0;
                                            float _18696 = 11.0 * _18565;
                                            float _18697 = _18696 - 28.0;
                                            float _18699 = (-17.0) - _18696;
                                            float _18701 = (-1.0) - _18694;
                                            _18547 = vec4(_18695, _18697, _18699, _18701);
                                            float _18703 = 4.0 * _18565;
                                            _18548 = vec4(((_18703 - 5.0) / _18695) - 3.0, ((_18703 - 16.0) / _18697) - 1.0, (((-5.0) - (7.0 * _18565)) / _18699) + 1.0, ((-_18565) / _18701) + 3.0);
                                        }
                                    }
                                    int _18568 = (_18418 / 2) + 1;
                                    int _18549 = 0;
                                    float _18550 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_18549 < 4))
                                        {
                                            break;
                                        }
                                        if (_18549 >= _18568)
                                        {
                                            break;
                                        }
                                        int _18551 = 0;
                                        for (;;)
                                        {
                                            if (!(_18551 < 4))
                                            {
                                                break;
                                            }
                                            if (_18551 >= _18568)
                                            {
                                                break;
                                            }
                                            int _18593 = _18551;
                                            do
                                            {
                                                vec2 _18754 = clamp(_18562 + (vec2(_18546[_18593], _18548[_18549]) * _19631), _20507.xy, _20507.zw);
                                                if (_20508 < 0.0)
                                                {
                                                    _18747 = texture(tex8, vec3(_18754, _20509));
                                                    break;
                                                }
                                                _18747 = texture(tex9, vec4(vec3(_18754, _20508), _20509));
                                                break;
                                            } while(false);
                                            _18551++;
                                            _18550 += ((_18545[_18593] * _18547[_18549]) * _18747);
                                            continue;
                                        }
                                        _18549++;
                                        continue;
                                    }
                                    _18335 = _18550 / (dot(_18545, vec4(1.0)) * dot(_18547, vec4(1.0)));
                                    break;
                                }
                                if (_19632 == 6)
                                {
                                    int _18428 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _18429 = _19633 * _19631;
                                    float _18773 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _18768 = 0;
                                    float _18769 = 0.0;
                                    float _18774 = float(_18428);
                                    for (;;)
                                    {
                                        if (!(_18768 < 32))
                                        {
                                            break;
                                        }
                                        if (_18768 >= _18428)
                                        {
                                            break;
                                        }
                                        float _18795 = (float(_18768) * 2.3999631404876708984375) + _18773;
                                        do
                                        {
                                            vec2 _18828 = clamp(_19630 + (vec2(cos(_18795), sin(_18795)) * (sqrt((float(_18768) + 0.5) / _18774) * _18429)), _20507.xy, _20507.zw);
                                            if (_20508 < 0.0)
                                            {
                                                _18821 = texture(tex8, vec3(_18828, _20509));
                                                break;
                                            }
                                            _18821 = texture(tex9, vec4(vec3(_18828, _20508), _20509));
                                            break;
                                        } while(false);
                                        _18768++;
                                        _18769 += _18821;
                                        continue;
                                    }
                                    _18335 = _18769 / _18774;
                                    break;
                                }
                                do
                                {
                                    vec2 _18850 = clamp(_19630, _20507.xy, _20507.zw);
                                    if (_20508 < 0.0)
                                    {
                                        _18843 = texture(tex8, vec3(_18850, _20509));
                                        break;
                                    }
                                    _18843 = texture(tex9, vec4(vec3(_18850, _20508), _20509));
                                    break;
                                } while(false);
                                _18335 = _18843;
                                break;
                            } while(false);
                            _18318 = _18335;
                            break;
                        } while(false);
                        if (_17602 > 0.0)
                        {
                            do
                            {
                                if (_19661 >= 0.0)
                                {
                                    _18865 = _19661;
                                    break;
                                }
                                do
                                {
                                    if (_19659 == 1)
                                    {
                                        float _18892 = _19660 * _19658;
                                        float _18893 = _18892 * 0.5;
                                        float _18894 = _18892 * (-0.5);
                                        do
                                        {
                                            vec2 _18990 = clamp(_19657 + vec2(_18894), _20528.xy, _20528.zw);
                                            if (_20529 < 0.0)
                                            {
                                                _18983 = texture(tex8, vec3(_18990, _20530));
                                                break;
                                            }
                                            _18983 = texture(tex9, vec4(vec3(_18990, _20529), _20530));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _19012 = clamp(_19657 + vec2(_18893, _18894), _20528.xy, _20528.zw);
                                            if (_20529 < 0.0)
                                            {
                                                _19005 = texture(tex8, vec3(_19012, _20530));
                                                break;
                                            }
                                            _19005 = texture(tex9, vec4(vec3(_19012, _20529), _20530));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _19034 = clamp(_19657 + vec2(_18894, _18893), _20528.xy, _20528.zw);
                                            if (_20529 < 0.0)
                                            {
                                                _19027 = texture(tex8, vec3(_19034, _20530));
                                                break;
                                            }
                                            _19027 = texture(tex9, vec4(vec3(_19034, _20529), _20530));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _19056 = clamp(_19657 + vec2(_18893), _20528.xy, _20528.zw);
                                            if (_20529 < 0.0)
                                            {
                                                _19049 = texture(tex8, vec3(_19056, _20530));
                                                break;
                                            }
                                            _19049 = texture(tex9, vec4(vec3(_19056, _20529), _20530));
                                            break;
                                        } while(false);
                                        _18882 = (((_18983 + _19005) + _19027) + _19049) * 0.25;
                                        break;
                                    }
                                    if (_19659 == 2)
                                    {
                                        int _18884 = -1;
                                        float _18885 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_18884 <= 1))
                                            {
                                                break;
                                            }
                                            int _18886 = -1;
                                            for (;;)
                                            {
                                                if (!(_18886 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _19078 = clamp(_19657 + (vec2(float(_18886), float(_18884)) * (_19660 * _19658)), _20528.xy, _20528.zw);
                                                    if (_20529 < 0.0)
                                                    {
                                                        _19071 = texture(tex8, vec3(_19078, _20530));
                                                        break;
                                                    }
                                                    _19071 = texture(tex9, vec4(vec3(_19078, _20529), _20530));
                                                    break;
                                                } while(false);
                                                _18886++;
                                                _18885 += _19071;
                                                continue;
                                            }
                                            _18884++;
                                            continue;
                                        }
                                        _18882 = _18885 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_19659 >= 3)
                                    {
                                        _18883 = _19659 <= 5;
                                    }
                                    else
                                    {
                                        _18883 = false;
                                    }
                                    if (_18883)
                                    {
                                        int _18965 = 3 + (2 * (_19659 - 3));
                                        vec2 _19104 = (_19657 / vec2(_19658)) + vec2(0.5);
                                        vec2 _19105 = floor(_19104);
                                        vec2 _19106 = _19104 - _19105;
                                        vec2 _19109 = (_19105 - vec2(0.5)) * _19658;
                                        float _19110 = _19106.x;
                                        if (_18965 == 3)
                                        {
                                            float _19225 = 2.0 * _19110;
                                            float _19226 = 3.0 - _19225;
                                            float _19227 = 1.0 + _19225;
                                            _19092 = vec4(_19226, _19227, 0.0, 0.0);
                                            _19093 = vec4(((2.0 - _19110) / _19226) - 1.0, (_19110 / _19227) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_18965 == 5)
                                            {
                                                float _19210 = 3.0 * _19110;
                                                float _19211 = 4.0 - _19210;
                                                float _19212 = 1.0 + _19210;
                                                _19092 = vec4(_19211, 7.0, _19212, 0.0);
                                                _19093 = vec4(((3.0 - (2.0 * _19110)) / _19211) - 2.0, (3.0 + _19110) * 0.14285714924335479736328125, (_19110 / _19212) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _19184 = 5.0 * _19110;
                                                float _19185 = _19184 - 6.0;
                                                float _19186 = 11.0 * _19110;
                                                float _19187 = _19186 - 28.0;
                                                float _19189 = (-17.0) - _19186;
                                                float _19191 = (-1.0) - _19184;
                                                _19092 = vec4(_19185, _19187, _19189, _19191);
                                                float _19193 = 4.0 * _19110;
                                                _19093 = vec4(((_19193 - 5.0) / _19185) - 3.0, ((_19193 - 16.0) / _19187) - 1.0, (((-5.0) - (7.0 * _19110)) / _19189) + 1.0, ((-_19110) / _19191) + 3.0);
                                            }
                                        }
                                        float _19112 = _19106.y;
                                        if (_18965 == 3)
                                        {
                                            float _19282 = 2.0 * _19112;
                                            float _19283 = 3.0 - _19282;
                                            float _19284 = 1.0 + _19282;
                                            _19094 = vec4(_19283, _19284, 0.0, 0.0);
                                            _19095 = vec4(((2.0 - _19112) / _19283) - 1.0, (_19112 / _19284) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_18965 == 5)
                                            {
                                                float _19267 = 3.0 * _19112;
                                                float _19268 = 4.0 - _19267;
                                                float _19269 = 1.0 + _19267;
                                                _19094 = vec4(_19268, 7.0, _19269, 0.0);
                                                _19095 = vec4(((3.0 - (2.0 * _19112)) / _19268) - 2.0, (3.0 + _19112) * 0.14285714924335479736328125, (_19112 / _19269) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _19241 = 5.0 * _19112;
                                                float _19242 = _19241 - 6.0;
                                                float _19243 = 11.0 * _19112;
                                                float _19244 = _19243 - 28.0;
                                                float _19246 = (-17.0) - _19243;
                                                float _19248 = (-1.0) - _19241;
                                                _19094 = vec4(_19242, _19244, _19246, _19248);
                                                float _19250 = 4.0 * _19112;
                                                _19095 = vec4(((_19250 - 5.0) / _19242) - 3.0, ((_19250 - 16.0) / _19244) - 1.0, (((-5.0) - (7.0 * _19112)) / _19246) + 1.0, ((-_19112) / _19248) + 3.0);
                                            }
                                        }
                                        int _19115 = (_18965 / 2) + 1;
                                        int _19096 = 0;
                                        float _19097 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_19096 < 4))
                                            {
                                                break;
                                            }
                                            if (_19096 >= _19115)
                                            {
                                                break;
                                            }
                                            int _19098 = 0;
                                            for (;;)
                                            {
                                                if (!(_19098 < 4))
                                                {
                                                    break;
                                                }
                                                if (_19098 >= _19115)
                                                {
                                                    break;
                                                }
                                                int _19140 = _19098;
                                                do
                                                {
                                                    vec2 _19301 = clamp(_19109 + (vec2(_19093[_19140], _19095[_19096]) * _19658), _20528.xy, _20528.zw);
                                                    if (_20529 < 0.0)
                                                    {
                                                        _19294 = texture(tex8, vec3(_19301, _20530));
                                                        break;
                                                    }
                                                    _19294 = texture(tex9, vec4(vec3(_19301, _20529), _20530));
                                                    break;
                                                } while(false);
                                                _19098++;
                                                _19097 += ((_19092[_19140] * _19094[_19096]) * _19294);
                                                continue;
                                            }
                                            _19096++;
                                            continue;
                                        }
                                        _18882 = _19097 / (dot(_19092, vec4(1.0)) * dot(_19094, vec4(1.0)));
                                        break;
                                    }
                                    if (_19659 == 6)
                                    {
                                        int _18975 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _18976 = _19660 * _19658;
                                        float _19320 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _19315 = 0;
                                        float _19316 = 0.0;
                                        float _19321 = float(_18975);
                                        for (;;)
                                        {
                                            if (!(_19315 < 32))
                                            {
                                                break;
                                            }
                                            if (_19315 >= _18975)
                                            {
                                                break;
                                            }
                                            float _19342 = (float(_19315) * 2.3999631404876708984375) + _19320;
                                            do
                                            {
                                                vec2 _19375 = clamp(_19657 + (vec2(cos(_19342), sin(_19342)) * (sqrt((float(_19315) + 0.5) / _19321) * _18976)), _20528.xy, _20528.zw);
                                                if (_20529 < 0.0)
                                                {
                                                    _19368 = texture(tex8, vec3(_19375, _20530));
                                                    break;
                                                }
                                                _19368 = texture(tex9, vec4(vec3(_19375, _20529), _20530));
                                                break;
                                            } while(false);
                                            _19315++;
                                            _19316 += _19368;
                                            continue;
                                        }
                                        _18882 = _19316 / _19321;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _19397 = clamp(_19657, _20528.xy, _20528.zw);
                                        if (_20529 < 0.0)
                                        {
                                            _19390 = texture(tex8, vec3(_19397, _20530));
                                            break;
                                        }
                                        _19390 = texture(tex9, vec4(vec3(_19397, _20529), _20530));
                                        break;
                                    } while(false);
                                    _18882 = _19390;
                                    break;
                                } while(false);
                                _18865 = _18882;
                                break;
                            } while(false);
                            _17604 = mix(_18318, _18865, _17602);
                        }
                        else
                        {
                            _17604 = _18318;
                        }
                        _17599 = mix(1.0, _17604, SceneLights_1.gObjectLights.data[_16948].shadow.y);
                        break;
                    } while(false);
                    _16949 = _17599;
                }
                else
                {
                    _16949 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_16948].shadow.x + 0.5) - 1) == 16)
                {
                    _16947 = _16949;
                }
                do
                {
                    int _19419 = int(SceneLights_1.gObjectLights.data[_16948].color.w);
                    if (_19419 == 3)
                    {
                        _19414 = -SceneLights_1.gObjectLights.data[_16948].direction.xyz;
                        _19412 = 0.0;
                        _19413 = 1.0;
                    }
                    else
                    {
                        vec3 _19424 = SceneLights_1.gObjectLights.data[_16948].position.xyz - _17062;
                        float _19426 = max(length(_19424), 9.9999999747524270787835121154785e-07);
                        if (_19426 >= SceneLights_1.gObjectLights.data[_16948].position.w)
                        {
                            break;
                        }
                        vec3 _19432 = _19424 / vec3(_19426);
                        float _19433 = _19426 / SceneLights_1.gObjectLights.data[_16948].position.w;
                        float _19438 = clamp(1.0 - (((_19433 * _19433) * _19433) * _19433), 0.0, 1.0);
                        float _19450 = (_19438 * _19438) / max((SceneLights_1.gObjectLights.data[_16948].attenuation.x + (SceneLights_1.gObjectLights.data[_16948].attenuation.y * _19426)) + ((SceneLights_1.gObjectLights.data[_16948].attenuation.z * _19426) * _19426), 9.9999999747524270787835121154785e-07);
                        if (_19419 == 2)
                        {
                            float _19492 = dot(-_19432, SceneLights_1.gObjectLights.data[_16948].direction.xyz);
                            if (_19492 <= SceneLights_1.gObjectLights.data[_16948].spot.y)
                            {
                                break;
                            }
                            if (_19492 < SceneLights_1.gObjectLights.data[_16948].spot.x)
                            {
                                _19413 = _19450 * pow(max((_19492 - SceneLights_1.gObjectLights.data[_16948].spot.y) / max(SceneLights_1.gObjectLights.data[_16948].spot.x - SceneLights_1.gObjectLights.data[_16948].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_16948].direction.w);
                            }
                            else
                            {
                                _19413 = _19450;
                            }
                            _19412 = 0.0;
                        }
                        else
                        {
                            if (_19419 == 4)
                            {
                                vec3 _19457 = -_19424;
                                float _19460 = dot(_19457, SceneLights_1.gObjectLights.data[_16948].direction.xyz);
                                if (_19460 <= SceneLights_1.gObjectLights.data[_16948].attenuation.w)
                                {
                                    break;
                                }
                                float _19472 = sqrt(SceneLights_1.gObjectLights.data[_16948].attenuation.w * 0.5);
                                if (_19472 > 0.0)
                                {
                                    _19412 = smoothstep(SceneLights_1.gObjectLights.data[_16948].attenuation.w, SceneLights_1.gObjectLights.data[_16948].attenuation.w + _19472, _19460);
                                }
                                else
                                {
                                    _19412 = 1.0;
                                }
                                float _19480 = dot(_19457, cross(SceneLights_1.gObjectLights.data[_16948].direction.xyz, SceneLights_1.gObjectLights.data[_16948].up.xyz) * SceneLights_1.gObjectLights.data[_16948].up.w) / _19460;
                                float _19482 = dot(_19457, SceneLights_1.gObjectLights.data[_16948].up.xyz) / _19460;
                                float _19563 = SceneLights_1.gObjectLights.data[_16948].beam.y + (SceneLights_1.gObjectLights.data[_16948].beam.w * clamp(_19480 / SceneLights_1.gObjectLights.data[_16948].shape.z, 0.0, 1.0));
                                float _19580 = SceneLights_1.gObjectLights.data[_16948].spot.y / max(abs(_19482 - SceneLights_1.gObjectLights.data[_16948].spot.x), SceneLights_1.gObjectLights.data[_16948].spot.y);
                                float _19484 = _19412;
                                _19412 = max(0.0, SceneLights_1.gObjectLights.data[_16948].direction.w);
                                _19413 = _19450 * (((((1.0 - smoothstep(SceneLights_1.gObjectLights.data[_16948].shape.x, SceneLights_1.gObjectLights.data[_16948].beam.x, abs(_19480))) * (1.0 - smoothstep(_19563 - SceneLights_1.gObjectLights.data[_16948].spot.w, _19563 + SceneLights_1.gObjectLights.data[_16948].spot.w, _19482))) * (1.0 - smoothstep(SceneLights_1.gObjectLights.data[_16948].shape.y, SceneLights_1.gObjectLights.data[_16948].beam.z, -_19482))) * mix(SceneLights_1.gObjectLights.data[_16948].shape.w, 1.0, _19580 * _19580)) * _19484);
                            }
                            else
                            {
                                _19412 = 0.0;
                                _19413 = _19450;
                            }
                        }
                        _19414 = _19432;
                    }
                    float _19518 = _19413 * _16949;
                    float _19520 = dot(_5417, _19414);
                    float _19525 = (_19520 + _19412) / (1.0 + _19412);
                    if (_19525 <= 0.0)
                    {
                        break;
                    }
                    _16945 += ((SceneLights_1.gObjectLights.data[_16948].color.xyz * _19525) * _19518);
                    if (_19520 <= 0.0)
                    {
                        break;
                    }
                    _16946 += ((SceneLights_1.gObjectLights.data[_16948].color.xyz * pow(max(dot(_5417, normalize(_19414 + _17050)), 0.0), _17054)) * _19518);
                    break;
                } while(false);
                _16948++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _16949 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _16949 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _16943 = max(_17584 - (_17539 * ((1.0 - _16947) * SceneLights_1.gLateParams.y)), vec3(0.0));
                _16944 = _20497 * (1.0 - ((1.0 - _16947) * SceneLights_1.gLateParams.y));
            }
            else
            {
                _16943 = _17584;
                _16944 = _20497;
            }
            _16943 = (_16943 + (max(_17317 - _17539, vec3(0.0)) * _16945)) + (_16946 * _16949);
        }
        else
        {
            _16944 = _20497;
            _16943 = _17317;
        }
        vec3 _19592 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _19594 = _19592 * vec3(0.077399380505084991455078125);
        vec3 _19599 = pow((_19592 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _19587;
        if (_19592.x <= 0.040449999272823333740234375)
        {
            _19587 = _19594.x;
        }
        else
        {
            _19587 = _19599.x;
        }
        float _19588;
        if (_19592.y <= 0.040449999272823333740234375)
        {
            _19588 = _19594.y;
        }
        else
        {
            _19588 = _19599.y;
        }
        float _19589;
        if (_19592.z <= 0.040449999272823333740234375)
        {
            _19589 = _19594.z;
        }
        else
        {
            _19589 = _19599.z;
        }
        _16942 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_19587, _19588, _19589), _16943 + _16944, vec3(_17163)), _20494.w);
        break;
    } while(false);
    rhi_FragColor = _16942;
}

