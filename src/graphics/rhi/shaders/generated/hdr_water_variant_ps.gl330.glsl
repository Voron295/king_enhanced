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
    bool _17487 = false;
    bool _14340 = false;
    bool _14133 = false;
    bool _13428 = false;
    bool _11611 = false;
    bool _11404 = false;
    bool _10699 = false;
    bool _8882 = false;
    bool _8675 = false;
    bool _7970 = false;
    vec3 _5377 = dFdx(vView.xyz);
    vec3 _5380 = dFdy(vView.xyz);
    vec3 _5352 = normalize(cross(_5377, _5380));
    vec3 _5346;
    if (dot(_5352, vView.xyz) > 0.0)
    {
        _5346 = -_5352;
    }
    else
    {
        _5346 = _5352;
    }
    float _5359 = length(vNormal.xyz);
    if (_5359 > 9.9999999747524270787835121154785e-07)
    {
        _5346 = vNormal.xyz / vec3(_5359);
    }
    else
    {
        _5346 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_5346, _5346) < (-0.89999997615814208984375))
    {
        _5346 = -_5346;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _5382;
    do
    {
        int _5383;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _5383 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _5383 = -1;
        }
        bool _5384;
        if (_5383 >= 0)
        {
            _5384 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _5384 = false;
        }
        if (_5384)
        {
            float _5418 = (SceneMaterial_1.gMatParams.z * float(_5383)) * 0.0039215688593685626983642578125;
            float _5385;
            if (_5418 > 0.9900000095367431640625)
            {
                _5385 = 1.0;
            }
            else
            {
                _5385 = _5418;
            }
            _5382 = _5385;
            break;
        }
        _5382 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _5382);
    bool _5447 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    vec3 _5654 = dFdx(vView.xyz);
    vec3 _5657 = dFdy(vView.xyz);
    vec3 _5452 = cross(_5654, _5657);
    bool _5453 = STAGES > 0;
    vec4 _5430;
    if (_5453)
    {
        if (S0_TEX != 0)
        {
            vec2 _5658;
            if (S0_UV == 1)
            {
                _5658 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _5658 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _5658 = vUv3;
                    }
                    else
                    {
                        _5658 = vUv0;
                    }
                }
            }
            _5430 = texture(tex0, _5658);
        }
        else
        {
            _5430 = vec4(1.0);
        }
    }
    else
    {
        _5430 = vec4(1.0);
    }
    bool _5465 = STAGES > 1;
    vec4 _5431;
    vec2 _5432;
    if (_5465)
    {
        if (S1_TEX != 0)
        {
            vec2 _5678;
            if (S1_UV == 1)
            {
                _5678 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _5678 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _5678 = vUv3;
                    }
                    else
                    {
                        _5678 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _5698;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _5717 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _5720 = cos(_5717) * SceneMaterial_1.gStageBump.data[0].x;
                        float _5722 = sin(_5717) * SceneMaterial_1.gStageBump.data[0].x;
                        _5698 = vec4(_5720, _5722, -_5722, _5720);
                    }
                    else
                    {
                        _5698 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _5734 = ((_5430.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5736 = _5734.x;
                    float _5739 = _5734.y;
                    _5432 = _5678 + vec2((_5698.x * _5736) + (_5698.z * _5739), (_5698.y * _5736) + (_5698.w * _5739));
                }
                else
                {
                    _5432 = _5678;
                }
            }
            else
            {
                _5432 = _5678;
            }
            _5431 = texture(tex1, _5432);
        }
        else
        {
            _5431 = vec4(1.0);
        }
    }
    else
    {
        _5431 = vec4(1.0);
    }
    bool _5490 = STAGES > 2;
    vec4 _5433;
    if (_5490)
    {
        if (S2_TEX != 0)
        {
            vec2 _5748;
            if (S2_UV == 1)
            {
                _5748 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _5748 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _5748 = vUv3;
                    }
                    else
                    {
                        _5748 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _5768;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _5787 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _5790 = cos(_5787) * SceneMaterial_1.gStageBump.data[1].x;
                        float _5792 = sin(_5787) * SceneMaterial_1.gStageBump.data[1].x;
                        _5768 = vec4(_5790, _5792, -_5792, _5790);
                    }
                    else
                    {
                        _5768 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _5804 = ((_5431.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5806 = _5804.x;
                    float _5809 = _5804.y;
                    _5432 = _5748 + vec2((_5768.x * _5806) + (_5768.z * _5809), (_5768.y * _5806) + (_5768.w * _5809));
                }
                else
                {
                    _5432 = _5748;
                }
            }
            else
            {
                _5432 = _5748;
            }
            _5433 = texture(tex2, _5432);
        }
        else
        {
            _5433 = vec4(1.0);
        }
    }
    else
    {
        _5433 = vec4(1.0);
    }
    bool _5515 = STAGES > 3;
    vec4 _5434;
    if (_5515)
    {
        if (S3_TEX != 0)
        {
            vec2 _5818;
            if (S3_UV == 1)
            {
                _5818 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _5818 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _5818 = vUv3;
                    }
                    else
                    {
                        _5818 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _5838;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _5857 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _5860 = cos(_5857) * SceneMaterial_1.gStageBump.data[2].x;
                        float _5862 = sin(_5857) * SceneMaterial_1.gStageBump.data[2].x;
                        _5838 = vec4(_5860, _5862, -_5862, _5860);
                    }
                    else
                    {
                        _5838 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _5874 = ((_5433.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5876 = _5874.x;
                    float _5879 = _5874.y;
                    _5432 = _5818 + vec2((_5838.x * _5876) + (_5838.z * _5879), (_5838.y * _5876) + (_5838.w * _5879));
                }
                else
                {
                    _5432 = _5818;
                }
            }
            else
            {
                _5432 = _5818;
            }
            _5434 = texture(tex3, _5432);
        }
        else
        {
            _5434 = vec4(1.0);
        }
    }
    else
    {
        _5434 = vec4(1.0);
    }
    if (_5453)
    {
        if (S0_TEX == 2)
        {
            if (_5430.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5465)
    {
        if (S1_TEX == 2)
        {
            if (_5431.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5490)
    {
        if (S2_TEX == 2)
        {
            if (_5433.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5515)
    {
        if (S3_TEX == 2)
        {
            if (_5434.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _5435;
    if (_5447)
    {
        _5435 = S0_COLOR_OP != 22;
    }
    else
    {
        _5435 = false;
    }
    vec4 _5888;
    if (_5435)
    {
        vec3 _5937 = clamp(_5430.xyz, vec3(0.0), vec3(1.0));
        vec3 _5905 = _5937 * 12.9200000762939453125;
        vec3 _5909 = (pow(_5937, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _5899;
        if (_5937.x <= 0.003130800090730190277099609375)
        {
            _5899 = _5905.x;
        }
        else
        {
            _5899 = _5909.x;
        }
        float _5900;
        if (_5937.y <= 0.003130800090730190277099609375)
        {
            _5900 = _5905.y;
        }
        else
        {
            _5900 = _5909.y;
        }
        float _5901;
        if (_5937.z <= 0.003130800090730190277099609375)
        {
            _5901 = _5905.z;
        }
        else
        {
            _5901 = _5909.z;
        }
        _5888 = vec4(vec3(_5899, _5900, _5901), _5430.w);
    }
    else
    {
        _5888 = _5430;
    }
    bool _5938;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _5938 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _5938 = false;
    }
    vec4 _5939;
    if (_5938)
    {
        _5939 = vec4(0.0, 0.0, 0.0, _5888.w);
    }
    else
    {
        _5939 = _5888;
    }
    if (_5447)
    {
        _5435 = S1_COLOR_OP != 22;
    }
    else
    {
        _5435 = false;
    }
    vec4 _5966;
    if (_5435)
    {
        vec3 _6015 = clamp(_5431.xyz, vec3(0.0), vec3(1.0));
        vec3 _5983 = _6015 * 12.9200000762939453125;
        vec3 _5987 = (pow(_6015, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _5977;
        if (_6015.x <= 0.003130800090730190277099609375)
        {
            _5977 = _5983.x;
        }
        else
        {
            _5977 = _5987.x;
        }
        float _5978;
        if (_6015.y <= 0.003130800090730190277099609375)
        {
            _5978 = _5983.y;
        }
        else
        {
            _5978 = _5987.y;
        }
        float _5979;
        if (_6015.z <= 0.003130800090730190277099609375)
        {
            _5979 = _5983.z;
        }
        else
        {
            _5979 = _5987.z;
        }
        _5966 = vec4(vec3(_5977, _5978, _5979), _5431.w);
    }
    else
    {
        _5966 = _5431;
    }
    bool _6016;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6016 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _6016 = false;
    }
    vec4 _6017;
    if (_6016)
    {
        _6017 = vec4(0.0, 0.0, 0.0, _5966.w);
    }
    else
    {
        _6017 = _5966;
    }
    vec4 _5436 = _6017;
    if (_5447)
    {
        _5435 = S2_COLOR_OP != 22;
    }
    else
    {
        _5435 = false;
    }
    vec4 _6044;
    if (_5435)
    {
        vec3 _6093 = clamp(_5433.xyz, vec3(0.0), vec3(1.0));
        vec3 _6061 = _6093 * 12.9200000762939453125;
        vec3 _6065 = (pow(_6093, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6055;
        if (_6093.x <= 0.003130800090730190277099609375)
        {
            _6055 = _6061.x;
        }
        else
        {
            _6055 = _6065.x;
        }
        float _6056;
        if (_6093.y <= 0.003130800090730190277099609375)
        {
            _6056 = _6061.y;
        }
        else
        {
            _6056 = _6065.y;
        }
        float _6057;
        if (_6093.z <= 0.003130800090730190277099609375)
        {
            _6057 = _6061.z;
        }
        else
        {
            _6057 = _6065.z;
        }
        _6044 = vec4(vec3(_6055, _6056, _6057), _5433.w);
    }
    else
    {
        _6044 = _5433;
    }
    bool _6094;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6094 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _6094 = false;
    }
    vec4 _6095;
    if (_6094)
    {
        _6095 = vec4(0.0, 0.0, 0.0, _6044.w);
    }
    else
    {
        _6095 = _6044;
    }
    vec4 _5437 = _6095;
    vec4 _6122;
    if (_5447)
    {
        vec3 _6171 = clamp(_5434.xyz, vec3(0.0), vec3(1.0));
        vec3 _6139 = _6171 * 12.9200000762939453125;
        vec3 _6143 = (pow(_6171, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6133;
        if (_6171.x <= 0.003130800090730190277099609375)
        {
            _6133 = _6139.x;
        }
        else
        {
            _6133 = _6143.x;
        }
        float _6134;
        if (_6171.y <= 0.003130800090730190277099609375)
        {
            _6134 = _6139.y;
        }
        else
        {
            _6134 = _6143.y;
        }
        float _6135;
        if (_6171.z <= 0.003130800090730190277099609375)
        {
            _6135 = _6139.z;
        }
        else
        {
            _6135 = _6143.z;
        }
        _6122 = vec4(vec3(_6133, _6134, _6135), _5434.w);
    }
    else
    {
        _6122 = _5434;
    }
    bool _6172;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6172 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _6172 = false;
    }
    vec4 _6173;
    if (_6172)
    {
        _6173 = vec4(0.0, 0.0, 0.0, _6122.w);
    }
    else
    {
        _6173 = _6122;
    }
    vec4 _5438 = _6173;
    vec3 _5439 = vec3(0.0);
    do
    {
        if (SceneWater_1.gWaterProbe.w < 0.0)
        {
            break;
        }
        int _6216 = (SceneObject_1.gObjectFlags.x >> 16) & 3;
        vec2 _6201;
        if (S0_COLOR_OP == 22)
        {
            if (S0_TEX != 0)
            {
                vec4 _6284;
                if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                {
                    float _6303 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                    float _6306 = cos(_6303) * SceneMaterial_1.gStageBump.data[0].x;
                    float _6308 = sin(_6303) * SceneMaterial_1.gStageBump.data[0].x;
                    _6284 = vec4(_6306, _6308, -_6308, _6306);
                }
                else
                {
                    _6284 = SceneMaterial_1.gStageBump.data[0];
                }
                vec2 _6320 = ((_5430.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6322 = _6320.x;
                float _6325 = _6320.y;
                _6201 = vec2((_6284.x * _6322) + (_6284.z * _6325), (_6284.y * _6322) + (_6284.w * _6325));
            }
            else
            {
                _6201 = vec2(0.0);
            }
        }
        else
        {
            _6201 = vec2(0.0);
        }
        vec2 _6202;
        if (S1_COLOR_OP == 22)
        {
            if (S1_TEX != 0)
            {
                vec4 _6334;
                if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                {
                    float _6353 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                    float _6356 = cos(_6353) * SceneMaterial_1.gStageBump.data[1].x;
                    float _6358 = sin(_6353) * SceneMaterial_1.gStageBump.data[1].x;
                    _6334 = vec4(_6356, _6358, -_6358, _6356);
                }
                else
                {
                    _6334 = SceneMaterial_1.gStageBump.data[1];
                }
                vec2 _6370 = ((_5431.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6372 = _6370.x;
                float _6375 = _6370.y;
                _6202 = vec2((_6334.x * _6372) + (_6334.z * _6375), (_6334.y * _6372) + (_6334.w * _6375));
            }
            else
            {
                _6202 = vec2(0.0);
            }
        }
        else
        {
            _6202 = vec2(0.0);
        }
        vec2 _6203;
        if (S2_COLOR_OP == 22)
        {
            if (S2_TEX != 0)
            {
                vec4 _6384;
                if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                {
                    float _6403 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                    float _6406 = cos(_6403) * SceneMaterial_1.gStageBump.data[2].x;
                    float _6408 = sin(_6403) * SceneMaterial_1.gStageBump.data[2].x;
                    _6384 = vec4(_6406, _6408, -_6408, _6406);
                }
                else
                {
                    _6384 = SceneMaterial_1.gStageBump.data[2];
                }
                vec2 _6420 = ((_5433.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6422 = _6420.x;
                float _6425 = _6420.y;
                _6203 = vec2((_6384.x * _6422) + (_6384.z * _6425), (_6384.y * _6422) + (_6384.w * _6425));
            }
            else
            {
                _6203 = vec2(0.0);
            }
        }
        else
        {
            _6203 = vec2(0.0);
        }
        if (STAGES > 1)
        {
            if (S1_TEX != 0)
            {
                if (_6216 == 1)
                {
                    vec3 _6434;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _6434 = vNormal.xyz;
                    }
                    else
                    {
                        _6434 = _5452;
                    }
                    if (dot(_6434, vView.xyz) > 0.0)
                    {
                        _6434 = -_6434;
                    }
                    vec3 _6638 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6675 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6679 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6683 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6684 = cross(_6679, _6683);
                    vec3 _6693 = vec3(dot(_6638, _6684), dot(_6638, cross(_6683, _6675)), dot(_6638, cross(_6675, _6679))) / vec3(dot(_6675, _6684));
                    vec3 _6459 = -vView.xyz;
                    vec3 _6784 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6788 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6792 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6793 = cross(_6788, _6792);
                    vec3 _6461 = normalize(vec3(dot(_6459, _6793), dot(_6459, cross(_6792, _6784)), dot(_6459, cross(_6784, _6788))) / vec3(dot(_6784, _6793)));
                    vec3 _6893 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6897 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6901 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6902 = cross(_6897, _6901);
                    vec3 _6464 = normalize(vec3(dot(_6434, _6902), dot(_6434, cross(_6901, _6893)), dot(_6434, cross(_6893, _6897))) / vec3(dot(_6893, _6902)));
                    vec3 _6469 = normalize(vec3(_6464.xy * 0.00999999977648258209228515625, _6464.z));
                    vec3 _6435;
                    if (abs(_6469.z) < 0.89999997615814208984375)
                    {
                        _6435 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _6435 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _6478 = normalize(cross(_6435, _6469));
                    vec2 _6482 = _6201 * SceneWater_1.gWaterParams.x;
                    vec3 _6490 = normalize((_6469 + (_6478 * _6482.x)) + (cross(_6469, _6478) * _6482.y));
                    vec3 _6492 = reflect(-_6461, _6490);
                    float _6493 = dot(_6492, _6469);
                    vec3 _6436;
                    if (_6493 < 0.0)
                    {
                        _6436 = normalize(_6492 - (_6469 * (2.0 * _6493)));
                    }
                    else
                    {
                        _6436 = _6492;
                    }
                    float _7001 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _7023 = vec4(_6693, 1.0);
                    vec3 _7031 = vec3(dot(_7023, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_7023, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_7023, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _7070 = _7031 + (vec3(dot(_6469, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_6469, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_6469, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_7031.z))));
                    vec3 _6517 = normalize(vec3(dot(_6436, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_6436, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_6436, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _7108 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _20016;
                    float _20017;
                    float _20018;
                    float _20019;
                    float _20020;
                    do
                    {
                        vec2 _20052 = vec2(0.0);
                        float _20053 = 0.0;
                        float _20054 = 0.0;
                        float _20055 = 0.0;
                        float _20056 = 0.0;
                        bool _7130;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _7130 = true;
                        }
                        else
                        {
                            _7130 = _7001 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_7130)
                        {
                            _7130 = true;
                        }
                        else
                        {
                            _7130 = _7070.z <= 0.0500000007450580596923828125;
                        }
                        if (_7130)
                        {
                            _20016 = _20052;
                            _20017 = _20053;
                            _20018 = _20054;
                            _20019 = _20055;
                            _20020 = _20056;
                            break;
                        }
                        float _7185 = _6517.z;
                        float _7131;
                        if (_7185 < 0.0)
                        {
                            _7131 = min(SceneWater_1.gWaterSsr.params.z, (_7070.z - 0.0500000007450580596923828125) / (-_7185));
                        }
                        else
                        {
                            _7131 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_7131 <= 0.0)
                        {
                            _20016 = _20052;
                            _20017 = _20053;
                            _20018 = _20054;
                            _20019 = _20055;
                            _20020 = _20056;
                            break;
                        }
                        vec3 _7202 = _7070 + (_6517 * _7131);
                        float _7491 = _7070.z;
                        vec3 _7512 = vec3((((vec2(((_7070.x * SceneWater_1.gWaterSsr.projection.x) / _7491) + SceneWater_1.gWaterSsr.projection.z, -(((_7070.y * SceneWater_1.gWaterSsr.projection.y) / _7491) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _7491);
                        float _7519 = _7202.z;
                        vec3 _7540 = vec3((((vec2(((_7202.x * SceneWater_1.gWaterSsr.projection.x) / _7519) + SceneWater_1.gWaterSsr.projection.z, -(((_7202.y * SceneWater_1.gWaterSsr.projection.y) / _7519) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _7519);
                        vec2 _7212 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _7214 = _7512.xy;
                        vec2 _7215 = _7540.xy - _7214;
                        float _7216 = length(_7215);
                        float _7544 = _7215.x;
                        float _7541;
                        if (_7544 > 0.0)
                        {
                            _7541 = min(1.0, (_7212.x - _7512.x) / _7544);
                        }
                        else
                        {
                            if (_7544 < 0.0)
                            {
                                _7541 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _7512.x) / _7544);
                            }
                            else
                            {
                                _7541 = 1.0;
                            }
                        }
                        float _7563 = _7215.y;
                        if (_7563 > 0.0)
                        {
                            _7541 = min(_7541, (_7212.y - _7512.y) / _7563);
                        }
                        else
                        {
                            if (_7563 < 0.0)
                            {
                                _7541 = min(_7541, (SceneWater_1.gWaterSsr.viewport.y - _7512.y) / _7563);
                            }
                        }
                        float _7584 = max(_7541, 0.0);
                        if ((_7216 * _7584) < 1.5)
                        {
                            _20016 = _20052;
                            _20017 = _20053;
                            _20018 = _20054;
                            _20019 = _20055;
                            _20020 = _20056;
                            break;
                        }
                        int _7225 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _7134 = -1.0;
                        _7130 = true;
                        bool _7132 = false;
                        float _7135 = _7070.z;
                        float _7136 = 0.0;
                        bool _7133 = true;
                        float _7137 = 0.0;
                        int _7138 = 0;
                        int _7139 = 0;
                        float _7227 = _7512.z;
                        float _7232 = float(_7225);
                        float _7236 = _7540.z - _7227;
                        float _7140;
                        float _7141;
                        bool _7142;
                        bool _7143;
                        bool _7144;
                        bool _7145;
                        bool _7146;
                        bool _7147;
                        bool _7148;
                        bool _7152;
                        float _7153;
                        float _7154;
                        for (;;)
                        {
                            if (!(_7138 < 128))
                            {
                                _7140 = -1.0;
                                break;
                            }
                            if (_7139 >= _7225)
                            {
                                _7140 = -1.0;
                                break;
                            }
                            float _7255 = (((float(_7139) + 1.0) - _7108) / _7232) * _7584;
                            float _7257 = 1.0 / mix(_7227, _7540.z, _7255);
                            float _7260 = (_7134 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_7130)
                            {
                                _7142 = !_7132;
                            }
                            else
                            {
                                _7142 = false;
                            }
                            if (_7142)
                            {
                                _7143 = _7134 > 0.0;
                            }
                            else
                            {
                                _7143 = false;
                            }
                            if (_7143)
                            {
                                _7144 = _7135 < _7260;
                            }
                            else
                            {
                                _7144 = false;
                            }
                            if (_7144)
                            {
                                _7145 = _7260 < _7257;
                            }
                            else
                            {
                                _7145 = false;
                            }
                            if (_7145)
                            {
                                float _7290 = ((1.0 / _7260) - _7227) / _7236;
                                if (_7290 > _7136)
                                {
                                    _7146 = _7290 < _7255;
                                }
                                else
                                {
                                    _7146 = false;
                                }
                                if (_7146)
                                {
                                    _7140 = _7290;
                                    _7141 = _7260;
                                }
                                else
                                {
                                    _7140 = _7255;
                                    _7141 = _7257;
                                }
                            }
                            else
                            {
                                _7146 = _7145;
                                _7140 = _7255;
                                _7141 = _7257;
                            }
                            if (!_7146)
                            {
                                _7139++;
                            }
                            if ((_7140 * _7216) >= 1.5)
                            {
                                float _7312 = _7140;
                                vec2 _7314 = mix(_7214, _7540.xy, vec2(_7312));
                                vec4 _7594 = texelFetch(tex11, ivec2(int(_7314.x), int(_7314.y)), 0);
                                float _7596 = _7594.w;
                                float _7317 = _7141 - _7596;
                                if (_7317 > 0.0)
                                {
                                    _7147 = _7130;
                                }
                                else
                                {
                                    _7147 = false;
                                }
                                if (_7147)
                                {
                                    _7148 = _7317 < (SceneWater_1.gWaterSsr.params.y + abs(_7141 - _7135));
                                }
                                else
                                {
                                    _7148 = false;
                                }
                                if (_7148)
                                {
                                    float _7149 = _7136;
                                    float _7150 = _7140;
                                    int _7151 = 0;
                                    for (;;)
                                    {
                                        if (!(_7151 < 5))
                                        {
                                            break;
                                        }
                                        float _7348 = (_7149 + _7150) * 0.5;
                                        vec2 _7352 = mix(_7214, _7540.xy, vec2(_7348));
                                        if ((1.0 / mix(_7227, _7540.z, _7348)) > texelFetch(tex11, ivec2(int(_7352.x), int(_7352.y)), 0).w)
                                        {
                                            _7153 = _7149;
                                            _7154 = _7348;
                                        }
                                        else
                                        {
                                            _7153 = _7348;
                                            _7154 = _7150;
                                        }
                                        _7149 = _7153;
                                        _7150 = _7154;
                                        _7151++;
                                        continue;
                                    }
                                    float _7370 = 1.0 / mix(_7227, _7540.z, _7149);
                                    float _7373 = 1.0 / mix(_7227, _7540.z, _7150);
                                    vec2 _7378 = mix(_7214, _7540.xy, vec2(_7150));
                                    if ((_7373 - texelFetch(tex11, ivec2(int(_7378.x), int(_7378.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_7373 - _7370)))
                                    {
                                        vec2 _7624 = mix(_7214, _7540.xy, vec2(_7149)) - vec2(0.5);
                                        vec2 _7625 = floor(_7624);
                                        vec2 _7626 = _7624 - _7625;
                                        vec2 _7628 = _7625 + vec2(0.5);
                                        vec2 _7630 = _7625 + vec2(1.5, 0.5);
                                        float _7632 = _7626.x;
                                        vec2 _7634 = _7625 + vec2(0.5, 1.5);
                                        vec2 _7636 = _7625 + vec2(1.5);
                                        float _7388 = _7370 - mix(mix(texelFetch(tex11, ivec2(int(_7628.x), int(_7628.y)), 0).w, texelFetch(tex11, ivec2(int(_7630.x), int(_7630.y)), 0).w, _7632), mix(texelFetch(tex11, ivec2(int(_7634.x), int(_7634.y)), 0).w, texelFetch(tex11, ivec2(int(_7636.x), int(_7636.y)), 0).w, _7632), _7626.y);
                                        vec2 _7692 = mix(_7214, _7540.xy, vec2(_7150)) - vec2(0.5);
                                        vec2 _7693 = floor(_7692);
                                        vec2 _7694 = _7692 - _7693;
                                        vec2 _7696 = _7693 + vec2(0.5);
                                        vec2 _7698 = _7693 + vec2(1.5, 0.5);
                                        float _7700 = _7694.x;
                                        vec2 _7702 = _7693 + vec2(0.5, 1.5);
                                        vec2 _7704 = _7693 + vec2(1.5);
                                        float _7393 = _7373 - mix(mix(texelFetch(tex11, ivec2(int(_7696.x), int(_7696.y)), 0).w, texelFetch(tex11, ivec2(int(_7698.x), int(_7698.y)), 0).w, _7700), mix(texelFetch(tex11, ivec2(int(_7702.x), int(_7702.y)), 0).w, texelFetch(tex11, ivec2(int(_7704.x), int(_7704.y)), 0).w, _7700), _7694.y);
                                        if (_7393 > _7388)
                                        {
                                            _7134 = max(_7149 + ((_7150 - _7149) * clamp((-_7388) / (_7393 - _7388), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _7134 = _7150;
                                        }
                                        _7140 = _7134;
                                        break;
                                    }
                                }
                                bool _7413 = _7317 <= 0.0;
                                if (_7133)
                                {
                                    _7152 = _7413;
                                }
                                else
                                {
                                    _7152 = false;
                                }
                                _7133 = _7152;
                                _7134 = _7596;
                                _7130 = _7413;
                            }
                            if (_7133)
                            {
                                _7137 = _7140;
                            }
                            _7132 = _7146;
                            _7135 = _7141;
                            _7136 = _7140;
                            _7138++;
                            continue;
                        }
                        if (_7140 < 0.0)
                        {
                            float _7763 = _7070.z;
                            float _7764 = _7202.z - _7763;
                            float _7757;
                            if (abs(_7764) > 9.9999997473787516355514526367188e-05)
                            {
                                _7757 = clamp(((1.0 / mix(_7227, _7540.z, _7137)) - _7763) / _7764, 0.0, 1.0);
                            }
                            else
                            {
                                _7757 = _7137;
                            }
                            float _7774 = _7757 * _7131;
                            _20056 = _7774;
                            _20016 = _20052;
                            _20017 = _20053;
                            _20018 = _20054;
                            _20019 = _20055;
                            _20020 = _7774;
                            break;
                        }
                        vec2 _20081 = mix(_7214, _7540.xy, vec2(_7140));
                        float _20082 = 1.0 / mix(_7227, _7540.z, _7140);
                        float _7781 = _7070.z;
                        float _7782 = _7202.z - _7781;
                        float _7775;
                        if (abs(_7782) > 9.9999997473787516355514526367188e-05)
                        {
                            _7775 = clamp(((1.0 / mix(_7227, _7540.z, _7140)) - _7781) / _7782, 0.0, 1.0);
                        }
                        else
                        {
                            _7775 = _7140;
                        }
                        float _7792 = _7775 * _7131;
                        float _20083 = _7792;
                        float _20085 = _7792;
                        vec2 _7459 = min(_20081 - SceneWater_1.gWaterSsr.viewport.xy, _7212 - _20081) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _7141 = clamp(min(_7459.x, _7459.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _7141 = 1.0;
                        }
                        _20016 = _20081;
                        _20017 = _20082;
                        _20018 = _20083;
                        _20019 = ((_7141 * clamp((_7185 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_20083 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _7001));
                        _20020 = _20085;
                        break;
                    } while(false);
                    vec3 _19982;
                    bool _19983;
                    do
                    {
                        vec3 _19995 = _6436;
                        bool _19996 = false;
                        if (_20018 > 0.0)
                        {
                            vec3 _7806 = (_6693 + (_6436 * _20018)) - SceneWater_1.gWaterProbe.xyz;
                            float _7807 = length(_7806);
                            if (_7807 > 0.5)
                            {
                                vec3 _7811 = _7806 / vec3(_7807);
                                _19995 = _7811;
                                _19982 = _7811;
                                _19983 = _19996;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _7839;
                            do
                            {
                                vec3 _7840 = _6693;
                                int _7849 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_7849 == 1)
                                {
                                    vec3 _7859 = _7840;
                                    vec2 _7865 = abs(_7859.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _7870 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_7865.x, _7865.y));
                                    if (_7870 <= 0.0)
                                    {
                                        _7839 = _6436;
                                        break;
                                    }
                                    vec3 _7875 = _7840;
                                    _7875.z = clamp(_7875.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _7840 = _7875;
                                    float _7841;
                                    if (abs(_6436.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7841 = _6436.x;
                                    }
                                    else
                                    {
                                        _7841 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7842;
                                    if (abs(_6436.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7842 = _6436.y;
                                    }
                                    else
                                    {
                                        _7842 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7843;
                                    if (abs(_6436.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7843 = _6436.z;
                                    }
                                    else
                                    {
                                        _7843 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7900 = _7841;
                                    vec3 _7903 = vec3(_7900, _7842, _7843);
                                    vec3 _7910 = max((SceneWater_1.gWaterBoxMax.xyz - _7840) / _7903, (SceneWater_1.gWaterBoxMin.xyz - _7840) / _7903);
                                    float _7915 = min(_7910.x, min(_7910.y, _7910.z));
                                    if (_7915 <= 0.0)
                                    {
                                        _7839 = _6436;
                                        break;
                                    }
                                    vec3 _7923 = normalize((_7840 + (_6436 * _7915)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_6436.z > 0.0)
                                    {
                                        _7841 = _7870 * clamp((_7923.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _7841 = _7870;
                                    }
                                    _7839 = normalize(mix(_6436, _7923, vec3(_7841)));
                                    break;
                                }
                                if (_7849 == 2)
                                {
                                    vec3 _7947;
                                    do
                                    {
                                        vec3 _7951 = _7840 - SceneWater_1.gWaterProbe.xyz;
                                        float _7952 = dot(_7951, _6436);
                                        float _7955 = dot(_7951, _7951) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_7955 >= 0.0)
                                        {
                                            _7947 = _6436;
                                            break;
                                        }
                                        _7947 = normalize(_7951 + (_6436 * ((-_7952) + sqrt(max((_7952 * _7952) - _7955, 0.0)))));
                                        break;
                                    } while(false);
                                    _7839 = _7947;
                                    break;
                                }
                                _7839 = _6436;
                                break;
                            } while(false);
                            _19995 = _7839;
                            _19982 = _7839;
                            _19983 = _19996;
                            break;
                        }
                        _7970 = false;
                        vec3 _7796;
                        bool _7971;
                        do
                        {
                            _7796 = _6436;
                            float _8121 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _7985 = _6693 - SceneWater_1.gWaterProbe.xyz;
                            float _7987 = max(length(_7985), 0.5);
                            float _7972;
                            if (length(_7985) > 0.5)
                            {
                                _7972 = length(_7985) - textureLod(tex10, vec3(_7985.xzy), 0.0).w;
                            }
                            else
                            {
                                _7972 = -1.0;
                            }
                            float _7973;
                            if (_20020 > 0.0)
                            {
                                vec3 _7999 = _7985 + (_6436 * _20020);
                                vec3 _8152 = vec3(_7999.xzy);
                                vec3 _8154;
                                do
                                {
                                    vec3 _8158 = abs(_8152);
                                    float _8159 = _8158.x;
                                    float _8160 = _8158.y;
                                    float _8163 = max(_8159, max(_8160, _8158.z));
                                    vec3 _8165 = _8152 / vec3(_8163);
                                    vec3 _8180 = (((min(floor(((_8165 * 0.5) + vec3(0.5)) * _8121), vec3(_8121 - 1.0)) + vec3(0.5)) / vec3(_8121)) * 2.0) - vec3(1.0);
                                    if (_8159 >= _8163)
                                    {
                                        _8154 = vec3(_8165.x, _8180.yz);
                                        break;
                                    }
                                    if (_8160 >= _8163)
                                    {
                                        _8154 = vec3(_8180.x, _8165.y, _8180.z);
                                        break;
                                    }
                                    _8154 = vec3(_8180.xy, _8165.z);
                                    break;
                                } while(false);
                                _7972 = _20020;
                                _7973 = length(_7999) - textureLod(tex10, _8154, 0.0).w;
                            }
                            else
                            {
                                float _7996 = _7972;
                                _7972 = 0.0;
                                _7973 = _7996;
                            }
                            int _7974 = 1;
                            bool _7975;
                            float _7980;
                            vec3 _8218;
                            vec3 _8282;
                            for (;;)
                            {
                                bool _8004_ladder_break = false;
                                do
                                {
                                    if (!(_7974 <= 12))
                                    {
                                        _8004_ladder_break = true;
                                        break;
                                    }
                                    float _8013 = float(_7974) * 0.07916666567325592041015625;
                                    float _8016 = (_7987 * _8013) / (1.0 - _8013);
                                    if (_8016 <= _7972)
                                    {
                                        break;
                                    }
                                    vec3 _8022 = _7985 + (_6436 * _8016);
                                    vec3 _8216 = vec3(_8022.xzy);
                                    do
                                    {
                                        vec3 _8222 = abs(_8216);
                                        float _8223 = _8222.x;
                                        float _8224 = _8222.y;
                                        float _8227 = max(_8223, max(_8224, _8222.z));
                                        vec3 _8229 = _8216 / vec3(_8227);
                                        vec3 _8244 = (((min(floor(((_8229 * 0.5) + vec3(0.5)) * _8121), vec3(_8121 - 1.0)) + vec3(0.5)) / vec3(_8121)) * 2.0) - vec3(1.0);
                                        if (_8223 >= _8227)
                                        {
                                            _8218 = vec3(_8229.x, _8244.yz);
                                            break;
                                        }
                                        if (_8224 >= _8227)
                                        {
                                            _8218 = vec3(_8244.x, _8229.y, _8244.z);
                                            break;
                                        }
                                        _8218 = vec3(_8244.xy, _8229.z);
                                        break;
                                    } while(false);
                                    float _8210 = length(_8022) - textureLod(tex10, _8218, 0.0).w;
                                    if (_8210 >= 0.0)
                                    {
                                        _7975 = _7973 < 0.0;
                                    }
                                    else
                                    {
                                        _7975 = false;
                                    }
                                    if (_7975)
                                    {
                                        float _7976 = _7972;
                                        float _7977 = _8016;
                                        float _7978 = _8210;
                                        int _7979 = 0;
                                        for (;;)
                                        {
                                            if (!(_7979 < 5))
                                            {
                                                break;
                                            }
                                            float _8042 = _7977;
                                            float _8044 = (_7976 + _8042) * 0.5;
                                            vec3 _8046 = _7985 + (_6436 * _8044);
                                            vec3 _8280 = vec3(_8046.xzy);
                                            do
                                            {
                                                vec3 _8286 = abs(_8280);
                                                float _8287 = _8286.x;
                                                float _8288 = _8286.y;
                                                float _8291 = max(_8287, max(_8288, _8286.z));
                                                vec3 _8293 = _8280 / vec3(_8291);
                                                vec3 _8308 = (((min(floor(((_8293 * 0.5) + vec3(0.5)) * _8121), vec3(_8121 - 1.0)) + vec3(0.5)) / vec3(_8121)) * 2.0) - vec3(1.0);
                                                if (_8287 >= _8291)
                                                {
                                                    _8282 = vec3(_8293.x, _8308.yz);
                                                    break;
                                                }
                                                if (_8288 >= _8291)
                                                {
                                                    _8282 = vec3(_8308.x, _8293.y, _8308.z);
                                                    break;
                                                }
                                                _8282 = vec3(_8308.xy, _8293.z);
                                                break;
                                            } while(false);
                                            float _8274 = length(_8046) - textureLod(tex10, _8282, 0.0).w;
                                            if (_8274 >= 0.0)
                                            {
                                                _7977 = _8044;
                                                _7978 = _8274;
                                            }
                                            else
                                            {
                                                _7976 = _8044;
                                            }
                                            _7979++;
                                            continue;
                                        }
                                        vec3 _8060 = _7985 + (_6436 * _7977);
                                        if (_7978 <= ((0.5 + ((length(_8060) * 12.0) / _8121)) + (_7977 - _7976)))
                                        {
                                            vec3 _8075 = _7985 + (_6436 * _7976);
                                            float _8337 = length(_8075) - textureLod(tex10, vec3(_8075.xzy), 0.0).w;
                                            float _8352 = length(_8060) - textureLod(tex10, vec3(_8060.xzy), 0.0).w;
                                            if (_8352 > _8337)
                                            {
                                                _7980 = max(_7976 + ((_7977 - _7976) * clamp((-_8337) / (_8352 - _8337), -1.0, 2.0)), 0.5 * _7977);
                                            }
                                            else
                                            {
                                                _7980 = _7977;
                                            }
                                            _7796 = _7985 + (_6436 * _7980);
                                            _7970 = true;
                                            _7971 = true;
                                            _8004_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _7972 = _8016;
                                    _7973 = _8210;
                                    break;
                                } while(false);
                                if (_8004_ladder_break)
                                {
                                    break;
                                }
                                _7974++;
                                continue;
                            }
                            if (_7970)
                            {
                                break;
                            }
                            _7970 = true;
                            _7971 = false;
                            break;
                        } while(false);
                        if (_7971)
                        {
                            vec3 _7826 = normalize(_7796);
                            _19995 = _7826;
                            _19982 = _7826;
                            _19983 = _19996;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _19996 = true;
                            vec3 _8360;
                            do
                            {
                                vec3 _8364 = _6693 - SceneWater_1.gWaterFarProbe.xyz;
                                float _8365 = dot(_8364, _6436);
                                float _8368 = dot(_8364, _8364) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_8368 >= 0.0)
                                {
                                    _8360 = _6436;
                                    break;
                                }
                                _8360 = normalize(_8364 + (_6436 * ((-_8365) + sqrt(max((_8365 * _8365) - _8368, 0.0)))));
                                break;
                            } while(false);
                            _19995 = _8360;
                        }
                        _19982 = _19995;
                        _19983 = _19996;
                        break;
                    } while(false);
                    vec3 _8388 = vec3(_19982.xzy);
                    float _8403 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _8405;
                    do
                    {
                        if (_19983)
                        {
                            _8405 = textureLod(tex14, _8388, _8403);
                            break;
                        }
                        _8405 = textureLod(tex10, _8388, _8403);
                        break;
                    } while(false);
                    vec3 _6437;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _8425 = vec2(max(_7001, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _19955 = _6436;
                        vec3 _19956 = _6469;
                        vec2 _19959 = _8425 * _8425;
                        vec3 _8432 = _6469 - (_6436 * dot(_6469, _6436));
                        float _8433 = length(_8432);
                        vec3 _8420;
                        if (_8433 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_6436.z) < 0.89999997615814208984375)
                            {
                                _8420 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _8420 = vec3(1.0, 0.0, 0.0);
                            }
                            _8420 = normalize(cross(cross(_6436, _8420), _6436));
                        }
                        else
                        {
                            _8420 = _8432 / vec3(_8433);
                        }
                        vec3 _8454 = cross(_6436, _8420);
                        int _6438 = 0;
                        _6437 = _8405.xyz;
                        vec3 _8464;
                        bool _8465;
                        vec3 _8466;
                        for (;;)
                        {
                            if (!(_6438 < 32))
                            {
                                break;
                            }
                            if (_6438 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _8471 = SceneWater_1.gWaterLights.data[_6438].xyz - _6693;
                                float _8472 = length(_8471);
                                if (_8472 < 0.00999999977648258209228515625)
                                {
                                    _8464 = vec3(0.0);
                                    break;
                                }
                                vec3 _8477 = _8471 / vec3(_8472);
                                float _8479 = dot(_8477, _19955);
                                float _8483 = clamp(dot(_8477, _19956) * 20.0, 0.0, 1.0);
                                if (_8479 < 0.001000000047497451305389404296875)
                                {
                                    _8465 = true;
                                }
                                else
                                {
                                    _8465 = _8483 <= 0.0;
                                }
                                if (_8465)
                                {
                                    _8464 = vec3(0.0);
                                    break;
                                }
                                float _8495 = atan(SceneWater_1.gWaterLights.data[_6438].w / max(_8472, 5.0));
                                float _8496 = _8495 * _8495;
                                vec2 _8499 = _19959 + vec2(_8496);
                                vec2 _8506 = vec2(dot(_8477, _8454), dot(_8477, _8420)) / vec2(_8479);
                                float _8507 = _8506.x;
                                float _8509 = _8499.x;
                                float _8512 = _8506.y;
                                float _8514 = _8499.y;
                                float _8516 = (1.0 + ((_8507 * _8507) / _8509)) + ((_8512 * _8512) / _8514);
                                vec3 _8527 = SceneWater_1.gWaterLightColors.data[_6438].xyz * ((_8496 * _8483) / (((((sqrt(_8509 * _8514) * _8516) * _8516) * _8479) * _8479) * _8479));
                                if (max(_8527.x, max(_8527.y, _8527.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _8464 = vec3(0.0);
                                    break;
                                }
                                vec3 _8536 = SceneWater_1.gWaterLights.data[_6438].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _8537 = length(_8536);
                                if (_8537 > 0.00999999977648258209228515625)
                                {
                                    _8466 = _8527 * clamp(((textureLod(tex10, vec3((_8536 / vec3(_8537)).xzy), 0.0).w - _8537) / max(SceneWater_1.gWaterLightColors.data[_6438].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _8466 = _8527;
                                }
                                _8464 = _8466;
                                break;
                            } while(false);
                            _6438++;
                            _6437 += _8464;
                            continue;
                        }
                    }
                    else
                    {
                        _6437 = _8405.xyz;
                    }
                    vec4 _8584;
                    do
                    {
                        if (_20019 <= 0.0)
                        {
                            _8584 = vec4(0.0);
                            break;
                        }
                        float _8601 = ((_7001 * SceneWater_1.gWaterSsr.fade.y) * _20018) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20017, 0.0500000007450580596923828125)));
                        vec3 _8585;
                        if (false)
                        {
                            float _8617 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _8626 = clamp(log2(max(max(_8601, _8601 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _8586 = 0;
                            _8585 = vec3(0.0);
                            vec3 _8883;
                            float _9038;
                            float _9055;
                            float _9072;
                            for (;;)
                            {
                                if (!(_8586 < 4))
                                {
                                    break;
                                }
                                vec2 _8647 = vec2(_20016.x, clamp(_20016.y + ((((float(_8586) + _7108) * 0.5) - 1.0) * _8601), SceneWater_1.gWaterSsr.viewport.y, _8617));
                                _8882 = false;
                                do
                                {
                                    float _8896 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20017, 0.0500000007450580596923828125)));
                                    vec2 _8899 = _8647 / SceneWater_1.gWaterSsr.target.xy;
                                    int _8884 = 0;
                                    float _8885 = _8626;
                                    float _8886 = 1.0;
                                    vec3 _8887 = vec3(0.0);
                                    vec2 _8901 = _8647 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_8884 < 8))
                                        {
                                            break;
                                        }
                                        if (_8885 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _8915 = _8885;
                                        vec4 _8916 = textureLod(tex11, _8899, _8915);
                                        float _9043 = (0.25 + (0.0500000007450580596923828125 * _20017)) + (exp2(_8915) * _8896);
                                        float _9045 = abs(_8916.w - _20017);
                                        if (_9045 < (2.0 * _9043))
                                        {
                                            _9038 = clamp(2.0 - (_9045 / _9043), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _9038 = 0.0;
                                        }
                                        float _8923 = _8886;
                                        float _8924 = _9038 * _8923;
                                        vec3 _8928 = _8887 + (_8916.xyz * _8924);
                                        float _8930 = _8923 - _8924;
                                        if (_8930 <= 0.001000000047497451305389404296875)
                                        {
                                            _8882 = true;
                                            _8883 = _8928;
                                            break;
                                        }
                                        _8884++;
                                        _8885 -= 1.0;
                                        _8886 = _8930;
                                        _8887 = _8928;
                                        continue;
                                    }
                                    if (_8882)
                                    {
                                        break;
                                    }
                                    vec4 _8945 = textureLod(tex11, _8899, 0.0);
                                    vec4 _8888 = _8945;
                                    float _9060 = (0.25 + (0.0500000007450580596923828125 * _20017)) + _8896;
                                    float _9062 = abs(_8945.w - _20017);
                                    if (_9062 < (2.0 * _9060))
                                    {
                                        _9055 = clamp(2.0 - (_9062 / _9060), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _9055 = 0.0;
                                    }
                                    if (_9055 < 1.0)
                                    {
                                        vec2 _8951 = floor(_8901);
                                        vec2 _8952 = _8901 - _8951;
                                        int _8889 = 0;
                                        vec3 _8891 = vec3(0.0);
                                        float _8890 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8889 < 4))
                                            {
                                                break;
                                            }
                                            int _8961 = _8889;
                                            vec2 _8967 = vec2(float(_8961 & 1), float(_8961 >> 1));
                                            vec2 _8970 = (_8951 + _8967) + vec2(0.5);
                                            vec4 _8978 = texelFetch(tex11, ivec2(int(_8970.x), int(_8970.y)), 0);
                                            vec2 _8982 = mix(vec2(1.0) - _8952, _8952, _8967);
                                            float _9077 = (0.25 + (0.0500000007450580596923828125 * _20017)) + _8896;
                                            float _9079 = abs(_8978.w - _20017);
                                            if (_9079 < (2.0 * _9077))
                                            {
                                                _9072 = clamp(2.0 - (_9079 / _9077), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _9072 = 0.0;
                                            }
                                            float _8988 = (_8982.x * _8982.y) * _9072;
                                            _8889++;
                                            _8891 += (_8978.xyz * _8988);
                                            _8890 += _8988;
                                            continue;
                                        }
                                        if (_8890 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _9008 = _8888;
                                            vec3 _9011 = mix(_8891 / vec3(_8890), _9008.xyz, vec3(_9055));
                                            vec4 _20361 = _9008;
                                            _20361.x = _9011.x;
                                            _20361.y = _9011.y;
                                            _20361.z = _9011.z;
                                            _8888 = _20361;
                                        }
                                    }
                                    _8882 = true;
                                    _8883 = _8887 + (_8888.xyz * _8886);
                                    break;
                                } while(false);
                                _8586++;
                                _8585 += _8883;
                                continue;
                            }
                            _8585 *= vec3(0.25);
                        }
                        else
                        {
                            _8675 = false;
                            vec3 _8676;
                            do
                            {
                                float _8689 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20017, 0.0500000007450580596923828125)));
                                vec2 _8692 = _20016 / SceneWater_1.gWaterSsr.target.xy;
                                int _8677 = 0;
                                float _8678 = clamp(log2(max(_8601, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _8679 = 1.0;
                                vec3 _8680 = vec3(0.0);
                                vec2 _8694 = _20016 - vec2(0.5);
                                float _8831;
                                for (;;)
                                {
                                    if (!(_8677 < 8))
                                    {
                                        break;
                                    }
                                    if (_8678 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _8708 = _8678;
                                    vec4 _8709 = textureLod(tex11, _8692, _8708);
                                    float _8836 = (0.25 + (0.0500000007450580596923828125 * _20017)) + (exp2(_8708) * _8689);
                                    float _8838 = abs(_8709.w - _20017);
                                    if (_8838 < (2.0 * _8836))
                                    {
                                        _8831 = clamp(2.0 - (_8838 / _8836), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _8831 = 0.0;
                                    }
                                    float _8716 = _8679;
                                    float _8717 = _8831 * _8716;
                                    vec3 _8721 = _8680 + (_8709.xyz * _8717);
                                    float _8723 = _8716 - _8717;
                                    if (_8723 <= 0.001000000047497451305389404296875)
                                    {
                                        _8675 = true;
                                        _8676 = _8721;
                                        break;
                                    }
                                    _8677++;
                                    _8678 -= 1.0;
                                    _8679 = _8723;
                                    _8680 = _8721;
                                    continue;
                                }
                                if (_8675)
                                {
                                    break;
                                }
                                vec4 _8738 = textureLod(tex11, _8692, 0.0);
                                vec4 _8681 = _8738;
                                float _8853 = (0.25 + (0.0500000007450580596923828125 * _20017)) + _8689;
                                float _8855 = abs(_8738.w - _20017);
                                float _8848;
                                if (_8855 < (2.0 * _8853))
                                {
                                    _8848 = clamp(2.0 - (_8855 / _8853), 0.0, 1.0);
                                }
                                else
                                {
                                    _8848 = 0.0;
                                }
                                if (_8848 < 1.0)
                                {
                                    vec2 _8744 = floor(_8694);
                                    vec2 _8745 = _8694 - _8744;
                                    int _8682 = 0;
                                    vec3 _8684 = vec3(0.0);
                                    float _8683 = 0.0;
                                    float _8865;
                                    for (;;)
                                    {
                                        if (!(_8682 < 4))
                                        {
                                            break;
                                        }
                                        int _8754 = _8682;
                                        vec2 _8760 = vec2(float(_8754 & 1), float(_8754 >> 1));
                                        vec2 _8763 = (_8744 + _8760) + vec2(0.5);
                                        vec4 _8771 = texelFetch(tex11, ivec2(int(_8763.x), int(_8763.y)), 0);
                                        vec2 _8775 = mix(vec2(1.0) - _8745, _8745, _8760);
                                        float _8870 = (0.25 + (0.0500000007450580596923828125 * _20017)) + _8689;
                                        float _8872 = abs(_8771.w - _20017);
                                        if (_8872 < (2.0 * _8870))
                                        {
                                            _8865 = clamp(2.0 - (_8872 / _8870), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _8865 = 0.0;
                                        }
                                        float _8781 = (_8775.x * _8775.y) * _8865;
                                        _8682++;
                                        _8684 += (_8771.xyz * _8781);
                                        _8683 += _8781;
                                        continue;
                                    }
                                    if (_8683 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _8801 = _8681;
                                        vec3 _8804 = mix(_8684 / vec3(_8683), _8801.xyz, vec3(_8848));
                                        vec4 _20355 = _8801;
                                        _20355.x = _8804.x;
                                        _20355.y = _8804.y;
                                        _20355.z = _8804.z;
                                        _8681 = _20355;
                                    }
                                }
                                _8675 = true;
                                _8676 = _8680 + (_8681.xyz * _8679);
                                break;
                            } while(false);
                            _8585 = _8676;
                        }
                        _8584 = vec4(_8585, _20019);
                        break;
                    } while(false);
                    vec3 _9108;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _9108 = _8584.xyz * _8584.w;
                            break;
                        }
                        _9108 = mix(_6437, _8584.xyz, vec3(_8584.w));
                        break;
                    } while(false);
                    float _6600 = 1.0 - clamp(dot(_6490, _6461), 0.0, 1.0);
                    float _6601 = _6600 * _6600;
                    float _6439;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _6439 = 1.0;
                    }
                    else
                    {
                        _6439 = _5436.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _6601) * _6601) * _6600), SceneWater_1.gWaterParams.y);
                    }
                    _5439 = max(_9108 - vec3(1.0), vec3(0.0)) * _6439;
                    vec3 _9164 = clamp(_9108, vec3(0.0), vec3(1.0));
                    vec3 _9132 = _9164 * 12.9200000762939453125;
                    vec3 _9136 = (pow(_9164, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _9126;
                    if (_9164.x <= 0.003130800090730190277099609375)
                    {
                        _9126 = _9132.x;
                    }
                    else
                    {
                        _9126 = _9136.x;
                    }
                    float _9127;
                    if (_9164.y <= 0.003130800090730190277099609375)
                    {
                        _9127 = _9132.y;
                    }
                    else
                    {
                        _9127 = _9136.y;
                    }
                    float _9128;
                    if (_9164.z <= 0.003130800090730190277099609375)
                    {
                        _9128 = _9132.z;
                    }
                    else
                    {
                        _9128 = _9136.z;
                    }
                    _5436 = vec4(vec3(_9126, _9127, _9128), _6439);
                }
            }
        }
        if (STAGES > 2)
        {
            if (S2_TEX != 0)
            {
                if (_6216 == 2)
                {
                    vec3 _9165;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _9165 = vNormal.xyz;
                    }
                    else
                    {
                        _9165 = _5452;
                    }
                    if (dot(_9165, vView.xyz) > 0.0)
                    {
                        _9165 = -_9165;
                    }
                    vec3 _9369 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9405 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9409 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9413 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9414 = cross(_9409, _9413);
                    vec3 _9423 = vec3(dot(_9369, _9414), dot(_9369, cross(_9413, _9405)), dot(_9369, cross(_9405, _9409))) / vec3(dot(_9405, _9414));
                    vec3 _9190 = -vView.xyz;
                    vec3 _9514 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9518 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9522 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9523 = cross(_9518, _9522);
                    vec3 _9192 = normalize(vec3(dot(_9190, _9523), dot(_9190, cross(_9522, _9514)), dot(_9190, cross(_9514, _9518))) / vec3(dot(_9514, _9523)));
                    vec3 _9623 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9627 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9631 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9632 = cross(_9627, _9631);
                    vec3 _9195 = normalize(vec3(dot(_9165, _9632), dot(_9165, cross(_9631, _9623)), dot(_9165, cross(_9623, _9627))) / vec3(dot(_9623, _9632)));
                    vec3 _9200 = normalize(vec3(_9195.xy * 0.00999999977648258209228515625, _9195.z));
                    vec3 _9166;
                    if (abs(_9200.z) < 0.89999997615814208984375)
                    {
                        _9166 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _9166 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _9209 = normalize(cross(_9166, _9200));
                    vec2 _9213 = _6202 * SceneWater_1.gWaterParams.x;
                    vec3 _9221 = normalize((_9200 + (_9209 * _9213.x)) + (cross(_9200, _9209) * _9213.y));
                    vec3 _9223 = reflect(-_9192, _9221);
                    float _9224 = dot(_9223, _9200);
                    vec3 _9167;
                    if (_9224 < 0.0)
                    {
                        _9167 = normalize(_9223 - (_9200 * (2.0 * _9224)));
                    }
                    else
                    {
                        _9167 = _9223;
                    }
                    float _9731 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _9752 = vec4(_9423, 1.0);
                    vec3 _9760 = vec3(dot(_9752, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_9752, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_9752, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _9799 = _9760 + (vec3(dot(_9200, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_9200, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_9200, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_9760.z))));
                    vec3 _9248 = normalize(vec3(dot(_9167, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_9167, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_9167, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _9837 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _19758;
                    float _19759;
                    float _19760;
                    float _19761;
                    float _19762;
                    do
                    {
                        vec2 _19794 = vec2(0.0);
                        float _19795 = 0.0;
                        float _19796 = 0.0;
                        float _19797 = 0.0;
                        float _19798 = 0.0;
                        bool _9859;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _9859 = true;
                        }
                        else
                        {
                            _9859 = _9731 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_9859)
                        {
                            _9859 = true;
                        }
                        else
                        {
                            _9859 = _9799.z <= 0.0500000007450580596923828125;
                        }
                        if (_9859)
                        {
                            _19758 = _19794;
                            _19759 = _19795;
                            _19760 = _19796;
                            _19761 = _19797;
                            _19762 = _19798;
                            break;
                        }
                        float _9914 = _9248.z;
                        float _9860;
                        if (_9914 < 0.0)
                        {
                            _9860 = min(SceneWater_1.gWaterSsr.params.z, (_9799.z - 0.0500000007450580596923828125) / (-_9914));
                        }
                        else
                        {
                            _9860 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_9860 <= 0.0)
                        {
                            _19758 = _19794;
                            _19759 = _19795;
                            _19760 = _19796;
                            _19761 = _19797;
                            _19762 = _19798;
                            break;
                        }
                        vec3 _9931 = _9799 + (_9248 * _9860);
                        float _10220 = _9799.z;
                        vec3 _10241 = vec3((((vec2(((_9799.x * SceneWater_1.gWaterSsr.projection.x) / _10220) + SceneWater_1.gWaterSsr.projection.z, -(((_9799.y * SceneWater_1.gWaterSsr.projection.y) / _10220) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _10220);
                        float _10248 = _9931.z;
                        vec3 _10269 = vec3((((vec2(((_9931.x * SceneWater_1.gWaterSsr.projection.x) / _10248) + SceneWater_1.gWaterSsr.projection.z, -(((_9931.y * SceneWater_1.gWaterSsr.projection.y) / _10248) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _10248);
                        vec2 _9941 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _9943 = _10241.xy;
                        vec2 _9944 = _10269.xy - _9943;
                        float _9945 = length(_9944);
                        float _10273 = _9944.x;
                        float _10270;
                        if (_10273 > 0.0)
                        {
                            _10270 = min(1.0, (_9941.x - _10241.x) / _10273);
                        }
                        else
                        {
                            if (_10273 < 0.0)
                            {
                                _10270 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _10241.x) / _10273);
                            }
                            else
                            {
                                _10270 = 1.0;
                            }
                        }
                        float _10292 = _9944.y;
                        if (_10292 > 0.0)
                        {
                            _10270 = min(_10270, (_9941.y - _10241.y) / _10292);
                        }
                        else
                        {
                            if (_10292 < 0.0)
                            {
                                _10270 = min(_10270, (SceneWater_1.gWaterSsr.viewport.y - _10241.y) / _10292);
                            }
                        }
                        float _10313 = max(_10270, 0.0);
                        if ((_9945 * _10313) < 1.5)
                        {
                            _19758 = _19794;
                            _19759 = _19795;
                            _19760 = _19796;
                            _19761 = _19797;
                            _19762 = _19798;
                            break;
                        }
                        int _9954 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _9863 = -1.0;
                        _9859 = true;
                        bool _9861 = false;
                        float _9864 = _9799.z;
                        float _9865 = 0.0;
                        bool _9862 = true;
                        float _9866 = 0.0;
                        int _9867 = 0;
                        int _9868 = 0;
                        float _9956 = _10241.z;
                        float _9961 = float(_9954);
                        float _9965 = _10269.z - _9956;
                        float _9869;
                        float _9870;
                        bool _9871;
                        bool _9872;
                        bool _9873;
                        bool _9874;
                        bool _9875;
                        bool _9876;
                        bool _9877;
                        bool _9881;
                        float _9882;
                        float _9883;
                        for (;;)
                        {
                            if (!(_9867 < 128))
                            {
                                _9869 = -1.0;
                                break;
                            }
                            if (_9868 >= _9954)
                            {
                                _9869 = -1.0;
                                break;
                            }
                            float _9984 = (((float(_9868) + 1.0) - _9837) / _9961) * _10313;
                            float _9986 = 1.0 / mix(_9956, _10269.z, _9984);
                            float _9989 = (_9863 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_9859)
                            {
                                _9871 = !_9861;
                            }
                            else
                            {
                                _9871 = false;
                            }
                            if (_9871)
                            {
                                _9872 = _9863 > 0.0;
                            }
                            else
                            {
                                _9872 = false;
                            }
                            if (_9872)
                            {
                                _9873 = _9864 < _9989;
                            }
                            else
                            {
                                _9873 = false;
                            }
                            if (_9873)
                            {
                                _9874 = _9989 < _9986;
                            }
                            else
                            {
                                _9874 = false;
                            }
                            if (_9874)
                            {
                                float _10019 = ((1.0 / _9989) - _9956) / _9965;
                                if (_10019 > _9865)
                                {
                                    _9875 = _10019 < _9984;
                                }
                                else
                                {
                                    _9875 = false;
                                }
                                if (_9875)
                                {
                                    _9869 = _10019;
                                    _9870 = _9989;
                                }
                                else
                                {
                                    _9869 = _9984;
                                    _9870 = _9986;
                                }
                            }
                            else
                            {
                                _9875 = _9874;
                                _9869 = _9984;
                                _9870 = _9986;
                            }
                            if (!_9875)
                            {
                                _9868++;
                            }
                            if ((_9869 * _9945) >= 1.5)
                            {
                                float _10041 = _9869;
                                vec2 _10043 = mix(_9943, _10269.xy, vec2(_10041));
                                vec4 _10323 = texelFetch(tex11, ivec2(int(_10043.x), int(_10043.y)), 0);
                                float _10325 = _10323.w;
                                float _10046 = _9870 - _10325;
                                if (_10046 > 0.0)
                                {
                                    _9876 = _9859;
                                }
                                else
                                {
                                    _9876 = false;
                                }
                                if (_9876)
                                {
                                    _9877 = _10046 < (SceneWater_1.gWaterSsr.params.y + abs(_9870 - _9864));
                                }
                                else
                                {
                                    _9877 = false;
                                }
                                if (_9877)
                                {
                                    float _9878 = _9865;
                                    float _9879 = _9869;
                                    int _9880 = 0;
                                    for (;;)
                                    {
                                        if (!(_9880 < 5))
                                        {
                                            break;
                                        }
                                        float _10077 = (_9878 + _9879) * 0.5;
                                        vec2 _10081 = mix(_9943, _10269.xy, vec2(_10077));
                                        if ((1.0 / mix(_9956, _10269.z, _10077)) > texelFetch(tex11, ivec2(int(_10081.x), int(_10081.y)), 0).w)
                                        {
                                            _9882 = _9878;
                                            _9883 = _10077;
                                        }
                                        else
                                        {
                                            _9882 = _10077;
                                            _9883 = _9879;
                                        }
                                        _9878 = _9882;
                                        _9879 = _9883;
                                        _9880++;
                                        continue;
                                    }
                                    float _10099 = 1.0 / mix(_9956, _10269.z, _9878);
                                    float _10102 = 1.0 / mix(_9956, _10269.z, _9879);
                                    vec2 _10107 = mix(_9943, _10269.xy, vec2(_9879));
                                    if ((_10102 - texelFetch(tex11, ivec2(int(_10107.x), int(_10107.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_10102 - _10099)))
                                    {
                                        vec2 _10353 = mix(_9943, _10269.xy, vec2(_9878)) - vec2(0.5);
                                        vec2 _10354 = floor(_10353);
                                        vec2 _10355 = _10353 - _10354;
                                        vec2 _10357 = _10354 + vec2(0.5);
                                        vec2 _10359 = _10354 + vec2(1.5, 0.5);
                                        float _10361 = _10355.x;
                                        vec2 _10363 = _10354 + vec2(0.5, 1.5);
                                        vec2 _10365 = _10354 + vec2(1.5);
                                        float _10117 = _10099 - mix(mix(texelFetch(tex11, ivec2(int(_10357.x), int(_10357.y)), 0).w, texelFetch(tex11, ivec2(int(_10359.x), int(_10359.y)), 0).w, _10361), mix(texelFetch(tex11, ivec2(int(_10363.x), int(_10363.y)), 0).w, texelFetch(tex11, ivec2(int(_10365.x), int(_10365.y)), 0).w, _10361), _10355.y);
                                        vec2 _10421 = mix(_9943, _10269.xy, vec2(_9879)) - vec2(0.5);
                                        vec2 _10422 = floor(_10421);
                                        vec2 _10423 = _10421 - _10422;
                                        vec2 _10425 = _10422 + vec2(0.5);
                                        vec2 _10427 = _10422 + vec2(1.5, 0.5);
                                        float _10429 = _10423.x;
                                        vec2 _10431 = _10422 + vec2(0.5, 1.5);
                                        vec2 _10433 = _10422 + vec2(1.5);
                                        float _10122 = _10102 - mix(mix(texelFetch(tex11, ivec2(int(_10425.x), int(_10425.y)), 0).w, texelFetch(tex11, ivec2(int(_10427.x), int(_10427.y)), 0).w, _10429), mix(texelFetch(tex11, ivec2(int(_10431.x), int(_10431.y)), 0).w, texelFetch(tex11, ivec2(int(_10433.x), int(_10433.y)), 0).w, _10429), _10423.y);
                                        if (_10122 > _10117)
                                        {
                                            _9863 = max(_9878 + ((_9879 - _9878) * clamp((-_10117) / (_10122 - _10117), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _9863 = _9879;
                                        }
                                        _9869 = _9863;
                                        break;
                                    }
                                }
                                bool _10142 = _10046 <= 0.0;
                                if (_9862)
                                {
                                    _9881 = _10142;
                                }
                                else
                                {
                                    _9881 = false;
                                }
                                _9862 = _9881;
                                _9863 = _10325;
                                _9859 = _10142;
                            }
                            if (_9862)
                            {
                                _9866 = _9869;
                            }
                            _9861 = _9875;
                            _9864 = _9870;
                            _9865 = _9869;
                            _9867++;
                            continue;
                        }
                        if (_9869 < 0.0)
                        {
                            float _10492 = _9799.z;
                            float _10493 = _9931.z - _10492;
                            float _10486;
                            if (abs(_10493) > 9.9999997473787516355514526367188e-05)
                            {
                                _10486 = clamp(((1.0 / mix(_9956, _10269.z, _9866)) - _10492) / _10493, 0.0, 1.0);
                            }
                            else
                            {
                                _10486 = _9866;
                            }
                            float _10503 = _10486 * _9860;
                            _19798 = _10503;
                            _19758 = _19794;
                            _19759 = _19795;
                            _19760 = _19796;
                            _19761 = _19797;
                            _19762 = _10503;
                            break;
                        }
                        vec2 _19823 = mix(_9943, _10269.xy, vec2(_9869));
                        float _19824 = 1.0 / mix(_9956, _10269.z, _9869);
                        float _10510 = _9799.z;
                        float _10511 = _9931.z - _10510;
                        float _10504;
                        if (abs(_10511) > 9.9999997473787516355514526367188e-05)
                        {
                            _10504 = clamp(((1.0 / mix(_9956, _10269.z, _9869)) - _10510) / _10511, 0.0, 1.0);
                        }
                        else
                        {
                            _10504 = _9869;
                        }
                        float _10521 = _10504 * _9860;
                        float _19825 = _10521;
                        float _19827 = _10521;
                        vec2 _10188 = min(_19823 - SceneWater_1.gWaterSsr.viewport.xy, _9941 - _19823) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _9870 = clamp(min(_10188.x, _10188.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _9870 = 1.0;
                        }
                        _19758 = _19823;
                        _19759 = _19824;
                        _19760 = _19825;
                        _19761 = ((_9870 * clamp((_9914 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_19825 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _9731));
                        _19762 = _19827;
                        break;
                    } while(false);
                    vec3 _19724;
                    bool _19725;
                    do
                    {
                        vec3 _19737 = _9167;
                        bool _19738 = false;
                        if (_19760 > 0.0)
                        {
                            vec3 _10535 = (_9423 + (_9167 * _19760)) - SceneWater_1.gWaterProbe.xyz;
                            float _10536 = length(_10535);
                            if (_10536 > 0.5)
                            {
                                vec3 _10540 = _10535 / vec3(_10536);
                                _19737 = _10540;
                                _19724 = _10540;
                                _19725 = _19738;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _10568;
                            do
                            {
                                vec3 _10569 = _9423;
                                int _10578 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_10578 == 1)
                                {
                                    vec3 _10588 = _10569;
                                    vec2 _10594 = abs(_10588.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _10599 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_10594.x, _10594.y));
                                    if (_10599 <= 0.0)
                                    {
                                        _10568 = _9167;
                                        break;
                                    }
                                    vec3 _10604 = _10569;
                                    _10604.z = clamp(_10604.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _10569 = _10604;
                                    float _10570;
                                    if (abs(_9167.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10570 = _9167.x;
                                    }
                                    else
                                    {
                                        _10570 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10571;
                                    if (abs(_9167.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10571 = _9167.y;
                                    }
                                    else
                                    {
                                        _10571 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10572;
                                    if (abs(_9167.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10572 = _9167.z;
                                    }
                                    else
                                    {
                                        _10572 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10629 = _10570;
                                    vec3 _10632 = vec3(_10629, _10571, _10572);
                                    vec3 _10639 = max((SceneWater_1.gWaterBoxMax.xyz - _10569) / _10632, (SceneWater_1.gWaterBoxMin.xyz - _10569) / _10632);
                                    float _10644 = min(_10639.x, min(_10639.y, _10639.z));
                                    if (_10644 <= 0.0)
                                    {
                                        _10568 = _9167;
                                        break;
                                    }
                                    vec3 _10652 = normalize((_10569 + (_9167 * _10644)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_9167.z > 0.0)
                                    {
                                        _10570 = _10599 * clamp((_10652.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _10570 = _10599;
                                    }
                                    _10568 = normalize(mix(_9167, _10652, vec3(_10570)));
                                    break;
                                }
                                if (_10578 == 2)
                                {
                                    vec3 _10676;
                                    do
                                    {
                                        vec3 _10680 = _10569 - SceneWater_1.gWaterProbe.xyz;
                                        float _10681 = dot(_10680, _9167);
                                        float _10684 = dot(_10680, _10680) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_10684 >= 0.0)
                                        {
                                            _10676 = _9167;
                                            break;
                                        }
                                        _10676 = normalize(_10680 + (_9167 * ((-_10681) + sqrt(max((_10681 * _10681) - _10684, 0.0)))));
                                        break;
                                    } while(false);
                                    _10568 = _10676;
                                    break;
                                }
                                _10568 = _9167;
                                break;
                            } while(false);
                            _19737 = _10568;
                            _19724 = _10568;
                            _19725 = _19738;
                            break;
                        }
                        _10699 = false;
                        vec3 _10525;
                        bool _10700;
                        do
                        {
                            _10525 = _9167;
                            float _10850 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _10714 = _9423 - SceneWater_1.gWaterProbe.xyz;
                            float _10716 = max(length(_10714), 0.5);
                            float _10701;
                            if (length(_10714) > 0.5)
                            {
                                _10701 = length(_10714) - textureLod(tex10, vec3(_10714.xzy), 0.0).w;
                            }
                            else
                            {
                                _10701 = -1.0;
                            }
                            float _10702;
                            if (_19762 > 0.0)
                            {
                                vec3 _10728 = _10714 + (_9167 * _19762);
                                vec3 _10881 = vec3(_10728.xzy);
                                vec3 _10883;
                                do
                                {
                                    vec3 _10887 = abs(_10881);
                                    float _10888 = _10887.x;
                                    float _10889 = _10887.y;
                                    float _10892 = max(_10888, max(_10889, _10887.z));
                                    vec3 _10894 = _10881 / vec3(_10892);
                                    vec3 _10909 = (((min(floor(((_10894 * 0.5) + vec3(0.5)) * _10850), vec3(_10850 - 1.0)) + vec3(0.5)) / vec3(_10850)) * 2.0) - vec3(1.0);
                                    if (_10888 >= _10892)
                                    {
                                        _10883 = vec3(_10894.x, _10909.yz);
                                        break;
                                    }
                                    if (_10889 >= _10892)
                                    {
                                        _10883 = vec3(_10909.x, _10894.y, _10909.z);
                                        break;
                                    }
                                    _10883 = vec3(_10909.xy, _10894.z);
                                    break;
                                } while(false);
                                _10701 = _19762;
                                _10702 = length(_10728) - textureLod(tex10, _10883, 0.0).w;
                            }
                            else
                            {
                                float _10725 = _10701;
                                _10701 = 0.0;
                                _10702 = _10725;
                            }
                            int _10703 = 1;
                            bool _10704;
                            float _10709;
                            vec3 _10947;
                            vec3 _11011;
                            for (;;)
                            {
                                bool _10733_ladder_break = false;
                                do
                                {
                                    if (!(_10703 <= 12))
                                    {
                                        _10733_ladder_break = true;
                                        break;
                                    }
                                    float _10742 = float(_10703) * 0.07916666567325592041015625;
                                    float _10745 = (_10716 * _10742) / (1.0 - _10742);
                                    if (_10745 <= _10701)
                                    {
                                        break;
                                    }
                                    vec3 _10751 = _10714 + (_9167 * _10745);
                                    vec3 _10945 = vec3(_10751.xzy);
                                    do
                                    {
                                        vec3 _10951 = abs(_10945);
                                        float _10952 = _10951.x;
                                        float _10953 = _10951.y;
                                        float _10956 = max(_10952, max(_10953, _10951.z));
                                        vec3 _10958 = _10945 / vec3(_10956);
                                        vec3 _10973 = (((min(floor(((_10958 * 0.5) + vec3(0.5)) * _10850), vec3(_10850 - 1.0)) + vec3(0.5)) / vec3(_10850)) * 2.0) - vec3(1.0);
                                        if (_10952 >= _10956)
                                        {
                                            _10947 = vec3(_10958.x, _10973.yz);
                                            break;
                                        }
                                        if (_10953 >= _10956)
                                        {
                                            _10947 = vec3(_10973.x, _10958.y, _10973.z);
                                            break;
                                        }
                                        _10947 = vec3(_10973.xy, _10958.z);
                                        break;
                                    } while(false);
                                    float _10939 = length(_10751) - textureLod(tex10, _10947, 0.0).w;
                                    if (_10939 >= 0.0)
                                    {
                                        _10704 = _10702 < 0.0;
                                    }
                                    else
                                    {
                                        _10704 = false;
                                    }
                                    if (_10704)
                                    {
                                        float _10705 = _10701;
                                        float _10706 = _10745;
                                        float _10707 = _10939;
                                        int _10708 = 0;
                                        for (;;)
                                        {
                                            if (!(_10708 < 5))
                                            {
                                                break;
                                            }
                                            float _10771 = _10706;
                                            float _10773 = (_10705 + _10771) * 0.5;
                                            vec3 _10775 = _10714 + (_9167 * _10773);
                                            vec3 _11009 = vec3(_10775.xzy);
                                            do
                                            {
                                                vec3 _11015 = abs(_11009);
                                                float _11016 = _11015.x;
                                                float _11017 = _11015.y;
                                                float _11020 = max(_11016, max(_11017, _11015.z));
                                                vec3 _11022 = _11009 / vec3(_11020);
                                                vec3 _11037 = (((min(floor(((_11022 * 0.5) + vec3(0.5)) * _10850), vec3(_10850 - 1.0)) + vec3(0.5)) / vec3(_10850)) * 2.0) - vec3(1.0);
                                                if (_11016 >= _11020)
                                                {
                                                    _11011 = vec3(_11022.x, _11037.yz);
                                                    break;
                                                }
                                                if (_11017 >= _11020)
                                                {
                                                    _11011 = vec3(_11037.x, _11022.y, _11037.z);
                                                    break;
                                                }
                                                _11011 = vec3(_11037.xy, _11022.z);
                                                break;
                                            } while(false);
                                            float _11003 = length(_10775) - textureLod(tex10, _11011, 0.0).w;
                                            if (_11003 >= 0.0)
                                            {
                                                _10706 = _10773;
                                                _10707 = _11003;
                                            }
                                            else
                                            {
                                                _10705 = _10773;
                                            }
                                            _10708++;
                                            continue;
                                        }
                                        vec3 _10789 = _10714 + (_9167 * _10706);
                                        if (_10707 <= ((0.5 + ((length(_10789) * 12.0) / _10850)) + (_10706 - _10705)))
                                        {
                                            vec3 _10804 = _10714 + (_9167 * _10705);
                                            float _11066 = length(_10804) - textureLod(tex10, vec3(_10804.xzy), 0.0).w;
                                            float _11081 = length(_10789) - textureLod(tex10, vec3(_10789.xzy), 0.0).w;
                                            if (_11081 > _11066)
                                            {
                                                _10709 = max(_10705 + ((_10706 - _10705) * clamp((-_11066) / (_11081 - _11066), -1.0, 2.0)), 0.5 * _10706);
                                            }
                                            else
                                            {
                                                _10709 = _10706;
                                            }
                                            _10525 = _10714 + (_9167 * _10709);
                                            _10699 = true;
                                            _10700 = true;
                                            _10733_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _10701 = _10745;
                                    _10702 = _10939;
                                    break;
                                } while(false);
                                if (_10733_ladder_break)
                                {
                                    break;
                                }
                                _10703++;
                                continue;
                            }
                            if (_10699)
                            {
                                break;
                            }
                            _10699 = true;
                            _10700 = false;
                            break;
                        } while(false);
                        if (_10700)
                        {
                            vec3 _10555 = normalize(_10525);
                            _19737 = _10555;
                            _19724 = _10555;
                            _19725 = _19738;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _19738 = true;
                            vec3 _11089;
                            do
                            {
                                vec3 _11093 = _9423 - SceneWater_1.gWaterFarProbe.xyz;
                                float _11094 = dot(_11093, _9167);
                                float _11097 = dot(_11093, _11093) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_11097 >= 0.0)
                                {
                                    _11089 = _9167;
                                    break;
                                }
                                _11089 = normalize(_11093 + (_9167 * ((-_11094) + sqrt(max((_11094 * _11094) - _11097, 0.0)))));
                                break;
                            } while(false);
                            _19737 = _11089;
                        }
                        _19724 = _19737;
                        _19725 = _19738;
                        break;
                    } while(false);
                    vec3 _11117 = vec3(_19724.xzy);
                    float _11132 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _11134;
                    do
                    {
                        if (_19725)
                        {
                            _11134 = textureLod(tex14, _11117, _11132);
                            break;
                        }
                        _11134 = textureLod(tex10, _11117, _11132);
                        break;
                    } while(false);
                    vec3 _9168;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _11154 = vec2(max(_9731, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _19697 = _9167;
                        vec3 _19698 = _9200;
                        vec2 _19701 = _11154 * _11154;
                        vec3 _11161 = _9200 - (_9167 * dot(_9200, _9167));
                        float _11162 = length(_11161);
                        vec3 _11149;
                        if (_11162 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_9167.z) < 0.89999997615814208984375)
                            {
                                _11149 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _11149 = vec3(1.0, 0.0, 0.0);
                            }
                            _11149 = normalize(cross(cross(_9167, _11149), _9167));
                        }
                        else
                        {
                            _11149 = _11161 / vec3(_11162);
                        }
                        vec3 _11183 = cross(_9167, _11149);
                        int _9169 = 0;
                        _9168 = _11134.xyz;
                        vec3 _11193;
                        bool _11194;
                        vec3 _11195;
                        for (;;)
                        {
                            if (!(_9169 < 32))
                            {
                                break;
                            }
                            if (_9169 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _11200 = SceneWater_1.gWaterLights.data[_9169].xyz - _9423;
                                float _11201 = length(_11200);
                                if (_11201 < 0.00999999977648258209228515625)
                                {
                                    _11193 = vec3(0.0);
                                    break;
                                }
                                vec3 _11206 = _11200 / vec3(_11201);
                                float _11208 = dot(_11206, _19697);
                                float _11212 = clamp(dot(_11206, _19698) * 20.0, 0.0, 1.0);
                                if (_11208 < 0.001000000047497451305389404296875)
                                {
                                    _11194 = true;
                                }
                                else
                                {
                                    _11194 = _11212 <= 0.0;
                                }
                                if (_11194)
                                {
                                    _11193 = vec3(0.0);
                                    break;
                                }
                                float _11224 = atan(SceneWater_1.gWaterLights.data[_9169].w / max(_11201, 5.0));
                                float _11225 = _11224 * _11224;
                                vec2 _11228 = _19701 + vec2(_11225);
                                vec2 _11235 = vec2(dot(_11206, _11183), dot(_11206, _11149)) / vec2(_11208);
                                float _11236 = _11235.x;
                                float _11238 = _11228.x;
                                float _11241 = _11235.y;
                                float _11243 = _11228.y;
                                float _11245 = (1.0 + ((_11236 * _11236) / _11238)) + ((_11241 * _11241) / _11243);
                                vec3 _11256 = SceneWater_1.gWaterLightColors.data[_9169].xyz * ((_11225 * _11212) / (((((sqrt(_11238 * _11243) * _11245) * _11245) * _11208) * _11208) * _11208));
                                if (max(_11256.x, max(_11256.y, _11256.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _11193 = vec3(0.0);
                                    break;
                                }
                                vec3 _11265 = SceneWater_1.gWaterLights.data[_9169].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _11266 = length(_11265);
                                if (_11266 > 0.00999999977648258209228515625)
                                {
                                    _11195 = _11256 * clamp(((textureLod(tex10, vec3((_11265 / vec3(_11266)).xzy), 0.0).w - _11266) / max(SceneWater_1.gWaterLightColors.data[_9169].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _11195 = _11256;
                                }
                                _11193 = _11195;
                                break;
                            } while(false);
                            _9169++;
                            _9168 += _11193;
                            continue;
                        }
                    }
                    else
                    {
                        _9168 = _11134.xyz;
                    }
                    vec4 _11313;
                    do
                    {
                        if (_19761 <= 0.0)
                        {
                            _11313 = vec4(0.0);
                            break;
                        }
                        float _11330 = ((_9731 * SceneWater_1.gWaterSsr.fade.y) * _19760) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19759, 0.0500000007450580596923828125)));
                        vec3 _11314;
                        if (false)
                        {
                            float _11346 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _11355 = clamp(log2(max(max(_11330, _11330 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _11315 = 0;
                            _11314 = vec3(0.0);
                            vec3 _11612;
                            float _11767;
                            float _11784;
                            float _11801;
                            for (;;)
                            {
                                if (!(_11315 < 4))
                                {
                                    break;
                                }
                                vec2 _11376 = vec2(_19758.x, clamp(_19758.y + ((((float(_11315) + _9837) * 0.5) - 1.0) * _11330), SceneWater_1.gWaterSsr.viewport.y, _11346));
                                _11611 = false;
                                do
                                {
                                    float _11625 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19759, 0.0500000007450580596923828125)));
                                    vec2 _11628 = _11376 / SceneWater_1.gWaterSsr.target.xy;
                                    int _11613 = 0;
                                    float _11614 = _11355;
                                    float _11615 = 1.0;
                                    vec3 _11616 = vec3(0.0);
                                    vec2 _11630 = _11376 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_11613 < 8))
                                        {
                                            break;
                                        }
                                        if (_11614 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _11644 = _11614;
                                        vec4 _11645 = textureLod(tex11, _11628, _11644);
                                        float _11772 = (0.25 + (0.0500000007450580596923828125 * _19759)) + (exp2(_11644) * _11625);
                                        float _11774 = abs(_11645.w - _19759);
                                        if (_11774 < (2.0 * _11772))
                                        {
                                            _11767 = clamp(2.0 - (_11774 / _11772), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _11767 = 0.0;
                                        }
                                        float _11652 = _11615;
                                        float _11653 = _11767 * _11652;
                                        vec3 _11657 = _11616 + (_11645.xyz * _11653);
                                        float _11659 = _11652 - _11653;
                                        if (_11659 <= 0.001000000047497451305389404296875)
                                        {
                                            _11611 = true;
                                            _11612 = _11657;
                                            break;
                                        }
                                        _11613++;
                                        _11614 -= 1.0;
                                        _11615 = _11659;
                                        _11616 = _11657;
                                        continue;
                                    }
                                    if (_11611)
                                    {
                                        break;
                                    }
                                    vec4 _11674 = textureLod(tex11, _11628, 0.0);
                                    vec4 _11617 = _11674;
                                    float _11789 = (0.25 + (0.0500000007450580596923828125 * _19759)) + _11625;
                                    float _11791 = abs(_11674.w - _19759);
                                    if (_11791 < (2.0 * _11789))
                                    {
                                        _11784 = clamp(2.0 - (_11791 / _11789), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11784 = 0.0;
                                    }
                                    if (_11784 < 1.0)
                                    {
                                        vec2 _11680 = floor(_11630);
                                        vec2 _11681 = _11630 - _11680;
                                        int _11618 = 0;
                                        vec3 _11620 = vec3(0.0);
                                        float _11619 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_11618 < 4))
                                            {
                                                break;
                                            }
                                            int _11690 = _11618;
                                            vec2 _11696 = vec2(float(_11690 & 1), float(_11690 >> 1));
                                            vec2 _11699 = (_11680 + _11696) + vec2(0.5);
                                            vec4 _11707 = texelFetch(tex11, ivec2(int(_11699.x), int(_11699.y)), 0);
                                            vec2 _11711 = mix(vec2(1.0) - _11681, _11681, _11696);
                                            float _11806 = (0.25 + (0.0500000007450580596923828125 * _19759)) + _11625;
                                            float _11808 = abs(_11707.w - _19759);
                                            if (_11808 < (2.0 * _11806))
                                            {
                                                _11801 = clamp(2.0 - (_11808 / _11806), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _11801 = 0.0;
                                            }
                                            float _11717 = (_11711.x * _11711.y) * _11801;
                                            _11618++;
                                            _11620 += (_11707.xyz * _11717);
                                            _11619 += _11717;
                                            continue;
                                        }
                                        if (_11619 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _11737 = _11617;
                                            vec3 _11740 = mix(_11620 / vec3(_11619), _11737.xyz, vec3(_11784));
                                            vec4 _20375 = _11737;
                                            _20375.x = _11740.x;
                                            _20375.y = _11740.y;
                                            _20375.z = _11740.z;
                                            _11617 = _20375;
                                        }
                                    }
                                    _11611 = true;
                                    _11612 = _11616 + (_11617.xyz * _11615);
                                    break;
                                } while(false);
                                _11315++;
                                _11314 += _11612;
                                continue;
                            }
                            _11314 *= vec3(0.25);
                        }
                        else
                        {
                            _11404 = false;
                            vec3 _11405;
                            do
                            {
                                float _11418 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19759, 0.0500000007450580596923828125)));
                                vec2 _11421 = _19758 / SceneWater_1.gWaterSsr.target.xy;
                                int _11406 = 0;
                                float _11407 = clamp(log2(max(_11330, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _11408 = 1.0;
                                vec3 _11409 = vec3(0.0);
                                vec2 _11423 = _19758 - vec2(0.5);
                                float _11560;
                                for (;;)
                                {
                                    if (!(_11406 < 8))
                                    {
                                        break;
                                    }
                                    if (_11407 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _11437 = _11407;
                                    vec4 _11438 = textureLod(tex11, _11421, _11437);
                                    float _11565 = (0.25 + (0.0500000007450580596923828125 * _19759)) + (exp2(_11437) * _11418);
                                    float _11567 = abs(_11438.w - _19759);
                                    if (_11567 < (2.0 * _11565))
                                    {
                                        _11560 = clamp(2.0 - (_11567 / _11565), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11560 = 0.0;
                                    }
                                    float _11445 = _11408;
                                    float _11446 = _11560 * _11445;
                                    vec3 _11450 = _11409 + (_11438.xyz * _11446);
                                    float _11452 = _11445 - _11446;
                                    if (_11452 <= 0.001000000047497451305389404296875)
                                    {
                                        _11404 = true;
                                        _11405 = _11450;
                                        break;
                                    }
                                    _11406++;
                                    _11407 -= 1.0;
                                    _11408 = _11452;
                                    _11409 = _11450;
                                    continue;
                                }
                                if (_11404)
                                {
                                    break;
                                }
                                vec4 _11467 = textureLod(tex11, _11421, 0.0);
                                vec4 _11410 = _11467;
                                float _11582 = (0.25 + (0.0500000007450580596923828125 * _19759)) + _11418;
                                float _11584 = abs(_11467.w - _19759);
                                float _11577;
                                if (_11584 < (2.0 * _11582))
                                {
                                    _11577 = clamp(2.0 - (_11584 / _11582), 0.0, 1.0);
                                }
                                else
                                {
                                    _11577 = 0.0;
                                }
                                if (_11577 < 1.0)
                                {
                                    vec2 _11473 = floor(_11423);
                                    vec2 _11474 = _11423 - _11473;
                                    int _11411 = 0;
                                    vec3 _11413 = vec3(0.0);
                                    float _11412 = 0.0;
                                    float _11594;
                                    for (;;)
                                    {
                                        if (!(_11411 < 4))
                                        {
                                            break;
                                        }
                                        int _11483 = _11411;
                                        vec2 _11489 = vec2(float(_11483 & 1), float(_11483 >> 1));
                                        vec2 _11492 = (_11473 + _11489) + vec2(0.5);
                                        vec4 _11500 = texelFetch(tex11, ivec2(int(_11492.x), int(_11492.y)), 0);
                                        vec2 _11504 = mix(vec2(1.0) - _11474, _11474, _11489);
                                        float _11599 = (0.25 + (0.0500000007450580596923828125 * _19759)) + _11418;
                                        float _11601 = abs(_11500.w - _19759);
                                        if (_11601 < (2.0 * _11599))
                                        {
                                            _11594 = clamp(2.0 - (_11601 / _11599), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _11594 = 0.0;
                                        }
                                        float _11510 = (_11504.x * _11504.y) * _11594;
                                        _11411++;
                                        _11413 += (_11500.xyz * _11510);
                                        _11412 += _11510;
                                        continue;
                                    }
                                    if (_11412 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _11530 = _11410;
                                        vec3 _11533 = mix(_11413 / vec3(_11412), _11530.xyz, vec3(_11577));
                                        vec4 _20369 = _11530;
                                        _20369.x = _11533.x;
                                        _20369.y = _11533.y;
                                        _20369.z = _11533.z;
                                        _11410 = _20369;
                                    }
                                }
                                _11404 = true;
                                _11405 = _11409 + (_11410.xyz * _11408);
                                break;
                            } while(false);
                            _11314 = _11405;
                        }
                        _11313 = vec4(_11314, _19761);
                        break;
                    } while(false);
                    vec3 _11837;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _11837 = _11313.xyz * _11313.w;
                            break;
                        }
                        _11837 = mix(_9168, _11313.xyz, vec3(_11313.w));
                        break;
                    } while(false);
                    float _9331 = 1.0 - clamp(dot(_9221, _9192), 0.0, 1.0);
                    float _9332 = _9331 * _9331;
                    float _9170;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _9170 = 1.0;
                    }
                    else
                    {
                        _9170 = _5437.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _9332) * _9332) * _9331), SceneWater_1.gWaterParams.y);
                    }
                    _5439 = max(_11837 - vec3(1.0), vec3(0.0)) * _9170;
                    vec3 _11893 = clamp(_11837, vec3(0.0), vec3(1.0));
                    vec3 _11861 = _11893 * 12.9200000762939453125;
                    vec3 _11865 = (pow(_11893, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _11855;
                    if (_11893.x <= 0.003130800090730190277099609375)
                    {
                        _11855 = _11861.x;
                    }
                    else
                    {
                        _11855 = _11865.x;
                    }
                    float _11856;
                    if (_11893.y <= 0.003130800090730190277099609375)
                    {
                        _11856 = _11861.y;
                    }
                    else
                    {
                        _11856 = _11865.y;
                    }
                    float _11857;
                    if (_11893.z <= 0.003130800090730190277099609375)
                    {
                        _11857 = _11861.z;
                    }
                    else
                    {
                        _11857 = _11865.z;
                    }
                    _5437 = vec4(vec3(_11855, _11856, _11857), _9170);
                }
            }
        }
        if (STAGES > 3)
        {
            if (S3_TEX != 0)
            {
                if (_6216 == 3)
                {
                    vec3 _11894;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _11894 = vNormal.xyz;
                    }
                    else
                    {
                        _11894 = _5452;
                    }
                    if (dot(_11894, vView.xyz) > 0.0)
                    {
                        _11894 = -_11894;
                    }
                    vec3 _12098 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12134 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12138 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12142 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12143 = cross(_12138, _12142);
                    vec3 _12152 = vec3(dot(_12098, _12143), dot(_12098, cross(_12142, _12134)), dot(_12098, cross(_12134, _12138))) / vec3(dot(_12134, _12143));
                    vec3 _11919 = -vView.xyz;
                    vec3 _12243 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12247 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12251 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12252 = cross(_12247, _12251);
                    vec3 _11921 = normalize(vec3(dot(_11919, _12252), dot(_11919, cross(_12251, _12243)), dot(_11919, cross(_12243, _12247))) / vec3(dot(_12243, _12252)));
                    vec3 _12352 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12356 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12360 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12361 = cross(_12356, _12360);
                    vec3 _11924 = normalize(vec3(dot(_11894, _12361), dot(_11894, cross(_12360, _12352)), dot(_11894, cross(_12352, _12356))) / vec3(dot(_12352, _12361)));
                    vec3 _11929 = normalize(vec3(_11924.xy * 0.00999999977648258209228515625, _11924.z));
                    vec3 _11895;
                    if (abs(_11929.z) < 0.89999997615814208984375)
                    {
                        _11895 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _11895 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _11938 = normalize(cross(_11895, _11929));
                    vec2 _11942 = _6203 * SceneWater_1.gWaterParams.x;
                    vec3 _11950 = normalize((_11929 + (_11938 * _11942.x)) + (cross(_11929, _11938) * _11942.y));
                    vec3 _11952 = reflect(-_11921, _11950);
                    float _11953 = dot(_11952, _11929);
                    vec3 _11896;
                    if (_11953 < 0.0)
                    {
                        _11896 = normalize(_11952 - (_11929 * (2.0 * _11953)));
                    }
                    else
                    {
                        _11896 = _11952;
                    }
                    float _12460 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _12481 = vec4(_12152, 1.0);
                    vec3 _12489 = vec3(dot(_12481, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_12481, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_12481, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _12528 = _12489 + (vec3(dot(_11929, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_11929, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_11929, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_12489.z))));
                    vec3 _11977 = normalize(vec3(dot(_11896, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_11896, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_11896, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _12566 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _19500;
                    float _19501;
                    float _19502;
                    float _19503;
                    float _19504;
                    do
                    {
                        vec2 _19536 = vec2(0.0);
                        float _19537 = 0.0;
                        float _19538 = 0.0;
                        float _19539 = 0.0;
                        float _19540 = 0.0;
                        bool _12588;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _12588 = true;
                        }
                        else
                        {
                            _12588 = _12460 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_12588)
                        {
                            _12588 = true;
                        }
                        else
                        {
                            _12588 = _12528.z <= 0.0500000007450580596923828125;
                        }
                        if (_12588)
                        {
                            _19500 = _19536;
                            _19501 = _19537;
                            _19502 = _19538;
                            _19503 = _19539;
                            _19504 = _19540;
                            break;
                        }
                        float _12643 = _11977.z;
                        float _12589;
                        if (_12643 < 0.0)
                        {
                            _12589 = min(SceneWater_1.gWaterSsr.params.z, (_12528.z - 0.0500000007450580596923828125) / (-_12643));
                        }
                        else
                        {
                            _12589 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_12589 <= 0.0)
                        {
                            _19500 = _19536;
                            _19501 = _19537;
                            _19502 = _19538;
                            _19503 = _19539;
                            _19504 = _19540;
                            break;
                        }
                        vec3 _12660 = _12528 + (_11977 * _12589);
                        float _12949 = _12528.z;
                        vec3 _12970 = vec3((((vec2(((_12528.x * SceneWater_1.gWaterSsr.projection.x) / _12949) + SceneWater_1.gWaterSsr.projection.z, -(((_12528.y * SceneWater_1.gWaterSsr.projection.y) / _12949) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _12949);
                        float _12977 = _12660.z;
                        vec3 _12998 = vec3((((vec2(((_12660.x * SceneWater_1.gWaterSsr.projection.x) / _12977) + SceneWater_1.gWaterSsr.projection.z, -(((_12660.y * SceneWater_1.gWaterSsr.projection.y) / _12977) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _12977);
                        vec2 _12670 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _12672 = _12970.xy;
                        vec2 _12673 = _12998.xy - _12672;
                        float _12674 = length(_12673);
                        float _13002 = _12673.x;
                        float _12999;
                        if (_13002 > 0.0)
                        {
                            _12999 = min(1.0, (_12670.x - _12970.x) / _13002);
                        }
                        else
                        {
                            if (_13002 < 0.0)
                            {
                                _12999 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _12970.x) / _13002);
                            }
                            else
                            {
                                _12999 = 1.0;
                            }
                        }
                        float _13021 = _12673.y;
                        if (_13021 > 0.0)
                        {
                            _12999 = min(_12999, (_12670.y - _12970.y) / _13021);
                        }
                        else
                        {
                            if (_13021 < 0.0)
                            {
                                _12999 = min(_12999, (SceneWater_1.gWaterSsr.viewport.y - _12970.y) / _13021);
                            }
                        }
                        float _13042 = max(_12999, 0.0);
                        if ((_12674 * _13042) < 1.5)
                        {
                            _19500 = _19536;
                            _19501 = _19537;
                            _19502 = _19538;
                            _19503 = _19539;
                            _19504 = _19540;
                            break;
                        }
                        int _12683 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _12592 = -1.0;
                        _12588 = true;
                        bool _12590 = false;
                        float _12593 = _12528.z;
                        float _12594 = 0.0;
                        bool _12591 = true;
                        float _12595 = 0.0;
                        int _12596 = 0;
                        int _12597 = 0;
                        float _12685 = _12970.z;
                        float _12690 = float(_12683);
                        float _12694 = _12998.z - _12685;
                        float _12598;
                        float _12599;
                        bool _12600;
                        bool _12601;
                        bool _12602;
                        bool _12603;
                        bool _12604;
                        bool _12605;
                        bool _12606;
                        bool _12610;
                        float _12611;
                        float _12612;
                        for (;;)
                        {
                            if (!(_12596 < 128))
                            {
                                _12598 = -1.0;
                                break;
                            }
                            if (_12597 >= _12683)
                            {
                                _12598 = -1.0;
                                break;
                            }
                            float _12713 = (((float(_12597) + 1.0) - _12566) / _12690) * _13042;
                            float _12715 = 1.0 / mix(_12685, _12998.z, _12713);
                            float _12718 = (_12592 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_12588)
                            {
                                _12600 = !_12590;
                            }
                            else
                            {
                                _12600 = false;
                            }
                            if (_12600)
                            {
                                _12601 = _12592 > 0.0;
                            }
                            else
                            {
                                _12601 = false;
                            }
                            if (_12601)
                            {
                                _12602 = _12593 < _12718;
                            }
                            else
                            {
                                _12602 = false;
                            }
                            if (_12602)
                            {
                                _12603 = _12718 < _12715;
                            }
                            else
                            {
                                _12603 = false;
                            }
                            if (_12603)
                            {
                                float _12748 = ((1.0 / _12718) - _12685) / _12694;
                                if (_12748 > _12594)
                                {
                                    _12604 = _12748 < _12713;
                                }
                                else
                                {
                                    _12604 = false;
                                }
                                if (_12604)
                                {
                                    _12598 = _12748;
                                    _12599 = _12718;
                                }
                                else
                                {
                                    _12598 = _12713;
                                    _12599 = _12715;
                                }
                            }
                            else
                            {
                                _12604 = _12603;
                                _12598 = _12713;
                                _12599 = _12715;
                            }
                            if (!_12604)
                            {
                                _12597++;
                            }
                            if ((_12598 * _12674) >= 1.5)
                            {
                                float _12770 = _12598;
                                vec2 _12772 = mix(_12672, _12998.xy, vec2(_12770));
                                vec4 _13052 = texelFetch(tex11, ivec2(int(_12772.x), int(_12772.y)), 0);
                                float _13054 = _13052.w;
                                float _12775 = _12599 - _13054;
                                if (_12775 > 0.0)
                                {
                                    _12605 = _12588;
                                }
                                else
                                {
                                    _12605 = false;
                                }
                                if (_12605)
                                {
                                    _12606 = _12775 < (SceneWater_1.gWaterSsr.params.y + abs(_12599 - _12593));
                                }
                                else
                                {
                                    _12606 = false;
                                }
                                if (_12606)
                                {
                                    float _12607 = _12594;
                                    float _12608 = _12598;
                                    int _12609 = 0;
                                    for (;;)
                                    {
                                        if (!(_12609 < 5))
                                        {
                                            break;
                                        }
                                        float _12806 = (_12607 + _12608) * 0.5;
                                        vec2 _12810 = mix(_12672, _12998.xy, vec2(_12806));
                                        if ((1.0 / mix(_12685, _12998.z, _12806)) > texelFetch(tex11, ivec2(int(_12810.x), int(_12810.y)), 0).w)
                                        {
                                            _12611 = _12607;
                                            _12612 = _12806;
                                        }
                                        else
                                        {
                                            _12611 = _12806;
                                            _12612 = _12608;
                                        }
                                        _12607 = _12611;
                                        _12608 = _12612;
                                        _12609++;
                                        continue;
                                    }
                                    float _12828 = 1.0 / mix(_12685, _12998.z, _12607);
                                    float _12831 = 1.0 / mix(_12685, _12998.z, _12608);
                                    vec2 _12836 = mix(_12672, _12998.xy, vec2(_12608));
                                    if ((_12831 - texelFetch(tex11, ivec2(int(_12836.x), int(_12836.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_12831 - _12828)))
                                    {
                                        vec2 _13082 = mix(_12672, _12998.xy, vec2(_12607)) - vec2(0.5);
                                        vec2 _13083 = floor(_13082);
                                        vec2 _13084 = _13082 - _13083;
                                        vec2 _13086 = _13083 + vec2(0.5);
                                        vec2 _13088 = _13083 + vec2(1.5, 0.5);
                                        float _13090 = _13084.x;
                                        vec2 _13092 = _13083 + vec2(0.5, 1.5);
                                        vec2 _13094 = _13083 + vec2(1.5);
                                        float _12846 = _12828 - mix(mix(texelFetch(tex11, ivec2(int(_13086.x), int(_13086.y)), 0).w, texelFetch(tex11, ivec2(int(_13088.x), int(_13088.y)), 0).w, _13090), mix(texelFetch(tex11, ivec2(int(_13092.x), int(_13092.y)), 0).w, texelFetch(tex11, ivec2(int(_13094.x), int(_13094.y)), 0).w, _13090), _13084.y);
                                        vec2 _13150 = mix(_12672, _12998.xy, vec2(_12608)) - vec2(0.5);
                                        vec2 _13151 = floor(_13150);
                                        vec2 _13152 = _13150 - _13151;
                                        vec2 _13154 = _13151 + vec2(0.5);
                                        vec2 _13156 = _13151 + vec2(1.5, 0.5);
                                        float _13158 = _13152.x;
                                        vec2 _13160 = _13151 + vec2(0.5, 1.5);
                                        vec2 _13162 = _13151 + vec2(1.5);
                                        float _12851 = _12831 - mix(mix(texelFetch(tex11, ivec2(int(_13154.x), int(_13154.y)), 0).w, texelFetch(tex11, ivec2(int(_13156.x), int(_13156.y)), 0).w, _13158), mix(texelFetch(tex11, ivec2(int(_13160.x), int(_13160.y)), 0).w, texelFetch(tex11, ivec2(int(_13162.x), int(_13162.y)), 0).w, _13158), _13152.y);
                                        if (_12851 > _12846)
                                        {
                                            _12592 = max(_12607 + ((_12608 - _12607) * clamp((-_12846) / (_12851 - _12846), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _12592 = _12608;
                                        }
                                        _12598 = _12592;
                                        break;
                                    }
                                }
                                bool _12871 = _12775 <= 0.0;
                                if (_12591)
                                {
                                    _12610 = _12871;
                                }
                                else
                                {
                                    _12610 = false;
                                }
                                _12591 = _12610;
                                _12592 = _13054;
                                _12588 = _12871;
                            }
                            if (_12591)
                            {
                                _12595 = _12598;
                            }
                            _12590 = _12604;
                            _12593 = _12599;
                            _12594 = _12598;
                            _12596++;
                            continue;
                        }
                        if (_12598 < 0.0)
                        {
                            float _13221 = _12528.z;
                            float _13222 = _12660.z - _13221;
                            float _13215;
                            if (abs(_13222) > 9.9999997473787516355514526367188e-05)
                            {
                                _13215 = clamp(((1.0 / mix(_12685, _12998.z, _12595)) - _13221) / _13222, 0.0, 1.0);
                            }
                            else
                            {
                                _13215 = _12595;
                            }
                            float _13232 = _13215 * _12589;
                            _19540 = _13232;
                            _19500 = _19536;
                            _19501 = _19537;
                            _19502 = _19538;
                            _19503 = _19539;
                            _19504 = _13232;
                            break;
                        }
                        vec2 _19565 = mix(_12672, _12998.xy, vec2(_12598));
                        float _19566 = 1.0 / mix(_12685, _12998.z, _12598);
                        float _13239 = _12528.z;
                        float _13240 = _12660.z - _13239;
                        float _13233;
                        if (abs(_13240) > 9.9999997473787516355514526367188e-05)
                        {
                            _13233 = clamp(((1.0 / mix(_12685, _12998.z, _12598)) - _13239) / _13240, 0.0, 1.0);
                        }
                        else
                        {
                            _13233 = _12598;
                        }
                        float _13250 = _13233 * _12589;
                        float _19567 = _13250;
                        float _19569 = _13250;
                        vec2 _12917 = min(_19565 - SceneWater_1.gWaterSsr.viewport.xy, _12670 - _19565) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _12599 = clamp(min(_12917.x, _12917.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _12599 = 1.0;
                        }
                        _19500 = _19565;
                        _19501 = _19566;
                        _19502 = _19567;
                        _19503 = ((_12599 * clamp((_12643 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_19567 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _12460));
                        _19504 = _19569;
                        break;
                    } while(false);
                    vec3 _19466;
                    bool _19467;
                    do
                    {
                        vec3 _19479 = _11896;
                        bool _19480 = false;
                        if (_19502 > 0.0)
                        {
                            vec3 _13264 = (_12152 + (_11896 * _19502)) - SceneWater_1.gWaterProbe.xyz;
                            float _13265 = length(_13264);
                            if (_13265 > 0.5)
                            {
                                vec3 _13269 = _13264 / vec3(_13265);
                                _19479 = _13269;
                                _19466 = _13269;
                                _19467 = _19480;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _13297;
                            do
                            {
                                vec3 _13298 = _12152;
                                int _13307 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_13307 == 1)
                                {
                                    vec3 _13317 = _13298;
                                    vec2 _13323 = abs(_13317.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _13328 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_13323.x, _13323.y));
                                    if (_13328 <= 0.0)
                                    {
                                        _13297 = _11896;
                                        break;
                                    }
                                    vec3 _13333 = _13298;
                                    _13333.z = clamp(_13333.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _13298 = _13333;
                                    float _13299;
                                    if (abs(_11896.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13299 = _11896.x;
                                    }
                                    else
                                    {
                                        _13299 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13300;
                                    if (abs(_11896.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13300 = _11896.y;
                                    }
                                    else
                                    {
                                        _13300 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13301;
                                    if (abs(_11896.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13301 = _11896.z;
                                    }
                                    else
                                    {
                                        _13301 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13358 = _13299;
                                    vec3 _13361 = vec3(_13358, _13300, _13301);
                                    vec3 _13368 = max((SceneWater_1.gWaterBoxMax.xyz - _13298) / _13361, (SceneWater_1.gWaterBoxMin.xyz - _13298) / _13361);
                                    float _13373 = min(_13368.x, min(_13368.y, _13368.z));
                                    if (_13373 <= 0.0)
                                    {
                                        _13297 = _11896;
                                        break;
                                    }
                                    vec3 _13381 = normalize((_13298 + (_11896 * _13373)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_11896.z > 0.0)
                                    {
                                        _13299 = _13328 * clamp((_13381.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _13299 = _13328;
                                    }
                                    _13297 = normalize(mix(_11896, _13381, vec3(_13299)));
                                    break;
                                }
                                if (_13307 == 2)
                                {
                                    vec3 _13405;
                                    do
                                    {
                                        vec3 _13409 = _13298 - SceneWater_1.gWaterProbe.xyz;
                                        float _13410 = dot(_13409, _11896);
                                        float _13413 = dot(_13409, _13409) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_13413 >= 0.0)
                                        {
                                            _13405 = _11896;
                                            break;
                                        }
                                        _13405 = normalize(_13409 + (_11896 * ((-_13410) + sqrt(max((_13410 * _13410) - _13413, 0.0)))));
                                        break;
                                    } while(false);
                                    _13297 = _13405;
                                    break;
                                }
                                _13297 = _11896;
                                break;
                            } while(false);
                            _19479 = _13297;
                            _19466 = _13297;
                            _19467 = _19480;
                            break;
                        }
                        _13428 = false;
                        vec3 _13254;
                        bool _13429;
                        do
                        {
                            _13254 = _11896;
                            float _13579 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _13443 = _12152 - SceneWater_1.gWaterProbe.xyz;
                            float _13445 = max(length(_13443), 0.5);
                            float _13430;
                            if (length(_13443) > 0.5)
                            {
                                _13430 = length(_13443) - textureLod(tex10, vec3(_13443.xzy), 0.0).w;
                            }
                            else
                            {
                                _13430 = -1.0;
                            }
                            float _13431;
                            if (_19504 > 0.0)
                            {
                                vec3 _13457 = _13443 + (_11896 * _19504);
                                vec3 _13610 = vec3(_13457.xzy);
                                vec3 _13612;
                                do
                                {
                                    vec3 _13616 = abs(_13610);
                                    float _13617 = _13616.x;
                                    float _13618 = _13616.y;
                                    float _13621 = max(_13617, max(_13618, _13616.z));
                                    vec3 _13623 = _13610 / vec3(_13621);
                                    vec3 _13638 = (((min(floor(((_13623 * 0.5) + vec3(0.5)) * _13579), vec3(_13579 - 1.0)) + vec3(0.5)) / vec3(_13579)) * 2.0) - vec3(1.0);
                                    if (_13617 >= _13621)
                                    {
                                        _13612 = vec3(_13623.x, _13638.yz);
                                        break;
                                    }
                                    if (_13618 >= _13621)
                                    {
                                        _13612 = vec3(_13638.x, _13623.y, _13638.z);
                                        break;
                                    }
                                    _13612 = vec3(_13638.xy, _13623.z);
                                    break;
                                } while(false);
                                _13430 = _19504;
                                _13431 = length(_13457) - textureLod(tex10, _13612, 0.0).w;
                            }
                            else
                            {
                                float _13454 = _13430;
                                _13430 = 0.0;
                                _13431 = _13454;
                            }
                            int _13432 = 1;
                            bool _13433;
                            float _13438;
                            vec3 _13676;
                            vec3 _13740;
                            for (;;)
                            {
                                bool _13462_ladder_break = false;
                                do
                                {
                                    if (!(_13432 <= 12))
                                    {
                                        _13462_ladder_break = true;
                                        break;
                                    }
                                    float _13471 = float(_13432) * 0.07916666567325592041015625;
                                    float _13474 = (_13445 * _13471) / (1.0 - _13471);
                                    if (_13474 <= _13430)
                                    {
                                        break;
                                    }
                                    vec3 _13480 = _13443 + (_11896 * _13474);
                                    vec3 _13674 = vec3(_13480.xzy);
                                    do
                                    {
                                        vec3 _13680 = abs(_13674);
                                        float _13681 = _13680.x;
                                        float _13682 = _13680.y;
                                        float _13685 = max(_13681, max(_13682, _13680.z));
                                        vec3 _13687 = _13674 / vec3(_13685);
                                        vec3 _13702 = (((min(floor(((_13687 * 0.5) + vec3(0.5)) * _13579), vec3(_13579 - 1.0)) + vec3(0.5)) / vec3(_13579)) * 2.0) - vec3(1.0);
                                        if (_13681 >= _13685)
                                        {
                                            _13676 = vec3(_13687.x, _13702.yz);
                                            break;
                                        }
                                        if (_13682 >= _13685)
                                        {
                                            _13676 = vec3(_13702.x, _13687.y, _13702.z);
                                            break;
                                        }
                                        _13676 = vec3(_13702.xy, _13687.z);
                                        break;
                                    } while(false);
                                    float _13668 = length(_13480) - textureLod(tex10, _13676, 0.0).w;
                                    if (_13668 >= 0.0)
                                    {
                                        _13433 = _13431 < 0.0;
                                    }
                                    else
                                    {
                                        _13433 = false;
                                    }
                                    if (_13433)
                                    {
                                        float _13434 = _13430;
                                        float _13435 = _13474;
                                        float _13436 = _13668;
                                        int _13437 = 0;
                                        for (;;)
                                        {
                                            if (!(_13437 < 5))
                                            {
                                                break;
                                            }
                                            float _13500 = _13435;
                                            float _13502 = (_13434 + _13500) * 0.5;
                                            vec3 _13504 = _13443 + (_11896 * _13502);
                                            vec3 _13738 = vec3(_13504.xzy);
                                            do
                                            {
                                                vec3 _13744 = abs(_13738);
                                                float _13745 = _13744.x;
                                                float _13746 = _13744.y;
                                                float _13749 = max(_13745, max(_13746, _13744.z));
                                                vec3 _13751 = _13738 / vec3(_13749);
                                                vec3 _13766 = (((min(floor(((_13751 * 0.5) + vec3(0.5)) * _13579), vec3(_13579 - 1.0)) + vec3(0.5)) / vec3(_13579)) * 2.0) - vec3(1.0);
                                                if (_13745 >= _13749)
                                                {
                                                    _13740 = vec3(_13751.x, _13766.yz);
                                                    break;
                                                }
                                                if (_13746 >= _13749)
                                                {
                                                    _13740 = vec3(_13766.x, _13751.y, _13766.z);
                                                    break;
                                                }
                                                _13740 = vec3(_13766.xy, _13751.z);
                                                break;
                                            } while(false);
                                            float _13732 = length(_13504) - textureLod(tex10, _13740, 0.0).w;
                                            if (_13732 >= 0.0)
                                            {
                                                _13435 = _13502;
                                                _13436 = _13732;
                                            }
                                            else
                                            {
                                                _13434 = _13502;
                                            }
                                            _13437++;
                                            continue;
                                        }
                                        vec3 _13518 = _13443 + (_11896 * _13435);
                                        if (_13436 <= ((0.5 + ((length(_13518) * 12.0) / _13579)) + (_13435 - _13434)))
                                        {
                                            vec3 _13533 = _13443 + (_11896 * _13434);
                                            float _13795 = length(_13533) - textureLod(tex10, vec3(_13533.xzy), 0.0).w;
                                            float _13810 = length(_13518) - textureLod(tex10, vec3(_13518.xzy), 0.0).w;
                                            if (_13810 > _13795)
                                            {
                                                _13438 = max(_13434 + ((_13435 - _13434) * clamp((-_13795) / (_13810 - _13795), -1.0, 2.0)), 0.5 * _13435);
                                            }
                                            else
                                            {
                                                _13438 = _13435;
                                            }
                                            _13254 = _13443 + (_11896 * _13438);
                                            _13428 = true;
                                            _13429 = true;
                                            _13462_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _13430 = _13474;
                                    _13431 = _13668;
                                    break;
                                } while(false);
                                if (_13462_ladder_break)
                                {
                                    break;
                                }
                                _13432++;
                                continue;
                            }
                            if (_13428)
                            {
                                break;
                            }
                            _13428 = true;
                            _13429 = false;
                            break;
                        } while(false);
                        if (_13429)
                        {
                            vec3 _13284 = normalize(_13254);
                            _19479 = _13284;
                            _19466 = _13284;
                            _19467 = _19480;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _19480 = true;
                            vec3 _13818;
                            do
                            {
                                vec3 _13822 = _12152 - SceneWater_1.gWaterFarProbe.xyz;
                                float _13823 = dot(_13822, _11896);
                                float _13826 = dot(_13822, _13822) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_13826 >= 0.0)
                                {
                                    _13818 = _11896;
                                    break;
                                }
                                _13818 = normalize(_13822 + (_11896 * ((-_13823) + sqrt(max((_13823 * _13823) - _13826, 0.0)))));
                                break;
                            } while(false);
                            _19479 = _13818;
                        }
                        _19466 = _19479;
                        _19467 = _19480;
                        break;
                    } while(false);
                    vec3 _13846 = vec3(_19466.xzy);
                    float _13861 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _13863;
                    do
                    {
                        if (_19467)
                        {
                            _13863 = textureLod(tex14, _13846, _13861);
                            break;
                        }
                        _13863 = textureLod(tex10, _13846, _13861);
                        break;
                    } while(false);
                    vec3 _11897;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _13883 = vec2(max(_12460, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _19439 = _11896;
                        vec3 _19440 = _11929;
                        vec2 _19443 = _13883 * _13883;
                        vec3 _13890 = _11929 - (_11896 * dot(_11929, _11896));
                        float _13891 = length(_13890);
                        vec3 _13878;
                        if (_13891 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_11896.z) < 0.89999997615814208984375)
                            {
                                _13878 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _13878 = vec3(1.0, 0.0, 0.0);
                            }
                            _13878 = normalize(cross(cross(_11896, _13878), _11896));
                        }
                        else
                        {
                            _13878 = _13890 / vec3(_13891);
                        }
                        vec3 _13912 = cross(_11896, _13878);
                        int _11898 = 0;
                        _11897 = _13863.xyz;
                        vec3 _13922;
                        bool _13923;
                        vec3 _13924;
                        for (;;)
                        {
                            if (!(_11898 < 32))
                            {
                                break;
                            }
                            if (_11898 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _13929 = SceneWater_1.gWaterLights.data[_11898].xyz - _12152;
                                float _13930 = length(_13929);
                                if (_13930 < 0.00999999977648258209228515625)
                                {
                                    _13922 = vec3(0.0);
                                    break;
                                }
                                vec3 _13935 = _13929 / vec3(_13930);
                                float _13937 = dot(_13935, _19439);
                                float _13941 = clamp(dot(_13935, _19440) * 20.0, 0.0, 1.0);
                                if (_13937 < 0.001000000047497451305389404296875)
                                {
                                    _13923 = true;
                                }
                                else
                                {
                                    _13923 = _13941 <= 0.0;
                                }
                                if (_13923)
                                {
                                    _13922 = vec3(0.0);
                                    break;
                                }
                                float _13953 = atan(SceneWater_1.gWaterLights.data[_11898].w / max(_13930, 5.0));
                                float _13954 = _13953 * _13953;
                                vec2 _13957 = _19443 + vec2(_13954);
                                vec2 _13964 = vec2(dot(_13935, _13912), dot(_13935, _13878)) / vec2(_13937);
                                float _13965 = _13964.x;
                                float _13967 = _13957.x;
                                float _13970 = _13964.y;
                                float _13972 = _13957.y;
                                float _13974 = (1.0 + ((_13965 * _13965) / _13967)) + ((_13970 * _13970) / _13972);
                                vec3 _13985 = SceneWater_1.gWaterLightColors.data[_11898].xyz * ((_13954 * _13941) / (((((sqrt(_13967 * _13972) * _13974) * _13974) * _13937) * _13937) * _13937));
                                if (max(_13985.x, max(_13985.y, _13985.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _13922 = vec3(0.0);
                                    break;
                                }
                                vec3 _13994 = SceneWater_1.gWaterLights.data[_11898].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _13995 = length(_13994);
                                if (_13995 > 0.00999999977648258209228515625)
                                {
                                    _13924 = _13985 * clamp(((textureLod(tex10, vec3((_13994 / vec3(_13995)).xzy), 0.0).w - _13995) / max(SceneWater_1.gWaterLightColors.data[_11898].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _13924 = _13985;
                                }
                                _13922 = _13924;
                                break;
                            } while(false);
                            _11898++;
                            _11897 += _13922;
                            continue;
                        }
                    }
                    else
                    {
                        _11897 = _13863.xyz;
                    }
                    vec4 _14042;
                    do
                    {
                        if (_19503 <= 0.0)
                        {
                            _14042 = vec4(0.0);
                            break;
                        }
                        float _14059 = ((_12460 * SceneWater_1.gWaterSsr.fade.y) * _19502) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19501, 0.0500000007450580596923828125)));
                        vec3 _14043;
                        if (false)
                        {
                            float _14075 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _14084 = clamp(log2(max(max(_14059, _14059 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _14044 = 0;
                            _14043 = vec3(0.0);
                            vec3 _14341;
                            float _14496;
                            float _14513;
                            float _14530;
                            for (;;)
                            {
                                if (!(_14044 < 4))
                                {
                                    break;
                                }
                                vec2 _14105 = vec2(_19500.x, clamp(_19500.y + ((((float(_14044) + _12566) * 0.5) - 1.0) * _14059), SceneWater_1.gWaterSsr.viewport.y, _14075));
                                _14340 = false;
                                do
                                {
                                    float _14354 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19501, 0.0500000007450580596923828125)));
                                    vec2 _14357 = _14105 / SceneWater_1.gWaterSsr.target.xy;
                                    int _14342 = 0;
                                    float _14343 = _14084;
                                    float _14344 = 1.0;
                                    vec3 _14345 = vec3(0.0);
                                    vec2 _14359 = _14105 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_14342 < 8))
                                        {
                                            break;
                                        }
                                        if (_14343 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _14373 = _14343;
                                        vec4 _14374 = textureLod(tex11, _14357, _14373);
                                        float _14501 = (0.25 + (0.0500000007450580596923828125 * _19501)) + (exp2(_14373) * _14354);
                                        float _14503 = abs(_14374.w - _19501);
                                        if (_14503 < (2.0 * _14501))
                                        {
                                            _14496 = clamp(2.0 - (_14503 / _14501), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _14496 = 0.0;
                                        }
                                        float _14381 = _14344;
                                        float _14382 = _14496 * _14381;
                                        vec3 _14386 = _14345 + (_14374.xyz * _14382);
                                        float _14388 = _14381 - _14382;
                                        if (_14388 <= 0.001000000047497451305389404296875)
                                        {
                                            _14340 = true;
                                            _14341 = _14386;
                                            break;
                                        }
                                        _14342++;
                                        _14343 -= 1.0;
                                        _14344 = _14388;
                                        _14345 = _14386;
                                        continue;
                                    }
                                    if (_14340)
                                    {
                                        break;
                                    }
                                    vec4 _14403 = textureLod(tex11, _14357, 0.0);
                                    vec4 _14346 = _14403;
                                    float _14518 = (0.25 + (0.0500000007450580596923828125 * _19501)) + _14354;
                                    float _14520 = abs(_14403.w - _19501);
                                    if (_14520 < (2.0 * _14518))
                                    {
                                        _14513 = clamp(2.0 - (_14520 / _14518), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _14513 = 0.0;
                                    }
                                    if (_14513 < 1.0)
                                    {
                                        vec2 _14409 = floor(_14359);
                                        vec2 _14410 = _14359 - _14409;
                                        int _14347 = 0;
                                        vec3 _14349 = vec3(0.0);
                                        float _14348 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_14347 < 4))
                                            {
                                                break;
                                            }
                                            int _14419 = _14347;
                                            vec2 _14425 = vec2(float(_14419 & 1), float(_14419 >> 1));
                                            vec2 _14428 = (_14409 + _14425) + vec2(0.5);
                                            vec4 _14436 = texelFetch(tex11, ivec2(int(_14428.x), int(_14428.y)), 0);
                                            vec2 _14440 = mix(vec2(1.0) - _14410, _14410, _14425);
                                            float _14535 = (0.25 + (0.0500000007450580596923828125 * _19501)) + _14354;
                                            float _14537 = abs(_14436.w - _19501);
                                            if (_14537 < (2.0 * _14535))
                                            {
                                                _14530 = clamp(2.0 - (_14537 / _14535), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _14530 = 0.0;
                                            }
                                            float _14446 = (_14440.x * _14440.y) * _14530;
                                            _14347++;
                                            _14349 += (_14436.xyz * _14446);
                                            _14348 += _14446;
                                            continue;
                                        }
                                        if (_14348 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _14466 = _14346;
                                            vec3 _14469 = mix(_14349 / vec3(_14348), _14466.xyz, vec3(_14513));
                                            vec4 _20389 = _14466;
                                            _20389.x = _14469.x;
                                            _20389.y = _14469.y;
                                            _20389.z = _14469.z;
                                            _14346 = _20389;
                                        }
                                    }
                                    _14340 = true;
                                    _14341 = _14345 + (_14346.xyz * _14344);
                                    break;
                                } while(false);
                                _14044++;
                                _14043 += _14341;
                                continue;
                            }
                            _14043 *= vec3(0.25);
                        }
                        else
                        {
                            _14133 = false;
                            vec3 _14134;
                            do
                            {
                                float _14147 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19501, 0.0500000007450580596923828125)));
                                vec2 _14150 = _19500 / SceneWater_1.gWaterSsr.target.xy;
                                int _14135 = 0;
                                float _14136 = clamp(log2(max(_14059, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _14137 = 1.0;
                                vec3 _14138 = vec3(0.0);
                                vec2 _14152 = _19500 - vec2(0.5);
                                float _14289;
                                for (;;)
                                {
                                    if (!(_14135 < 8))
                                    {
                                        break;
                                    }
                                    if (_14136 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _14166 = _14136;
                                    vec4 _14167 = textureLod(tex11, _14150, _14166);
                                    float _14294 = (0.25 + (0.0500000007450580596923828125 * _19501)) + (exp2(_14166) * _14147);
                                    float _14296 = abs(_14167.w - _19501);
                                    if (_14296 < (2.0 * _14294))
                                    {
                                        _14289 = clamp(2.0 - (_14296 / _14294), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _14289 = 0.0;
                                    }
                                    float _14174 = _14137;
                                    float _14175 = _14289 * _14174;
                                    vec3 _14179 = _14138 + (_14167.xyz * _14175);
                                    float _14181 = _14174 - _14175;
                                    if (_14181 <= 0.001000000047497451305389404296875)
                                    {
                                        _14133 = true;
                                        _14134 = _14179;
                                        break;
                                    }
                                    _14135++;
                                    _14136 -= 1.0;
                                    _14137 = _14181;
                                    _14138 = _14179;
                                    continue;
                                }
                                if (_14133)
                                {
                                    break;
                                }
                                vec4 _14196 = textureLod(tex11, _14150, 0.0);
                                vec4 _14139 = _14196;
                                float _14311 = (0.25 + (0.0500000007450580596923828125 * _19501)) + _14147;
                                float _14313 = abs(_14196.w - _19501);
                                float _14306;
                                if (_14313 < (2.0 * _14311))
                                {
                                    _14306 = clamp(2.0 - (_14313 / _14311), 0.0, 1.0);
                                }
                                else
                                {
                                    _14306 = 0.0;
                                }
                                if (_14306 < 1.0)
                                {
                                    vec2 _14202 = floor(_14152);
                                    vec2 _14203 = _14152 - _14202;
                                    int _14140 = 0;
                                    vec3 _14142 = vec3(0.0);
                                    float _14141 = 0.0;
                                    float _14323;
                                    for (;;)
                                    {
                                        if (!(_14140 < 4))
                                        {
                                            break;
                                        }
                                        int _14212 = _14140;
                                        vec2 _14218 = vec2(float(_14212 & 1), float(_14212 >> 1));
                                        vec2 _14221 = (_14202 + _14218) + vec2(0.5);
                                        vec4 _14229 = texelFetch(tex11, ivec2(int(_14221.x), int(_14221.y)), 0);
                                        vec2 _14233 = mix(vec2(1.0) - _14203, _14203, _14218);
                                        float _14328 = (0.25 + (0.0500000007450580596923828125 * _19501)) + _14147;
                                        float _14330 = abs(_14229.w - _19501);
                                        if (_14330 < (2.0 * _14328))
                                        {
                                            _14323 = clamp(2.0 - (_14330 / _14328), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _14323 = 0.0;
                                        }
                                        float _14239 = (_14233.x * _14233.y) * _14323;
                                        _14140++;
                                        _14142 += (_14229.xyz * _14239);
                                        _14141 += _14239;
                                        continue;
                                    }
                                    if (_14141 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _14259 = _14139;
                                        vec3 _14262 = mix(_14142 / vec3(_14141), _14259.xyz, vec3(_14306));
                                        vec4 _20383 = _14259;
                                        _20383.x = _14262.x;
                                        _20383.y = _14262.y;
                                        _20383.z = _14262.z;
                                        _14139 = _20383;
                                    }
                                }
                                _14133 = true;
                                _14134 = _14138 + (_14139.xyz * _14137);
                                break;
                            } while(false);
                            _14043 = _14134;
                        }
                        _14042 = vec4(_14043, _19503);
                        break;
                    } while(false);
                    vec3 _14566;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _14566 = _14042.xyz * _14042.w;
                            break;
                        }
                        _14566 = mix(_11897, _14042.xyz, vec3(_14042.w));
                        break;
                    } while(false);
                    float _12060 = 1.0 - clamp(dot(_11950, _11921), 0.0, 1.0);
                    float _12061 = _12060 * _12060;
                    float _11899;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _11899 = 1.0;
                    }
                    else
                    {
                        _11899 = _5438.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _12061) * _12061) * _12060), SceneWater_1.gWaterParams.y);
                    }
                    _5439 = max(_14566 - vec3(1.0), vec3(0.0)) * _11899;
                    vec3 _14622 = clamp(_14566, vec3(0.0), vec3(1.0));
                    vec3 _14590 = _14622 * 12.9200000762939453125;
                    vec3 _14594 = (pow(_14622, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _14584;
                    if (_14622.x <= 0.003130800090730190277099609375)
                    {
                        _14584 = _14590.x;
                    }
                    else
                    {
                        _14584 = _14594.x;
                    }
                    float _14585;
                    if (_14622.y <= 0.003130800090730190277099609375)
                    {
                        _14585 = _14590.y;
                    }
                    else
                    {
                        _14585 = _14594.y;
                    }
                    float _14586;
                    if (_14622.z <= 0.003130800090730190277099609375)
                    {
                        _14586 = _14590.z;
                    }
                    else
                    {
                        _14586 = _14594.z;
                    }
                    _5438 = vec4(vec3(_14584, _14585, _14586), _11899);
                }
            }
        }
        break;
    } while(false);
    if (lit)
    {
        _5430 = _203;
    }
    else
    {
        _5430 = vDiffuse;
    }
    vec4 _14623;
    if (STAGES > 0)
    {
        int _14663 = S0_COLOR_ARG1 & 15;
        vec4 _14660;
        if (_14663 == 0)
        {
            _14660 = _5430;
        }
        else
        {
            if (_14663 == 2)
            {
                _14660 = _5939;
            }
            else
            {
                if (_14663 == 3)
                {
                    _14660 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14660 = _5430;
                }
            }
        }
        int _14680 = S0_COLOR_ARG2 & 15;
        vec4 _14677;
        if (_14680 == 0)
        {
            _14677 = _5430;
        }
        else
        {
            if (_14680 == 2)
            {
                _14677 = _5939;
            }
            else
            {
                if (_14680 == 3)
                {
                    _14677 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14677 = _5430;
                }
            }
        }
        vec4 _14694;
        if (S0_COLOR_OP == 2)
        {
            _14694 = _14660;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _14694 = _14677;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _14694 = _14660 * _14677;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _14694 = (_14660 * _14677) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _14694 = _14660 + _14677;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _14694 = mix(_14677, _14660, vec4(_5939.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _14694 = mix(_14677, _14660, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _14694 = mix(_14677, _14660, vec4(_5430.w));
                                    }
                                    else
                                    {
                                        _14694 = _5430;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _14746 = S0_ALPHA_ARG1 & 15;
        vec4 _14743;
        if (_14746 == 0)
        {
            _14743 = _5430;
        }
        else
        {
            if (_14746 == 2)
            {
                _14743 = _5939;
            }
            else
            {
                if (_14746 == 3)
                {
                    _14743 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14743 = _5430;
                }
            }
        }
        int _14763 = S0_ALPHA_ARG2 & 15;
        vec4 _14760;
        if (_14763 == 0)
        {
            _14760 = _5430;
        }
        else
        {
            if (_14763 == 2)
            {
                _14760 = _5939;
            }
            else
            {
                if (_14763 == 3)
                {
                    _14760 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14760 = _5430;
                }
            }
        }
        vec4 _14777;
        if (S0_ALPHA_OP == 2)
        {
            _14777 = _14743;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _14777 = _14760;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _14777 = _14743 * _14760;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _14777 = (_14743 * _14760) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _14777 = _14743 + _14760;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _14777 = mix(_14760, _14743, vec4(_5939.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _14777 = mix(_14760, _14743, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _14777 = mix(_14760, _14743, vec4(_5430.w));
                                    }
                                    else
                                    {
                                        _14777 = _5430;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14623 = vec4(_14694.xyz, _14777.w);
    }
    else
    {
        _14623 = _5430;
    }
    if (STAGES > 1)
    {
        int _14840 = S1_COLOR_ARG1 & 15;
        vec4 _14837;
        if (_14840 == 0)
        {
            _14837 = _5430;
        }
        else
        {
            if (_14840 == 2)
            {
                _14837 = _5436;
            }
            else
            {
                if (_14840 == 3)
                {
                    _14837 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14837 = _14623;
                }
            }
        }
        int _14857 = S1_COLOR_ARG2 & 15;
        vec4 _14854;
        if (_14857 == 0)
        {
            _14854 = _5430;
        }
        else
        {
            if (_14857 == 2)
            {
                _14854 = _5436;
            }
            else
            {
                if (_14857 == 3)
                {
                    _14854 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14854 = _14623;
                }
            }
        }
        vec4 _14871;
        if (S1_COLOR_OP == 2)
        {
            _14871 = _14837;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _14871 = _14854;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _14871 = _14837 * _14854;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _14871 = (_14837 * _14854) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _14871 = _14837 + _14854;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _14871 = mix(_14854, _14837, vec4(_5436.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _14871 = mix(_14854, _14837, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _14871 = mix(_14854, _14837, vec4(_14623.w));
                                    }
                                    else
                                    {
                                        _14871 = _14623;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _14923 = S1_ALPHA_ARG1 & 15;
        vec4 _14920;
        if (_14923 == 0)
        {
            _14920 = _5430;
        }
        else
        {
            if (_14923 == 2)
            {
                _14920 = _5436;
            }
            else
            {
                if (_14923 == 3)
                {
                    _14920 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14920 = _14623;
                }
            }
        }
        int _14940 = S1_ALPHA_ARG2 & 15;
        vec4 _14937;
        if (_14940 == 0)
        {
            _14937 = _5430;
        }
        else
        {
            if (_14940 == 2)
            {
                _14937 = _5436;
            }
            else
            {
                if (_14940 == 3)
                {
                    _14937 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14937 = _14623;
                }
            }
        }
        vec4 _14954;
        if (S1_ALPHA_OP == 2)
        {
            _14954 = _14920;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _14954 = _14937;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _14954 = _14920 * _14937;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _14954 = (_14920 * _14937) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _14954 = _14920 + _14937;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _14954 = mix(_14937, _14920, vec4(_5436.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _14954 = mix(_14937, _14920, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _14954 = mix(_14937, _14920, vec4(_14623.w));
                                    }
                                    else
                                    {
                                        _14954 = _14623;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14623 = vec4(_14871.xyz, _14954.w);
    }
    if (STAGES > 2)
    {
        int _15017 = S2_COLOR_ARG1 & 15;
        vec4 _15014;
        if (_15017 == 0)
        {
            _15014 = _5430;
        }
        else
        {
            if (_15017 == 2)
            {
                _15014 = _5437;
            }
            else
            {
                if (_15017 == 3)
                {
                    _15014 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15014 = _14623;
                }
            }
        }
        int _15034 = S2_COLOR_ARG2 & 15;
        vec4 _15031;
        if (_15034 == 0)
        {
            _15031 = _5430;
        }
        else
        {
            if (_15034 == 2)
            {
                _15031 = _5437;
            }
            else
            {
                if (_15034 == 3)
                {
                    _15031 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15031 = _14623;
                }
            }
        }
        vec4 _15048;
        if (S2_COLOR_OP == 2)
        {
            _15048 = _15014;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _15048 = _15031;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _15048 = _15014 * _15031;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _15048 = (_15014 * _15031) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _15048 = _15014 + _15031;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _15048 = mix(_15031, _15014, vec4(_5437.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _15048 = mix(_15031, _15014, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _15048 = mix(_15031, _15014, vec4(_14623.w));
                                    }
                                    else
                                    {
                                        _15048 = _14623;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15100 = S2_ALPHA_ARG1 & 15;
        vec4 _15097;
        if (_15100 == 0)
        {
            _15097 = _5430;
        }
        else
        {
            if (_15100 == 2)
            {
                _15097 = _5437;
            }
            else
            {
                if (_15100 == 3)
                {
                    _15097 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15097 = _14623;
                }
            }
        }
        int _15117 = S2_ALPHA_ARG2 & 15;
        vec4 _15114;
        if (_15117 == 0)
        {
            _15114 = _5430;
        }
        else
        {
            if (_15117 == 2)
            {
                _15114 = _5437;
            }
            else
            {
                if (_15117 == 3)
                {
                    _15114 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15114 = _14623;
                }
            }
        }
        vec4 _15131;
        if (S2_ALPHA_OP == 2)
        {
            _15131 = _15097;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _15131 = _15114;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _15131 = _15097 * _15114;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _15131 = (_15097 * _15114) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _15131 = _15097 + _15114;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _15131 = mix(_15114, _15097, vec4(_5437.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _15131 = mix(_15114, _15097, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _15131 = mix(_15114, _15097, vec4(_14623.w));
                                    }
                                    else
                                    {
                                        _15131 = _14623;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14623 = vec4(_15048.xyz, _15131.w);
    }
    if (STAGES > 3)
    {
        int _15194 = S3_COLOR_ARG1 & 15;
        vec4 _15191;
        if (_15194 == 0)
        {
            _15191 = _5430;
        }
        else
        {
            if (_15194 == 2)
            {
                _15191 = _5438;
            }
            else
            {
                if (_15194 == 3)
                {
                    _15191 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15191 = _14623;
                }
            }
        }
        int _15211 = S3_COLOR_ARG2 & 15;
        vec4 _15208;
        if (_15211 == 0)
        {
            _15208 = _5430;
        }
        else
        {
            if (_15211 == 2)
            {
                _15208 = _5438;
            }
            else
            {
                if (_15211 == 3)
                {
                    _15208 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15208 = _14623;
                }
            }
        }
        vec4 _15225;
        if (S3_COLOR_OP == 2)
        {
            _15225 = _15191;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _15225 = _15208;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _15225 = _15191 * _15208;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _15225 = (_15191 * _15208) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _15225 = _15191 + _15208;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _15225 = mix(_15208, _15191, vec4(_5438.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _15225 = mix(_15208, _15191, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _15225 = mix(_15208, _15191, vec4(_14623.w));
                                    }
                                    else
                                    {
                                        _15225 = _14623;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15277 = S3_ALPHA_ARG1 & 15;
        vec4 _15274;
        if (_15277 == 0)
        {
            _15274 = _5430;
        }
        else
        {
            if (_15277 == 2)
            {
                _15274 = _5438;
            }
            else
            {
                if (_15277 == 3)
                {
                    _15274 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15274 = _14623;
                }
            }
        }
        int _15294 = S3_ALPHA_ARG2 & 15;
        vec4 _15291;
        if (_15294 == 0)
        {
            _15291 = _5430;
        }
        else
        {
            if (_15294 == 2)
            {
                _15291 = _5438;
            }
            else
            {
                if (_15294 == 3)
                {
                    _15291 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15291 = _14623;
                }
            }
        }
        vec4 _15308;
        if (S3_ALPHA_OP == 2)
        {
            _15308 = _15274;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _15308 = _15291;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _15308 = _15274 * _15291;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _15308 = (_15274 * _15291) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _15308 = _15274 + _15291;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _15308 = mix(_15291, _15274, vec4(_5438.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _15308 = mix(_15291, _15274, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _15308 = mix(_15291, _15274, vec4(_14623.w));
                                    }
                                    else
                                    {
                                        _15308 = _14623;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14623 = vec4(_15225.xyz, _15308.w);
    }
    vec4 _20176 = _14623;
    vec4 _20177 = _14623;
    vec4 _20178 = _14623;
    vec3 _20179 = _5439;
    if (lit)
    {
        vec4 _5628 = vec4(0.0, 0.0, 0.0, _5382);
        vec4 _15357;
        if (STAGES > 0)
        {
            int _15397 = S0_COLOR_ARG1 & 15;
            vec4 _15394;
            if (_15397 == 0)
            {
                _15394 = _5628;
            }
            else
            {
                if (_15397 == 2)
                {
                    _15394 = _5939;
                }
                else
                {
                    if (_15397 == 3)
                    {
                        _15394 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15394 = _5628;
                    }
                }
            }
            int _15414 = S0_COLOR_ARG2 & 15;
            vec4 _15411;
            if (_15414 == 0)
            {
                _15411 = _5628;
            }
            else
            {
                if (_15414 == 2)
                {
                    _15411 = _5939;
                }
                else
                {
                    if (_15414 == 3)
                    {
                        _15411 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15411 = _5628;
                    }
                }
            }
            vec4 _15428;
            if (S0_COLOR_OP == 2)
            {
                _15428 = _15394;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _15428 = _15411;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _15428 = _15394 * _15411;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _15428 = (_15394 * _15411) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _15428 = _15394 + _15411;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _15428 = mix(_15411, _15394, vec4(_5939.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _15428 = mix(_15411, _15394, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _15428 = mix(_15411, _15394, vec4(_5382));
                                        }
                                        else
                                        {
                                            _15428 = _5628;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15480 = S0_ALPHA_ARG1 & 15;
            vec4 _15477;
            if (_15480 == 0)
            {
                _15477 = _5628;
            }
            else
            {
                if (_15480 == 2)
                {
                    _15477 = _5939;
                }
                else
                {
                    if (_15480 == 3)
                    {
                        _15477 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15477 = _5628;
                    }
                }
            }
            int _15497 = S0_ALPHA_ARG2 & 15;
            vec4 _15494;
            if (_15497 == 0)
            {
                _15494 = _5628;
            }
            else
            {
                if (_15497 == 2)
                {
                    _15494 = _5939;
                }
                else
                {
                    if (_15497 == 3)
                    {
                        _15494 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15494 = _5628;
                    }
                }
            }
            vec4 _15511;
            if (S0_ALPHA_OP == 2)
            {
                _15511 = _15477;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _15511 = _15494;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _15511 = _15477 * _15494;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _15511 = (_15477 * _15494) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _15511 = _15477 + _15494;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _15511 = mix(_15494, _15477, vec4(_5939.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _15511 = mix(_15494, _15477, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _15511 = mix(_15494, _15477, vec4(_5382));
                                        }
                                        else
                                        {
                                            _15511 = _5628;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15357 = vec4(_15428.xyz, _15511.w);
        }
        else
        {
            _15357 = _5628;
        }
        if (STAGES > 1)
        {
            int _15574 = S1_COLOR_ARG1 & 15;
            vec4 _15571;
            if (_15574 == 0)
            {
                _15571 = _5628;
            }
            else
            {
                if (_15574 == 2)
                {
                    _15571 = _5436;
                }
                else
                {
                    if (_15574 == 3)
                    {
                        _15571 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15571 = _15357;
                    }
                }
            }
            int _15591 = S1_COLOR_ARG2 & 15;
            vec4 _15588;
            if (_15591 == 0)
            {
                _15588 = _5628;
            }
            else
            {
                if (_15591 == 2)
                {
                    _15588 = _5436;
                }
                else
                {
                    if (_15591 == 3)
                    {
                        _15588 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15588 = _15357;
                    }
                }
            }
            vec4 _15605;
            if (S1_COLOR_OP == 2)
            {
                _15605 = _15571;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _15605 = _15588;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _15605 = _15571 * _15588;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _15605 = (_15571 * _15588) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _15605 = _15571 + _15588;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _15605 = mix(_15588, _15571, vec4(_5436.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _15605 = mix(_15588, _15571, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _15605 = mix(_15588, _15571, vec4(_15357.w));
                                        }
                                        else
                                        {
                                            _15605 = _15357;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15657 = S1_ALPHA_ARG1 & 15;
            vec4 _15654;
            if (_15657 == 0)
            {
                _15654 = _5628;
            }
            else
            {
                if (_15657 == 2)
                {
                    _15654 = _5436;
                }
                else
                {
                    if (_15657 == 3)
                    {
                        _15654 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15654 = _15357;
                    }
                }
            }
            int _15674 = S1_ALPHA_ARG2 & 15;
            vec4 _15671;
            if (_15674 == 0)
            {
                _15671 = _5628;
            }
            else
            {
                if (_15674 == 2)
                {
                    _15671 = _5436;
                }
                else
                {
                    if (_15674 == 3)
                    {
                        _15671 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15671 = _15357;
                    }
                }
            }
            vec4 _15688;
            if (S1_ALPHA_OP == 2)
            {
                _15688 = _15654;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _15688 = _15671;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _15688 = _15654 * _15671;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _15688 = (_15654 * _15671) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _15688 = _15654 + _15671;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _15688 = mix(_15671, _15654, vec4(_5436.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _15688 = mix(_15671, _15654, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _15688 = mix(_15671, _15654, vec4(_15357.w));
                                        }
                                        else
                                        {
                                            _15688 = _15357;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15357 = vec4(_15605.xyz, _15688.w);
        }
        if (STAGES > 2)
        {
            int _15751 = S2_COLOR_ARG1 & 15;
            vec4 _15748;
            if (_15751 == 0)
            {
                _15748 = _5628;
            }
            else
            {
                if (_15751 == 2)
                {
                    _15748 = _5437;
                }
                else
                {
                    if (_15751 == 3)
                    {
                        _15748 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15748 = _15357;
                    }
                }
            }
            int _15768 = S2_COLOR_ARG2 & 15;
            vec4 _15765;
            if (_15768 == 0)
            {
                _15765 = _5628;
            }
            else
            {
                if (_15768 == 2)
                {
                    _15765 = _5437;
                }
                else
                {
                    if (_15768 == 3)
                    {
                        _15765 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15765 = _15357;
                    }
                }
            }
            vec4 _15782;
            if (S2_COLOR_OP == 2)
            {
                _15782 = _15748;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _15782 = _15765;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _15782 = _15748 * _15765;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _15782 = (_15748 * _15765) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _15782 = _15748 + _15765;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _15782 = mix(_15765, _15748, vec4(_5437.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _15782 = mix(_15765, _15748, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _15782 = mix(_15765, _15748, vec4(_15357.w));
                                        }
                                        else
                                        {
                                            _15782 = _15357;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15834 = S2_ALPHA_ARG1 & 15;
            vec4 _15831;
            if (_15834 == 0)
            {
                _15831 = _5628;
            }
            else
            {
                if (_15834 == 2)
                {
                    _15831 = _5437;
                }
                else
                {
                    if (_15834 == 3)
                    {
                        _15831 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15831 = _15357;
                    }
                }
            }
            int _15851 = S2_ALPHA_ARG2 & 15;
            vec4 _15848;
            if (_15851 == 0)
            {
                _15848 = _5628;
            }
            else
            {
                if (_15851 == 2)
                {
                    _15848 = _5437;
                }
                else
                {
                    if (_15851 == 3)
                    {
                        _15848 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15848 = _15357;
                    }
                }
            }
            vec4 _15865;
            if (S2_ALPHA_OP == 2)
            {
                _15865 = _15831;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _15865 = _15848;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _15865 = _15831 * _15848;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _15865 = (_15831 * _15848) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _15865 = _15831 + _15848;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _15865 = mix(_15848, _15831, vec4(_5437.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _15865 = mix(_15848, _15831, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _15865 = mix(_15848, _15831, vec4(_15357.w));
                                        }
                                        else
                                        {
                                            _15865 = _15357;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15357 = vec4(_15782.xyz, _15865.w);
        }
        if (STAGES > 3)
        {
            int _15928 = S3_COLOR_ARG1 & 15;
            vec4 _15925;
            if (_15928 == 0)
            {
                _15925 = _5628;
            }
            else
            {
                if (_15928 == 2)
                {
                    _15925 = _5438;
                }
                else
                {
                    if (_15928 == 3)
                    {
                        _15925 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15925 = _15357;
                    }
                }
            }
            int _15945 = S3_COLOR_ARG2 & 15;
            vec4 _15942;
            if (_15945 == 0)
            {
                _15942 = _5628;
            }
            else
            {
                if (_15945 == 2)
                {
                    _15942 = _5438;
                }
                else
                {
                    if (_15945 == 3)
                    {
                        _15942 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15942 = _15357;
                    }
                }
            }
            vec4 _15959;
            if (S3_COLOR_OP == 2)
            {
                _15959 = _15925;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _15959 = _15942;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _15959 = _15925 * _15942;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _15959 = (_15925 * _15942) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _15959 = _15925 + _15942;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _15959 = mix(_15942, _15925, vec4(_5438.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _15959 = mix(_15942, _15925, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _15959 = mix(_15942, _15925, vec4(_15357.w));
                                        }
                                        else
                                        {
                                            _15959 = _15357;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16011 = S3_ALPHA_ARG1 & 15;
            vec4 _16008;
            if (_16011 == 0)
            {
                _16008 = _5628;
            }
            else
            {
                if (_16011 == 2)
                {
                    _16008 = _5438;
                }
                else
                {
                    if (_16011 == 3)
                    {
                        _16008 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16008 = _15357;
                    }
                }
            }
            int _16028 = S3_ALPHA_ARG2 & 15;
            vec4 _16025;
            if (_16028 == 0)
            {
                _16025 = _5628;
            }
            else
            {
                if (_16028 == 2)
                {
                    _16025 = _5438;
                }
                else
                {
                    if (_16028 == 3)
                    {
                        _16025 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16025 = _15357;
                    }
                }
            }
            vec4 _16042;
            if (S3_ALPHA_OP == 2)
            {
                _16042 = _16008;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _16042 = _16025;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _16042 = _16008 * _16025;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _16042 = (_16008 * _16025) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _16042 = _16008 + _16025;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _16042 = mix(_16025, _16008, vec4(_5438.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _16042 = mix(_16025, _16008, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _16042 = mix(_16025, _16008, vec4(_15357.w));
                                        }
                                        else
                                        {
                                            _16042 = _15357;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15357 = vec4(_15959.xyz, _16042.w);
        }
        _20177 = _15357;
        vec4 _16092;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _16092 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _5382);
                break;
            }
            _16092 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _5382);
            break;
        } while(false);
        vec4 _16136;
        if (STAGES > 0)
        {
            int _16176 = S0_COLOR_ARG1 & 15;
            vec4 _16173;
            if (_16176 == 0)
            {
                _16173 = _16092;
            }
            else
            {
                if (_16176 == 2)
                {
                    _16173 = _5939;
                }
                else
                {
                    if (_16176 == 3)
                    {
                        _16173 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16173 = _16092;
                    }
                }
            }
            int _16193 = S0_COLOR_ARG2 & 15;
            vec4 _16190;
            if (_16193 == 0)
            {
                _16190 = _16092;
            }
            else
            {
                if (_16193 == 2)
                {
                    _16190 = _5939;
                }
                else
                {
                    if (_16193 == 3)
                    {
                        _16190 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16190 = _16092;
                    }
                }
            }
            vec4 _16207;
            if (S0_COLOR_OP == 2)
            {
                _16207 = _16173;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _16207 = _16190;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _16207 = _16173 * _16190;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _16207 = (_16173 * _16190) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _16207 = _16173 + _16190;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _16207 = mix(_16190, _16173, vec4(_5939.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _16207 = mix(_16190, _16173, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _16207 = mix(_16190, _16173, vec4(_16092.w));
                                        }
                                        else
                                        {
                                            _16207 = _16092;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16259 = S0_ALPHA_ARG1 & 15;
            vec4 _16256;
            if (_16259 == 0)
            {
                _16256 = _16092;
            }
            else
            {
                if (_16259 == 2)
                {
                    _16256 = _5939;
                }
                else
                {
                    if (_16259 == 3)
                    {
                        _16256 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16256 = _16092;
                    }
                }
            }
            int _16276 = S0_ALPHA_ARG2 & 15;
            vec4 _16273;
            if (_16276 == 0)
            {
                _16273 = _16092;
            }
            else
            {
                if (_16276 == 2)
                {
                    _16273 = _5939;
                }
                else
                {
                    if (_16276 == 3)
                    {
                        _16273 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16273 = _16092;
                    }
                }
            }
            vec4 _16290;
            if (S0_ALPHA_OP == 2)
            {
                _16290 = _16256;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _16290 = _16273;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _16290 = _16256 * _16273;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _16290 = (_16256 * _16273) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _16290 = _16256 + _16273;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _16290 = mix(_16273, _16256, vec4(_5939.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _16290 = mix(_16273, _16256, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _16290 = mix(_16273, _16256, vec4(_16092.w));
                                        }
                                        else
                                        {
                                            _16290 = _16092;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16136 = vec4(_16207.xyz, _16290.w);
        }
        else
        {
            _16136 = _16092;
        }
        if (STAGES > 1)
        {
            int _16353 = S1_COLOR_ARG1 & 15;
            vec4 _16350;
            if (_16353 == 0)
            {
                _16350 = _16092;
            }
            else
            {
                if (_16353 == 2)
                {
                    _16350 = _5436;
                }
                else
                {
                    if (_16353 == 3)
                    {
                        _16350 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16350 = _16136;
                    }
                }
            }
            int _16370 = S1_COLOR_ARG2 & 15;
            vec4 _16367;
            if (_16370 == 0)
            {
                _16367 = _16092;
            }
            else
            {
                if (_16370 == 2)
                {
                    _16367 = _5436;
                }
                else
                {
                    if (_16370 == 3)
                    {
                        _16367 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16367 = _16136;
                    }
                }
            }
            vec4 _16384;
            if (S1_COLOR_OP == 2)
            {
                _16384 = _16350;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _16384 = _16367;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _16384 = _16350 * _16367;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _16384 = (_16350 * _16367) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _16384 = _16350 + _16367;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _16384 = mix(_16367, _16350, vec4(_5436.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _16384 = mix(_16367, _16350, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _16384 = mix(_16367, _16350, vec4(_16136.w));
                                        }
                                        else
                                        {
                                            _16384 = _16136;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16436 = S1_ALPHA_ARG1 & 15;
            vec4 _16433;
            if (_16436 == 0)
            {
                _16433 = _16092;
            }
            else
            {
                if (_16436 == 2)
                {
                    _16433 = _5436;
                }
                else
                {
                    if (_16436 == 3)
                    {
                        _16433 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16433 = _16136;
                    }
                }
            }
            int _16453 = S1_ALPHA_ARG2 & 15;
            vec4 _16450;
            if (_16453 == 0)
            {
                _16450 = _16092;
            }
            else
            {
                if (_16453 == 2)
                {
                    _16450 = _5436;
                }
                else
                {
                    if (_16453 == 3)
                    {
                        _16450 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16450 = _16136;
                    }
                }
            }
            vec4 _16467;
            if (S1_ALPHA_OP == 2)
            {
                _16467 = _16433;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _16467 = _16450;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _16467 = _16433 * _16450;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _16467 = (_16433 * _16450) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _16467 = _16433 + _16450;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _16467 = mix(_16450, _16433, vec4(_5436.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _16467 = mix(_16450, _16433, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _16467 = mix(_16450, _16433, vec4(_16136.w));
                                        }
                                        else
                                        {
                                            _16467 = _16136;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16136 = vec4(_16384.xyz, _16467.w);
        }
        if (STAGES > 2)
        {
            int _16530 = S2_COLOR_ARG1 & 15;
            vec4 _16527;
            if (_16530 == 0)
            {
                _16527 = _16092;
            }
            else
            {
                if (_16530 == 2)
                {
                    _16527 = _5437;
                }
                else
                {
                    if (_16530 == 3)
                    {
                        _16527 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16527 = _16136;
                    }
                }
            }
            int _16547 = S2_COLOR_ARG2 & 15;
            vec4 _16544;
            if (_16547 == 0)
            {
                _16544 = _16092;
            }
            else
            {
                if (_16547 == 2)
                {
                    _16544 = _5437;
                }
                else
                {
                    if (_16547 == 3)
                    {
                        _16544 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16544 = _16136;
                    }
                }
            }
            vec4 _16561;
            if (S2_COLOR_OP == 2)
            {
                _16561 = _16527;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _16561 = _16544;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _16561 = _16527 * _16544;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _16561 = (_16527 * _16544) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _16561 = _16527 + _16544;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _16561 = mix(_16544, _16527, vec4(_5437.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _16561 = mix(_16544, _16527, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _16561 = mix(_16544, _16527, vec4(_16136.w));
                                        }
                                        else
                                        {
                                            _16561 = _16136;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16613 = S2_ALPHA_ARG1 & 15;
            vec4 _16610;
            if (_16613 == 0)
            {
                _16610 = _16092;
            }
            else
            {
                if (_16613 == 2)
                {
                    _16610 = _5437;
                }
                else
                {
                    if (_16613 == 3)
                    {
                        _16610 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16610 = _16136;
                    }
                }
            }
            int _16630 = S2_ALPHA_ARG2 & 15;
            vec4 _16627;
            if (_16630 == 0)
            {
                _16627 = _16092;
            }
            else
            {
                if (_16630 == 2)
                {
                    _16627 = _5437;
                }
                else
                {
                    if (_16630 == 3)
                    {
                        _16627 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16627 = _16136;
                    }
                }
            }
            vec4 _16644;
            if (S2_ALPHA_OP == 2)
            {
                _16644 = _16610;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _16644 = _16627;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _16644 = _16610 * _16627;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _16644 = (_16610 * _16627) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _16644 = _16610 + _16627;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _16644 = mix(_16627, _16610, vec4(_5437.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _16644 = mix(_16627, _16610, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _16644 = mix(_16627, _16610, vec4(_16136.w));
                                        }
                                        else
                                        {
                                            _16644 = _16136;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16136 = vec4(_16561.xyz, _16644.w);
        }
        if (STAGES > 3)
        {
            int _16707 = S3_COLOR_ARG1 & 15;
            vec4 _16704;
            if (_16707 == 0)
            {
                _16704 = _16092;
            }
            else
            {
                if (_16707 == 2)
                {
                    _16704 = _5438;
                }
                else
                {
                    if (_16707 == 3)
                    {
                        _16704 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16704 = _16136;
                    }
                }
            }
            int _16724 = S3_COLOR_ARG2 & 15;
            vec4 _16721;
            if (_16724 == 0)
            {
                _16721 = _16092;
            }
            else
            {
                if (_16724 == 2)
                {
                    _16721 = _5438;
                }
                else
                {
                    if (_16724 == 3)
                    {
                        _16721 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16721 = _16136;
                    }
                }
            }
            vec4 _16738;
            if (S3_COLOR_OP == 2)
            {
                _16738 = _16704;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _16738 = _16721;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _16738 = _16704 * _16721;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _16738 = (_16704 * _16721) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _16738 = _16704 + _16721;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _16738 = mix(_16721, _16704, vec4(_5438.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _16738 = mix(_16721, _16704, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _16738 = mix(_16721, _16704, vec4(_16136.w));
                                        }
                                        else
                                        {
                                            _16738 = _16136;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16790 = S3_ALPHA_ARG1 & 15;
            vec4 _16787;
            if (_16790 == 0)
            {
                _16787 = _16092;
            }
            else
            {
                if (_16790 == 2)
                {
                    _16787 = _5438;
                }
                else
                {
                    if (_16790 == 3)
                    {
                        _16787 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16787 = _16136;
                    }
                }
            }
            int _16807 = S3_ALPHA_ARG2 & 15;
            vec4 _16804;
            if (_16807 == 0)
            {
                _16804 = _16092;
            }
            else
            {
                if (_16807 == 2)
                {
                    _16804 = _5438;
                }
                else
                {
                    if (_16807 == 3)
                    {
                        _16804 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16804 = _16136;
                    }
                }
            }
            vec4 _16821;
            if (S3_ALPHA_OP == 2)
            {
                _16821 = _16787;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _16821 = _16804;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _16821 = _16787 * _16804;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _16821 = (_16787 * _16804) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _16821 = _16787 + _16804;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _16821 = mix(_16804, _16787, vec4(_5438.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _16821 = mix(_16804, _16787, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _16821 = mix(_16804, _16787, vec4(_16136.w));
                                        }
                                        else
                                        {
                                            _16821 = _16136;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16136 = vec4(_16738.xyz, _16821.w);
        }
        _20178 = _16136;
    }
    if (ALPHA_TEST != 0)
    {
        if (_20176.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _20185 = _20176;
    vec4 _20186 = _20177;
    vec4 _20187 = _20178;
    vec3 _20188 = _20179;
    vec4 _16871;
    do
    {
        float _17031;
        if (vView.w != 0.0)
        {
            _17031 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _17031 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _17056 = clamp(_20185.xyz, vec3(0.0), vec3(1.0));
            vec3 _16894 = _17056 * clamp(_20185.w, 0.0, 1.0);
            vec3 _17062 = abs(_16894);
            vec3 _17064 = _17062 * vec3(0.077399380505084991455078125);
            vec3 _17069 = pow((_17062 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17057;
            if (_17062.x <= 0.040449999272823333740234375)
            {
                _17057 = _17064.x;
            }
            else
            {
                _17057 = _17069.x;
            }
            float _17058;
            if (_17062.y <= 0.040449999272823333740234375)
            {
                _17058 = _17064.y;
            }
            else
            {
                _17058 = _17069.y;
            }
            float _17059;
            if (_17062.z <= 0.040449999272823333740234375)
            {
                _17059 = _17064.z;
            }
            else
            {
                _17059 = _17069.z;
            }
            vec3 _17104 = abs(_17056);
            vec3 _17106 = _17104 * vec3(0.077399380505084991455078125);
            vec3 _17111 = pow((_17104 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17099;
            if (_17104.x <= 0.040449999272823333740234375)
            {
                _17099 = _17106.x;
            }
            else
            {
                _17099 = _17111.x;
            }
            float _17100;
            if (_17104.y <= 0.040449999272823333740234375)
            {
                _17100 = _17106.y;
            }
            else
            {
                _17100 = _17111.y;
            }
            float _17101;
            if (_17104.z <= 0.040449999272823333740234375)
            {
                _17101 = _17106.z;
            }
            else
            {
                _17101 = _17111.z;
            }
            _16871 = vec4(min((vec3(ivec3(sign(_16894))) * vec3(_17057, _17058, _17059)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_17056))) * vec3(_17099, _17100, _17101)) * _17031, 1.0);
            break;
        }
        vec3 _17143 = clamp(_20185.xyz, vec3(0.0), vec3(1.0));
        vec3 _17149 = abs(_17143);
        vec3 _17151 = _17149 * vec3(0.077399380505084991455078125);
        vec3 _17156 = pow((_17149 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _17144;
        if (_17149.x <= 0.040449999272823333740234375)
        {
            _17144 = _17151.x;
        }
        else
        {
            _17144 = _17156.x;
        }
        float _17145;
        if (_17149.y <= 0.040449999272823333740234375)
        {
            _17145 = _17151.y;
        }
        else
        {
            _17145 = _17156.y;
        }
        float _17146;
        if (_17149.z <= 0.040449999272823333740234375)
        {
            _17146 = _17151.z;
        }
        else
        {
            _17146 = _17156.z;
        }
        vec3 _17185 = vec3(ivec3(sign(_17143))) * vec3(_17144, _17145, _17146);
        vec3 _16872;
        vec3 _16873;
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _17188 = clamp(_20186.xyz, vec3(0.0), vec3(1.0));
            vec3 _17194 = abs(_17188);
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
            vec3 _17230 = vec3(ivec3(sign(_17188))) * vec3(_17189, _17190, _17191);
            vec3 _16923 = normalize(-vView.xyz);
            float _16927 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _16874 = vec3(0.0);
            vec3 _16875 = vec3(0.0);
            float _16876 = 1.0;
            int _16877 = 0;
            vec3 _17233 = clamp(_20187.xyz, vec3(0.0), vec3(1.0));
            vec3 _17239 = abs(_17233);
            vec3 _17241 = _17239 * vec3(0.077399380505084991455078125);
            vec3 _17246 = pow((_17239 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17234;
            if (_17239.x <= 0.040449999272823333740234375)
            {
                _17234 = _17241.x;
            }
            else
            {
                _17234 = _17246.x;
            }
            float _17235;
            if (_17239.y <= 0.040449999272823333740234375)
            {
                _17235 = _17241.y;
            }
            else
            {
                _17235 = _17246.y;
            }
            float _17236;
            if (_17239.z <= 0.040449999272823333740234375)
            {
                _17236 = _17241.z;
            }
            else
            {
                _17236 = _17246.z;
            }
            vec3 _17275 = vec3(ivec3(sign(_17233))) * vec3(_17234, _17235, _17236);
            float _16878;
            float _17290;
            bool _17294;
            float _17295;
            float _17445;
            bool _17446;
            float _17475;
            bool _17488;
            bool _17490;
            float _17491;
            float _17583;
            bool _17602;
            int _17603;
            float _17604;
            float _17689;
            bool _17690;
            float _17734;
            bool _17735;
            float _17764;
            bool _17805;
            int _17806;
            float _17807;
            float _17892;
            bool _17893;
            float _17937;
            bool _17938;
            float _17967;
            float _18009;
            float _18026;
            bool _18027;
            float _18127;
            float _18149;
            float _18171;
            float _18193;
            float _18215;
            vec4 _18236;
            vec4 _18237;
            vec4 _18238;
            vec4 _18239;
            float _18438;
            float _18512;
            float _18534;
            float _18556;
            float _18573;
            bool _18574;
            float _18674;
            float _18696;
            float _18718;
            float _18740;
            float _18762;
            vec4 _18783;
            vec4 _18784;
            vec4 _18785;
            vec4 _18786;
            float _18985;
            float _19059;
            float _19081;
            float _19103;
            float _19104;
            vec3 _19105;
            vec2 _19321;
            float _19322;
            int _19323;
            float _19324;
            float _19325;
            vec2 _19348;
            float _19349;
            int _19350;
            float _19351;
            float _19352;
            vec4 _20198;
            float _20199;
            float _20200;
            vec4 _20219;
            float _20220;
            float _20221;
            for (;;)
            {
                if (!(_16877 < 10))
                {
                    break;
                }
                if (_16877 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_16877].shadow.x > 0.5)
                {
                    do
                    {
                        int _17303 = int(SceneLights_1.gObjectLights.data[_16877].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_16877].shadow.y <= 0.0)
                        {
                            _17290 = 1.0;
                            break;
                        }
                        float _17293 = 0.0;
                        if (_17303 == 16)
                        {
                            _17487 = false;
                            do
                            {
                                int _17499 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _17293 = 0.0;
                                int _17489 = 0;
                                for (;;)
                                {
                                    bool _17507_ladder_break = false;
                                    do
                                    {
                                        if (!(_17489 < 4))
                                        {
                                            _17507_ladder_break = true;
                                            break;
                                        }
                                        if (_17489 >= _17499)
                                        {
                                            _17507_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _17583 = length(vView.xyz - DeferredShadows_1.gCascadeCenter.data[_17489].xyz);
                                        }
                                        else
                                        {
                                            _17583 = vView.z;
                                        }
                                        if (_17583 > DeferredShadows_1.gCascadeSplit[_17489])
                                        {
                                            _17490 = true;
                                        }
                                        else
                                        {
                                            int _17611 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _17690 = true;
                                                }
                                                else
                                                {
                                                    _17690 = DeferredShadows_1.gCascadeTexel[_17489] <= 0.0;
                                                }
                                                if (_17690)
                                                {
                                                    _17689 = 1.0;
                                                    break;
                                                }
                                                _17689 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_17489]);
                                                break;
                                            } while(false);
                                            if (_17611 >= 3)
                                            {
                                                _17602 = _17611 <= 5;
                                            }
                                            else
                                            {
                                                _17602 = false;
                                            }
                                            if (_17602)
                                            {
                                                _17603 = clamp(int(floor((((float(3 + (2 * (_17611 - 3))) * _17689) - 1.0) * 0.5) + 0.5)), 1, _17611 + (-2)) + 2;
                                                _17604 = 1.0;
                                            }
                                            else
                                            {
                                                _17603 = _17611;
                                                _17604 = _17689;
                                            }
                                            do
                                            {
                                                if (_17603 == 1)
                                                {
                                                    _17734 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_17603 == 2)
                                                {
                                                    _17735 = true;
                                                }
                                                else
                                                {
                                                    _17735 = _17603 == 6;
                                                }
                                                if (_17735)
                                                {
                                                    _17734 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_17603 >= 3)
                                                {
                                                    _17735 = _17603 <= 5;
                                                }
                                                else
                                                {
                                                    _17735 = false;
                                                }
                                                if (_17735)
                                                {
                                                    _17734 = float(_17603 - 3) + 1.5;
                                                    break;
                                                }
                                                _17734 = 0.0;
                                                break;
                                            } while(false);
                                            float _17627 = _17604;
                                            float _17628 = _17734 * _17627;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _17764 = max(1.0, _17628);
                                            }
                                            else
                                            {
                                                _17764 = 1.0;
                                            }
                                            vec3 _17636 = vView.xyz + (_5346 * ((SceneLights_1.gObjectLights.data[_16877].shadow.z * _17764) * DeferredShadows_1.gCascadeTexel[_17489]));
                                            int _17778 = _17489 * 4;
                                            vec3 _17804 = (((DeferredShadows_1.gCascadeMatrix.data[_17778].xyz * _17636.x) + (DeferredShadows_1.gCascadeMatrix.data[_17778 + 1].xyz * _17636.y)) + (DeferredShadows_1.gCascadeMatrix.data[_17778 + 2].xyz * _17636.z)) + DeferredShadows_1.gCascadeMatrix.data[_17778 + 3].xyz;
                                            float _17642 = (_17628 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _17643 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _17645 = 1.0 - _17643;
                                            float _17648 = _17804.z;
                                            _20198 = vec4(_17643, _17643, _17645, _17645);
                                            _20199 = float(_17489);
                                            _20200 = _17648;
                                            _19321 = _17804.xy;
                                            _19322 = DeferredShadows_1.gCascadeParams.z * _17604;
                                            _19323 = _17603;
                                            _19324 = DeferredShadows_1.gCascadePcf.y;
                                            if (_17648 >= 1.0)
                                            {
                                                _17604 = 1.0;
                                            }
                                            else
                                            {
                                                _17604 = -1.0;
                                            }
                                            _19325 = _17604;
                                            float _17666 = _17804.x;
                                            if (_17666 < _17642)
                                            {
                                                _17602 = true;
                                            }
                                            else
                                            {
                                                _17602 = _17804.y < _17642;
                                            }
                                            if (_17602)
                                            {
                                                _17602 = true;
                                            }
                                            else
                                            {
                                                _17602 = _17666 > (1.0 - _17642);
                                            }
                                            if (_17602)
                                            {
                                                _17602 = true;
                                            }
                                            else
                                            {
                                                _17602 = _17804.y > (1.0 - _17642);
                                            }
                                            _17490 = !(!_17602);
                                        }
                                        if (_17490)
                                        {
                                            break;
                                        }
                                        _20219 = _20198;
                                        _20220 = _20199;
                                        _20221 = _20200;
                                        _19348 = _19321;
                                        _19349 = _19322;
                                        _19350 = _19323;
                                        _19351 = _19324;
                                        _19352 = _19325;
                                        if (_17489 > 0)
                                        {
                                            _17491 = DeferredShadows_1.gCascadeSplit[_17489 - 1];
                                        }
                                        else
                                        {
                                            _17491 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _17548 = (DeferredShadows_1.gCascadeSplit[_17489] - _17491) * DeferredShadows_1.gCascadeParams.y;
                                        if (_17548 > 0.0)
                                        {
                                            _17491 = clamp((_17583 - (DeferredShadows_1.gCascadeSplit[_17489] - _17548)) / _17548, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _17491 = 0.0;
                                        }
                                        _17293 = _17491;
                                        if (_17491 > 0.0)
                                        {
                                            if ((_17489 + 1) >= _17499)
                                            {
                                                _19352 = 1.0;
                                            }
                                            else
                                            {
                                                int _17565 = _17489 + 1;
                                                int _17814 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _17893 = true;
                                                    }
                                                    else
                                                    {
                                                        _17893 = DeferredShadows_1.gCascadeTexel[_17565] <= 0.0;
                                                    }
                                                    if (_17893)
                                                    {
                                                        _17892 = 1.0;
                                                        break;
                                                    }
                                                    _17892 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_17565]);
                                                    break;
                                                } while(false);
                                                if (_17814 >= 3)
                                                {
                                                    _17805 = _17814 <= 5;
                                                }
                                                else
                                                {
                                                    _17805 = false;
                                                }
                                                if (_17805)
                                                {
                                                    _17806 = clamp(int(floor((((float(3 + (2 * (_17814 - 3))) * _17892) - 1.0) * 0.5) + 0.5)), 1, _17814 + (-2)) + 2;
                                                    _17807 = 1.0;
                                                }
                                                else
                                                {
                                                    _17806 = _17814;
                                                    _17807 = _17892;
                                                }
                                                do
                                                {
                                                    if (_17806 == 1)
                                                    {
                                                        _17937 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_17806 == 2)
                                                    {
                                                        _17938 = true;
                                                    }
                                                    else
                                                    {
                                                        _17938 = _17806 == 6;
                                                    }
                                                    if (_17938)
                                                    {
                                                        _17937 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_17806 >= 3)
                                                    {
                                                        _17938 = _17806 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _17938 = false;
                                                    }
                                                    if (_17938)
                                                    {
                                                        _17937 = float(_17806 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _17937 = 0.0;
                                                    break;
                                                } while(false);
                                                float _17830 = _17807;
                                                float _17831 = _17937 * _17830;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _17967 = max(1.0, _17831);
                                                }
                                                else
                                                {
                                                    _17967 = 1.0;
                                                }
                                                vec3 _17839 = vView.xyz + (_5346 * ((SceneLights_1.gObjectLights.data[_16877].shadow.z * _17967) * DeferredShadows_1.gCascadeTexel[_17565]));
                                                int _17981 = _17565 * 4;
                                                vec3 _18007 = (((DeferredShadows_1.gCascadeMatrix.data[_17981].xyz * _17839.x) + (DeferredShadows_1.gCascadeMatrix.data[_17981 + 1].xyz * _17839.y)) + (DeferredShadows_1.gCascadeMatrix.data[_17981 + 2].xyz * _17839.z)) + DeferredShadows_1.gCascadeMatrix.data[_17981 + 3].xyz;
                                                float _17845 = (_17831 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _17846 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _17848 = 1.0 - _17846;
                                                float _17851 = _18007.z;
                                                _20219 = vec4(_17846, _17846, _17848, _17848);
                                                _20220 = float(_17565);
                                                _20221 = _17851;
                                                _19348 = _18007.xy;
                                                _19349 = DeferredShadows_1.gCascadeParams.z * _17807;
                                                _19350 = _17806;
                                                _19351 = DeferredShadows_1.gCascadePcf.y;
                                                if (_17851 >= 1.0)
                                                {
                                                    _17807 = 1.0;
                                                }
                                                else
                                                {
                                                    _17807 = -1.0;
                                                }
                                                _19352 = _17807;
                                                float _17869 = _18007.x;
                                                if (_17869 < _17845)
                                                {
                                                    _17805 = true;
                                                }
                                                else
                                                {
                                                    _17805 = _18007.y < _17845;
                                                }
                                                if (_17805)
                                                {
                                                    _17805 = true;
                                                }
                                                else
                                                {
                                                    _17805 = _17869 > (1.0 - _17845);
                                                }
                                                if (_17805)
                                                {
                                                    _17805 = true;
                                                }
                                                else
                                                {
                                                    _17805 = _18007.y > (1.0 - _17845);
                                                }
                                                if (!(!_17805))
                                                {
                                                    _17293 = 0.0;
                                                }
                                            }
                                        }
                                        _17487 = true;
                                        _17488 = true;
                                        _17507_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_17507_ladder_break)
                                    {
                                        break;
                                    }
                                    _17489++;
                                    continue;
                                }
                                if (_17487)
                                {
                                    break;
                                }
                                _17487 = true;
                                _17488 = false;
                                break;
                            } while(false);
                            if (!_17488)
                            {
                                _17290 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_17303 < 0)
                            {
                                _17294 = true;
                            }
                            else
                            {
                                _17294 = _17303 >= 16;
                            }
                            if (_17294)
                            {
                                _17290 = 1.0;
                                break;
                            }
                            int _17322 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_17322 == 1)
                                {
                                    _17445 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_17322 == 2)
                                {
                                    _17446 = true;
                                }
                                else
                                {
                                    _17446 = _17322 == 6;
                                }
                                if (_17446)
                                {
                                    _17445 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_17322 >= 3)
                                {
                                    _17446 = _17322 <= 5;
                                }
                                else
                                {
                                    _17446 = false;
                                }
                                if (_17446)
                                {
                                    _17445 = float(_17322 - 3) + 1.5;
                                    break;
                                }
                                _17445 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _17475 = max(1.0, _17445);
                            }
                            else
                            {
                                _17475 = 1.0;
                            }
                            vec3 _17335 = vView.xyz + (_5346 * ((SceneLights_1.gObjectLights.data[_16877].shadow.z * _17475) * length(SceneLights_1.gObjectLights.data[_16877].position.xyz - vView.xyz)));
                            int _17336 = _17303 * 4;
                            vec4 _17358 = (((DeferredShadows_1.gShadowMatrix.data[_17336] * _17335.x) + (DeferredShadows_1.gShadowMatrix.data[_17336 + 1] * _17335.y)) + (DeferredShadows_1.gShadowMatrix.data[_17336 + 2] * _17335.z)) + DeferredShadows_1.gShadowMatrix.data[_17336 + 3];
                            float _17359 = _17358.w;
                            if (_17359 <= 0.0)
                            {
                                _17290 = 1.0;
                                break;
                            }
                            vec3 _17365 = _17358.xyz / vec3(_17359);
                            float _17370 = _17365.z;
                            if (_17370 >= 1.0)
                            {
                                _17294 = true;
                            }
                            else
                            {
                                _17294 = _17365.x < DeferredShadows_1.gShadowRect.data[_17303].x;
                            }
                            if (_17294)
                            {
                                _17294 = true;
                            }
                            else
                            {
                                _17294 = _17365.y < DeferredShadows_1.gShadowRect.data[_17303].y;
                            }
                            if (_17294)
                            {
                                _17294 = true;
                            }
                            else
                            {
                                _17294 = _17365.x > DeferredShadows_1.gShadowRect.data[_17303].z;
                            }
                            if (_17294)
                            {
                                _17294 = true;
                            }
                            else
                            {
                                _17294 = _17365.y > DeferredShadows_1.gShadowRect.data[_17303].w;
                            }
                            if (_17294)
                            {
                                _17290 = 1.0;
                                break;
                            }
                            float _17404 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _17412 = vec4(DeferredShadows_1.gShadowRect.data[_17303].xy + vec2(_17404), DeferredShadows_1.gShadowRect.data[_17303].zw - vec2(_17404));
                            _20198 = _17412;
                            _20199 = -1.0;
                            _20200 = _17370;
                            vec2 _17415 = _17365.xy;
                            _19321 = _17415;
                            _19322 = DeferredShadows_1.gShadowParams.x;
                            _19323 = _17322;
                            _19324 = DeferredShadows_1.gShadowParams.z;
                            _19325 = -1.0;
                            _20219 = _17412;
                            _20220 = -1.0;
                            _20221 = _17370;
                            _19348 = _17415;
                            _19349 = DeferredShadows_1.gShadowParams.x;
                            _19350 = _17322;
                            _19351 = DeferredShadows_1.gShadowParams.z;
                            _19352 = -1.0;
                        }
                        do
                        {
                            if (_19325 >= 0.0)
                            {
                                _18009 = _19325;
                                break;
                            }
                            do
                            {
                                if (_19323 == 1)
                                {
                                    float _18036 = _19324 * _19322;
                                    float _18037 = _18036 * 0.5;
                                    float _18038 = _18036 * (-0.5);
                                    do
                                    {
                                        vec2 _18134 = clamp(_19321 + vec2(_18038), _20198.xy, _20198.zw);
                                        if (_20199 < 0.0)
                                        {
                                            _18127 = texture(tex8, vec3(_18134, _20200));
                                            break;
                                        }
                                        _18127 = texture(tex9, vec4(vec3(_18134, _20199), _20200));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18156 = clamp(_19321 + vec2(_18037, _18038), _20198.xy, _20198.zw);
                                        if (_20199 < 0.0)
                                        {
                                            _18149 = texture(tex8, vec3(_18156, _20200));
                                            break;
                                        }
                                        _18149 = texture(tex9, vec4(vec3(_18156, _20199), _20200));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18178 = clamp(_19321 + vec2(_18038, _18037), _20198.xy, _20198.zw);
                                        if (_20199 < 0.0)
                                        {
                                            _18171 = texture(tex8, vec3(_18178, _20200));
                                            break;
                                        }
                                        _18171 = texture(tex9, vec4(vec3(_18178, _20199), _20200));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18200 = clamp(_19321 + vec2(_18037), _20198.xy, _20198.zw);
                                        if (_20199 < 0.0)
                                        {
                                            _18193 = texture(tex8, vec3(_18200, _20200));
                                            break;
                                        }
                                        _18193 = texture(tex9, vec4(vec3(_18200, _20199), _20200));
                                        break;
                                    } while(false);
                                    _18026 = (((_18127 + _18149) + _18171) + _18193) * 0.25;
                                    break;
                                }
                                if (_19323 == 2)
                                {
                                    int _18028 = -1;
                                    float _18029 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_18028 <= 1))
                                        {
                                            break;
                                        }
                                        int _18030 = -1;
                                        for (;;)
                                        {
                                            if (!(_18030 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _18222 = clamp(_19321 + (vec2(float(_18030), float(_18028)) * (_19324 * _19322)), _20198.xy, _20198.zw);
                                                if (_20199 < 0.0)
                                                {
                                                    _18215 = texture(tex8, vec3(_18222, _20200));
                                                    break;
                                                }
                                                _18215 = texture(tex9, vec4(vec3(_18222, _20199), _20200));
                                                break;
                                            } while(false);
                                            _18030++;
                                            _18029 += _18215;
                                            continue;
                                        }
                                        _18028++;
                                        continue;
                                    }
                                    _18026 = _18029 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_19323 >= 3)
                                {
                                    _18027 = _19323 <= 5;
                                }
                                else
                                {
                                    _18027 = false;
                                }
                                if (_18027)
                                {
                                    int _18109 = 3 + (2 * (_19323 - 3));
                                    vec2 _18248 = (_19321 / vec2(_19322)) + vec2(0.5);
                                    vec2 _18249 = floor(_18248);
                                    vec2 _18250 = _18248 - _18249;
                                    vec2 _18253 = (_18249 - vec2(0.5)) * _19322;
                                    float _18254 = _18250.x;
                                    if (_18109 == 3)
                                    {
                                        float _18369 = 2.0 * _18254;
                                        float _18370 = 3.0 - _18369;
                                        float _18371 = 1.0 + _18369;
                                        _18236 = vec4(_18370, _18371, 0.0, 0.0);
                                        _18237 = vec4(((2.0 - _18254) / _18370) - 1.0, (_18254 / _18371) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_18109 == 5)
                                        {
                                            float _18354 = 3.0 * _18254;
                                            float _18355 = 4.0 - _18354;
                                            float _18356 = 1.0 + _18354;
                                            _18236 = vec4(_18355, 7.0, _18356, 0.0);
                                            _18237 = vec4(((3.0 - (2.0 * _18254)) / _18355) - 2.0, (3.0 + _18254) * 0.14285714924335479736328125, (_18254 / _18356) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _18328 = 5.0 * _18254;
                                            float _18329 = _18328 - 6.0;
                                            float _18330 = 11.0 * _18254;
                                            float _18331 = _18330 - 28.0;
                                            float _18333 = (-17.0) - _18330;
                                            float _18335 = (-1.0) - _18328;
                                            _18236 = vec4(_18329, _18331, _18333, _18335);
                                            float _18337 = 4.0 * _18254;
                                            _18237 = vec4(((_18337 - 5.0) / _18329) - 3.0, ((_18337 - 16.0) / _18331) - 1.0, (((-5.0) - (7.0 * _18254)) / _18333) + 1.0, ((-_18254) / _18335) + 3.0);
                                        }
                                    }
                                    float _18256 = _18250.y;
                                    if (_18109 == 3)
                                    {
                                        float _18426 = 2.0 * _18256;
                                        float _18427 = 3.0 - _18426;
                                        float _18428 = 1.0 + _18426;
                                        _18238 = vec4(_18427, _18428, 0.0, 0.0);
                                        _18239 = vec4(((2.0 - _18256) / _18427) - 1.0, (_18256 / _18428) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_18109 == 5)
                                        {
                                            float _18411 = 3.0 * _18256;
                                            float _18412 = 4.0 - _18411;
                                            float _18413 = 1.0 + _18411;
                                            _18238 = vec4(_18412, 7.0, _18413, 0.0);
                                            _18239 = vec4(((3.0 - (2.0 * _18256)) / _18412) - 2.0, (3.0 + _18256) * 0.14285714924335479736328125, (_18256 / _18413) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _18385 = 5.0 * _18256;
                                            float _18386 = _18385 - 6.0;
                                            float _18387 = 11.0 * _18256;
                                            float _18388 = _18387 - 28.0;
                                            float _18390 = (-17.0) - _18387;
                                            float _18392 = (-1.0) - _18385;
                                            _18238 = vec4(_18386, _18388, _18390, _18392);
                                            float _18394 = 4.0 * _18256;
                                            _18239 = vec4(((_18394 - 5.0) / _18386) - 3.0, ((_18394 - 16.0) / _18388) - 1.0, (((-5.0) - (7.0 * _18256)) / _18390) + 1.0, ((-_18256) / _18392) + 3.0);
                                        }
                                    }
                                    int _18259 = (_18109 / 2) + 1;
                                    int _18240 = 0;
                                    float _18241 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_18240 < 4))
                                        {
                                            break;
                                        }
                                        if (_18240 >= _18259)
                                        {
                                            break;
                                        }
                                        int _18242 = 0;
                                        for (;;)
                                        {
                                            if (!(_18242 < 4))
                                            {
                                                break;
                                            }
                                            if (_18242 >= _18259)
                                            {
                                                break;
                                            }
                                            int _18284 = _18242;
                                            do
                                            {
                                                vec2 _18445 = clamp(_18253 + (vec2(_18237[_18284], _18239[_18240]) * _19322), _20198.xy, _20198.zw);
                                                if (_20199 < 0.0)
                                                {
                                                    _18438 = texture(tex8, vec3(_18445, _20200));
                                                    break;
                                                }
                                                _18438 = texture(tex9, vec4(vec3(_18445, _20199), _20200));
                                                break;
                                            } while(false);
                                            _18242++;
                                            _18241 += ((_18236[_18284] * _18238[_18240]) * _18438);
                                            continue;
                                        }
                                        _18240++;
                                        continue;
                                    }
                                    _18026 = _18241 / (dot(_18236, vec4(1.0)) * dot(_18238, vec4(1.0)));
                                    break;
                                }
                                if (_19323 == 6)
                                {
                                    int _18119 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _18120 = _19324 * _19322;
                                    float _18464 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _18459 = 0;
                                    float _18460 = 0.0;
                                    float _18465 = float(_18119);
                                    for (;;)
                                    {
                                        if (!(_18459 < 32))
                                        {
                                            break;
                                        }
                                        if (_18459 >= _18119)
                                        {
                                            break;
                                        }
                                        float _18486 = (float(_18459) * 2.3999631404876708984375) + _18464;
                                        do
                                        {
                                            vec2 _18519 = clamp(_19321 + (vec2(cos(_18486), sin(_18486)) * (sqrt((float(_18459) + 0.5) / _18465) * _18120)), _20198.xy, _20198.zw);
                                            if (_20199 < 0.0)
                                            {
                                                _18512 = texture(tex8, vec3(_18519, _20200));
                                                break;
                                            }
                                            _18512 = texture(tex9, vec4(vec3(_18519, _20199), _20200));
                                            break;
                                        } while(false);
                                        _18459++;
                                        _18460 += _18512;
                                        continue;
                                    }
                                    _18026 = _18460 / _18465;
                                    break;
                                }
                                do
                                {
                                    vec2 _18541 = clamp(_19321, _20198.xy, _20198.zw);
                                    if (_20199 < 0.0)
                                    {
                                        _18534 = texture(tex8, vec3(_18541, _20200));
                                        break;
                                    }
                                    _18534 = texture(tex9, vec4(vec3(_18541, _20199), _20200));
                                    break;
                                } while(false);
                                _18026 = _18534;
                                break;
                            } while(false);
                            _18009 = _18026;
                            break;
                        } while(false);
                        if (_17293 > 0.0)
                        {
                            do
                            {
                                if (_19352 >= 0.0)
                                {
                                    _18556 = _19352;
                                    break;
                                }
                                do
                                {
                                    if (_19350 == 1)
                                    {
                                        float _18583 = _19351 * _19349;
                                        float _18584 = _18583 * 0.5;
                                        float _18585 = _18583 * (-0.5);
                                        do
                                        {
                                            vec2 _18681 = clamp(_19348 + vec2(_18585), _20219.xy, _20219.zw);
                                            if (_20220 < 0.0)
                                            {
                                                _18674 = texture(tex8, vec3(_18681, _20221));
                                                break;
                                            }
                                            _18674 = texture(tex9, vec4(vec3(_18681, _20220), _20221));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _18703 = clamp(_19348 + vec2(_18584, _18585), _20219.xy, _20219.zw);
                                            if (_20220 < 0.0)
                                            {
                                                _18696 = texture(tex8, vec3(_18703, _20221));
                                                break;
                                            }
                                            _18696 = texture(tex9, vec4(vec3(_18703, _20220), _20221));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _18725 = clamp(_19348 + vec2(_18585, _18584), _20219.xy, _20219.zw);
                                            if (_20220 < 0.0)
                                            {
                                                _18718 = texture(tex8, vec3(_18725, _20221));
                                                break;
                                            }
                                            _18718 = texture(tex9, vec4(vec3(_18725, _20220), _20221));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _18747 = clamp(_19348 + vec2(_18584), _20219.xy, _20219.zw);
                                            if (_20220 < 0.0)
                                            {
                                                _18740 = texture(tex8, vec3(_18747, _20221));
                                                break;
                                            }
                                            _18740 = texture(tex9, vec4(vec3(_18747, _20220), _20221));
                                            break;
                                        } while(false);
                                        _18573 = (((_18674 + _18696) + _18718) + _18740) * 0.25;
                                        break;
                                    }
                                    if (_19350 == 2)
                                    {
                                        int _18575 = -1;
                                        float _18576 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_18575 <= 1))
                                            {
                                                break;
                                            }
                                            int _18577 = -1;
                                            for (;;)
                                            {
                                                if (!(_18577 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _18769 = clamp(_19348 + (vec2(float(_18577), float(_18575)) * (_19351 * _19349)), _20219.xy, _20219.zw);
                                                    if (_20220 < 0.0)
                                                    {
                                                        _18762 = texture(tex8, vec3(_18769, _20221));
                                                        break;
                                                    }
                                                    _18762 = texture(tex9, vec4(vec3(_18769, _20220), _20221));
                                                    break;
                                                } while(false);
                                                _18577++;
                                                _18576 += _18762;
                                                continue;
                                            }
                                            _18575++;
                                            continue;
                                        }
                                        _18573 = _18576 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_19350 >= 3)
                                    {
                                        _18574 = _19350 <= 5;
                                    }
                                    else
                                    {
                                        _18574 = false;
                                    }
                                    if (_18574)
                                    {
                                        int _18656 = 3 + (2 * (_19350 - 3));
                                        vec2 _18795 = (_19348 / vec2(_19349)) + vec2(0.5);
                                        vec2 _18796 = floor(_18795);
                                        vec2 _18797 = _18795 - _18796;
                                        vec2 _18800 = (_18796 - vec2(0.5)) * _19349;
                                        float _18801 = _18797.x;
                                        if (_18656 == 3)
                                        {
                                            float _18916 = 2.0 * _18801;
                                            float _18917 = 3.0 - _18916;
                                            float _18918 = 1.0 + _18916;
                                            _18783 = vec4(_18917, _18918, 0.0, 0.0);
                                            _18784 = vec4(((2.0 - _18801) / _18917) - 1.0, (_18801 / _18918) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_18656 == 5)
                                            {
                                                float _18901 = 3.0 * _18801;
                                                float _18902 = 4.0 - _18901;
                                                float _18903 = 1.0 + _18901;
                                                _18783 = vec4(_18902, 7.0, _18903, 0.0);
                                                _18784 = vec4(((3.0 - (2.0 * _18801)) / _18902) - 2.0, (3.0 + _18801) * 0.14285714924335479736328125, (_18801 / _18903) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _18875 = 5.0 * _18801;
                                                float _18876 = _18875 - 6.0;
                                                float _18877 = 11.0 * _18801;
                                                float _18878 = _18877 - 28.0;
                                                float _18880 = (-17.0) - _18877;
                                                float _18882 = (-1.0) - _18875;
                                                _18783 = vec4(_18876, _18878, _18880, _18882);
                                                float _18884 = 4.0 * _18801;
                                                _18784 = vec4(((_18884 - 5.0) / _18876) - 3.0, ((_18884 - 16.0) / _18878) - 1.0, (((-5.0) - (7.0 * _18801)) / _18880) + 1.0, ((-_18801) / _18882) + 3.0);
                                            }
                                        }
                                        float _18803 = _18797.y;
                                        if (_18656 == 3)
                                        {
                                            float _18973 = 2.0 * _18803;
                                            float _18974 = 3.0 - _18973;
                                            float _18975 = 1.0 + _18973;
                                            _18785 = vec4(_18974, _18975, 0.0, 0.0);
                                            _18786 = vec4(((2.0 - _18803) / _18974) - 1.0, (_18803 / _18975) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_18656 == 5)
                                            {
                                                float _18958 = 3.0 * _18803;
                                                float _18959 = 4.0 - _18958;
                                                float _18960 = 1.0 + _18958;
                                                _18785 = vec4(_18959, 7.0, _18960, 0.0);
                                                _18786 = vec4(((3.0 - (2.0 * _18803)) / _18959) - 2.0, (3.0 + _18803) * 0.14285714924335479736328125, (_18803 / _18960) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _18932 = 5.0 * _18803;
                                                float _18933 = _18932 - 6.0;
                                                float _18934 = 11.0 * _18803;
                                                float _18935 = _18934 - 28.0;
                                                float _18937 = (-17.0) - _18934;
                                                float _18939 = (-1.0) - _18932;
                                                _18785 = vec4(_18933, _18935, _18937, _18939);
                                                float _18941 = 4.0 * _18803;
                                                _18786 = vec4(((_18941 - 5.0) / _18933) - 3.0, ((_18941 - 16.0) / _18935) - 1.0, (((-5.0) - (7.0 * _18803)) / _18937) + 1.0, ((-_18803) / _18939) + 3.0);
                                            }
                                        }
                                        int _18806 = (_18656 / 2) + 1;
                                        int _18787 = 0;
                                        float _18788 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_18787 < 4))
                                            {
                                                break;
                                            }
                                            if (_18787 >= _18806)
                                            {
                                                break;
                                            }
                                            int _18789 = 0;
                                            for (;;)
                                            {
                                                if (!(_18789 < 4))
                                                {
                                                    break;
                                                }
                                                if (_18789 >= _18806)
                                                {
                                                    break;
                                                }
                                                int _18831 = _18789;
                                                do
                                                {
                                                    vec2 _18992 = clamp(_18800 + (vec2(_18784[_18831], _18786[_18787]) * _19349), _20219.xy, _20219.zw);
                                                    if (_20220 < 0.0)
                                                    {
                                                        _18985 = texture(tex8, vec3(_18992, _20221));
                                                        break;
                                                    }
                                                    _18985 = texture(tex9, vec4(vec3(_18992, _20220), _20221));
                                                    break;
                                                } while(false);
                                                _18789++;
                                                _18788 += ((_18783[_18831] * _18785[_18787]) * _18985);
                                                continue;
                                            }
                                            _18787++;
                                            continue;
                                        }
                                        _18573 = _18788 / (dot(_18783, vec4(1.0)) * dot(_18785, vec4(1.0)));
                                        break;
                                    }
                                    if (_19350 == 6)
                                    {
                                        int _18666 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _18667 = _19351 * _19349;
                                        float _19011 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _19006 = 0;
                                        float _19007 = 0.0;
                                        float _19012 = float(_18666);
                                        for (;;)
                                        {
                                            if (!(_19006 < 32))
                                            {
                                                break;
                                            }
                                            if (_19006 >= _18666)
                                            {
                                                break;
                                            }
                                            float _19033 = (float(_19006) * 2.3999631404876708984375) + _19011;
                                            do
                                            {
                                                vec2 _19066 = clamp(_19348 + (vec2(cos(_19033), sin(_19033)) * (sqrt((float(_19006) + 0.5) / _19012) * _18667)), _20219.xy, _20219.zw);
                                                if (_20220 < 0.0)
                                                {
                                                    _19059 = texture(tex8, vec3(_19066, _20221));
                                                    break;
                                                }
                                                _19059 = texture(tex9, vec4(vec3(_19066, _20220), _20221));
                                                break;
                                            } while(false);
                                            _19006++;
                                            _19007 += _19059;
                                            continue;
                                        }
                                        _18573 = _19007 / _19012;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _19088 = clamp(_19348, _20219.xy, _20219.zw);
                                        if (_20220 < 0.0)
                                        {
                                            _19081 = texture(tex8, vec3(_19088, _20221));
                                            break;
                                        }
                                        _19081 = texture(tex9, vec4(vec3(_19088, _20220), _20221));
                                        break;
                                    } while(false);
                                    _18573 = _19081;
                                    break;
                                } while(false);
                                _18556 = _18573;
                                break;
                            } while(false);
                            _17295 = mix(_18009, _18556, _17293);
                        }
                        else
                        {
                            _17295 = _18009;
                        }
                        _17290 = mix(1.0, _17295, SceneLights_1.gObjectLights.data[_16877].shadow.y);
                        break;
                    } while(false);
                    _16878 = _17290;
                }
                else
                {
                    _16878 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_16877].shadow.x + 0.5) - 1) == 16)
                {
                    _16876 = _16878;
                }
                do
                {
                    int _19110 = int(SceneLights_1.gObjectLights.data[_16877].color.w);
                    if (_19110 == 3)
                    {
                        _19105 = -SceneLights_1.gObjectLights.data[_16877].direction.xyz;
                        _19103 = 0.0;
                        _19104 = 1.0;
                    }
                    else
                    {
                        vec3 _19115 = SceneLights_1.gObjectLights.data[_16877].position.xyz - vView.xyz;
                        float _19117 = max(length(_19115), 9.9999999747524270787835121154785e-07);
                        if (_19117 >= SceneLights_1.gObjectLights.data[_16877].position.w)
                        {
                            break;
                        }
                        vec3 _19123 = _19115 / vec3(_19117);
                        float _19124 = _19117 / SceneLights_1.gObjectLights.data[_16877].position.w;
                        float _19129 = clamp(1.0 - (((_19124 * _19124) * _19124) * _19124), 0.0, 1.0);
                        float _19141 = (_19129 * _19129) / max((SceneLights_1.gObjectLights.data[_16877].attenuation.x + (SceneLights_1.gObjectLights.data[_16877].attenuation.y * _19117)) + ((SceneLights_1.gObjectLights.data[_16877].attenuation.z * _19117) * _19117), 9.9999999747524270787835121154785e-07);
                        if (_19110 == 2)
                        {
                            float _19183 = dot(-_19123, SceneLights_1.gObjectLights.data[_16877].direction.xyz);
                            if (_19183 <= SceneLights_1.gObjectLights.data[_16877].spot.y)
                            {
                                break;
                            }
                            if (_19183 < SceneLights_1.gObjectLights.data[_16877].spot.x)
                            {
                                _19104 = _19141 * pow(max((_19183 - SceneLights_1.gObjectLights.data[_16877].spot.y) / max(SceneLights_1.gObjectLights.data[_16877].spot.x - SceneLights_1.gObjectLights.data[_16877].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_16877].direction.w);
                            }
                            else
                            {
                                _19104 = _19141;
                            }
                            _19103 = 0.0;
                        }
                        else
                        {
                            if (_19110 == 4)
                            {
                                vec3 _19148 = -_19115;
                                float _19151 = dot(_19148, SceneLights_1.gObjectLights.data[_16877].direction.xyz);
                                if (_19151 <= SceneLights_1.gObjectLights.data[_16877].attenuation.w)
                                {
                                    break;
                                }
                                float _19163 = sqrt(SceneLights_1.gObjectLights.data[_16877].attenuation.w * 0.5);
                                if (_19163 > 0.0)
                                {
                                    _19103 = smoothstep(SceneLights_1.gObjectLights.data[_16877].attenuation.w, SceneLights_1.gObjectLights.data[_16877].attenuation.w + _19163, _19151);
                                }
                                else
                                {
                                    _19103 = 1.0;
                                }
                                float _19171 = dot(_19148, cross(SceneLights_1.gObjectLights.data[_16877].direction.xyz, SceneLights_1.gObjectLights.data[_16877].up.xyz) * SceneLights_1.gObjectLights.data[_16877].up.w) / _19151;
                                float _19173 = dot(_19148, SceneLights_1.gObjectLights.data[_16877].up.xyz) / _19151;
                                float _19254 = SceneLights_1.gObjectLights.data[_16877].beam.y + (SceneLights_1.gObjectLights.data[_16877].beam.w * clamp(_19171 / SceneLights_1.gObjectLights.data[_16877].shape.z, 0.0, 1.0));
                                float _19271 = SceneLights_1.gObjectLights.data[_16877].spot.y / max(abs(_19173 - SceneLights_1.gObjectLights.data[_16877].spot.x), SceneLights_1.gObjectLights.data[_16877].spot.y);
                                float _19175 = _19103;
                                _19103 = max(0.0, SceneLights_1.gObjectLights.data[_16877].direction.w);
                                _19104 = _19141 * (((((1.0 - smoothstep(SceneLights_1.gObjectLights.data[_16877].shape.x, SceneLights_1.gObjectLights.data[_16877].beam.x, abs(_19171))) * (1.0 - smoothstep(_19254 - SceneLights_1.gObjectLights.data[_16877].spot.w, _19254 + SceneLights_1.gObjectLights.data[_16877].spot.w, _19173))) * (1.0 - smoothstep(SceneLights_1.gObjectLights.data[_16877].shape.y, SceneLights_1.gObjectLights.data[_16877].beam.z, -_19173))) * mix(SceneLights_1.gObjectLights.data[_16877].shape.w, 1.0, _19271 * _19271)) * _19175);
                            }
                            else
                            {
                                _19103 = 0.0;
                                _19104 = _19141;
                            }
                        }
                        _19105 = _19123;
                    }
                    float _19209 = _19104 * _16878;
                    float _19211 = dot(_5346, _19105);
                    float _19216 = (_19211 + _19103) / (1.0 + _19103);
                    if (_19216 <= 0.0)
                    {
                        break;
                    }
                    _16874 += ((SceneLights_1.gObjectLights.data[_16877].color.xyz * _19216) * _19209);
                    if (_19211 <= 0.0)
                    {
                        break;
                    }
                    _16875 += ((SceneLights_1.gObjectLights.data[_16877].color.xyz * pow(max(dot(_5346, normalize(_19105 + _16923)), 0.0), _16927)) * _19209);
                    break;
                } while(false);
                _16877++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _16878 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _16878 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _16872 = max(_17275 - (_17230 * ((1.0 - _16876) * SceneLights_1.gLateParams.y)), vec3(0.0));
                _16873 = _20188 * (1.0 - ((1.0 - _16876) * SceneLights_1.gLateParams.y));
            }
            else
            {
                _16872 = _17275;
                _16873 = _20188;
            }
            _16872 = (_16872 + (max(_17185 - _17230, vec3(0.0)) * min(_16874, vec3(1.0)))) + min(_16875 * _16878, vec3(1.0));
        }
        else
        {
            _16873 = _20188;
            _16872 = _17185;
        }
        vec3 _19283 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _19285 = _19283 * vec3(0.077399380505084991455078125);
        vec3 _19290 = pow((_19283 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _19278;
        if (_19283.x <= 0.040449999272823333740234375)
        {
            _19278 = _19285.x;
        }
        else
        {
            _19278 = _19290.x;
        }
        float _19279;
        if (_19283.y <= 0.040449999272823333740234375)
        {
            _19279 = _19285.y;
        }
        else
        {
            _19279 = _19290.y;
        }
        float _19280;
        if (_19283.z <= 0.040449999272823333740234375)
        {
            _19280 = _19285.z;
        }
        else
        {
            _19280 = _19290.z;
        }
        _16871 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_19278, _19279, _19280), _16872 + _16873, vec3(_17031)), _20185.w);
        break;
    } while(false);
    rhi_FragColor = _16871;
}

