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
    bool _17804 = false;
    bool _14416 = false;
    bool _14209 = false;
    bool _13504 = false;
    bool _11687 = false;
    bool _11480 = false;
    bool _10775 = false;
    bool _8958 = false;
    bool _8751 = false;
    bool _8046 = false;
    vec3 _5453 = dFdx(vView.xyz);
    vec3 _5456 = dFdy(vView.xyz);
    vec3 _5428 = normalize(cross(_5453, _5456));
    vec3 _5422;
    if (dot(_5428, vView.xyz) > 0.0)
    {
        _5422 = -_5428;
    }
    else
    {
        _5422 = _5428;
    }
    float _5435 = length(vNormal.xyz);
    if (_5435 > 9.9999999747524270787835121154785e-07)
    {
        _5422 = vNormal.xyz / vec3(_5435);
    }
    else
    {
        _5422 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_5422, _5422) < (-0.89999997615814208984375))
    {
        _5422 = -_5422;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _5458;
    do
    {
        int _5459;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _5459 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _5459 = -1;
        }
        bool _5460;
        if (_5459 >= 0)
        {
            _5460 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _5460 = false;
        }
        if (_5460)
        {
            float _5494 = (SceneMaterial_1.gMatParams.z * float(_5459)) * 0.0039215688593685626983642578125;
            float _5461;
            if (_5494 > 0.9900000095367431640625)
            {
                _5461 = 1.0;
            }
            else
            {
                _5461 = _5494;
            }
            _5458 = _5461;
            break;
        }
        _5458 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _5458);
    bool _5523 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    vec3 _5730 = dFdx(vView.xyz);
    vec3 _5733 = dFdy(vView.xyz);
    vec3 _5528 = cross(_5730, _5733);
    bool _5529 = STAGES > 0;
    vec4 _5506;
    if (_5529)
    {
        if (S0_TEX != 0)
        {
            vec2 _5734;
            if (S0_UV == 1)
            {
                _5734 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _5734 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _5734 = vUv3;
                    }
                    else
                    {
                        _5734 = vUv0;
                    }
                }
            }
            _5506 = texture(tex0, _5734);
        }
        else
        {
            _5506 = vec4(1.0);
        }
    }
    else
    {
        _5506 = vec4(1.0);
    }
    bool _5541 = STAGES > 1;
    vec4 _5507;
    vec2 _5508;
    if (_5541)
    {
        if (S1_TEX != 0)
        {
            vec2 _5754;
            if (S1_UV == 1)
            {
                _5754 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _5754 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _5754 = vUv3;
                    }
                    else
                    {
                        _5754 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _5774;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _5793 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _5796 = cos(_5793) * SceneMaterial_1.gStageBump.data[0].x;
                        float _5798 = sin(_5793) * SceneMaterial_1.gStageBump.data[0].x;
                        _5774 = vec4(_5796, _5798, -_5798, _5796);
                    }
                    else
                    {
                        _5774 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _5810 = ((_5506.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5812 = _5810.x;
                    float _5815 = _5810.y;
                    _5508 = _5754 + vec2((_5774.x * _5812) + (_5774.z * _5815), (_5774.y * _5812) + (_5774.w * _5815));
                }
                else
                {
                    _5508 = _5754;
                }
            }
            else
            {
                _5508 = _5754;
            }
            _5507 = texture(tex1, _5508);
        }
        else
        {
            _5507 = vec4(1.0);
        }
    }
    else
    {
        _5507 = vec4(1.0);
    }
    bool _5566 = STAGES > 2;
    vec4 _5509;
    if (_5566)
    {
        if (S2_TEX != 0)
        {
            vec2 _5824;
            if (S2_UV == 1)
            {
                _5824 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _5824 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _5824 = vUv3;
                    }
                    else
                    {
                        _5824 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _5844;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _5863 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _5866 = cos(_5863) * SceneMaterial_1.gStageBump.data[1].x;
                        float _5868 = sin(_5863) * SceneMaterial_1.gStageBump.data[1].x;
                        _5844 = vec4(_5866, _5868, -_5868, _5866);
                    }
                    else
                    {
                        _5844 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _5880 = ((_5507.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5882 = _5880.x;
                    float _5885 = _5880.y;
                    _5508 = _5824 + vec2((_5844.x * _5882) + (_5844.z * _5885), (_5844.y * _5882) + (_5844.w * _5885));
                }
                else
                {
                    _5508 = _5824;
                }
            }
            else
            {
                _5508 = _5824;
            }
            _5509 = texture(tex2, _5508);
        }
        else
        {
            _5509 = vec4(1.0);
        }
    }
    else
    {
        _5509 = vec4(1.0);
    }
    bool _5591 = STAGES > 3;
    vec4 _5510;
    if (_5591)
    {
        if (S3_TEX != 0)
        {
            vec2 _5894;
            if (S3_UV == 1)
            {
                _5894 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _5894 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _5894 = vUv3;
                    }
                    else
                    {
                        _5894 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _5914;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _5933 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _5936 = cos(_5933) * SceneMaterial_1.gStageBump.data[2].x;
                        float _5938 = sin(_5933) * SceneMaterial_1.gStageBump.data[2].x;
                        _5914 = vec4(_5936, _5938, -_5938, _5936);
                    }
                    else
                    {
                        _5914 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _5950 = ((_5509.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5952 = _5950.x;
                    float _5955 = _5950.y;
                    _5508 = _5894 + vec2((_5914.x * _5952) + (_5914.z * _5955), (_5914.y * _5952) + (_5914.w * _5955));
                }
                else
                {
                    _5508 = _5894;
                }
            }
            else
            {
                _5508 = _5894;
            }
            _5510 = texture(tex3, _5508);
        }
        else
        {
            _5510 = vec4(1.0);
        }
    }
    else
    {
        _5510 = vec4(1.0);
    }
    if (_5529)
    {
        if (S0_TEX == 2)
        {
            if (_5506.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5541)
    {
        if (S1_TEX == 2)
        {
            if (_5507.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5566)
    {
        if (S2_TEX == 2)
        {
            if (_5509.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5591)
    {
        if (S3_TEX == 2)
        {
            if (_5510.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _5511;
    if (_5523)
    {
        _5511 = S0_COLOR_OP != 22;
    }
    else
    {
        _5511 = false;
    }
    vec4 _5964;
    if (_5511)
    {
        vec3 _6013 = clamp(_5506.xyz, vec3(0.0), vec3(1.0));
        vec3 _5981 = _6013 * 12.9200000762939453125;
        vec3 _5985 = (pow(_6013, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _5975;
        if (_6013.x <= 0.003130800090730190277099609375)
        {
            _5975 = _5981.x;
        }
        else
        {
            _5975 = _5985.x;
        }
        float _5976;
        if (_6013.y <= 0.003130800090730190277099609375)
        {
            _5976 = _5981.y;
        }
        else
        {
            _5976 = _5985.y;
        }
        float _5977;
        if (_6013.z <= 0.003130800090730190277099609375)
        {
            _5977 = _5981.z;
        }
        else
        {
            _5977 = _5985.z;
        }
        _5964 = vec4(vec3(_5975, _5976, _5977), _5506.w);
    }
    else
    {
        _5964 = _5506;
    }
    bool _6014;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6014 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _6014 = false;
    }
    vec4 _6015;
    if (_6014)
    {
        _6015 = vec4(0.0, 0.0, 0.0, _5964.w);
    }
    else
    {
        _6015 = _5964;
    }
    if (_5523)
    {
        _5511 = S1_COLOR_OP != 22;
    }
    else
    {
        _5511 = false;
    }
    vec4 _6042;
    if (_5511)
    {
        vec3 _6091 = clamp(_5507.xyz, vec3(0.0), vec3(1.0));
        vec3 _6059 = _6091 * 12.9200000762939453125;
        vec3 _6063 = (pow(_6091, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6053;
        if (_6091.x <= 0.003130800090730190277099609375)
        {
            _6053 = _6059.x;
        }
        else
        {
            _6053 = _6063.x;
        }
        float _6054;
        if (_6091.y <= 0.003130800090730190277099609375)
        {
            _6054 = _6059.y;
        }
        else
        {
            _6054 = _6063.y;
        }
        float _6055;
        if (_6091.z <= 0.003130800090730190277099609375)
        {
            _6055 = _6059.z;
        }
        else
        {
            _6055 = _6063.z;
        }
        _6042 = vec4(vec3(_6053, _6054, _6055), _5507.w);
    }
    else
    {
        _6042 = _5507;
    }
    bool _6092;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6092 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _6092 = false;
    }
    vec4 _6093;
    if (_6092)
    {
        _6093 = vec4(0.0, 0.0, 0.0, _6042.w);
    }
    else
    {
        _6093 = _6042;
    }
    vec4 _5512 = _6093;
    if (_5523)
    {
        _5511 = S2_COLOR_OP != 22;
    }
    else
    {
        _5511 = false;
    }
    vec4 _6120;
    if (_5511)
    {
        vec3 _6169 = clamp(_5509.xyz, vec3(0.0), vec3(1.0));
        vec3 _6137 = _6169 * 12.9200000762939453125;
        vec3 _6141 = (pow(_6169, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6131;
        if (_6169.x <= 0.003130800090730190277099609375)
        {
            _6131 = _6137.x;
        }
        else
        {
            _6131 = _6141.x;
        }
        float _6132;
        if (_6169.y <= 0.003130800090730190277099609375)
        {
            _6132 = _6137.y;
        }
        else
        {
            _6132 = _6141.y;
        }
        float _6133;
        if (_6169.z <= 0.003130800090730190277099609375)
        {
            _6133 = _6137.z;
        }
        else
        {
            _6133 = _6141.z;
        }
        _6120 = vec4(vec3(_6131, _6132, _6133), _5509.w);
    }
    else
    {
        _6120 = _5509;
    }
    bool _6170;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6170 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _6170 = false;
    }
    vec4 _6171;
    if (_6170)
    {
        _6171 = vec4(0.0, 0.0, 0.0, _6120.w);
    }
    else
    {
        _6171 = _6120;
    }
    vec4 _5513 = _6171;
    vec4 _6198;
    if (_5523)
    {
        vec3 _6247 = clamp(_5510.xyz, vec3(0.0), vec3(1.0));
        vec3 _6215 = _6247 * 12.9200000762939453125;
        vec3 _6219 = (pow(_6247, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6209;
        if (_6247.x <= 0.003130800090730190277099609375)
        {
            _6209 = _6215.x;
        }
        else
        {
            _6209 = _6219.x;
        }
        float _6210;
        if (_6247.y <= 0.003130800090730190277099609375)
        {
            _6210 = _6215.y;
        }
        else
        {
            _6210 = _6219.y;
        }
        float _6211;
        if (_6247.z <= 0.003130800090730190277099609375)
        {
            _6211 = _6215.z;
        }
        else
        {
            _6211 = _6219.z;
        }
        _6198 = vec4(vec3(_6209, _6210, _6211), _5510.w);
    }
    else
    {
        _6198 = _5510;
    }
    bool _6248;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6248 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _6248 = false;
    }
    vec4 _6249;
    if (_6248)
    {
        _6249 = vec4(0.0, 0.0, 0.0, _6198.w);
    }
    else
    {
        _6249 = _6198;
    }
    vec4 _5514 = _6249;
    vec3 _5515 = vec3(0.0);
    do
    {
        if (SceneWater_1.gWaterProbe.w < 0.0)
        {
            break;
        }
        int _6292 = (SceneObject_1.gObjectFlags.x >> 16) & 3;
        vec2 _6277;
        if (S0_COLOR_OP == 22)
        {
            if (S0_TEX != 0)
            {
                vec4 _6360;
                if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                {
                    float _6379 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                    float _6382 = cos(_6379) * SceneMaterial_1.gStageBump.data[0].x;
                    float _6384 = sin(_6379) * SceneMaterial_1.gStageBump.data[0].x;
                    _6360 = vec4(_6382, _6384, -_6384, _6382);
                }
                else
                {
                    _6360 = SceneMaterial_1.gStageBump.data[0];
                }
                vec2 _6396 = ((_5506.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6398 = _6396.x;
                float _6401 = _6396.y;
                _6277 = vec2((_6360.x * _6398) + (_6360.z * _6401), (_6360.y * _6398) + (_6360.w * _6401));
            }
            else
            {
                _6277 = vec2(0.0);
            }
        }
        else
        {
            _6277 = vec2(0.0);
        }
        vec2 _6278;
        if (S1_COLOR_OP == 22)
        {
            if (S1_TEX != 0)
            {
                vec4 _6410;
                if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                {
                    float _6429 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                    float _6432 = cos(_6429) * SceneMaterial_1.gStageBump.data[1].x;
                    float _6434 = sin(_6429) * SceneMaterial_1.gStageBump.data[1].x;
                    _6410 = vec4(_6432, _6434, -_6434, _6432);
                }
                else
                {
                    _6410 = SceneMaterial_1.gStageBump.data[1];
                }
                vec2 _6446 = ((_5507.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6448 = _6446.x;
                float _6451 = _6446.y;
                _6278 = vec2((_6410.x * _6448) + (_6410.z * _6451), (_6410.y * _6448) + (_6410.w * _6451));
            }
            else
            {
                _6278 = vec2(0.0);
            }
        }
        else
        {
            _6278 = vec2(0.0);
        }
        vec2 _6279;
        if (S2_COLOR_OP == 22)
        {
            if (S2_TEX != 0)
            {
                vec4 _6460;
                if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                {
                    float _6479 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                    float _6482 = cos(_6479) * SceneMaterial_1.gStageBump.data[2].x;
                    float _6484 = sin(_6479) * SceneMaterial_1.gStageBump.data[2].x;
                    _6460 = vec4(_6482, _6484, -_6484, _6482);
                }
                else
                {
                    _6460 = SceneMaterial_1.gStageBump.data[2];
                }
                vec2 _6496 = ((_5509.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6498 = _6496.x;
                float _6501 = _6496.y;
                _6279 = vec2((_6460.x * _6498) + (_6460.z * _6501), (_6460.y * _6498) + (_6460.w * _6501));
            }
            else
            {
                _6279 = vec2(0.0);
            }
        }
        else
        {
            _6279 = vec2(0.0);
        }
        if (STAGES > 1)
        {
            if (S1_TEX != 0)
            {
                if (_6292 == 1)
                {
                    vec3 _6510;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _6510 = vNormal.xyz;
                    }
                    else
                    {
                        _6510 = _5528;
                    }
                    if (dot(_6510, vView.xyz) > 0.0)
                    {
                        _6510 = -_6510;
                    }
                    vec3 _6714 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6751 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6755 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6759 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6760 = cross(_6755, _6759);
                    vec3 _6769 = vec3(dot(_6714, _6760), dot(_6714, cross(_6759, _6751)), dot(_6714, cross(_6751, _6755))) / vec3(dot(_6751, _6760));
                    vec3 _6535 = -vView.xyz;
                    vec3 _6860 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6864 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6868 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6869 = cross(_6864, _6868);
                    vec3 _6537 = normalize(vec3(dot(_6535, _6869), dot(_6535, cross(_6868, _6860)), dot(_6535, cross(_6860, _6864))) / vec3(dot(_6860, _6869)));
                    vec3 _6969 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6973 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6977 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6978 = cross(_6973, _6977);
                    vec3 _6540 = normalize(vec3(dot(_6510, _6978), dot(_6510, cross(_6977, _6969)), dot(_6510, cross(_6969, _6973))) / vec3(dot(_6969, _6978)));
                    vec3 _6545 = normalize(vec3(_6540.xy * 0.00999999977648258209228515625, _6540.z));
                    vec3 _6511;
                    if (abs(_6545.z) < 0.89999997615814208984375)
                    {
                        _6511 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _6511 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _6554 = normalize(cross(_6511, _6545));
                    vec2 _6558 = _6277 * SceneWater_1.gWaterParams.x;
                    vec3 _6566 = normalize((_6545 + (_6554 * _6558.x)) + (cross(_6545, _6554) * _6558.y));
                    vec3 _6568 = reflect(-_6537, _6566);
                    float _6569 = dot(_6568, _6545);
                    vec3 _6512;
                    if (_6569 < 0.0)
                    {
                        _6512 = normalize(_6568 - (_6545 * (2.0 * _6569)));
                    }
                    else
                    {
                        _6512 = _6568;
                    }
                    float _7077 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _7099 = vec4(_6769, 1.0);
                    vec3 _7107 = vec3(dot(_7099, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_7099, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_7099, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _7146 = _7107 + (vec3(dot(_6545, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_6545, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_6545, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_7107.z))));
                    vec3 _6593 = normalize(vec3(dot(_6512, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_6512, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_6512, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _7184 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _20333;
                    float _20334;
                    float _20335;
                    float _20336;
                    float _20337;
                    do
                    {
                        vec2 _20369 = vec2(0.0);
                        float _20370 = 0.0;
                        float _20371 = 0.0;
                        float _20372 = 0.0;
                        float _20373 = 0.0;
                        bool _7206;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _7206 = true;
                        }
                        else
                        {
                            _7206 = _7077 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_7206)
                        {
                            _7206 = true;
                        }
                        else
                        {
                            _7206 = _7146.z <= 0.0500000007450580596923828125;
                        }
                        if (_7206)
                        {
                            _20333 = _20369;
                            _20334 = _20370;
                            _20335 = _20371;
                            _20336 = _20372;
                            _20337 = _20373;
                            break;
                        }
                        float _7261 = _6593.z;
                        float _7207;
                        if (_7261 < 0.0)
                        {
                            _7207 = min(SceneWater_1.gWaterSsr.params.z, (_7146.z - 0.0500000007450580596923828125) / (-_7261));
                        }
                        else
                        {
                            _7207 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_7207 <= 0.0)
                        {
                            _20333 = _20369;
                            _20334 = _20370;
                            _20335 = _20371;
                            _20336 = _20372;
                            _20337 = _20373;
                            break;
                        }
                        vec3 _7278 = _7146 + (_6593 * _7207);
                        float _7567 = _7146.z;
                        vec3 _7588 = vec3((((vec2(((_7146.x * SceneWater_1.gWaterSsr.projection.x) / _7567) + SceneWater_1.gWaterSsr.projection.z, -(((_7146.y * SceneWater_1.gWaterSsr.projection.y) / _7567) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _7567);
                        float _7595 = _7278.z;
                        vec3 _7616 = vec3((((vec2(((_7278.x * SceneWater_1.gWaterSsr.projection.x) / _7595) + SceneWater_1.gWaterSsr.projection.z, -(((_7278.y * SceneWater_1.gWaterSsr.projection.y) / _7595) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _7595);
                        vec2 _7288 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _7290 = _7588.xy;
                        vec2 _7291 = _7616.xy - _7290;
                        float _7292 = length(_7291);
                        float _7620 = _7291.x;
                        float _7617;
                        if (_7620 > 0.0)
                        {
                            _7617 = min(1.0, (_7288.x - _7588.x) / _7620);
                        }
                        else
                        {
                            if (_7620 < 0.0)
                            {
                                _7617 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _7588.x) / _7620);
                            }
                            else
                            {
                                _7617 = 1.0;
                            }
                        }
                        float _7639 = _7291.y;
                        if (_7639 > 0.0)
                        {
                            _7617 = min(_7617, (_7288.y - _7588.y) / _7639);
                        }
                        else
                        {
                            if (_7639 < 0.0)
                            {
                                _7617 = min(_7617, (SceneWater_1.gWaterSsr.viewport.y - _7588.y) / _7639);
                            }
                        }
                        float _7660 = max(_7617, 0.0);
                        if ((_7292 * _7660) < 1.5)
                        {
                            _20333 = _20369;
                            _20334 = _20370;
                            _20335 = _20371;
                            _20336 = _20372;
                            _20337 = _20373;
                            break;
                        }
                        int _7301 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _7210 = -1.0;
                        _7206 = true;
                        bool _7208 = false;
                        float _7211 = _7146.z;
                        float _7212 = 0.0;
                        bool _7209 = true;
                        float _7213 = 0.0;
                        int _7214 = 0;
                        int _7215 = 0;
                        float _7303 = _7588.z;
                        float _7308 = float(_7301);
                        float _7312 = _7616.z - _7303;
                        float _7216;
                        float _7217;
                        bool _7218;
                        bool _7219;
                        bool _7220;
                        bool _7221;
                        bool _7222;
                        bool _7223;
                        bool _7224;
                        bool _7228;
                        float _7229;
                        float _7230;
                        for (;;)
                        {
                            if (!(_7214 < 128))
                            {
                                _7216 = -1.0;
                                break;
                            }
                            if (_7215 >= _7301)
                            {
                                _7216 = -1.0;
                                break;
                            }
                            float _7331 = (((float(_7215) + 1.0) - _7184) / _7308) * _7660;
                            float _7333 = 1.0 / mix(_7303, _7616.z, _7331);
                            float _7336 = (_7210 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_7206)
                            {
                                _7218 = !_7208;
                            }
                            else
                            {
                                _7218 = false;
                            }
                            if (_7218)
                            {
                                _7219 = _7210 > 0.0;
                            }
                            else
                            {
                                _7219 = false;
                            }
                            if (_7219)
                            {
                                _7220 = _7211 < _7336;
                            }
                            else
                            {
                                _7220 = false;
                            }
                            if (_7220)
                            {
                                _7221 = _7336 < _7333;
                            }
                            else
                            {
                                _7221 = false;
                            }
                            if (_7221)
                            {
                                float _7366 = ((1.0 / _7336) - _7303) / _7312;
                                if (_7366 > _7212)
                                {
                                    _7222 = _7366 < _7331;
                                }
                                else
                                {
                                    _7222 = false;
                                }
                                if (_7222)
                                {
                                    _7216 = _7366;
                                    _7217 = _7336;
                                }
                                else
                                {
                                    _7216 = _7331;
                                    _7217 = _7333;
                                }
                            }
                            else
                            {
                                _7222 = _7221;
                                _7216 = _7331;
                                _7217 = _7333;
                            }
                            if (!_7222)
                            {
                                _7215++;
                            }
                            if ((_7216 * _7292) >= 1.5)
                            {
                                float _7388 = _7216;
                                vec2 _7390 = mix(_7290, _7616.xy, vec2(_7388));
                                vec4 _7670 = texelFetch(tex11, ivec2(int(_7390.x), int(_7390.y)), 0);
                                float _7672 = _7670.w;
                                float _7393 = _7217 - _7672;
                                if (_7393 > 0.0)
                                {
                                    _7223 = _7206;
                                }
                                else
                                {
                                    _7223 = false;
                                }
                                if (_7223)
                                {
                                    _7224 = _7393 < (SceneWater_1.gWaterSsr.params.y + abs(_7217 - _7211));
                                }
                                else
                                {
                                    _7224 = false;
                                }
                                if (_7224)
                                {
                                    float _7225 = _7212;
                                    float _7226 = _7216;
                                    int _7227 = 0;
                                    for (;;)
                                    {
                                        if (!(_7227 < 5))
                                        {
                                            break;
                                        }
                                        float _7424 = (_7225 + _7226) * 0.5;
                                        vec2 _7428 = mix(_7290, _7616.xy, vec2(_7424));
                                        if ((1.0 / mix(_7303, _7616.z, _7424)) > texelFetch(tex11, ivec2(int(_7428.x), int(_7428.y)), 0).w)
                                        {
                                            _7229 = _7225;
                                            _7230 = _7424;
                                        }
                                        else
                                        {
                                            _7229 = _7424;
                                            _7230 = _7226;
                                        }
                                        _7225 = _7229;
                                        _7226 = _7230;
                                        _7227++;
                                        continue;
                                    }
                                    float _7446 = 1.0 / mix(_7303, _7616.z, _7225);
                                    float _7449 = 1.0 / mix(_7303, _7616.z, _7226);
                                    vec2 _7454 = mix(_7290, _7616.xy, vec2(_7226));
                                    if ((_7449 - texelFetch(tex11, ivec2(int(_7454.x), int(_7454.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_7449 - _7446)))
                                    {
                                        vec2 _7700 = mix(_7290, _7616.xy, vec2(_7225)) - vec2(0.5);
                                        vec2 _7701 = floor(_7700);
                                        vec2 _7702 = _7700 - _7701;
                                        vec2 _7704 = _7701 + vec2(0.5);
                                        vec2 _7706 = _7701 + vec2(1.5, 0.5);
                                        float _7708 = _7702.x;
                                        vec2 _7710 = _7701 + vec2(0.5, 1.5);
                                        vec2 _7712 = _7701 + vec2(1.5);
                                        float _7464 = _7446 - mix(mix(texelFetch(tex11, ivec2(int(_7704.x), int(_7704.y)), 0).w, texelFetch(tex11, ivec2(int(_7706.x), int(_7706.y)), 0).w, _7708), mix(texelFetch(tex11, ivec2(int(_7710.x), int(_7710.y)), 0).w, texelFetch(tex11, ivec2(int(_7712.x), int(_7712.y)), 0).w, _7708), _7702.y);
                                        vec2 _7768 = mix(_7290, _7616.xy, vec2(_7226)) - vec2(0.5);
                                        vec2 _7769 = floor(_7768);
                                        vec2 _7770 = _7768 - _7769;
                                        vec2 _7772 = _7769 + vec2(0.5);
                                        vec2 _7774 = _7769 + vec2(1.5, 0.5);
                                        float _7776 = _7770.x;
                                        vec2 _7778 = _7769 + vec2(0.5, 1.5);
                                        vec2 _7780 = _7769 + vec2(1.5);
                                        float _7469 = _7449 - mix(mix(texelFetch(tex11, ivec2(int(_7772.x), int(_7772.y)), 0).w, texelFetch(tex11, ivec2(int(_7774.x), int(_7774.y)), 0).w, _7776), mix(texelFetch(tex11, ivec2(int(_7778.x), int(_7778.y)), 0).w, texelFetch(tex11, ivec2(int(_7780.x), int(_7780.y)), 0).w, _7776), _7770.y);
                                        if (_7469 > _7464)
                                        {
                                            _7210 = max(_7225 + ((_7226 - _7225) * clamp((-_7464) / (_7469 - _7464), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _7210 = _7226;
                                        }
                                        _7216 = _7210;
                                        break;
                                    }
                                }
                                bool _7489 = _7393 <= 0.0;
                                if (_7209)
                                {
                                    _7228 = _7489;
                                }
                                else
                                {
                                    _7228 = false;
                                }
                                _7209 = _7228;
                                _7210 = _7672;
                                _7206 = _7489;
                            }
                            if (_7209)
                            {
                                _7213 = _7216;
                            }
                            _7208 = _7222;
                            _7211 = _7217;
                            _7212 = _7216;
                            _7214++;
                            continue;
                        }
                        if (_7216 < 0.0)
                        {
                            float _7839 = _7146.z;
                            float _7840 = _7278.z - _7839;
                            float _7833;
                            if (abs(_7840) > 9.9999997473787516355514526367188e-05)
                            {
                                _7833 = clamp(((1.0 / mix(_7303, _7616.z, _7213)) - _7839) / _7840, 0.0, 1.0);
                            }
                            else
                            {
                                _7833 = _7213;
                            }
                            float _7850 = _7833 * _7207;
                            _20373 = _7850;
                            _20333 = _20369;
                            _20334 = _20370;
                            _20335 = _20371;
                            _20336 = _20372;
                            _20337 = _7850;
                            break;
                        }
                        vec2 _20398 = mix(_7290, _7616.xy, vec2(_7216));
                        float _20399 = 1.0 / mix(_7303, _7616.z, _7216);
                        float _7857 = _7146.z;
                        float _7858 = _7278.z - _7857;
                        float _7851;
                        if (abs(_7858) > 9.9999997473787516355514526367188e-05)
                        {
                            _7851 = clamp(((1.0 / mix(_7303, _7616.z, _7216)) - _7857) / _7858, 0.0, 1.0);
                        }
                        else
                        {
                            _7851 = _7216;
                        }
                        float _7868 = _7851 * _7207;
                        float _20400 = _7868;
                        float _20402 = _7868;
                        vec2 _7535 = min(_20398 - SceneWater_1.gWaterSsr.viewport.xy, _7288 - _20398) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _7217 = clamp(min(_7535.x, _7535.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _7217 = 1.0;
                        }
                        _20333 = _20398;
                        _20334 = _20399;
                        _20335 = _20400;
                        _20336 = ((_7217 * clamp((_7261 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_20400 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _7077));
                        _20337 = _20402;
                        break;
                    } while(false);
                    vec3 _20299;
                    bool _20300;
                    do
                    {
                        vec3 _20312 = _6512;
                        bool _20313 = false;
                        if (_20335 > 0.0)
                        {
                            vec3 _7882 = (_6769 + (_6512 * _20335)) - SceneWater_1.gWaterProbe.xyz;
                            float _7883 = length(_7882);
                            if (_7883 > 0.5)
                            {
                                vec3 _7887 = _7882 / vec3(_7883);
                                _20312 = _7887;
                                _20299 = _7887;
                                _20300 = _20313;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _7915;
                            do
                            {
                                vec3 _7916 = _6769;
                                int _7925 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_7925 == 1)
                                {
                                    vec3 _7935 = _7916;
                                    vec2 _7941 = abs(_7935.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _7946 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_7941.x, _7941.y));
                                    if (_7946 <= 0.0)
                                    {
                                        _7915 = _6512;
                                        break;
                                    }
                                    vec3 _7951 = _7916;
                                    _7951.z = clamp(_7951.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _7916 = _7951;
                                    float _7917;
                                    if (abs(_6512.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7917 = _6512.x;
                                    }
                                    else
                                    {
                                        _7917 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7918;
                                    if (abs(_6512.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7918 = _6512.y;
                                    }
                                    else
                                    {
                                        _7918 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7919;
                                    if (abs(_6512.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _7919 = _6512.z;
                                    }
                                    else
                                    {
                                        _7919 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _7976 = _7917;
                                    vec3 _7979 = vec3(_7976, _7918, _7919);
                                    vec3 _7986 = max((SceneWater_1.gWaterBoxMax.xyz - _7916) / _7979, (SceneWater_1.gWaterBoxMin.xyz - _7916) / _7979);
                                    float _7991 = min(_7986.x, min(_7986.y, _7986.z));
                                    if (_7991 <= 0.0)
                                    {
                                        _7915 = _6512;
                                        break;
                                    }
                                    vec3 _7999 = normalize((_7916 + (_6512 * _7991)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_6512.z > 0.0)
                                    {
                                        _7917 = _7946 * clamp((_7999.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _7917 = _7946;
                                    }
                                    _7915 = normalize(mix(_6512, _7999, vec3(_7917)));
                                    break;
                                }
                                if (_7925 == 2)
                                {
                                    vec3 _8023;
                                    do
                                    {
                                        vec3 _8027 = _7916 - SceneWater_1.gWaterProbe.xyz;
                                        float _8028 = dot(_8027, _6512);
                                        float _8031 = dot(_8027, _8027) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_8031 >= 0.0)
                                        {
                                            _8023 = _6512;
                                            break;
                                        }
                                        _8023 = normalize(_8027 + (_6512 * ((-_8028) + sqrt(max((_8028 * _8028) - _8031, 0.0)))));
                                        break;
                                    } while(false);
                                    _7915 = _8023;
                                    break;
                                }
                                _7915 = _6512;
                                break;
                            } while(false);
                            _20312 = _7915;
                            _20299 = _7915;
                            _20300 = _20313;
                            break;
                        }
                        _8046 = false;
                        vec3 _7872;
                        bool _8047;
                        do
                        {
                            _7872 = _6512;
                            float _8197 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _8061 = _6769 - SceneWater_1.gWaterProbe.xyz;
                            float _8063 = max(length(_8061), 0.5);
                            float _8048;
                            if (length(_8061) > 0.5)
                            {
                                _8048 = length(_8061) - textureLod(tex10, vec3(_8061.xzy), 0.0).w;
                            }
                            else
                            {
                                _8048 = -1.0;
                            }
                            float _8049;
                            if (_20337 > 0.0)
                            {
                                vec3 _8075 = _8061 + (_6512 * _20337);
                                vec3 _8228 = vec3(_8075.xzy);
                                vec3 _8230;
                                do
                                {
                                    vec3 _8234 = abs(_8228);
                                    float _8235 = _8234.x;
                                    float _8236 = _8234.y;
                                    float _8239 = max(_8235, max(_8236, _8234.z));
                                    vec3 _8241 = _8228 / vec3(_8239);
                                    vec3 _8256 = (((min(floor(((_8241 * 0.5) + vec3(0.5)) * _8197), vec3(_8197 - 1.0)) + vec3(0.5)) / vec3(_8197)) * 2.0) - vec3(1.0);
                                    if (_8235 >= _8239)
                                    {
                                        _8230 = vec3(_8241.x, _8256.yz);
                                        break;
                                    }
                                    if (_8236 >= _8239)
                                    {
                                        _8230 = vec3(_8256.x, _8241.y, _8256.z);
                                        break;
                                    }
                                    _8230 = vec3(_8256.xy, _8241.z);
                                    break;
                                } while(false);
                                _8048 = _20337;
                                _8049 = length(_8075) - textureLod(tex10, _8230, 0.0).w;
                            }
                            else
                            {
                                float _8072 = _8048;
                                _8048 = 0.0;
                                _8049 = _8072;
                            }
                            int _8050 = 1;
                            bool _8051;
                            float _8056;
                            vec3 _8294;
                            vec3 _8358;
                            for (;;)
                            {
                                bool _8080_ladder_break = false;
                                do
                                {
                                    if (!(_8050 <= 12))
                                    {
                                        _8080_ladder_break = true;
                                        break;
                                    }
                                    float _8089 = float(_8050) * 0.07916666567325592041015625;
                                    float _8092 = (_8063 * _8089) / (1.0 - _8089);
                                    if (_8092 <= _8048)
                                    {
                                        break;
                                    }
                                    vec3 _8098 = _8061 + (_6512 * _8092);
                                    vec3 _8292 = vec3(_8098.xzy);
                                    do
                                    {
                                        vec3 _8298 = abs(_8292);
                                        float _8299 = _8298.x;
                                        float _8300 = _8298.y;
                                        float _8303 = max(_8299, max(_8300, _8298.z));
                                        vec3 _8305 = _8292 / vec3(_8303);
                                        vec3 _8320 = (((min(floor(((_8305 * 0.5) + vec3(0.5)) * _8197), vec3(_8197 - 1.0)) + vec3(0.5)) / vec3(_8197)) * 2.0) - vec3(1.0);
                                        if (_8299 >= _8303)
                                        {
                                            _8294 = vec3(_8305.x, _8320.yz);
                                            break;
                                        }
                                        if (_8300 >= _8303)
                                        {
                                            _8294 = vec3(_8320.x, _8305.y, _8320.z);
                                            break;
                                        }
                                        _8294 = vec3(_8320.xy, _8305.z);
                                        break;
                                    } while(false);
                                    float _8286 = length(_8098) - textureLod(tex10, _8294, 0.0).w;
                                    if (_8286 >= 0.0)
                                    {
                                        _8051 = _8049 < 0.0;
                                    }
                                    else
                                    {
                                        _8051 = false;
                                    }
                                    if (_8051)
                                    {
                                        float _8052 = _8048;
                                        float _8053 = _8092;
                                        float _8054 = _8286;
                                        int _8055 = 0;
                                        for (;;)
                                        {
                                            if (!(_8055 < 5))
                                            {
                                                break;
                                            }
                                            float _8118 = _8053;
                                            float _8120 = (_8052 + _8118) * 0.5;
                                            vec3 _8122 = _8061 + (_6512 * _8120);
                                            vec3 _8356 = vec3(_8122.xzy);
                                            do
                                            {
                                                vec3 _8362 = abs(_8356);
                                                float _8363 = _8362.x;
                                                float _8364 = _8362.y;
                                                float _8367 = max(_8363, max(_8364, _8362.z));
                                                vec3 _8369 = _8356 / vec3(_8367);
                                                vec3 _8384 = (((min(floor(((_8369 * 0.5) + vec3(0.5)) * _8197), vec3(_8197 - 1.0)) + vec3(0.5)) / vec3(_8197)) * 2.0) - vec3(1.0);
                                                if (_8363 >= _8367)
                                                {
                                                    _8358 = vec3(_8369.x, _8384.yz);
                                                    break;
                                                }
                                                if (_8364 >= _8367)
                                                {
                                                    _8358 = vec3(_8384.x, _8369.y, _8384.z);
                                                    break;
                                                }
                                                _8358 = vec3(_8384.xy, _8369.z);
                                                break;
                                            } while(false);
                                            float _8350 = length(_8122) - textureLod(tex10, _8358, 0.0).w;
                                            if (_8350 >= 0.0)
                                            {
                                                _8053 = _8120;
                                                _8054 = _8350;
                                            }
                                            else
                                            {
                                                _8052 = _8120;
                                            }
                                            _8055++;
                                            continue;
                                        }
                                        vec3 _8136 = _8061 + (_6512 * _8053);
                                        if (_8054 <= ((0.5 + ((length(_8136) * 12.0) / _8197)) + (_8053 - _8052)))
                                        {
                                            vec3 _8151 = _8061 + (_6512 * _8052);
                                            float _8413 = length(_8151) - textureLod(tex10, vec3(_8151.xzy), 0.0).w;
                                            float _8428 = length(_8136) - textureLod(tex10, vec3(_8136.xzy), 0.0).w;
                                            if (_8428 > _8413)
                                            {
                                                _8056 = max(_8052 + ((_8053 - _8052) * clamp((-_8413) / (_8428 - _8413), -1.0, 2.0)), 0.5 * _8053);
                                            }
                                            else
                                            {
                                                _8056 = _8053;
                                            }
                                            _7872 = _8061 + (_6512 * _8056);
                                            _8046 = true;
                                            _8047 = true;
                                            _8080_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _8048 = _8092;
                                    _8049 = _8286;
                                    break;
                                } while(false);
                                if (_8080_ladder_break)
                                {
                                    break;
                                }
                                _8050++;
                                continue;
                            }
                            if (_8046)
                            {
                                break;
                            }
                            _8046 = true;
                            _8047 = false;
                            break;
                        } while(false);
                        if (_8047)
                        {
                            vec3 _7902 = normalize(_7872);
                            _20312 = _7902;
                            _20299 = _7902;
                            _20300 = _20313;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _20313 = true;
                            vec3 _8436;
                            do
                            {
                                vec3 _8440 = _6769 - SceneWater_1.gWaterFarProbe.xyz;
                                float _8441 = dot(_8440, _6512);
                                float _8444 = dot(_8440, _8440) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_8444 >= 0.0)
                                {
                                    _8436 = _6512;
                                    break;
                                }
                                _8436 = normalize(_8440 + (_6512 * ((-_8441) + sqrt(max((_8441 * _8441) - _8444, 0.0)))));
                                break;
                            } while(false);
                            _20312 = _8436;
                        }
                        _20299 = _20312;
                        _20300 = _20313;
                        break;
                    } while(false);
                    vec3 _8464 = vec3(_20299.xzy);
                    float _8479 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _8481;
                    do
                    {
                        if (_20300)
                        {
                            _8481 = textureLod(tex14, _8464, _8479);
                            break;
                        }
                        _8481 = textureLod(tex10, _8464, _8479);
                        break;
                    } while(false);
                    vec3 _6513;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _8501 = vec2(max(_7077, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _20272 = _6512;
                        vec3 _20273 = _6545;
                        vec2 _20276 = _8501 * _8501;
                        vec3 _8508 = _6545 - (_6512 * dot(_6545, _6512));
                        float _8509 = length(_8508);
                        vec3 _8496;
                        if (_8509 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_6512.z) < 0.89999997615814208984375)
                            {
                                _8496 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _8496 = vec3(1.0, 0.0, 0.0);
                            }
                            _8496 = normalize(cross(cross(_6512, _8496), _6512));
                        }
                        else
                        {
                            _8496 = _8508 / vec3(_8509);
                        }
                        vec3 _8530 = cross(_6512, _8496);
                        int _6514 = 0;
                        _6513 = _8481.xyz;
                        vec3 _8540;
                        bool _8541;
                        vec3 _8542;
                        for (;;)
                        {
                            if (!(_6514 < 32))
                            {
                                break;
                            }
                            if (_6514 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _8547 = SceneWater_1.gWaterLights.data[_6514].xyz - _6769;
                                float _8548 = length(_8547);
                                if (_8548 < 0.00999999977648258209228515625)
                                {
                                    _8540 = vec3(0.0);
                                    break;
                                }
                                vec3 _8553 = _8547 / vec3(_8548);
                                float _8555 = dot(_8553, _20272);
                                float _8559 = clamp(dot(_8553, _20273) * 20.0, 0.0, 1.0);
                                if (_8555 < 0.001000000047497451305389404296875)
                                {
                                    _8541 = true;
                                }
                                else
                                {
                                    _8541 = _8559 <= 0.0;
                                }
                                if (_8541)
                                {
                                    _8540 = vec3(0.0);
                                    break;
                                }
                                float _8571 = atan(SceneWater_1.gWaterLights.data[_6514].w / max(_8548, 5.0));
                                float _8572 = _8571 * _8571;
                                vec2 _8575 = _20276 + vec2(_8572);
                                vec2 _8582 = vec2(dot(_8553, _8530), dot(_8553, _8496)) / vec2(_8555);
                                float _8583 = _8582.x;
                                float _8585 = _8575.x;
                                float _8588 = _8582.y;
                                float _8590 = _8575.y;
                                float _8592 = (1.0 + ((_8583 * _8583) / _8585)) + ((_8588 * _8588) / _8590);
                                vec3 _8603 = SceneWater_1.gWaterLightColors.data[_6514].xyz * ((_8572 * _8559) / (((((sqrt(_8585 * _8590) * _8592) * _8592) * _8555) * _8555) * _8555));
                                if (max(_8603.x, max(_8603.y, _8603.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _8540 = vec3(0.0);
                                    break;
                                }
                                vec3 _8612 = SceneWater_1.gWaterLights.data[_6514].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _8613 = length(_8612);
                                if (_8613 > 0.00999999977648258209228515625)
                                {
                                    _8542 = _8603 * clamp(((textureLod(tex10, vec3((_8612 / vec3(_8613)).xzy), 0.0).w - _8613) / max(SceneWater_1.gWaterLightColors.data[_6514].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _8542 = _8603;
                                }
                                _8540 = _8542;
                                break;
                            } while(false);
                            _6514++;
                            _6513 += _8540;
                            continue;
                        }
                    }
                    else
                    {
                        _6513 = _8481.xyz;
                    }
                    vec4 _8660;
                    do
                    {
                        if (_20336 <= 0.0)
                        {
                            _8660 = vec4(0.0);
                            break;
                        }
                        float _8677 = ((_7077 * SceneWater_1.gWaterSsr.fade.y) * _20335) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20334, 0.0500000007450580596923828125)));
                        vec3 _8661;
                        if (false)
                        {
                            float _8693 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _8702 = clamp(log2(max(max(_8677, _8677 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _8662 = 0;
                            _8661 = vec3(0.0);
                            vec3 _8959;
                            float _9114;
                            float _9131;
                            float _9148;
                            for (;;)
                            {
                                if (!(_8662 < 4))
                                {
                                    break;
                                }
                                vec2 _8723 = vec2(_20333.x, clamp(_20333.y + ((((float(_8662) + _7184) * 0.5) - 1.0) * _8677), SceneWater_1.gWaterSsr.viewport.y, _8693));
                                _8958 = false;
                                do
                                {
                                    float _8972 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20334, 0.0500000007450580596923828125)));
                                    vec2 _8975 = _8723 / SceneWater_1.gWaterSsr.target.xy;
                                    int _8960 = 0;
                                    float _8961 = _8702;
                                    float _8962 = 1.0;
                                    vec3 _8963 = vec3(0.0);
                                    vec2 _8977 = _8723 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_8960 < 8))
                                        {
                                            break;
                                        }
                                        if (_8961 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _8991 = _8961;
                                        vec4 _8992 = textureLod(tex11, _8975, _8991);
                                        float _9119 = (0.25 + (0.0500000007450580596923828125 * _20334)) + (exp2(_8991) * _8972);
                                        float _9121 = abs(_8992.w - _20334);
                                        if (_9121 < (2.0 * _9119))
                                        {
                                            _9114 = clamp(2.0 - (_9121 / _9119), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _9114 = 0.0;
                                        }
                                        float _8999 = _8962;
                                        float _9000 = _9114 * _8999;
                                        vec3 _9004 = _8963 + (_8992.xyz * _9000);
                                        float _9006 = _8999 - _9000;
                                        if (_9006 <= 0.001000000047497451305389404296875)
                                        {
                                            _8958 = true;
                                            _8959 = _9004;
                                            break;
                                        }
                                        _8960++;
                                        _8961 -= 1.0;
                                        _8962 = _9006;
                                        _8963 = _9004;
                                        continue;
                                    }
                                    if (_8958)
                                    {
                                        break;
                                    }
                                    vec4 _9021 = textureLod(tex11, _8975, 0.0);
                                    vec4 _8964 = _9021;
                                    float _9136 = (0.25 + (0.0500000007450580596923828125 * _20334)) + _8972;
                                    float _9138 = abs(_9021.w - _20334);
                                    if (_9138 < (2.0 * _9136))
                                    {
                                        _9131 = clamp(2.0 - (_9138 / _9136), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _9131 = 0.0;
                                    }
                                    if (_9131 < 1.0)
                                    {
                                        vec2 _9027 = floor(_8977);
                                        vec2 _9028 = _8977 - _9027;
                                        int _8965 = 0;
                                        vec3 _8967 = vec3(0.0);
                                        float _8966 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_8965 < 4))
                                            {
                                                break;
                                            }
                                            int _9037 = _8965;
                                            vec2 _9043 = vec2(float(_9037 & 1), float(_9037 >> 1));
                                            vec2 _9046 = (_9027 + _9043) + vec2(0.5);
                                            vec4 _9054 = texelFetch(tex11, ivec2(int(_9046.x), int(_9046.y)), 0);
                                            vec2 _9058 = mix(vec2(1.0) - _9028, _9028, _9043);
                                            float _9153 = (0.25 + (0.0500000007450580596923828125 * _20334)) + _8972;
                                            float _9155 = abs(_9054.w - _20334);
                                            if (_9155 < (2.0 * _9153))
                                            {
                                                _9148 = clamp(2.0 - (_9155 / _9153), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _9148 = 0.0;
                                            }
                                            float _9064 = (_9058.x * _9058.y) * _9148;
                                            _8965++;
                                            _8967 += (_9054.xyz * _9064);
                                            _8966 += _9064;
                                            continue;
                                        }
                                        if (_8966 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _9084 = _8964;
                                            vec3 _9087 = mix(_8967 / vec3(_8966), _9084.xyz, vec3(_9131));
                                            vec4 _20678 = _9084;
                                            _20678.x = _9087.x;
                                            _20678.y = _9087.y;
                                            _20678.z = _9087.z;
                                            _8964 = _20678;
                                        }
                                    }
                                    _8958 = true;
                                    _8959 = _8963 + (_8964.xyz * _8962);
                                    break;
                                } while(false);
                                _8662++;
                                _8661 += _8959;
                                continue;
                            }
                            _8661 *= vec3(0.25);
                        }
                        else
                        {
                            _8751 = false;
                            vec3 _8752;
                            do
                            {
                                float _8765 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20334, 0.0500000007450580596923828125)));
                                vec2 _8768 = _20333 / SceneWater_1.gWaterSsr.target.xy;
                                int _8753 = 0;
                                float _8754 = clamp(log2(max(_8677, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _8755 = 1.0;
                                vec3 _8756 = vec3(0.0);
                                vec2 _8770 = _20333 - vec2(0.5);
                                float _8907;
                                for (;;)
                                {
                                    if (!(_8753 < 8))
                                    {
                                        break;
                                    }
                                    if (_8754 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _8784 = _8754;
                                    vec4 _8785 = textureLod(tex11, _8768, _8784);
                                    float _8912 = (0.25 + (0.0500000007450580596923828125 * _20334)) + (exp2(_8784) * _8765);
                                    float _8914 = abs(_8785.w - _20334);
                                    if (_8914 < (2.0 * _8912))
                                    {
                                        _8907 = clamp(2.0 - (_8914 / _8912), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _8907 = 0.0;
                                    }
                                    float _8792 = _8755;
                                    float _8793 = _8907 * _8792;
                                    vec3 _8797 = _8756 + (_8785.xyz * _8793);
                                    float _8799 = _8792 - _8793;
                                    if (_8799 <= 0.001000000047497451305389404296875)
                                    {
                                        _8751 = true;
                                        _8752 = _8797;
                                        break;
                                    }
                                    _8753++;
                                    _8754 -= 1.0;
                                    _8755 = _8799;
                                    _8756 = _8797;
                                    continue;
                                }
                                if (_8751)
                                {
                                    break;
                                }
                                vec4 _8814 = textureLod(tex11, _8768, 0.0);
                                vec4 _8757 = _8814;
                                float _8929 = (0.25 + (0.0500000007450580596923828125 * _20334)) + _8765;
                                float _8931 = abs(_8814.w - _20334);
                                float _8924;
                                if (_8931 < (2.0 * _8929))
                                {
                                    _8924 = clamp(2.0 - (_8931 / _8929), 0.0, 1.0);
                                }
                                else
                                {
                                    _8924 = 0.0;
                                }
                                if (_8924 < 1.0)
                                {
                                    vec2 _8820 = floor(_8770);
                                    vec2 _8821 = _8770 - _8820;
                                    int _8758 = 0;
                                    vec3 _8760 = vec3(0.0);
                                    float _8759 = 0.0;
                                    float _8941;
                                    for (;;)
                                    {
                                        if (!(_8758 < 4))
                                        {
                                            break;
                                        }
                                        int _8830 = _8758;
                                        vec2 _8836 = vec2(float(_8830 & 1), float(_8830 >> 1));
                                        vec2 _8839 = (_8820 + _8836) + vec2(0.5);
                                        vec4 _8847 = texelFetch(tex11, ivec2(int(_8839.x), int(_8839.y)), 0);
                                        vec2 _8851 = mix(vec2(1.0) - _8821, _8821, _8836);
                                        float _8946 = (0.25 + (0.0500000007450580596923828125 * _20334)) + _8765;
                                        float _8948 = abs(_8847.w - _20334);
                                        if (_8948 < (2.0 * _8946))
                                        {
                                            _8941 = clamp(2.0 - (_8948 / _8946), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _8941 = 0.0;
                                        }
                                        float _8857 = (_8851.x * _8851.y) * _8941;
                                        _8758++;
                                        _8760 += (_8847.xyz * _8857);
                                        _8759 += _8857;
                                        continue;
                                    }
                                    if (_8759 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _8877 = _8757;
                                        vec3 _8880 = mix(_8760 / vec3(_8759), _8877.xyz, vec3(_8924));
                                        vec4 _20672 = _8877;
                                        _20672.x = _8880.x;
                                        _20672.y = _8880.y;
                                        _20672.z = _8880.z;
                                        _8757 = _20672;
                                    }
                                }
                                _8751 = true;
                                _8752 = _8756 + (_8757.xyz * _8755);
                                break;
                            } while(false);
                            _8661 = _8752;
                        }
                        _8660 = vec4(_8661, _20336);
                        break;
                    } while(false);
                    vec3 _9184;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _9184 = _8660.xyz * _8660.w;
                            break;
                        }
                        _9184 = mix(_6513, _8660.xyz, vec3(_8660.w));
                        break;
                    } while(false);
                    float _6676 = 1.0 - clamp(dot(_6566, _6537), 0.0, 1.0);
                    float _6677 = _6676 * _6676;
                    float _6515;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _6515 = 1.0;
                    }
                    else
                    {
                        _6515 = _5512.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _6677) * _6677) * _6676), SceneWater_1.gWaterParams.y);
                    }
                    _5515 = max(_9184 - vec3(1.0), vec3(0.0)) * _6515;
                    vec3 _9240 = clamp(_9184, vec3(0.0), vec3(1.0));
                    vec3 _9208 = _9240 * 12.9200000762939453125;
                    vec3 _9212 = (pow(_9240, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _9202;
                    if (_9240.x <= 0.003130800090730190277099609375)
                    {
                        _9202 = _9208.x;
                    }
                    else
                    {
                        _9202 = _9212.x;
                    }
                    float _9203;
                    if (_9240.y <= 0.003130800090730190277099609375)
                    {
                        _9203 = _9208.y;
                    }
                    else
                    {
                        _9203 = _9212.y;
                    }
                    float _9204;
                    if (_9240.z <= 0.003130800090730190277099609375)
                    {
                        _9204 = _9208.z;
                    }
                    else
                    {
                        _9204 = _9212.z;
                    }
                    _5512 = vec4(vec3(_9202, _9203, _9204), _6515);
                }
            }
        }
        if (STAGES > 2)
        {
            if (S2_TEX != 0)
            {
                if (_6292 == 2)
                {
                    vec3 _9241;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _9241 = vNormal.xyz;
                    }
                    else
                    {
                        _9241 = _5528;
                    }
                    if (dot(_9241, vView.xyz) > 0.0)
                    {
                        _9241 = -_9241;
                    }
                    vec3 _9445 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9481 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9485 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9489 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9490 = cross(_9485, _9489);
                    vec3 _9499 = vec3(dot(_9445, _9490), dot(_9445, cross(_9489, _9481)), dot(_9445, cross(_9481, _9485))) / vec3(dot(_9481, _9490));
                    vec3 _9266 = -vView.xyz;
                    vec3 _9590 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9594 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9598 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9599 = cross(_9594, _9598);
                    vec3 _9268 = normalize(vec3(dot(_9266, _9599), dot(_9266, cross(_9598, _9590)), dot(_9266, cross(_9590, _9594))) / vec3(dot(_9590, _9599)));
                    vec3 _9699 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9703 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9707 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9708 = cross(_9703, _9707);
                    vec3 _9271 = normalize(vec3(dot(_9241, _9708), dot(_9241, cross(_9707, _9699)), dot(_9241, cross(_9699, _9703))) / vec3(dot(_9699, _9708)));
                    vec3 _9276 = normalize(vec3(_9271.xy * 0.00999999977648258209228515625, _9271.z));
                    vec3 _9242;
                    if (abs(_9276.z) < 0.89999997615814208984375)
                    {
                        _9242 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _9242 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _9285 = normalize(cross(_9242, _9276));
                    vec2 _9289 = _6278 * SceneWater_1.gWaterParams.x;
                    vec3 _9297 = normalize((_9276 + (_9285 * _9289.x)) + (cross(_9276, _9285) * _9289.y));
                    vec3 _9299 = reflect(-_9268, _9297);
                    float _9300 = dot(_9299, _9276);
                    vec3 _9243;
                    if (_9300 < 0.0)
                    {
                        _9243 = normalize(_9299 - (_9276 * (2.0 * _9300)));
                    }
                    else
                    {
                        _9243 = _9299;
                    }
                    float _9807 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _9828 = vec4(_9499, 1.0);
                    vec3 _9836 = vec3(dot(_9828, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_9828, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_9828, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _9875 = _9836 + (vec3(dot(_9276, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_9276, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_9276, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_9836.z))));
                    vec3 _9324 = normalize(vec3(dot(_9243, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_9243, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_9243, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _9913 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _20075;
                    float _20076;
                    float _20077;
                    float _20078;
                    float _20079;
                    do
                    {
                        vec2 _20111 = vec2(0.0);
                        float _20112 = 0.0;
                        float _20113 = 0.0;
                        float _20114 = 0.0;
                        float _20115 = 0.0;
                        bool _9935;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _9935 = true;
                        }
                        else
                        {
                            _9935 = _9807 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_9935)
                        {
                            _9935 = true;
                        }
                        else
                        {
                            _9935 = _9875.z <= 0.0500000007450580596923828125;
                        }
                        if (_9935)
                        {
                            _20075 = _20111;
                            _20076 = _20112;
                            _20077 = _20113;
                            _20078 = _20114;
                            _20079 = _20115;
                            break;
                        }
                        float _9990 = _9324.z;
                        float _9936;
                        if (_9990 < 0.0)
                        {
                            _9936 = min(SceneWater_1.gWaterSsr.params.z, (_9875.z - 0.0500000007450580596923828125) / (-_9990));
                        }
                        else
                        {
                            _9936 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_9936 <= 0.0)
                        {
                            _20075 = _20111;
                            _20076 = _20112;
                            _20077 = _20113;
                            _20078 = _20114;
                            _20079 = _20115;
                            break;
                        }
                        vec3 _10007 = _9875 + (_9324 * _9936);
                        float _10296 = _9875.z;
                        vec3 _10317 = vec3((((vec2(((_9875.x * SceneWater_1.gWaterSsr.projection.x) / _10296) + SceneWater_1.gWaterSsr.projection.z, -(((_9875.y * SceneWater_1.gWaterSsr.projection.y) / _10296) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _10296);
                        float _10324 = _10007.z;
                        vec3 _10345 = vec3((((vec2(((_10007.x * SceneWater_1.gWaterSsr.projection.x) / _10324) + SceneWater_1.gWaterSsr.projection.z, -(((_10007.y * SceneWater_1.gWaterSsr.projection.y) / _10324) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _10324);
                        vec2 _10017 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _10019 = _10317.xy;
                        vec2 _10020 = _10345.xy - _10019;
                        float _10021 = length(_10020);
                        float _10349 = _10020.x;
                        float _10346;
                        if (_10349 > 0.0)
                        {
                            _10346 = min(1.0, (_10017.x - _10317.x) / _10349);
                        }
                        else
                        {
                            if (_10349 < 0.0)
                            {
                                _10346 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _10317.x) / _10349);
                            }
                            else
                            {
                                _10346 = 1.0;
                            }
                        }
                        float _10368 = _10020.y;
                        if (_10368 > 0.0)
                        {
                            _10346 = min(_10346, (_10017.y - _10317.y) / _10368);
                        }
                        else
                        {
                            if (_10368 < 0.0)
                            {
                                _10346 = min(_10346, (SceneWater_1.gWaterSsr.viewport.y - _10317.y) / _10368);
                            }
                        }
                        float _10389 = max(_10346, 0.0);
                        if ((_10021 * _10389) < 1.5)
                        {
                            _20075 = _20111;
                            _20076 = _20112;
                            _20077 = _20113;
                            _20078 = _20114;
                            _20079 = _20115;
                            break;
                        }
                        int _10030 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _9939 = -1.0;
                        _9935 = true;
                        bool _9937 = false;
                        float _9940 = _9875.z;
                        float _9941 = 0.0;
                        bool _9938 = true;
                        float _9942 = 0.0;
                        int _9943 = 0;
                        int _9944 = 0;
                        float _10032 = _10317.z;
                        float _10037 = float(_10030);
                        float _10041 = _10345.z - _10032;
                        float _9945;
                        float _9946;
                        bool _9947;
                        bool _9948;
                        bool _9949;
                        bool _9950;
                        bool _9951;
                        bool _9952;
                        bool _9953;
                        bool _9957;
                        float _9958;
                        float _9959;
                        for (;;)
                        {
                            if (!(_9943 < 128))
                            {
                                _9945 = -1.0;
                                break;
                            }
                            if (_9944 >= _10030)
                            {
                                _9945 = -1.0;
                                break;
                            }
                            float _10060 = (((float(_9944) + 1.0) - _9913) / _10037) * _10389;
                            float _10062 = 1.0 / mix(_10032, _10345.z, _10060);
                            float _10065 = (_9939 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_9935)
                            {
                                _9947 = !_9937;
                            }
                            else
                            {
                                _9947 = false;
                            }
                            if (_9947)
                            {
                                _9948 = _9939 > 0.0;
                            }
                            else
                            {
                                _9948 = false;
                            }
                            if (_9948)
                            {
                                _9949 = _9940 < _10065;
                            }
                            else
                            {
                                _9949 = false;
                            }
                            if (_9949)
                            {
                                _9950 = _10065 < _10062;
                            }
                            else
                            {
                                _9950 = false;
                            }
                            if (_9950)
                            {
                                float _10095 = ((1.0 / _10065) - _10032) / _10041;
                                if (_10095 > _9941)
                                {
                                    _9951 = _10095 < _10060;
                                }
                                else
                                {
                                    _9951 = false;
                                }
                                if (_9951)
                                {
                                    _9945 = _10095;
                                    _9946 = _10065;
                                }
                                else
                                {
                                    _9945 = _10060;
                                    _9946 = _10062;
                                }
                            }
                            else
                            {
                                _9951 = _9950;
                                _9945 = _10060;
                                _9946 = _10062;
                            }
                            if (!_9951)
                            {
                                _9944++;
                            }
                            if ((_9945 * _10021) >= 1.5)
                            {
                                float _10117 = _9945;
                                vec2 _10119 = mix(_10019, _10345.xy, vec2(_10117));
                                vec4 _10399 = texelFetch(tex11, ivec2(int(_10119.x), int(_10119.y)), 0);
                                float _10401 = _10399.w;
                                float _10122 = _9946 - _10401;
                                if (_10122 > 0.0)
                                {
                                    _9952 = _9935;
                                }
                                else
                                {
                                    _9952 = false;
                                }
                                if (_9952)
                                {
                                    _9953 = _10122 < (SceneWater_1.gWaterSsr.params.y + abs(_9946 - _9940));
                                }
                                else
                                {
                                    _9953 = false;
                                }
                                if (_9953)
                                {
                                    float _9954 = _9941;
                                    float _9955 = _9945;
                                    int _9956 = 0;
                                    for (;;)
                                    {
                                        if (!(_9956 < 5))
                                        {
                                            break;
                                        }
                                        float _10153 = (_9954 + _9955) * 0.5;
                                        vec2 _10157 = mix(_10019, _10345.xy, vec2(_10153));
                                        if ((1.0 / mix(_10032, _10345.z, _10153)) > texelFetch(tex11, ivec2(int(_10157.x), int(_10157.y)), 0).w)
                                        {
                                            _9958 = _9954;
                                            _9959 = _10153;
                                        }
                                        else
                                        {
                                            _9958 = _10153;
                                            _9959 = _9955;
                                        }
                                        _9954 = _9958;
                                        _9955 = _9959;
                                        _9956++;
                                        continue;
                                    }
                                    float _10175 = 1.0 / mix(_10032, _10345.z, _9954);
                                    float _10178 = 1.0 / mix(_10032, _10345.z, _9955);
                                    vec2 _10183 = mix(_10019, _10345.xy, vec2(_9955));
                                    if ((_10178 - texelFetch(tex11, ivec2(int(_10183.x), int(_10183.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_10178 - _10175)))
                                    {
                                        vec2 _10429 = mix(_10019, _10345.xy, vec2(_9954)) - vec2(0.5);
                                        vec2 _10430 = floor(_10429);
                                        vec2 _10431 = _10429 - _10430;
                                        vec2 _10433 = _10430 + vec2(0.5);
                                        vec2 _10435 = _10430 + vec2(1.5, 0.5);
                                        float _10437 = _10431.x;
                                        vec2 _10439 = _10430 + vec2(0.5, 1.5);
                                        vec2 _10441 = _10430 + vec2(1.5);
                                        float _10193 = _10175 - mix(mix(texelFetch(tex11, ivec2(int(_10433.x), int(_10433.y)), 0).w, texelFetch(tex11, ivec2(int(_10435.x), int(_10435.y)), 0).w, _10437), mix(texelFetch(tex11, ivec2(int(_10439.x), int(_10439.y)), 0).w, texelFetch(tex11, ivec2(int(_10441.x), int(_10441.y)), 0).w, _10437), _10431.y);
                                        vec2 _10497 = mix(_10019, _10345.xy, vec2(_9955)) - vec2(0.5);
                                        vec2 _10498 = floor(_10497);
                                        vec2 _10499 = _10497 - _10498;
                                        vec2 _10501 = _10498 + vec2(0.5);
                                        vec2 _10503 = _10498 + vec2(1.5, 0.5);
                                        float _10505 = _10499.x;
                                        vec2 _10507 = _10498 + vec2(0.5, 1.5);
                                        vec2 _10509 = _10498 + vec2(1.5);
                                        float _10198 = _10178 - mix(mix(texelFetch(tex11, ivec2(int(_10501.x), int(_10501.y)), 0).w, texelFetch(tex11, ivec2(int(_10503.x), int(_10503.y)), 0).w, _10505), mix(texelFetch(tex11, ivec2(int(_10507.x), int(_10507.y)), 0).w, texelFetch(tex11, ivec2(int(_10509.x), int(_10509.y)), 0).w, _10505), _10499.y);
                                        if (_10198 > _10193)
                                        {
                                            _9939 = max(_9954 + ((_9955 - _9954) * clamp((-_10193) / (_10198 - _10193), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _9939 = _9955;
                                        }
                                        _9945 = _9939;
                                        break;
                                    }
                                }
                                bool _10218 = _10122 <= 0.0;
                                if (_9938)
                                {
                                    _9957 = _10218;
                                }
                                else
                                {
                                    _9957 = false;
                                }
                                _9938 = _9957;
                                _9939 = _10401;
                                _9935 = _10218;
                            }
                            if (_9938)
                            {
                                _9942 = _9945;
                            }
                            _9937 = _9951;
                            _9940 = _9946;
                            _9941 = _9945;
                            _9943++;
                            continue;
                        }
                        if (_9945 < 0.0)
                        {
                            float _10568 = _9875.z;
                            float _10569 = _10007.z - _10568;
                            float _10562;
                            if (abs(_10569) > 9.9999997473787516355514526367188e-05)
                            {
                                _10562 = clamp(((1.0 / mix(_10032, _10345.z, _9942)) - _10568) / _10569, 0.0, 1.0);
                            }
                            else
                            {
                                _10562 = _9942;
                            }
                            float _10579 = _10562 * _9936;
                            _20115 = _10579;
                            _20075 = _20111;
                            _20076 = _20112;
                            _20077 = _20113;
                            _20078 = _20114;
                            _20079 = _10579;
                            break;
                        }
                        vec2 _20140 = mix(_10019, _10345.xy, vec2(_9945));
                        float _20141 = 1.0 / mix(_10032, _10345.z, _9945);
                        float _10586 = _9875.z;
                        float _10587 = _10007.z - _10586;
                        float _10580;
                        if (abs(_10587) > 9.9999997473787516355514526367188e-05)
                        {
                            _10580 = clamp(((1.0 / mix(_10032, _10345.z, _9945)) - _10586) / _10587, 0.0, 1.0);
                        }
                        else
                        {
                            _10580 = _9945;
                        }
                        float _10597 = _10580 * _9936;
                        float _20142 = _10597;
                        float _20144 = _10597;
                        vec2 _10264 = min(_20140 - SceneWater_1.gWaterSsr.viewport.xy, _10017 - _20140) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _9946 = clamp(min(_10264.x, _10264.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _9946 = 1.0;
                        }
                        _20075 = _20140;
                        _20076 = _20141;
                        _20077 = _20142;
                        _20078 = ((_9946 * clamp((_9990 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_20142 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _9807));
                        _20079 = _20144;
                        break;
                    } while(false);
                    vec3 _20041;
                    bool _20042;
                    do
                    {
                        vec3 _20054 = _9243;
                        bool _20055 = false;
                        if (_20077 > 0.0)
                        {
                            vec3 _10611 = (_9499 + (_9243 * _20077)) - SceneWater_1.gWaterProbe.xyz;
                            float _10612 = length(_10611);
                            if (_10612 > 0.5)
                            {
                                vec3 _10616 = _10611 / vec3(_10612);
                                _20054 = _10616;
                                _20041 = _10616;
                                _20042 = _20055;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _10644;
                            do
                            {
                                vec3 _10645 = _9499;
                                int _10654 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_10654 == 1)
                                {
                                    vec3 _10664 = _10645;
                                    vec2 _10670 = abs(_10664.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _10675 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_10670.x, _10670.y));
                                    if (_10675 <= 0.0)
                                    {
                                        _10644 = _9243;
                                        break;
                                    }
                                    vec3 _10680 = _10645;
                                    _10680.z = clamp(_10680.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _10645 = _10680;
                                    float _10646;
                                    if (abs(_9243.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10646 = _9243.x;
                                    }
                                    else
                                    {
                                        _10646 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10647;
                                    if (abs(_9243.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10647 = _9243.y;
                                    }
                                    else
                                    {
                                        _10647 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10648;
                                    if (abs(_9243.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10648 = _9243.z;
                                    }
                                    else
                                    {
                                        _10648 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10705 = _10646;
                                    vec3 _10708 = vec3(_10705, _10647, _10648);
                                    vec3 _10715 = max((SceneWater_1.gWaterBoxMax.xyz - _10645) / _10708, (SceneWater_1.gWaterBoxMin.xyz - _10645) / _10708);
                                    float _10720 = min(_10715.x, min(_10715.y, _10715.z));
                                    if (_10720 <= 0.0)
                                    {
                                        _10644 = _9243;
                                        break;
                                    }
                                    vec3 _10728 = normalize((_10645 + (_9243 * _10720)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_9243.z > 0.0)
                                    {
                                        _10646 = _10675 * clamp((_10728.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _10646 = _10675;
                                    }
                                    _10644 = normalize(mix(_9243, _10728, vec3(_10646)));
                                    break;
                                }
                                if (_10654 == 2)
                                {
                                    vec3 _10752;
                                    do
                                    {
                                        vec3 _10756 = _10645 - SceneWater_1.gWaterProbe.xyz;
                                        float _10757 = dot(_10756, _9243);
                                        float _10760 = dot(_10756, _10756) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_10760 >= 0.0)
                                        {
                                            _10752 = _9243;
                                            break;
                                        }
                                        _10752 = normalize(_10756 + (_9243 * ((-_10757) + sqrt(max((_10757 * _10757) - _10760, 0.0)))));
                                        break;
                                    } while(false);
                                    _10644 = _10752;
                                    break;
                                }
                                _10644 = _9243;
                                break;
                            } while(false);
                            _20054 = _10644;
                            _20041 = _10644;
                            _20042 = _20055;
                            break;
                        }
                        _10775 = false;
                        vec3 _10601;
                        bool _10776;
                        do
                        {
                            _10601 = _9243;
                            float _10926 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _10790 = _9499 - SceneWater_1.gWaterProbe.xyz;
                            float _10792 = max(length(_10790), 0.5);
                            float _10777;
                            if (length(_10790) > 0.5)
                            {
                                _10777 = length(_10790) - textureLod(tex10, vec3(_10790.xzy), 0.0).w;
                            }
                            else
                            {
                                _10777 = -1.0;
                            }
                            float _10778;
                            if (_20079 > 0.0)
                            {
                                vec3 _10804 = _10790 + (_9243 * _20079);
                                vec3 _10957 = vec3(_10804.xzy);
                                vec3 _10959;
                                do
                                {
                                    vec3 _10963 = abs(_10957);
                                    float _10964 = _10963.x;
                                    float _10965 = _10963.y;
                                    float _10968 = max(_10964, max(_10965, _10963.z));
                                    vec3 _10970 = _10957 / vec3(_10968);
                                    vec3 _10985 = (((min(floor(((_10970 * 0.5) + vec3(0.5)) * _10926), vec3(_10926 - 1.0)) + vec3(0.5)) / vec3(_10926)) * 2.0) - vec3(1.0);
                                    if (_10964 >= _10968)
                                    {
                                        _10959 = vec3(_10970.x, _10985.yz);
                                        break;
                                    }
                                    if (_10965 >= _10968)
                                    {
                                        _10959 = vec3(_10985.x, _10970.y, _10985.z);
                                        break;
                                    }
                                    _10959 = vec3(_10985.xy, _10970.z);
                                    break;
                                } while(false);
                                _10777 = _20079;
                                _10778 = length(_10804) - textureLod(tex10, _10959, 0.0).w;
                            }
                            else
                            {
                                float _10801 = _10777;
                                _10777 = 0.0;
                                _10778 = _10801;
                            }
                            int _10779 = 1;
                            bool _10780;
                            float _10785;
                            vec3 _11023;
                            vec3 _11087;
                            for (;;)
                            {
                                bool _10809_ladder_break = false;
                                do
                                {
                                    if (!(_10779 <= 12))
                                    {
                                        _10809_ladder_break = true;
                                        break;
                                    }
                                    float _10818 = float(_10779) * 0.07916666567325592041015625;
                                    float _10821 = (_10792 * _10818) / (1.0 - _10818);
                                    if (_10821 <= _10777)
                                    {
                                        break;
                                    }
                                    vec3 _10827 = _10790 + (_9243 * _10821);
                                    vec3 _11021 = vec3(_10827.xzy);
                                    do
                                    {
                                        vec3 _11027 = abs(_11021);
                                        float _11028 = _11027.x;
                                        float _11029 = _11027.y;
                                        float _11032 = max(_11028, max(_11029, _11027.z));
                                        vec3 _11034 = _11021 / vec3(_11032);
                                        vec3 _11049 = (((min(floor(((_11034 * 0.5) + vec3(0.5)) * _10926), vec3(_10926 - 1.0)) + vec3(0.5)) / vec3(_10926)) * 2.0) - vec3(1.0);
                                        if (_11028 >= _11032)
                                        {
                                            _11023 = vec3(_11034.x, _11049.yz);
                                            break;
                                        }
                                        if (_11029 >= _11032)
                                        {
                                            _11023 = vec3(_11049.x, _11034.y, _11049.z);
                                            break;
                                        }
                                        _11023 = vec3(_11049.xy, _11034.z);
                                        break;
                                    } while(false);
                                    float _11015 = length(_10827) - textureLod(tex10, _11023, 0.0).w;
                                    if (_11015 >= 0.0)
                                    {
                                        _10780 = _10778 < 0.0;
                                    }
                                    else
                                    {
                                        _10780 = false;
                                    }
                                    if (_10780)
                                    {
                                        float _10781 = _10777;
                                        float _10782 = _10821;
                                        float _10783 = _11015;
                                        int _10784 = 0;
                                        for (;;)
                                        {
                                            if (!(_10784 < 5))
                                            {
                                                break;
                                            }
                                            float _10847 = _10782;
                                            float _10849 = (_10781 + _10847) * 0.5;
                                            vec3 _10851 = _10790 + (_9243 * _10849);
                                            vec3 _11085 = vec3(_10851.xzy);
                                            do
                                            {
                                                vec3 _11091 = abs(_11085);
                                                float _11092 = _11091.x;
                                                float _11093 = _11091.y;
                                                float _11096 = max(_11092, max(_11093, _11091.z));
                                                vec3 _11098 = _11085 / vec3(_11096);
                                                vec3 _11113 = (((min(floor(((_11098 * 0.5) + vec3(0.5)) * _10926), vec3(_10926 - 1.0)) + vec3(0.5)) / vec3(_10926)) * 2.0) - vec3(1.0);
                                                if (_11092 >= _11096)
                                                {
                                                    _11087 = vec3(_11098.x, _11113.yz);
                                                    break;
                                                }
                                                if (_11093 >= _11096)
                                                {
                                                    _11087 = vec3(_11113.x, _11098.y, _11113.z);
                                                    break;
                                                }
                                                _11087 = vec3(_11113.xy, _11098.z);
                                                break;
                                            } while(false);
                                            float _11079 = length(_10851) - textureLod(tex10, _11087, 0.0).w;
                                            if (_11079 >= 0.0)
                                            {
                                                _10782 = _10849;
                                                _10783 = _11079;
                                            }
                                            else
                                            {
                                                _10781 = _10849;
                                            }
                                            _10784++;
                                            continue;
                                        }
                                        vec3 _10865 = _10790 + (_9243 * _10782);
                                        if (_10783 <= ((0.5 + ((length(_10865) * 12.0) / _10926)) + (_10782 - _10781)))
                                        {
                                            vec3 _10880 = _10790 + (_9243 * _10781);
                                            float _11142 = length(_10880) - textureLod(tex10, vec3(_10880.xzy), 0.0).w;
                                            float _11157 = length(_10865) - textureLod(tex10, vec3(_10865.xzy), 0.0).w;
                                            if (_11157 > _11142)
                                            {
                                                _10785 = max(_10781 + ((_10782 - _10781) * clamp((-_11142) / (_11157 - _11142), -1.0, 2.0)), 0.5 * _10782);
                                            }
                                            else
                                            {
                                                _10785 = _10782;
                                            }
                                            _10601 = _10790 + (_9243 * _10785);
                                            _10775 = true;
                                            _10776 = true;
                                            _10809_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _10777 = _10821;
                                    _10778 = _11015;
                                    break;
                                } while(false);
                                if (_10809_ladder_break)
                                {
                                    break;
                                }
                                _10779++;
                                continue;
                            }
                            if (_10775)
                            {
                                break;
                            }
                            _10775 = true;
                            _10776 = false;
                            break;
                        } while(false);
                        if (_10776)
                        {
                            vec3 _10631 = normalize(_10601);
                            _20054 = _10631;
                            _20041 = _10631;
                            _20042 = _20055;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _20055 = true;
                            vec3 _11165;
                            do
                            {
                                vec3 _11169 = _9499 - SceneWater_1.gWaterFarProbe.xyz;
                                float _11170 = dot(_11169, _9243);
                                float _11173 = dot(_11169, _11169) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_11173 >= 0.0)
                                {
                                    _11165 = _9243;
                                    break;
                                }
                                _11165 = normalize(_11169 + (_9243 * ((-_11170) + sqrt(max((_11170 * _11170) - _11173, 0.0)))));
                                break;
                            } while(false);
                            _20054 = _11165;
                        }
                        _20041 = _20054;
                        _20042 = _20055;
                        break;
                    } while(false);
                    vec3 _11193 = vec3(_20041.xzy);
                    float _11208 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _11210;
                    do
                    {
                        if (_20042)
                        {
                            _11210 = textureLod(tex14, _11193, _11208);
                            break;
                        }
                        _11210 = textureLod(tex10, _11193, _11208);
                        break;
                    } while(false);
                    vec3 _9244;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _11230 = vec2(max(_9807, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _20014 = _9243;
                        vec3 _20015 = _9276;
                        vec2 _20018 = _11230 * _11230;
                        vec3 _11237 = _9276 - (_9243 * dot(_9276, _9243));
                        float _11238 = length(_11237);
                        vec3 _11225;
                        if (_11238 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_9243.z) < 0.89999997615814208984375)
                            {
                                _11225 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _11225 = vec3(1.0, 0.0, 0.0);
                            }
                            _11225 = normalize(cross(cross(_9243, _11225), _9243));
                        }
                        else
                        {
                            _11225 = _11237 / vec3(_11238);
                        }
                        vec3 _11259 = cross(_9243, _11225);
                        int _9245 = 0;
                        _9244 = _11210.xyz;
                        vec3 _11269;
                        bool _11270;
                        vec3 _11271;
                        for (;;)
                        {
                            if (!(_9245 < 32))
                            {
                                break;
                            }
                            if (_9245 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _11276 = SceneWater_1.gWaterLights.data[_9245].xyz - _9499;
                                float _11277 = length(_11276);
                                if (_11277 < 0.00999999977648258209228515625)
                                {
                                    _11269 = vec3(0.0);
                                    break;
                                }
                                vec3 _11282 = _11276 / vec3(_11277);
                                float _11284 = dot(_11282, _20014);
                                float _11288 = clamp(dot(_11282, _20015) * 20.0, 0.0, 1.0);
                                if (_11284 < 0.001000000047497451305389404296875)
                                {
                                    _11270 = true;
                                }
                                else
                                {
                                    _11270 = _11288 <= 0.0;
                                }
                                if (_11270)
                                {
                                    _11269 = vec3(0.0);
                                    break;
                                }
                                float _11300 = atan(SceneWater_1.gWaterLights.data[_9245].w / max(_11277, 5.0));
                                float _11301 = _11300 * _11300;
                                vec2 _11304 = _20018 + vec2(_11301);
                                vec2 _11311 = vec2(dot(_11282, _11259), dot(_11282, _11225)) / vec2(_11284);
                                float _11312 = _11311.x;
                                float _11314 = _11304.x;
                                float _11317 = _11311.y;
                                float _11319 = _11304.y;
                                float _11321 = (1.0 + ((_11312 * _11312) / _11314)) + ((_11317 * _11317) / _11319);
                                vec3 _11332 = SceneWater_1.gWaterLightColors.data[_9245].xyz * ((_11301 * _11288) / (((((sqrt(_11314 * _11319) * _11321) * _11321) * _11284) * _11284) * _11284));
                                if (max(_11332.x, max(_11332.y, _11332.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _11269 = vec3(0.0);
                                    break;
                                }
                                vec3 _11341 = SceneWater_1.gWaterLights.data[_9245].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _11342 = length(_11341);
                                if (_11342 > 0.00999999977648258209228515625)
                                {
                                    _11271 = _11332 * clamp(((textureLod(tex10, vec3((_11341 / vec3(_11342)).xzy), 0.0).w - _11342) / max(SceneWater_1.gWaterLightColors.data[_9245].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _11271 = _11332;
                                }
                                _11269 = _11271;
                                break;
                            } while(false);
                            _9245++;
                            _9244 += _11269;
                            continue;
                        }
                    }
                    else
                    {
                        _9244 = _11210.xyz;
                    }
                    vec4 _11389;
                    do
                    {
                        if (_20078 <= 0.0)
                        {
                            _11389 = vec4(0.0);
                            break;
                        }
                        float _11406 = ((_9807 * SceneWater_1.gWaterSsr.fade.y) * _20077) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20076, 0.0500000007450580596923828125)));
                        vec3 _11390;
                        if (false)
                        {
                            float _11422 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _11431 = clamp(log2(max(max(_11406, _11406 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _11391 = 0;
                            _11390 = vec3(0.0);
                            vec3 _11688;
                            float _11843;
                            float _11860;
                            float _11877;
                            for (;;)
                            {
                                if (!(_11391 < 4))
                                {
                                    break;
                                }
                                vec2 _11452 = vec2(_20075.x, clamp(_20075.y + ((((float(_11391) + _9913) * 0.5) - 1.0) * _11406), SceneWater_1.gWaterSsr.viewport.y, _11422));
                                _11687 = false;
                                do
                                {
                                    float _11701 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20076, 0.0500000007450580596923828125)));
                                    vec2 _11704 = _11452 / SceneWater_1.gWaterSsr.target.xy;
                                    int _11689 = 0;
                                    float _11690 = _11431;
                                    float _11691 = 1.0;
                                    vec3 _11692 = vec3(0.0);
                                    vec2 _11706 = _11452 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_11689 < 8))
                                        {
                                            break;
                                        }
                                        if (_11690 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _11720 = _11690;
                                        vec4 _11721 = textureLod(tex11, _11704, _11720);
                                        float _11848 = (0.25 + (0.0500000007450580596923828125 * _20076)) + (exp2(_11720) * _11701);
                                        float _11850 = abs(_11721.w - _20076);
                                        if (_11850 < (2.0 * _11848))
                                        {
                                            _11843 = clamp(2.0 - (_11850 / _11848), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _11843 = 0.0;
                                        }
                                        float _11728 = _11691;
                                        float _11729 = _11843 * _11728;
                                        vec3 _11733 = _11692 + (_11721.xyz * _11729);
                                        float _11735 = _11728 - _11729;
                                        if (_11735 <= 0.001000000047497451305389404296875)
                                        {
                                            _11687 = true;
                                            _11688 = _11733;
                                            break;
                                        }
                                        _11689++;
                                        _11690 -= 1.0;
                                        _11691 = _11735;
                                        _11692 = _11733;
                                        continue;
                                    }
                                    if (_11687)
                                    {
                                        break;
                                    }
                                    vec4 _11750 = textureLod(tex11, _11704, 0.0);
                                    vec4 _11693 = _11750;
                                    float _11865 = (0.25 + (0.0500000007450580596923828125 * _20076)) + _11701;
                                    float _11867 = abs(_11750.w - _20076);
                                    if (_11867 < (2.0 * _11865))
                                    {
                                        _11860 = clamp(2.0 - (_11867 / _11865), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11860 = 0.0;
                                    }
                                    if (_11860 < 1.0)
                                    {
                                        vec2 _11756 = floor(_11706);
                                        vec2 _11757 = _11706 - _11756;
                                        int _11694 = 0;
                                        vec3 _11696 = vec3(0.0);
                                        float _11695 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_11694 < 4))
                                            {
                                                break;
                                            }
                                            int _11766 = _11694;
                                            vec2 _11772 = vec2(float(_11766 & 1), float(_11766 >> 1));
                                            vec2 _11775 = (_11756 + _11772) + vec2(0.5);
                                            vec4 _11783 = texelFetch(tex11, ivec2(int(_11775.x), int(_11775.y)), 0);
                                            vec2 _11787 = mix(vec2(1.0) - _11757, _11757, _11772);
                                            float _11882 = (0.25 + (0.0500000007450580596923828125 * _20076)) + _11701;
                                            float _11884 = abs(_11783.w - _20076);
                                            if (_11884 < (2.0 * _11882))
                                            {
                                                _11877 = clamp(2.0 - (_11884 / _11882), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _11877 = 0.0;
                                            }
                                            float _11793 = (_11787.x * _11787.y) * _11877;
                                            _11694++;
                                            _11696 += (_11783.xyz * _11793);
                                            _11695 += _11793;
                                            continue;
                                        }
                                        if (_11695 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _11813 = _11693;
                                            vec3 _11816 = mix(_11696 / vec3(_11695), _11813.xyz, vec3(_11860));
                                            vec4 _20692 = _11813;
                                            _20692.x = _11816.x;
                                            _20692.y = _11816.y;
                                            _20692.z = _11816.z;
                                            _11693 = _20692;
                                        }
                                    }
                                    _11687 = true;
                                    _11688 = _11692 + (_11693.xyz * _11691);
                                    break;
                                } while(false);
                                _11391++;
                                _11390 += _11688;
                                continue;
                            }
                            _11390 *= vec3(0.25);
                        }
                        else
                        {
                            _11480 = false;
                            vec3 _11481;
                            do
                            {
                                float _11494 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20076, 0.0500000007450580596923828125)));
                                vec2 _11497 = _20075 / SceneWater_1.gWaterSsr.target.xy;
                                int _11482 = 0;
                                float _11483 = clamp(log2(max(_11406, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _11484 = 1.0;
                                vec3 _11485 = vec3(0.0);
                                vec2 _11499 = _20075 - vec2(0.5);
                                float _11636;
                                for (;;)
                                {
                                    if (!(_11482 < 8))
                                    {
                                        break;
                                    }
                                    if (_11483 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _11513 = _11483;
                                    vec4 _11514 = textureLod(tex11, _11497, _11513);
                                    float _11641 = (0.25 + (0.0500000007450580596923828125 * _20076)) + (exp2(_11513) * _11494);
                                    float _11643 = abs(_11514.w - _20076);
                                    if (_11643 < (2.0 * _11641))
                                    {
                                        _11636 = clamp(2.0 - (_11643 / _11641), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11636 = 0.0;
                                    }
                                    float _11521 = _11484;
                                    float _11522 = _11636 * _11521;
                                    vec3 _11526 = _11485 + (_11514.xyz * _11522);
                                    float _11528 = _11521 - _11522;
                                    if (_11528 <= 0.001000000047497451305389404296875)
                                    {
                                        _11480 = true;
                                        _11481 = _11526;
                                        break;
                                    }
                                    _11482++;
                                    _11483 -= 1.0;
                                    _11484 = _11528;
                                    _11485 = _11526;
                                    continue;
                                }
                                if (_11480)
                                {
                                    break;
                                }
                                vec4 _11543 = textureLod(tex11, _11497, 0.0);
                                vec4 _11486 = _11543;
                                float _11658 = (0.25 + (0.0500000007450580596923828125 * _20076)) + _11494;
                                float _11660 = abs(_11543.w - _20076);
                                float _11653;
                                if (_11660 < (2.0 * _11658))
                                {
                                    _11653 = clamp(2.0 - (_11660 / _11658), 0.0, 1.0);
                                }
                                else
                                {
                                    _11653 = 0.0;
                                }
                                if (_11653 < 1.0)
                                {
                                    vec2 _11549 = floor(_11499);
                                    vec2 _11550 = _11499 - _11549;
                                    int _11487 = 0;
                                    vec3 _11489 = vec3(0.0);
                                    float _11488 = 0.0;
                                    float _11670;
                                    for (;;)
                                    {
                                        if (!(_11487 < 4))
                                        {
                                            break;
                                        }
                                        int _11559 = _11487;
                                        vec2 _11565 = vec2(float(_11559 & 1), float(_11559 >> 1));
                                        vec2 _11568 = (_11549 + _11565) + vec2(0.5);
                                        vec4 _11576 = texelFetch(tex11, ivec2(int(_11568.x), int(_11568.y)), 0);
                                        vec2 _11580 = mix(vec2(1.0) - _11550, _11550, _11565);
                                        float _11675 = (0.25 + (0.0500000007450580596923828125 * _20076)) + _11494;
                                        float _11677 = abs(_11576.w - _20076);
                                        if (_11677 < (2.0 * _11675))
                                        {
                                            _11670 = clamp(2.0 - (_11677 / _11675), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _11670 = 0.0;
                                        }
                                        float _11586 = (_11580.x * _11580.y) * _11670;
                                        _11487++;
                                        _11489 += (_11576.xyz * _11586);
                                        _11488 += _11586;
                                        continue;
                                    }
                                    if (_11488 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _11606 = _11486;
                                        vec3 _11609 = mix(_11489 / vec3(_11488), _11606.xyz, vec3(_11653));
                                        vec4 _20686 = _11606;
                                        _20686.x = _11609.x;
                                        _20686.y = _11609.y;
                                        _20686.z = _11609.z;
                                        _11486 = _20686;
                                    }
                                }
                                _11480 = true;
                                _11481 = _11485 + (_11486.xyz * _11484);
                                break;
                            } while(false);
                            _11390 = _11481;
                        }
                        _11389 = vec4(_11390, _20078);
                        break;
                    } while(false);
                    vec3 _11913;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _11913 = _11389.xyz * _11389.w;
                            break;
                        }
                        _11913 = mix(_9244, _11389.xyz, vec3(_11389.w));
                        break;
                    } while(false);
                    float _9407 = 1.0 - clamp(dot(_9297, _9268), 0.0, 1.0);
                    float _9408 = _9407 * _9407;
                    float _9246;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _9246 = 1.0;
                    }
                    else
                    {
                        _9246 = _5513.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _9408) * _9408) * _9407), SceneWater_1.gWaterParams.y);
                    }
                    _5515 = max(_11913 - vec3(1.0), vec3(0.0)) * _9246;
                    vec3 _11969 = clamp(_11913, vec3(0.0), vec3(1.0));
                    vec3 _11937 = _11969 * 12.9200000762939453125;
                    vec3 _11941 = (pow(_11969, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _11931;
                    if (_11969.x <= 0.003130800090730190277099609375)
                    {
                        _11931 = _11937.x;
                    }
                    else
                    {
                        _11931 = _11941.x;
                    }
                    float _11932;
                    if (_11969.y <= 0.003130800090730190277099609375)
                    {
                        _11932 = _11937.y;
                    }
                    else
                    {
                        _11932 = _11941.y;
                    }
                    float _11933;
                    if (_11969.z <= 0.003130800090730190277099609375)
                    {
                        _11933 = _11937.z;
                    }
                    else
                    {
                        _11933 = _11941.z;
                    }
                    _5513 = vec4(vec3(_11931, _11932, _11933), _9246);
                }
            }
        }
        if (STAGES > 3)
        {
            if (S3_TEX != 0)
            {
                if (_6292 == 3)
                {
                    vec3 _11970;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _11970 = vNormal.xyz;
                    }
                    else
                    {
                        _11970 = _5528;
                    }
                    if (dot(_11970, vView.xyz) > 0.0)
                    {
                        _11970 = -_11970;
                    }
                    vec3 _12174 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12210 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12214 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12218 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12219 = cross(_12214, _12218);
                    vec3 _12228 = vec3(dot(_12174, _12219), dot(_12174, cross(_12218, _12210)), dot(_12174, cross(_12210, _12214))) / vec3(dot(_12210, _12219));
                    vec3 _11995 = -vView.xyz;
                    vec3 _12319 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12323 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12327 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12328 = cross(_12323, _12327);
                    vec3 _11997 = normalize(vec3(dot(_11995, _12328), dot(_11995, cross(_12327, _12319)), dot(_11995, cross(_12319, _12323))) / vec3(dot(_12319, _12328)));
                    vec3 _12428 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12432 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12436 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12437 = cross(_12432, _12436);
                    vec3 _12000 = normalize(vec3(dot(_11970, _12437), dot(_11970, cross(_12436, _12428)), dot(_11970, cross(_12428, _12432))) / vec3(dot(_12428, _12437)));
                    vec3 _12005 = normalize(vec3(_12000.xy * 0.00999999977648258209228515625, _12000.z));
                    vec3 _11971;
                    if (abs(_12005.z) < 0.89999997615814208984375)
                    {
                        _11971 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _11971 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _12014 = normalize(cross(_11971, _12005));
                    vec2 _12018 = _6279 * SceneWater_1.gWaterParams.x;
                    vec3 _12026 = normalize((_12005 + (_12014 * _12018.x)) + (cross(_12005, _12014) * _12018.y));
                    vec3 _12028 = reflect(-_11997, _12026);
                    float _12029 = dot(_12028, _12005);
                    vec3 _11972;
                    if (_12029 < 0.0)
                    {
                        _11972 = normalize(_12028 - (_12005 * (2.0 * _12029)));
                    }
                    else
                    {
                        _11972 = _12028;
                    }
                    float _12536 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _12557 = vec4(_12228, 1.0);
                    vec3 _12565 = vec3(dot(_12557, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_12557, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_12557, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _12604 = _12565 + (vec3(dot(_12005, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_12005, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_12005, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_12565.z))));
                    vec3 _12053 = normalize(vec3(dot(_11972, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_11972, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_11972, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _12642 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _19817;
                    float _19818;
                    float _19819;
                    float _19820;
                    float _19821;
                    do
                    {
                        vec2 _19853 = vec2(0.0);
                        float _19854 = 0.0;
                        float _19855 = 0.0;
                        float _19856 = 0.0;
                        float _19857 = 0.0;
                        bool _12664;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _12664 = true;
                        }
                        else
                        {
                            _12664 = _12536 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_12664)
                        {
                            _12664 = true;
                        }
                        else
                        {
                            _12664 = _12604.z <= 0.0500000007450580596923828125;
                        }
                        if (_12664)
                        {
                            _19817 = _19853;
                            _19818 = _19854;
                            _19819 = _19855;
                            _19820 = _19856;
                            _19821 = _19857;
                            break;
                        }
                        float _12719 = _12053.z;
                        float _12665;
                        if (_12719 < 0.0)
                        {
                            _12665 = min(SceneWater_1.gWaterSsr.params.z, (_12604.z - 0.0500000007450580596923828125) / (-_12719));
                        }
                        else
                        {
                            _12665 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_12665 <= 0.0)
                        {
                            _19817 = _19853;
                            _19818 = _19854;
                            _19819 = _19855;
                            _19820 = _19856;
                            _19821 = _19857;
                            break;
                        }
                        vec3 _12736 = _12604 + (_12053 * _12665);
                        float _13025 = _12604.z;
                        vec3 _13046 = vec3((((vec2(((_12604.x * SceneWater_1.gWaterSsr.projection.x) / _13025) + SceneWater_1.gWaterSsr.projection.z, -(((_12604.y * SceneWater_1.gWaterSsr.projection.y) / _13025) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _13025);
                        float _13053 = _12736.z;
                        vec3 _13074 = vec3((((vec2(((_12736.x * SceneWater_1.gWaterSsr.projection.x) / _13053) + SceneWater_1.gWaterSsr.projection.z, -(((_12736.y * SceneWater_1.gWaterSsr.projection.y) / _13053) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _13053);
                        vec2 _12746 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _12748 = _13046.xy;
                        vec2 _12749 = _13074.xy - _12748;
                        float _12750 = length(_12749);
                        float _13078 = _12749.x;
                        float _13075;
                        if (_13078 > 0.0)
                        {
                            _13075 = min(1.0, (_12746.x - _13046.x) / _13078);
                        }
                        else
                        {
                            if (_13078 < 0.0)
                            {
                                _13075 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _13046.x) / _13078);
                            }
                            else
                            {
                                _13075 = 1.0;
                            }
                        }
                        float _13097 = _12749.y;
                        if (_13097 > 0.0)
                        {
                            _13075 = min(_13075, (_12746.y - _13046.y) / _13097);
                        }
                        else
                        {
                            if (_13097 < 0.0)
                            {
                                _13075 = min(_13075, (SceneWater_1.gWaterSsr.viewport.y - _13046.y) / _13097);
                            }
                        }
                        float _13118 = max(_13075, 0.0);
                        if ((_12750 * _13118) < 1.5)
                        {
                            _19817 = _19853;
                            _19818 = _19854;
                            _19819 = _19855;
                            _19820 = _19856;
                            _19821 = _19857;
                            break;
                        }
                        int _12759 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _12668 = -1.0;
                        _12664 = true;
                        bool _12666 = false;
                        float _12669 = _12604.z;
                        float _12670 = 0.0;
                        bool _12667 = true;
                        float _12671 = 0.0;
                        int _12672 = 0;
                        int _12673 = 0;
                        float _12761 = _13046.z;
                        float _12766 = float(_12759);
                        float _12770 = _13074.z - _12761;
                        float _12674;
                        float _12675;
                        bool _12676;
                        bool _12677;
                        bool _12678;
                        bool _12679;
                        bool _12680;
                        bool _12681;
                        bool _12682;
                        bool _12686;
                        float _12687;
                        float _12688;
                        for (;;)
                        {
                            if (!(_12672 < 128))
                            {
                                _12674 = -1.0;
                                break;
                            }
                            if (_12673 >= _12759)
                            {
                                _12674 = -1.0;
                                break;
                            }
                            float _12789 = (((float(_12673) + 1.0) - _12642) / _12766) * _13118;
                            float _12791 = 1.0 / mix(_12761, _13074.z, _12789);
                            float _12794 = (_12668 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_12664)
                            {
                                _12676 = !_12666;
                            }
                            else
                            {
                                _12676 = false;
                            }
                            if (_12676)
                            {
                                _12677 = _12668 > 0.0;
                            }
                            else
                            {
                                _12677 = false;
                            }
                            if (_12677)
                            {
                                _12678 = _12669 < _12794;
                            }
                            else
                            {
                                _12678 = false;
                            }
                            if (_12678)
                            {
                                _12679 = _12794 < _12791;
                            }
                            else
                            {
                                _12679 = false;
                            }
                            if (_12679)
                            {
                                float _12824 = ((1.0 / _12794) - _12761) / _12770;
                                if (_12824 > _12670)
                                {
                                    _12680 = _12824 < _12789;
                                }
                                else
                                {
                                    _12680 = false;
                                }
                                if (_12680)
                                {
                                    _12674 = _12824;
                                    _12675 = _12794;
                                }
                                else
                                {
                                    _12674 = _12789;
                                    _12675 = _12791;
                                }
                            }
                            else
                            {
                                _12680 = _12679;
                                _12674 = _12789;
                                _12675 = _12791;
                            }
                            if (!_12680)
                            {
                                _12673++;
                            }
                            if ((_12674 * _12750) >= 1.5)
                            {
                                float _12846 = _12674;
                                vec2 _12848 = mix(_12748, _13074.xy, vec2(_12846));
                                vec4 _13128 = texelFetch(tex11, ivec2(int(_12848.x), int(_12848.y)), 0);
                                float _13130 = _13128.w;
                                float _12851 = _12675 - _13130;
                                if (_12851 > 0.0)
                                {
                                    _12681 = _12664;
                                }
                                else
                                {
                                    _12681 = false;
                                }
                                if (_12681)
                                {
                                    _12682 = _12851 < (SceneWater_1.gWaterSsr.params.y + abs(_12675 - _12669));
                                }
                                else
                                {
                                    _12682 = false;
                                }
                                if (_12682)
                                {
                                    float _12683 = _12670;
                                    float _12684 = _12674;
                                    int _12685 = 0;
                                    for (;;)
                                    {
                                        if (!(_12685 < 5))
                                        {
                                            break;
                                        }
                                        float _12882 = (_12683 + _12684) * 0.5;
                                        vec2 _12886 = mix(_12748, _13074.xy, vec2(_12882));
                                        if ((1.0 / mix(_12761, _13074.z, _12882)) > texelFetch(tex11, ivec2(int(_12886.x), int(_12886.y)), 0).w)
                                        {
                                            _12687 = _12683;
                                            _12688 = _12882;
                                        }
                                        else
                                        {
                                            _12687 = _12882;
                                            _12688 = _12684;
                                        }
                                        _12683 = _12687;
                                        _12684 = _12688;
                                        _12685++;
                                        continue;
                                    }
                                    float _12904 = 1.0 / mix(_12761, _13074.z, _12683);
                                    float _12907 = 1.0 / mix(_12761, _13074.z, _12684);
                                    vec2 _12912 = mix(_12748, _13074.xy, vec2(_12684));
                                    if ((_12907 - texelFetch(tex11, ivec2(int(_12912.x), int(_12912.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_12907 - _12904)))
                                    {
                                        vec2 _13158 = mix(_12748, _13074.xy, vec2(_12683)) - vec2(0.5);
                                        vec2 _13159 = floor(_13158);
                                        vec2 _13160 = _13158 - _13159;
                                        vec2 _13162 = _13159 + vec2(0.5);
                                        vec2 _13164 = _13159 + vec2(1.5, 0.5);
                                        float _13166 = _13160.x;
                                        vec2 _13168 = _13159 + vec2(0.5, 1.5);
                                        vec2 _13170 = _13159 + vec2(1.5);
                                        float _12922 = _12904 - mix(mix(texelFetch(tex11, ivec2(int(_13162.x), int(_13162.y)), 0).w, texelFetch(tex11, ivec2(int(_13164.x), int(_13164.y)), 0).w, _13166), mix(texelFetch(tex11, ivec2(int(_13168.x), int(_13168.y)), 0).w, texelFetch(tex11, ivec2(int(_13170.x), int(_13170.y)), 0).w, _13166), _13160.y);
                                        vec2 _13226 = mix(_12748, _13074.xy, vec2(_12684)) - vec2(0.5);
                                        vec2 _13227 = floor(_13226);
                                        vec2 _13228 = _13226 - _13227;
                                        vec2 _13230 = _13227 + vec2(0.5);
                                        vec2 _13232 = _13227 + vec2(1.5, 0.5);
                                        float _13234 = _13228.x;
                                        vec2 _13236 = _13227 + vec2(0.5, 1.5);
                                        vec2 _13238 = _13227 + vec2(1.5);
                                        float _12927 = _12907 - mix(mix(texelFetch(tex11, ivec2(int(_13230.x), int(_13230.y)), 0).w, texelFetch(tex11, ivec2(int(_13232.x), int(_13232.y)), 0).w, _13234), mix(texelFetch(tex11, ivec2(int(_13236.x), int(_13236.y)), 0).w, texelFetch(tex11, ivec2(int(_13238.x), int(_13238.y)), 0).w, _13234), _13228.y);
                                        if (_12927 > _12922)
                                        {
                                            _12668 = max(_12683 + ((_12684 - _12683) * clamp((-_12922) / (_12927 - _12922), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _12668 = _12684;
                                        }
                                        _12674 = _12668;
                                        break;
                                    }
                                }
                                bool _12947 = _12851 <= 0.0;
                                if (_12667)
                                {
                                    _12686 = _12947;
                                }
                                else
                                {
                                    _12686 = false;
                                }
                                _12667 = _12686;
                                _12668 = _13130;
                                _12664 = _12947;
                            }
                            if (_12667)
                            {
                                _12671 = _12674;
                            }
                            _12666 = _12680;
                            _12669 = _12675;
                            _12670 = _12674;
                            _12672++;
                            continue;
                        }
                        if (_12674 < 0.0)
                        {
                            float _13297 = _12604.z;
                            float _13298 = _12736.z - _13297;
                            float _13291;
                            if (abs(_13298) > 9.9999997473787516355514526367188e-05)
                            {
                                _13291 = clamp(((1.0 / mix(_12761, _13074.z, _12671)) - _13297) / _13298, 0.0, 1.0);
                            }
                            else
                            {
                                _13291 = _12671;
                            }
                            float _13308 = _13291 * _12665;
                            _19857 = _13308;
                            _19817 = _19853;
                            _19818 = _19854;
                            _19819 = _19855;
                            _19820 = _19856;
                            _19821 = _13308;
                            break;
                        }
                        vec2 _19882 = mix(_12748, _13074.xy, vec2(_12674));
                        float _19883 = 1.0 / mix(_12761, _13074.z, _12674);
                        float _13315 = _12604.z;
                        float _13316 = _12736.z - _13315;
                        float _13309;
                        if (abs(_13316) > 9.9999997473787516355514526367188e-05)
                        {
                            _13309 = clamp(((1.0 / mix(_12761, _13074.z, _12674)) - _13315) / _13316, 0.0, 1.0);
                        }
                        else
                        {
                            _13309 = _12674;
                        }
                        float _13326 = _13309 * _12665;
                        float _19884 = _13326;
                        float _19886 = _13326;
                        vec2 _12993 = min(_19882 - SceneWater_1.gWaterSsr.viewport.xy, _12746 - _19882) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _12675 = clamp(min(_12993.x, _12993.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _12675 = 1.0;
                        }
                        _19817 = _19882;
                        _19818 = _19883;
                        _19819 = _19884;
                        _19820 = ((_12675 * clamp((_12719 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_19884 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _12536));
                        _19821 = _19886;
                        break;
                    } while(false);
                    vec3 _19783;
                    bool _19784;
                    do
                    {
                        vec3 _19796 = _11972;
                        bool _19797 = false;
                        if (_19819 > 0.0)
                        {
                            vec3 _13340 = (_12228 + (_11972 * _19819)) - SceneWater_1.gWaterProbe.xyz;
                            float _13341 = length(_13340);
                            if (_13341 > 0.5)
                            {
                                vec3 _13345 = _13340 / vec3(_13341);
                                _19796 = _13345;
                                _19783 = _13345;
                                _19784 = _19797;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _13373;
                            do
                            {
                                vec3 _13374 = _12228;
                                int _13383 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_13383 == 1)
                                {
                                    vec3 _13393 = _13374;
                                    vec2 _13399 = abs(_13393.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _13404 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_13399.x, _13399.y));
                                    if (_13404 <= 0.0)
                                    {
                                        _13373 = _11972;
                                        break;
                                    }
                                    vec3 _13409 = _13374;
                                    _13409.z = clamp(_13409.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _13374 = _13409;
                                    float _13375;
                                    if (abs(_11972.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13375 = _11972.x;
                                    }
                                    else
                                    {
                                        _13375 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13376;
                                    if (abs(_11972.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13376 = _11972.y;
                                    }
                                    else
                                    {
                                        _13376 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13377;
                                    if (abs(_11972.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13377 = _11972.z;
                                    }
                                    else
                                    {
                                        _13377 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13434 = _13375;
                                    vec3 _13437 = vec3(_13434, _13376, _13377);
                                    vec3 _13444 = max((SceneWater_1.gWaterBoxMax.xyz - _13374) / _13437, (SceneWater_1.gWaterBoxMin.xyz - _13374) / _13437);
                                    float _13449 = min(_13444.x, min(_13444.y, _13444.z));
                                    if (_13449 <= 0.0)
                                    {
                                        _13373 = _11972;
                                        break;
                                    }
                                    vec3 _13457 = normalize((_13374 + (_11972 * _13449)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_11972.z > 0.0)
                                    {
                                        _13375 = _13404 * clamp((_13457.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _13375 = _13404;
                                    }
                                    _13373 = normalize(mix(_11972, _13457, vec3(_13375)));
                                    break;
                                }
                                if (_13383 == 2)
                                {
                                    vec3 _13481;
                                    do
                                    {
                                        vec3 _13485 = _13374 - SceneWater_1.gWaterProbe.xyz;
                                        float _13486 = dot(_13485, _11972);
                                        float _13489 = dot(_13485, _13485) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_13489 >= 0.0)
                                        {
                                            _13481 = _11972;
                                            break;
                                        }
                                        _13481 = normalize(_13485 + (_11972 * ((-_13486) + sqrt(max((_13486 * _13486) - _13489, 0.0)))));
                                        break;
                                    } while(false);
                                    _13373 = _13481;
                                    break;
                                }
                                _13373 = _11972;
                                break;
                            } while(false);
                            _19796 = _13373;
                            _19783 = _13373;
                            _19784 = _19797;
                            break;
                        }
                        _13504 = false;
                        vec3 _13330;
                        bool _13505;
                        do
                        {
                            _13330 = _11972;
                            float _13655 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _13519 = _12228 - SceneWater_1.gWaterProbe.xyz;
                            float _13521 = max(length(_13519), 0.5);
                            float _13506;
                            if (length(_13519) > 0.5)
                            {
                                _13506 = length(_13519) - textureLod(tex10, vec3(_13519.xzy), 0.0).w;
                            }
                            else
                            {
                                _13506 = -1.0;
                            }
                            float _13507;
                            if (_19821 > 0.0)
                            {
                                vec3 _13533 = _13519 + (_11972 * _19821);
                                vec3 _13686 = vec3(_13533.xzy);
                                vec3 _13688;
                                do
                                {
                                    vec3 _13692 = abs(_13686);
                                    float _13693 = _13692.x;
                                    float _13694 = _13692.y;
                                    float _13697 = max(_13693, max(_13694, _13692.z));
                                    vec3 _13699 = _13686 / vec3(_13697);
                                    vec3 _13714 = (((min(floor(((_13699 * 0.5) + vec3(0.5)) * _13655), vec3(_13655 - 1.0)) + vec3(0.5)) / vec3(_13655)) * 2.0) - vec3(1.0);
                                    if (_13693 >= _13697)
                                    {
                                        _13688 = vec3(_13699.x, _13714.yz);
                                        break;
                                    }
                                    if (_13694 >= _13697)
                                    {
                                        _13688 = vec3(_13714.x, _13699.y, _13714.z);
                                        break;
                                    }
                                    _13688 = vec3(_13714.xy, _13699.z);
                                    break;
                                } while(false);
                                _13506 = _19821;
                                _13507 = length(_13533) - textureLod(tex10, _13688, 0.0).w;
                            }
                            else
                            {
                                float _13530 = _13506;
                                _13506 = 0.0;
                                _13507 = _13530;
                            }
                            int _13508 = 1;
                            bool _13509;
                            float _13514;
                            vec3 _13752;
                            vec3 _13816;
                            for (;;)
                            {
                                bool _13538_ladder_break = false;
                                do
                                {
                                    if (!(_13508 <= 12))
                                    {
                                        _13538_ladder_break = true;
                                        break;
                                    }
                                    float _13547 = float(_13508) * 0.07916666567325592041015625;
                                    float _13550 = (_13521 * _13547) / (1.0 - _13547);
                                    if (_13550 <= _13506)
                                    {
                                        break;
                                    }
                                    vec3 _13556 = _13519 + (_11972 * _13550);
                                    vec3 _13750 = vec3(_13556.xzy);
                                    do
                                    {
                                        vec3 _13756 = abs(_13750);
                                        float _13757 = _13756.x;
                                        float _13758 = _13756.y;
                                        float _13761 = max(_13757, max(_13758, _13756.z));
                                        vec3 _13763 = _13750 / vec3(_13761);
                                        vec3 _13778 = (((min(floor(((_13763 * 0.5) + vec3(0.5)) * _13655), vec3(_13655 - 1.0)) + vec3(0.5)) / vec3(_13655)) * 2.0) - vec3(1.0);
                                        if (_13757 >= _13761)
                                        {
                                            _13752 = vec3(_13763.x, _13778.yz);
                                            break;
                                        }
                                        if (_13758 >= _13761)
                                        {
                                            _13752 = vec3(_13778.x, _13763.y, _13778.z);
                                            break;
                                        }
                                        _13752 = vec3(_13778.xy, _13763.z);
                                        break;
                                    } while(false);
                                    float _13744 = length(_13556) - textureLod(tex10, _13752, 0.0).w;
                                    if (_13744 >= 0.0)
                                    {
                                        _13509 = _13507 < 0.0;
                                    }
                                    else
                                    {
                                        _13509 = false;
                                    }
                                    if (_13509)
                                    {
                                        float _13510 = _13506;
                                        float _13511 = _13550;
                                        float _13512 = _13744;
                                        int _13513 = 0;
                                        for (;;)
                                        {
                                            if (!(_13513 < 5))
                                            {
                                                break;
                                            }
                                            float _13576 = _13511;
                                            float _13578 = (_13510 + _13576) * 0.5;
                                            vec3 _13580 = _13519 + (_11972 * _13578);
                                            vec3 _13814 = vec3(_13580.xzy);
                                            do
                                            {
                                                vec3 _13820 = abs(_13814);
                                                float _13821 = _13820.x;
                                                float _13822 = _13820.y;
                                                float _13825 = max(_13821, max(_13822, _13820.z));
                                                vec3 _13827 = _13814 / vec3(_13825);
                                                vec3 _13842 = (((min(floor(((_13827 * 0.5) + vec3(0.5)) * _13655), vec3(_13655 - 1.0)) + vec3(0.5)) / vec3(_13655)) * 2.0) - vec3(1.0);
                                                if (_13821 >= _13825)
                                                {
                                                    _13816 = vec3(_13827.x, _13842.yz);
                                                    break;
                                                }
                                                if (_13822 >= _13825)
                                                {
                                                    _13816 = vec3(_13842.x, _13827.y, _13842.z);
                                                    break;
                                                }
                                                _13816 = vec3(_13842.xy, _13827.z);
                                                break;
                                            } while(false);
                                            float _13808 = length(_13580) - textureLod(tex10, _13816, 0.0).w;
                                            if (_13808 >= 0.0)
                                            {
                                                _13511 = _13578;
                                                _13512 = _13808;
                                            }
                                            else
                                            {
                                                _13510 = _13578;
                                            }
                                            _13513++;
                                            continue;
                                        }
                                        vec3 _13594 = _13519 + (_11972 * _13511);
                                        if (_13512 <= ((0.5 + ((length(_13594) * 12.0) / _13655)) + (_13511 - _13510)))
                                        {
                                            vec3 _13609 = _13519 + (_11972 * _13510);
                                            float _13871 = length(_13609) - textureLod(tex10, vec3(_13609.xzy), 0.0).w;
                                            float _13886 = length(_13594) - textureLod(tex10, vec3(_13594.xzy), 0.0).w;
                                            if (_13886 > _13871)
                                            {
                                                _13514 = max(_13510 + ((_13511 - _13510) * clamp((-_13871) / (_13886 - _13871), -1.0, 2.0)), 0.5 * _13511);
                                            }
                                            else
                                            {
                                                _13514 = _13511;
                                            }
                                            _13330 = _13519 + (_11972 * _13514);
                                            _13504 = true;
                                            _13505 = true;
                                            _13538_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _13506 = _13550;
                                    _13507 = _13744;
                                    break;
                                } while(false);
                                if (_13538_ladder_break)
                                {
                                    break;
                                }
                                _13508++;
                                continue;
                            }
                            if (_13504)
                            {
                                break;
                            }
                            _13504 = true;
                            _13505 = false;
                            break;
                        } while(false);
                        if (_13505)
                        {
                            vec3 _13360 = normalize(_13330);
                            _19796 = _13360;
                            _19783 = _13360;
                            _19784 = _19797;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _19797 = true;
                            vec3 _13894;
                            do
                            {
                                vec3 _13898 = _12228 - SceneWater_1.gWaterFarProbe.xyz;
                                float _13899 = dot(_13898, _11972);
                                float _13902 = dot(_13898, _13898) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_13902 >= 0.0)
                                {
                                    _13894 = _11972;
                                    break;
                                }
                                _13894 = normalize(_13898 + (_11972 * ((-_13899) + sqrt(max((_13899 * _13899) - _13902, 0.0)))));
                                break;
                            } while(false);
                            _19796 = _13894;
                        }
                        _19783 = _19796;
                        _19784 = _19797;
                        break;
                    } while(false);
                    vec3 _13922 = vec3(_19783.xzy);
                    float _13937 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _13939;
                    do
                    {
                        if (_19784)
                        {
                            _13939 = textureLod(tex14, _13922, _13937);
                            break;
                        }
                        _13939 = textureLod(tex10, _13922, _13937);
                        break;
                    } while(false);
                    vec3 _11973;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _13959 = vec2(max(_12536, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _19756 = _11972;
                        vec3 _19757 = _12005;
                        vec2 _19760 = _13959 * _13959;
                        vec3 _13966 = _12005 - (_11972 * dot(_12005, _11972));
                        float _13967 = length(_13966);
                        vec3 _13954;
                        if (_13967 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_11972.z) < 0.89999997615814208984375)
                            {
                                _13954 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _13954 = vec3(1.0, 0.0, 0.0);
                            }
                            _13954 = normalize(cross(cross(_11972, _13954), _11972));
                        }
                        else
                        {
                            _13954 = _13966 / vec3(_13967);
                        }
                        vec3 _13988 = cross(_11972, _13954);
                        int _11974 = 0;
                        _11973 = _13939.xyz;
                        vec3 _13998;
                        bool _13999;
                        vec3 _14000;
                        for (;;)
                        {
                            if (!(_11974 < 32))
                            {
                                break;
                            }
                            if (_11974 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _14005 = SceneWater_1.gWaterLights.data[_11974].xyz - _12228;
                                float _14006 = length(_14005);
                                if (_14006 < 0.00999999977648258209228515625)
                                {
                                    _13998 = vec3(0.0);
                                    break;
                                }
                                vec3 _14011 = _14005 / vec3(_14006);
                                float _14013 = dot(_14011, _19756);
                                float _14017 = clamp(dot(_14011, _19757) * 20.0, 0.0, 1.0);
                                if (_14013 < 0.001000000047497451305389404296875)
                                {
                                    _13999 = true;
                                }
                                else
                                {
                                    _13999 = _14017 <= 0.0;
                                }
                                if (_13999)
                                {
                                    _13998 = vec3(0.0);
                                    break;
                                }
                                float _14029 = atan(SceneWater_1.gWaterLights.data[_11974].w / max(_14006, 5.0));
                                float _14030 = _14029 * _14029;
                                vec2 _14033 = _19760 + vec2(_14030);
                                vec2 _14040 = vec2(dot(_14011, _13988), dot(_14011, _13954)) / vec2(_14013);
                                float _14041 = _14040.x;
                                float _14043 = _14033.x;
                                float _14046 = _14040.y;
                                float _14048 = _14033.y;
                                float _14050 = (1.0 + ((_14041 * _14041) / _14043)) + ((_14046 * _14046) / _14048);
                                vec3 _14061 = SceneWater_1.gWaterLightColors.data[_11974].xyz * ((_14030 * _14017) / (((((sqrt(_14043 * _14048) * _14050) * _14050) * _14013) * _14013) * _14013));
                                if (max(_14061.x, max(_14061.y, _14061.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _13998 = vec3(0.0);
                                    break;
                                }
                                vec3 _14070 = SceneWater_1.gWaterLights.data[_11974].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _14071 = length(_14070);
                                if (_14071 > 0.00999999977648258209228515625)
                                {
                                    _14000 = _14061 * clamp(((textureLod(tex10, vec3((_14070 / vec3(_14071)).xzy), 0.0).w - _14071) / max(SceneWater_1.gWaterLightColors.data[_11974].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _14000 = _14061;
                                }
                                _13998 = _14000;
                                break;
                            } while(false);
                            _11974++;
                            _11973 += _13998;
                            continue;
                        }
                    }
                    else
                    {
                        _11973 = _13939.xyz;
                    }
                    vec4 _14118;
                    do
                    {
                        if (_19820 <= 0.0)
                        {
                            _14118 = vec4(0.0);
                            break;
                        }
                        float _14135 = ((_12536 * SceneWater_1.gWaterSsr.fade.y) * _19819) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19818, 0.0500000007450580596923828125)));
                        vec3 _14119;
                        if (false)
                        {
                            float _14151 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _14160 = clamp(log2(max(max(_14135, _14135 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _14120 = 0;
                            _14119 = vec3(0.0);
                            vec3 _14417;
                            float _14572;
                            float _14589;
                            float _14606;
                            for (;;)
                            {
                                if (!(_14120 < 4))
                                {
                                    break;
                                }
                                vec2 _14181 = vec2(_19817.x, clamp(_19817.y + ((((float(_14120) + _12642) * 0.5) - 1.0) * _14135), SceneWater_1.gWaterSsr.viewport.y, _14151));
                                _14416 = false;
                                do
                                {
                                    float _14430 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19818, 0.0500000007450580596923828125)));
                                    vec2 _14433 = _14181 / SceneWater_1.gWaterSsr.target.xy;
                                    int _14418 = 0;
                                    float _14419 = _14160;
                                    float _14420 = 1.0;
                                    vec3 _14421 = vec3(0.0);
                                    vec2 _14435 = _14181 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_14418 < 8))
                                        {
                                            break;
                                        }
                                        if (_14419 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _14449 = _14419;
                                        vec4 _14450 = textureLod(tex11, _14433, _14449);
                                        float _14577 = (0.25 + (0.0500000007450580596923828125 * _19818)) + (exp2(_14449) * _14430);
                                        float _14579 = abs(_14450.w - _19818);
                                        if (_14579 < (2.0 * _14577))
                                        {
                                            _14572 = clamp(2.0 - (_14579 / _14577), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _14572 = 0.0;
                                        }
                                        float _14457 = _14420;
                                        float _14458 = _14572 * _14457;
                                        vec3 _14462 = _14421 + (_14450.xyz * _14458);
                                        float _14464 = _14457 - _14458;
                                        if (_14464 <= 0.001000000047497451305389404296875)
                                        {
                                            _14416 = true;
                                            _14417 = _14462;
                                            break;
                                        }
                                        _14418++;
                                        _14419 -= 1.0;
                                        _14420 = _14464;
                                        _14421 = _14462;
                                        continue;
                                    }
                                    if (_14416)
                                    {
                                        break;
                                    }
                                    vec4 _14479 = textureLod(tex11, _14433, 0.0);
                                    vec4 _14422 = _14479;
                                    float _14594 = (0.25 + (0.0500000007450580596923828125 * _19818)) + _14430;
                                    float _14596 = abs(_14479.w - _19818);
                                    if (_14596 < (2.0 * _14594))
                                    {
                                        _14589 = clamp(2.0 - (_14596 / _14594), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _14589 = 0.0;
                                    }
                                    if (_14589 < 1.0)
                                    {
                                        vec2 _14485 = floor(_14435);
                                        vec2 _14486 = _14435 - _14485;
                                        int _14423 = 0;
                                        vec3 _14425 = vec3(0.0);
                                        float _14424 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_14423 < 4))
                                            {
                                                break;
                                            }
                                            int _14495 = _14423;
                                            vec2 _14501 = vec2(float(_14495 & 1), float(_14495 >> 1));
                                            vec2 _14504 = (_14485 + _14501) + vec2(0.5);
                                            vec4 _14512 = texelFetch(tex11, ivec2(int(_14504.x), int(_14504.y)), 0);
                                            vec2 _14516 = mix(vec2(1.0) - _14486, _14486, _14501);
                                            float _14611 = (0.25 + (0.0500000007450580596923828125 * _19818)) + _14430;
                                            float _14613 = abs(_14512.w - _19818);
                                            if (_14613 < (2.0 * _14611))
                                            {
                                                _14606 = clamp(2.0 - (_14613 / _14611), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _14606 = 0.0;
                                            }
                                            float _14522 = (_14516.x * _14516.y) * _14606;
                                            _14423++;
                                            _14425 += (_14512.xyz * _14522);
                                            _14424 += _14522;
                                            continue;
                                        }
                                        if (_14424 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _14542 = _14422;
                                            vec3 _14545 = mix(_14425 / vec3(_14424), _14542.xyz, vec3(_14589));
                                            vec4 _20706 = _14542;
                                            _20706.x = _14545.x;
                                            _20706.y = _14545.y;
                                            _20706.z = _14545.z;
                                            _14422 = _20706;
                                        }
                                    }
                                    _14416 = true;
                                    _14417 = _14421 + (_14422.xyz * _14420);
                                    break;
                                } while(false);
                                _14120++;
                                _14119 += _14417;
                                continue;
                            }
                            _14119 *= vec3(0.25);
                        }
                        else
                        {
                            _14209 = false;
                            vec3 _14210;
                            do
                            {
                                float _14223 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19818, 0.0500000007450580596923828125)));
                                vec2 _14226 = _19817 / SceneWater_1.gWaterSsr.target.xy;
                                int _14211 = 0;
                                float _14212 = clamp(log2(max(_14135, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _14213 = 1.0;
                                vec3 _14214 = vec3(0.0);
                                vec2 _14228 = _19817 - vec2(0.5);
                                float _14365;
                                for (;;)
                                {
                                    if (!(_14211 < 8))
                                    {
                                        break;
                                    }
                                    if (_14212 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _14242 = _14212;
                                    vec4 _14243 = textureLod(tex11, _14226, _14242);
                                    float _14370 = (0.25 + (0.0500000007450580596923828125 * _19818)) + (exp2(_14242) * _14223);
                                    float _14372 = abs(_14243.w - _19818);
                                    if (_14372 < (2.0 * _14370))
                                    {
                                        _14365 = clamp(2.0 - (_14372 / _14370), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _14365 = 0.0;
                                    }
                                    float _14250 = _14213;
                                    float _14251 = _14365 * _14250;
                                    vec3 _14255 = _14214 + (_14243.xyz * _14251);
                                    float _14257 = _14250 - _14251;
                                    if (_14257 <= 0.001000000047497451305389404296875)
                                    {
                                        _14209 = true;
                                        _14210 = _14255;
                                        break;
                                    }
                                    _14211++;
                                    _14212 -= 1.0;
                                    _14213 = _14257;
                                    _14214 = _14255;
                                    continue;
                                }
                                if (_14209)
                                {
                                    break;
                                }
                                vec4 _14272 = textureLod(tex11, _14226, 0.0);
                                vec4 _14215 = _14272;
                                float _14387 = (0.25 + (0.0500000007450580596923828125 * _19818)) + _14223;
                                float _14389 = abs(_14272.w - _19818);
                                float _14382;
                                if (_14389 < (2.0 * _14387))
                                {
                                    _14382 = clamp(2.0 - (_14389 / _14387), 0.0, 1.0);
                                }
                                else
                                {
                                    _14382 = 0.0;
                                }
                                if (_14382 < 1.0)
                                {
                                    vec2 _14278 = floor(_14228);
                                    vec2 _14279 = _14228 - _14278;
                                    int _14216 = 0;
                                    vec3 _14218 = vec3(0.0);
                                    float _14217 = 0.0;
                                    float _14399;
                                    for (;;)
                                    {
                                        if (!(_14216 < 4))
                                        {
                                            break;
                                        }
                                        int _14288 = _14216;
                                        vec2 _14294 = vec2(float(_14288 & 1), float(_14288 >> 1));
                                        vec2 _14297 = (_14278 + _14294) + vec2(0.5);
                                        vec4 _14305 = texelFetch(tex11, ivec2(int(_14297.x), int(_14297.y)), 0);
                                        vec2 _14309 = mix(vec2(1.0) - _14279, _14279, _14294);
                                        float _14404 = (0.25 + (0.0500000007450580596923828125 * _19818)) + _14223;
                                        float _14406 = abs(_14305.w - _19818);
                                        if (_14406 < (2.0 * _14404))
                                        {
                                            _14399 = clamp(2.0 - (_14406 / _14404), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _14399 = 0.0;
                                        }
                                        float _14315 = (_14309.x * _14309.y) * _14399;
                                        _14216++;
                                        _14218 += (_14305.xyz * _14315);
                                        _14217 += _14315;
                                        continue;
                                    }
                                    if (_14217 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _14335 = _14215;
                                        vec3 _14338 = mix(_14218 / vec3(_14217), _14335.xyz, vec3(_14382));
                                        vec4 _20700 = _14335;
                                        _20700.x = _14338.x;
                                        _20700.y = _14338.y;
                                        _20700.z = _14338.z;
                                        _14215 = _20700;
                                    }
                                }
                                _14209 = true;
                                _14210 = _14214 + (_14215.xyz * _14213);
                                break;
                            } while(false);
                            _14119 = _14210;
                        }
                        _14118 = vec4(_14119, _19820);
                        break;
                    } while(false);
                    vec3 _14642;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _14642 = _14118.xyz * _14118.w;
                            break;
                        }
                        _14642 = mix(_11973, _14118.xyz, vec3(_14118.w));
                        break;
                    } while(false);
                    float _12136 = 1.0 - clamp(dot(_12026, _11997), 0.0, 1.0);
                    float _12137 = _12136 * _12136;
                    float _11975;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _11975 = 1.0;
                    }
                    else
                    {
                        _11975 = _5514.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _12137) * _12137) * _12136), SceneWater_1.gWaterParams.y);
                    }
                    _5515 = max(_14642 - vec3(1.0), vec3(0.0)) * _11975;
                    vec3 _14698 = clamp(_14642, vec3(0.0), vec3(1.0));
                    vec3 _14666 = _14698 * 12.9200000762939453125;
                    vec3 _14670 = (pow(_14698, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _14660;
                    if (_14698.x <= 0.003130800090730190277099609375)
                    {
                        _14660 = _14666.x;
                    }
                    else
                    {
                        _14660 = _14670.x;
                    }
                    float _14661;
                    if (_14698.y <= 0.003130800090730190277099609375)
                    {
                        _14661 = _14666.y;
                    }
                    else
                    {
                        _14661 = _14670.y;
                    }
                    float _14662;
                    if (_14698.z <= 0.003130800090730190277099609375)
                    {
                        _14662 = _14666.z;
                    }
                    else
                    {
                        _14662 = _14670.z;
                    }
                    _5514 = vec4(vec3(_14660, _14661, _14662), _11975);
                }
            }
        }
        break;
    } while(false);
    if (lit)
    {
        _5506 = _203;
    }
    else
    {
        _5506 = vDiffuse;
    }
    vec4 _14699;
    if (STAGES > 0)
    {
        int _14739 = S0_COLOR_ARG1 & 15;
        vec4 _14736;
        if (_14739 == 0)
        {
            _14736 = _5506;
        }
        else
        {
            if (_14739 == 2)
            {
                _14736 = _6015;
            }
            else
            {
                if (_14739 == 3)
                {
                    _14736 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14736 = _5506;
                }
            }
        }
        int _14756 = S0_COLOR_ARG2 & 15;
        vec4 _14753;
        if (_14756 == 0)
        {
            _14753 = _5506;
        }
        else
        {
            if (_14756 == 2)
            {
                _14753 = _6015;
            }
            else
            {
                if (_14756 == 3)
                {
                    _14753 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14753 = _5506;
                }
            }
        }
        vec4 _14770;
        if (S0_COLOR_OP == 2)
        {
            _14770 = _14736;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _14770 = _14753;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _14770 = _14736 * _14753;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _14770 = (_14736 * _14753) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _14770 = _14736 + _14753;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _14770 = mix(_14753, _14736, vec4(_6015.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _14770 = mix(_14753, _14736, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _14770 = mix(_14753, _14736, vec4(_5506.w));
                                    }
                                    else
                                    {
                                        _14770 = _5506;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _14822 = S0_ALPHA_ARG1 & 15;
        vec4 _14819;
        if (_14822 == 0)
        {
            _14819 = _5506;
        }
        else
        {
            if (_14822 == 2)
            {
                _14819 = _6015;
            }
            else
            {
                if (_14822 == 3)
                {
                    _14819 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14819 = _5506;
                }
            }
        }
        int _14839 = S0_ALPHA_ARG2 & 15;
        vec4 _14836;
        if (_14839 == 0)
        {
            _14836 = _5506;
        }
        else
        {
            if (_14839 == 2)
            {
                _14836 = _6015;
            }
            else
            {
                if (_14839 == 3)
                {
                    _14836 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14836 = _5506;
                }
            }
        }
        vec4 _14853;
        if (S0_ALPHA_OP == 2)
        {
            _14853 = _14819;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _14853 = _14836;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _14853 = _14819 * _14836;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _14853 = (_14819 * _14836) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _14853 = _14819 + _14836;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _14853 = mix(_14836, _14819, vec4(_6015.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _14853 = mix(_14836, _14819, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _14853 = mix(_14836, _14819, vec4(_5506.w));
                                    }
                                    else
                                    {
                                        _14853 = _5506;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14699 = vec4(_14770.xyz, _14853.w);
    }
    else
    {
        _14699 = _5506;
    }
    if (STAGES > 1)
    {
        int _14916 = S1_COLOR_ARG1 & 15;
        vec4 _14913;
        if (_14916 == 0)
        {
            _14913 = _5506;
        }
        else
        {
            if (_14916 == 2)
            {
                _14913 = _5512;
            }
            else
            {
                if (_14916 == 3)
                {
                    _14913 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14913 = _14699;
                }
            }
        }
        int _14933 = S1_COLOR_ARG2 & 15;
        vec4 _14930;
        if (_14933 == 0)
        {
            _14930 = _5506;
        }
        else
        {
            if (_14933 == 2)
            {
                _14930 = _5512;
            }
            else
            {
                if (_14933 == 3)
                {
                    _14930 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14930 = _14699;
                }
            }
        }
        vec4 _14947;
        if (S1_COLOR_OP == 2)
        {
            _14947 = _14913;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _14947 = _14930;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _14947 = _14913 * _14930;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _14947 = (_14913 * _14930) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _14947 = _14913 + _14930;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _14947 = mix(_14930, _14913, vec4(_5512.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _14947 = mix(_14930, _14913, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _14947 = mix(_14930, _14913, vec4(_14699.w));
                                    }
                                    else
                                    {
                                        _14947 = _14699;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _14999 = S1_ALPHA_ARG1 & 15;
        vec4 _14996;
        if (_14999 == 0)
        {
            _14996 = _5506;
        }
        else
        {
            if (_14999 == 2)
            {
                _14996 = _5512;
            }
            else
            {
                if (_14999 == 3)
                {
                    _14996 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14996 = _14699;
                }
            }
        }
        int _15016 = S1_ALPHA_ARG2 & 15;
        vec4 _15013;
        if (_15016 == 0)
        {
            _15013 = _5506;
        }
        else
        {
            if (_15016 == 2)
            {
                _15013 = _5512;
            }
            else
            {
                if (_15016 == 3)
                {
                    _15013 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15013 = _14699;
                }
            }
        }
        vec4 _15030;
        if (S1_ALPHA_OP == 2)
        {
            _15030 = _14996;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _15030 = _15013;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _15030 = _14996 * _15013;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _15030 = (_14996 * _15013) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _15030 = _14996 + _15013;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _15030 = mix(_15013, _14996, vec4(_5512.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _15030 = mix(_15013, _14996, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _15030 = mix(_15013, _14996, vec4(_14699.w));
                                    }
                                    else
                                    {
                                        _15030 = _14699;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14699 = vec4(_14947.xyz, _15030.w);
    }
    if (STAGES > 2)
    {
        int _15093 = S2_COLOR_ARG1 & 15;
        vec4 _15090;
        if (_15093 == 0)
        {
            _15090 = _5506;
        }
        else
        {
            if (_15093 == 2)
            {
                _15090 = _5513;
            }
            else
            {
                if (_15093 == 3)
                {
                    _15090 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15090 = _14699;
                }
            }
        }
        int _15110 = S2_COLOR_ARG2 & 15;
        vec4 _15107;
        if (_15110 == 0)
        {
            _15107 = _5506;
        }
        else
        {
            if (_15110 == 2)
            {
                _15107 = _5513;
            }
            else
            {
                if (_15110 == 3)
                {
                    _15107 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15107 = _14699;
                }
            }
        }
        vec4 _15124;
        if (S2_COLOR_OP == 2)
        {
            _15124 = _15090;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _15124 = _15107;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _15124 = _15090 * _15107;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _15124 = (_15090 * _15107) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _15124 = _15090 + _15107;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _15124 = mix(_15107, _15090, vec4(_5513.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _15124 = mix(_15107, _15090, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _15124 = mix(_15107, _15090, vec4(_14699.w));
                                    }
                                    else
                                    {
                                        _15124 = _14699;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15176 = S2_ALPHA_ARG1 & 15;
        vec4 _15173;
        if (_15176 == 0)
        {
            _15173 = _5506;
        }
        else
        {
            if (_15176 == 2)
            {
                _15173 = _5513;
            }
            else
            {
                if (_15176 == 3)
                {
                    _15173 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15173 = _14699;
                }
            }
        }
        int _15193 = S2_ALPHA_ARG2 & 15;
        vec4 _15190;
        if (_15193 == 0)
        {
            _15190 = _5506;
        }
        else
        {
            if (_15193 == 2)
            {
                _15190 = _5513;
            }
            else
            {
                if (_15193 == 3)
                {
                    _15190 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15190 = _14699;
                }
            }
        }
        vec4 _15207;
        if (S2_ALPHA_OP == 2)
        {
            _15207 = _15173;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _15207 = _15190;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _15207 = _15173 * _15190;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _15207 = (_15173 * _15190) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _15207 = _15173 + _15190;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _15207 = mix(_15190, _15173, vec4(_5513.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _15207 = mix(_15190, _15173, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _15207 = mix(_15190, _15173, vec4(_14699.w));
                                    }
                                    else
                                    {
                                        _15207 = _14699;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14699 = vec4(_15124.xyz, _15207.w);
    }
    if (STAGES > 3)
    {
        int _15270 = S3_COLOR_ARG1 & 15;
        vec4 _15267;
        if (_15270 == 0)
        {
            _15267 = _5506;
        }
        else
        {
            if (_15270 == 2)
            {
                _15267 = _5514;
            }
            else
            {
                if (_15270 == 3)
                {
                    _15267 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15267 = _14699;
                }
            }
        }
        int _15287 = S3_COLOR_ARG2 & 15;
        vec4 _15284;
        if (_15287 == 0)
        {
            _15284 = _5506;
        }
        else
        {
            if (_15287 == 2)
            {
                _15284 = _5514;
            }
            else
            {
                if (_15287 == 3)
                {
                    _15284 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15284 = _14699;
                }
            }
        }
        vec4 _15301;
        if (S3_COLOR_OP == 2)
        {
            _15301 = _15267;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _15301 = _15284;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _15301 = _15267 * _15284;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _15301 = (_15267 * _15284) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _15301 = _15267 + _15284;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _15301 = mix(_15284, _15267, vec4(_5514.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _15301 = mix(_15284, _15267, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _15301 = mix(_15284, _15267, vec4(_14699.w));
                                    }
                                    else
                                    {
                                        _15301 = _14699;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15353 = S3_ALPHA_ARG1 & 15;
        vec4 _15350;
        if (_15353 == 0)
        {
            _15350 = _5506;
        }
        else
        {
            if (_15353 == 2)
            {
                _15350 = _5514;
            }
            else
            {
                if (_15353 == 3)
                {
                    _15350 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15350 = _14699;
                }
            }
        }
        int _15370 = S3_ALPHA_ARG2 & 15;
        vec4 _15367;
        if (_15370 == 0)
        {
            _15367 = _5506;
        }
        else
        {
            if (_15370 == 2)
            {
                _15367 = _5514;
            }
            else
            {
                if (_15370 == 3)
                {
                    _15367 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15367 = _14699;
                }
            }
        }
        vec4 _15384;
        if (S3_ALPHA_OP == 2)
        {
            _15384 = _15350;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _15384 = _15367;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _15384 = _15350 * _15367;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _15384 = (_15350 * _15367) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _15384 = _15350 + _15367;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _15384 = mix(_15367, _15350, vec4(_5514.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _15384 = mix(_15367, _15350, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _15384 = mix(_15367, _15350, vec4(_14699.w));
                                    }
                                    else
                                    {
                                        _15384 = _14699;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14699 = vec4(_15301.xyz, _15384.w);
    }
    vec4 _20493 = _14699;
    vec4 _20494 = _14699;
    vec4 _20495 = _14699;
    vec3 _20496 = _5515;
    if (lit)
    {
        vec4 _5704 = vec4(0.0, 0.0, 0.0, _5458);
        vec4 _15433;
        if (STAGES > 0)
        {
            int _15473 = S0_COLOR_ARG1 & 15;
            vec4 _15470;
            if (_15473 == 0)
            {
                _15470 = _5704;
            }
            else
            {
                if (_15473 == 2)
                {
                    _15470 = _6015;
                }
                else
                {
                    if (_15473 == 3)
                    {
                        _15470 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15470 = _5704;
                    }
                }
            }
            int _15490 = S0_COLOR_ARG2 & 15;
            vec4 _15487;
            if (_15490 == 0)
            {
                _15487 = _5704;
            }
            else
            {
                if (_15490 == 2)
                {
                    _15487 = _6015;
                }
                else
                {
                    if (_15490 == 3)
                    {
                        _15487 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15487 = _5704;
                    }
                }
            }
            vec4 _15504;
            if (S0_COLOR_OP == 2)
            {
                _15504 = _15470;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _15504 = _15487;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _15504 = _15470 * _15487;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _15504 = (_15470 * _15487) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _15504 = _15470 + _15487;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _15504 = mix(_15487, _15470, vec4(_6015.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _15504 = mix(_15487, _15470, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _15504 = mix(_15487, _15470, vec4(_5458));
                                        }
                                        else
                                        {
                                            _15504 = _5704;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15556 = S0_ALPHA_ARG1 & 15;
            vec4 _15553;
            if (_15556 == 0)
            {
                _15553 = _5704;
            }
            else
            {
                if (_15556 == 2)
                {
                    _15553 = _6015;
                }
                else
                {
                    if (_15556 == 3)
                    {
                        _15553 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15553 = _5704;
                    }
                }
            }
            int _15573 = S0_ALPHA_ARG2 & 15;
            vec4 _15570;
            if (_15573 == 0)
            {
                _15570 = _5704;
            }
            else
            {
                if (_15573 == 2)
                {
                    _15570 = _6015;
                }
                else
                {
                    if (_15573 == 3)
                    {
                        _15570 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15570 = _5704;
                    }
                }
            }
            vec4 _15587;
            if (S0_ALPHA_OP == 2)
            {
                _15587 = _15553;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _15587 = _15570;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _15587 = _15553 * _15570;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _15587 = (_15553 * _15570) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _15587 = _15553 + _15570;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _15587 = mix(_15570, _15553, vec4(_6015.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _15587 = mix(_15570, _15553, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _15587 = mix(_15570, _15553, vec4(_5458));
                                        }
                                        else
                                        {
                                            _15587 = _5704;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15433 = vec4(_15504.xyz, _15587.w);
        }
        else
        {
            _15433 = _5704;
        }
        if (STAGES > 1)
        {
            int _15650 = S1_COLOR_ARG1 & 15;
            vec4 _15647;
            if (_15650 == 0)
            {
                _15647 = _5704;
            }
            else
            {
                if (_15650 == 2)
                {
                    _15647 = _5512;
                }
                else
                {
                    if (_15650 == 3)
                    {
                        _15647 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15647 = _15433;
                    }
                }
            }
            int _15667 = S1_COLOR_ARG2 & 15;
            vec4 _15664;
            if (_15667 == 0)
            {
                _15664 = _5704;
            }
            else
            {
                if (_15667 == 2)
                {
                    _15664 = _5512;
                }
                else
                {
                    if (_15667 == 3)
                    {
                        _15664 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15664 = _15433;
                    }
                }
            }
            vec4 _15681;
            if (S1_COLOR_OP == 2)
            {
                _15681 = _15647;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _15681 = _15664;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _15681 = _15647 * _15664;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _15681 = (_15647 * _15664) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _15681 = _15647 + _15664;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _15681 = mix(_15664, _15647, vec4(_5512.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _15681 = mix(_15664, _15647, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _15681 = mix(_15664, _15647, vec4(_15433.w));
                                        }
                                        else
                                        {
                                            _15681 = _15433;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15733 = S1_ALPHA_ARG1 & 15;
            vec4 _15730;
            if (_15733 == 0)
            {
                _15730 = _5704;
            }
            else
            {
                if (_15733 == 2)
                {
                    _15730 = _5512;
                }
                else
                {
                    if (_15733 == 3)
                    {
                        _15730 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15730 = _15433;
                    }
                }
            }
            int _15750 = S1_ALPHA_ARG2 & 15;
            vec4 _15747;
            if (_15750 == 0)
            {
                _15747 = _5704;
            }
            else
            {
                if (_15750 == 2)
                {
                    _15747 = _5512;
                }
                else
                {
                    if (_15750 == 3)
                    {
                        _15747 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15747 = _15433;
                    }
                }
            }
            vec4 _15764;
            if (S1_ALPHA_OP == 2)
            {
                _15764 = _15730;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _15764 = _15747;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _15764 = _15730 * _15747;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _15764 = (_15730 * _15747) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _15764 = _15730 + _15747;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _15764 = mix(_15747, _15730, vec4(_5512.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _15764 = mix(_15747, _15730, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _15764 = mix(_15747, _15730, vec4(_15433.w));
                                        }
                                        else
                                        {
                                            _15764 = _15433;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15433 = vec4(_15681.xyz, _15764.w);
        }
        if (STAGES > 2)
        {
            int _15827 = S2_COLOR_ARG1 & 15;
            vec4 _15824;
            if (_15827 == 0)
            {
                _15824 = _5704;
            }
            else
            {
                if (_15827 == 2)
                {
                    _15824 = _5513;
                }
                else
                {
                    if (_15827 == 3)
                    {
                        _15824 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15824 = _15433;
                    }
                }
            }
            int _15844 = S2_COLOR_ARG2 & 15;
            vec4 _15841;
            if (_15844 == 0)
            {
                _15841 = _5704;
            }
            else
            {
                if (_15844 == 2)
                {
                    _15841 = _5513;
                }
                else
                {
                    if (_15844 == 3)
                    {
                        _15841 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15841 = _15433;
                    }
                }
            }
            vec4 _15858;
            if (S2_COLOR_OP == 2)
            {
                _15858 = _15824;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _15858 = _15841;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _15858 = _15824 * _15841;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _15858 = (_15824 * _15841) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _15858 = _15824 + _15841;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _15858 = mix(_15841, _15824, vec4(_5513.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _15858 = mix(_15841, _15824, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _15858 = mix(_15841, _15824, vec4(_15433.w));
                                        }
                                        else
                                        {
                                            _15858 = _15433;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15910 = S2_ALPHA_ARG1 & 15;
            vec4 _15907;
            if (_15910 == 0)
            {
                _15907 = _5704;
            }
            else
            {
                if (_15910 == 2)
                {
                    _15907 = _5513;
                }
                else
                {
                    if (_15910 == 3)
                    {
                        _15907 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15907 = _15433;
                    }
                }
            }
            int _15927 = S2_ALPHA_ARG2 & 15;
            vec4 _15924;
            if (_15927 == 0)
            {
                _15924 = _5704;
            }
            else
            {
                if (_15927 == 2)
                {
                    _15924 = _5513;
                }
                else
                {
                    if (_15927 == 3)
                    {
                        _15924 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15924 = _15433;
                    }
                }
            }
            vec4 _15941;
            if (S2_ALPHA_OP == 2)
            {
                _15941 = _15907;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _15941 = _15924;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _15941 = _15907 * _15924;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _15941 = (_15907 * _15924) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _15941 = _15907 + _15924;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _15941 = mix(_15924, _15907, vec4(_5513.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _15941 = mix(_15924, _15907, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _15941 = mix(_15924, _15907, vec4(_15433.w));
                                        }
                                        else
                                        {
                                            _15941 = _15433;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15433 = vec4(_15858.xyz, _15941.w);
        }
        if (STAGES > 3)
        {
            int _16004 = S3_COLOR_ARG1 & 15;
            vec4 _16001;
            if (_16004 == 0)
            {
                _16001 = _5704;
            }
            else
            {
                if (_16004 == 2)
                {
                    _16001 = _5514;
                }
                else
                {
                    if (_16004 == 3)
                    {
                        _16001 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16001 = _15433;
                    }
                }
            }
            int _16021 = S3_COLOR_ARG2 & 15;
            vec4 _16018;
            if (_16021 == 0)
            {
                _16018 = _5704;
            }
            else
            {
                if (_16021 == 2)
                {
                    _16018 = _5514;
                }
                else
                {
                    if (_16021 == 3)
                    {
                        _16018 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16018 = _15433;
                    }
                }
            }
            vec4 _16035;
            if (S3_COLOR_OP == 2)
            {
                _16035 = _16001;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _16035 = _16018;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _16035 = _16001 * _16018;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _16035 = (_16001 * _16018) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _16035 = _16001 + _16018;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _16035 = mix(_16018, _16001, vec4(_5514.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _16035 = mix(_16018, _16001, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _16035 = mix(_16018, _16001, vec4(_15433.w));
                                        }
                                        else
                                        {
                                            _16035 = _15433;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16087 = S3_ALPHA_ARG1 & 15;
            vec4 _16084;
            if (_16087 == 0)
            {
                _16084 = _5704;
            }
            else
            {
                if (_16087 == 2)
                {
                    _16084 = _5514;
                }
                else
                {
                    if (_16087 == 3)
                    {
                        _16084 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16084 = _15433;
                    }
                }
            }
            int _16104 = S3_ALPHA_ARG2 & 15;
            vec4 _16101;
            if (_16104 == 0)
            {
                _16101 = _5704;
            }
            else
            {
                if (_16104 == 2)
                {
                    _16101 = _5514;
                }
                else
                {
                    if (_16104 == 3)
                    {
                        _16101 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16101 = _15433;
                    }
                }
            }
            vec4 _16118;
            if (S3_ALPHA_OP == 2)
            {
                _16118 = _16084;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _16118 = _16101;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _16118 = _16084 * _16101;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _16118 = (_16084 * _16101) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _16118 = _16084 + _16101;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _16118 = mix(_16101, _16084, vec4(_5514.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _16118 = mix(_16101, _16084, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _16118 = mix(_16101, _16084, vec4(_15433.w));
                                        }
                                        else
                                        {
                                            _16118 = _15433;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15433 = vec4(_16035.xyz, _16118.w);
        }
        _20494 = _15433;
        vec4 _16168;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _16168 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _5458);
                break;
            }
            _16168 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _5458);
            break;
        } while(false);
        vec4 _16212;
        if (STAGES > 0)
        {
            int _16252 = S0_COLOR_ARG1 & 15;
            vec4 _16249;
            if (_16252 == 0)
            {
                _16249 = _16168;
            }
            else
            {
                if (_16252 == 2)
                {
                    _16249 = _6015;
                }
                else
                {
                    if (_16252 == 3)
                    {
                        _16249 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16249 = _16168;
                    }
                }
            }
            int _16269 = S0_COLOR_ARG2 & 15;
            vec4 _16266;
            if (_16269 == 0)
            {
                _16266 = _16168;
            }
            else
            {
                if (_16269 == 2)
                {
                    _16266 = _6015;
                }
                else
                {
                    if (_16269 == 3)
                    {
                        _16266 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16266 = _16168;
                    }
                }
            }
            vec4 _16283;
            if (S0_COLOR_OP == 2)
            {
                _16283 = _16249;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _16283 = _16266;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _16283 = _16249 * _16266;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _16283 = (_16249 * _16266) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _16283 = _16249 + _16266;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _16283 = mix(_16266, _16249, vec4(_6015.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _16283 = mix(_16266, _16249, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _16283 = mix(_16266, _16249, vec4(_16168.w));
                                        }
                                        else
                                        {
                                            _16283 = _16168;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16335 = S0_ALPHA_ARG1 & 15;
            vec4 _16332;
            if (_16335 == 0)
            {
                _16332 = _16168;
            }
            else
            {
                if (_16335 == 2)
                {
                    _16332 = _6015;
                }
                else
                {
                    if (_16335 == 3)
                    {
                        _16332 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16332 = _16168;
                    }
                }
            }
            int _16352 = S0_ALPHA_ARG2 & 15;
            vec4 _16349;
            if (_16352 == 0)
            {
                _16349 = _16168;
            }
            else
            {
                if (_16352 == 2)
                {
                    _16349 = _6015;
                }
                else
                {
                    if (_16352 == 3)
                    {
                        _16349 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16349 = _16168;
                    }
                }
            }
            vec4 _16366;
            if (S0_ALPHA_OP == 2)
            {
                _16366 = _16332;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _16366 = _16349;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _16366 = _16332 * _16349;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _16366 = (_16332 * _16349) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _16366 = _16332 + _16349;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _16366 = mix(_16349, _16332, vec4(_6015.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _16366 = mix(_16349, _16332, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _16366 = mix(_16349, _16332, vec4(_16168.w));
                                        }
                                        else
                                        {
                                            _16366 = _16168;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16212 = vec4(_16283.xyz, _16366.w);
        }
        else
        {
            _16212 = _16168;
        }
        if (STAGES > 1)
        {
            int _16429 = S1_COLOR_ARG1 & 15;
            vec4 _16426;
            if (_16429 == 0)
            {
                _16426 = _16168;
            }
            else
            {
                if (_16429 == 2)
                {
                    _16426 = _5512;
                }
                else
                {
                    if (_16429 == 3)
                    {
                        _16426 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16426 = _16212;
                    }
                }
            }
            int _16446 = S1_COLOR_ARG2 & 15;
            vec4 _16443;
            if (_16446 == 0)
            {
                _16443 = _16168;
            }
            else
            {
                if (_16446 == 2)
                {
                    _16443 = _5512;
                }
                else
                {
                    if (_16446 == 3)
                    {
                        _16443 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16443 = _16212;
                    }
                }
            }
            vec4 _16460;
            if (S1_COLOR_OP == 2)
            {
                _16460 = _16426;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _16460 = _16443;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _16460 = _16426 * _16443;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _16460 = (_16426 * _16443) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _16460 = _16426 + _16443;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _16460 = mix(_16443, _16426, vec4(_5512.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _16460 = mix(_16443, _16426, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _16460 = mix(_16443, _16426, vec4(_16212.w));
                                        }
                                        else
                                        {
                                            _16460 = _16212;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16512 = S1_ALPHA_ARG1 & 15;
            vec4 _16509;
            if (_16512 == 0)
            {
                _16509 = _16168;
            }
            else
            {
                if (_16512 == 2)
                {
                    _16509 = _5512;
                }
                else
                {
                    if (_16512 == 3)
                    {
                        _16509 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16509 = _16212;
                    }
                }
            }
            int _16529 = S1_ALPHA_ARG2 & 15;
            vec4 _16526;
            if (_16529 == 0)
            {
                _16526 = _16168;
            }
            else
            {
                if (_16529 == 2)
                {
                    _16526 = _5512;
                }
                else
                {
                    if (_16529 == 3)
                    {
                        _16526 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16526 = _16212;
                    }
                }
            }
            vec4 _16543;
            if (S1_ALPHA_OP == 2)
            {
                _16543 = _16509;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _16543 = _16526;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _16543 = _16509 * _16526;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _16543 = (_16509 * _16526) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _16543 = _16509 + _16526;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _16543 = mix(_16526, _16509, vec4(_5512.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _16543 = mix(_16526, _16509, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _16543 = mix(_16526, _16509, vec4(_16212.w));
                                        }
                                        else
                                        {
                                            _16543 = _16212;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16212 = vec4(_16460.xyz, _16543.w);
        }
        if (STAGES > 2)
        {
            int _16606 = S2_COLOR_ARG1 & 15;
            vec4 _16603;
            if (_16606 == 0)
            {
                _16603 = _16168;
            }
            else
            {
                if (_16606 == 2)
                {
                    _16603 = _5513;
                }
                else
                {
                    if (_16606 == 3)
                    {
                        _16603 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16603 = _16212;
                    }
                }
            }
            int _16623 = S2_COLOR_ARG2 & 15;
            vec4 _16620;
            if (_16623 == 0)
            {
                _16620 = _16168;
            }
            else
            {
                if (_16623 == 2)
                {
                    _16620 = _5513;
                }
                else
                {
                    if (_16623 == 3)
                    {
                        _16620 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16620 = _16212;
                    }
                }
            }
            vec4 _16637;
            if (S2_COLOR_OP == 2)
            {
                _16637 = _16603;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _16637 = _16620;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _16637 = _16603 * _16620;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _16637 = (_16603 * _16620) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _16637 = _16603 + _16620;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _16637 = mix(_16620, _16603, vec4(_5513.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _16637 = mix(_16620, _16603, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _16637 = mix(_16620, _16603, vec4(_16212.w));
                                        }
                                        else
                                        {
                                            _16637 = _16212;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16689 = S2_ALPHA_ARG1 & 15;
            vec4 _16686;
            if (_16689 == 0)
            {
                _16686 = _16168;
            }
            else
            {
                if (_16689 == 2)
                {
                    _16686 = _5513;
                }
                else
                {
                    if (_16689 == 3)
                    {
                        _16686 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16686 = _16212;
                    }
                }
            }
            int _16706 = S2_ALPHA_ARG2 & 15;
            vec4 _16703;
            if (_16706 == 0)
            {
                _16703 = _16168;
            }
            else
            {
                if (_16706 == 2)
                {
                    _16703 = _5513;
                }
                else
                {
                    if (_16706 == 3)
                    {
                        _16703 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16703 = _16212;
                    }
                }
            }
            vec4 _16720;
            if (S2_ALPHA_OP == 2)
            {
                _16720 = _16686;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _16720 = _16703;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _16720 = _16686 * _16703;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _16720 = (_16686 * _16703) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _16720 = _16686 + _16703;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _16720 = mix(_16703, _16686, vec4(_5513.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _16720 = mix(_16703, _16686, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _16720 = mix(_16703, _16686, vec4(_16212.w));
                                        }
                                        else
                                        {
                                            _16720 = _16212;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16212 = vec4(_16637.xyz, _16720.w);
        }
        if (STAGES > 3)
        {
            int _16783 = S3_COLOR_ARG1 & 15;
            vec4 _16780;
            if (_16783 == 0)
            {
                _16780 = _16168;
            }
            else
            {
                if (_16783 == 2)
                {
                    _16780 = _5514;
                }
                else
                {
                    if (_16783 == 3)
                    {
                        _16780 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16780 = _16212;
                    }
                }
            }
            int _16800 = S3_COLOR_ARG2 & 15;
            vec4 _16797;
            if (_16800 == 0)
            {
                _16797 = _16168;
            }
            else
            {
                if (_16800 == 2)
                {
                    _16797 = _5514;
                }
                else
                {
                    if (_16800 == 3)
                    {
                        _16797 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16797 = _16212;
                    }
                }
            }
            vec4 _16814;
            if (S3_COLOR_OP == 2)
            {
                _16814 = _16780;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _16814 = _16797;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _16814 = _16780 * _16797;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _16814 = (_16780 * _16797) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _16814 = _16780 + _16797;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _16814 = mix(_16797, _16780, vec4(_5514.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _16814 = mix(_16797, _16780, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _16814 = mix(_16797, _16780, vec4(_16212.w));
                                        }
                                        else
                                        {
                                            _16814 = _16212;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16866 = S3_ALPHA_ARG1 & 15;
            vec4 _16863;
            if (_16866 == 0)
            {
                _16863 = _16168;
            }
            else
            {
                if (_16866 == 2)
                {
                    _16863 = _5514;
                }
                else
                {
                    if (_16866 == 3)
                    {
                        _16863 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16863 = _16212;
                    }
                }
            }
            int _16883 = S3_ALPHA_ARG2 & 15;
            vec4 _16880;
            if (_16883 == 0)
            {
                _16880 = _16168;
            }
            else
            {
                if (_16883 == 2)
                {
                    _16880 = _5514;
                }
                else
                {
                    if (_16883 == 3)
                    {
                        _16880 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16880 = _16212;
                    }
                }
            }
            vec4 _16897;
            if (S3_ALPHA_OP == 2)
            {
                _16897 = _16863;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _16897 = _16880;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _16897 = _16863 * _16880;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _16897 = (_16863 * _16880) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _16897 = _16863 + _16880;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _16897 = mix(_16880, _16863, vec4(_5514.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _16897 = mix(_16880, _16863, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _16897 = mix(_16880, _16863, vec4(_16212.w));
                                        }
                                        else
                                        {
                                            _16897 = _16212;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16212 = vec4(_16814.xyz, _16897.w);
        }
        _20495 = _16212;
    }
    if (ALPHA_TEST != 0)
    {
        if (_20493.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _20502 = _20493;
    vec4 _20503 = _20494;
    vec4 _20504 = _20495;
    vec3 _20505 = _20496;
    vec4 _16947;
    do
    {
        float _17171;
        if (vView.w != 0.0)
        {
            _17171 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _17171 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _17196 = clamp(_20502.xyz, vec3(0.0), vec3(1.0));
            vec3 _16970 = _17196 * clamp(_20502.w, 0.0, 1.0);
            vec3 _17202 = abs(_16970);
            vec3 _17204 = _17202 * vec3(0.077399380505084991455078125);
            vec3 _17209 = pow((_17202 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17197;
            if (_17202.x <= 0.040449999272823333740234375)
            {
                _17197 = _17204.x;
            }
            else
            {
                _17197 = _17209.x;
            }
            float _17198;
            if (_17202.y <= 0.040449999272823333740234375)
            {
                _17198 = _17204.y;
            }
            else
            {
                _17198 = _17209.y;
            }
            float _17199;
            if (_17202.z <= 0.040449999272823333740234375)
            {
                _17199 = _17204.z;
            }
            else
            {
                _17199 = _17209.z;
            }
            vec3 _17244 = abs(_17196);
            vec3 _17246 = _17244 * vec3(0.077399380505084991455078125);
            vec3 _17251 = pow((_17244 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17239;
            if (_17244.x <= 0.040449999272823333740234375)
            {
                _17239 = _17246.x;
            }
            else
            {
                _17239 = _17251.x;
            }
            float _17240;
            if (_17244.y <= 0.040449999272823333740234375)
            {
                _17240 = _17246.y;
            }
            else
            {
                _17240 = _17251.y;
            }
            float _17241;
            if (_17244.z <= 0.040449999272823333740234375)
            {
                _17241 = _17246.z;
            }
            else
            {
                _17241 = _17251.z;
            }
            _16947 = vec4(min((vec3(ivec3(sign(_16970))) * vec3(_17197, _17198, _17199)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_17196))) * vec3(_17239, _17240, _17241)) * _17171, 1.0);
            break;
        }
        vec3 _17283 = clamp(_20502.xyz, vec3(0.0), vec3(1.0));
        vec3 _17289 = abs(_17283);
        vec3 _17291 = _17289 * vec3(0.077399380505084991455078125);
        vec3 _17296 = pow((_17289 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _17284;
        if (_17289.x <= 0.040449999272823333740234375)
        {
            _17284 = _17291.x;
        }
        else
        {
            _17284 = _17296.x;
        }
        float _17285;
        if (_17289.y <= 0.040449999272823333740234375)
        {
            _17285 = _17291.y;
        }
        else
        {
            _17285 = _17296.y;
        }
        float _17286;
        if (_17289.z <= 0.040449999272823333740234375)
        {
            _17286 = _17291.z;
        }
        else
        {
            _17286 = _17296.z;
        }
        vec3 _17325 = vec3(ivec3(sign(_17283))) * vec3(_17284, _17285, _17286);
        vec3 _16948;
        if ((SceneObject_1.gObjectFlags.x & 262144) != 0)
        {
            vec3 _17002 = min(SceneLights_1.gInterior.xyz + (SceneLights_1.gInteriorSun.xyz * texelFetch(tex4, ivec2(0), 0).x), vec3(1.0));
            if ((SceneObject_1.gObjectFlags.x & 2) != 0)
            {
                vec3 _17373 = clamp(_20504.xyz, vec3(0.0), vec3(1.0));
                vec3 _17379 = abs(_17373);
                vec3 _17381 = _17379 * vec3(0.077399380505084991455078125);
                vec3 _17386 = pow((_17379 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _17374;
                if (_17379.x <= 0.040449999272823333740234375)
                {
                    _17374 = _17381.x;
                }
                else
                {
                    _17374 = _17386.x;
                }
                float _17375;
                if (_17379.y <= 0.040449999272823333740234375)
                {
                    _17375 = _17381.y;
                }
                else
                {
                    _17375 = _17386.y;
                }
                float _17376;
                if (_17379.z <= 0.040449999272823333740234375)
                {
                    _17376 = _17381.z;
                }
                else
                {
                    _17376 = _17386.z;
                }
                vec3 _17418 = clamp(_20503.xyz, vec3(0.0), vec3(1.0));
                vec3 _17424 = abs(_17418);
                vec3 _17426 = _17424 * vec3(0.077399380505084991455078125);
                vec3 _17431 = pow((_17424 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _17419;
                if (_17424.x <= 0.040449999272823333740234375)
                {
                    _17419 = _17426.x;
                }
                else
                {
                    _17419 = _17431.x;
                }
                float _17420;
                if (_17424.y <= 0.040449999272823333740234375)
                {
                    _17420 = _17426.y;
                }
                else
                {
                    _17420 = _17431.y;
                }
                float _17421;
                if (_17424.z <= 0.040449999272823333740234375)
                {
                    _17421 = _17426.z;
                }
                else
                {
                    _17421 = _17431.z;
                }
                _16948 = ((vec3(ivec3(sign(_17373))) * vec3(_17374, _17375, _17376)) * SceneLights_1.gInterior.w) + (max(_17325 - (vec3(ivec3(sign(_17418))) * vec3(_17419, _17420, _17421)), vec3(0.0)) * _17002);
            }
            else
            {
                vec3 _17328 = clamp(SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0));
                vec3 _17334 = abs(_17328);
                vec3 _17336 = _17334 * vec3(0.077399380505084991455078125);
                vec3 _17341 = pow((_17334 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
                float _17329;
                if (_17334.x <= 0.040449999272823333740234375)
                {
                    _17329 = _17336.x;
                }
                else
                {
                    _17329 = _17341.x;
                }
                float _17330;
                if (_17334.y <= 0.040449999272823333740234375)
                {
                    _17330 = _17336.y;
                }
                else
                {
                    _17330 = _17341.y;
                }
                float _17331;
                if (_17334.z <= 0.040449999272823333740234375)
                {
                    _17331 = _17336.z;
                }
                else
                {
                    _17331 = _17341.z;
                }
                _16948 = _17325 * (((vec3(ivec3(sign(_17328))) * vec3(_17329, _17330, _17331)) * SceneLights_1.gInterior.w) + _17002);
            }
            vec3 _17466 = abs(SceneEnvironment_1.gFogColor.xyz);
            vec3 _17468 = _17466 * vec3(0.077399380505084991455078125);
            vec3 _17473 = pow((_17466 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17461;
            if (_17466.x <= 0.040449999272823333740234375)
            {
                _17461 = _17468.x;
            }
            else
            {
                _17461 = _17473.x;
            }
            float _17462;
            if (_17466.y <= 0.040449999272823333740234375)
            {
                _17462 = _17468.y;
            }
            else
            {
                _17462 = _17473.y;
            }
            float _17463;
            if (_17466.z <= 0.040449999272823333740234375)
            {
                _17463 = _17468.z;
            }
            else
            {
                _17463 = _17473.z;
            }
            _16947 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_17461, _17462, _17463), _16948, vec3(_17171)), _20502.w);
            break;
        }
        vec3 _16949;
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _17505 = clamp(_20503.xyz, vec3(0.0), vec3(1.0));
            vec3 _17511 = abs(_17505);
            vec3 _17513 = _17511 * vec3(0.077399380505084991455078125);
            vec3 _17518 = pow((_17511 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17506;
            if (_17511.x <= 0.040449999272823333740234375)
            {
                _17506 = _17513.x;
            }
            else
            {
                _17506 = _17518.x;
            }
            float _17507;
            if (_17511.y <= 0.040449999272823333740234375)
            {
                _17507 = _17513.y;
            }
            else
            {
                _17507 = _17518.y;
            }
            float _17508;
            if (_17511.z <= 0.040449999272823333740234375)
            {
                _17508 = _17513.z;
            }
            else
            {
                _17508 = _17518.z;
            }
            vec3 _17547 = vec3(ivec3(sign(_17505))) * vec3(_17506, _17507, _17508);
            vec3 _17056 = normalize(-vView.xyz);
            float _17060 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _16950 = vec3(0.0);
            vec3 _16951 = vec3(0.0);
            vec3 _17068 = (vView.xyz * SceneLights_1.gLateParams.z) + (_5422 * SceneLights_1.gLateParams.w);
            float _16952 = 1.0;
            int _16953 = 0;
            vec3 _17550 = clamp(_20504.xyz, vec3(0.0), vec3(1.0));
            vec3 _17556 = abs(_17550);
            vec3 _17558 = _17556 * vec3(0.077399380505084991455078125);
            vec3 _17563 = pow((_17556 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17551;
            if (_17556.x <= 0.040449999272823333740234375)
            {
                _17551 = _17558.x;
            }
            else
            {
                _17551 = _17563.x;
            }
            float _17552;
            if (_17556.y <= 0.040449999272823333740234375)
            {
                _17552 = _17558.y;
            }
            else
            {
                _17552 = _17563.y;
            }
            float _17553;
            if (_17556.z <= 0.040449999272823333740234375)
            {
                _17553 = _17558.z;
            }
            else
            {
                _17553 = _17563.z;
            }
            vec3 _17592 = vec3(ivec3(sign(_17550))) * vec3(_17551, _17552, _17553);
            float _16954;
            float _17607;
            bool _17611;
            float _17612;
            float _17762;
            bool _17763;
            float _17792;
            bool _17805;
            bool _17807;
            float _17808;
            float _17900;
            bool _17919;
            int _17920;
            float _17921;
            float _18006;
            bool _18007;
            float _18051;
            bool _18052;
            float _18081;
            bool _18122;
            int _18123;
            float _18124;
            float _18209;
            bool _18210;
            float _18254;
            bool _18255;
            float _18284;
            float _18326;
            float _18343;
            bool _18344;
            float _18444;
            float _18466;
            float _18488;
            float _18510;
            float _18532;
            vec4 _18553;
            vec4 _18554;
            vec4 _18555;
            vec4 _18556;
            float _18755;
            float _18829;
            float _18851;
            float _18873;
            float _18890;
            bool _18891;
            float _18991;
            float _19013;
            float _19035;
            float _19057;
            float _19079;
            vec4 _19100;
            vec4 _19101;
            vec4 _19102;
            vec4 _19103;
            float _19302;
            float _19376;
            float _19398;
            float _19420;
            float _19421;
            vec3 _19422;
            vec2 _19638;
            float _19639;
            int _19640;
            float _19641;
            float _19642;
            vec2 _19665;
            float _19666;
            int _19667;
            float _19668;
            float _19669;
            vec4 _20515;
            float _20516;
            float _20517;
            vec4 _20536;
            float _20537;
            float _20538;
            for (;;)
            {
                if (!(_16953 < 10))
                {
                    break;
                }
                if (_16953 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_16953].shadow.x > 0.5)
                {
                    do
                    {
                        int _17620 = int(SceneLights_1.gObjectLights.data[_16953].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_16953].shadow.y <= 0.0)
                        {
                            _17607 = 1.0;
                            break;
                        }
                        float _17610 = 0.0;
                        if (_17620 == 16)
                        {
                            _17804 = false;
                            do
                            {
                                int _17816 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _17610 = 0.0;
                                int _17806 = 0;
                                for (;;)
                                {
                                    bool _17824_ladder_break = false;
                                    do
                                    {
                                        if (!(_17806 < 4))
                                        {
                                            _17824_ladder_break = true;
                                            break;
                                        }
                                        if (_17806 >= _17816)
                                        {
                                            _17824_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _17900 = length(_17068 - DeferredShadows_1.gCascadeCenter.data[_17806].xyz);
                                        }
                                        else
                                        {
                                            _17900 = _17068.z;
                                        }
                                        if (_17900 > DeferredShadows_1.gCascadeSplit[_17806])
                                        {
                                            _17807 = true;
                                        }
                                        else
                                        {
                                            int _17928 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _18007 = true;
                                                }
                                                else
                                                {
                                                    _18007 = DeferredShadows_1.gCascadeTexel[_17806] <= 0.0;
                                                }
                                                if (_18007)
                                                {
                                                    _18006 = 1.0;
                                                    break;
                                                }
                                                _18006 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_17806]);
                                                break;
                                            } while(false);
                                            if (_17928 >= 3)
                                            {
                                                _17919 = _17928 <= 5;
                                            }
                                            else
                                            {
                                                _17919 = false;
                                            }
                                            if (_17919)
                                            {
                                                _17920 = clamp(int(floor((((float(3 + (2 * (_17928 - 3))) * _18006) - 1.0) * 0.5) + 0.5)), 1, _17928 + (-2)) + 2;
                                                _17921 = 1.0;
                                            }
                                            else
                                            {
                                                _17920 = _17928;
                                                _17921 = _18006;
                                            }
                                            do
                                            {
                                                if (_17920 == 1)
                                                {
                                                    _18051 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_17920 == 2)
                                                {
                                                    _18052 = true;
                                                }
                                                else
                                                {
                                                    _18052 = _17920 == 6;
                                                }
                                                if (_18052)
                                                {
                                                    _18051 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_17920 >= 3)
                                                {
                                                    _18052 = _17920 <= 5;
                                                }
                                                else
                                                {
                                                    _18052 = false;
                                                }
                                                if (_18052)
                                                {
                                                    _18051 = float(_17920 - 3) + 1.5;
                                                    break;
                                                }
                                                _18051 = 0.0;
                                                break;
                                            } while(false);
                                            float _17944 = _17921;
                                            float _17945 = _18051 * _17944;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _18081 = max(1.0, _17945);
                                            }
                                            else
                                            {
                                                _18081 = 1.0;
                                            }
                                            vec3 _17953 = _17068 + (_5422 * ((SceneLights_1.gObjectLights.data[_16953].shadow.z * _18081) * DeferredShadows_1.gCascadeTexel[_17806]));
                                            int _18095 = _17806 * 4;
                                            vec3 _18121 = (((DeferredShadows_1.gCascadeMatrix.data[_18095].xyz * _17953.x) + (DeferredShadows_1.gCascadeMatrix.data[_18095 + 1].xyz * _17953.y)) + (DeferredShadows_1.gCascadeMatrix.data[_18095 + 2].xyz * _17953.z)) + DeferredShadows_1.gCascadeMatrix.data[_18095 + 3].xyz;
                                            float _17959 = (_17945 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _17960 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _17962 = 1.0 - _17960;
                                            float _17965 = _18121.z;
                                            _20515 = vec4(_17960, _17960, _17962, _17962);
                                            _20516 = float(_17806);
                                            _20517 = _17965;
                                            _19638 = _18121.xy;
                                            _19639 = DeferredShadows_1.gCascadeParams.z * _17921;
                                            _19640 = _17920;
                                            _19641 = DeferredShadows_1.gCascadePcf.y;
                                            if (_17965 >= 1.0)
                                            {
                                                _17921 = 1.0;
                                            }
                                            else
                                            {
                                                _17921 = -1.0;
                                            }
                                            _19642 = _17921;
                                            float _17983 = _18121.x;
                                            if (_17983 < _17959)
                                            {
                                                _17919 = true;
                                            }
                                            else
                                            {
                                                _17919 = _18121.y < _17959;
                                            }
                                            if (_17919)
                                            {
                                                _17919 = true;
                                            }
                                            else
                                            {
                                                _17919 = _17983 > (1.0 - _17959);
                                            }
                                            if (_17919)
                                            {
                                                _17919 = true;
                                            }
                                            else
                                            {
                                                _17919 = _18121.y > (1.0 - _17959);
                                            }
                                            _17807 = !(!_17919);
                                        }
                                        if (_17807)
                                        {
                                            break;
                                        }
                                        _20536 = _20515;
                                        _20537 = _20516;
                                        _20538 = _20517;
                                        _19665 = _19638;
                                        _19666 = _19639;
                                        _19667 = _19640;
                                        _19668 = _19641;
                                        _19669 = _19642;
                                        if (_17806 > 0)
                                        {
                                            _17808 = DeferredShadows_1.gCascadeSplit[_17806 - 1];
                                        }
                                        else
                                        {
                                            _17808 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _17865 = (DeferredShadows_1.gCascadeSplit[_17806] - _17808) * DeferredShadows_1.gCascadeParams.y;
                                        if (_17865 > 0.0)
                                        {
                                            _17808 = clamp((_17900 - (DeferredShadows_1.gCascadeSplit[_17806] - _17865)) / _17865, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _17808 = 0.0;
                                        }
                                        _17610 = _17808;
                                        if (_17808 > 0.0)
                                        {
                                            if ((_17806 + 1) >= _17816)
                                            {
                                                _19669 = 1.0;
                                            }
                                            else
                                            {
                                                int _17882 = _17806 + 1;
                                                int _18131 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _18210 = true;
                                                    }
                                                    else
                                                    {
                                                        _18210 = DeferredShadows_1.gCascadeTexel[_17882] <= 0.0;
                                                    }
                                                    if (_18210)
                                                    {
                                                        _18209 = 1.0;
                                                        break;
                                                    }
                                                    _18209 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_17882]);
                                                    break;
                                                } while(false);
                                                if (_18131 >= 3)
                                                {
                                                    _18122 = _18131 <= 5;
                                                }
                                                else
                                                {
                                                    _18122 = false;
                                                }
                                                if (_18122)
                                                {
                                                    _18123 = clamp(int(floor((((float(3 + (2 * (_18131 - 3))) * _18209) - 1.0) * 0.5) + 0.5)), 1, _18131 + (-2)) + 2;
                                                    _18124 = 1.0;
                                                }
                                                else
                                                {
                                                    _18123 = _18131;
                                                    _18124 = _18209;
                                                }
                                                do
                                                {
                                                    if (_18123 == 1)
                                                    {
                                                        _18254 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_18123 == 2)
                                                    {
                                                        _18255 = true;
                                                    }
                                                    else
                                                    {
                                                        _18255 = _18123 == 6;
                                                    }
                                                    if (_18255)
                                                    {
                                                        _18254 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_18123 >= 3)
                                                    {
                                                        _18255 = _18123 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _18255 = false;
                                                    }
                                                    if (_18255)
                                                    {
                                                        _18254 = float(_18123 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _18254 = 0.0;
                                                    break;
                                                } while(false);
                                                float _18147 = _18124;
                                                float _18148 = _18254 * _18147;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _18284 = max(1.0, _18148);
                                                }
                                                else
                                                {
                                                    _18284 = 1.0;
                                                }
                                                vec3 _18156 = _17068 + (_5422 * ((SceneLights_1.gObjectLights.data[_16953].shadow.z * _18284) * DeferredShadows_1.gCascadeTexel[_17882]));
                                                int _18298 = _17882 * 4;
                                                vec3 _18324 = (((DeferredShadows_1.gCascadeMatrix.data[_18298].xyz * _18156.x) + (DeferredShadows_1.gCascadeMatrix.data[_18298 + 1].xyz * _18156.y)) + (DeferredShadows_1.gCascadeMatrix.data[_18298 + 2].xyz * _18156.z)) + DeferredShadows_1.gCascadeMatrix.data[_18298 + 3].xyz;
                                                float _18162 = (_18148 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _18163 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _18165 = 1.0 - _18163;
                                                float _18168 = _18324.z;
                                                _20536 = vec4(_18163, _18163, _18165, _18165);
                                                _20537 = float(_17882);
                                                _20538 = _18168;
                                                _19665 = _18324.xy;
                                                _19666 = DeferredShadows_1.gCascadeParams.z * _18124;
                                                _19667 = _18123;
                                                _19668 = DeferredShadows_1.gCascadePcf.y;
                                                if (_18168 >= 1.0)
                                                {
                                                    _18124 = 1.0;
                                                }
                                                else
                                                {
                                                    _18124 = -1.0;
                                                }
                                                _19669 = _18124;
                                                float _18186 = _18324.x;
                                                if (_18186 < _18162)
                                                {
                                                    _18122 = true;
                                                }
                                                else
                                                {
                                                    _18122 = _18324.y < _18162;
                                                }
                                                if (_18122)
                                                {
                                                    _18122 = true;
                                                }
                                                else
                                                {
                                                    _18122 = _18186 > (1.0 - _18162);
                                                }
                                                if (_18122)
                                                {
                                                    _18122 = true;
                                                }
                                                else
                                                {
                                                    _18122 = _18324.y > (1.0 - _18162);
                                                }
                                                if (!(!_18122))
                                                {
                                                    _17610 = 0.0;
                                                }
                                            }
                                        }
                                        _17804 = true;
                                        _17805 = true;
                                        _17824_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_17824_ladder_break)
                                    {
                                        break;
                                    }
                                    _17806++;
                                    continue;
                                }
                                if (_17804)
                                {
                                    break;
                                }
                                _17804 = true;
                                _17805 = false;
                                break;
                            } while(false);
                            if (!_17805)
                            {
                                _17607 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_17620 < 0)
                            {
                                _17611 = true;
                            }
                            else
                            {
                                _17611 = _17620 >= 16;
                            }
                            if (_17611)
                            {
                                _17607 = 1.0;
                                break;
                            }
                            int _17639 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_17639 == 1)
                                {
                                    _17762 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_17639 == 2)
                                {
                                    _17763 = true;
                                }
                                else
                                {
                                    _17763 = _17639 == 6;
                                }
                                if (_17763)
                                {
                                    _17762 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_17639 >= 3)
                                {
                                    _17763 = _17639 <= 5;
                                }
                                else
                                {
                                    _17763 = false;
                                }
                                if (_17763)
                                {
                                    _17762 = float(_17639 - 3) + 1.5;
                                    break;
                                }
                                _17762 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _17792 = max(1.0, _17762);
                            }
                            else
                            {
                                _17792 = 1.0;
                            }
                            vec3 _17652 = _17068 + (_5422 * ((SceneLights_1.gObjectLights.data[_16953].shadow.z * _17792) * length(SceneLights_1.gObjectLights.data[_16953].position.xyz - _17068)));
                            int _17653 = _17620 * 4;
                            vec4 _17675 = (((DeferredShadows_1.gShadowMatrix.data[_17653] * _17652.x) + (DeferredShadows_1.gShadowMatrix.data[_17653 + 1] * _17652.y)) + (DeferredShadows_1.gShadowMatrix.data[_17653 + 2] * _17652.z)) + DeferredShadows_1.gShadowMatrix.data[_17653 + 3];
                            float _17676 = _17675.w;
                            if (_17676 <= 0.0)
                            {
                                _17607 = 1.0;
                                break;
                            }
                            vec3 _17682 = _17675.xyz / vec3(_17676);
                            float _17687 = _17682.z;
                            if (_17687 >= 1.0)
                            {
                                _17611 = true;
                            }
                            else
                            {
                                _17611 = _17682.x < DeferredShadows_1.gShadowRect.data[_17620].x;
                            }
                            if (_17611)
                            {
                                _17611 = true;
                            }
                            else
                            {
                                _17611 = _17682.y < DeferredShadows_1.gShadowRect.data[_17620].y;
                            }
                            if (_17611)
                            {
                                _17611 = true;
                            }
                            else
                            {
                                _17611 = _17682.x > DeferredShadows_1.gShadowRect.data[_17620].z;
                            }
                            if (_17611)
                            {
                                _17611 = true;
                            }
                            else
                            {
                                _17611 = _17682.y > DeferredShadows_1.gShadowRect.data[_17620].w;
                            }
                            if (_17611)
                            {
                                _17607 = 1.0;
                                break;
                            }
                            float _17721 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _17729 = vec4(DeferredShadows_1.gShadowRect.data[_17620].xy + vec2(_17721), DeferredShadows_1.gShadowRect.data[_17620].zw - vec2(_17721));
                            _20515 = _17729;
                            _20516 = -1.0;
                            _20517 = _17687;
                            vec2 _17732 = _17682.xy;
                            _19638 = _17732;
                            _19639 = DeferredShadows_1.gShadowParams.x;
                            _19640 = _17639;
                            _19641 = DeferredShadows_1.gShadowParams.z;
                            _19642 = -1.0;
                            _20536 = _17729;
                            _20537 = -1.0;
                            _20538 = _17687;
                            _19665 = _17732;
                            _19666 = DeferredShadows_1.gShadowParams.x;
                            _19667 = _17639;
                            _19668 = DeferredShadows_1.gShadowParams.z;
                            _19669 = -1.0;
                        }
                        do
                        {
                            if (_19642 >= 0.0)
                            {
                                _18326 = _19642;
                                break;
                            }
                            do
                            {
                                if (_19640 == 1)
                                {
                                    float _18353 = _19641 * _19639;
                                    float _18354 = _18353 * 0.5;
                                    float _18355 = _18353 * (-0.5);
                                    do
                                    {
                                        vec2 _18451 = clamp(_19638 + vec2(_18355), _20515.xy, _20515.zw);
                                        if (_20516 < 0.0)
                                        {
                                            _18444 = texture(tex8, vec3(_18451, _20517));
                                            break;
                                        }
                                        _18444 = texture(tex9, vec4(vec3(_18451, _20516), _20517));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18473 = clamp(_19638 + vec2(_18354, _18355), _20515.xy, _20515.zw);
                                        if (_20516 < 0.0)
                                        {
                                            _18466 = texture(tex8, vec3(_18473, _20517));
                                            break;
                                        }
                                        _18466 = texture(tex9, vec4(vec3(_18473, _20516), _20517));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18495 = clamp(_19638 + vec2(_18355, _18354), _20515.xy, _20515.zw);
                                        if (_20516 < 0.0)
                                        {
                                            _18488 = texture(tex8, vec3(_18495, _20517));
                                            break;
                                        }
                                        _18488 = texture(tex9, vec4(vec3(_18495, _20516), _20517));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18517 = clamp(_19638 + vec2(_18354), _20515.xy, _20515.zw);
                                        if (_20516 < 0.0)
                                        {
                                            _18510 = texture(tex8, vec3(_18517, _20517));
                                            break;
                                        }
                                        _18510 = texture(tex9, vec4(vec3(_18517, _20516), _20517));
                                        break;
                                    } while(false);
                                    _18343 = (((_18444 + _18466) + _18488) + _18510) * 0.25;
                                    break;
                                }
                                if (_19640 == 2)
                                {
                                    int _18345 = -1;
                                    float _18346 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_18345 <= 1))
                                        {
                                            break;
                                        }
                                        int _18347 = -1;
                                        for (;;)
                                        {
                                            if (!(_18347 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _18539 = clamp(_19638 + (vec2(float(_18347), float(_18345)) * (_19641 * _19639)), _20515.xy, _20515.zw);
                                                if (_20516 < 0.0)
                                                {
                                                    _18532 = texture(tex8, vec3(_18539, _20517));
                                                    break;
                                                }
                                                _18532 = texture(tex9, vec4(vec3(_18539, _20516), _20517));
                                                break;
                                            } while(false);
                                            _18347++;
                                            _18346 += _18532;
                                            continue;
                                        }
                                        _18345++;
                                        continue;
                                    }
                                    _18343 = _18346 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_19640 >= 3)
                                {
                                    _18344 = _19640 <= 5;
                                }
                                else
                                {
                                    _18344 = false;
                                }
                                if (_18344)
                                {
                                    int _18426 = 3 + (2 * (_19640 - 3));
                                    vec2 _18565 = (_19638 / vec2(_19639)) + vec2(0.5);
                                    vec2 _18566 = floor(_18565);
                                    vec2 _18567 = _18565 - _18566;
                                    vec2 _18570 = (_18566 - vec2(0.5)) * _19639;
                                    float _18571 = _18567.x;
                                    if (_18426 == 3)
                                    {
                                        float _18686 = 2.0 * _18571;
                                        float _18687 = 3.0 - _18686;
                                        float _18688 = 1.0 + _18686;
                                        _18553 = vec4(_18687, _18688, 0.0, 0.0);
                                        _18554 = vec4(((2.0 - _18571) / _18687) - 1.0, (_18571 / _18688) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_18426 == 5)
                                        {
                                            float _18671 = 3.0 * _18571;
                                            float _18672 = 4.0 - _18671;
                                            float _18673 = 1.0 + _18671;
                                            _18553 = vec4(_18672, 7.0, _18673, 0.0);
                                            _18554 = vec4(((3.0 - (2.0 * _18571)) / _18672) - 2.0, (3.0 + _18571) * 0.14285714924335479736328125, (_18571 / _18673) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _18645 = 5.0 * _18571;
                                            float _18646 = _18645 - 6.0;
                                            float _18647 = 11.0 * _18571;
                                            float _18648 = _18647 - 28.0;
                                            float _18650 = (-17.0) - _18647;
                                            float _18652 = (-1.0) - _18645;
                                            _18553 = vec4(_18646, _18648, _18650, _18652);
                                            float _18654 = 4.0 * _18571;
                                            _18554 = vec4(((_18654 - 5.0) / _18646) - 3.0, ((_18654 - 16.0) / _18648) - 1.0, (((-5.0) - (7.0 * _18571)) / _18650) + 1.0, ((-_18571) / _18652) + 3.0);
                                        }
                                    }
                                    float _18573 = _18567.y;
                                    if (_18426 == 3)
                                    {
                                        float _18743 = 2.0 * _18573;
                                        float _18744 = 3.0 - _18743;
                                        float _18745 = 1.0 + _18743;
                                        _18555 = vec4(_18744, _18745, 0.0, 0.0);
                                        _18556 = vec4(((2.0 - _18573) / _18744) - 1.0, (_18573 / _18745) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_18426 == 5)
                                        {
                                            float _18728 = 3.0 * _18573;
                                            float _18729 = 4.0 - _18728;
                                            float _18730 = 1.0 + _18728;
                                            _18555 = vec4(_18729, 7.0, _18730, 0.0);
                                            _18556 = vec4(((3.0 - (2.0 * _18573)) / _18729) - 2.0, (3.0 + _18573) * 0.14285714924335479736328125, (_18573 / _18730) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _18702 = 5.0 * _18573;
                                            float _18703 = _18702 - 6.0;
                                            float _18704 = 11.0 * _18573;
                                            float _18705 = _18704 - 28.0;
                                            float _18707 = (-17.0) - _18704;
                                            float _18709 = (-1.0) - _18702;
                                            _18555 = vec4(_18703, _18705, _18707, _18709);
                                            float _18711 = 4.0 * _18573;
                                            _18556 = vec4(((_18711 - 5.0) / _18703) - 3.0, ((_18711 - 16.0) / _18705) - 1.0, (((-5.0) - (7.0 * _18573)) / _18707) + 1.0, ((-_18573) / _18709) + 3.0);
                                        }
                                    }
                                    int _18576 = (_18426 / 2) + 1;
                                    int _18557 = 0;
                                    float _18558 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_18557 < 4))
                                        {
                                            break;
                                        }
                                        if (_18557 >= _18576)
                                        {
                                            break;
                                        }
                                        int _18559 = 0;
                                        for (;;)
                                        {
                                            if (!(_18559 < 4))
                                            {
                                                break;
                                            }
                                            if (_18559 >= _18576)
                                            {
                                                break;
                                            }
                                            int _18601 = _18559;
                                            do
                                            {
                                                vec2 _18762 = clamp(_18570 + (vec2(_18554[_18601], _18556[_18557]) * _19639), _20515.xy, _20515.zw);
                                                if (_20516 < 0.0)
                                                {
                                                    _18755 = texture(tex8, vec3(_18762, _20517));
                                                    break;
                                                }
                                                _18755 = texture(tex9, vec4(vec3(_18762, _20516), _20517));
                                                break;
                                            } while(false);
                                            _18559++;
                                            _18558 += ((_18553[_18601] * _18555[_18557]) * _18755);
                                            continue;
                                        }
                                        _18557++;
                                        continue;
                                    }
                                    _18343 = _18558 / (dot(_18553, vec4(1.0)) * dot(_18555, vec4(1.0)));
                                    break;
                                }
                                if (_19640 == 6)
                                {
                                    int _18436 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _18437 = _19641 * _19639;
                                    float _18781 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _18776 = 0;
                                    float _18777 = 0.0;
                                    float _18782 = float(_18436);
                                    for (;;)
                                    {
                                        if (!(_18776 < 32))
                                        {
                                            break;
                                        }
                                        if (_18776 >= _18436)
                                        {
                                            break;
                                        }
                                        float _18803 = (float(_18776) * 2.3999631404876708984375) + _18781;
                                        do
                                        {
                                            vec2 _18836 = clamp(_19638 + (vec2(cos(_18803), sin(_18803)) * (sqrt((float(_18776) + 0.5) / _18782) * _18437)), _20515.xy, _20515.zw);
                                            if (_20516 < 0.0)
                                            {
                                                _18829 = texture(tex8, vec3(_18836, _20517));
                                                break;
                                            }
                                            _18829 = texture(tex9, vec4(vec3(_18836, _20516), _20517));
                                            break;
                                        } while(false);
                                        _18776++;
                                        _18777 += _18829;
                                        continue;
                                    }
                                    _18343 = _18777 / _18782;
                                    break;
                                }
                                do
                                {
                                    vec2 _18858 = clamp(_19638, _20515.xy, _20515.zw);
                                    if (_20516 < 0.0)
                                    {
                                        _18851 = texture(tex8, vec3(_18858, _20517));
                                        break;
                                    }
                                    _18851 = texture(tex9, vec4(vec3(_18858, _20516), _20517));
                                    break;
                                } while(false);
                                _18343 = _18851;
                                break;
                            } while(false);
                            _18326 = _18343;
                            break;
                        } while(false);
                        if (_17610 > 0.0)
                        {
                            do
                            {
                                if (_19669 >= 0.0)
                                {
                                    _18873 = _19669;
                                    break;
                                }
                                do
                                {
                                    if (_19667 == 1)
                                    {
                                        float _18900 = _19668 * _19666;
                                        float _18901 = _18900 * 0.5;
                                        float _18902 = _18900 * (-0.5);
                                        do
                                        {
                                            vec2 _18998 = clamp(_19665 + vec2(_18902), _20536.xy, _20536.zw);
                                            if (_20537 < 0.0)
                                            {
                                                _18991 = texture(tex8, vec3(_18998, _20538));
                                                break;
                                            }
                                            _18991 = texture(tex9, vec4(vec3(_18998, _20537), _20538));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _19020 = clamp(_19665 + vec2(_18901, _18902), _20536.xy, _20536.zw);
                                            if (_20537 < 0.0)
                                            {
                                                _19013 = texture(tex8, vec3(_19020, _20538));
                                                break;
                                            }
                                            _19013 = texture(tex9, vec4(vec3(_19020, _20537), _20538));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _19042 = clamp(_19665 + vec2(_18902, _18901), _20536.xy, _20536.zw);
                                            if (_20537 < 0.0)
                                            {
                                                _19035 = texture(tex8, vec3(_19042, _20538));
                                                break;
                                            }
                                            _19035 = texture(tex9, vec4(vec3(_19042, _20537), _20538));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _19064 = clamp(_19665 + vec2(_18901), _20536.xy, _20536.zw);
                                            if (_20537 < 0.0)
                                            {
                                                _19057 = texture(tex8, vec3(_19064, _20538));
                                                break;
                                            }
                                            _19057 = texture(tex9, vec4(vec3(_19064, _20537), _20538));
                                            break;
                                        } while(false);
                                        _18890 = (((_18991 + _19013) + _19035) + _19057) * 0.25;
                                        break;
                                    }
                                    if (_19667 == 2)
                                    {
                                        int _18892 = -1;
                                        float _18893 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_18892 <= 1))
                                            {
                                                break;
                                            }
                                            int _18894 = -1;
                                            for (;;)
                                            {
                                                if (!(_18894 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _19086 = clamp(_19665 + (vec2(float(_18894), float(_18892)) * (_19668 * _19666)), _20536.xy, _20536.zw);
                                                    if (_20537 < 0.0)
                                                    {
                                                        _19079 = texture(tex8, vec3(_19086, _20538));
                                                        break;
                                                    }
                                                    _19079 = texture(tex9, vec4(vec3(_19086, _20537), _20538));
                                                    break;
                                                } while(false);
                                                _18894++;
                                                _18893 += _19079;
                                                continue;
                                            }
                                            _18892++;
                                            continue;
                                        }
                                        _18890 = _18893 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_19667 >= 3)
                                    {
                                        _18891 = _19667 <= 5;
                                    }
                                    else
                                    {
                                        _18891 = false;
                                    }
                                    if (_18891)
                                    {
                                        int _18973 = 3 + (2 * (_19667 - 3));
                                        vec2 _19112 = (_19665 / vec2(_19666)) + vec2(0.5);
                                        vec2 _19113 = floor(_19112);
                                        vec2 _19114 = _19112 - _19113;
                                        vec2 _19117 = (_19113 - vec2(0.5)) * _19666;
                                        float _19118 = _19114.x;
                                        if (_18973 == 3)
                                        {
                                            float _19233 = 2.0 * _19118;
                                            float _19234 = 3.0 - _19233;
                                            float _19235 = 1.0 + _19233;
                                            _19100 = vec4(_19234, _19235, 0.0, 0.0);
                                            _19101 = vec4(((2.0 - _19118) / _19234) - 1.0, (_19118 / _19235) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_18973 == 5)
                                            {
                                                float _19218 = 3.0 * _19118;
                                                float _19219 = 4.0 - _19218;
                                                float _19220 = 1.0 + _19218;
                                                _19100 = vec4(_19219, 7.0, _19220, 0.0);
                                                _19101 = vec4(((3.0 - (2.0 * _19118)) / _19219) - 2.0, (3.0 + _19118) * 0.14285714924335479736328125, (_19118 / _19220) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _19192 = 5.0 * _19118;
                                                float _19193 = _19192 - 6.0;
                                                float _19194 = 11.0 * _19118;
                                                float _19195 = _19194 - 28.0;
                                                float _19197 = (-17.0) - _19194;
                                                float _19199 = (-1.0) - _19192;
                                                _19100 = vec4(_19193, _19195, _19197, _19199);
                                                float _19201 = 4.0 * _19118;
                                                _19101 = vec4(((_19201 - 5.0) / _19193) - 3.0, ((_19201 - 16.0) / _19195) - 1.0, (((-5.0) - (7.0 * _19118)) / _19197) + 1.0, ((-_19118) / _19199) + 3.0);
                                            }
                                        }
                                        float _19120 = _19114.y;
                                        if (_18973 == 3)
                                        {
                                            float _19290 = 2.0 * _19120;
                                            float _19291 = 3.0 - _19290;
                                            float _19292 = 1.0 + _19290;
                                            _19102 = vec4(_19291, _19292, 0.0, 0.0);
                                            _19103 = vec4(((2.0 - _19120) / _19291) - 1.0, (_19120 / _19292) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_18973 == 5)
                                            {
                                                float _19275 = 3.0 * _19120;
                                                float _19276 = 4.0 - _19275;
                                                float _19277 = 1.0 + _19275;
                                                _19102 = vec4(_19276, 7.0, _19277, 0.0);
                                                _19103 = vec4(((3.0 - (2.0 * _19120)) / _19276) - 2.0, (3.0 + _19120) * 0.14285714924335479736328125, (_19120 / _19277) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _19249 = 5.0 * _19120;
                                                float _19250 = _19249 - 6.0;
                                                float _19251 = 11.0 * _19120;
                                                float _19252 = _19251 - 28.0;
                                                float _19254 = (-17.0) - _19251;
                                                float _19256 = (-1.0) - _19249;
                                                _19102 = vec4(_19250, _19252, _19254, _19256);
                                                float _19258 = 4.0 * _19120;
                                                _19103 = vec4(((_19258 - 5.0) / _19250) - 3.0, ((_19258 - 16.0) / _19252) - 1.0, (((-5.0) - (7.0 * _19120)) / _19254) + 1.0, ((-_19120) / _19256) + 3.0);
                                            }
                                        }
                                        int _19123 = (_18973 / 2) + 1;
                                        int _19104 = 0;
                                        float _19105 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_19104 < 4))
                                            {
                                                break;
                                            }
                                            if (_19104 >= _19123)
                                            {
                                                break;
                                            }
                                            int _19106 = 0;
                                            for (;;)
                                            {
                                                if (!(_19106 < 4))
                                                {
                                                    break;
                                                }
                                                if (_19106 >= _19123)
                                                {
                                                    break;
                                                }
                                                int _19148 = _19106;
                                                do
                                                {
                                                    vec2 _19309 = clamp(_19117 + (vec2(_19101[_19148], _19103[_19104]) * _19666), _20536.xy, _20536.zw);
                                                    if (_20537 < 0.0)
                                                    {
                                                        _19302 = texture(tex8, vec3(_19309, _20538));
                                                        break;
                                                    }
                                                    _19302 = texture(tex9, vec4(vec3(_19309, _20537), _20538));
                                                    break;
                                                } while(false);
                                                _19106++;
                                                _19105 += ((_19100[_19148] * _19102[_19104]) * _19302);
                                                continue;
                                            }
                                            _19104++;
                                            continue;
                                        }
                                        _18890 = _19105 / (dot(_19100, vec4(1.0)) * dot(_19102, vec4(1.0)));
                                        break;
                                    }
                                    if (_19667 == 6)
                                    {
                                        int _18983 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _18984 = _19668 * _19666;
                                        float _19328 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _19323 = 0;
                                        float _19324 = 0.0;
                                        float _19329 = float(_18983);
                                        for (;;)
                                        {
                                            if (!(_19323 < 32))
                                            {
                                                break;
                                            }
                                            if (_19323 >= _18983)
                                            {
                                                break;
                                            }
                                            float _19350 = (float(_19323) * 2.3999631404876708984375) + _19328;
                                            do
                                            {
                                                vec2 _19383 = clamp(_19665 + (vec2(cos(_19350), sin(_19350)) * (sqrt((float(_19323) + 0.5) / _19329) * _18984)), _20536.xy, _20536.zw);
                                                if (_20537 < 0.0)
                                                {
                                                    _19376 = texture(tex8, vec3(_19383, _20538));
                                                    break;
                                                }
                                                _19376 = texture(tex9, vec4(vec3(_19383, _20537), _20538));
                                                break;
                                            } while(false);
                                            _19323++;
                                            _19324 += _19376;
                                            continue;
                                        }
                                        _18890 = _19324 / _19329;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _19405 = clamp(_19665, _20536.xy, _20536.zw);
                                        if (_20537 < 0.0)
                                        {
                                            _19398 = texture(tex8, vec3(_19405, _20538));
                                            break;
                                        }
                                        _19398 = texture(tex9, vec4(vec3(_19405, _20537), _20538));
                                        break;
                                    } while(false);
                                    _18890 = _19398;
                                    break;
                                } while(false);
                                _18873 = _18890;
                                break;
                            } while(false);
                            _17612 = mix(_18326, _18873, _17610);
                        }
                        else
                        {
                            _17612 = _18326;
                        }
                        _17607 = mix(1.0, _17612, SceneLights_1.gObjectLights.data[_16953].shadow.y);
                        break;
                    } while(false);
                    _16954 = _17607;
                }
                else
                {
                    _16954 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_16953].shadow.x + 0.5) - 1) == 16)
                {
                    _16952 = _16954;
                }
                do
                {
                    int _19427 = int(SceneLights_1.gObjectLights.data[_16953].color.w);
                    if (_19427 == 3)
                    {
                        _19422 = -SceneLights_1.gObjectLights.data[_16953].direction.xyz;
                        _19420 = 0.0;
                        _19421 = 1.0;
                    }
                    else
                    {
                        vec3 _19432 = SceneLights_1.gObjectLights.data[_16953].position.xyz - _17068;
                        float _19434 = max(length(_19432), 9.9999999747524270787835121154785e-07);
                        if (_19434 >= SceneLights_1.gObjectLights.data[_16953].position.w)
                        {
                            break;
                        }
                        vec3 _19440 = _19432 / vec3(_19434);
                        float _19441 = _19434 / SceneLights_1.gObjectLights.data[_16953].position.w;
                        float _19446 = clamp(1.0 - (((_19441 * _19441) * _19441) * _19441), 0.0, 1.0);
                        float _19458 = (_19446 * _19446) / max((SceneLights_1.gObjectLights.data[_16953].attenuation.x + (SceneLights_1.gObjectLights.data[_16953].attenuation.y * _19434)) + ((SceneLights_1.gObjectLights.data[_16953].attenuation.z * _19434) * _19434), 9.9999999747524270787835121154785e-07);
                        if (_19427 == 2)
                        {
                            float _19500 = dot(-_19440, SceneLights_1.gObjectLights.data[_16953].direction.xyz);
                            if (_19500 <= SceneLights_1.gObjectLights.data[_16953].spot.y)
                            {
                                break;
                            }
                            if (_19500 < SceneLights_1.gObjectLights.data[_16953].spot.x)
                            {
                                _19421 = _19458 * pow(max((_19500 - SceneLights_1.gObjectLights.data[_16953].spot.y) / max(SceneLights_1.gObjectLights.data[_16953].spot.x - SceneLights_1.gObjectLights.data[_16953].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_16953].direction.w);
                            }
                            else
                            {
                                _19421 = _19458;
                            }
                            _19420 = 0.0;
                        }
                        else
                        {
                            if (_19427 == 4)
                            {
                                vec3 _19465 = -_19432;
                                float _19468 = dot(_19465, SceneLights_1.gObjectLights.data[_16953].direction.xyz);
                                if (_19468 <= SceneLights_1.gObjectLights.data[_16953].attenuation.w)
                                {
                                    break;
                                }
                                float _19480 = sqrt(SceneLights_1.gObjectLights.data[_16953].attenuation.w * 0.5);
                                if (_19480 > 0.0)
                                {
                                    _19420 = smoothstep(SceneLights_1.gObjectLights.data[_16953].attenuation.w, SceneLights_1.gObjectLights.data[_16953].attenuation.w + _19480, _19468);
                                }
                                else
                                {
                                    _19420 = 1.0;
                                }
                                float _19488 = dot(_19465, cross(SceneLights_1.gObjectLights.data[_16953].direction.xyz, SceneLights_1.gObjectLights.data[_16953].up.xyz) * SceneLights_1.gObjectLights.data[_16953].up.w) / _19468;
                                float _19490 = dot(_19465, SceneLights_1.gObjectLights.data[_16953].up.xyz) / _19468;
                                float _19571 = SceneLights_1.gObjectLights.data[_16953].beam.y + (SceneLights_1.gObjectLights.data[_16953].beam.w * clamp(_19488 / SceneLights_1.gObjectLights.data[_16953].shape.z, 0.0, 1.0));
                                float _19588 = SceneLights_1.gObjectLights.data[_16953].spot.y / max(abs(_19490 - SceneLights_1.gObjectLights.data[_16953].spot.x), SceneLights_1.gObjectLights.data[_16953].spot.y);
                                float _19492 = _19420;
                                _19420 = max(0.0, SceneLights_1.gObjectLights.data[_16953].direction.w);
                                _19421 = _19458 * (((((1.0 - smoothstep(SceneLights_1.gObjectLights.data[_16953].shape.x, SceneLights_1.gObjectLights.data[_16953].beam.x, abs(_19488))) * (1.0 - smoothstep(_19571 - SceneLights_1.gObjectLights.data[_16953].spot.w, _19571 + SceneLights_1.gObjectLights.data[_16953].spot.w, _19490))) * (1.0 - smoothstep(SceneLights_1.gObjectLights.data[_16953].shape.y, SceneLights_1.gObjectLights.data[_16953].beam.z, -_19490))) * mix(SceneLights_1.gObjectLights.data[_16953].shape.w, 1.0, _19588 * _19588)) * _19492);
                            }
                            else
                            {
                                _19420 = 0.0;
                                _19421 = _19458;
                            }
                        }
                        _19422 = _19440;
                    }
                    float _19526 = _19421 * _16954;
                    float _19528 = dot(_5422, _19422);
                    float _19533 = (_19528 + _19420) / (1.0 + _19420);
                    if (_19533 <= 0.0)
                    {
                        break;
                    }
                    _16950 += ((SceneLights_1.gObjectLights.data[_16953].color.xyz * _19533) * _19526);
                    if (_19528 <= 0.0)
                    {
                        break;
                    }
                    _16951 += ((SceneLights_1.gObjectLights.data[_16953].color.xyz * pow(max(dot(_5422, normalize(_19422 + _17056)), 0.0), _17060)) * _19526);
                    break;
                } while(false);
                _16953++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _16954 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _16954 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _16948 = max(_17592 - (_17547 * ((1.0 - _16952) * SceneLights_1.gLateParams.y)), vec3(0.0));
                _16949 = _20505 * (1.0 - ((1.0 - _16952) * SceneLights_1.gLateParams.y));
            }
            else
            {
                _16948 = _17592;
                _16949 = _20505;
            }
            _16948 = (_16948 + (max(_17325 - _17547, vec3(0.0)) * min(_16950, vec3(1.0)))) + min(_16951 * _16954, vec3(1.0));
        }
        else
        {
            _16949 = _20505;
            _16948 = _17325;
        }
        vec3 _19600 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _19602 = _19600 * vec3(0.077399380505084991455078125);
        vec3 _19607 = pow((_19600 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _19595;
        if (_19600.x <= 0.040449999272823333740234375)
        {
            _19595 = _19602.x;
        }
        else
        {
            _19595 = _19607.x;
        }
        float _19596;
        if (_19600.y <= 0.040449999272823333740234375)
        {
            _19596 = _19602.y;
        }
        else
        {
            _19596 = _19607.y;
        }
        float _19597;
        if (_19600.z <= 0.040449999272823333740234375)
        {
            _19597 = _19602.z;
        }
        else
        {
            _19597 = _19607.z;
        }
        _16947 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_19595, _19596, _19597), _16948 + _16949, vec3(_17171)), _20502.w);
        break;
    } while(false);
    rhi_FragColor = _16947;
}

