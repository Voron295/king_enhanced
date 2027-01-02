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
    bool _17817 = false;
    bool _14433 = false;
    bool _14226 = false;
    bool _13521 = false;
    bool _11704 = false;
    bool _11497 = false;
    bool _10792 = false;
    bool _8975 = false;
    bool _8768 = false;
    bool _8063 = false;
    vec3 _5470 = dFdx(vView.xyz);
    vec3 _5473 = dFdy(vView.xyz);
    vec3 _5445 = normalize(cross(_5470, _5473));
    vec3 _5439;
    if (dot(_5445, vView.xyz) > 0.0)
    {
        _5439 = -_5445;
    }
    else
    {
        _5439 = _5445;
    }
    float _5452 = length(vNormal.xyz);
    if (_5452 > 9.9999999747524270787835121154785e-07)
    {
        _5439 = vNormal.xyz / vec3(_5452);
    }
    else
    {
        _5439 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_5439, _5439) < (-0.89999997615814208984375))
    {
        _5439 = -_5439;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _5475;
    do
    {
        int _5476;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _5476 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _5476 = -1;
        }
        bool _5477;
        if (_5476 >= 0)
        {
            _5477 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _5477 = false;
        }
        if (_5477)
        {
            float _5511 = (SceneMaterial_1.gMatParams.z * float(_5476)) * 0.0039215688593685626983642578125;
            float _5478;
            if (_5511 > 0.9900000095367431640625)
            {
                _5478 = 1.0;
            }
            else
            {
                _5478 = _5511;
            }
            _5475 = _5478;
            break;
        }
        _5475 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _5475);
    bool _5540 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    vec3 _5747 = dFdx(vView.xyz);
    vec3 _5750 = dFdy(vView.xyz);
    vec3 _5545 = cross(_5747, _5750);
    bool _5546 = STAGES > 0;
    vec4 _5523;
    if (_5546)
    {
        if (S0_TEX != 0)
        {
            vec2 _5751;
            if (S0_UV == 1)
            {
                _5751 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _5751 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _5751 = vUv3;
                    }
                    else
                    {
                        _5751 = vUv0;
                    }
                }
            }
            _5523 = texture(tex0, _5751);
        }
        else
        {
            _5523 = vec4(1.0);
        }
    }
    else
    {
        _5523 = vec4(1.0);
    }
    bool _5558 = STAGES > 1;
    vec4 _5524;
    vec2 _5525;
    if (_5558)
    {
        if (S1_TEX != 0)
        {
            vec2 _5771;
            if (S1_UV == 1)
            {
                _5771 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _5771 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _5771 = vUv3;
                    }
                    else
                    {
                        _5771 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _5791;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _5810 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _5813 = cos(_5810) * SceneMaterial_1.gStageBump.data[0].x;
                        float _5815 = sin(_5810) * SceneMaterial_1.gStageBump.data[0].x;
                        _5791 = vec4(_5813, _5815, -_5815, _5813);
                    }
                    else
                    {
                        _5791 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _5827 = ((_5523.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5829 = _5827.x;
                    float _5832 = _5827.y;
                    _5525 = _5771 + vec2((_5791.x * _5829) + (_5791.z * _5832), (_5791.y * _5829) + (_5791.w * _5832));
                }
                else
                {
                    _5525 = _5771;
                }
            }
            else
            {
                _5525 = _5771;
            }
            _5524 = texture(tex1, _5525);
        }
        else
        {
            _5524 = vec4(1.0);
        }
    }
    else
    {
        _5524 = vec4(1.0);
    }
    bool _5583 = STAGES > 2;
    vec4 _5526;
    if (_5583)
    {
        if (S2_TEX != 0)
        {
            vec2 _5841;
            if (S2_UV == 1)
            {
                _5841 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _5841 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _5841 = vUv3;
                    }
                    else
                    {
                        _5841 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _5861;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _5880 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _5883 = cos(_5880) * SceneMaterial_1.gStageBump.data[1].x;
                        float _5885 = sin(_5880) * SceneMaterial_1.gStageBump.data[1].x;
                        _5861 = vec4(_5883, _5885, -_5885, _5883);
                    }
                    else
                    {
                        _5861 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _5897 = ((_5524.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5899 = _5897.x;
                    float _5902 = _5897.y;
                    _5525 = _5841 + vec2((_5861.x * _5899) + (_5861.z * _5902), (_5861.y * _5899) + (_5861.w * _5902));
                }
                else
                {
                    _5525 = _5841;
                }
            }
            else
            {
                _5525 = _5841;
            }
            _5526 = texture(tex2, _5525);
        }
        else
        {
            _5526 = vec4(1.0);
        }
    }
    else
    {
        _5526 = vec4(1.0);
    }
    bool _5608 = STAGES > 3;
    vec4 _5527;
    if (_5608)
    {
        if (S3_TEX != 0)
        {
            vec2 _5911;
            if (S3_UV == 1)
            {
                _5911 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _5911 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _5911 = vUv3;
                    }
                    else
                    {
                        _5911 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _5931;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _5950 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _5953 = cos(_5950) * SceneMaterial_1.gStageBump.data[2].x;
                        float _5955 = sin(_5950) * SceneMaterial_1.gStageBump.data[2].x;
                        _5931 = vec4(_5953, _5955, -_5955, _5953);
                    }
                    else
                    {
                        _5931 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _5967 = ((_5526.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5969 = _5967.x;
                    float _5972 = _5967.y;
                    _5525 = _5911 + vec2((_5931.x * _5969) + (_5931.z * _5972), (_5931.y * _5969) + (_5931.w * _5972));
                }
                else
                {
                    _5525 = _5911;
                }
            }
            else
            {
                _5525 = _5911;
            }
            _5527 = texture(tex3, _5525);
        }
        else
        {
            _5527 = vec4(1.0);
        }
    }
    else
    {
        _5527 = vec4(1.0);
    }
    if (_5546)
    {
        if (S0_TEX == 2)
        {
            if (_5523.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5558)
    {
        if (S1_TEX == 2)
        {
            if (_5524.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5583)
    {
        if (S2_TEX == 2)
        {
            if (_5526.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5608)
    {
        if (S3_TEX == 2)
        {
            if (_5527.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _5528;
    if (_5540)
    {
        _5528 = S0_COLOR_OP != 22;
    }
    else
    {
        _5528 = false;
    }
    vec4 _5981;
    if (_5528)
    {
        vec3 _6030 = clamp(_5523.xyz, vec3(0.0), vec3(1.0));
        vec3 _5998 = _6030 * 12.9200000762939453125;
        vec3 _6002 = (pow(_6030, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _5992;
        if (_6030.x <= 0.003130800090730190277099609375)
        {
            _5992 = _5998.x;
        }
        else
        {
            _5992 = _6002.x;
        }
        float _5993;
        if (_6030.y <= 0.003130800090730190277099609375)
        {
            _5993 = _5998.y;
        }
        else
        {
            _5993 = _6002.y;
        }
        float _5994;
        if (_6030.z <= 0.003130800090730190277099609375)
        {
            _5994 = _5998.z;
        }
        else
        {
            _5994 = _6002.z;
        }
        _5981 = vec4(vec3(_5992, _5993, _5994), _5523.w);
    }
    else
    {
        _5981 = _5523;
    }
    bool _6031;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6031 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _6031 = false;
    }
    vec4 _6032;
    if (_6031)
    {
        _6032 = vec4(0.0, 0.0, 0.0, _5981.w);
    }
    else
    {
        _6032 = _5981;
    }
    if (_5540)
    {
        _5528 = S1_COLOR_OP != 22;
    }
    else
    {
        _5528 = false;
    }
    vec4 _6059;
    if (_5528)
    {
        vec3 _6108 = clamp(_5524.xyz, vec3(0.0), vec3(1.0));
        vec3 _6076 = _6108 * 12.9200000762939453125;
        vec3 _6080 = (pow(_6108, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6070;
        if (_6108.x <= 0.003130800090730190277099609375)
        {
            _6070 = _6076.x;
        }
        else
        {
            _6070 = _6080.x;
        }
        float _6071;
        if (_6108.y <= 0.003130800090730190277099609375)
        {
            _6071 = _6076.y;
        }
        else
        {
            _6071 = _6080.y;
        }
        float _6072;
        if (_6108.z <= 0.003130800090730190277099609375)
        {
            _6072 = _6076.z;
        }
        else
        {
            _6072 = _6080.z;
        }
        _6059 = vec4(vec3(_6070, _6071, _6072), _5524.w);
    }
    else
    {
        _6059 = _5524;
    }
    bool _6109;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6109 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _6109 = false;
    }
    vec4 _6110;
    if (_6109)
    {
        _6110 = vec4(0.0, 0.0, 0.0, _6059.w);
    }
    else
    {
        _6110 = _6059;
    }
    vec4 _5529 = _6110;
    if (_5540)
    {
        _5528 = S2_COLOR_OP != 22;
    }
    else
    {
        _5528 = false;
    }
    vec4 _6137;
    if (_5528)
    {
        vec3 _6186 = clamp(_5526.xyz, vec3(0.0), vec3(1.0));
        vec3 _6154 = _6186 * 12.9200000762939453125;
        vec3 _6158 = (pow(_6186, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6148;
        if (_6186.x <= 0.003130800090730190277099609375)
        {
            _6148 = _6154.x;
        }
        else
        {
            _6148 = _6158.x;
        }
        float _6149;
        if (_6186.y <= 0.003130800090730190277099609375)
        {
            _6149 = _6154.y;
        }
        else
        {
            _6149 = _6158.y;
        }
        float _6150;
        if (_6186.z <= 0.003130800090730190277099609375)
        {
            _6150 = _6154.z;
        }
        else
        {
            _6150 = _6158.z;
        }
        _6137 = vec4(vec3(_6148, _6149, _6150), _5526.w);
    }
    else
    {
        _6137 = _5526;
    }
    bool _6187;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6187 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _6187 = false;
    }
    vec4 _6188;
    if (_6187)
    {
        _6188 = vec4(0.0, 0.0, 0.0, _6137.w);
    }
    else
    {
        _6188 = _6137;
    }
    vec4 _5530 = _6188;
    vec4 _6215;
    if (_5540)
    {
        vec3 _6264 = clamp(_5527.xyz, vec3(0.0), vec3(1.0));
        vec3 _6232 = _6264 * 12.9200000762939453125;
        vec3 _6236 = (pow(_6264, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6226;
        if (_6264.x <= 0.003130800090730190277099609375)
        {
            _6226 = _6232.x;
        }
        else
        {
            _6226 = _6236.x;
        }
        float _6227;
        if (_6264.y <= 0.003130800090730190277099609375)
        {
            _6227 = _6232.y;
        }
        else
        {
            _6227 = _6236.y;
        }
        float _6228;
        if (_6264.z <= 0.003130800090730190277099609375)
        {
            _6228 = _6232.z;
        }
        else
        {
            _6228 = _6236.z;
        }
        _6215 = vec4(vec3(_6226, _6227, _6228), _5527.w);
    }
    else
    {
        _6215 = _5527;
    }
    bool _6265;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6265 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _6265 = false;
    }
    vec4 _6266;
    if (_6265)
    {
        _6266 = vec4(0.0, 0.0, 0.0, _6215.w);
    }
    else
    {
        _6266 = _6215;
    }
    vec4 _5531 = _6266;
    vec3 _5532 = vec3(0.0);
    do
    {
        if (SceneWater_1.gWaterProbe.w < 0.0)
        {
            break;
        }
        int _6309 = (SceneObject_1.gObjectFlags.x >> 16) & 3;
        vec2 _6294;
        if (S0_COLOR_OP == 22)
        {
            if (S0_TEX != 0)
            {
                vec4 _6377;
                if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                {
                    float _6396 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                    float _6399 = cos(_6396) * SceneMaterial_1.gStageBump.data[0].x;
                    float _6401 = sin(_6396) * SceneMaterial_1.gStageBump.data[0].x;
                    _6377 = vec4(_6399, _6401, -_6401, _6399);
                }
                else
                {
                    _6377 = SceneMaterial_1.gStageBump.data[0];
                }
                vec2 _6413 = ((_5523.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6415 = _6413.x;
                float _6418 = _6413.y;
                _6294 = vec2((_6377.x * _6415) + (_6377.z * _6418), (_6377.y * _6415) + (_6377.w * _6418));
            }
            else
            {
                _6294 = vec2(0.0);
            }
        }
        else
        {
            _6294 = vec2(0.0);
        }
        vec2 _6295;
        if (S1_COLOR_OP == 22)
        {
            if (S1_TEX != 0)
            {
                vec4 _6427;
                if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                {
                    float _6446 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                    float _6449 = cos(_6446) * SceneMaterial_1.gStageBump.data[1].x;
                    float _6451 = sin(_6446) * SceneMaterial_1.gStageBump.data[1].x;
                    _6427 = vec4(_6449, _6451, -_6451, _6449);
                }
                else
                {
                    _6427 = SceneMaterial_1.gStageBump.data[1];
                }
                vec2 _6463 = ((_5524.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6465 = _6463.x;
                float _6468 = _6463.y;
                _6295 = vec2((_6427.x * _6465) + (_6427.z * _6468), (_6427.y * _6465) + (_6427.w * _6468));
            }
            else
            {
                _6295 = vec2(0.0);
            }
        }
        else
        {
            _6295 = vec2(0.0);
        }
        vec2 _6296;
        if (S2_COLOR_OP == 22)
        {
            if (S2_TEX != 0)
            {
                vec4 _6477;
                if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                {
                    float _6496 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                    float _6499 = cos(_6496) * SceneMaterial_1.gStageBump.data[2].x;
                    float _6501 = sin(_6496) * SceneMaterial_1.gStageBump.data[2].x;
                    _6477 = vec4(_6499, _6501, -_6501, _6499);
                }
                else
                {
                    _6477 = SceneMaterial_1.gStageBump.data[2];
                }
                vec2 _6513 = ((_5526.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6515 = _6513.x;
                float _6518 = _6513.y;
                _6296 = vec2((_6477.x * _6515) + (_6477.z * _6518), (_6477.y * _6515) + (_6477.w * _6518));
            }
            else
            {
                _6296 = vec2(0.0);
            }
        }
        else
        {
            _6296 = vec2(0.0);
        }
        if (STAGES > 1)
        {
            if (S1_TEX != 0)
            {
                if (_6309 == 1)
                {
                    vec3 _6527;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _6527 = vNormal.xyz;
                    }
                    else
                    {
                        _6527 = _5545;
                    }
                    if (dot(_6527, vView.xyz) > 0.0)
                    {
                        _6527 = -_6527;
                    }
                    vec3 _6731 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6768 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6772 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6776 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6777 = cross(_6772, _6776);
                    vec3 _6786 = vec3(dot(_6731, _6777), dot(_6731, cross(_6776, _6768)), dot(_6731, cross(_6768, _6772))) / vec3(dot(_6768, _6777));
                    vec3 _6552 = -vView.xyz;
                    vec3 _6877 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6881 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6885 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6886 = cross(_6881, _6885);
                    vec3 _6554 = normalize(vec3(dot(_6552, _6886), dot(_6552, cross(_6885, _6877)), dot(_6552, cross(_6877, _6881))) / vec3(dot(_6877, _6886)));
                    vec3 _6986 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6990 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6994 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6995 = cross(_6990, _6994);
                    vec3 _6557 = normalize(vec3(dot(_6527, _6995), dot(_6527, cross(_6994, _6986)), dot(_6527, cross(_6986, _6990))) / vec3(dot(_6986, _6995)));
                    vec3 _6562 = normalize(vec3(_6557.xy * 0.00999999977648258209228515625, _6557.z));
                    vec3 _6528;
                    if (abs(_6562.z) < 0.89999997615814208984375)
                    {
                        _6528 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _6528 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _6571 = normalize(cross(_6528, _6562));
                    vec2 _6575 = _6294 * SceneWater_1.gWaterParams.x;
                    vec3 _6583 = normalize((_6562 + (_6571 * _6575.x)) + (cross(_6562, _6571) * _6575.y));
                    vec3 _6585 = reflect(-_6554, _6583);
                    float _6586 = dot(_6585, _6562);
                    vec3 _6529;
                    if (_6586 < 0.0)
                    {
                        _6529 = normalize(_6585 - (_6562 * (2.0 * _6586)));
                    }
                    else
                    {
                        _6529 = _6585;
                    }
                    float _7094 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _7116 = vec4(_6786, 1.0);
                    vec3 _7124 = vec3(dot(_7116, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_7116, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_7116, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _7163 = _7124 + (vec3(dot(_6562, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_6562, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_6562, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_7124.z))));
                    vec3 _6610 = normalize(vec3(dot(_6529, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_6529, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_6529, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _7201 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _20354;
                    float _20355;
                    float _20356;
                    float _20357;
                    float _20358;
                    do
                    {
                        vec2 _20390 = vec2(0.0);
                        float _20391 = 0.0;
                        float _20392 = 0.0;
                        float _20393 = 0.0;
                        float _20394 = 0.0;
                        bool _7223;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _7223 = true;
                        }
                        else
                        {
                            _7223 = _7094 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_7223)
                        {
                            _7223 = true;
                        }
                        else
                        {
                            _7223 = _7163.z <= 0.0500000007450580596923828125;
                        }
                        if (_7223)
                        {
                            _20354 = _20390;
                            _20355 = _20391;
                            _20356 = _20392;
                            _20357 = _20393;
                            _20358 = _20394;
                            break;
                        }
                        float _7278 = _6610.z;
                        float _7224;
                        if (_7278 < 0.0)
                        {
                            _7224 = min(SceneWater_1.gWaterSsr.params.z, (_7163.z - 0.0500000007450580596923828125) / (-_7278));
                        }
                        else
                        {
                            _7224 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_7224 <= 0.0)
                        {
                            _20354 = _20390;
                            _20355 = _20391;
                            _20356 = _20392;
                            _20357 = _20393;
                            _20358 = _20394;
                            break;
                        }
                        vec3 _7295 = _7163 + (_6610 * _7224);
                        float _7584 = _7163.z;
                        vec3 _7605 = vec3((((vec2(((_7163.x * SceneWater_1.gWaterSsr.projection.x) / _7584) + SceneWater_1.gWaterSsr.projection.z, -(((_7163.y * SceneWater_1.gWaterSsr.projection.y) / _7584) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _7584);
                        float _7612 = _7295.z;
                        vec3 _7633 = vec3((((vec2(((_7295.x * SceneWater_1.gWaterSsr.projection.x) / _7612) + SceneWater_1.gWaterSsr.projection.z, -(((_7295.y * SceneWater_1.gWaterSsr.projection.y) / _7612) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _7612);
                        vec2 _7305 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _7307 = _7605.xy;
                        vec2 _7308 = _7633.xy - _7307;
                        float _7309 = length(_7308);
                        float _7637 = _7308.x;
                        float _7634;
                        if (_7637 > 0.0)
                        {
                            _7634 = min(1.0, (_7305.x - _7605.x) / _7637);
                        }
                        else
                        {
                            if (_7637 < 0.0)
                            {
                                _7634 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _7605.x) / _7637);
                            }
                            else
                            {
                                _7634 = 1.0;
                            }
                        }
                        float _7656 = _7308.y;
                        if (_7656 > 0.0)
                        {
                            _7634 = min(_7634, (_7305.y - _7605.y) / _7656);
                        }
                        else
                        {
                            if (_7656 < 0.0)
                            {
                                _7634 = min(_7634, (SceneWater_1.gWaterSsr.viewport.y - _7605.y) / _7656);
                            }
                        }
                        float _7677 = max(_7634, 0.0);
                        if ((_7309 * _7677) < 1.5)
                        {
                            _20354 = _20390;
                            _20355 = _20391;
                            _20356 = _20392;
                            _20357 = _20393;
                            _20358 = _20394;
                            break;
                        }
                        int _7318 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _7227 = -1.0;
                        _7223 = true;
                        bool _7225 = false;
                        float _7228 = _7163.z;
                        float _7229 = 0.0;
                        bool _7226 = true;
                        float _7230 = 0.0;
                        int _7231 = 0;
                        int _7232 = 0;
                        float _7320 = _7605.z;
                        float _7325 = float(_7318);
                        float _7329 = _7633.z - _7320;
                        float _7233;
                        float _7234;
                        bool _7235;
                        bool _7236;
                        bool _7237;
                        bool _7238;
                        bool _7239;
                        bool _7240;
                        bool _7241;
                        bool _7245;
                        float _7246;
                        float _7247;
                        for (;;)
                        {
                            if (!(_7231 < 128))
                            {
                                _7233 = -1.0;
                                break;
                            }
                            if (_7232 >= _7318)
                            {
                                _7233 = -1.0;
                                break;
                            }
                            float _7348 = (((float(_7232) + 1.0) - _7201) / _7325) * _7677;
                            float _7350 = 1.0 / mix(_7320, _7633.z, _7348);
                            float _7353 = (_7227 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_7223)
                            {
                                _7235 = !_7225;
                            }
                            else
                            {
                                _7235 = false;
                            }
                            if (_7235)
                            {
                                _7236 = _7227 > 0.0;
                            }
                            else
                            {
                                _7236 = false;
                            }
                            if (_7236)
                            {
                                _7237 = _7228 < _7353;
                            }
                            else
                            {
                                _7237 = false;
                            }
                            if (_7237)
                            {
                                _7238 = _7353 < _7350;
                            }
                            else
                            {
                                _7238 = false;
                            }
                            if (_7238)
                            {
                                float _7383 = ((1.0 / _7353) - _7320) / _7329;
                                if (_7383 > _7229)
                                {
                                    _7239 = _7383 < _7348;
                                }
                                else
                                {
                                    _7239 = false;
                                }
                                if (_7239)
                                {
                                    _7233 = _7383;
                                    _7234 = _7353;
                                }
                                else
                                {
                                    _7233 = _7348;
                                    _7234 = _7350;
                                }
                            }
                            else
                            {
                                _7239 = _7238;
                                _7233 = _7348;
                                _7234 = _7350;
                            }
                            if (!_7239)
                            {
                                _7232++;
                            }
                            if ((_7233 * _7309) >= 1.5)
                            {
                                float _7405 = _7233;
                                vec2 _7407 = mix(_7307, _7633.xy, vec2(_7405));
                                vec4 _7687 = texelFetch(tex11, ivec2(int(_7407.x), int(_7407.y)), 0);
                                float _7689 = _7687.w;
                                float _7410 = _7234 - _7689;
                                if (_7410 > 0.0)
                                {
                                    _7240 = _7223;
                                }
                                else
                                {
                                    _7240 = false;
                                }
                                if (_7240)
                                {
                                    _7241 = _7410 < (SceneWater_1.gWaterSsr.params.y + abs(_7234 - _7228));
                                }
                                else
                                {
                                    _7241 = false;
                                }
                                if (_7241)
                                {
                                    float _7242 = _7229;
                                    float _7243 = _7233;
                                    int _7244 = 0;
                                    for (;;)
                                    {
                                        if (!(_7244 < 5))
                                        {
                                            break;
                                        }
                                        float _7441 = (_7242 + _7243) * 0.5;
                                        vec2 _7445 = mix(_7307, _7633.xy, vec2(_7441));
                                        if ((1.0 / mix(_7320, _7633.z, _7441)) > texelFetch(tex11, ivec2(int(_7445.x), int(_7445.y)), 0).w)
                                        {
                                            _7246 = _7242;
                                            _7247 = _7441;
                                        }
                                        else
                                        {
                                            _7246 = _7441;
                                            _7247 = _7243;
                                        }
                                        _7242 = _7246;
                                        _7243 = _7247;
                                        _7244++;
                                        continue;
                                    }
                                    float _7463 = 1.0 / mix(_7320, _7633.z, _7242);
                                    float _7466 = 1.0 / mix(_7320, _7633.z, _7243);
                                    vec2 _7471 = mix(_7307, _7633.xy, vec2(_7243));
                                    if ((_7466 - texelFetch(tex11, ivec2(int(_7471.x), int(_7471.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_7466 - _7463)))
                                    {
                                        vec2 _7717 = mix(_7307, _7633.xy, vec2(_7242)) - vec2(0.5);
                                        vec2 _7718 = floor(_7717);
                                        vec2 _7719 = _7717 - _7718;
                                        vec2 _7721 = _7718 + vec2(0.5);
                                        vec2 _7723 = _7718 + vec2(1.5, 0.5);
                                        float _7725 = _7719.x;
                                        vec2 _7727 = _7718 + vec2(0.5, 1.5);
                                        vec2 _7729 = _7718 + vec2(1.5);
                                        float _7481 = _7463 - mix(mix(texelFetch(tex11, ivec2(int(_7721.x), int(_7721.y)), 0).w, texelFetch(tex11, ivec2(int(_7723.x), int(_7723.y)), 0).w, _7725), mix(texelFetch(tex11, ivec2(int(_7727.x), int(_7727.y)), 0).w, texelFetch(tex11, ivec2(int(_7729.x), int(_7729.y)), 0).w, _7725), _7719.y);
                                        vec2 _7785 = mix(_7307, _7633.xy, vec2(_7243)) - vec2(0.5);
                                        vec2 _7786 = floor(_7785);
                                        vec2 _7787 = _7785 - _7786;
                                        vec2 _7789 = _7786 + vec2(0.5);
                                        vec2 _7791 = _7786 + vec2(1.5, 0.5);
                                        float _7793 = _7787.x;
                                        vec2 _7795 = _7786 + vec2(0.5, 1.5);
                                        vec2 _7797 = _7786 + vec2(1.5);
                                        float _7486 = _7466 - mix(mix(texelFetch(tex11, ivec2(int(_7789.x), int(_7789.y)), 0).w, texelFetch(tex11, ivec2(int(_7791.x), int(_7791.y)), 0).w, _7793), mix(texelFetch(tex11, ivec2(int(_7795.x), int(_7795.y)), 0).w, texelFetch(tex11, ivec2(int(_7797.x), int(_7797.y)), 0).w, _7793), _7787.y);
                                        if (_7486 > _7481)
                                        {
                                            _7227 = max(_7242 + ((_7243 - _7242) * clamp((-_7481) / (_7486 - _7481), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _7227 = _7243;
                                        }
                                        _7233 = _7227;
                                        break;
                                    }
                                }
                                bool _7506 = _7410 <= 0.0;
                                if (_7226)
                                {
                                    _7245 = _7506;
                                }
                                else
                                {
                                    _7245 = false;
                                }
                                _7226 = _7245;
                                _7227 = _7689;
                                _7223 = _7506;
                            }
                            if (_7226)
                            {
                                _7230 = _7233;
                            }
                            _7225 = _7239;
                            _7228 = _7234;
                            _7229 = _7233;
                            _7231++;
                            continue;
                        }
                        if (_7233 < 0.0)
                        {
                            float _7856 = _7163.z;
                            float _7857 = _7295.z - _7856;
                            float _7850;
                            if (abs(_7857) > 9.9999997473787516355514526367188e-05)
                            {
                                _7850 = clamp(((1.0 / mix(_7320, _7633.z, _7230)) - _7856) / _7857, 0.0, 1.0);
                            }
                            else
                            {
                                _7850 = _7230;
                            }
                            float _7867 = _7850 * _7224;
                            _20394 = _7867;
                            _20354 = _20390;
                            _20355 = _20391;
                            _20356 = _20392;
                            _20357 = _20393;
                            _20358 = _7867;
                            break;
                        }
                        vec2 _20419 = mix(_7307, _7633.xy, vec2(_7233));
                        float _20420 = 1.0 / mix(_7320, _7633.z, _7233);
                        float _7874 = _7163.z;
                        float _7875 = _7295.z - _7874;
                        float _7868;
                        if (abs(_7875) > 9.9999997473787516355514526367188e-05)
                        {
                            _7868 = clamp(((1.0 / mix(_7320, _7633.z, _7233)) - _7874) / _7875, 0.0, 1.0);
                        }
                        else
                        {
                            _7868 = _7233;
                        }
                        float _7885 = _7868 * _7224;
                        float _20421 = _7885;
                        float _20423 = _7885;
                        vec2 _7552 = min(_20419 - SceneWater_1.gWaterSsr.viewport.xy, _7305 - _20419) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _7234 = clamp(min(_7552.x, _7552.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _7234 = 1.0;
                        }
                        _20354 = _20419;
                        _20355 = _20420;
                        _20356 = _20421;
                        _20357 = ((_7234 * clamp((_7278 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_20421 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _7094));
                        _20358 = _20423;
                        break;
                    } while(false);
                    vec3 _20320;
                    bool _20321;
                    do
                    {
                        vec3 _20333 = _6529;
                        bool _20334 = false;
                        if (_20356 > 0.0)
                        {
                            vec3 _7899 = (_6786 + (_6529 * _20356)) - SceneWater_1.gWaterProbe.xyz;
                            float _7900 = length(_7899);
                            if (_7900 > 0.5)
                            {
                                vec3 _7904 = _7899 / vec3(_7900);
                                _20333 = _7904;
                                _20320 = _7904;
                                _20321 = _20334;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _7932;
                            do
                            {
                                vec3 _7933 = _6786;
                                int _7942 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_7942 == 1)
                                {
                                    vec3 _7952 = _7933;
                                    vec2 _7958 = abs(_7952.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _7963 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_7958.x, _7958.y));
                                    if (_7963 <= 0.0)
                                    {
                                        _7932 = _6529;
                                        break;
                                    }
                                    vec3 _7968 = _7933;
                                    _7968.z = clamp(_7968.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _7933 = _7968;
                                    float _7934;
                                    if (abs(_6529.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7934 = _6529.x;
                                    }
                                    else
                                    {
                                        _7934 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7935;
                                    if (abs(_6529.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7935 = _6529.y;
                                    }
                                    else
                                    {
                                        _7935 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7936;
                                    if (abs(_6529.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7936 = _6529.z;
                                    }
                                    else
                                    {
                                        _7936 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7993 = _7934;
                                    vec3 _7996 = vec3(_7993, _7935, _7936);
                                    vec3 _8003 = max((SceneWater_1.gWaterBoxMax.xyz - _7933) / _7996, (SceneWater_1.gWaterBoxMin.xyz - _7933) / _7996);
                                    float _8008 = min(_8003.x, min(_8003.y, _8003.z));
                                    if (_8008 <= 0.0)
                                    {
                                        _7932 = _6529;
                                        break;
                                    }
                                    vec3 _8016 = normalize((_7933 + (_6529 * _8008)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_6529.z > 0.0)
                                    {
                                        _7934 = _7963 * clamp((_8016.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _7934 = _7963;
                                    }
                                    _7932 = normalize(mix(_6529, _8016, vec3(_7934)));
                                    break;
                                }
                                if (_7942 == 2)
                                {
                                    vec3 _8040;
                                    do
                                    {
                                        vec3 _8044 = _7933 - SceneWater_1.gWaterProbe.xyz;
                                        float _8045 = dot(_8044, _6529);
                                        float _8048 = dot(_8044, _8044) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_8048 >= 0.0)
                                        {
                                            _8040 = _6529;
                                            break;
                                        }
                                        _8040 = normalize(_8044 + (_6529 * ((-_8045) + sqrt(max((_8045 * _8045) - _8048, 0.0)))));
                                        break;
                                    } while(false);
                                    _7932 = _8040;
                                    break;
                                }
                                _7932 = _6529;
                                break;
                            } while(false);
                            _20333 = _7932;
                            _20320 = _7932;
                            _20321 = _20334;
                            break;
                        }
                        _8063 = false;
                        vec3 _7889;
                        bool _8064;
                        do
                        {
                            _7889 = _6529;
                            float _8214 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _8078 = _6786 - SceneWater_1.gWaterProbe.xyz;
                            float _8080 = max(length(_8078), 0.5);
                            float _8065;
                            if (length(_8078) > 0.5)
                            {
                                _8065 = length(_8078) - textureLod(tex10, vec3(_8078.xzy), 0.0).w;
                            }
                            else
                            {
                                _8065 = -1.0;
                            }
                            float _8066;
                            if (_20358 > 0.0)
                            {
                                vec3 _8092 = _8078 + (_6529 * _20358);
                                vec3 _8245 = vec3(_8092.xzy);
                                vec3 _8247;
                                do
                                {
                                    vec3 _8251 = abs(_8245);
                                    float _8252 = _8251.x;
                                    float _8253 = _8251.y;
                                    float _8256 = max(_8252, max(_8253, _8251.z));
                                    vec3 _8258 = _8245 / vec3(_8256);
                                    vec3 _8273 = (((min(floor(((_8258 * 0.5) + vec3(0.5)) * _8214), vec3(_8214 - 1.0)) + vec3(0.5)) / vec3(_8214)) * 2.0) - vec3(1.0);
                                    if (_8252 >= _8256)
                                    {
                                        _8247 = vec3(_8258.x, _8273.yz);
                                        break;
                                    }
                                    if (_8253 >= _8256)
                                    {
                                        _8247 = vec3(_8273.x, _8258.y, _8273.z);
                                        break;
                                    }
                                    _8247 = vec3(_8273.xy, _8258.z);
                                    break;
                                } while(false);
                                _8065 = _20358;
                                _8066 = length(_8092) - textureLod(tex10, _8247, 0.0).w;
                            }
                            else
                            {
                                float _8089 = _8065;
                                _8065 = 0.0;
                                _8066 = _8089;
                            }
                            int _8067 = 1;
                            bool _8068;
                            float _8073;
                            vec3 _8311;
                            vec3 _8375;
                            for (;;)
                            {
                                bool _8097_ladder_break = false;
                                do
                                {
                                    if (!(_8067 <= 12))
                                    {
                                        _8097_ladder_break = true;
                                        break;
                                    }
                                    float _8106 = float(_8067) * 0.07916666567325592041015625;
                                    float _8109 = (_8080 * _8106) / (1.0 - _8106);
                                    if (_8109 <= _8065)
                                    {
                                        break;
                                    }
                                    vec3 _8115 = _8078 + (_6529 * _8109);
                                    vec3 _8309 = vec3(_8115.xzy);
                                    do
                                    {
                                        vec3 _8315 = abs(_8309);
                                        float _8316 = _8315.x;
                                        float _8317 = _8315.y;
                                        float _8320 = max(_8316, max(_8317, _8315.z));
                                        vec3 _8322 = _8309 / vec3(_8320);
                                        vec3 _8337 = (((min(floor(((_8322 * 0.5) + vec3(0.5)) * _8214), vec3(_8214 - 1.0)) + vec3(0.5)) / vec3(_8214)) * 2.0) - vec3(1.0);
                                        if (_8316 >= _8320)
                                        {
                                            _8311 = vec3(_8322.x, _8337.yz);
                                            break;
                                        }
                                        if (_8317 >= _8320)
                                        {
                                            _8311 = vec3(_8337.x, _8322.y, _8337.z);
                                            break;
                                        }
                                        _8311 = vec3(_8337.xy, _8322.z);
                                        break;
                                    } while(false);
                                    float _8303 = length(_8115) - textureLod(tex10, _8311, 0.0).w;
                                    if (_8303 >= 0.0)
                                    {
                                        _8068 = _8066 < 0.0;
                                    }
                                    else
                                    {
                                        _8068 = false;
                                    }
                                    if (_8068)
                                    {
                                        float _8069 = _8065;
                                        float _8070 = _8109;
                                        float _8071 = _8303;
                                        int _8072 = 0;
                                        for (;;)
                                        {
                                            if (!(_8072 < 5))
                                            {
                                                break;
                                            }
                                            float _8135 = _8070;
                                            float _8137 = (_8069 + _8135) * 0.5;
                                            vec3 _8139 = _8078 + (_6529 * _8137);
                                            vec3 _8373 = vec3(_8139.xzy);
                                            do
                                            {
                                                vec3 _8379 = abs(_8373);
                                                float _8380 = _8379.x;
                                                float _8381 = _8379.y;
                                                float _8384 = max(_8380, max(_8381, _8379.z));
                                                vec3 _8386 = _8373 / vec3(_8384);
                                                vec3 _8401 = (((min(floor(((_8386 * 0.5) + vec3(0.5)) * _8214), vec3(_8214 - 1.0)) + vec3(0.5)) / vec3(_8214)) * 2.0) - vec3(1.0);
                                                if (_8380 >= _8384)
                                                {
                                                    _8375 = vec3(_8386.x, _8401.yz);
                                                    break;
                                                }
                                                if (_8381 >= _8384)
                                                {
                                                    _8375 = vec3(_8401.x, _8386.y, _8401.z);
                                                    break;
                                                }
                                                _8375 = vec3(_8401.xy, _8386.z);
                                                break;
                                            } while(false);
                                            float _8367 = length(_8139) - textureLod(tex10, _8375, 0.0).w;
                                            if (_8367 >= 0.0)
                                            {
                                                _8070 = _8137;
                                                _8071 = _8367;
                                            }
                                            else
                                            {
                                                _8069 = _8137;
                                            }
                                            _8072++;
                                            continue;
                                        }
                                        vec3 _8153 = _8078 + (_6529 * _8070);
                                        if (_8071 <= ((0.5 + ((length(_8153) * 12.0) / _8214)) + (_8070 - _8069)))
                                        {
                                            vec3 _8168 = _8078 + (_6529 * _8069);
                                            float _8430 = length(_8168) - textureLod(tex10, vec3(_8168.xzy), 0.0).w;
                                            float _8445 = length(_8153) - textureLod(tex10, vec3(_8153.xzy), 0.0).w;
                                            if (_8445 > _8430)
                                            {
                                                _8073 = max(_8069 + ((_8070 - _8069) * clamp((-_8430) / (_8445 - _8430), -1.0, 2.0)), 0.5 * _8070);
                                            }
                                            else
                                            {
                                                _8073 = _8070;
                                            }
                                            _7889 = _8078 + (_6529 * _8073);
                                            _8063 = true;
                                            _8064 = true;
                                            _8097_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _8065 = _8109;
                                    _8066 = _8303;
                                    break;
                                } while(false);
                                if (_8097_ladder_break)
                                {
                                    break;
                                }
                                _8067++;
                                continue;
                            }
                            if (_8063)
                            {
                                break;
                            }
                            _8063 = true;
                            _8064 = false;
                            break;
                        } while(false);
                        if (_8064)
                        {
                            vec3 _7919 = normalize(_7889);
                            _20333 = _7919;
                            _20320 = _7919;
                            _20321 = _20334;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _20334 = true;
                            vec3 _8453;
                            do
                            {
                                vec3 _8457 = _6786 - SceneWater_1.gWaterFarProbe.xyz;
                                float _8458 = dot(_8457, _6529);
                                float _8461 = dot(_8457, _8457) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_8461 >= 0.0)
                                {
                                    _8453 = _6529;
                                    break;
                                }
                                _8453 = normalize(_8457 + (_6529 * ((-_8458) + sqrt(max((_8458 * _8458) - _8461, 0.0)))));
                                break;
                            } while(false);
                            _20333 = _8453;
                        }
                        _20320 = _20333;
                        _20321 = _20334;
                        break;
                    } while(false);
                    vec3 _8481 = vec3(_20320.xzy);
                    float _8496 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _8498;
                    do
                    {
                        if (_20321)
                        {
                            _8498 = textureLod(tex14, _8481, _8496);
                            break;
                        }
                        _8498 = textureLod(tex10, _8481, _8496);
                        break;
                    } while(false);
                    vec3 _6530;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _8518 = vec2(max(_7094, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _20293 = _6529;
                        vec3 _20294 = _6562;
                        vec2 _20297 = _8518 * _8518;
                        vec3 _8525 = _6562 - (_6529 * dot(_6562, _6529));
                        float _8526 = length(_8525);
                        vec3 _8513;
                        if (_8526 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_6529.z) < 0.89999997615814208984375)
                            {
                                _8513 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _8513 = vec3(1.0, 0.0, 0.0);
                            }
                            _8513 = normalize(cross(cross(_6529, _8513), _6529));
                        }
                        else
                        {
                            _8513 = _8525 / vec3(_8526);
                        }
                        vec3 _8547 = cross(_6529, _8513);
                        int _6531 = 0;
                        _6530 = _8498.xyz;
                        vec3 _8557;
                        bool _8558;
                        vec3 _8559;
                        for (;;)
                        {
                            if (!(_6531 < 32))
                            {
                                break;
                            }
                            if (_6531 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _8564 = SceneWater_1.gWaterLights.data[_6531].xyz - _6786;
                                float _8565 = length(_8564);
                                if (_8565 < 0.00999999977648258209228515625)
                                {
                                    _8557 = vec3(0.0);
                                    break;
                                }
                                vec3 _8570 = _8564 / vec3(_8565);
                                float _8572 = dot(_8570, _20293);
                                float _8576 = clamp(dot(_8570, _20294) * 20.0, 0.0, 1.0);
                                if (_8572 < 0.001000000047497451305389404296875)
                                {
                                    _8558 = true;
                                }
                                else
                                {
                                    _8558 = _8576 <= 0.0;
                                }
                                if (_8558)
                                {
                                    _8557 = vec3(0.0);
                                    break;
                                }
                                float _8588 = atan(SceneWater_1.gWaterLights.data[_6531].w / max(_8565, 5.0));
                                float _8589 = _8588 * _8588;
                                vec2 _8592 = _20297 + vec2(_8589);
                                vec2 _8599 = vec2(dot(_8570, _8547), dot(_8570, _8513)) / vec2(_8572);
                                float _8600 = _8599.x;
                                float _8602 = _8592.x;
                                float _8605 = _8599.y;
                                float _8607 = _8592.y;
                                float _8609 = (1.0 + ((_8600 * _8600) / _8602)) + ((_8605 * _8605) / _8607);
                                vec3 _8620 = SceneWater_1.gWaterLightColors.data[_6531].xyz * ((_8589 * _8576) / (((((sqrt(_8602 * _8607) * _8609) * _8609) * _8572) * _8572) * _8572));
                                if (max(_8620.x, max(_8620.y, _8620.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _8557 = vec3(0.0);
                                    break;
                                }
                                vec3 _8629 = SceneWater_1.gWaterLights.data[_6531].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _8630 = length(_8629);
                                if (_8630 > 0.00999999977648258209228515625)
                                {
                                    _8559 = _8620 * clamp(((textureLod(tex10, vec3((_8629 / vec3(_8630)).xzy), 0.0).w - _8630) / max(SceneWater_1.gWaterLightColors.data[_6531].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _8559 = _8620;
                                }
                                _8557 = _8559;
                                break;
                            } while(false);
                            _6531++;
                            _6530 += _8557;
                            continue;
                        }
                    }
                    else
                    {
                        _6530 = _8498.xyz;
                    }
                    vec4 _8677;
                    do
                    {
                        if (_20357 <= 0.0)
                        {
                            _8677 = vec4(0.0);
                            break;
                        }
                        float _8694 = ((_7094 * SceneWater_1.gWaterSsr.fade.y) * _20356) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20355, 0.0500000007450580596923828125)));
                        vec3 _8678;
                        if (false)
                        {
                            float _8710 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _8719 = clamp(log2(max(max(_8694, _8694 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _8679 = 0;
                            _8678 = vec3(0.0);
                            vec3 _8976;
                            float _9131;
                            float _9148;
                            float _9165;
                            for (;;)
                            {
                                if (!(_8679 < 4))
                                {
                                    break;
                                }
                                vec2 _8740 = vec2(_20354.x, clamp(_20354.y + ((((float(_8679) + _7201) * 0.5) - 1.0) * _8694), SceneWater_1.gWaterSsr.viewport.y, _8710));
                                _8975 = false;
                                do
                                {
                                    float _8989 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20355, 0.0500000007450580596923828125)));
                                    vec2 _8992 = _8740 / SceneWater_1.gWaterSsr.target.xy;
                                    int _8977 = 0;
                                    float _8978 = _8719;
                                    float _8979 = 1.0;
                                    vec3 _8980 = vec3(0.0);
                                    vec2 _8994 = _8740 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_8977 < 8))
                                        {
                                            break;
                                        }
                                        if (_8978 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _9008 = _8978;
                                        vec4 _9009 = textureLod(tex11, _8992, _9008);
                                        float _9136 = (0.25 + (0.0500000007450580596923828125 * _20355)) + (exp2(_9008) * _8989);
                                        float _9138 = abs(_9009.w - _20355);
                                        if (_9138 < (2.0 * _9136))
                                        {
                                            _9131 = clamp(2.0 - (_9138 / _9136), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _9131 = 0.0;
                                        }
                                        float _9016 = _8979;
                                        float _9017 = _9131 * _9016;
                                        vec3 _9021 = _8980 + (_9009.xyz * _9017);
                                        float _9023 = _9016 - _9017;
                                        if (_9023 <= 0.001000000047497451305389404296875)
                                        {
                                            _8975 = true;
                                            _8976 = _9021;
                                            break;
                                        }
                                        _8977++;
                                        _8978 -= 1.0;
                                        _8979 = _9023;
                                        _8980 = _9021;
                                        continue;
                                    }
                                    if (_8975)
                                    {
                                        break;
                                    }
                                    vec4 _9038 = textureLod(tex11, _8992, 0.0);
                                    vec4 _8981 = _9038;
                                    float _9153 = (0.25 + (0.0500000007450580596923828125 * _20355)) + _8989;
                                    float _9155 = abs(_9038.w - _20355);
                                    if (_9155 < (2.0 * _9153))
                                    {
                                        _9148 = clamp(2.0 - (_9155 / _9153), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _9148 = 0.0;
                                    }
                                    if (_9148 < 1.0)
                                    {
                                        vec2 _9044 = floor(_8994);
                                        vec2 _9045 = _8994 - _9044;
                                        int _8982 = 0;
                                        vec3 _8984 = vec3(0.0);
                                        float _8983 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8982 < 4))
                                            {
                                                break;
                                            }
                                            int _9054 = _8982;
                                            vec2 _9060 = vec2(float(_9054 & 1), float(_9054 >> 1));
                                            vec2 _9063 = (_9044 + _9060) + vec2(0.5);
                                            vec4 _9071 = texelFetch(tex11, ivec2(int(_9063.x), int(_9063.y)), 0);
                                            vec2 _9075 = mix(vec2(1.0) - _9045, _9045, _9060);
                                            float _9170 = (0.25 + (0.0500000007450580596923828125 * _20355)) + _8989;
                                            float _9172 = abs(_9071.w - _20355);
                                            if (_9172 < (2.0 * _9170))
                                            {
                                                _9165 = clamp(2.0 - (_9172 / _9170), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _9165 = 0.0;
                                            }
                                            float _9081 = (_9075.x * _9075.y) * _9165;
                                            _8982++;
                                            _8984 += (_9071.xyz * _9081);
                                            _8983 += _9081;
                                            continue;
                                        }
                                        if (_8983 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _9101 = _8981;
                                            vec3 _9104 = mix(_8984 / vec3(_8983), _9101.xyz, vec3(_9148));
                                            vec4 _20699 = _9101;
                                            _20699.x = _9104.x;
                                            _20699.y = _9104.y;
                                            _20699.z = _9104.z;
                                            _8981 = _20699;
                                        }
                                    }
                                    _8975 = true;
                                    _8976 = _8980 + (_8981.xyz * _8979);
                                    break;
                                } while(false);
                                _8679++;
                                _8678 += _8976;
                                continue;
                            }
                            _8678 *= vec3(0.25);
                        }
                        else
                        {
                            _8768 = false;
                            vec3 _8769;
                            do
                            {
                                float _8782 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20355, 0.0500000007450580596923828125)));
                                vec2 _8785 = _20354 / SceneWater_1.gWaterSsr.target.xy;
                                int _8770 = 0;
                                float _8771 = clamp(log2(max(_8694, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _8772 = 1.0;
                                vec3 _8773 = vec3(0.0);
                                vec2 _8787 = _20354 - vec2(0.5);
                                float _8924;
                                for (;;)
                                {
                                    if (!(_8770 < 8))
                                    {
                                        break;
                                    }
                                    if (_8771 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _8801 = _8771;
                                    vec4 _8802 = textureLod(tex11, _8785, _8801);
                                    float _8929 = (0.25 + (0.0500000007450580596923828125 * _20355)) + (exp2(_8801) * _8782);
                                    float _8931 = abs(_8802.w - _20355);
                                    if (_8931 < (2.0 * _8929))
                                    {
                                        _8924 = clamp(2.0 - (_8931 / _8929), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _8924 = 0.0;
                                    }
                                    float _8809 = _8772;
                                    float _8810 = _8924 * _8809;
                                    vec3 _8814 = _8773 + (_8802.xyz * _8810);
                                    float _8816 = _8809 - _8810;
                                    if (_8816 <= 0.001000000047497451305389404296875)
                                    {
                                        _8768 = true;
                                        _8769 = _8814;
                                        break;
                                    }
                                    _8770++;
                                    _8771 -= 1.0;
                                    _8772 = _8816;
                                    _8773 = _8814;
                                    continue;
                                }
                                if (_8768)
                                {
                                    break;
                                }
                                vec4 _8831 = textureLod(tex11, _8785, 0.0);
                                vec4 _8774 = _8831;
                                float _8946 = (0.25 + (0.0500000007450580596923828125 * _20355)) + _8782;
                                float _8948 = abs(_8831.w - _20355);
                                float _8941;
                                if (_8948 < (2.0 * _8946))
                                {
                                    _8941 = clamp(2.0 - (_8948 / _8946), 0.0, 1.0);
                                }
                                else
                                {
                                    _8941 = 0.0;
                                }
                                if (_8941 < 1.0)
                                {
                                    vec2 _8837 = floor(_8787);
                                    vec2 _8838 = _8787 - _8837;
                                    int _8775 = 0;
                                    vec3 _8777 = vec3(0.0);
                                    float _8776 = 0.0;
                                    float _8958;
                                    for (;;)
                                    {
                                        if (!(_8775 < 4))
                                        {
                                            break;
                                        }
                                        int _8847 = _8775;
                                        vec2 _8853 = vec2(float(_8847 & 1), float(_8847 >> 1));
                                        vec2 _8856 = (_8837 + _8853) + vec2(0.5);
                                        vec4 _8864 = texelFetch(tex11, ivec2(int(_8856.x), int(_8856.y)), 0);
                                        vec2 _8868 = mix(vec2(1.0) - _8838, _8838, _8853);
                                        float _8963 = (0.25 + (0.0500000007450580596923828125 * _20355)) + _8782;
                                        float _8965 = abs(_8864.w - _20355);
                                        if (_8965 < (2.0 * _8963))
                                        {
                                            _8958 = clamp(2.0 - (_8965 / _8963), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _8958 = 0.0;
                                        }
                                        float _8874 = (_8868.x * _8868.y) * _8958;
                                        _8775++;
                                        _8777 += (_8864.xyz * _8874);
                                        _8776 += _8874;
                                        continue;
                                    }
                                    if (_8776 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _8894 = _8774;
                                        vec3 _8897 = mix(_8777 / vec3(_8776), _8894.xyz, vec3(_8941));
                                        vec4 _20693 = _8894;
                                        _20693.x = _8897.x;
                                        _20693.y = _8897.y;
                                        _20693.z = _8897.z;
                                        _8774 = _20693;
                                    }
                                }
                                _8768 = true;
                                _8769 = _8773 + (_8774.xyz * _8772);
                                break;
                            } while(false);
                            _8678 = _8769;
                        }
                        _8677 = vec4(_8678, _20357);
                        break;
                    } while(false);
                    vec3 _9201;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _9201 = _8677.xyz * _8677.w;
                            break;
                        }
                        _9201 = mix(_6530, _8677.xyz, vec3(_8677.w));
                        break;
                    } while(false);
                    float _6693 = 1.0 - clamp(dot(_6583, _6554), 0.0, 1.0);
                    float _6694 = _6693 * _6693;
                    float _6532;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _6532 = 1.0;
                    }
                    else
                    {
                        _6532 = _5529.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _6694) * _6694) * _6693), SceneWater_1.gWaterParams.y);
                    }
                    _5532 = max(_9201 - vec3(1.0), vec3(0.0)) * _6532;
                    vec3 _9257 = clamp(_9201, vec3(0.0), vec3(1.0));
                    vec3 _9225 = _9257 * 12.9200000762939453125;
                    vec3 _9229 = (pow(_9257, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _9219;
                    if (_9257.x <= 0.003130800090730190277099609375)
                    {
                        _9219 = _9225.x;
                    }
                    else
                    {
                        _9219 = _9229.x;
                    }
                    float _9220;
                    if (_9257.y <= 0.003130800090730190277099609375)
                    {
                        _9220 = _9225.y;
                    }
                    else
                    {
                        _9220 = _9229.y;
                    }
                    float _9221;
                    if (_9257.z <= 0.003130800090730190277099609375)
                    {
                        _9221 = _9225.z;
                    }
                    else
                    {
                        _9221 = _9229.z;
                    }
                    _5529 = vec4(vec3(_9219, _9220, _9221), _6532);
                }
            }
        }
        if (STAGES > 2)
        {
            if (S2_TEX != 0)
            {
                if (_6309 == 2)
                {
                    vec3 _9258;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _9258 = vNormal.xyz;
                    }
                    else
                    {
                        _9258 = _5545;
                    }
                    if (dot(_9258, vView.xyz) > 0.0)
                    {
                        _9258 = -_9258;
                    }
                    vec3 _9462 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9498 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9502 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9506 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9507 = cross(_9502, _9506);
                    vec3 _9516 = vec3(dot(_9462, _9507), dot(_9462, cross(_9506, _9498)), dot(_9462, cross(_9498, _9502))) / vec3(dot(_9498, _9507));
                    vec3 _9283 = -vView.xyz;
                    vec3 _9607 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9611 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9615 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9616 = cross(_9611, _9615);
                    vec3 _9285 = normalize(vec3(dot(_9283, _9616), dot(_9283, cross(_9615, _9607)), dot(_9283, cross(_9607, _9611))) / vec3(dot(_9607, _9616)));
                    vec3 _9716 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9720 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9724 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9725 = cross(_9720, _9724);
                    vec3 _9288 = normalize(vec3(dot(_9258, _9725), dot(_9258, cross(_9724, _9716)), dot(_9258, cross(_9716, _9720))) / vec3(dot(_9716, _9725)));
                    vec3 _9293 = normalize(vec3(_9288.xy * 0.00999999977648258209228515625, _9288.z));
                    vec3 _9259;
                    if (abs(_9293.z) < 0.89999997615814208984375)
                    {
                        _9259 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _9259 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _9302 = normalize(cross(_9259, _9293));
                    vec2 _9306 = _6295 * SceneWater_1.gWaterParams.x;
                    vec3 _9314 = normalize((_9293 + (_9302 * _9306.x)) + (cross(_9293, _9302) * _9306.y));
                    vec3 _9316 = reflect(-_9285, _9314);
                    float _9317 = dot(_9316, _9293);
                    vec3 _9260;
                    if (_9317 < 0.0)
                    {
                        _9260 = normalize(_9316 - (_9293 * (2.0 * _9317)));
                    }
                    else
                    {
                        _9260 = _9316;
                    }
                    float _9824 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _9845 = vec4(_9516, 1.0);
                    vec3 _9853 = vec3(dot(_9845, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_9845, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_9845, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _9892 = _9853 + (vec3(dot(_9293, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_9293, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_9293, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_9853.z))));
                    vec3 _9341 = normalize(vec3(dot(_9260, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_9260, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_9260, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _9930 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _20096;
                    float _20097;
                    float _20098;
                    float _20099;
                    float _20100;
                    do
                    {
                        vec2 _20132 = vec2(0.0);
                        float _20133 = 0.0;
                        float _20134 = 0.0;
                        float _20135 = 0.0;
                        float _20136 = 0.0;
                        bool _9952;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _9952 = true;
                        }
                        else
                        {
                            _9952 = _9824 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_9952)
                        {
                            _9952 = true;
                        }
                        else
                        {
                            _9952 = _9892.z <= 0.0500000007450580596923828125;
                        }
                        if (_9952)
                        {
                            _20096 = _20132;
                            _20097 = _20133;
                            _20098 = _20134;
                            _20099 = _20135;
                            _20100 = _20136;
                            break;
                        }
                        float _10007 = _9341.z;
                        float _9953;
                        if (_10007 < 0.0)
                        {
                            _9953 = min(SceneWater_1.gWaterSsr.params.z, (_9892.z - 0.0500000007450580596923828125) / (-_10007));
                        }
                        else
                        {
                            _9953 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_9953 <= 0.0)
                        {
                            _20096 = _20132;
                            _20097 = _20133;
                            _20098 = _20134;
                            _20099 = _20135;
                            _20100 = _20136;
                            break;
                        }
                        vec3 _10024 = _9892 + (_9341 * _9953);
                        float _10313 = _9892.z;
                        vec3 _10334 = vec3((((vec2(((_9892.x * SceneWater_1.gWaterSsr.projection.x) / _10313) + SceneWater_1.gWaterSsr.projection.z, -(((_9892.y * SceneWater_1.gWaterSsr.projection.y) / _10313) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _10313);
                        float _10341 = _10024.z;
                        vec3 _10362 = vec3((((vec2(((_10024.x * SceneWater_1.gWaterSsr.projection.x) / _10341) + SceneWater_1.gWaterSsr.projection.z, -(((_10024.y * SceneWater_1.gWaterSsr.projection.y) / _10341) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _10341);
                        vec2 _10034 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _10036 = _10334.xy;
                        vec2 _10037 = _10362.xy - _10036;
                        float _10038 = length(_10037);
                        float _10366 = _10037.x;
                        float _10363;
                        if (_10366 > 0.0)
                        {
                            _10363 = min(1.0, (_10034.x - _10334.x) / _10366);
                        }
                        else
                        {
                            if (_10366 < 0.0)
                            {
                                _10363 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _10334.x) / _10366);
                            }
                            else
                            {
                                _10363 = 1.0;
                            }
                        }
                        float _10385 = _10037.y;
                        if (_10385 > 0.0)
                        {
                            _10363 = min(_10363, (_10034.y - _10334.y) / _10385);
                        }
                        else
                        {
                            if (_10385 < 0.0)
                            {
                                _10363 = min(_10363, (SceneWater_1.gWaterSsr.viewport.y - _10334.y) / _10385);
                            }
                        }
                        float _10406 = max(_10363, 0.0);
                        if ((_10038 * _10406) < 1.5)
                        {
                            _20096 = _20132;
                            _20097 = _20133;
                            _20098 = _20134;
                            _20099 = _20135;
                            _20100 = _20136;
                            break;
                        }
                        int _10047 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _9956 = -1.0;
                        _9952 = true;
                        bool _9954 = false;
                        float _9957 = _9892.z;
                        float _9958 = 0.0;
                        bool _9955 = true;
                        float _9959 = 0.0;
                        int _9960 = 0;
                        int _9961 = 0;
                        float _10049 = _10334.z;
                        float _10054 = float(_10047);
                        float _10058 = _10362.z - _10049;
                        float _9962;
                        float _9963;
                        bool _9964;
                        bool _9965;
                        bool _9966;
                        bool _9967;
                        bool _9968;
                        bool _9969;
                        bool _9970;
                        bool _9974;
                        float _9975;
                        float _9976;
                        for (;;)
                        {
                            if (!(_9960 < 128))
                            {
                                _9962 = -1.0;
                                break;
                            }
                            if (_9961 >= _10047)
                            {
                                _9962 = -1.0;
                                break;
                            }
                            float _10077 = (((float(_9961) + 1.0) - _9930) / _10054) * _10406;
                            float _10079 = 1.0 / mix(_10049, _10362.z, _10077);
                            float _10082 = (_9956 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_9952)
                            {
                                _9964 = !_9954;
                            }
                            else
                            {
                                _9964 = false;
                            }
                            if (_9964)
                            {
                                _9965 = _9956 > 0.0;
                            }
                            else
                            {
                                _9965 = false;
                            }
                            if (_9965)
                            {
                                _9966 = _9957 < _10082;
                            }
                            else
                            {
                                _9966 = false;
                            }
                            if (_9966)
                            {
                                _9967 = _10082 < _10079;
                            }
                            else
                            {
                                _9967 = false;
                            }
                            if (_9967)
                            {
                                float _10112 = ((1.0 / _10082) - _10049) / _10058;
                                if (_10112 > _9958)
                                {
                                    _9968 = _10112 < _10077;
                                }
                                else
                                {
                                    _9968 = false;
                                }
                                if (_9968)
                                {
                                    _9962 = _10112;
                                    _9963 = _10082;
                                }
                                else
                                {
                                    _9962 = _10077;
                                    _9963 = _10079;
                                }
                            }
                            else
                            {
                                _9968 = _9967;
                                _9962 = _10077;
                                _9963 = _10079;
                            }
                            if (!_9968)
                            {
                                _9961++;
                            }
                            if ((_9962 * _10038) >= 1.5)
                            {
                                float _10134 = _9962;
                                vec2 _10136 = mix(_10036, _10362.xy, vec2(_10134));
                                vec4 _10416 = texelFetch(tex11, ivec2(int(_10136.x), int(_10136.y)), 0);
                                float _10418 = _10416.w;
                                float _10139 = _9963 - _10418;
                                if (_10139 > 0.0)
                                {
                                    _9969 = _9952;
                                }
                                else
                                {
                                    _9969 = false;
                                }
                                if (_9969)
                                {
                                    _9970 = _10139 < (SceneWater_1.gWaterSsr.params.y + abs(_9963 - _9957));
                                }
                                else
                                {
                                    _9970 = false;
                                }
                                if (_9970)
                                {
                                    float _9971 = _9958;
                                    float _9972 = _9962;
                                    int _9973 = 0;
                                    for (;;)
                                    {
                                        if (!(_9973 < 5))
                                        {
                                            break;
                                        }
                                        float _10170 = (_9971 + _9972) * 0.5;
                                        vec2 _10174 = mix(_10036, _10362.xy, vec2(_10170));
                                        if ((1.0 / mix(_10049, _10362.z, _10170)) > texelFetch(tex11, ivec2(int(_10174.x), int(_10174.y)), 0).w)
                                        {
                                            _9975 = _9971;
                                            _9976 = _10170;
                                        }
                                        else
                                        {
                                            _9975 = _10170;
                                            _9976 = _9972;
                                        }
                                        _9971 = _9975;
                                        _9972 = _9976;
                                        _9973++;
                                        continue;
                                    }
                                    float _10192 = 1.0 / mix(_10049, _10362.z, _9971);
                                    float _10195 = 1.0 / mix(_10049, _10362.z, _9972);
                                    vec2 _10200 = mix(_10036, _10362.xy, vec2(_9972));
                                    if ((_10195 - texelFetch(tex11, ivec2(int(_10200.x), int(_10200.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_10195 - _10192)))
                                    {
                                        vec2 _10446 = mix(_10036, _10362.xy, vec2(_9971)) - vec2(0.5);
                                        vec2 _10447 = floor(_10446);
                                        vec2 _10448 = _10446 - _10447;
                                        vec2 _10450 = _10447 + vec2(0.5);
                                        vec2 _10452 = _10447 + vec2(1.5, 0.5);
                                        float _10454 = _10448.x;
                                        vec2 _10456 = _10447 + vec2(0.5, 1.5);
                                        vec2 _10458 = _10447 + vec2(1.5);
                                        float _10210 = _10192 - mix(mix(texelFetch(tex11, ivec2(int(_10450.x), int(_10450.y)), 0).w, texelFetch(tex11, ivec2(int(_10452.x), int(_10452.y)), 0).w, _10454), mix(texelFetch(tex11, ivec2(int(_10456.x), int(_10456.y)), 0).w, texelFetch(tex11, ivec2(int(_10458.x), int(_10458.y)), 0).w, _10454), _10448.y);
                                        vec2 _10514 = mix(_10036, _10362.xy, vec2(_9972)) - vec2(0.5);
                                        vec2 _10515 = floor(_10514);
                                        vec2 _10516 = _10514 - _10515;
                                        vec2 _10518 = _10515 + vec2(0.5);
                                        vec2 _10520 = _10515 + vec2(1.5, 0.5);
                                        float _10522 = _10516.x;
                                        vec2 _10524 = _10515 + vec2(0.5, 1.5);
                                        vec2 _10526 = _10515 + vec2(1.5);
                                        float _10215 = _10195 - mix(mix(texelFetch(tex11, ivec2(int(_10518.x), int(_10518.y)), 0).w, texelFetch(tex11, ivec2(int(_10520.x), int(_10520.y)), 0).w, _10522), mix(texelFetch(tex11, ivec2(int(_10524.x), int(_10524.y)), 0).w, texelFetch(tex11, ivec2(int(_10526.x), int(_10526.y)), 0).w, _10522), _10516.y);
                                        if (_10215 > _10210)
                                        {
                                            _9956 = max(_9971 + ((_9972 - _9971) * clamp((-_10210) / (_10215 - _10210), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _9956 = _9972;
                                        }
                                        _9962 = _9956;
                                        break;
                                    }
                                }
                                bool _10235 = _10139 <= 0.0;
                                if (_9955)
                                {
                                    _9974 = _10235;
                                }
                                else
                                {
                                    _9974 = false;
                                }
                                _9955 = _9974;
                                _9956 = _10418;
                                _9952 = _10235;
                            }
                            if (_9955)
                            {
                                _9959 = _9962;
                            }
                            _9954 = _9968;
                            _9957 = _9963;
                            _9958 = _9962;
                            _9960++;
                            continue;
                        }
                        if (_9962 < 0.0)
                        {
                            float _10585 = _9892.z;
                            float _10586 = _10024.z - _10585;
                            float _10579;
                            if (abs(_10586) > 9.9999997473787516355514526367188e-05)
                            {
                                _10579 = clamp(((1.0 / mix(_10049, _10362.z, _9959)) - _10585) / _10586, 0.0, 1.0);
                            }
                            else
                            {
                                _10579 = _9959;
                            }
                            float _10596 = _10579 * _9953;
                            _20136 = _10596;
                            _20096 = _20132;
                            _20097 = _20133;
                            _20098 = _20134;
                            _20099 = _20135;
                            _20100 = _10596;
                            break;
                        }
                        vec2 _20161 = mix(_10036, _10362.xy, vec2(_9962));
                        float _20162 = 1.0 / mix(_10049, _10362.z, _9962);
                        float _10603 = _9892.z;
                        float _10604 = _10024.z - _10603;
                        float _10597;
                        if (abs(_10604) > 9.9999997473787516355514526367188e-05)
                        {
                            _10597 = clamp(((1.0 / mix(_10049, _10362.z, _9962)) - _10603) / _10604, 0.0, 1.0);
                        }
                        else
                        {
                            _10597 = _9962;
                        }
                        float _10614 = _10597 * _9953;
                        float _20163 = _10614;
                        float _20165 = _10614;
                        vec2 _10281 = min(_20161 - SceneWater_1.gWaterSsr.viewport.xy, _10034 - _20161) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _9963 = clamp(min(_10281.x, _10281.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _9963 = 1.0;
                        }
                        _20096 = _20161;
                        _20097 = _20162;
                        _20098 = _20163;
                        _20099 = ((_9963 * clamp((_10007 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_20163 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _9824));
                        _20100 = _20165;
                        break;
                    } while(false);
                    vec3 _20062;
                    bool _20063;
                    do
                    {
                        vec3 _20075 = _9260;
                        bool _20076 = false;
                        if (_20098 > 0.0)
                        {
                            vec3 _10628 = (_9516 + (_9260 * _20098)) - SceneWater_1.gWaterProbe.xyz;
                            float _10629 = length(_10628);
                            if (_10629 > 0.5)
                            {
                                vec3 _10633 = _10628 / vec3(_10629);
                                _20075 = _10633;
                                _20062 = _10633;
                                _20063 = _20076;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _10661;
                            do
                            {
                                vec3 _10662 = _9516;
                                int _10671 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_10671 == 1)
                                {
                                    vec3 _10681 = _10662;
                                    vec2 _10687 = abs(_10681.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _10692 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_10687.x, _10687.y));
                                    if (_10692 <= 0.0)
                                    {
                                        _10661 = _9260;
                                        break;
                                    }
                                    vec3 _10697 = _10662;
                                    _10697.z = clamp(_10697.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _10662 = _10697;
                                    float _10663;
                                    if (abs(_9260.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10663 = _9260.x;
                                    }
                                    else
                                    {
                                        _10663 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10664;
                                    if (abs(_9260.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10664 = _9260.y;
                                    }
                                    else
                                    {
                                        _10664 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10665;
                                    if (abs(_9260.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10665 = _9260.z;
                                    }
                                    else
                                    {
                                        _10665 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10722 = _10663;
                                    vec3 _10725 = vec3(_10722, _10664, _10665);
                                    vec3 _10732 = max((SceneWater_1.gWaterBoxMax.xyz - _10662) / _10725, (SceneWater_1.gWaterBoxMin.xyz - _10662) / _10725);
                                    float _10737 = min(_10732.x, min(_10732.y, _10732.z));
                                    if (_10737 <= 0.0)
                                    {
                                        _10661 = _9260;
                                        break;
                                    }
                                    vec3 _10745 = normalize((_10662 + (_9260 * _10737)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_9260.z > 0.0)
                                    {
                                        _10663 = _10692 * clamp((_10745.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _10663 = _10692;
                                    }
                                    _10661 = normalize(mix(_9260, _10745, vec3(_10663)));
                                    break;
                                }
                                if (_10671 == 2)
                                {
                                    vec3 _10769;
                                    do
                                    {
                                        vec3 _10773 = _10662 - SceneWater_1.gWaterProbe.xyz;
                                        float _10774 = dot(_10773, _9260);
                                        float _10777 = dot(_10773, _10773) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_10777 >= 0.0)
                                        {
                                            _10769 = _9260;
                                            break;
                                        }
                                        _10769 = normalize(_10773 + (_9260 * ((-_10774) + sqrt(max((_10774 * _10774) - _10777, 0.0)))));
                                        break;
                                    } while(false);
                                    _10661 = _10769;
                                    break;
                                }
                                _10661 = _9260;
                                break;
                            } while(false);
                            _20075 = _10661;
                            _20062 = _10661;
                            _20063 = _20076;
                            break;
                        }
                        _10792 = false;
                        vec3 _10618;
                        bool _10793;
                        do
                        {
                            _10618 = _9260;
                            float _10943 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _10807 = _9516 - SceneWater_1.gWaterProbe.xyz;
                            float _10809 = max(length(_10807), 0.5);
                            float _10794;
                            if (length(_10807) > 0.5)
                            {
                                _10794 = length(_10807) - textureLod(tex10, vec3(_10807.xzy), 0.0).w;
                            }
                            else
                            {
                                _10794 = -1.0;
                            }
                            float _10795;
                            if (_20100 > 0.0)
                            {
                                vec3 _10821 = _10807 + (_9260 * _20100);
                                vec3 _10974 = vec3(_10821.xzy);
                                vec3 _10976;
                                do
                                {
                                    vec3 _10980 = abs(_10974);
                                    float _10981 = _10980.x;
                                    float _10982 = _10980.y;
                                    float _10985 = max(_10981, max(_10982, _10980.z));
                                    vec3 _10987 = _10974 / vec3(_10985);
                                    vec3 _11002 = (((min(floor(((_10987 * 0.5) + vec3(0.5)) * _10943), vec3(_10943 - 1.0)) + vec3(0.5)) / vec3(_10943)) * 2.0) - vec3(1.0);
                                    if (_10981 >= _10985)
                                    {
                                        _10976 = vec3(_10987.x, _11002.yz);
                                        break;
                                    }
                                    if (_10982 >= _10985)
                                    {
                                        _10976 = vec3(_11002.x, _10987.y, _11002.z);
                                        break;
                                    }
                                    _10976 = vec3(_11002.xy, _10987.z);
                                    break;
                                } while(false);
                                _10794 = _20100;
                                _10795 = length(_10821) - textureLod(tex10, _10976, 0.0).w;
                            }
                            else
                            {
                                float _10818 = _10794;
                                _10794 = 0.0;
                                _10795 = _10818;
                            }
                            int _10796 = 1;
                            bool _10797;
                            float _10802;
                            vec3 _11040;
                            vec3 _11104;
                            for (;;)
                            {
                                bool _10826_ladder_break = false;
                                do
                                {
                                    if (!(_10796 <= 12))
                                    {
                                        _10826_ladder_break = true;
                                        break;
                                    }
                                    float _10835 = float(_10796) * 0.07916666567325592041015625;
                                    float _10838 = (_10809 * _10835) / (1.0 - _10835);
                                    if (_10838 <= _10794)
                                    {
                                        break;
                                    }
                                    vec3 _10844 = _10807 + (_9260 * _10838);
                                    vec3 _11038 = vec3(_10844.xzy);
                                    do
                                    {
                                        vec3 _11044 = abs(_11038);
                                        float _11045 = _11044.x;
                                        float _11046 = _11044.y;
                                        float _11049 = max(_11045, max(_11046, _11044.z));
                                        vec3 _11051 = _11038 / vec3(_11049);
                                        vec3 _11066 = (((min(floor(((_11051 * 0.5) + vec3(0.5)) * _10943), vec3(_10943 - 1.0)) + vec3(0.5)) / vec3(_10943)) * 2.0) - vec3(1.0);
                                        if (_11045 >= _11049)
                                        {
                                            _11040 = vec3(_11051.x, _11066.yz);
                                            break;
                                        }
                                        if (_11046 >= _11049)
                                        {
                                            _11040 = vec3(_11066.x, _11051.y, _11066.z);
                                            break;
                                        }
                                        _11040 = vec3(_11066.xy, _11051.z);
                                        break;
                                    } while(false);
                                    float _11032 = length(_10844) - textureLod(tex10, _11040, 0.0).w;
                                    if (_11032 >= 0.0)
                                    {
                                        _10797 = _10795 < 0.0;
                                    }
                                    else
                                    {
                                        _10797 = false;
                                    }
                                    if (_10797)
                                    {
                                        float _10798 = _10794;
                                        float _10799 = _10838;
                                        float _10800 = _11032;
                                        int _10801 = 0;
                                        for (;;)
                                        {
                                            if (!(_10801 < 5))
                                            {
                                                break;
                                            }
                                            float _10864 = _10799;
                                            float _10866 = (_10798 + _10864) * 0.5;
                                            vec3 _10868 = _10807 + (_9260 * _10866);
                                            vec3 _11102 = vec3(_10868.xzy);
                                            do
                                            {
                                                vec3 _11108 = abs(_11102);
                                                float _11109 = _11108.x;
                                                float _11110 = _11108.y;
                                                float _11113 = max(_11109, max(_11110, _11108.z));
                                                vec3 _11115 = _11102 / vec3(_11113);
                                                vec3 _11130 = (((min(floor(((_11115 * 0.5) + vec3(0.5)) * _10943), vec3(_10943 - 1.0)) + vec3(0.5)) / vec3(_10943)) * 2.0) - vec3(1.0);
                                                if (_11109 >= _11113)
                                                {
                                                    _11104 = vec3(_11115.x, _11130.yz);
                                                    break;
                                                }
                                                if (_11110 >= _11113)
                                                {
                                                    _11104 = vec3(_11130.x, _11115.y, _11130.z);
                                                    break;
                                                }
                                                _11104 = vec3(_11130.xy, _11115.z);
                                                break;
                                            } while(false);
                                            float _11096 = length(_10868) - textureLod(tex10, _11104, 0.0).w;
                                            if (_11096 >= 0.0)
                                            {
                                                _10799 = _10866;
                                                _10800 = _11096;
                                            }
                                            else
                                            {
                                                _10798 = _10866;
                                            }
                                            _10801++;
                                            continue;
                                        }
                                        vec3 _10882 = _10807 + (_9260 * _10799);
                                        if (_10800 <= ((0.5 + ((length(_10882) * 12.0) / _10943)) + (_10799 - _10798)))
                                        {
                                            vec3 _10897 = _10807 + (_9260 * _10798);
                                            float _11159 = length(_10897) - textureLod(tex10, vec3(_10897.xzy), 0.0).w;
                                            float _11174 = length(_10882) - textureLod(tex10, vec3(_10882.xzy), 0.0).w;
                                            if (_11174 > _11159)
                                            {
                                                _10802 = max(_10798 + ((_10799 - _10798) * clamp((-_11159) / (_11174 - _11159), -1.0, 2.0)), 0.5 * _10799);
                                            }
                                            else
                                            {
                                                _10802 = _10799;
                                            }
                                            _10618 = _10807 + (_9260 * _10802);
                                            _10792 = true;
                                            _10793 = true;
                                            _10826_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _10794 = _10838;
                                    _10795 = _11032;
                                    break;
                                } while(false);
                                if (_10826_ladder_break)
                                {
                                    break;
                                }
                                _10796++;
                                continue;
                            }
                            if (_10792)
                            {
                                break;
                            }
                            _10792 = true;
                            _10793 = false;
                            break;
                        } while(false);
                        if (_10793)
                        {
                            vec3 _10648 = normalize(_10618);
                            _20075 = _10648;
                            _20062 = _10648;
                            _20063 = _20076;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _20076 = true;
                            vec3 _11182;
                            do
                            {
                                vec3 _11186 = _9516 - SceneWater_1.gWaterFarProbe.xyz;
                                float _11187 = dot(_11186, _9260);
                                float _11190 = dot(_11186, _11186) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_11190 >= 0.0)
                                {
                                    _11182 = _9260;
                                    break;
                                }
                                _11182 = normalize(_11186 + (_9260 * ((-_11187) + sqrt(max((_11187 * _11187) - _11190, 0.0)))));
                                break;
                            } while(false);
                            _20075 = _11182;
                        }
                        _20062 = _20075;
                        _20063 = _20076;
                        break;
                    } while(false);
                    vec3 _11210 = vec3(_20062.xzy);
                    float _11225 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _11227;
                    do
                    {
                        if (_20063)
                        {
                            _11227 = textureLod(tex14, _11210, _11225);
                            break;
                        }
                        _11227 = textureLod(tex10, _11210, _11225);
                        break;
                    } while(false);
                    vec3 _9261;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _11247 = vec2(max(_9824, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _20035 = _9260;
                        vec3 _20036 = _9293;
                        vec2 _20039 = _11247 * _11247;
                        vec3 _11254 = _9293 - (_9260 * dot(_9293, _9260));
                        float _11255 = length(_11254);
                        vec3 _11242;
                        if (_11255 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_9260.z) < 0.89999997615814208984375)
                            {
                                _11242 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _11242 = vec3(1.0, 0.0, 0.0);
                            }
                            _11242 = normalize(cross(cross(_9260, _11242), _9260));
                        }
                        else
                        {
                            _11242 = _11254 / vec3(_11255);
                        }
                        vec3 _11276 = cross(_9260, _11242);
                        int _9262 = 0;
                        _9261 = _11227.xyz;
                        vec3 _11286;
                        bool _11287;
                        vec3 _11288;
                        for (;;)
                        {
                            if (!(_9262 < 32))
                            {
                                break;
                            }
                            if (_9262 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _11293 = SceneWater_1.gWaterLights.data[_9262].xyz - _9516;
                                float _11294 = length(_11293);
                                if (_11294 < 0.00999999977648258209228515625)
                                {
                                    _11286 = vec3(0.0);
                                    break;
                                }
                                vec3 _11299 = _11293 / vec3(_11294);
                                float _11301 = dot(_11299, _20035);
                                float _11305 = clamp(dot(_11299, _20036) * 20.0, 0.0, 1.0);
                                if (_11301 < 0.001000000047497451305389404296875)
                                {
                                    _11287 = true;
                                }
                                else
                                {
                                    _11287 = _11305 <= 0.0;
                                }
                                if (_11287)
                                {
                                    _11286 = vec3(0.0);
                                    break;
                                }
                                float _11317 = atan(SceneWater_1.gWaterLights.data[_9262].w / max(_11294, 5.0));
                                float _11318 = _11317 * _11317;
                                vec2 _11321 = _20039 + vec2(_11318);
                                vec2 _11328 = vec2(dot(_11299, _11276), dot(_11299, _11242)) / vec2(_11301);
                                float _11329 = _11328.x;
                                float _11331 = _11321.x;
                                float _11334 = _11328.y;
                                float _11336 = _11321.y;
                                float _11338 = (1.0 + ((_11329 * _11329) / _11331)) + ((_11334 * _11334) / _11336);
                                vec3 _11349 = SceneWater_1.gWaterLightColors.data[_9262].xyz * ((_11318 * _11305) / (((((sqrt(_11331 * _11336) * _11338) * _11338) * _11301) * _11301) * _11301));
                                if (max(_11349.x, max(_11349.y, _11349.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _11286 = vec3(0.0);
                                    break;
                                }
                                vec3 _11358 = SceneWater_1.gWaterLights.data[_9262].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _11359 = length(_11358);
                                if (_11359 > 0.00999999977648258209228515625)
                                {
                                    _11288 = _11349 * clamp(((textureLod(tex10, vec3((_11358 / vec3(_11359)).xzy), 0.0).w - _11359) / max(SceneWater_1.gWaterLightColors.data[_9262].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _11288 = _11349;
                                }
                                _11286 = _11288;
                                break;
                            } while(false);
                            _9262++;
                            _9261 += _11286;
                            continue;
                        }
                    }
                    else
                    {
                        _9261 = _11227.xyz;
                    }
                    vec4 _11406;
                    do
                    {
                        if (_20099 <= 0.0)
                        {
                            _11406 = vec4(0.0);
                            break;
                        }
                        float _11423 = ((_9824 * SceneWater_1.gWaterSsr.fade.y) * _20098) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20097, 0.0500000007450580596923828125)));
                        vec3 _11407;
                        if (false)
                        {
                            float _11439 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _11448 = clamp(log2(max(max(_11423, _11423 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _11408 = 0;
                            _11407 = vec3(0.0);
                            vec3 _11705;
                            float _11860;
                            float _11877;
                            float _11894;
                            for (;;)
                            {
                                if (!(_11408 < 4))
                                {
                                    break;
                                }
                                vec2 _11469 = vec2(_20096.x, clamp(_20096.y + ((((float(_11408) + _9930) * 0.5) - 1.0) * _11423), SceneWater_1.gWaterSsr.viewport.y, _11439));
                                _11704 = false;
                                do
                                {
                                    float _11718 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20097, 0.0500000007450580596923828125)));
                                    vec2 _11721 = _11469 / SceneWater_1.gWaterSsr.target.xy;
                                    int _11706 = 0;
                                    float _11707 = _11448;
                                    float _11708 = 1.0;
                                    vec3 _11709 = vec3(0.0);
                                    vec2 _11723 = _11469 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_11706 < 8))
                                        {
                                            break;
                                        }
                                        if (_11707 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _11737 = _11707;
                                        vec4 _11738 = textureLod(tex11, _11721, _11737);
                                        float _11865 = (0.25 + (0.0500000007450580596923828125 * _20097)) + (exp2(_11737) * _11718);
                                        float _11867 = abs(_11738.w - _20097);
                                        if (_11867 < (2.0 * _11865))
                                        {
                                            _11860 = clamp(2.0 - (_11867 / _11865), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _11860 = 0.0;
                                        }
                                        float _11745 = _11708;
                                        float _11746 = _11860 * _11745;
                                        vec3 _11750 = _11709 + (_11738.xyz * _11746);
                                        float _11752 = _11745 - _11746;
                                        if (_11752 <= 0.001000000047497451305389404296875)
                                        {
                                            _11704 = true;
                                            _11705 = _11750;
                                            break;
                                        }
                                        _11706++;
                                        _11707 -= 1.0;
                                        _11708 = _11752;
                                        _11709 = _11750;
                                        continue;
                                    }
                                    if (_11704)
                                    {
                                        break;
                                    }
                                    vec4 _11767 = textureLod(tex11, _11721, 0.0);
                                    vec4 _11710 = _11767;
                                    float _11882 = (0.25 + (0.0500000007450580596923828125 * _20097)) + _11718;
                                    float _11884 = abs(_11767.w - _20097);
                                    if (_11884 < (2.0 * _11882))
                                    {
                                        _11877 = clamp(2.0 - (_11884 / _11882), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11877 = 0.0;
                                    }
                                    if (_11877 < 1.0)
                                    {
                                        vec2 _11773 = floor(_11723);
                                        vec2 _11774 = _11723 - _11773;
                                        int _11711 = 0;
                                        vec3 _11713 = vec3(0.0);
                                        float _11712 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_11711 < 4))
                                            {
                                                break;
                                            }
                                            int _11783 = _11711;
                                            vec2 _11789 = vec2(float(_11783 & 1), float(_11783 >> 1));
                                            vec2 _11792 = (_11773 + _11789) + vec2(0.5);
                                            vec4 _11800 = texelFetch(tex11, ivec2(int(_11792.x), int(_11792.y)), 0);
                                            vec2 _11804 = mix(vec2(1.0) - _11774, _11774, _11789);
                                            float _11899 = (0.25 + (0.0500000007450580596923828125 * _20097)) + _11718;
                                            float _11901 = abs(_11800.w - _20097);
                                            if (_11901 < (2.0 * _11899))
                                            {
                                                _11894 = clamp(2.0 - (_11901 / _11899), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _11894 = 0.0;
                                            }
                                            float _11810 = (_11804.x * _11804.y) * _11894;
                                            _11711++;
                                            _11713 += (_11800.xyz * _11810);
                                            _11712 += _11810;
                                            continue;
                                        }
                                        if (_11712 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _11830 = _11710;
                                            vec3 _11833 = mix(_11713 / vec3(_11712), _11830.xyz, vec3(_11877));
                                            vec4 _20713 = _11830;
                                            _20713.x = _11833.x;
                                            _20713.y = _11833.y;
                                            _20713.z = _11833.z;
                                            _11710 = _20713;
                                        }
                                    }
                                    _11704 = true;
                                    _11705 = _11709 + (_11710.xyz * _11708);
                                    break;
                                } while(false);
                                _11408++;
                                _11407 += _11705;
                                continue;
                            }
                            _11407 *= vec3(0.25);
                        }
                        else
                        {
                            _11497 = false;
                            vec3 _11498;
                            do
                            {
                                float _11511 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20097, 0.0500000007450580596923828125)));
                                vec2 _11514 = _20096 / SceneWater_1.gWaterSsr.target.xy;
                                int _11499 = 0;
                                float _11500 = clamp(log2(max(_11423, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _11501 = 1.0;
                                vec3 _11502 = vec3(0.0);
                                vec2 _11516 = _20096 - vec2(0.5);
                                float _11653;
                                for (;;)
                                {
                                    if (!(_11499 < 8))
                                    {
                                        break;
                                    }
                                    if (_11500 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _11530 = _11500;
                                    vec4 _11531 = textureLod(tex11, _11514, _11530);
                                    float _11658 = (0.25 + (0.0500000007450580596923828125 * _20097)) + (exp2(_11530) * _11511);
                                    float _11660 = abs(_11531.w - _20097);
                                    if (_11660 < (2.0 * _11658))
                                    {
                                        _11653 = clamp(2.0 - (_11660 / _11658), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11653 = 0.0;
                                    }
                                    float _11538 = _11501;
                                    float _11539 = _11653 * _11538;
                                    vec3 _11543 = _11502 + (_11531.xyz * _11539);
                                    float _11545 = _11538 - _11539;
                                    if (_11545 <= 0.001000000047497451305389404296875)
                                    {
                                        _11497 = true;
                                        _11498 = _11543;
                                        break;
                                    }
                                    _11499++;
                                    _11500 -= 1.0;
                                    _11501 = _11545;
                                    _11502 = _11543;
                                    continue;
                                }
                                if (_11497)
                                {
                                    break;
                                }
                                vec4 _11560 = textureLod(tex11, _11514, 0.0);
                                vec4 _11503 = _11560;
                                float _11675 = (0.25 + (0.0500000007450580596923828125 * _20097)) + _11511;
                                float _11677 = abs(_11560.w - _20097);
                                float _11670;
                                if (_11677 < (2.0 * _11675))
                                {
                                    _11670 = clamp(2.0 - (_11677 / _11675), 0.0, 1.0);
                                }
                                else
                                {
                                    _11670 = 0.0;
                                }
                                if (_11670 < 1.0)
                                {
                                    vec2 _11566 = floor(_11516);
                                    vec2 _11567 = _11516 - _11566;
                                    int _11504 = 0;
                                    vec3 _11506 = vec3(0.0);
                                    float _11505 = 0.0;
                                    float _11687;
                                    for (;;)
                                    {
                                        if (!(_11504 < 4))
                                        {
                                            break;
                                        }
                                        int _11576 = _11504;
                                        vec2 _11582 = vec2(float(_11576 & 1), float(_11576 >> 1));
                                        vec2 _11585 = (_11566 + _11582) + vec2(0.5);
                                        vec4 _11593 = texelFetch(tex11, ivec2(int(_11585.x), int(_11585.y)), 0);
                                        vec2 _11597 = mix(vec2(1.0) - _11567, _11567, _11582);
                                        float _11692 = (0.25 + (0.0500000007450580596923828125 * _20097)) + _11511;
                                        float _11694 = abs(_11593.w - _20097);
                                        if (_11694 < (2.0 * _11692))
                                        {
                                            _11687 = clamp(2.0 - (_11694 / _11692), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _11687 = 0.0;
                                        }
                                        float _11603 = (_11597.x * _11597.y) * _11687;
                                        _11504++;
                                        _11506 += (_11593.xyz * _11603);
                                        _11505 += _11603;
                                        continue;
                                    }
                                    if (_11505 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _11623 = _11503;
                                        vec3 _11626 = mix(_11506 / vec3(_11505), _11623.xyz, vec3(_11670));
                                        vec4 _20707 = _11623;
                                        _20707.x = _11626.x;
                                        _20707.y = _11626.y;
                                        _20707.z = _11626.z;
                                        _11503 = _20707;
                                    }
                                }
                                _11497 = true;
                                _11498 = _11502 + (_11503.xyz * _11501);
                                break;
                            } while(false);
                            _11407 = _11498;
                        }
                        _11406 = vec4(_11407, _20099);
                        break;
                    } while(false);
                    vec3 _11930;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _11930 = _11406.xyz * _11406.w;
                            break;
                        }
                        _11930 = mix(_9261, _11406.xyz, vec3(_11406.w));
                        break;
                    } while(false);
                    float _9424 = 1.0 - clamp(dot(_9314, _9285), 0.0, 1.0);
                    float _9425 = _9424 * _9424;
                    float _9263;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _9263 = 1.0;
                    }
                    else
                    {
                        _9263 = _5530.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _9425) * _9425) * _9424), SceneWater_1.gWaterParams.y);
                    }
                    _5532 = max(_11930 - vec3(1.0), vec3(0.0)) * _9263;
                    vec3 _11986 = clamp(_11930, vec3(0.0), vec3(1.0));
                    vec3 _11954 = _11986 * 12.9200000762939453125;
                    vec3 _11958 = (pow(_11986, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _11948;
                    if (_11986.x <= 0.003130800090730190277099609375)
                    {
                        _11948 = _11954.x;
                    }
                    else
                    {
                        _11948 = _11958.x;
                    }
                    float _11949;
                    if (_11986.y <= 0.003130800090730190277099609375)
                    {
                        _11949 = _11954.y;
                    }
                    else
                    {
                        _11949 = _11958.y;
                    }
                    float _11950;
                    if (_11986.z <= 0.003130800090730190277099609375)
                    {
                        _11950 = _11954.z;
                    }
                    else
                    {
                        _11950 = _11958.z;
                    }
                    _5530 = vec4(vec3(_11948, _11949, _11950), _9263);
                }
            }
        }
        if (STAGES > 3)
        {
            if (S3_TEX != 0)
            {
                if (_6309 == 3)
                {
                    vec3 _11987;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _11987 = vNormal.xyz;
                    }
                    else
                    {
                        _11987 = _5545;
                    }
                    if (dot(_11987, vView.xyz) > 0.0)
                    {
                        _11987 = -_11987;
                    }
                    vec3 _12191 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12227 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12231 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12235 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12236 = cross(_12231, _12235);
                    vec3 _12245 = vec3(dot(_12191, _12236), dot(_12191, cross(_12235, _12227)), dot(_12191, cross(_12227, _12231))) / vec3(dot(_12227, _12236));
                    vec3 _12012 = -vView.xyz;
                    vec3 _12336 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12340 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12344 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12345 = cross(_12340, _12344);
                    vec3 _12014 = normalize(vec3(dot(_12012, _12345), dot(_12012, cross(_12344, _12336)), dot(_12012, cross(_12336, _12340))) / vec3(dot(_12336, _12345)));
                    vec3 _12445 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12449 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12453 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12454 = cross(_12449, _12453);
                    vec3 _12017 = normalize(vec3(dot(_11987, _12454), dot(_11987, cross(_12453, _12445)), dot(_11987, cross(_12445, _12449))) / vec3(dot(_12445, _12454)));
                    vec3 _12022 = normalize(vec3(_12017.xy * 0.00999999977648258209228515625, _12017.z));
                    vec3 _11988;
                    if (abs(_12022.z) < 0.89999997615814208984375)
                    {
                        _11988 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _11988 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _12031 = normalize(cross(_11988, _12022));
                    vec2 _12035 = _6296 * SceneWater_1.gWaterParams.x;
                    vec3 _12043 = normalize((_12022 + (_12031 * _12035.x)) + (cross(_12022, _12031) * _12035.y));
                    vec3 _12045 = reflect(-_12014, _12043);
                    float _12046 = dot(_12045, _12022);
                    vec3 _11989;
                    if (_12046 < 0.0)
                    {
                        _11989 = normalize(_12045 - (_12022 * (2.0 * _12046)));
                    }
                    else
                    {
                        _11989 = _12045;
                    }
                    float _12553 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _12574 = vec4(_12245, 1.0);
                    vec3 _12582 = vec3(dot(_12574, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_12574, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_12574, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _12621 = _12582 + (vec3(dot(_12022, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_12022, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_12022, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_12582.z))));
                    vec3 _12070 = normalize(vec3(dot(_11989, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_11989, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_11989, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _12659 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _19838;
                    float _19839;
                    float _19840;
                    float _19841;
                    float _19842;
                    do
                    {
                        vec2 _19874 = vec2(0.0);
                        float _19875 = 0.0;
                        float _19876 = 0.0;
                        float _19877 = 0.0;
                        float _19878 = 0.0;
                        bool _12681;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _12681 = true;
                        }
                        else
                        {
                            _12681 = _12553 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_12681)
                        {
                            _12681 = true;
                        }
                        else
                        {
                            _12681 = _12621.z <= 0.0500000007450580596923828125;
                        }
                        if (_12681)
                        {
                            _19838 = _19874;
                            _19839 = _19875;
                            _19840 = _19876;
                            _19841 = _19877;
                            _19842 = _19878;
                            break;
                        }
                        float _12736 = _12070.z;
                        float _12682;
                        if (_12736 < 0.0)
                        {
                            _12682 = min(SceneWater_1.gWaterSsr.params.z, (_12621.z - 0.0500000007450580596923828125) / (-_12736));
                        }
                        else
                        {
                            _12682 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_12682 <= 0.0)
                        {
                            _19838 = _19874;
                            _19839 = _19875;
                            _19840 = _19876;
                            _19841 = _19877;
                            _19842 = _19878;
                            break;
                        }
                        vec3 _12753 = _12621 + (_12070 * _12682);
                        float _13042 = _12621.z;
                        vec3 _13063 = vec3((((vec2(((_12621.x * SceneWater_1.gWaterSsr.projection.x) / _13042) + SceneWater_1.gWaterSsr.projection.z, -(((_12621.y * SceneWater_1.gWaterSsr.projection.y) / _13042) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _13042);
                        float _13070 = _12753.z;
                        vec3 _13091 = vec3((((vec2(((_12753.x * SceneWater_1.gWaterSsr.projection.x) / _13070) + SceneWater_1.gWaterSsr.projection.z, -(((_12753.y * SceneWater_1.gWaterSsr.projection.y) / _13070) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _13070);
                        vec2 _12763 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _12765 = _13063.xy;
                        vec2 _12766 = _13091.xy - _12765;
                        float _12767 = length(_12766);
                        float _13095 = _12766.x;
                        float _13092;
                        if (_13095 > 0.0)
                        {
                            _13092 = min(1.0, (_12763.x - _13063.x) / _13095);
                        }
                        else
                        {
                            if (_13095 < 0.0)
                            {
                                _13092 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _13063.x) / _13095);
                            }
                            else
                            {
                                _13092 = 1.0;
                            }
                        }
                        float _13114 = _12766.y;
                        if (_13114 > 0.0)
                        {
                            _13092 = min(_13092, (_12763.y - _13063.y) / _13114);
                        }
                        else
                        {
                            if (_13114 < 0.0)
                            {
                                _13092 = min(_13092, (SceneWater_1.gWaterSsr.viewport.y - _13063.y) / _13114);
                            }
                        }
                        float _13135 = max(_13092, 0.0);
                        if ((_12767 * _13135) < 1.5)
                        {
                            _19838 = _19874;
                            _19839 = _19875;
                            _19840 = _19876;
                            _19841 = _19877;
                            _19842 = _19878;
                            break;
                        }
                        int _12776 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _12685 = -1.0;
                        _12681 = true;
                        bool _12683 = false;
                        float _12686 = _12621.z;
                        float _12687 = 0.0;
                        bool _12684 = true;
                        float _12688 = 0.0;
                        int _12689 = 0;
                        int _12690 = 0;
                        float _12778 = _13063.z;
                        float _12783 = float(_12776);
                        float _12787 = _13091.z - _12778;
                        float _12691;
                        float _12692;
                        bool _12693;
                        bool _12694;
                        bool _12695;
                        bool _12696;
                        bool _12697;
                        bool _12698;
                        bool _12699;
                        bool _12703;
                        float _12704;
                        float _12705;
                        for (;;)
                        {
                            if (!(_12689 < 128))
                            {
                                _12691 = -1.0;
                                break;
                            }
                            if (_12690 >= _12776)
                            {
                                _12691 = -1.0;
                                break;
                            }
                            float _12806 = (((float(_12690) + 1.0) - _12659) / _12783) * _13135;
                            float _12808 = 1.0 / mix(_12778, _13091.z, _12806);
                            float _12811 = (_12685 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_12681)
                            {
                                _12693 = !_12683;
                            }
                            else
                            {
                                _12693 = false;
                            }
                            if (_12693)
                            {
                                _12694 = _12685 > 0.0;
                            }
                            else
                            {
                                _12694 = false;
                            }
                            if (_12694)
                            {
                                _12695 = _12686 < _12811;
                            }
                            else
                            {
                                _12695 = false;
                            }
                            if (_12695)
                            {
                                _12696 = _12811 < _12808;
                            }
                            else
                            {
                                _12696 = false;
                            }
                            if (_12696)
                            {
                                float _12841 = ((1.0 / _12811) - _12778) / _12787;
                                if (_12841 > _12687)
                                {
                                    _12697 = _12841 < _12806;
                                }
                                else
                                {
                                    _12697 = false;
                                }
                                if (_12697)
                                {
                                    _12691 = _12841;
                                    _12692 = _12811;
                                }
                                else
                                {
                                    _12691 = _12806;
                                    _12692 = _12808;
                                }
                            }
                            else
                            {
                                _12697 = _12696;
                                _12691 = _12806;
                                _12692 = _12808;
                            }
                            if (!_12697)
                            {
                                _12690++;
                            }
                            if ((_12691 * _12767) >= 1.5)
                            {
                                float _12863 = _12691;
                                vec2 _12865 = mix(_12765, _13091.xy, vec2(_12863));
                                vec4 _13145 = texelFetch(tex11, ivec2(int(_12865.x), int(_12865.y)), 0);
                                float _13147 = _13145.w;
                                float _12868 = _12692 - _13147;
                                if (_12868 > 0.0)
                                {
                                    _12698 = _12681;
                                }
                                else
                                {
                                    _12698 = false;
                                }
                                if (_12698)
                                {
                                    _12699 = _12868 < (SceneWater_1.gWaterSsr.params.y + abs(_12692 - _12686));
                                }
                                else
                                {
                                    _12699 = false;
                                }
                                if (_12699)
                                {
                                    float _12700 = _12687;
                                    float _12701 = _12691;
                                    int _12702 = 0;
                                    for (;;)
                                    {
                                        if (!(_12702 < 5))
                                        {
                                            break;
                                        }
                                        float _12899 = (_12700 + _12701) * 0.5;
                                        vec2 _12903 = mix(_12765, _13091.xy, vec2(_12899));
                                        if ((1.0 / mix(_12778, _13091.z, _12899)) > texelFetch(tex11, ivec2(int(_12903.x), int(_12903.y)), 0).w)
                                        {
                                            _12704 = _12700;
                                            _12705 = _12899;
                                        }
                                        else
                                        {
                                            _12704 = _12899;
                                            _12705 = _12701;
                                        }
                                        _12700 = _12704;
                                        _12701 = _12705;
                                        _12702++;
                                        continue;
                                    }
                                    float _12921 = 1.0 / mix(_12778, _13091.z, _12700);
                                    float _12924 = 1.0 / mix(_12778, _13091.z, _12701);
                                    vec2 _12929 = mix(_12765, _13091.xy, vec2(_12701));
                                    if ((_12924 - texelFetch(tex11, ivec2(int(_12929.x), int(_12929.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_12924 - _12921)))
                                    {
                                        vec2 _13175 = mix(_12765, _13091.xy, vec2(_12700)) - vec2(0.5);
                                        vec2 _13176 = floor(_13175);
                                        vec2 _13177 = _13175 - _13176;
                                        vec2 _13179 = _13176 + vec2(0.5);
                                        vec2 _13181 = _13176 + vec2(1.5, 0.5);
                                        float _13183 = _13177.x;
                                        vec2 _13185 = _13176 + vec2(0.5, 1.5);
                                        vec2 _13187 = _13176 + vec2(1.5);
                                        float _12939 = _12921 - mix(mix(texelFetch(tex11, ivec2(int(_13179.x), int(_13179.y)), 0).w, texelFetch(tex11, ivec2(int(_13181.x), int(_13181.y)), 0).w, _13183), mix(texelFetch(tex11, ivec2(int(_13185.x), int(_13185.y)), 0).w, texelFetch(tex11, ivec2(int(_13187.x), int(_13187.y)), 0).w, _13183), _13177.y);
                                        vec2 _13243 = mix(_12765, _13091.xy, vec2(_12701)) - vec2(0.5);
                                        vec2 _13244 = floor(_13243);
                                        vec2 _13245 = _13243 - _13244;
                                        vec2 _13247 = _13244 + vec2(0.5);
                                        vec2 _13249 = _13244 + vec2(1.5, 0.5);
                                        float _13251 = _13245.x;
                                        vec2 _13253 = _13244 + vec2(0.5, 1.5);
                                        vec2 _13255 = _13244 + vec2(1.5);
                                        float _12944 = _12924 - mix(mix(texelFetch(tex11, ivec2(int(_13247.x), int(_13247.y)), 0).w, texelFetch(tex11, ivec2(int(_13249.x), int(_13249.y)), 0).w, _13251), mix(texelFetch(tex11, ivec2(int(_13253.x), int(_13253.y)), 0).w, texelFetch(tex11, ivec2(int(_13255.x), int(_13255.y)), 0).w, _13251), _13245.y);
                                        if (_12944 > _12939)
                                        {
                                            _12685 = max(_12700 + ((_12701 - _12700) * clamp((-_12939) / (_12944 - _12939), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _12685 = _12701;
                                        }
                                        _12691 = _12685;
                                        break;
                                    }
                                }
                                bool _12964 = _12868 <= 0.0;
                                if (_12684)
                                {
                                    _12703 = _12964;
                                }
                                else
                                {
                                    _12703 = false;
                                }
                                _12684 = _12703;
                                _12685 = _13147;
                                _12681 = _12964;
                            }
                            if (_12684)
                            {
                                _12688 = _12691;
                            }
                            _12683 = _12697;
                            _12686 = _12692;
                            _12687 = _12691;
                            _12689++;
                            continue;
                        }
                        if (_12691 < 0.0)
                        {
                            float _13314 = _12621.z;
                            float _13315 = _12753.z - _13314;
                            float _13308;
                            if (abs(_13315) > 9.9999997473787516355514526367188e-05)
                            {
                                _13308 = clamp(((1.0 / mix(_12778, _13091.z, _12688)) - _13314) / _13315, 0.0, 1.0);
                            }
                            else
                            {
                                _13308 = _12688;
                            }
                            float _13325 = _13308 * _12682;
                            _19878 = _13325;
                            _19838 = _19874;
                            _19839 = _19875;
                            _19840 = _19876;
                            _19841 = _19877;
                            _19842 = _13325;
                            break;
                        }
                        vec2 _19903 = mix(_12765, _13091.xy, vec2(_12691));
                        float _19904 = 1.0 / mix(_12778, _13091.z, _12691);
                        float _13332 = _12621.z;
                        float _13333 = _12753.z - _13332;
                        float _13326;
                        if (abs(_13333) > 9.9999997473787516355514526367188e-05)
                        {
                            _13326 = clamp(((1.0 / mix(_12778, _13091.z, _12691)) - _13332) / _13333, 0.0, 1.0);
                        }
                        else
                        {
                            _13326 = _12691;
                        }
                        float _13343 = _13326 * _12682;
                        float _19905 = _13343;
                        float _19907 = _13343;
                        vec2 _13010 = min(_19903 - SceneWater_1.gWaterSsr.viewport.xy, _12763 - _19903) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _12692 = clamp(min(_13010.x, _13010.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _12692 = 1.0;
                        }
                        _19838 = _19903;
                        _19839 = _19904;
                        _19840 = _19905;
                        _19841 = ((_12692 * clamp((_12736 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_19905 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _12553));
                        _19842 = _19907;
                        break;
                    } while(false);
                    vec3 _19804;
                    bool _19805;
                    do
                    {
                        vec3 _19817 = _11989;
                        bool _19818 = false;
                        if (_19840 > 0.0)
                        {
                            vec3 _13357 = (_12245 + (_11989 * _19840)) - SceneWater_1.gWaterProbe.xyz;
                            float _13358 = length(_13357);
                            if (_13358 > 0.5)
                            {
                                vec3 _13362 = _13357 / vec3(_13358);
                                _19817 = _13362;
                                _19804 = _13362;
                                _19805 = _19818;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _13390;
                            do
                            {
                                vec3 _13391 = _12245;
                                int _13400 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_13400 == 1)
                                {
                                    vec3 _13410 = _13391;
                                    vec2 _13416 = abs(_13410.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _13421 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_13416.x, _13416.y));
                                    if (_13421 <= 0.0)
                                    {
                                        _13390 = _11989;
                                        break;
                                    }
                                    vec3 _13426 = _13391;
                                    _13426.z = clamp(_13426.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _13391 = _13426;
                                    float _13392;
                                    if (abs(_11989.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13392 = _11989.x;
                                    }
                                    else
                                    {
                                        _13392 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13393;
                                    if (abs(_11989.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13393 = _11989.y;
                                    }
                                    else
                                    {
                                        _13393 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13394;
                                    if (abs(_11989.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13394 = _11989.z;
                                    }
                                    else
                                    {
                                        _13394 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13451 = _13392;
                                    vec3 _13454 = vec3(_13451, _13393, _13394);
                                    vec3 _13461 = max((SceneWater_1.gWaterBoxMax.xyz - _13391) / _13454, (SceneWater_1.gWaterBoxMin.xyz - _13391) / _13454);
                                    float _13466 = min(_13461.x, min(_13461.y, _13461.z));
                                    if (_13466 <= 0.0)
                                    {
                                        _13390 = _11989;
                                        break;
                                    }
                                    vec3 _13474 = normalize((_13391 + (_11989 * _13466)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_11989.z > 0.0)
                                    {
                                        _13392 = _13421 * clamp((_13474.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _13392 = _13421;
                                    }
                                    _13390 = normalize(mix(_11989, _13474, vec3(_13392)));
                                    break;
                                }
                                if (_13400 == 2)
                                {
                                    vec3 _13498;
                                    do
                                    {
                                        vec3 _13502 = _13391 - SceneWater_1.gWaterProbe.xyz;
                                        float _13503 = dot(_13502, _11989);
                                        float _13506 = dot(_13502, _13502) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_13506 >= 0.0)
                                        {
                                            _13498 = _11989;
                                            break;
                                        }
                                        _13498 = normalize(_13502 + (_11989 * ((-_13503) + sqrt(max((_13503 * _13503) - _13506, 0.0)))));
                                        break;
                                    } while(false);
                                    _13390 = _13498;
                                    break;
                                }
                                _13390 = _11989;
                                break;
                            } while(false);
                            _19817 = _13390;
                            _19804 = _13390;
                            _19805 = _19818;
                            break;
                        }
                        _13521 = false;
                        vec3 _13347;
                        bool _13522;
                        do
                        {
                            _13347 = _11989;
                            float _13672 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _13536 = _12245 - SceneWater_1.gWaterProbe.xyz;
                            float _13538 = max(length(_13536), 0.5);
                            float _13523;
                            if (length(_13536) > 0.5)
                            {
                                _13523 = length(_13536) - textureLod(tex10, vec3(_13536.xzy), 0.0).w;
                            }
                            else
                            {
                                _13523 = -1.0;
                            }
                            float _13524;
                            if (_19842 > 0.0)
                            {
                                vec3 _13550 = _13536 + (_11989 * _19842);
                                vec3 _13703 = vec3(_13550.xzy);
                                vec3 _13705;
                                do
                                {
                                    vec3 _13709 = abs(_13703);
                                    float _13710 = _13709.x;
                                    float _13711 = _13709.y;
                                    float _13714 = max(_13710, max(_13711, _13709.z));
                                    vec3 _13716 = _13703 / vec3(_13714);
                                    vec3 _13731 = (((min(floor(((_13716 * 0.5) + vec3(0.5)) * _13672), vec3(_13672 - 1.0)) + vec3(0.5)) / vec3(_13672)) * 2.0) - vec3(1.0);
                                    if (_13710 >= _13714)
                                    {
                                        _13705 = vec3(_13716.x, _13731.yz);
                                        break;
                                    }
                                    if (_13711 >= _13714)
                                    {
                                        _13705 = vec3(_13731.x, _13716.y, _13731.z);
                                        break;
                                    }
                                    _13705 = vec3(_13731.xy, _13716.z);
                                    break;
                                } while(false);
                                _13523 = _19842;
                                _13524 = length(_13550) - textureLod(tex10, _13705, 0.0).w;
                            }
                            else
                            {
                                float _13547 = _13523;
                                _13523 = 0.0;
                                _13524 = _13547;
                            }
                            int _13525 = 1;
                            bool _13526;
                            float _13531;
                            vec3 _13769;
                            vec3 _13833;
                            for (;;)
                            {
                                bool _13555_ladder_break = false;
                                do
                                {
                                    if (!(_13525 <= 12))
                                    {
                                        _13555_ladder_break = true;
                                        break;
                                    }
                                    float _13564 = float(_13525) * 0.07916666567325592041015625;
                                    float _13567 = (_13538 * _13564) / (1.0 - _13564);
                                    if (_13567 <= _13523)
                                    {
                                        break;
                                    }
                                    vec3 _13573 = _13536 + (_11989 * _13567);
                                    vec3 _13767 = vec3(_13573.xzy);
                                    do
                                    {
                                        vec3 _13773 = abs(_13767);
                                        float _13774 = _13773.x;
                                        float _13775 = _13773.y;
                                        float _13778 = max(_13774, max(_13775, _13773.z));
                                        vec3 _13780 = _13767 / vec3(_13778);
                                        vec3 _13795 = (((min(floor(((_13780 * 0.5) + vec3(0.5)) * _13672), vec3(_13672 - 1.0)) + vec3(0.5)) / vec3(_13672)) * 2.0) - vec3(1.0);
                                        if (_13774 >= _13778)
                                        {
                                            _13769 = vec3(_13780.x, _13795.yz);
                                            break;
                                        }
                                        if (_13775 >= _13778)
                                        {
                                            _13769 = vec3(_13795.x, _13780.y, _13795.z);
                                            break;
                                        }
                                        _13769 = vec3(_13795.xy, _13780.z);
                                        break;
                                    } while(false);
                                    float _13761 = length(_13573) - textureLod(tex10, _13769, 0.0).w;
                                    if (_13761 >= 0.0)
                                    {
                                        _13526 = _13524 < 0.0;
                                    }
                                    else
                                    {
                                        _13526 = false;
                                    }
                                    if (_13526)
                                    {
                                        float _13527 = _13523;
                                        float _13528 = _13567;
                                        float _13529 = _13761;
                                        int _13530 = 0;
                                        for (;;)
                                        {
                                            if (!(_13530 < 5))
                                            {
                                                break;
                                            }
                                            float _13593 = _13528;
                                            float _13595 = (_13527 + _13593) * 0.5;
                                            vec3 _13597 = _13536 + (_11989 * _13595);
                                            vec3 _13831 = vec3(_13597.xzy);
                                            do
                                            {
                                                vec3 _13837 = abs(_13831);
                                                float _13838 = _13837.x;
                                                float _13839 = _13837.y;
                                                float _13842 = max(_13838, max(_13839, _13837.z));
                                                vec3 _13844 = _13831 / vec3(_13842);
                                                vec3 _13859 = (((min(floor(((_13844 * 0.5) + vec3(0.5)) * _13672), vec3(_13672 - 1.0)) + vec3(0.5)) / vec3(_13672)) * 2.0) - vec3(1.0);
                                                if (_13838 >= _13842)
                                                {
                                                    _13833 = vec3(_13844.x, _13859.yz);
                                                    break;
                                                }
                                                if (_13839 >= _13842)
                                                {
                                                    _13833 = vec3(_13859.x, _13844.y, _13859.z);
                                                    break;
                                                }
                                                _13833 = vec3(_13859.xy, _13844.z);
                                                break;
                                            } while(false);
                                            float _13825 = length(_13597) - textureLod(tex10, _13833, 0.0).w;
                                            if (_13825 >= 0.0)
                                            {
                                                _13528 = _13595;
                                                _13529 = _13825;
                                            }
                                            else
                                            {
                                                _13527 = _13595;
                                            }
                                            _13530++;
                                            continue;
                                        }
                                        vec3 _13611 = _13536 + (_11989 * _13528);
                                        if (_13529 <= ((0.5 + ((length(_13611) * 12.0) / _13672)) + (_13528 - _13527)))
                                        {
                                            vec3 _13626 = _13536 + (_11989 * _13527);
                                            float _13888 = length(_13626) - textureLod(tex10, vec3(_13626.xzy), 0.0).w;
                                            float _13903 = length(_13611) - textureLod(tex10, vec3(_13611.xzy), 0.0).w;
                                            if (_13903 > _13888)
                                            {
                                                _13531 = max(_13527 + ((_13528 - _13527) * clamp((-_13888) / (_13903 - _13888), -1.0, 2.0)), 0.5 * _13528);
                                            }
                                            else
                                            {
                                                _13531 = _13528;
                                            }
                                            _13347 = _13536 + (_11989 * _13531);
                                            _13521 = true;
                                            _13522 = true;
                                            _13555_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _13523 = _13567;
                                    _13524 = _13761;
                                    break;
                                } while(false);
                                if (_13555_ladder_break)
                                {
                                    break;
                                }
                                _13525++;
                                continue;
                            }
                            if (_13521)
                            {
                                break;
                            }
                            _13521 = true;
                            _13522 = false;
                            break;
                        } while(false);
                        if (_13522)
                        {
                            vec3 _13377 = normalize(_13347);
                            _19817 = _13377;
                            _19804 = _13377;
                            _19805 = _19818;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _19818 = true;
                            vec3 _13911;
                            do
                            {
                                vec3 _13915 = _12245 - SceneWater_1.gWaterFarProbe.xyz;
                                float _13916 = dot(_13915, _11989);
                                float _13919 = dot(_13915, _13915) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_13919 >= 0.0)
                                {
                                    _13911 = _11989;
                                    break;
                                }
                                _13911 = normalize(_13915 + (_11989 * ((-_13916) + sqrt(max((_13916 * _13916) - _13919, 0.0)))));
                                break;
                            } while(false);
                            _19817 = _13911;
                        }
                        _19804 = _19817;
                        _19805 = _19818;
                        break;
                    } while(false);
                    vec3 _13939 = vec3(_19804.xzy);
                    float _13954 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _13956;
                    do
                    {
                        if (_19805)
                        {
                            _13956 = textureLod(tex14, _13939, _13954);
                            break;
                        }
                        _13956 = textureLod(tex10, _13939, _13954);
                        break;
                    } while(false);
                    vec3 _11990;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _13976 = vec2(max(_12553, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _19777 = _11989;
                        vec3 _19778 = _12022;
                        vec2 _19781 = _13976 * _13976;
                        vec3 _13983 = _12022 - (_11989 * dot(_12022, _11989));
                        float _13984 = length(_13983);
                        vec3 _13971;
                        if (_13984 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_11989.z) < 0.89999997615814208984375)
                            {
                                _13971 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _13971 = vec3(1.0, 0.0, 0.0);
                            }
                            _13971 = normalize(cross(cross(_11989, _13971), _11989));
                        }
                        else
                        {
                            _13971 = _13983 / vec3(_13984);
                        }
                        vec3 _14005 = cross(_11989, _13971);
                        int _11991 = 0;
                        _11990 = _13956.xyz;
                        vec3 _14015;
                        bool _14016;
                        vec3 _14017;
                        for (;;)
                        {
                            if (!(_11991 < 32))
                            {
                                break;
                            }
                            if (_11991 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _14022 = SceneWater_1.gWaterLights.data[_11991].xyz - _12245;
                                float _14023 = length(_14022);
                                if (_14023 < 0.00999999977648258209228515625)
                                {
                                    _14015 = vec3(0.0);
                                    break;
                                }
                                vec3 _14028 = _14022 / vec3(_14023);
                                float _14030 = dot(_14028, _19777);
                                float _14034 = clamp(dot(_14028, _19778) * 20.0, 0.0, 1.0);
                                if (_14030 < 0.001000000047497451305389404296875)
                                {
                                    _14016 = true;
                                }
                                else
                                {
                                    _14016 = _14034 <= 0.0;
                                }
                                if (_14016)
                                {
                                    _14015 = vec3(0.0);
                                    break;
                                }
                                float _14046 = atan(SceneWater_1.gWaterLights.data[_11991].w / max(_14023, 5.0));
                                float _14047 = _14046 * _14046;
                                vec2 _14050 = _19781 + vec2(_14047);
                                vec2 _14057 = vec2(dot(_14028, _14005), dot(_14028, _13971)) / vec2(_14030);
                                float _14058 = _14057.x;
                                float _14060 = _14050.x;
                                float _14063 = _14057.y;
                                float _14065 = _14050.y;
                                float _14067 = (1.0 + ((_14058 * _14058) / _14060)) + ((_14063 * _14063) / _14065);
                                vec3 _14078 = SceneWater_1.gWaterLightColors.data[_11991].xyz * ((_14047 * _14034) / (((((sqrt(_14060 * _14065) * _14067) * _14067) * _14030) * _14030) * _14030));
                                if (max(_14078.x, max(_14078.y, _14078.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _14015 = vec3(0.0);
                                    break;
                                }
                                vec3 _14087 = SceneWater_1.gWaterLights.data[_11991].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _14088 = length(_14087);
                                if (_14088 > 0.00999999977648258209228515625)
                                {
                                    _14017 = _14078 * clamp(((textureLod(tex10, vec3((_14087 / vec3(_14088)).xzy), 0.0).w - _14088) / max(SceneWater_1.gWaterLightColors.data[_11991].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _14017 = _14078;
                                }
                                _14015 = _14017;
                                break;
                            } while(false);
                            _11991++;
                            _11990 += _14015;
                            continue;
                        }
                    }
                    else
                    {
                        _11990 = _13956.xyz;
                    }
                    vec4 _14135;
                    do
                    {
                        if (_19841 <= 0.0)
                        {
                            _14135 = vec4(0.0);
                            break;
                        }
                        float _14152 = ((_12553 * SceneWater_1.gWaterSsr.fade.y) * _19840) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19839, 0.0500000007450580596923828125)));
                        vec3 _14136;
                        if (false)
                        {
                            float _14168 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _14177 = clamp(log2(max(max(_14152, _14152 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _14137 = 0;
                            _14136 = vec3(0.0);
                            vec3 _14434;
                            float _14589;
                            float _14606;
                            float _14623;
                            for (;;)
                            {
                                if (!(_14137 < 4))
                                {
                                    break;
                                }
                                vec2 _14198 = vec2(_19838.x, clamp(_19838.y + ((((float(_14137) + _12659) * 0.5) - 1.0) * _14152), SceneWater_1.gWaterSsr.viewport.y, _14168));
                                _14433 = false;
                                do
                                {
                                    float _14447 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19839, 0.0500000007450580596923828125)));
                                    vec2 _14450 = _14198 / SceneWater_1.gWaterSsr.target.xy;
                                    int _14435 = 0;
                                    float _14436 = _14177;
                                    float _14437 = 1.0;
                                    vec3 _14438 = vec3(0.0);
                                    vec2 _14452 = _14198 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_14435 < 8))
                                        {
                                            break;
                                        }
                                        if (_14436 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _14466 = _14436;
                                        vec4 _14467 = textureLod(tex11, _14450, _14466);
                                        float _14594 = (0.25 + (0.0500000007450580596923828125 * _19839)) + (exp2(_14466) * _14447);
                                        float _14596 = abs(_14467.w - _19839);
                                        if (_14596 < (2.0 * _14594))
                                        {
                                            _14589 = clamp(2.0 - (_14596 / _14594), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _14589 = 0.0;
                                        }
                                        float _14474 = _14437;
                                        float _14475 = _14589 * _14474;
                                        vec3 _14479 = _14438 + (_14467.xyz * _14475);
                                        float _14481 = _14474 - _14475;
                                        if (_14481 <= 0.001000000047497451305389404296875)
                                        {
                                            _14433 = true;
                                            _14434 = _14479;
                                            break;
                                        }
                                        _14435++;
                                        _14436 -= 1.0;
                                        _14437 = _14481;
                                        _14438 = _14479;
                                        continue;
                                    }
                                    if (_14433)
                                    {
                                        break;
                                    }
                                    vec4 _14496 = textureLod(tex11, _14450, 0.0);
                                    vec4 _14439 = _14496;
                                    float _14611 = (0.25 + (0.0500000007450580596923828125 * _19839)) + _14447;
                                    float _14613 = abs(_14496.w - _19839);
                                    if (_14613 < (2.0 * _14611))
                                    {
                                        _14606 = clamp(2.0 - (_14613 / _14611), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _14606 = 0.0;
                                    }
                                    if (_14606 < 1.0)
                                    {
                                        vec2 _14502 = floor(_14452);
                                        vec2 _14503 = _14452 - _14502;
                                        int _14440 = 0;
                                        vec3 _14442 = vec3(0.0);
                                        float _14441 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_14440 < 4))
                                            {
                                                break;
                                            }
                                            int _14512 = _14440;
                                            vec2 _14518 = vec2(float(_14512 & 1), float(_14512 >> 1));
                                            vec2 _14521 = (_14502 + _14518) + vec2(0.5);
                                            vec4 _14529 = texelFetch(tex11, ivec2(int(_14521.x), int(_14521.y)), 0);
                                            vec2 _14533 = mix(vec2(1.0) - _14503, _14503, _14518);
                                            float _14628 = (0.25 + (0.0500000007450580596923828125 * _19839)) + _14447;
                                            float _14630 = abs(_14529.w - _19839);
                                            if (_14630 < (2.0 * _14628))
                                            {
                                                _14623 = clamp(2.0 - (_14630 / _14628), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _14623 = 0.0;
                                            }
                                            float _14539 = (_14533.x * _14533.y) * _14623;
                                            _14440++;
                                            _14442 += (_14529.xyz * _14539);
                                            _14441 += _14539;
                                            continue;
                                        }
                                        if (_14441 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _14559 = _14439;
                                            vec3 _14562 = mix(_14442 / vec3(_14441), _14559.xyz, vec3(_14606));
                                            vec4 _20727 = _14559;
                                            _20727.x = _14562.x;
                                            _20727.y = _14562.y;
                                            _20727.z = _14562.z;
                                            _14439 = _20727;
                                        }
                                    }
                                    _14433 = true;
                                    _14434 = _14438 + (_14439.xyz * _14437);
                                    break;
                                } while(false);
                                _14137++;
                                _14136 += _14434;
                                continue;
                            }
                            _14136 *= vec3(0.25);
                        }
                        else
                        {
                            _14226 = false;
                            vec3 _14227;
                            do
                            {
                                float _14240 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19839, 0.0500000007450580596923828125)));
                                vec2 _14243 = _19838 / SceneWater_1.gWaterSsr.target.xy;
                                int _14228 = 0;
                                float _14229 = clamp(log2(max(_14152, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _14230 = 1.0;
                                vec3 _14231 = vec3(0.0);
                                vec2 _14245 = _19838 - vec2(0.5);
                                float _14382;
                                for (;;)
                                {
                                    if (!(_14228 < 8))
                                    {
                                        break;
                                    }
                                    if (_14229 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _14259 = _14229;
                                    vec4 _14260 = textureLod(tex11, _14243, _14259);
                                    float _14387 = (0.25 + (0.0500000007450580596923828125 * _19839)) + (exp2(_14259) * _14240);
                                    float _14389 = abs(_14260.w - _19839);
                                    if (_14389 < (2.0 * _14387))
                                    {
                                        _14382 = clamp(2.0 - (_14389 / _14387), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _14382 = 0.0;
                                    }
                                    float _14267 = _14230;
                                    float _14268 = _14382 * _14267;
                                    vec3 _14272 = _14231 + (_14260.xyz * _14268);
                                    float _14274 = _14267 - _14268;
                                    if (_14274 <= 0.001000000047497451305389404296875)
                                    {
                                        _14226 = true;
                                        _14227 = _14272;
                                        break;
                                    }
                                    _14228++;
                                    _14229 -= 1.0;
                                    _14230 = _14274;
                                    _14231 = _14272;
                                    continue;
                                }
                                if (_14226)
                                {
                                    break;
                                }
                                vec4 _14289 = textureLod(tex11, _14243, 0.0);
                                vec4 _14232 = _14289;
                                float _14404 = (0.25 + (0.0500000007450580596923828125 * _19839)) + _14240;
                                float _14406 = abs(_14289.w - _19839);
                                float _14399;
                                if (_14406 < (2.0 * _14404))
                                {
                                    _14399 = clamp(2.0 - (_14406 / _14404), 0.0, 1.0);
                                }
                                else
                                {
                                    _14399 = 0.0;
                                }
                                if (_14399 < 1.0)
                                {
                                    vec2 _14295 = floor(_14245);
                                    vec2 _14296 = _14245 - _14295;
                                    int _14233 = 0;
                                    vec3 _14235 = vec3(0.0);
                                    float _14234 = 0.0;
                                    float _14416;
                                    for (;;)
                                    {
                                        if (!(_14233 < 4))
                                        {
                                            break;
                                        }
                                        int _14305 = _14233;
                                        vec2 _14311 = vec2(float(_14305 & 1), float(_14305 >> 1));
                                        vec2 _14314 = (_14295 + _14311) + vec2(0.5);
                                        vec4 _14322 = texelFetch(tex11, ivec2(int(_14314.x), int(_14314.y)), 0);
                                        vec2 _14326 = mix(vec2(1.0) - _14296, _14296, _14311);
                                        float _14421 = (0.25 + (0.0500000007450580596923828125 * _19839)) + _14240;
                                        float _14423 = abs(_14322.w - _19839);
                                        if (_14423 < (2.0 * _14421))
                                        {
                                            _14416 = clamp(2.0 - (_14423 / _14421), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _14416 = 0.0;
                                        }
                                        float _14332 = (_14326.x * _14326.y) * _14416;
                                        _14233++;
                                        _14235 += (_14322.xyz * _14332);
                                        _14234 += _14332;
                                        continue;
                                    }
                                    if (_14234 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _14352 = _14232;
                                        vec3 _14355 = mix(_14235 / vec3(_14234), _14352.xyz, vec3(_14399));
                                        vec4 _20721 = _14352;
                                        _20721.x = _14355.x;
                                        _20721.y = _14355.y;
                                        _20721.z = _14355.z;
                                        _14232 = _20721;
                                    }
                                }
                                _14226 = true;
                                _14227 = _14231 + (_14232.xyz * _14230);
                                break;
                            } while(false);
                            _14136 = _14227;
                        }
                        _14135 = vec4(_14136, _19841);
                        break;
                    } while(false);
                    vec3 _14659;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _14659 = _14135.xyz * _14135.w;
                            break;
                        }
                        _14659 = mix(_11990, _14135.xyz, vec3(_14135.w));
                        break;
                    } while(false);
                    float _12153 = 1.0 - clamp(dot(_12043, _12014), 0.0, 1.0);
                    float _12154 = _12153 * _12153;
                    float _11992;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _11992 = 1.0;
                    }
                    else
                    {
                        _11992 = _5531.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _12154) * _12154) * _12153), SceneWater_1.gWaterParams.y);
                    }
                    _5532 = max(_14659 - vec3(1.0), vec3(0.0)) * _11992;
                    vec3 _14715 = clamp(_14659, vec3(0.0), vec3(1.0));
                    vec3 _14683 = _14715 * 12.9200000762939453125;
                    vec3 _14687 = (pow(_14715, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _14677;
                    if (_14715.x <= 0.003130800090730190277099609375)
                    {
                        _14677 = _14683.x;
                    }
                    else
                    {
                        _14677 = _14687.x;
                    }
                    float _14678;
                    if (_14715.y <= 0.003130800090730190277099609375)
                    {
                        _14678 = _14683.y;
                    }
                    else
                    {
                        _14678 = _14687.y;
                    }
                    float _14679;
                    if (_14715.z <= 0.003130800090730190277099609375)
                    {
                        _14679 = _14683.z;
                    }
                    else
                    {
                        _14679 = _14687.z;
                    }
                    _5531 = vec4(vec3(_14677, _14678, _14679), _11992);
                }
            }
        }
        break;
    } while(false);
    if (lit)
    {
        _5523 = _203;
    }
    else
    {
        _5523 = vDiffuse;
    }
    vec4 _14716;
    if (STAGES > 0)
    {
        int _14756 = S0_COLOR_ARG1 & 15;
        vec4 _14753;
        if (_14756 == 0)
        {
            _14753 = _5523;
        }
        else
        {
            if (_14756 == 2)
            {
                _14753 = _6032;
            }
            else
            {
                if (_14756 == 3)
                {
                    _14753 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14753 = _5523;
                }
            }
        }
        int _14773 = S0_COLOR_ARG2 & 15;
        vec4 _14770;
        if (_14773 == 0)
        {
            _14770 = _5523;
        }
        else
        {
            if (_14773 == 2)
            {
                _14770 = _6032;
            }
            else
            {
                if (_14773 == 3)
                {
                    _14770 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14770 = _5523;
                }
            }
        }
        vec4 _14787;
        if (S0_COLOR_OP == 2)
        {
            _14787 = _14753;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _14787 = _14770;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _14787 = _14753 * _14770;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _14787 = (_14753 * _14770) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _14787 = _14753 + _14770;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _14787 = mix(_14770, _14753, vec4(_6032.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _14787 = mix(_14770, _14753, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _14787 = mix(_14770, _14753, vec4(_5523.w));
                                    }
                                    else
                                    {
                                        _14787 = _5523;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _14839 = S0_ALPHA_ARG1 & 15;
        vec4 _14836;
        if (_14839 == 0)
        {
            _14836 = _5523;
        }
        else
        {
            if (_14839 == 2)
            {
                _14836 = _6032;
            }
            else
            {
                if (_14839 == 3)
                {
                    _14836 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14836 = _5523;
                }
            }
        }
        int _14856 = S0_ALPHA_ARG2 & 15;
        vec4 _14853;
        if (_14856 == 0)
        {
            _14853 = _5523;
        }
        else
        {
            if (_14856 == 2)
            {
                _14853 = _6032;
            }
            else
            {
                if (_14856 == 3)
                {
                    _14853 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14853 = _5523;
                }
            }
        }
        vec4 _14870;
        if (S0_ALPHA_OP == 2)
        {
            _14870 = _14836;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _14870 = _14853;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _14870 = _14836 * _14853;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _14870 = (_14836 * _14853) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _14870 = _14836 + _14853;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _14870 = mix(_14853, _14836, vec4(_6032.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _14870 = mix(_14853, _14836, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _14870 = mix(_14853, _14836, vec4(_5523.w));
                                    }
                                    else
                                    {
                                        _14870 = _5523;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14716 = vec4(_14787.xyz, _14870.w);
    }
    else
    {
        _14716 = _5523;
    }
    if (STAGES > 1)
    {
        int _14933 = S1_COLOR_ARG1 & 15;
        vec4 _14930;
        if (_14933 == 0)
        {
            _14930 = _5523;
        }
        else
        {
            if (_14933 == 2)
            {
                _14930 = _5529;
            }
            else
            {
                if (_14933 == 3)
                {
                    _14930 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14930 = _14716;
                }
            }
        }
        int _14950 = S1_COLOR_ARG2 & 15;
        vec4 _14947;
        if (_14950 == 0)
        {
            _14947 = _5523;
        }
        else
        {
            if (_14950 == 2)
            {
                _14947 = _5529;
            }
            else
            {
                if (_14950 == 3)
                {
                    _14947 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14947 = _14716;
                }
            }
        }
        vec4 _14964;
        if (S1_COLOR_OP == 2)
        {
            _14964 = _14930;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _14964 = _14947;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _14964 = _14930 * _14947;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _14964 = (_14930 * _14947) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _14964 = _14930 + _14947;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _14964 = mix(_14947, _14930, vec4(_5529.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _14964 = mix(_14947, _14930, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _14964 = mix(_14947, _14930, vec4(_14716.w));
                                    }
                                    else
                                    {
                                        _14964 = _14716;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15016 = S1_ALPHA_ARG1 & 15;
        vec4 _15013;
        if (_15016 == 0)
        {
            _15013 = _5523;
        }
        else
        {
            if (_15016 == 2)
            {
                _15013 = _5529;
            }
            else
            {
                if (_15016 == 3)
                {
                    _15013 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15013 = _14716;
                }
            }
        }
        int _15033 = S1_ALPHA_ARG2 & 15;
        vec4 _15030;
        if (_15033 == 0)
        {
            _15030 = _5523;
        }
        else
        {
            if (_15033 == 2)
            {
                _15030 = _5529;
            }
            else
            {
                if (_15033 == 3)
                {
                    _15030 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15030 = _14716;
                }
            }
        }
        vec4 _15047;
        if (S1_ALPHA_OP == 2)
        {
            _15047 = _15013;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _15047 = _15030;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _15047 = _15013 * _15030;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _15047 = (_15013 * _15030) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _15047 = _15013 + _15030;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _15047 = mix(_15030, _15013, vec4(_5529.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _15047 = mix(_15030, _15013, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _15047 = mix(_15030, _15013, vec4(_14716.w));
                                    }
                                    else
                                    {
                                        _15047 = _14716;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14716 = vec4(_14964.xyz, _15047.w);
    }
    if (STAGES > 2)
    {
        int _15110 = S2_COLOR_ARG1 & 15;
        vec4 _15107;
        if (_15110 == 0)
        {
            _15107 = _5523;
        }
        else
        {
            if (_15110 == 2)
            {
                _15107 = _5530;
            }
            else
            {
                if (_15110 == 3)
                {
                    _15107 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15107 = _14716;
                }
            }
        }
        int _15127 = S2_COLOR_ARG2 & 15;
        vec4 _15124;
        if (_15127 == 0)
        {
            _15124 = _5523;
        }
        else
        {
            if (_15127 == 2)
            {
                _15124 = _5530;
            }
            else
            {
                if (_15127 == 3)
                {
                    _15124 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15124 = _14716;
                }
            }
        }
        vec4 _15141;
        if (S2_COLOR_OP == 2)
        {
            _15141 = _15107;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _15141 = _15124;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _15141 = _15107 * _15124;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _15141 = (_15107 * _15124) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _15141 = _15107 + _15124;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _15141 = mix(_15124, _15107, vec4(_5530.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _15141 = mix(_15124, _15107, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _15141 = mix(_15124, _15107, vec4(_14716.w));
                                    }
                                    else
                                    {
                                        _15141 = _14716;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15193 = S2_ALPHA_ARG1 & 15;
        vec4 _15190;
        if (_15193 == 0)
        {
            _15190 = _5523;
        }
        else
        {
            if (_15193 == 2)
            {
                _15190 = _5530;
            }
            else
            {
                if (_15193 == 3)
                {
                    _15190 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15190 = _14716;
                }
            }
        }
        int _15210 = S2_ALPHA_ARG2 & 15;
        vec4 _15207;
        if (_15210 == 0)
        {
            _15207 = _5523;
        }
        else
        {
            if (_15210 == 2)
            {
                _15207 = _5530;
            }
            else
            {
                if (_15210 == 3)
                {
                    _15207 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15207 = _14716;
                }
            }
        }
        vec4 _15224;
        if (S2_ALPHA_OP == 2)
        {
            _15224 = _15190;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _15224 = _15207;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _15224 = _15190 * _15207;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _15224 = (_15190 * _15207) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _15224 = _15190 + _15207;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _15224 = mix(_15207, _15190, vec4(_5530.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _15224 = mix(_15207, _15190, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _15224 = mix(_15207, _15190, vec4(_14716.w));
                                    }
                                    else
                                    {
                                        _15224 = _14716;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14716 = vec4(_15141.xyz, _15224.w);
    }
    if (STAGES > 3)
    {
        int _15287 = S3_COLOR_ARG1 & 15;
        vec4 _15284;
        if (_15287 == 0)
        {
            _15284 = _5523;
        }
        else
        {
            if (_15287 == 2)
            {
                _15284 = _5531;
            }
            else
            {
                if (_15287 == 3)
                {
                    _15284 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15284 = _14716;
                }
            }
        }
        int _15304 = S3_COLOR_ARG2 & 15;
        vec4 _15301;
        if (_15304 == 0)
        {
            _15301 = _5523;
        }
        else
        {
            if (_15304 == 2)
            {
                _15301 = _5531;
            }
            else
            {
                if (_15304 == 3)
                {
                    _15301 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15301 = _14716;
                }
            }
        }
        vec4 _15318;
        if (S3_COLOR_OP == 2)
        {
            _15318 = _15284;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _15318 = _15301;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _15318 = _15284 * _15301;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _15318 = (_15284 * _15301) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _15318 = _15284 + _15301;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _15318 = mix(_15301, _15284, vec4(_5531.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _15318 = mix(_15301, _15284, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _15318 = mix(_15301, _15284, vec4(_14716.w));
                                    }
                                    else
                                    {
                                        _15318 = _14716;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15370 = S3_ALPHA_ARG1 & 15;
        vec4 _15367;
        if (_15370 == 0)
        {
            _15367 = _5523;
        }
        else
        {
            if (_15370 == 2)
            {
                _15367 = _5531;
            }
            else
            {
                if (_15370 == 3)
                {
                    _15367 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15367 = _14716;
                }
            }
        }
        int _15387 = S3_ALPHA_ARG2 & 15;
        vec4 _15384;
        if (_15387 == 0)
        {
            _15384 = _5523;
        }
        else
        {
            if (_15387 == 2)
            {
                _15384 = _5531;
            }
            else
            {
                if (_15387 == 3)
                {
                    _15384 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15384 = _14716;
                }
            }
        }
        vec4 _15401;
        if (S3_ALPHA_OP == 2)
        {
            _15401 = _15367;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _15401 = _15384;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _15401 = _15367 * _15384;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _15401 = (_15367 * _15384) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _15401 = _15367 + _15384;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _15401 = mix(_15384, _15367, vec4(_5531.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _15401 = mix(_15384, _15367, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _15401 = mix(_15384, _15367, vec4(_14716.w));
                                    }
                                    else
                                    {
                                        _15401 = _14716;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14716 = vec4(_15318.xyz, _15401.w);
    }
    vec4 _20514 = _14716;
    vec4 _20515 = _14716;
    vec4 _20516 = _14716;
    vec3 _20517 = _5532;
    if (lit)
    {
        vec4 _5721 = vec4(0.0, 0.0, 0.0, _5475);
        vec4 _15450;
        if (STAGES > 0)
        {
            int _15490 = S0_COLOR_ARG1 & 15;
            vec4 _15487;
            if (_15490 == 0)
            {
                _15487 = _5721;
            }
            else
            {
                if (_15490 == 2)
                {
                    _15487 = _6032;
                }
                else
                {
                    if (_15490 == 3)
                    {
                        _15487 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15487 = _5721;
                    }
                }
            }
            int _15507 = S0_COLOR_ARG2 & 15;
            vec4 _15504;
            if (_15507 == 0)
            {
                _15504 = _5721;
            }
            else
            {
                if (_15507 == 2)
                {
                    _15504 = _6032;
                }
                else
                {
                    if (_15507 == 3)
                    {
                        _15504 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15504 = _5721;
                    }
                }
            }
            vec4 _15521;
            if (S0_COLOR_OP == 2)
            {
                _15521 = _15487;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _15521 = _15504;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _15521 = _15487 * _15504;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _15521 = (_15487 * _15504) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _15521 = _15487 + _15504;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _15521 = mix(_15504, _15487, vec4(_6032.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _15521 = mix(_15504, _15487, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _15521 = mix(_15504, _15487, vec4(_5475));
                                        }
                                        else
                                        {
                                            _15521 = _5721;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15573 = S0_ALPHA_ARG1 & 15;
            vec4 _15570;
            if (_15573 == 0)
            {
                _15570 = _5721;
            }
            else
            {
                if (_15573 == 2)
                {
                    _15570 = _6032;
                }
                else
                {
                    if (_15573 == 3)
                    {
                        _15570 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15570 = _5721;
                    }
                }
            }
            int _15590 = S0_ALPHA_ARG2 & 15;
            vec4 _15587;
            if (_15590 == 0)
            {
                _15587 = _5721;
            }
            else
            {
                if (_15590 == 2)
                {
                    _15587 = _6032;
                }
                else
                {
                    if (_15590 == 3)
                    {
                        _15587 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15587 = _5721;
                    }
                }
            }
            vec4 _15604;
            if (S0_ALPHA_OP == 2)
            {
                _15604 = _15570;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _15604 = _15587;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _15604 = _15570 * _15587;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _15604 = (_15570 * _15587) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _15604 = _15570 + _15587;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _15604 = mix(_15587, _15570, vec4(_6032.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _15604 = mix(_15587, _15570, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _15604 = mix(_15587, _15570, vec4(_5475));
                                        }
                                        else
                                        {
                                            _15604 = _5721;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15450 = vec4(_15521.xyz, _15604.w);
        }
        else
        {
            _15450 = _5721;
        }
        if (STAGES > 1)
        {
            int _15667 = S1_COLOR_ARG1 & 15;
            vec4 _15664;
            if (_15667 == 0)
            {
                _15664 = _5721;
            }
            else
            {
                if (_15667 == 2)
                {
                    _15664 = _5529;
                }
                else
                {
                    if (_15667 == 3)
                    {
                        _15664 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15664 = _15450;
                    }
                }
            }
            int _15684 = S1_COLOR_ARG2 & 15;
            vec4 _15681;
            if (_15684 == 0)
            {
                _15681 = _5721;
            }
            else
            {
                if (_15684 == 2)
                {
                    _15681 = _5529;
                }
                else
                {
                    if (_15684 == 3)
                    {
                        _15681 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15681 = _15450;
                    }
                }
            }
            vec4 _15698;
            if (S1_COLOR_OP == 2)
            {
                _15698 = _15664;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _15698 = _15681;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _15698 = _15664 * _15681;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _15698 = (_15664 * _15681) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _15698 = _15664 + _15681;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _15698 = mix(_15681, _15664, vec4(_5529.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _15698 = mix(_15681, _15664, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _15698 = mix(_15681, _15664, vec4(_15450.w));
                                        }
                                        else
                                        {
                                            _15698 = _15450;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15750 = S1_ALPHA_ARG1 & 15;
            vec4 _15747;
            if (_15750 == 0)
            {
                _15747 = _5721;
            }
            else
            {
                if (_15750 == 2)
                {
                    _15747 = _5529;
                }
                else
                {
                    if (_15750 == 3)
                    {
                        _15747 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15747 = _15450;
                    }
                }
            }
            int _15767 = S1_ALPHA_ARG2 & 15;
            vec4 _15764;
            if (_15767 == 0)
            {
                _15764 = _5721;
            }
            else
            {
                if (_15767 == 2)
                {
                    _15764 = _5529;
                }
                else
                {
                    if (_15767 == 3)
                    {
                        _15764 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15764 = _15450;
                    }
                }
            }
            vec4 _15781;
            if (S1_ALPHA_OP == 2)
            {
                _15781 = _15747;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _15781 = _15764;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _15781 = _15747 * _15764;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _15781 = (_15747 * _15764) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _15781 = _15747 + _15764;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _15781 = mix(_15764, _15747, vec4(_5529.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _15781 = mix(_15764, _15747, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _15781 = mix(_15764, _15747, vec4(_15450.w));
                                        }
                                        else
                                        {
                                            _15781 = _15450;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15450 = vec4(_15698.xyz, _15781.w);
        }
        if (STAGES > 2)
        {
            int _15844 = S2_COLOR_ARG1 & 15;
            vec4 _15841;
            if (_15844 == 0)
            {
                _15841 = _5721;
            }
            else
            {
                if (_15844 == 2)
                {
                    _15841 = _5530;
                }
                else
                {
                    if (_15844 == 3)
                    {
                        _15841 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15841 = _15450;
                    }
                }
            }
            int _15861 = S2_COLOR_ARG2 & 15;
            vec4 _15858;
            if (_15861 == 0)
            {
                _15858 = _5721;
            }
            else
            {
                if (_15861 == 2)
                {
                    _15858 = _5530;
                }
                else
                {
                    if (_15861 == 3)
                    {
                        _15858 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15858 = _15450;
                    }
                }
            }
            vec4 _15875;
            if (S2_COLOR_OP == 2)
            {
                _15875 = _15841;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _15875 = _15858;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _15875 = _15841 * _15858;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _15875 = (_15841 * _15858) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _15875 = _15841 + _15858;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _15875 = mix(_15858, _15841, vec4(_5530.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _15875 = mix(_15858, _15841, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _15875 = mix(_15858, _15841, vec4(_15450.w));
                                        }
                                        else
                                        {
                                            _15875 = _15450;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15927 = S2_ALPHA_ARG1 & 15;
            vec4 _15924;
            if (_15927 == 0)
            {
                _15924 = _5721;
            }
            else
            {
                if (_15927 == 2)
                {
                    _15924 = _5530;
                }
                else
                {
                    if (_15927 == 3)
                    {
                        _15924 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15924 = _15450;
                    }
                }
            }
            int _15944 = S2_ALPHA_ARG2 & 15;
            vec4 _15941;
            if (_15944 == 0)
            {
                _15941 = _5721;
            }
            else
            {
                if (_15944 == 2)
                {
                    _15941 = _5530;
                }
                else
                {
                    if (_15944 == 3)
                    {
                        _15941 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15941 = _15450;
                    }
                }
            }
            vec4 _15958;
            if (S2_ALPHA_OP == 2)
            {
                _15958 = _15924;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _15958 = _15941;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _15958 = _15924 * _15941;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _15958 = (_15924 * _15941) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _15958 = _15924 + _15941;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _15958 = mix(_15941, _15924, vec4(_5530.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _15958 = mix(_15941, _15924, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _15958 = mix(_15941, _15924, vec4(_15450.w));
                                        }
                                        else
                                        {
                                            _15958 = _15450;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15450 = vec4(_15875.xyz, _15958.w);
        }
        if (STAGES > 3)
        {
            int _16021 = S3_COLOR_ARG1 & 15;
            vec4 _16018;
            if (_16021 == 0)
            {
                _16018 = _5721;
            }
            else
            {
                if (_16021 == 2)
                {
                    _16018 = _5531;
                }
                else
                {
                    if (_16021 == 3)
                    {
                        _16018 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16018 = _15450;
                    }
                }
            }
            int _16038 = S3_COLOR_ARG2 & 15;
            vec4 _16035;
            if (_16038 == 0)
            {
                _16035 = _5721;
            }
            else
            {
                if (_16038 == 2)
                {
                    _16035 = _5531;
                }
                else
                {
                    if (_16038 == 3)
                    {
                        _16035 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16035 = _15450;
                    }
                }
            }
            vec4 _16052;
            if (S3_COLOR_OP == 2)
            {
                _16052 = _16018;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _16052 = _16035;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _16052 = _16018 * _16035;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _16052 = (_16018 * _16035) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _16052 = _16018 + _16035;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _16052 = mix(_16035, _16018, vec4(_5531.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _16052 = mix(_16035, _16018, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _16052 = mix(_16035, _16018, vec4(_15450.w));
                                        }
                                        else
                                        {
                                            _16052 = _15450;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16104 = S3_ALPHA_ARG1 & 15;
            vec4 _16101;
            if (_16104 == 0)
            {
                _16101 = _5721;
            }
            else
            {
                if (_16104 == 2)
                {
                    _16101 = _5531;
                }
                else
                {
                    if (_16104 == 3)
                    {
                        _16101 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16101 = _15450;
                    }
                }
            }
            int _16121 = S3_ALPHA_ARG2 & 15;
            vec4 _16118;
            if (_16121 == 0)
            {
                _16118 = _5721;
            }
            else
            {
                if (_16121 == 2)
                {
                    _16118 = _5531;
                }
                else
                {
                    if (_16121 == 3)
                    {
                        _16118 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16118 = _15450;
                    }
                }
            }
            vec4 _16135;
            if (S3_ALPHA_OP == 2)
            {
                _16135 = _16101;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _16135 = _16118;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _16135 = _16101 * _16118;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _16135 = (_16101 * _16118) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _16135 = _16101 + _16118;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _16135 = mix(_16118, _16101, vec4(_5531.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _16135 = mix(_16118, _16101, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _16135 = mix(_16118, _16101, vec4(_15450.w));
                                        }
                                        else
                                        {
                                            _16135 = _15450;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15450 = vec4(_16052.xyz, _16135.w);
        }
        _20515 = _15450;
        vec4 _16185;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _16185 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _5475);
                break;
            }
            _16185 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _5475);
            break;
        } while(false);
        vec4 _16229;
        if (STAGES > 0)
        {
            int _16269 = S0_COLOR_ARG1 & 15;
            vec4 _16266;
            if (_16269 == 0)
            {
                _16266 = _16185;
            }
            else
            {
                if (_16269 == 2)
                {
                    _16266 = _6032;
                }
                else
                {
                    if (_16269 == 3)
                    {
                        _16266 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16266 = _16185;
                    }
                }
            }
            int _16286 = S0_COLOR_ARG2 & 15;
            vec4 _16283;
            if (_16286 == 0)
            {
                _16283 = _16185;
            }
            else
            {
                if (_16286 == 2)
                {
                    _16283 = _6032;
                }
                else
                {
                    if (_16286 == 3)
                    {
                        _16283 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16283 = _16185;
                    }
                }
            }
            vec4 _16300;
            if (S0_COLOR_OP == 2)
            {
                _16300 = _16266;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _16300 = _16283;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _16300 = _16266 * _16283;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _16300 = (_16266 * _16283) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _16300 = _16266 + _16283;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _16300 = mix(_16283, _16266, vec4(_6032.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _16300 = mix(_16283, _16266, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _16300 = mix(_16283, _16266, vec4(_16185.w));
                                        }
                                        else
                                        {
                                            _16300 = _16185;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16352 = S0_ALPHA_ARG1 & 15;
            vec4 _16349;
            if (_16352 == 0)
            {
                _16349 = _16185;
            }
            else
            {
                if (_16352 == 2)
                {
                    _16349 = _6032;
                }
                else
                {
                    if (_16352 == 3)
                    {
                        _16349 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16349 = _16185;
                    }
                }
            }
            int _16369 = S0_ALPHA_ARG2 & 15;
            vec4 _16366;
            if (_16369 == 0)
            {
                _16366 = _16185;
            }
            else
            {
                if (_16369 == 2)
                {
                    _16366 = _6032;
                }
                else
                {
                    if (_16369 == 3)
                    {
                        _16366 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16366 = _16185;
                    }
                }
            }
            vec4 _16383;
            if (S0_ALPHA_OP == 2)
            {
                _16383 = _16349;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _16383 = _16366;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _16383 = _16349 * _16366;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _16383 = (_16349 * _16366) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _16383 = _16349 + _16366;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _16383 = mix(_16366, _16349, vec4(_6032.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _16383 = mix(_16366, _16349, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _16383 = mix(_16366, _16349, vec4(_16185.w));
                                        }
                                        else
                                        {
                                            _16383 = _16185;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16229 = vec4(_16300.xyz, _16383.w);
        }
        else
        {
            _16229 = _16185;
        }
        if (STAGES > 1)
        {
            int _16446 = S1_COLOR_ARG1 & 15;
            vec4 _16443;
            if (_16446 == 0)
            {
                _16443 = _16185;
            }
            else
            {
                if (_16446 == 2)
                {
                    _16443 = _5529;
                }
                else
                {
                    if (_16446 == 3)
                    {
                        _16443 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16443 = _16229;
                    }
                }
            }
            int _16463 = S1_COLOR_ARG2 & 15;
            vec4 _16460;
            if (_16463 == 0)
            {
                _16460 = _16185;
            }
            else
            {
                if (_16463 == 2)
                {
                    _16460 = _5529;
                }
                else
                {
                    if (_16463 == 3)
                    {
                        _16460 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16460 = _16229;
                    }
                }
            }
            vec4 _16477;
            if (S1_COLOR_OP == 2)
            {
                _16477 = _16443;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _16477 = _16460;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _16477 = _16443 * _16460;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _16477 = (_16443 * _16460) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _16477 = _16443 + _16460;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _16477 = mix(_16460, _16443, vec4(_5529.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _16477 = mix(_16460, _16443, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _16477 = mix(_16460, _16443, vec4(_16229.w));
                                        }
                                        else
                                        {
                                            _16477 = _16229;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16529 = S1_ALPHA_ARG1 & 15;
            vec4 _16526;
            if (_16529 == 0)
            {
                _16526 = _16185;
            }
            else
            {
                if (_16529 == 2)
                {
                    _16526 = _5529;
                }
                else
                {
                    if (_16529 == 3)
                    {
                        _16526 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16526 = _16229;
                    }
                }
            }
            int _16546 = S1_ALPHA_ARG2 & 15;
            vec4 _16543;
            if (_16546 == 0)
            {
                _16543 = _16185;
            }
            else
            {
                if (_16546 == 2)
                {
                    _16543 = _5529;
                }
                else
                {
                    if (_16546 == 3)
                    {
                        _16543 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16543 = _16229;
                    }
                }
            }
            vec4 _16560;
            if (S1_ALPHA_OP == 2)
            {
                _16560 = _16526;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _16560 = _16543;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _16560 = _16526 * _16543;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _16560 = (_16526 * _16543) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _16560 = _16526 + _16543;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _16560 = mix(_16543, _16526, vec4(_5529.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _16560 = mix(_16543, _16526, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _16560 = mix(_16543, _16526, vec4(_16229.w));
                                        }
                                        else
                                        {
                                            _16560 = _16229;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16229 = vec4(_16477.xyz, _16560.w);
        }
        if (STAGES > 2)
        {
            int _16623 = S2_COLOR_ARG1 & 15;
            vec4 _16620;
            if (_16623 == 0)
            {
                _16620 = _16185;
            }
            else
            {
                if (_16623 == 2)
                {
                    _16620 = _5530;
                }
                else
                {
                    if (_16623 == 3)
                    {
                        _16620 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16620 = _16229;
                    }
                }
            }
            int _16640 = S2_COLOR_ARG2 & 15;
            vec4 _16637;
            if (_16640 == 0)
            {
                _16637 = _16185;
            }
            else
            {
                if (_16640 == 2)
                {
                    _16637 = _5530;
                }
                else
                {
                    if (_16640 == 3)
                    {
                        _16637 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16637 = _16229;
                    }
                }
            }
            vec4 _16654;
            if (S2_COLOR_OP == 2)
            {
                _16654 = _16620;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _16654 = _16637;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _16654 = _16620 * _16637;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _16654 = (_16620 * _16637) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _16654 = _16620 + _16637;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _16654 = mix(_16637, _16620, vec4(_5530.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _16654 = mix(_16637, _16620, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _16654 = mix(_16637, _16620, vec4(_16229.w));
                                        }
                                        else
                                        {
                                            _16654 = _16229;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16706 = S2_ALPHA_ARG1 & 15;
            vec4 _16703;
            if (_16706 == 0)
            {
                _16703 = _16185;
            }
            else
            {
                if (_16706 == 2)
                {
                    _16703 = _5530;
                }
                else
                {
                    if (_16706 == 3)
                    {
                        _16703 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16703 = _16229;
                    }
                }
            }
            int _16723 = S2_ALPHA_ARG2 & 15;
            vec4 _16720;
            if (_16723 == 0)
            {
                _16720 = _16185;
            }
            else
            {
                if (_16723 == 2)
                {
                    _16720 = _5530;
                }
                else
                {
                    if (_16723 == 3)
                    {
                        _16720 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16720 = _16229;
                    }
                }
            }
            vec4 _16737;
            if (S2_ALPHA_OP == 2)
            {
                _16737 = _16703;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _16737 = _16720;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _16737 = _16703 * _16720;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _16737 = (_16703 * _16720) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _16737 = _16703 + _16720;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _16737 = mix(_16720, _16703, vec4(_5530.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _16737 = mix(_16720, _16703, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _16737 = mix(_16720, _16703, vec4(_16229.w));
                                        }
                                        else
                                        {
                                            _16737 = _16229;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16229 = vec4(_16654.xyz, _16737.w);
        }
        if (STAGES > 3)
        {
            int _16800 = S3_COLOR_ARG1 & 15;
            vec4 _16797;
            if (_16800 == 0)
            {
                _16797 = _16185;
            }
            else
            {
                if (_16800 == 2)
                {
                    _16797 = _5531;
                }
                else
                {
                    if (_16800 == 3)
                    {
                        _16797 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16797 = _16229;
                    }
                }
            }
            int _16817 = S3_COLOR_ARG2 & 15;
            vec4 _16814;
            if (_16817 == 0)
            {
                _16814 = _16185;
            }
            else
            {
                if (_16817 == 2)
                {
                    _16814 = _5531;
                }
                else
                {
                    if (_16817 == 3)
                    {
                        _16814 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16814 = _16229;
                    }
                }
            }
            vec4 _16831;
            if (S3_COLOR_OP == 2)
            {
                _16831 = _16797;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _16831 = _16814;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _16831 = _16797 * _16814;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _16831 = (_16797 * _16814) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _16831 = _16797 + _16814;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _16831 = mix(_16814, _16797, vec4(_5531.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _16831 = mix(_16814, _16797, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _16831 = mix(_16814, _16797, vec4(_16229.w));
                                        }
                                        else
                                        {
                                            _16831 = _16229;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16883 = S3_ALPHA_ARG1 & 15;
            vec4 _16880;
            if (_16883 == 0)
            {
                _16880 = _16185;
            }
            else
            {
                if (_16883 == 2)
                {
                    _16880 = _5531;
                }
                else
                {
                    if (_16883 == 3)
                    {
                        _16880 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16880 = _16229;
                    }
                }
            }
            int _16900 = S3_ALPHA_ARG2 & 15;
            vec4 _16897;
            if (_16900 == 0)
            {
                _16897 = _16185;
            }
            else
            {
                if (_16900 == 2)
                {
                    _16897 = _5531;
                }
                else
                {
                    if (_16900 == 3)
                    {
                        _16897 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16897 = _16229;
                    }
                }
            }
            vec4 _16914;
            if (S3_ALPHA_OP == 2)
            {
                _16914 = _16880;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _16914 = _16897;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _16914 = _16880 * _16897;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _16914 = (_16880 * _16897) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _16914 = _16880 + _16897;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _16914 = mix(_16897, _16880, vec4(_5531.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _16914 = mix(_16897, _16880, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _16914 = mix(_16897, _16880, vec4(_16229.w));
                                        }
                                        else
                                        {
                                            _16914 = _16229;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16229 = vec4(_16831.xyz, _16914.w);
        }
        _20516 = _16229;
    }
    if (ALPHA_TEST != 0)
    {
        if (_20514.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _20523 = _20514;
    vec4 _20524 = _20515;
    vec4 _20525 = _20516;
    vec3 _20526 = _20517;
    vec4 _16964;
    do
    {
        float _17185;
        if (vView.w != 0.0)
        {
            _17185 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _17185 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _17210 = clamp(_20523.xyz, vec3(0.0), vec3(1.0));
            vec3 _16987 = _17210 * clamp(_20523.w, 0.0, 1.0);
            vec3 _17216 = abs(_16987);
            vec3 _17218 = _17216 * vec3(0.077399380505084991455078125);
            vec3 _17223 = pow((_17216 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17211;
            if (_17216.x <= 0.040449999272823333740234375)
            {
                _17211 = _17218.x;
            }
            else
            {
                _17211 = _17223.x;
            }
            float _17212;
            if (_17216.y <= 0.040449999272823333740234375)
            {
                _17212 = _17218.y;
            }
            else
            {
                _17212 = _17223.y;
            }
            float _17213;
            if (_17216.z <= 0.040449999272823333740234375)
            {
                _17213 = _17218.z;
            }
            else
            {
                _17213 = _17223.z;
            }
            vec3 _17258 = abs(_17210);
            vec3 _17260 = _17258 * vec3(0.077399380505084991455078125);
            vec3 _17265 = pow((_17258 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17253;
            if (_17258.x <= 0.040449999272823333740234375)
            {
                _17253 = _17260.x;
            }
            else
            {
                _17253 = _17265.x;
            }
            float _17254;
            if (_17258.y <= 0.040449999272823333740234375)
            {
                _17254 = _17260.y;
            }
            else
            {
                _17254 = _17265.y;
            }
            float _17255;
            if (_17258.z <= 0.040449999272823333740234375)
            {
                _17255 = _17260.z;
            }
            else
            {
                _17255 = _17265.z;
            }
            _16964 = vec4(min((vec3(ivec3(sign(_16987))) * vec3(_17211, _17212, _17213)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_17210))) * vec3(_17253, _17254, _17255)) * _17185, 1.0);
            break;
        }
        vec3 _17297 = clamp(_20523.xyz, vec3(0.0), vec3(1.0));
        vec3 _17303 = abs(_17297);
        vec3 _17305 = _17303 * vec3(0.077399380505084991455078125);
        vec3 _17310 = pow((_17303 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _17298;
        if (_17303.x <= 0.040449999272823333740234375)
        {
            _17298 = _17305.x;
        }
        else
        {
            _17298 = _17310.x;
        }
        float _17299;
        if (_17303.y <= 0.040449999272823333740234375)
        {
            _17299 = _17305.y;
        }
        else
        {
            _17299 = _17310.y;
        }
        float _17300;
        if (_17303.z <= 0.040449999272823333740234375)
        {
            _17300 = _17305.z;
        }
        else
        {
            _17300 = _17310.z;
        }
        vec3 _17339 = vec3(ivec3(sign(_17297))) * vec3(_17298, _17299, _17300);
        vec3 _16965;
        if ((SceneObject_1.gObjectFlags.x & 262144) != 0)
        {
            vec3 _17018 = SceneLights_1.gInterior.xyz + (SceneLights_1.gInteriorSun.xyz * texelFetch(tex4, ivec2(0), 0).x);
            if ((SceneObject_1.gObjectFlags.x & 2) != 0)
            {
                vec3 _17387 = clamp(_20525.xyz, vec3(0.0), vec3(1.0));
                vec3 _17393 = abs(_17387);
                vec3 _17395 = _17393 * vec3(0.077399380505084991455078125);
                vec3 _17400 = pow((_17393 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _17388;
                if (_17393.x <= 0.040449999272823333740234375)
                {
                    _17388 = _17395.x;
                }
                else
                {
                    _17388 = _17400.x;
                }
                float _17389;
                if (_17393.y <= 0.040449999272823333740234375)
                {
                    _17389 = _17395.y;
                }
                else
                {
                    _17389 = _17400.y;
                }
                float _17390;
                if (_17393.z <= 0.040449999272823333740234375)
                {
                    _17390 = _17395.z;
                }
                else
                {
                    _17390 = _17400.z;
                }
                vec3 _17432 = clamp(_20524.xyz, vec3(0.0), vec3(1.0));
                vec3 _17438 = abs(_17432);
                vec3 _17440 = _17438 * vec3(0.077399380505084991455078125);
                vec3 _17445 = pow((_17438 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _17433;
                if (_17438.x <= 0.040449999272823333740234375)
                {
                    _17433 = _17440.x;
                }
                else
                {
                    _17433 = _17445.x;
                }
                float _17434;
                if (_17438.y <= 0.040449999272823333740234375)
                {
                    _17434 = _17440.y;
                }
                else
                {
                    _17434 = _17445.y;
                }
                float _17435;
                if (_17438.z <= 0.040449999272823333740234375)
                {
                    _17435 = _17440.z;
                }
                else
                {
                    _17435 = _17445.z;
                }
                _16965 = ((vec3(ivec3(sign(_17387))) * vec3(_17388, _17389, _17390)) * SceneLights_1.gInterior.w) + (max(_17339 - (vec3(ivec3(sign(_17432))) * vec3(_17433, _17434, _17435)), vec3(0.0)) * _17018);
            }
            else
            {
                vec3 _17342 = clamp(SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0));
                vec3 _17348 = abs(_17342);
                vec3 _17350 = _17348 * vec3(0.077399380505084991455078125);
                vec3 _17355 = pow((_17348 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _17343;
                if (_17348.x <= 0.040449999272823333740234375)
                {
                    _17343 = _17350.x;
                }
                else
                {
                    _17343 = _17355.x;
                }
                float _17344;
                if (_17348.y <= 0.040449999272823333740234375)
                {
                    _17344 = _17350.y;
                }
                else
                {
                    _17344 = _17355.y;
                }
                float _17345;
                if (_17348.z <= 0.040449999272823333740234375)
                {
                    _17345 = _17350.z;
                }
                else
                {
                    _17345 = _17355.z;
                }
                _16965 = _17339 * (((vec3(ivec3(sign(_17342))) * vec3(_17343, _17344, _17345)) * SceneLights_1.gInterior.w) + _17018);
            }
            vec3 _17480 = abs(SceneEnvironment_1.gFogColor.xyz);
            vec3 _17482 = _17480 * vec3(0.077399380505084991455078125);
            vec3 _17487 = pow((_17480 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17475;
            if (_17480.x <= 0.040449999272823333740234375)
            {
                _17475 = _17482.x;
            }
            else
            {
                _17475 = _17487.x;
            }
            float _17476;
            if (_17480.y <= 0.040449999272823333740234375)
            {
                _17476 = _17482.y;
            }
            else
            {
                _17476 = _17487.y;
            }
            float _17477;
            if (_17480.z <= 0.040449999272823333740234375)
            {
                _17477 = _17482.z;
            }
            else
            {
                _17477 = _17487.z;
            }
            _16964 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_17475, _17476, _17477), _16965, vec3(_17185)), _20523.w);
            break;
        }
        vec3 _16966;
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _17519 = clamp(_20524.xyz, vec3(0.0), vec3(1.0));
            vec3 _17525 = abs(_17519);
            vec3 _17527 = _17525 * vec3(0.077399380505084991455078125);
            vec3 _17532 = pow((_17525 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17520;
            if (_17525.x <= 0.040449999272823333740234375)
            {
                _17520 = _17527.x;
            }
            else
            {
                _17520 = _17532.x;
            }
            float _17521;
            if (_17525.y <= 0.040449999272823333740234375)
            {
                _17521 = _17527.y;
            }
            else
            {
                _17521 = _17532.y;
            }
            float _17522;
            if (_17525.z <= 0.040449999272823333740234375)
            {
                _17522 = _17527.z;
            }
            else
            {
                _17522 = _17532.z;
            }
            vec3 _17561 = vec3(ivec3(sign(_17519))) * vec3(_17520, _17521, _17522);
            vec3 _17072 = normalize(-vView.xyz);
            float _17076 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _16967 = vec3(0.0);
            vec3 _16968 = vec3(0.0);
            vec3 _17084 = (vView.xyz * SceneLights_1.gLateParams.z) + (_5439 * SceneLights_1.gLateParams.w);
            float _16969 = 1.0;
            int _16970 = 0;
            vec3 _17564 = clamp(_20525.xyz, vec3(0.0), vec3(1.0));
            vec3 _17570 = abs(_17564);
            vec3 _17572 = _17570 * vec3(0.077399380505084991455078125);
            vec3 _17577 = pow((_17570 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17565;
            if (_17570.x <= 0.040449999272823333740234375)
            {
                _17565 = _17572.x;
            }
            else
            {
                _17565 = _17577.x;
            }
            float _17566;
            if (_17570.y <= 0.040449999272823333740234375)
            {
                _17566 = _17572.y;
            }
            else
            {
                _17566 = _17577.y;
            }
            float _17567;
            if (_17570.z <= 0.040449999272823333740234375)
            {
                _17567 = _17572.z;
            }
            else
            {
                _17567 = _17577.z;
            }
            vec3 _17606 = vec3(ivec3(sign(_17564))) * vec3(_17565, _17566, _17567);
            float _16971;
            float _17620;
            bool _17624;
            float _17625;
            float _17775;
            bool _17776;
            float _17805;
            bool _17818;
            bool _17820;
            float _17821;
            float _17913;
            bool _17932;
            int _17933;
            float _17934;
            float _18019;
            bool _18020;
            float _18064;
            bool _18065;
            float _18094;
            bool _18135;
            int _18136;
            float _18137;
            float _18222;
            bool _18223;
            float _18267;
            bool _18268;
            float _18297;
            float _18339;
            float _18356;
            bool _18357;
            float _18457;
            float _18479;
            float _18501;
            float _18523;
            float _18545;
            vec4 _18566;
            vec4 _18567;
            vec4 _18568;
            vec4 _18569;
            float _18768;
            float _18842;
            float _18864;
            float _18886;
            float _18903;
            bool _18904;
            float _19004;
            float _19026;
            float _19048;
            float _19070;
            float _19092;
            vec4 _19113;
            vec4 _19114;
            vec4 _19115;
            vec4 _19116;
            float _19315;
            float _19389;
            float _19411;
            float _19433;
            float _19434;
            vec3 _19435;
            vec3 _19436;
            vec2 _19662;
            float _19663;
            int _19664;
            float _19665;
            float _19666;
            vec2 _19689;
            float _19690;
            int _19691;
            float _19692;
            float _19693;
            vec4 _20536;
            float _20537;
            float _20538;
            vec4 _20557;
            float _20558;
            float _20559;
            for (;;)
            {
                if (!(_16970 < 10))
                {
                    break;
                }
                if (_16970 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_16970].shadow.x > 0.5)
                {
                    do
                    {
                        int _17633 = int(SceneLights_1.gObjectLights.data[_16970].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_16970].shadow.y <= 0.0)
                        {
                            _17620 = 1.0;
                            break;
                        }
                        float _17623 = 0.0;
                        if (_17633 == 16)
                        {
                            _17817 = false;
                            do
                            {
                                int _17829 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _17623 = 0.0;
                                int _17819 = 0;
                                for (;;)
                                {
                                    bool _17837_ladder_break = false;
                                    do
                                    {
                                        if (!(_17819 < 4))
                                        {
                                            _17837_ladder_break = true;
                                            break;
                                        }
                                        if (_17819 >= _17829)
                                        {
                                            _17837_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _17913 = length(_17084 - DeferredShadows_1.gCascadeCenter.data[_17819].xyz);
                                        }
                                        else
                                        {
                                            _17913 = _17084.z;
                                        }
                                        if (_17913 > DeferredShadows_1.gCascadeSplit[_17819])
                                        {
                                            _17820 = true;
                                        }
                                        else
                                        {
                                            int _17941 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _18020 = true;
                                                }
                                                else
                                                {
                                                    _18020 = DeferredShadows_1.gCascadeTexel[_17819] <= 0.0;
                                                }
                                                if (_18020)
                                                {
                                                    _18019 = 1.0;
                                                    break;
                                                }
                                                _18019 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_17819]);
                                                break;
                                            } while(false);
                                            if (_17941 >= 3)
                                            {
                                                _17932 = _17941 <= 5;
                                            }
                                            else
                                            {
                                                _17932 = false;
                                            }
                                            if (_17932)
                                            {
                                                _17933 = clamp(int(floor((((float(3 + (2 * (_17941 - 3))) * _18019) - 1.0) * 0.5) + 0.5)), 1, _17941 + (-2)) + 2;
                                                _17934 = 1.0;
                                            }
                                            else
                                            {
                                                _17933 = _17941;
                                                _17934 = _18019;
                                            }
                                            do
                                            {
                                                if (_17933 == 1)
                                                {
                                                    _18064 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_17933 == 2)
                                                {
                                                    _18065 = true;
                                                }
                                                else
                                                {
                                                    _18065 = _17933 == 6;
                                                }
                                                if (_18065)
                                                {
                                                    _18064 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_17933 >= 3)
                                                {
                                                    _18065 = _17933 <= 5;
                                                }
                                                else
                                                {
                                                    _18065 = false;
                                                }
                                                if (_18065)
                                                {
                                                    _18064 = float(_17933 - 3) + 1.5;
                                                    break;
                                                }
                                                _18064 = 0.0;
                                                break;
                                            } while(false);
                                            float _17957 = _17934;
                                            float _17958 = _18064 * _17957;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _18094 = max(1.0, _17958);
                                            }
                                            else
                                            {
                                                _18094 = 1.0;
                                            }
                                            vec3 _17966 = _17084 + (_5439 * ((SceneLights_1.gObjectLights.data[_16970].shadow.z * _18094) * DeferredShadows_1.gCascadeTexel[_17819]));
                                            int _18108 = _17819 * 4;
                                            vec3 _18134 = (((DeferredShadows_1.gCascadeMatrix.data[_18108].xyz * _17966.x) + (DeferredShadows_1.gCascadeMatrix.data[_18108 + 1].xyz * _17966.y)) + (DeferredShadows_1.gCascadeMatrix.data[_18108 + 2].xyz * _17966.z)) + DeferredShadows_1.gCascadeMatrix.data[_18108 + 3].xyz;
                                            float _17972 = (_17958 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _17973 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _17975 = 1.0 - _17973;
                                            float _17978 = _18134.z;
                                            _20536 = vec4(_17973, _17973, _17975, _17975);
                                            _20537 = float(_17819);
                                            _20538 = _17978;
                                            _19662 = _18134.xy;
                                            _19663 = DeferredShadows_1.gCascadeParams.z * _17934;
                                            _19664 = _17933;
                                            _19665 = DeferredShadows_1.gCascadePcf.y;
                                            if (_17978 >= 1.0)
                                            {
                                                _17934 = 1.0;
                                            }
                                            else
                                            {
                                                _17934 = -1.0;
                                            }
                                            _19666 = _17934;
                                            float _17996 = _18134.x;
                                            if (_17996 < _17972)
                                            {
                                                _17932 = true;
                                            }
                                            else
                                            {
                                                _17932 = _18134.y < _17972;
                                            }
                                            if (_17932)
                                            {
                                                _17932 = true;
                                            }
                                            else
                                            {
                                                _17932 = _17996 > (1.0 - _17972);
                                            }
                                            if (_17932)
                                            {
                                                _17932 = true;
                                            }
                                            else
                                            {
                                                _17932 = _18134.y > (1.0 - _17972);
                                            }
                                            _17820 = !(!_17932);
                                        }
                                        if (_17820)
                                        {
                                            break;
                                        }
                                        _20557 = _20536;
                                        _20558 = _20537;
                                        _20559 = _20538;
                                        _19689 = _19662;
                                        _19690 = _19663;
                                        _19691 = _19664;
                                        _19692 = _19665;
                                        _19693 = _19666;
                                        if (_17819 > 0)
                                        {
                                            _17821 = DeferredShadows_1.gCascadeSplit[_17819 - 1];
                                        }
                                        else
                                        {
                                            _17821 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _17878 = (DeferredShadows_1.gCascadeSplit[_17819] - _17821) * DeferredShadows_1.gCascadeParams.y;
                                        if (_17878 > 0.0)
                                        {
                                            _17821 = clamp((_17913 - (DeferredShadows_1.gCascadeSplit[_17819] - _17878)) / _17878, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _17821 = 0.0;
                                        }
                                        _17623 = _17821;
                                        if (_17821 > 0.0)
                                        {
                                            if ((_17819 + 1) >= _17829)
                                            {
                                                _19693 = 1.0;
                                            }
                                            else
                                            {
                                                int _17895 = _17819 + 1;
                                                int _18144 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _18223 = true;
                                                    }
                                                    else
                                                    {
                                                        _18223 = DeferredShadows_1.gCascadeTexel[_17895] <= 0.0;
                                                    }
                                                    if (_18223)
                                                    {
                                                        _18222 = 1.0;
                                                        break;
                                                    }
                                                    _18222 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_17895]);
                                                    break;
                                                } while(false);
                                                if (_18144 >= 3)
                                                {
                                                    _18135 = _18144 <= 5;
                                                }
                                                else
                                                {
                                                    _18135 = false;
                                                }
                                                if (_18135)
                                                {
                                                    _18136 = clamp(int(floor((((float(3 + (2 * (_18144 - 3))) * _18222) - 1.0) * 0.5) + 0.5)), 1, _18144 + (-2)) + 2;
                                                    _18137 = 1.0;
                                                }
                                                else
                                                {
                                                    _18136 = _18144;
                                                    _18137 = _18222;
                                                }
                                                do
                                                {
                                                    if (_18136 == 1)
                                                    {
                                                        _18267 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_18136 == 2)
                                                    {
                                                        _18268 = true;
                                                    }
                                                    else
                                                    {
                                                        _18268 = _18136 == 6;
                                                    }
                                                    if (_18268)
                                                    {
                                                        _18267 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_18136 >= 3)
                                                    {
                                                        _18268 = _18136 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _18268 = false;
                                                    }
                                                    if (_18268)
                                                    {
                                                        _18267 = float(_18136 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _18267 = 0.0;
                                                    break;
                                                } while(false);
                                                float _18160 = _18137;
                                                float _18161 = _18267 * _18160;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _18297 = max(1.0, _18161);
                                                }
                                                else
                                                {
                                                    _18297 = 1.0;
                                                }
                                                vec3 _18169 = _17084 + (_5439 * ((SceneLights_1.gObjectLights.data[_16970].shadow.z * _18297) * DeferredShadows_1.gCascadeTexel[_17895]));
                                                int _18311 = _17895 * 4;
                                                vec3 _18337 = (((DeferredShadows_1.gCascadeMatrix.data[_18311].xyz * _18169.x) + (DeferredShadows_1.gCascadeMatrix.data[_18311 + 1].xyz * _18169.y)) + (DeferredShadows_1.gCascadeMatrix.data[_18311 + 2].xyz * _18169.z)) + DeferredShadows_1.gCascadeMatrix.data[_18311 + 3].xyz;
                                                float _18175 = (_18161 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _18176 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _18178 = 1.0 - _18176;
                                                float _18181 = _18337.z;
                                                _20557 = vec4(_18176, _18176, _18178, _18178);
                                                _20558 = float(_17895);
                                                _20559 = _18181;
                                                _19689 = _18337.xy;
                                                _19690 = DeferredShadows_1.gCascadeParams.z * _18137;
                                                _19691 = _18136;
                                                _19692 = DeferredShadows_1.gCascadePcf.y;
                                                if (_18181 >= 1.0)
                                                {
                                                    _18137 = 1.0;
                                                }
                                                else
                                                {
                                                    _18137 = -1.0;
                                                }
                                                _19693 = _18137;
                                                float _18199 = _18337.x;
                                                if (_18199 < _18175)
                                                {
                                                    _18135 = true;
                                                }
                                                else
                                                {
                                                    _18135 = _18337.y < _18175;
                                                }
                                                if (_18135)
                                                {
                                                    _18135 = true;
                                                }
                                                else
                                                {
                                                    _18135 = _18199 > (1.0 - _18175);
                                                }
                                                if (_18135)
                                                {
                                                    _18135 = true;
                                                }
                                                else
                                                {
                                                    _18135 = _18337.y > (1.0 - _18175);
                                                }
                                                if (!(!_18135))
                                                {
                                                    _17623 = 0.0;
                                                }
                                            }
                                        }
                                        _17817 = true;
                                        _17818 = true;
                                        _17837_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_17837_ladder_break)
                                    {
                                        break;
                                    }
                                    _17819++;
                                    continue;
                                }
                                if (_17817)
                                {
                                    break;
                                }
                                _17817 = true;
                                _17818 = false;
                                break;
                            } while(false);
                            if (!_17818)
                            {
                                _17620 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_17633 < 0)
                            {
                                _17624 = true;
                            }
                            else
                            {
                                _17624 = _17633 >= 16;
                            }
                            if (_17624)
                            {
                                _17620 = 1.0;
                                break;
                            }
                            int _17652 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_17652 == 1)
                                {
                                    _17775 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_17652 == 2)
                                {
                                    _17776 = true;
                                }
                                else
                                {
                                    _17776 = _17652 == 6;
                                }
                                if (_17776)
                                {
                                    _17775 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_17652 >= 3)
                                {
                                    _17776 = _17652 <= 5;
                                }
                                else
                                {
                                    _17776 = false;
                                }
                                if (_17776)
                                {
                                    _17775 = float(_17652 - 3) + 1.5;
                                    break;
                                }
                                _17775 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _17805 = max(1.0, _17775);
                            }
                            else
                            {
                                _17805 = 1.0;
                            }
                            vec3 _17665 = _17084 + (_5439 * ((SceneLights_1.gObjectLights.data[_16970].shadow.z * _17805) * length(SceneLights_1.gObjectLights.data[_16970].position.xyz - _17084)));
                            int _17666 = _17633 * 4;
                            vec4 _17688 = (((DeferredShadows_1.gShadowMatrix.data[_17666] * _17665.x) + (DeferredShadows_1.gShadowMatrix.data[_17666 + 1] * _17665.y)) + (DeferredShadows_1.gShadowMatrix.data[_17666 + 2] * _17665.z)) + DeferredShadows_1.gShadowMatrix.data[_17666 + 3];
                            float _17689 = _17688.w;
                            if (_17689 <= 0.0)
                            {
                                _17620 = 1.0;
                                break;
                            }
                            vec3 _17695 = _17688.xyz / vec3(_17689);
                            float _17700 = _17695.z;
                            if (_17700 >= 1.0)
                            {
                                _17624 = true;
                            }
                            else
                            {
                                _17624 = _17695.x < DeferredShadows_1.gShadowRect.data[_17633].x;
                            }
                            if (_17624)
                            {
                                _17624 = true;
                            }
                            else
                            {
                                _17624 = _17695.y < DeferredShadows_1.gShadowRect.data[_17633].y;
                            }
                            if (_17624)
                            {
                                _17624 = true;
                            }
                            else
                            {
                                _17624 = _17695.x > DeferredShadows_1.gShadowRect.data[_17633].z;
                            }
                            if (_17624)
                            {
                                _17624 = true;
                            }
                            else
                            {
                                _17624 = _17695.y > DeferredShadows_1.gShadowRect.data[_17633].w;
                            }
                            if (_17624)
                            {
                                _17620 = 1.0;
                                break;
                            }
                            float _17734 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _17742 = vec4(DeferredShadows_1.gShadowRect.data[_17633].xy + vec2(_17734), DeferredShadows_1.gShadowRect.data[_17633].zw - vec2(_17734));
                            _20536 = _17742;
                            _20537 = -1.0;
                            _20538 = _17700;
                            vec2 _17745 = _17695.xy;
                            _19662 = _17745;
                            _19663 = DeferredShadows_1.gShadowParams.x;
                            _19664 = _17652;
                            _19665 = DeferredShadows_1.gShadowParams.z;
                            _19666 = -1.0;
                            _20557 = _17742;
                            _20558 = -1.0;
                            _20559 = _17700;
                            _19689 = _17745;
                            _19690 = DeferredShadows_1.gShadowParams.x;
                            _19691 = _17652;
                            _19692 = DeferredShadows_1.gShadowParams.z;
                            _19693 = -1.0;
                        }
                        do
                        {
                            if (_19666 >= 0.0)
                            {
                                _18339 = _19666;
                                break;
                            }
                            do
                            {
                                if (_19664 == 1)
                                {
                                    float _18366 = _19665 * _19663;
                                    float _18367 = _18366 * 0.5;
                                    float _18368 = _18366 * (-0.5);
                                    do
                                    {
                                        vec2 _18464 = clamp(_19662 + vec2(_18368), _20536.xy, _20536.zw);
                                        if (_20537 < 0.0)
                                        {
                                            _18457 = texture(tex8, vec3(_18464, _20538));
                                            break;
                                        }
                                        _18457 = texture(tex9, vec4(vec3(_18464, _20537), _20538));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18486 = clamp(_19662 + vec2(_18367, _18368), _20536.xy, _20536.zw);
                                        if (_20537 < 0.0)
                                        {
                                            _18479 = texture(tex8, vec3(_18486, _20538));
                                            break;
                                        }
                                        _18479 = texture(tex9, vec4(vec3(_18486, _20537), _20538));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18508 = clamp(_19662 + vec2(_18368, _18367), _20536.xy, _20536.zw);
                                        if (_20537 < 0.0)
                                        {
                                            _18501 = texture(tex8, vec3(_18508, _20538));
                                            break;
                                        }
                                        _18501 = texture(tex9, vec4(vec3(_18508, _20537), _20538));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18530 = clamp(_19662 + vec2(_18367), _20536.xy, _20536.zw);
                                        if (_20537 < 0.0)
                                        {
                                            _18523 = texture(tex8, vec3(_18530, _20538));
                                            break;
                                        }
                                        _18523 = texture(tex9, vec4(vec3(_18530, _20537), _20538));
                                        break;
                                    } while(false);
                                    _18356 = (((_18457 + _18479) + _18501) + _18523) * 0.25;
                                    break;
                                }
                                if (_19664 == 2)
                                {
                                    int _18358 = -1;
                                    float _18359 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_18358 <= 1))
                                        {
                                            break;
                                        }
                                        int _18360 = -1;
                                        for (;;)
                                        {
                                            if (!(_18360 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _18552 = clamp(_19662 + (vec2(float(_18360), float(_18358)) * (_19665 * _19663)), _20536.xy, _20536.zw);
                                                if (_20537 < 0.0)
                                                {
                                                    _18545 = texture(tex8, vec3(_18552, _20538));
                                                    break;
                                                }
                                                _18545 = texture(tex9, vec4(vec3(_18552, _20537), _20538));
                                                break;
                                            } while(false);
                                            _18360++;
                                            _18359 += _18545;
                                            continue;
                                        }
                                        _18358++;
                                        continue;
                                    }
                                    _18356 = _18359 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_19664 >= 3)
                                {
                                    _18357 = _19664 <= 5;
                                }
                                else
                                {
                                    _18357 = false;
                                }
                                if (_18357)
                                {
                                    int _18439 = 3 + (2 * (_19664 - 3));
                                    vec2 _18578 = (_19662 / vec2(_19663)) + vec2(0.5);
                                    vec2 _18579 = floor(_18578);
                                    vec2 _18580 = _18578 - _18579;
                                    vec2 _18583 = (_18579 - vec2(0.5)) * _19663;
                                    float _18584 = _18580.x;
                                    if (_18439 == 3)
                                    {
                                        float _18699 = 2.0 * _18584;
                                        float _18700 = 3.0 - _18699;
                                        float _18701 = 1.0 + _18699;
                                        _18566 = vec4(_18700, _18701, 0.0, 0.0);
                                        _18567 = vec4(((2.0 - _18584) / _18700) - 1.0, (_18584 / _18701) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_18439 == 5)
                                        {
                                            float _18684 = 3.0 * _18584;
                                            float _18685 = 4.0 - _18684;
                                            float _18686 = 1.0 + _18684;
                                            _18566 = vec4(_18685, 7.0, _18686, 0.0);
                                            _18567 = vec4(((3.0 - (2.0 * _18584)) / _18685) - 2.0, (3.0 + _18584) * 0.14285714924335479736328125, (_18584 / _18686) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _18658 = 5.0 * _18584;
                                            float _18659 = _18658 - 6.0;
                                            float _18660 = 11.0 * _18584;
                                            float _18661 = _18660 - 28.0;
                                            float _18663 = (-17.0) - _18660;
                                            float _18665 = (-1.0) - _18658;
                                            _18566 = vec4(_18659, _18661, _18663, _18665);
                                            float _18667 = 4.0 * _18584;
                                            _18567 = vec4(((_18667 - 5.0) / _18659) - 3.0, ((_18667 - 16.0) / _18661) - 1.0, (((-5.0) - (7.0 * _18584)) / _18663) + 1.0, ((-_18584) / _18665) + 3.0);
                                        }
                                    }
                                    float _18586 = _18580.y;
                                    if (_18439 == 3)
                                    {
                                        float _18756 = 2.0 * _18586;
                                        float _18757 = 3.0 - _18756;
                                        float _18758 = 1.0 + _18756;
                                        _18568 = vec4(_18757, _18758, 0.0, 0.0);
                                        _18569 = vec4(((2.0 - _18586) / _18757) - 1.0, (_18586 / _18758) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_18439 == 5)
                                        {
                                            float _18741 = 3.0 * _18586;
                                            float _18742 = 4.0 - _18741;
                                            float _18743 = 1.0 + _18741;
                                            _18568 = vec4(_18742, 7.0, _18743, 0.0);
                                            _18569 = vec4(((3.0 - (2.0 * _18586)) / _18742) - 2.0, (3.0 + _18586) * 0.14285714924335479736328125, (_18586 / _18743) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _18715 = 5.0 * _18586;
                                            float _18716 = _18715 - 6.0;
                                            float _18717 = 11.0 * _18586;
                                            float _18718 = _18717 - 28.0;
                                            float _18720 = (-17.0) - _18717;
                                            float _18722 = (-1.0) - _18715;
                                            _18568 = vec4(_18716, _18718, _18720, _18722);
                                            float _18724 = 4.0 * _18586;
                                            _18569 = vec4(((_18724 - 5.0) / _18716) - 3.0, ((_18724 - 16.0) / _18718) - 1.0, (((-5.0) - (7.0 * _18586)) / _18720) + 1.0, ((-_18586) / _18722) + 3.0);
                                        }
                                    }
                                    int _18589 = (_18439 / 2) + 1;
                                    int _18570 = 0;
                                    float _18571 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_18570 < 4))
                                        {
                                            break;
                                        }
                                        if (_18570 >= _18589)
                                        {
                                            break;
                                        }
                                        int _18572 = 0;
                                        for (;;)
                                        {
                                            if (!(_18572 < 4))
                                            {
                                                break;
                                            }
                                            if (_18572 >= _18589)
                                            {
                                                break;
                                            }
                                            int _18614 = _18572;
                                            do
                                            {
                                                vec2 _18775 = clamp(_18583 + (vec2(_18567[_18614], _18569[_18570]) * _19663), _20536.xy, _20536.zw);
                                                if (_20537 < 0.0)
                                                {
                                                    _18768 = texture(tex8, vec3(_18775, _20538));
                                                    break;
                                                }
                                                _18768 = texture(tex9, vec4(vec3(_18775, _20537), _20538));
                                                break;
                                            } while(false);
                                            _18572++;
                                            _18571 += ((_18566[_18614] * _18568[_18570]) * _18768);
                                            continue;
                                        }
                                        _18570++;
                                        continue;
                                    }
                                    _18356 = _18571 / (dot(_18566, vec4(1.0)) * dot(_18568, vec4(1.0)));
                                    break;
                                }
                                if (_19664 == 6)
                                {
                                    int _18449 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _18450 = _19665 * _19663;
                                    float _18794 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _18789 = 0;
                                    float _18790 = 0.0;
                                    float _18795 = float(_18449);
                                    for (;;)
                                    {
                                        if (!(_18789 < 32))
                                        {
                                            break;
                                        }
                                        if (_18789 >= _18449)
                                        {
                                            break;
                                        }
                                        float _18816 = (float(_18789) * 2.3999631404876708984375) + _18794;
                                        do
                                        {
                                            vec2 _18849 = clamp(_19662 + (vec2(cos(_18816), sin(_18816)) * (sqrt((float(_18789) + 0.5) / _18795) * _18450)), _20536.xy, _20536.zw);
                                            if (_20537 < 0.0)
                                            {
                                                _18842 = texture(tex8, vec3(_18849, _20538));
                                                break;
                                            }
                                            _18842 = texture(tex9, vec4(vec3(_18849, _20537), _20538));
                                            break;
                                        } while(false);
                                        _18789++;
                                        _18790 += _18842;
                                        continue;
                                    }
                                    _18356 = _18790 / _18795;
                                    break;
                                }
                                do
                                {
                                    vec2 _18871 = clamp(_19662, _20536.xy, _20536.zw);
                                    if (_20537 < 0.0)
                                    {
                                        _18864 = texture(tex8, vec3(_18871, _20538));
                                        break;
                                    }
                                    _18864 = texture(tex9, vec4(vec3(_18871, _20537), _20538));
                                    break;
                                } while(false);
                                _18356 = _18864;
                                break;
                            } while(false);
                            _18339 = _18356;
                            break;
                        } while(false);
                        if (_17623 > 0.0)
                        {
                            do
                            {
                                if (_19693 >= 0.0)
                                {
                                    _18886 = _19693;
                                    break;
                                }
                                do
                                {
                                    if (_19691 == 1)
                                    {
                                        float _18913 = _19692 * _19690;
                                        float _18914 = _18913 * 0.5;
                                        float _18915 = _18913 * (-0.5);
                                        do
                                        {
                                            vec2 _19011 = clamp(_19689 + vec2(_18915), _20557.xy, _20557.zw);
                                            if (_20558 < 0.0)
                                            {
                                                _19004 = texture(tex8, vec3(_19011, _20559));
                                                break;
                                            }
                                            _19004 = texture(tex9, vec4(vec3(_19011, _20558), _20559));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _19033 = clamp(_19689 + vec2(_18914, _18915), _20557.xy, _20557.zw);
                                            if (_20558 < 0.0)
                                            {
                                                _19026 = texture(tex8, vec3(_19033, _20559));
                                                break;
                                            }
                                            _19026 = texture(tex9, vec4(vec3(_19033, _20558), _20559));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _19055 = clamp(_19689 + vec2(_18915, _18914), _20557.xy, _20557.zw);
                                            if (_20558 < 0.0)
                                            {
                                                _19048 = texture(tex8, vec3(_19055, _20559));
                                                break;
                                            }
                                            _19048 = texture(tex9, vec4(vec3(_19055, _20558), _20559));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _19077 = clamp(_19689 + vec2(_18914), _20557.xy, _20557.zw);
                                            if (_20558 < 0.0)
                                            {
                                                _19070 = texture(tex8, vec3(_19077, _20559));
                                                break;
                                            }
                                            _19070 = texture(tex9, vec4(vec3(_19077, _20558), _20559));
                                            break;
                                        } while(false);
                                        _18903 = (((_19004 + _19026) + _19048) + _19070) * 0.25;
                                        break;
                                    }
                                    if (_19691 == 2)
                                    {
                                        int _18905 = -1;
                                        float _18906 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_18905 <= 1))
                                            {
                                                break;
                                            }
                                            int _18907 = -1;
                                            for (;;)
                                            {
                                                if (!(_18907 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _19099 = clamp(_19689 + (vec2(float(_18907), float(_18905)) * (_19692 * _19690)), _20557.xy, _20557.zw);
                                                    if (_20558 < 0.0)
                                                    {
                                                        _19092 = texture(tex8, vec3(_19099, _20559));
                                                        break;
                                                    }
                                                    _19092 = texture(tex9, vec4(vec3(_19099, _20558), _20559));
                                                    break;
                                                } while(false);
                                                _18907++;
                                                _18906 += _19092;
                                                continue;
                                            }
                                            _18905++;
                                            continue;
                                        }
                                        _18903 = _18906 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_19691 >= 3)
                                    {
                                        _18904 = _19691 <= 5;
                                    }
                                    else
                                    {
                                        _18904 = false;
                                    }
                                    if (_18904)
                                    {
                                        int _18986 = 3 + (2 * (_19691 - 3));
                                        vec2 _19125 = (_19689 / vec2(_19690)) + vec2(0.5);
                                        vec2 _19126 = floor(_19125);
                                        vec2 _19127 = _19125 - _19126;
                                        vec2 _19130 = (_19126 - vec2(0.5)) * _19690;
                                        float _19131 = _19127.x;
                                        if (_18986 == 3)
                                        {
                                            float _19246 = 2.0 * _19131;
                                            float _19247 = 3.0 - _19246;
                                            float _19248 = 1.0 + _19246;
                                            _19113 = vec4(_19247, _19248, 0.0, 0.0);
                                            _19114 = vec4(((2.0 - _19131) / _19247) - 1.0, (_19131 / _19248) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_18986 == 5)
                                            {
                                                float _19231 = 3.0 * _19131;
                                                float _19232 = 4.0 - _19231;
                                                float _19233 = 1.0 + _19231;
                                                _19113 = vec4(_19232, 7.0, _19233, 0.0);
                                                _19114 = vec4(((3.0 - (2.0 * _19131)) / _19232) - 2.0, (3.0 + _19131) * 0.14285714924335479736328125, (_19131 / _19233) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _19205 = 5.0 * _19131;
                                                float _19206 = _19205 - 6.0;
                                                float _19207 = 11.0 * _19131;
                                                float _19208 = _19207 - 28.0;
                                                float _19210 = (-17.0) - _19207;
                                                float _19212 = (-1.0) - _19205;
                                                _19113 = vec4(_19206, _19208, _19210, _19212);
                                                float _19214 = 4.0 * _19131;
                                                _19114 = vec4(((_19214 - 5.0) / _19206) - 3.0, ((_19214 - 16.0) / _19208) - 1.0, (((-5.0) - (7.0 * _19131)) / _19210) + 1.0, ((-_19131) / _19212) + 3.0);
                                            }
                                        }
                                        float _19133 = _19127.y;
                                        if (_18986 == 3)
                                        {
                                            float _19303 = 2.0 * _19133;
                                            float _19304 = 3.0 - _19303;
                                            float _19305 = 1.0 + _19303;
                                            _19115 = vec4(_19304, _19305, 0.0, 0.0);
                                            _19116 = vec4(((2.0 - _19133) / _19304) - 1.0, (_19133 / _19305) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_18986 == 5)
                                            {
                                                float _19288 = 3.0 * _19133;
                                                float _19289 = 4.0 - _19288;
                                                float _19290 = 1.0 + _19288;
                                                _19115 = vec4(_19289, 7.0, _19290, 0.0);
                                                _19116 = vec4(((3.0 - (2.0 * _19133)) / _19289) - 2.0, (3.0 + _19133) * 0.14285714924335479736328125, (_19133 / _19290) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _19262 = 5.0 * _19133;
                                                float _19263 = _19262 - 6.0;
                                                float _19264 = 11.0 * _19133;
                                                float _19265 = _19264 - 28.0;
                                                float _19267 = (-17.0) - _19264;
                                                float _19269 = (-1.0) - _19262;
                                                _19115 = vec4(_19263, _19265, _19267, _19269);
                                                float _19271 = 4.0 * _19133;
                                                _19116 = vec4(((_19271 - 5.0) / _19263) - 3.0, ((_19271 - 16.0) / _19265) - 1.0, (((-5.0) - (7.0 * _19133)) / _19267) + 1.0, ((-_19133) / _19269) + 3.0);
                                            }
                                        }
                                        int _19136 = (_18986 / 2) + 1;
                                        int _19117 = 0;
                                        float _19118 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_19117 < 4))
                                            {
                                                break;
                                            }
                                            if (_19117 >= _19136)
                                            {
                                                break;
                                            }
                                            int _19119 = 0;
                                            for (;;)
                                            {
                                                if (!(_19119 < 4))
                                                {
                                                    break;
                                                }
                                                if (_19119 >= _19136)
                                                {
                                                    break;
                                                }
                                                int _19161 = _19119;
                                                do
                                                {
                                                    vec2 _19322 = clamp(_19130 + (vec2(_19114[_19161], _19116[_19117]) * _19690), _20557.xy, _20557.zw);
                                                    if (_20558 < 0.0)
                                                    {
                                                        _19315 = texture(tex8, vec3(_19322, _20559));
                                                        break;
                                                    }
                                                    _19315 = texture(tex9, vec4(vec3(_19322, _20558), _20559));
                                                    break;
                                                } while(false);
                                                _19119++;
                                                _19118 += ((_19113[_19161] * _19115[_19117]) * _19315);
                                                continue;
                                            }
                                            _19117++;
                                            continue;
                                        }
                                        _18903 = _19118 / (dot(_19113, vec4(1.0)) * dot(_19115, vec4(1.0)));
                                        break;
                                    }
                                    if (_19691 == 6)
                                    {
                                        int _18996 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _18997 = _19692 * _19690;
                                        float _19341 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _19336 = 0;
                                        float _19337 = 0.0;
                                        float _19342 = float(_18996);
                                        for (;;)
                                        {
                                            if (!(_19336 < 32))
                                            {
                                                break;
                                            }
                                            if (_19336 >= _18996)
                                            {
                                                break;
                                            }
                                            float _19363 = (float(_19336) * 2.3999631404876708984375) + _19341;
                                            do
                                            {
                                                vec2 _19396 = clamp(_19689 + (vec2(cos(_19363), sin(_19363)) * (sqrt((float(_19336) + 0.5) / _19342) * _18997)), _20557.xy, _20557.zw);
                                                if (_20558 < 0.0)
                                                {
                                                    _19389 = texture(tex8, vec3(_19396, _20559));
                                                    break;
                                                }
                                                _19389 = texture(tex9, vec4(vec3(_19396, _20558), _20559));
                                                break;
                                            } while(false);
                                            _19336++;
                                            _19337 += _19389;
                                            continue;
                                        }
                                        _18903 = _19337 / _19342;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _19418 = clamp(_19689, _20557.xy, _20557.zw);
                                        if (_20558 < 0.0)
                                        {
                                            _19411 = texture(tex8, vec3(_19418, _20559));
                                            break;
                                        }
                                        _19411 = texture(tex9, vec4(vec3(_19418, _20558), _20559));
                                        break;
                                    } while(false);
                                    _18903 = _19411;
                                    break;
                                } while(false);
                                _18886 = _18903;
                                break;
                            } while(false);
                            _17625 = mix(_18339, _18886, _17623);
                        }
                        else
                        {
                            _17625 = _18339;
                        }
                        _17620 = mix(1.0, _17625, SceneLights_1.gObjectLights.data[_16970].shadow.y);
                        break;
                    } while(false);
                    _16971 = _17620;
                }
                else
                {
                    _16971 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_16970].shadow.x + 0.5) - 1) == 16)
                {
                    _16969 = _16971;
                }
                do
                {
                    int _19441 = int(SceneLights_1.gObjectLights.data[_16970].color.w);
                    if (_19441 == 3)
                    {
                        _19435 = -SceneLights_1.gObjectLights.data[_16970].direction.xyz;
                        _19433 = 0.0;
                        _19434 = 1.0;
                        _19436 = SceneLights_1.gObjectLights.data[_16970].color.xyz;
                    }
                    else
                    {
                        vec3 _19447 = SceneLights_1.gObjectLights.data[_16970].position.xyz - _17084;
                        float _19449 = max(length(_19447), 9.9999999747524270787835121154785e-07);
                        if (_19449 >= SceneLights_1.gObjectLights.data[_16970].position.w)
                        {
                            break;
                        }
                        vec3 _19455 = _19447 / vec3(_19449);
                        float _19456 = _19449 / SceneLights_1.gObjectLights.data[_16970].position.w;
                        float _19461 = clamp(1.0 - (((_19456 * _19456) * _19456) * _19456), 0.0, 1.0);
                        float _19473 = (_19461 * _19461) / max((SceneLights_1.gObjectLights.data[_16970].attenuation.x + (SceneLights_1.gObjectLights.data[_16970].attenuation.y * _19449)) + ((SceneLights_1.gObjectLights.data[_16970].attenuation.z * _19449) * _19449), 9.9999999747524270787835121154785e-07);
                        if (_19441 == 2)
                        {
                            float _19561 = dot(-_19455, SceneLights_1.gObjectLights.data[_16970].direction.xyz);
                            if (_19561 <= SceneLights_1.gObjectLights.data[_16970].spot.y)
                            {
                                break;
                            }
                            if (_19561 < SceneLights_1.gObjectLights.data[_16970].spot.x)
                            {
                                _19434 = _19473 * pow(max((_19561 - SceneLights_1.gObjectLights.data[_16970].spot.y) / max(SceneLights_1.gObjectLights.data[_16970].spot.x - SceneLights_1.gObjectLights.data[_16970].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_16970].direction.w);
                            }
                            else
                            {
                                _19434 = _19473;
                            }
                            _19433 = 0.0;
                            _19435 = SceneLights_1.gObjectLights.data[_16970].color.xyz;
                        }
                        else
                        {
                            if (_19441 == 4)
                            {
                                vec3 _19480 = -_19447;
                                float _19483 = dot(_19480, SceneLights_1.gObjectLights.data[_16970].direction.xyz);
                                if (_19483 <= SceneLights_1.gObjectLights.data[_16970].attenuation.w)
                                {
                                    break;
                                }
                                float _19495 = sqrt(SceneLights_1.gObjectLights.data[_16970].attenuation.w * 0.5);
                                if (_19495 > 0.0)
                                {
                                    _19433 = smoothstep(SceneLights_1.gObjectLights.data[_16970].attenuation.w, SceneLights_1.gObjectLights.data[_16970].attenuation.w + _19495, _19483);
                                }
                                else
                                {
                                    _19433 = 1.0;
                                }
                                float _19508 = (dot(_19480, SceneLights_1.gObjectLights.data[_16970].up.xyz) * SceneLights_1.gObjectLights.data[_16970].beam.w) - (_19483 * SceneLights_1.gObjectLights.data[_16970].beam.z);
                                if (_19508 >= SceneLights_1.gObjectLights.data[_16970].spot.x)
                                {
                                    break;
                                }
                                vec2 _19523 = (vec2(dot(_19480, cross(SceneLights_1.gObjectLights.data[_16970].direction.xyz, SceneLights_1.gObjectLights.data[_16970].up.xyz) * SceneLights_1.gObjectLights.data[_16970].up.w), dot(_19447, SceneLights_1.gObjectLights.data[_16970].up.xyz)) / vec2(_19483)) * SceneLights_1.gObjectLights.data[_16970].beam.x;
                                if (dot(_19523, _19523) >= 1.0)
                                {
                                    break;
                                }
                                if (SceneLights_1.gObjectLights.data[_16970].beam.y >= 0.0)
                                {
                                    _19434 = 0.89999997615814208984375;
                                    _19435 = SceneLights_1.gObjectLights.data[_16970].color.xyz * textureLod(tex15, vec2((((_19523.x * 0.5) + 0.5) + SceneLights_1.gObjectLights.data[_16970].beam.y) * 0.5, (_19523.y * 0.5) + 0.5), 0.0).xyz;
                                }
                                else
                                {
                                    _19434 = 0.5;
                                    _19435 = SceneLights_1.gObjectLights.data[_16970].color.xyz;
                                }
                                float _19548 = _19434;
                                float _19553 = _19433;
                                _19433 = max(0.0, SceneLights_1.gObjectLights.data[_16970].direction.w);
                                _19434 = _19473 * (_19553 * smoothstep(0.0, SceneLights_1.gObjectLights.data[_16970].spot.y, SceneLights_1.gObjectLights.data[_16970].spot.x - _19508));
                                _19435 *= (1.0 - smoothstep(_19548, 1.0, length(_19523)));
                            }
                            else
                            {
                                _19433 = 0.0;
                                _19434 = _19473;
                                _19435 = SceneLights_1.gObjectLights.data[_16970].color.xyz;
                            }
                        }
                        vec3 _19581 = _19435;
                        _19435 = _19455;
                        _19436 = _19581;
                    }
                    float _19588 = _19434 * _16971;
                    float _19590 = dot(_5439, _19435);
                    float _19595 = (_19590 + _19433) / (1.0 + _19433);
                    if (_19595 <= 0.0)
                    {
                        break;
                    }
                    _16967 += ((_19436 * _19595) * _19588);
                    if (_19590 <= 0.0)
                    {
                        break;
                    }
                    _16968 += ((_19436 * pow(max(dot(_5439, normalize(_19435 + _17072)), 0.0), _17076)) * _19588);
                    break;
                } while(false);
                _16970++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _16971 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _16971 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _16965 = max(_17606 - (_17561 * ((1.0 - _16969) * SceneLights_1.gLateParams.y)), vec3(0.0));
                _16966 = _20526 * (1.0 - ((1.0 - _16969) * SceneLights_1.gLateParams.y));
            }
            else
            {
                _16965 = _17606;
                _16966 = _20526;
            }
            _16965 = (_16965 + (max(_17339 - _17561, vec3(0.0)) * _16967)) + (_16968 * _16971);
        }
        else
        {
            _16966 = _20526;
            _16965 = _17339;
        }
        vec3 _19624 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _19626 = _19624 * vec3(0.077399380505084991455078125);
        vec3 _19631 = pow((_19624 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _19619;
        if (_19624.x <= 0.040449999272823333740234375)
        {
            _19619 = _19626.x;
        }
        else
        {
            _19619 = _19631.x;
        }
        float _19620;
        if (_19624.y <= 0.040449999272823333740234375)
        {
            _19620 = _19626.y;
        }
        else
        {
            _19620 = _19631.y;
        }
        float _19621;
        if (_19624.z <= 0.040449999272823333740234375)
        {
            _19621 = _19626.z;
        }
        else
        {
            _19621 = _19631.z;
        }
        _16964 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_19619, _19620, _19621), _16965 + _16966, vec3(_17185)), _20523.w);
        break;
    } while(false);
    rhi_FragColor = _16964;
}

