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
    bool _17721 = false;
    bool _14574 = false;
    bool _14367 = false;
    bool _13662 = false;
    bool _11845 = false;
    bool _11638 = false;
    bool _10933 = false;
    bool _9116 = false;
    bool _8909 = false;
    bool _8204 = false;
    vec3 _5514 = dFdx(vView.xyz);
    vec3 _5517 = dFdy(vView.xyz);
    vec3 _5489 = normalize(cross(_5514, _5517));
    vec3 _5483;
    if (dot(_5489, vView.xyz) > 0.0)
    {
        _5483 = -_5489;
    }
    else
    {
        _5483 = _5489;
    }
    float _5496 = length(vNormal.xyz);
    if (_5496 > 9.9999999747524270787835121154785e-07)
    {
        _5483 = vNormal.xyz / vec3(_5496);
    }
    else
    {
        _5483 = vec3(0.0, 0.0, -1.0);
    }
    if (dot(_5483, _5483) < (-0.89999997615814208984375))
    {
        _5483 = -_5483;
    }
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    float _5519;
    do
    {
        int _5520;
        if ((SceneObject_1.gObjectFlags.w & 4) != 0)
        {
            _5520 = (SceneObject_1.gObjectFlags.w >> 8) & 255;
        }
        else
        {
            _5520 = -1;
        }
        bool _5521;
        if (_5520 >= 0)
        {
            _5521 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _5521 = false;
        }
        if (_5521)
        {
            float _5555 = (SceneMaterial_1.gMatParams.z * float(_5520)) * 0.0039215688593685626983642578125;
            float _5522;
            if (_5555 > 0.9900000095367431640625)
            {
                _5522 = 1.0;
            }
            else
            {
                _5522 = _5555;
            }
            _5519 = _5522;
            break;
        }
        _5519 = SceneMaterial_1.gMatDiffuse.w;
        break;
    } while(false);
    vec4 _203 = vec4(SceneMaterial_1.gMatDiffuse.xyz, _5519);
    bool _5584 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    vec3 _5814 = dFdx(vView.xyz);
    vec3 _5817 = dFdy(vView.xyz);
    vec3 _5589 = cross(_5814, _5817);
    bool _5590 = STAGES > 0;
    vec4 _5567;
    if (_5590)
    {
        if (S0_TEX != 0)
        {
            vec2 _5818;
            if (S0_UV == 1)
            {
                _5818 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _5818 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _5818 = vUv3;
                    }
                    else
                    {
                        _5818 = vUv0;
                    }
                }
            }
            _5567 = texture(tex0, _5818);
        }
        else
        {
            _5567 = vec4(1.0);
        }
    }
    else
    {
        _5567 = vec4(1.0);
    }
    bool _5602 = STAGES > 1;
    vec4 _5568;
    vec2 _5569;
    if (_5602)
    {
        if (S1_TEX != 0)
        {
            vec2 _5838;
            if (S1_UV == 1)
            {
                _5838 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _5838 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _5838 = vUv3;
                    }
                    else
                    {
                        _5838 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _5858;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _5877 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _5880 = cos(_5877) * SceneMaterial_1.gStageBump.data[0].x;
                        float _5882 = sin(_5877) * SceneMaterial_1.gStageBump.data[0].x;
                        _5858 = vec4(_5880, _5882, -_5882, _5880);
                    }
                    else
                    {
                        _5858 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _5894 = ((_5567.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5896 = _5894.x;
                    float _5899 = _5894.y;
                    _5569 = _5838 + vec2((_5858.x * _5896) + (_5858.z * _5899), (_5858.y * _5896) + (_5858.w * _5899));
                }
                else
                {
                    _5569 = _5838;
                }
            }
            else
            {
                _5569 = _5838;
            }
            _5568 = texture(tex1, _5569);
        }
        else
        {
            _5568 = vec4(1.0);
        }
    }
    else
    {
        _5568 = vec4(1.0);
    }
    bool _5627 = STAGES > 2;
    vec4 _5570;
    if (_5627)
    {
        if (S2_TEX != 0)
        {
            vec2 _5908;
            if (S2_UV == 1)
            {
                _5908 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _5908 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _5908 = vUv3;
                    }
                    else
                    {
                        _5908 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _5928;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _5947 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _5950 = cos(_5947) * SceneMaterial_1.gStageBump.data[1].x;
                        float _5952 = sin(_5947) * SceneMaterial_1.gStageBump.data[1].x;
                        _5928 = vec4(_5950, _5952, -_5952, _5950);
                    }
                    else
                    {
                        _5928 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _5964 = ((_5568.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _5966 = _5964.x;
                    float _5969 = _5964.y;
                    _5569 = _5908 + vec2((_5928.x * _5966) + (_5928.z * _5969), (_5928.y * _5966) + (_5928.w * _5969));
                }
                else
                {
                    _5569 = _5908;
                }
            }
            else
            {
                _5569 = _5908;
            }
            _5570 = texture(tex2, _5569);
        }
        else
        {
            _5570 = vec4(1.0);
        }
    }
    else
    {
        _5570 = vec4(1.0);
    }
    bool _5652 = STAGES > 3;
    vec4 _5571;
    if (_5652)
    {
        if (S3_TEX != 0)
        {
            vec2 _5978;
            if (S3_UV == 1)
            {
                _5978 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _5978 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _5978 = vUv3;
                    }
                    else
                    {
                        _5978 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _5998;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _6017 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _6020 = cos(_6017) * SceneMaterial_1.gStageBump.data[2].x;
                        float _6022 = sin(_6017) * SceneMaterial_1.gStageBump.data[2].x;
                        _5998 = vec4(_6020, _6022, -_6022, _6020);
                    }
                    else
                    {
                        _5998 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _6034 = ((_5570.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _6036 = _6034.x;
                    float _6039 = _6034.y;
                    _5569 = _5978 + vec2((_5998.x * _6036) + (_5998.z * _6039), (_5998.y * _6036) + (_5998.w * _6039));
                }
                else
                {
                    _5569 = _5978;
                }
            }
            else
            {
                _5569 = _5978;
            }
            _5571 = texture(tex3, _5569);
        }
        else
        {
            _5571 = vec4(1.0);
        }
    }
    else
    {
        _5571 = vec4(1.0);
    }
    if (_5590)
    {
        if (S0_TEX == 2)
        {
            if (_5567.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5602)
    {
        if (S1_TEX == 2)
        {
            if (_5568.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5627)
    {
        if (S2_TEX == 2)
        {
            if (_5570.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_5652)
    {
        if (S3_TEX == 2)
        {
            if (_5571.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _5572;
    if (_5584)
    {
        _5572 = S0_COLOR_OP != 22;
    }
    else
    {
        _5572 = false;
    }
    vec4 _6048;
    if (_5572)
    {
        vec3 _6097 = clamp(_5567.xyz, vec3(0.0), vec3(1.0));
        vec3 _6065 = _6097 * 12.9200000762939453125;
        vec3 _6069 = (pow(_6097, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6059;
        if (_6097.x <= 0.003130800090730190277099609375)
        {
            _6059 = _6065.x;
        }
        else
        {
            _6059 = _6069.x;
        }
        float _6060;
        if (_6097.y <= 0.003130800090730190277099609375)
        {
            _6060 = _6065.y;
        }
        else
        {
            _6060 = _6069.y;
        }
        float _6061;
        if (_6097.z <= 0.003130800090730190277099609375)
        {
            _6061 = _6065.z;
        }
        else
        {
            _6061 = _6069.z;
        }
        _6048 = vec4(vec3(_6059, _6060, _6061), _5567.w);
    }
    else
    {
        _6048 = _5567;
    }
    bool _6098;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6098 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _6098 = false;
    }
    vec4 _6099;
    if (_6098)
    {
        _6099 = vec4(0.0, 0.0, 0.0, _6048.w);
    }
    else
    {
        _6099 = _6048;
    }
    if (_5584)
    {
        _5572 = S1_COLOR_OP != 22;
    }
    else
    {
        _5572 = false;
    }
    vec4 _6126;
    if (_5572)
    {
        vec3 _6175 = clamp(_5568.xyz, vec3(0.0), vec3(1.0));
        vec3 _6143 = _6175 * 12.9200000762939453125;
        vec3 _6147 = (pow(_6175, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6137;
        if (_6175.x <= 0.003130800090730190277099609375)
        {
            _6137 = _6143.x;
        }
        else
        {
            _6137 = _6147.x;
        }
        float _6138;
        if (_6175.y <= 0.003130800090730190277099609375)
        {
            _6138 = _6143.y;
        }
        else
        {
            _6138 = _6147.y;
        }
        float _6139;
        if (_6175.z <= 0.003130800090730190277099609375)
        {
            _6139 = _6143.z;
        }
        else
        {
            _6139 = _6147.z;
        }
        _6126 = vec4(vec3(_6137, _6138, _6139), _5568.w);
    }
    else
    {
        _6126 = _5568;
    }
    bool _6176;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6176 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _6176 = false;
    }
    vec4 _6177;
    if (_6176)
    {
        _6177 = vec4(0.0, 0.0, 0.0, _6126.w);
    }
    else
    {
        _6177 = _6126;
    }
    vec4 _5573 = _6177;
    if (_5584)
    {
        _5572 = S2_COLOR_OP != 22;
    }
    else
    {
        _5572 = false;
    }
    vec4 _6204;
    if (_5572)
    {
        vec3 _6253 = clamp(_5570.xyz, vec3(0.0), vec3(1.0));
        vec3 _6221 = _6253 * 12.9200000762939453125;
        vec3 _6225 = (pow(_6253, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6215;
        if (_6253.x <= 0.003130800090730190277099609375)
        {
            _6215 = _6221.x;
        }
        else
        {
            _6215 = _6225.x;
        }
        float _6216;
        if (_6253.y <= 0.003130800090730190277099609375)
        {
            _6216 = _6221.y;
        }
        else
        {
            _6216 = _6225.y;
        }
        float _6217;
        if (_6253.z <= 0.003130800090730190277099609375)
        {
            _6217 = _6221.z;
        }
        else
        {
            _6217 = _6225.z;
        }
        _6204 = vec4(vec3(_6215, _6216, _6217), _5570.w);
    }
    else
    {
        _6204 = _5570;
    }
    bool _6254;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6254 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _6254 = false;
    }
    vec4 _6255;
    if (_6254)
    {
        _6255 = vec4(0.0, 0.0, 0.0, _6204.w);
    }
    else
    {
        _6255 = _6204;
    }
    vec4 _5574 = _6255;
    vec4 _6282;
    if (_5584)
    {
        vec3 _6331 = clamp(_5571.xyz, vec3(0.0), vec3(1.0));
        vec3 _6299 = _6331 * 12.9200000762939453125;
        vec3 _6303 = (pow(_6331, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _6293;
        if (_6331.x <= 0.003130800090730190277099609375)
        {
            _6293 = _6299.x;
        }
        else
        {
            _6293 = _6303.x;
        }
        float _6294;
        if (_6331.y <= 0.003130800090730190277099609375)
        {
            _6294 = _6299.y;
        }
        else
        {
            _6294 = _6303.y;
        }
        float _6295;
        if (_6331.z <= 0.003130800090730190277099609375)
        {
            _6295 = _6299.z;
        }
        else
        {
            _6295 = _6303.z;
        }
        _6282 = vec4(vec3(_6293, _6294, _6295), _5571.w);
    }
    else
    {
        _6282 = _5571;
    }
    bool _6332;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _6332 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _6332 = false;
    }
    vec4 _6333;
    if (_6332)
    {
        _6333 = vec4(0.0, 0.0, 0.0, _6282.w);
    }
    else
    {
        _6333 = _6282;
    }
    vec4 _5575 = _6333;
    if (_5602)
    {
        _5572 = S1_TEX != 0;
    }
    else
    {
        _5572 = false;
    }
    if (_5572)
    {
        _5572 = S1_COLOR_OP != 22;
    }
    else
    {
        _5572 = false;
    }
    if (_5572)
    {
        _5572 = (SceneMaterial_1.gMatFlags.w & 256) != 0;
    }
    else
    {
        _5572 = false;
    }
    if (_5572)
    {
        vec4 _6361;
        do
        {
            if ((SceneMaterial_1.gMatFlags.w & 256) == 0)
            {
                _6361 = _5568;
                break;
            }
            bool _6374 = _5568.w > 0.5;
            vec3 _6362;
            if (_6374)
            {
                _6362 = vec3(SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z);
            }
            else
            {
                _6362 = SceneEnvironment_1.gDialTint.xyz * SceneEnvironment_1.gDialParams.y;
            }
            vec3 _6394 = _6362;
            vec3 _6395 = _5568.xyz * _6394;
            float _6401 = max(max(_6395.x, _6395.y), max(_6395.z, 0.001000000047497451305389404296875));
            vec3 _6408 = _6395 * ((0.800000011920928955078125 * (1.0 - exp(_6401 * (-1.25)))) / _6401);
            if (!_6374)
            {
                _6362 = _6408 + (SceneEnvironment_1.gDialTint.xyz * ((SceneEnvironment_1.gDialParams.x * _5568.w) * (1.0 - dot(_6099.xyz, vec3(0.2989999949932098388671875, 0.58700001239776611328125, 0.114000000059604644775390625)))));
            }
            else
            {
                _6362 = _6408;
            }
            _6361 = vec4(_6362 * SceneEnvironment_1.gDialTint.w, _5568.w);
            break;
        } while(false);
        _5573 = _6361;
    }
    vec3 _5576 = vec3(0.0);
    do
    {
        if (SceneWater_1.gWaterProbe.w < 0.0)
        {
            break;
        }
        int _6450 = (SceneObject_1.gObjectFlags.x >> 16) & 3;
        vec2 _6435;
        if (S0_COLOR_OP == 22)
        {
            if (S0_TEX != 0)
            {
                vec4 _6518;
                if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                {
                    float _6537 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                    float _6540 = cos(_6537) * SceneMaterial_1.gStageBump.data[0].x;
                    float _6542 = sin(_6537) * SceneMaterial_1.gStageBump.data[0].x;
                    _6518 = vec4(_6540, _6542, -_6542, _6540);
                }
                else
                {
                    _6518 = SceneMaterial_1.gStageBump.data[0];
                }
                vec2 _6554 = ((_5567.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6556 = _6554.x;
                float _6559 = _6554.y;
                _6435 = vec2((_6518.x * _6556) + (_6518.z * _6559), (_6518.y * _6556) + (_6518.w * _6559));
            }
            else
            {
                _6435 = vec2(0.0);
            }
        }
        else
        {
            _6435 = vec2(0.0);
        }
        vec2 _6436;
        if (S1_COLOR_OP == 22)
        {
            if (S1_TEX != 0)
            {
                vec4 _6568;
                if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                {
                    float _6587 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                    float _6590 = cos(_6587) * SceneMaterial_1.gStageBump.data[1].x;
                    float _6592 = sin(_6587) * SceneMaterial_1.gStageBump.data[1].x;
                    _6568 = vec4(_6590, _6592, -_6592, _6590);
                }
                else
                {
                    _6568 = SceneMaterial_1.gStageBump.data[1];
                }
                vec2 _6604 = ((_5568.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6606 = _6604.x;
                float _6609 = _6604.y;
                _6436 = vec2((_6568.x * _6606) + (_6568.z * _6609), (_6568.y * _6606) + (_6568.w * _6609));
            }
            else
            {
                _6436 = vec2(0.0);
            }
        }
        else
        {
            _6436 = vec2(0.0);
        }
        vec2 _6437;
        if (S2_COLOR_OP == 22)
        {
            if (S2_TEX != 0)
            {
                vec4 _6618;
                if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                {
                    float _6637 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                    float _6640 = cos(_6637) * SceneMaterial_1.gStageBump.data[2].x;
                    float _6642 = sin(_6637) * SceneMaterial_1.gStageBump.data[2].x;
                    _6618 = vec4(_6640, _6642, -_6642, _6640);
                }
                else
                {
                    _6618 = SceneMaterial_1.gStageBump.data[2];
                }
                vec2 _6654 = ((_5570.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _6656 = _6654.x;
                float _6659 = _6654.y;
                _6437 = vec2((_6618.x * _6656) + (_6618.z * _6659), (_6618.y * _6656) + (_6618.w * _6659));
            }
            else
            {
                _6437 = vec2(0.0);
            }
        }
        else
        {
            _6437 = vec2(0.0);
        }
        if (STAGES > 1)
        {
            if (S1_TEX != 0)
            {
                if (_6450 == 1)
                {
                    vec3 _6668;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _6668 = vNormal.xyz;
                    }
                    else
                    {
                        _6668 = _5589;
                    }
                    if (dot(_6668, vView.xyz) > 0.0)
                    {
                        _6668 = -_6668;
                    }
                    vec3 _6872 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6909 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6913 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6917 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _6918 = cross(_6913, _6917);
                    vec3 _6927 = vec3(dot(_6872, _6918), dot(_6872, cross(_6917, _6909)), dot(_6872, cross(_6909, _6913))) / vec3(dot(_6909, _6918));
                    vec3 _6693 = -vView.xyz;
                    vec3 _7018 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7022 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7026 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7027 = cross(_7022, _7026);
                    vec3 _6695 = normalize(vec3(dot(_6693, _7027), dot(_6693, cross(_7026, _7018)), dot(_6693, cross(_7018, _7022))) / vec3(dot(_7018, _7027)));
                    vec3 _7127 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7131 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7135 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7136 = cross(_7131, _7135);
                    vec3 _6698 = normalize(vec3(dot(_6668, _7136), dot(_6668, cross(_7135, _7127)), dot(_6668, cross(_7127, _7131))) / vec3(dot(_7127, _7136)));
                    vec3 _6703 = normalize(vec3(_6698.xy * 0.00999999977648258209228515625, _6698.z));
                    vec3 _6669;
                    if (abs(_6703.z) < 0.89999997615814208984375)
                    {
                        _6669 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _6669 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _6712 = normalize(cross(_6669, _6703));
                    vec2 _6716 = _6435 * SceneWater_1.gWaterParams.x;
                    vec3 _6724 = normalize((_6703 + (_6712 * _6716.x)) + (cross(_6703, _6712) * _6716.y));
                    vec3 _6726 = reflect(-_6695, _6724);
                    float _6727 = dot(_6726, _6703);
                    vec3 _6670;
                    if (_6727 < 0.0)
                    {
                        _6670 = normalize(_6726 - (_6703 * (2.0 * _6727)));
                    }
                    else
                    {
                        _6670 = _6726;
                    }
                    float _7235 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _7257 = vec4(_6927, 1.0);
                    vec3 _7265 = vec3(dot(_7257, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_7257, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_7257, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _7304 = _7265 + (vec3(dot(_6703, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_6703, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_6703, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_7265.z))));
                    vec3 _6751 = normalize(vec3(dot(_6670, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_6670, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_6670, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _7342 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _20250;
                    float _20251;
                    float _20252;
                    float _20253;
                    float _20254;
                    do
                    {
                        vec2 _20286 = vec2(0.0);
                        float _20287 = 0.0;
                        float _20288 = 0.0;
                        float _20289 = 0.0;
                        float _20290 = 0.0;
                        bool _7364;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _7364 = true;
                        }
                        else
                        {
                            _7364 = _7235 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_7364)
                        {
                            _7364 = true;
                        }
                        else
                        {
                            _7364 = _7304.z <= 0.0500000007450580596923828125;
                        }
                        if (_7364)
                        {
                            _20250 = _20286;
                            _20251 = _20287;
                            _20252 = _20288;
                            _20253 = _20289;
                            _20254 = _20290;
                            break;
                        }
                        float _7419 = _6751.z;
                        float _7365;
                        if (_7419 < 0.0)
                        {
                            _7365 = min(SceneWater_1.gWaterSsr.params.z, (_7304.z - 0.0500000007450580596923828125) / (-_7419));
                        }
                        else
                        {
                            _7365 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_7365 <= 0.0)
                        {
                            _20250 = _20286;
                            _20251 = _20287;
                            _20252 = _20288;
                            _20253 = _20289;
                            _20254 = _20290;
                            break;
                        }
                        vec3 _7436 = _7304 + (_6751 * _7365);
                        float _7725 = _7304.z;
                        vec3 _7746 = vec3((((vec2(((_7304.x * SceneWater_1.gWaterSsr.projection.x) / _7725) + SceneWater_1.gWaterSsr.projection.z, -(((_7304.y * SceneWater_1.gWaterSsr.projection.y) / _7725) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _7725);
                        float _7753 = _7436.z;
                        vec3 _7774 = vec3((((vec2(((_7436.x * SceneWater_1.gWaterSsr.projection.x) / _7753) + SceneWater_1.gWaterSsr.projection.z, -(((_7436.y * SceneWater_1.gWaterSsr.projection.y) / _7753) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _7753);
                        vec2 _7446 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _7448 = _7746.xy;
                        vec2 _7449 = _7774.xy - _7448;
                        float _7450 = length(_7449);
                        float _7778 = _7449.x;
                        float _7775;
                        if (_7778 > 0.0)
                        {
                            _7775 = min(1.0, (_7446.x - _7746.x) / _7778);
                        }
                        else
                        {
                            if (_7778 < 0.0)
                            {
                                _7775 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _7746.x) / _7778);
                            }
                            else
                            {
                                _7775 = 1.0;
                            }
                        }
                        float _7797 = _7449.y;
                        if (_7797 > 0.0)
                        {
                            _7775 = min(_7775, (_7446.y - _7746.y) / _7797);
                        }
                        else
                        {
                            if (_7797 < 0.0)
                            {
                                _7775 = min(_7775, (SceneWater_1.gWaterSsr.viewport.y - _7746.y) / _7797);
                            }
                        }
                        float _7818 = max(_7775, 0.0);
                        if ((_7450 * _7818) < 1.5)
                        {
                            _20250 = _20286;
                            _20251 = _20287;
                            _20252 = _20288;
                            _20253 = _20289;
                            _20254 = _20290;
                            break;
                        }
                        int _7459 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _7368 = -1.0;
                        _7364 = true;
                        bool _7366 = false;
                        float _7369 = _7304.z;
                        float _7370 = 0.0;
                        bool _7367 = true;
                        float _7371 = 0.0;
                        int _7372 = 0;
                        int _7373 = 0;
                        float _7461 = _7746.z;
                        float _7466 = float(_7459);
                        float _7470 = _7774.z - _7461;
                        float _7374;
                        float _7375;
                        bool _7376;
                        bool _7377;
                        bool _7378;
                        bool _7379;
                        bool _7380;
                        bool _7381;
                        bool _7382;
                        bool _7386;
                        float _7387;
                        float _7388;
                        for (;;)
                        {
                            if (!(_7372 < 128))
                            {
                                _7374 = -1.0;
                                break;
                            }
                            if (_7373 >= _7459)
                            {
                                _7374 = -1.0;
                                break;
                            }
                            float _7489 = (((float(_7373) + 1.0) - _7342) / _7466) * _7818;
                            float _7491 = 1.0 / mix(_7461, _7774.z, _7489);
                            float _7494 = (_7368 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_7364)
                            {
                                _7376 = !_7366;
                            }
                            else
                            {
                                _7376 = false;
                            }
                            if (_7376)
                            {
                                _7377 = _7368 > 0.0;
                            }
                            else
                            {
                                _7377 = false;
                            }
                            if (_7377)
                            {
                                _7378 = _7369 < _7494;
                            }
                            else
                            {
                                _7378 = false;
                            }
                            if (_7378)
                            {
                                _7379 = _7494 < _7491;
                            }
                            else
                            {
                                _7379 = false;
                            }
                            if (_7379)
                            {
                                float _7524 = ((1.0 / _7494) - _7461) / _7470;
                                if (_7524 > _7370)
                                {
                                    _7380 = _7524 < _7489;
                                }
                                else
                                {
                                    _7380 = false;
                                }
                                if (_7380)
                                {
                                    _7374 = _7524;
                                    _7375 = _7494;
                                }
                                else
                                {
                                    _7374 = _7489;
                                    _7375 = _7491;
                                }
                            }
                            else
                            {
                                _7380 = _7379;
                                _7374 = _7489;
                                _7375 = _7491;
                            }
                            if (!_7380)
                            {
                                _7373++;
                            }
                            if ((_7374 * _7450) >= 1.5)
                            {
                                float _7546 = _7374;
                                vec2 _7548 = mix(_7448, _7774.xy, vec2(_7546));
                                vec4 _7828 = texelFetch(tex11, ivec2(int(_7548.x), int(_7548.y)), 0);
                                float _7830 = _7828.w;
                                float _7551 = _7375 - _7830;
                                if (_7551 > 0.0)
                                {
                                    _7381 = _7364;
                                }
                                else
                                {
                                    _7381 = false;
                                }
                                if (_7381)
                                {
                                    _7382 = _7551 < (SceneWater_1.gWaterSsr.params.y + abs(_7375 - _7369));
                                }
                                else
                                {
                                    _7382 = false;
                                }
                                if (_7382)
                                {
                                    float _7383 = _7370;
                                    float _7384 = _7374;
                                    int _7385 = 0;
                                    for (;;)
                                    {
                                        if (!(_7385 < 5))
                                        {
                                            break;
                                        }
                                        float _7582 = (_7383 + _7384) * 0.5;
                                        vec2 _7586 = mix(_7448, _7774.xy, vec2(_7582));
                                        if ((1.0 / mix(_7461, _7774.z, _7582)) > texelFetch(tex11, ivec2(int(_7586.x), int(_7586.y)), 0).w)
                                        {
                                            _7387 = _7383;
                                            _7388 = _7582;
                                        }
                                        else
                                        {
                                            _7387 = _7582;
                                            _7388 = _7384;
                                        }
                                        _7383 = _7387;
                                        _7384 = _7388;
                                        _7385++;
                                        continue;
                                    }
                                    float _7604 = 1.0 / mix(_7461, _7774.z, _7383);
                                    float _7607 = 1.0 / mix(_7461, _7774.z, _7384);
                                    vec2 _7612 = mix(_7448, _7774.xy, vec2(_7384));
                                    if ((_7607 - texelFetch(tex11, ivec2(int(_7612.x), int(_7612.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_7607 - _7604)))
                                    {
                                        vec2 _7858 = mix(_7448, _7774.xy, vec2(_7383)) - vec2(0.5);
                                        vec2 _7859 = floor(_7858);
                                        vec2 _7860 = _7858 - _7859;
                                        vec2 _7862 = _7859 + vec2(0.5);
                                        vec2 _7864 = _7859 + vec2(1.5, 0.5);
                                        float _7866 = _7860.x;
                                        vec2 _7868 = _7859 + vec2(0.5, 1.5);
                                        vec2 _7870 = _7859 + vec2(1.5);
                                        float _7622 = _7604 - mix(mix(texelFetch(tex11, ivec2(int(_7862.x), int(_7862.y)), 0).w, texelFetch(tex11, ivec2(int(_7864.x), int(_7864.y)), 0).w, _7866), mix(texelFetch(tex11, ivec2(int(_7868.x), int(_7868.y)), 0).w, texelFetch(tex11, ivec2(int(_7870.x), int(_7870.y)), 0).w, _7866), _7860.y);
                                        vec2 _7926 = mix(_7448, _7774.xy, vec2(_7384)) - vec2(0.5);
                                        vec2 _7927 = floor(_7926);
                                        vec2 _7928 = _7926 - _7927;
                                        vec2 _7930 = _7927 + vec2(0.5);
                                        vec2 _7932 = _7927 + vec2(1.5, 0.5);
                                        float _7934 = _7928.x;
                                        vec2 _7936 = _7927 + vec2(0.5, 1.5);
                                        vec2 _7938 = _7927 + vec2(1.5);
                                        float _7627 = _7607 - mix(mix(texelFetch(tex11, ivec2(int(_7930.x), int(_7930.y)), 0).w, texelFetch(tex11, ivec2(int(_7932.x), int(_7932.y)), 0).w, _7934), mix(texelFetch(tex11, ivec2(int(_7936.x), int(_7936.y)), 0).w, texelFetch(tex11, ivec2(int(_7938.x), int(_7938.y)), 0).w, _7934), _7928.y);
                                        if (_7627 > _7622)
                                        {
                                            _7368 = max(_7383 + ((_7384 - _7383) * clamp((-_7622) / (_7627 - _7622), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _7368 = _7384;
                                        }
                                        _7374 = _7368;
                                        break;
                                    }
                                }
                                bool _7647 = _7551 <= 0.0;
                                if (_7367)
                                {
                                    _7386 = _7647;
                                }
                                else
                                {
                                    _7386 = false;
                                }
                                _7367 = _7386;
                                _7368 = _7830;
                                _7364 = _7647;
                            }
                            if (_7367)
                            {
                                _7371 = _7374;
                            }
                            _7366 = _7380;
                            _7369 = _7375;
                            _7370 = _7374;
                            _7372++;
                            continue;
                        }
                        if (_7374 < 0.0)
                        {
                            float _7997 = _7304.z;
                            float _7998 = _7436.z - _7997;
                            float _7991;
                            if (abs(_7998) > 9.9999997473787516355514526367188e-05)
                            {
                                _7991 = clamp(((1.0 / mix(_7461, _7774.z, _7371)) - _7997) / _7998, 0.0, 1.0);
                            }
                            else
                            {
                                _7991 = _7371;
                            }
                            float _8008 = _7991 * _7365;
                            _20290 = _8008;
                            _20250 = _20286;
                            _20251 = _20287;
                            _20252 = _20288;
                            _20253 = _20289;
                            _20254 = _8008;
                            break;
                        }
                        vec2 _20315 = mix(_7448, _7774.xy, vec2(_7374));
                        float _20316 = 1.0 / mix(_7461, _7774.z, _7374);
                        float _8015 = _7304.z;
                        float _8016 = _7436.z - _8015;
                        float _8009;
                        if (abs(_8016) > 9.9999997473787516355514526367188e-05)
                        {
                            _8009 = clamp(((1.0 / mix(_7461, _7774.z, _7374)) - _8015) / _8016, 0.0, 1.0);
                        }
                        else
                        {
                            _8009 = _7374;
                        }
                        float _8026 = _8009 * _7365;
                        float _20317 = _8026;
                        float _20319 = _8026;
                        vec2 _7693 = min(_20315 - SceneWater_1.gWaterSsr.viewport.xy, _7446 - _20315) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _7375 = clamp(min(_7693.x, _7693.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _7375 = 1.0;
                        }
                        _20250 = _20315;
                        _20251 = _20316;
                        _20252 = _20317;
                        _20253 = ((_7375 * clamp((_7419 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_20317 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _7235));
                        _20254 = _20319;
                        break;
                    } while(false);
                    vec3 _20216;
                    bool _20217;
                    do
                    {
                        vec3 _20229 = _6670;
                        bool _20230 = false;
                        if (_20252 > 0.0)
                        {
                            vec3 _8040 = (_6927 + (_6670 * _20252)) - SceneWater_1.gWaterProbe.xyz;
                            float _8041 = length(_8040);
                            if (_8041 > 0.5)
                            {
                                vec3 _8045 = _8040 / vec3(_8041);
                                _20229 = _8045;
                                _20216 = _8045;
                                _20217 = _20230;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _8073;
                            do
                            {
                                vec3 _8074 = _6927;
                                int _8083 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_8083 == 1)
                                {
                                    vec3 _8093 = _8074;
                                    vec2 _8099 = abs(_8093.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _8104 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_8099.x, _8099.y));
                                    if (_8104 <= 0.0)
                                    {
                                        _8073 = _6670;
                                        break;
                                    }
                                    vec3 _8109 = _8074;
                                    _8109.z = clamp(_8109.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _8074 = _8109;
                                    float _8075;
                                    if (abs(_6670.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _8075 = _6670.x;
                                    }
                                    else
                                    {
                                        _8075 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _8076;
                                    if (abs(_6670.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _8076 = _6670.y;
                                    }
                                    else
                                    {
                                        _8076 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _8077;
                                    if (abs(_6670.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _8077 = _6670.z;
                                    }
                                    else
                                    {
                                        _8077 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _8134 = _8075;
                                    vec3 _8137 = vec3(_8134, _8076, _8077);
                                    vec3 _8144 = max((SceneWater_1.gWaterBoxMax.xyz - _8074) / _8137, (SceneWater_1.gWaterBoxMin.xyz - _8074) / _8137);
                                    float _8149 = min(_8144.x, min(_8144.y, _8144.z));
                                    if (_8149 <= 0.0)
                                    {
                                        _8073 = _6670;
                                        break;
                                    }
                                    vec3 _8157 = normalize((_8074 + (_6670 * _8149)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_6670.z > 0.0)
                                    {
                                        _8075 = _8104 * clamp((_8157.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _8075 = _8104;
                                    }
                                    _8073 = normalize(mix(_6670, _8157, vec3(_8075)));
                                    break;
                                }
                                if (_8083 == 2)
                                {
                                    vec3 _8181;
                                    do
                                    {
                                        vec3 _8185 = _8074 - SceneWater_1.gWaterProbe.xyz;
                                        float _8186 = dot(_8185, _6670);
                                        float _8189 = dot(_8185, _8185) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_8189 >= 0.0)
                                        {
                                            _8181 = _6670;
                                            break;
                                        }
                                        _8181 = normalize(_8185 + (_6670 * ((-_8186) + sqrt(max((_8186 * _8186) - _8189, 0.0)))));
                                        break;
                                    } while(false);
                                    _8073 = _8181;
                                    break;
                                }
                                _8073 = _6670;
                                break;
                            } while(false);
                            _20229 = _8073;
                            _20216 = _8073;
                            _20217 = _20230;
                            break;
                        }
                        _8204 = false;
                        vec3 _8030;
                        bool _8205;
                        do
                        {
                            _8030 = _6670;
                            float _8355 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _8219 = _6927 - SceneWater_1.gWaterProbe.xyz;
                            float _8221 = max(length(_8219), 0.5);
                            float _8206;
                            if (length(_8219) > 0.5)
                            {
                                _8206 = length(_8219) - textureLod(tex10, vec3(_8219.xzy), 0.0).w;
                            }
                            else
                            {
                                _8206 = -1.0;
                            }
                            float _8207;
                            if (_20254 > 0.0)
                            {
                                vec3 _8233 = _8219 + (_6670 * _20254);
                                vec3 _8386 = vec3(_8233.xzy);
                                vec3 _8388;
                                do
                                {
                                    vec3 _8392 = abs(_8386);
                                    float _8393 = _8392.x;
                                    float _8394 = _8392.y;
                                    float _8397 = max(_8393, max(_8394, _8392.z));
                                    vec3 _8399 = _8386 / vec3(_8397);
                                    vec3 _8414 = (((min(floor(((_8399 * 0.5) + vec3(0.5)) * _8355), vec3(_8355 - 1.0)) + vec3(0.5)) / vec3(_8355)) * 2.0) - vec3(1.0);
                                    if (_8393 >= _8397)
                                    {
                                        _8388 = vec3(_8399.x, _8414.yz);
                                        break;
                                    }
                                    if (_8394 >= _8397)
                                    {
                                        _8388 = vec3(_8414.x, _8399.y, _8414.z);
                                        break;
                                    }
                                    _8388 = vec3(_8414.xy, _8399.z);
                                    break;
                                } while(false);
                                _8206 = _20254;
                                _8207 = length(_8233) - textureLod(tex10, _8388, 0.0).w;
                            }
                            else
                            {
                                float _8230 = _8206;
                                _8206 = 0.0;
                                _8207 = _8230;
                            }
                            int _8208 = 1;
                            bool _8209;
                            float _8214;
                            vec3 _8452;
                            vec3 _8516;
                            for (;;)
                            {
                                bool _8238_ladder_break = false;
                                do
                                {
                                    if (!(_8208 <= 12))
                                    {
                                        _8238_ladder_break = true;
                                        break;
                                    }
                                    float _8247 = float(_8208) * 0.07916666567325592041015625;
                                    float _8250 = (_8221 * _8247) / (1.0 - _8247);
                                    if (_8250 <= _8206)
                                    {
                                        break;
                                    }
                                    vec3 _8256 = _8219 + (_6670 * _8250);
                                    vec3 _8450 = vec3(_8256.xzy);
                                    do
                                    {
                                        vec3 _8456 = abs(_8450);
                                        float _8457 = _8456.x;
                                        float _8458 = _8456.y;
                                        float _8461 = max(_8457, max(_8458, _8456.z));
                                        vec3 _8463 = _8450 / vec3(_8461);
                                        vec3 _8478 = (((min(floor(((_8463 * 0.5) + vec3(0.5)) * _8355), vec3(_8355 - 1.0)) + vec3(0.5)) / vec3(_8355)) * 2.0) - vec3(1.0);
                                        if (_8457 >= _8461)
                                        {
                                            _8452 = vec3(_8463.x, _8478.yz);
                                            break;
                                        }
                                        if (_8458 >= _8461)
                                        {
                                            _8452 = vec3(_8478.x, _8463.y, _8478.z);
                                            break;
                                        }
                                        _8452 = vec3(_8478.xy, _8463.z);
                                        break;
                                    } while(false);
                                    float _8444 = length(_8256) - textureLod(tex10, _8452, 0.0).w;
                                    if (_8444 >= 0.0)
                                    {
                                        _8209 = _8207 < 0.0;
                                    }
                                    else
                                    {
                                        _8209 = false;
                                    }
                                    if (_8209)
                                    {
                                        float _8210 = _8206;
                                        float _8211 = _8250;
                                        float _8212 = _8444;
                                        int _8213 = 0;
                                        for (;;)
                                        {
                                            if (!(_8213 < 5))
                                            {
                                                break;
                                            }
                                            float _8276 = _8211;
                                            float _8278 = (_8210 + _8276) * 0.5;
                                            vec3 _8280 = _8219 + (_6670 * _8278);
                                            vec3 _8514 = vec3(_8280.xzy);
                                            do
                                            {
                                                vec3 _8520 = abs(_8514);
                                                float _8521 = _8520.x;
                                                float _8522 = _8520.y;
                                                float _8525 = max(_8521, max(_8522, _8520.z));
                                                vec3 _8527 = _8514 / vec3(_8525);
                                                vec3 _8542 = (((min(floor(((_8527 * 0.5) + vec3(0.5)) * _8355), vec3(_8355 - 1.0)) + vec3(0.5)) / vec3(_8355)) * 2.0) - vec3(1.0);
                                                if (_8521 >= _8525)
                                                {
                                                    _8516 = vec3(_8527.x, _8542.yz);
                                                    break;
                                                }
                                                if (_8522 >= _8525)
                                                {
                                                    _8516 = vec3(_8542.x, _8527.y, _8542.z);
                                                    break;
                                                }
                                                _8516 = vec3(_8542.xy, _8527.z);
                                                break;
                                            } while(false);
                                            float _8508 = length(_8280) - textureLod(tex10, _8516, 0.0).w;
                                            if (_8508 >= 0.0)
                                            {
                                                _8211 = _8278;
                                                _8212 = _8508;
                                            }
                                            else
                                            {
                                                _8210 = _8278;
                                            }
                                            _8213++;
                                            continue;
                                        }
                                        vec3 _8294 = _8219 + (_6670 * _8211);
                                        if (_8212 <= ((0.5 + ((length(_8294) * 12.0) / _8355)) + (_8211 - _8210)))
                                        {
                                            vec3 _8309 = _8219 + (_6670 * _8210);
                                            float _8571 = length(_8309) - textureLod(tex10, vec3(_8309.xzy), 0.0).w;
                                            float _8586 = length(_8294) - textureLod(tex10, vec3(_8294.xzy), 0.0).w;
                                            if (_8586 > _8571)
                                            {
                                                _8214 = max(_8210 + ((_8211 - _8210) * clamp((-_8571) / (_8586 - _8571), -1.0, 2.0)), 0.5 * _8211);
                                            }
                                            else
                                            {
                                                _8214 = _8211;
                                            }
                                            _8030 = _8219 + (_6670 * _8214);
                                            _8204 = true;
                                            _8205 = true;
                                            _8238_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _8206 = _8250;
                                    _8207 = _8444;
                                    break;
                                } while(false);
                                if (_8238_ladder_break)
                                {
                                    break;
                                }
                                _8208++;
                                continue;
                            }
                            if (_8204)
                            {
                                break;
                            }
                            _8204 = true;
                            _8205 = false;
                            break;
                        } while(false);
                        if (_8205)
                        {
                            vec3 _8060 = normalize(_8030);
                            _20229 = _8060;
                            _20216 = _8060;
                            _20217 = _20230;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _20230 = true;
                            vec3 _8594;
                            do
                            {
                                vec3 _8598 = _6927 - SceneWater_1.gWaterFarProbe.xyz;
                                float _8599 = dot(_8598, _6670);
                                float _8602 = dot(_8598, _8598) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_8602 >= 0.0)
                                {
                                    _8594 = _6670;
                                    break;
                                }
                                _8594 = normalize(_8598 + (_6670 * ((-_8599) + sqrt(max((_8599 * _8599) - _8602, 0.0)))));
                                break;
                            } while(false);
                            _20229 = _8594;
                        }
                        _20216 = _20229;
                        _20217 = _20230;
                        break;
                    } while(false);
                    vec3 _8622 = vec3(_20216.xzy);
                    float _8637 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _8639;
                    do
                    {
                        if (_20217)
                        {
                            _8639 = textureLod(tex14, _8622, _8637);
                            break;
                        }
                        _8639 = textureLod(tex10, _8622, _8637);
                        break;
                    } while(false);
                    vec3 _6671;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _8659 = vec2(max(_7235, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _20189 = _6670;
                        vec3 _20190 = _6703;
                        vec2 _20193 = _8659 * _8659;
                        vec3 _8666 = _6703 - (_6670 * dot(_6703, _6670));
                        float _8667 = length(_8666);
                        vec3 _8654;
                        if (_8667 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_6670.z) < 0.89999997615814208984375)
                            {
                                _8654 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _8654 = vec3(1.0, 0.0, 0.0);
                            }
                            _8654 = normalize(cross(cross(_6670, _8654), _6670));
                        }
                        else
                        {
                            _8654 = _8666 / vec3(_8667);
                        }
                        vec3 _8688 = cross(_6670, _8654);
                        int _6672 = 0;
                        _6671 = _8639.xyz;
                        vec3 _8698;
                        bool _8699;
                        vec3 _8700;
                        for (;;)
                        {
                            if (!(_6672 < 32))
                            {
                                break;
                            }
                            if (_6672 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _8705 = SceneWater_1.gWaterLights.data[_6672].xyz - _6927;
                                float _8706 = length(_8705);
                                if (_8706 < 0.00999999977648258209228515625)
                                {
                                    _8698 = vec3(0.0);
                                    break;
                                }
                                vec3 _8711 = _8705 / vec3(_8706);
                                float _8713 = dot(_8711, _20189);
                                float _8717 = clamp(dot(_8711, _20190) * 20.0, 0.0, 1.0);
                                if (_8713 < 0.001000000047497451305389404296875)
                                {
                                    _8699 = true;
                                }
                                else
                                {
                                    _8699 = _8717 <= 0.0;
                                }
                                if (_8699)
                                {
                                    _8698 = vec3(0.0);
                                    break;
                                }
                                float _8729 = atan(SceneWater_1.gWaterLights.data[_6672].w / max(_8706, 5.0));
                                float _8730 = _8729 * _8729;
                                vec2 _8733 = _20193 + vec2(_8730);
                                vec2 _8740 = vec2(dot(_8711, _8688), dot(_8711, _8654)) / vec2(_8713);
                                float _8741 = _8740.x;
                                float _8743 = _8733.x;
                                float _8746 = _8740.y;
                                float _8748 = _8733.y;
                                float _8750 = (1.0 + ((_8741 * _8741) / _8743)) + ((_8746 * _8746) / _8748);
                                vec3 _8761 = SceneWater_1.gWaterLightColors.data[_6672].xyz * ((_8730 * _8717) / (((((sqrt(_8743 * _8748) * _8750) * _8750) * _8713) * _8713) * _8713));
                                if (max(_8761.x, max(_8761.y, _8761.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _8698 = vec3(0.0);
                                    break;
                                }
                                vec3 _8770 = SceneWater_1.gWaterLights.data[_6672].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _8771 = length(_8770);
                                if (_8771 > 0.00999999977648258209228515625)
                                {
                                    _8700 = _8761 * clamp(((textureLod(tex10, vec3((_8770 / vec3(_8771)).xzy), 0.0).w - _8771) / max(SceneWater_1.gWaterLightColors.data[_6672].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _8700 = _8761;
                                }
                                _8698 = _8700;
                                break;
                            } while(false);
                            _6672++;
                            _6671 += _8698;
                            continue;
                        }
                    }
                    else
                    {
                        _6671 = _8639.xyz;
                    }
                    vec4 _8818;
                    do
                    {
                        if (_20253 <= 0.0)
                        {
                            _8818 = vec4(0.0);
                            break;
                        }
                        float _8835 = ((_7235 * SceneWater_1.gWaterSsr.fade.y) * _20252) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20251, 0.0500000007450580596923828125)));
                        vec3 _8819;
                        if (false)
                        {
                            float _8851 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _8860 = clamp(log2(max(max(_8835, _8835 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _8820 = 0;
                            _8819 = vec3(0.0);
                            vec3 _9117;
                            float _9272;
                            float _9289;
                            float _9306;
                            for (;;)
                            {
                                if (!(_8820 < 4))
                                {
                                    break;
                                }
                                vec2 _8881 = vec2(_20250.x, clamp(_20250.y + ((((float(_8820) + _7342) * 0.5) - 1.0) * _8835), SceneWater_1.gWaterSsr.viewport.y, _8851));
                                _9116 = false;
                                do
                                {
                                    float _9130 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20251, 0.0500000007450580596923828125)));
                                    vec2 _9133 = _8881 / SceneWater_1.gWaterSsr.target.xy;
                                    int _9118 = 0;
                                    float _9119 = _8860;
                                    float _9120 = 1.0;
                                    vec3 _9121 = vec3(0.0);
                                    vec2 _9135 = _8881 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_9118 < 8))
                                        {
                                            break;
                                        }
                                        if (_9119 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _9149 = _9119;
                                        vec4 _9150 = textureLod(tex11, _9133, _9149);
                                        float _9277 = (0.25 + (0.0500000007450580596923828125 * _20251)) + (exp2(_9149) * _9130);
                                        float _9279 = abs(_9150.w - _20251);
                                        if (_9279 < (2.0 * _9277))
                                        {
                                            _9272 = clamp(2.0 - (_9279 / _9277), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _9272 = 0.0;
                                        }
                                        float _9157 = _9120;
                                        float _9158 = _9272 * _9157;
                                        vec3 _9162 = _9121 + (_9150.xyz * _9158);
                                        float _9164 = _9157 - _9158;
                                        if (_9164 <= 0.001000000047497451305389404296875)
                                        {
                                            _9116 = true;
                                            _9117 = _9162;
                                            break;
                                        }
                                        _9118++;
                                        _9119 -= 1.0;
                                        _9120 = _9164;
                                        _9121 = _9162;
                                        continue;
                                    }
                                    if (_9116)
                                    {
                                        break;
                                    }
                                    vec4 _9179 = textureLod(tex11, _9133, 0.0);
                                    vec4 _9122 = _9179;
                                    float _9294 = (0.25 + (0.0500000007450580596923828125 * _20251)) + _9130;
                                    float _9296 = abs(_9179.w - _20251);
                                    if (_9296 < (2.0 * _9294))
                                    {
                                        _9289 = clamp(2.0 - (_9296 / _9294), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _9289 = 0.0;
                                    }
                                    if (_9289 < 1.0)
                                    {
                                        vec2 _9185 = floor(_9135);
                                        vec2 _9186 = _9135 - _9185;
                                        int _9123 = 0;
                                        vec3 _9125 = vec3(0.0);
                                        float _9124 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_9123 < 4))
                                            {
                                                break;
                                            }
                                            int _9195 = _9123;
                                            vec2 _9201 = vec2(float(_9195 & 1), float(_9195 >> 1));
                                            vec2 _9204 = (_9185 + _9201) + vec2(0.5);
                                            vec4 _9212 = texelFetch(tex11, ivec2(int(_9204.x), int(_9204.y)), 0);
                                            vec2 _9216 = mix(vec2(1.0) - _9186, _9186, _9201);
                                            float _9311 = (0.25 + (0.0500000007450580596923828125 * _20251)) + _9130;
                                            float _9313 = abs(_9212.w - _20251);
                                            if (_9313 < (2.0 * _9311))
                                            {
                                                _9306 = clamp(2.0 - (_9313 / _9311), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _9306 = 0.0;
                                            }
                                            float _9222 = (_9216.x * _9216.y) * _9306;
                                            _9123++;
                                            _9125 += (_9212.xyz * _9222);
                                            _9124 += _9222;
                                            continue;
                                        }
                                        if (_9124 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _9242 = _9122;
                                            vec3 _9245 = mix(_9125 / vec3(_9124), _9242.xyz, vec3(_9289));
                                            vec4 _20597 = _9242;
                                            _20597.x = _9245.x;
                                            _20597.y = _9245.y;
                                            _20597.z = _9245.z;
                                            _9122 = _20597;
                                        }
                                    }
                                    _9116 = true;
                                    _9117 = _9121 + (_9122.xyz * _9120);
                                    break;
                                } while(false);
                                _8820++;
                                _8819 += _9117;
                                continue;
                            }
                            _8819 *= vec3(0.25);
                        }
                        else
                        {
                            _8909 = false;
                            vec3 _8910;
                            do
                            {
                                float _8923 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_20251, 0.0500000007450580596923828125)));
                                vec2 _8926 = _20250 / SceneWater_1.gWaterSsr.target.xy;
                                int _8911 = 0;
                                float _8912 = clamp(log2(max(_8835, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _8913 = 1.0;
                                vec3 _8914 = vec3(0.0);
                                vec2 _8928 = _20250 - vec2(0.5);
                                float _9065;
                                for (;;)
                                {
                                    if (!(_8911 < 8))
                                    {
                                        break;
                                    }
                                    if (_8912 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _8942 = _8912;
                                    vec4 _8943 = textureLod(tex11, _8926, _8942);
                                    float _9070 = (0.25 + (0.0500000007450580596923828125 * _20251)) + (exp2(_8942) * _8923);
                                    float _9072 = abs(_8943.w - _20251);
                                    if (_9072 < (2.0 * _9070))
                                    {
                                        _9065 = clamp(2.0 - (_9072 / _9070), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _9065 = 0.0;
                                    }
                                    float _8950 = _8913;
                                    float _8951 = _9065 * _8950;
                                    vec3 _8955 = _8914 + (_8943.xyz * _8951);
                                    float _8957 = _8950 - _8951;
                                    if (_8957 <= 0.001000000047497451305389404296875)
                                    {
                                        _8909 = true;
                                        _8910 = _8955;
                                        break;
                                    }
                                    _8911++;
                                    _8912 -= 1.0;
                                    _8913 = _8957;
                                    _8914 = _8955;
                                    continue;
                                }
                                if (_8909)
                                {
                                    break;
                                }
                                vec4 _8972 = textureLod(tex11, _8926, 0.0);
                                vec4 _8915 = _8972;
                                float _9087 = (0.25 + (0.0500000007450580596923828125 * _20251)) + _8923;
                                float _9089 = abs(_8972.w - _20251);
                                float _9082;
                                if (_9089 < (2.0 * _9087))
                                {
                                    _9082 = clamp(2.0 - (_9089 / _9087), 0.0, 1.0);
                                }
                                else
                                {
                                    _9082 = 0.0;
                                }
                                if (_9082 < 1.0)
                                {
                                    vec2 _8978 = floor(_8928);
                                    vec2 _8979 = _8928 - _8978;
                                    int _8916 = 0;
                                    vec3 _8918 = vec3(0.0);
                                    float _8917 = 0.0;
                                    float _9099;
                                    for (;;)
                                    {
                                        if (!(_8916 < 4))
                                        {
                                            break;
                                        }
                                        int _8988 = _8916;
                                        vec2 _8994 = vec2(float(_8988 & 1), float(_8988 >> 1));
                                        vec2 _8997 = (_8978 + _8994) + vec2(0.5);
                                        vec4 _9005 = texelFetch(tex11, ivec2(int(_8997.x), int(_8997.y)), 0);
                                        vec2 _9009 = mix(vec2(1.0) - _8979, _8979, _8994);
                                        float _9104 = (0.25 + (0.0500000007450580596923828125 * _20251)) + _8923;
                                        float _9106 = abs(_9005.w - _20251);
                                        if (_9106 < (2.0 * _9104))
                                        {
                                            _9099 = clamp(2.0 - (_9106 / _9104), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _9099 = 0.0;
                                        }
                                        float _9015 = (_9009.x * _9009.y) * _9099;
                                        _8916++;
                                        _8918 += (_9005.xyz * _9015);
                                        _8917 += _9015;
                                        continue;
                                    }
                                    if (_8917 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _9035 = _8915;
                                        vec3 _9038 = mix(_8918 / vec3(_8917), _9035.xyz, vec3(_9082));
                                        vec4 _20591 = _9035;
                                        _20591.x = _9038.x;
                                        _20591.y = _9038.y;
                                        _20591.z = _9038.z;
                                        _8915 = _20591;
                                    }
                                }
                                _8909 = true;
                                _8910 = _8914 + (_8915.xyz * _8913);
                                break;
                            } while(false);
                            _8819 = _8910;
                        }
                        _8818 = vec4(_8819, _20253);
                        break;
                    } while(false);
                    vec3 _9342;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _9342 = _8818.xyz * _8818.w;
                            break;
                        }
                        _9342 = mix(_6671, _8818.xyz, vec3(_8818.w));
                        break;
                    } while(false);
                    float _6834 = 1.0 - clamp(dot(_6724, _6695), 0.0, 1.0);
                    float _6835 = _6834 * _6834;
                    float _6673;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _6673 = 1.0;
                    }
                    else
                    {
                        _6673 = _5573.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _6835) * _6835) * _6834), SceneWater_1.gWaterParams.y);
                    }
                    _5576 = max(_9342 - vec3(1.0), vec3(0.0)) * _6673;
                    vec3 _9398 = clamp(_9342, vec3(0.0), vec3(1.0));
                    vec3 _9366 = _9398 * 12.9200000762939453125;
                    vec3 _9370 = (pow(_9398, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _9360;
                    if (_9398.x <= 0.003130800090730190277099609375)
                    {
                        _9360 = _9366.x;
                    }
                    else
                    {
                        _9360 = _9370.x;
                    }
                    float _9361;
                    if (_9398.y <= 0.003130800090730190277099609375)
                    {
                        _9361 = _9366.y;
                    }
                    else
                    {
                        _9361 = _9370.y;
                    }
                    float _9362;
                    if (_9398.z <= 0.003130800090730190277099609375)
                    {
                        _9362 = _9366.z;
                    }
                    else
                    {
                        _9362 = _9370.z;
                    }
                    _5573 = vec4(vec3(_9360, _9361, _9362), _6673);
                }
            }
        }
        if (STAGES > 2)
        {
            if (S2_TEX != 0)
            {
                if (_6450 == 2)
                {
                    vec3 _9399;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _9399 = vNormal.xyz;
                    }
                    else
                    {
                        _9399 = _5589;
                    }
                    if (dot(_9399, vView.xyz) > 0.0)
                    {
                        _9399 = -_9399;
                    }
                    vec3 _9603 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9639 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9643 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9647 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9648 = cross(_9643, _9647);
                    vec3 _9657 = vec3(dot(_9603, _9648), dot(_9603, cross(_9647, _9639)), dot(_9603, cross(_9639, _9643))) / vec3(dot(_9639, _9648));
                    vec3 _9424 = -vView.xyz;
                    vec3 _9748 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9752 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9756 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9757 = cross(_9752, _9756);
                    vec3 _9426 = normalize(vec3(dot(_9424, _9757), dot(_9424, cross(_9756, _9748)), dot(_9424, cross(_9748, _9752))) / vec3(dot(_9748, _9757)));
                    vec3 _9857 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9861 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9865 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _9866 = cross(_9861, _9865);
                    vec3 _9429 = normalize(vec3(dot(_9399, _9866), dot(_9399, cross(_9865, _9857)), dot(_9399, cross(_9857, _9861))) / vec3(dot(_9857, _9866)));
                    vec3 _9434 = normalize(vec3(_9429.xy * 0.00999999977648258209228515625, _9429.z));
                    vec3 _9400;
                    if (abs(_9434.z) < 0.89999997615814208984375)
                    {
                        _9400 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _9400 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _9443 = normalize(cross(_9400, _9434));
                    vec2 _9447 = _6436 * SceneWater_1.gWaterParams.x;
                    vec3 _9455 = normalize((_9434 + (_9443 * _9447.x)) + (cross(_9434, _9443) * _9447.y));
                    vec3 _9457 = reflect(-_9426, _9455);
                    float _9458 = dot(_9457, _9434);
                    vec3 _9401;
                    if (_9458 < 0.0)
                    {
                        _9401 = normalize(_9457 - (_9434 * (2.0 * _9458)));
                    }
                    else
                    {
                        _9401 = _9457;
                    }
                    float _9965 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _9986 = vec4(_9657, 1.0);
                    vec3 _9994 = vec3(dot(_9986, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_9986, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_9986, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _10033 = _9994 + (vec3(dot(_9434, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_9434, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_9434, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_9994.z))));
                    vec3 _9482 = normalize(vec3(dot(_9401, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_9401, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_9401, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _10071 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _19992;
                    float _19993;
                    float _19994;
                    float _19995;
                    float _19996;
                    do
                    {
                        vec2 _20028 = vec2(0.0);
                        float _20029 = 0.0;
                        float _20030 = 0.0;
                        float _20031 = 0.0;
                        float _20032 = 0.0;
                        bool _10093;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _10093 = true;
                        }
                        else
                        {
                            _10093 = _9965 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_10093)
                        {
                            _10093 = true;
                        }
                        else
                        {
                            _10093 = _10033.z <= 0.0500000007450580596923828125;
                        }
                        if (_10093)
                        {
                            _19992 = _20028;
                            _19993 = _20029;
                            _19994 = _20030;
                            _19995 = _20031;
                            _19996 = _20032;
                            break;
                        }
                        float _10148 = _9482.z;
                        float _10094;
                        if (_10148 < 0.0)
                        {
                            _10094 = min(SceneWater_1.gWaterSsr.params.z, (_10033.z - 0.0500000007450580596923828125) / (-_10148));
                        }
                        else
                        {
                            _10094 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_10094 <= 0.0)
                        {
                            _19992 = _20028;
                            _19993 = _20029;
                            _19994 = _20030;
                            _19995 = _20031;
                            _19996 = _20032;
                            break;
                        }
                        vec3 _10165 = _10033 + (_9482 * _10094);
                        float _10454 = _10033.z;
                        vec3 _10475 = vec3((((vec2(((_10033.x * SceneWater_1.gWaterSsr.projection.x) / _10454) + SceneWater_1.gWaterSsr.projection.z, -(((_10033.y * SceneWater_1.gWaterSsr.projection.y) / _10454) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _10454);
                        float _10482 = _10165.z;
                        vec3 _10503 = vec3((((vec2(((_10165.x * SceneWater_1.gWaterSsr.projection.x) / _10482) + SceneWater_1.gWaterSsr.projection.z, -(((_10165.y * SceneWater_1.gWaterSsr.projection.y) / _10482) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _10482);
                        vec2 _10175 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _10177 = _10475.xy;
                        vec2 _10178 = _10503.xy - _10177;
                        float _10179 = length(_10178);
                        float _10507 = _10178.x;
                        float _10504;
                        if (_10507 > 0.0)
                        {
                            _10504 = min(1.0, (_10175.x - _10475.x) / _10507);
                        }
                        else
                        {
                            if (_10507 < 0.0)
                            {
                                _10504 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _10475.x) / _10507);
                            }
                            else
                            {
                                _10504 = 1.0;
                            }
                        }
                        float _10526 = _10178.y;
                        if (_10526 > 0.0)
                        {
                            _10504 = min(_10504, (_10175.y - _10475.y) / _10526);
                        }
                        else
                        {
                            if (_10526 < 0.0)
                            {
                                _10504 = min(_10504, (SceneWater_1.gWaterSsr.viewport.y - _10475.y) / _10526);
                            }
                        }
                        float _10547 = max(_10504, 0.0);
                        if ((_10179 * _10547) < 1.5)
                        {
                            _19992 = _20028;
                            _19993 = _20029;
                            _19994 = _20030;
                            _19995 = _20031;
                            _19996 = _20032;
                            break;
                        }
                        int _10188 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _10097 = -1.0;
                        _10093 = true;
                        bool _10095 = false;
                        float _10098 = _10033.z;
                        float _10099 = 0.0;
                        bool _10096 = true;
                        float _10100 = 0.0;
                        int _10101 = 0;
                        int _10102 = 0;
                        float _10190 = _10475.z;
                        float _10195 = float(_10188);
                        float _10199 = _10503.z - _10190;
                        float _10103;
                        float _10104;
                        bool _10105;
                        bool _10106;
                        bool _10107;
                        bool _10108;
                        bool _10109;
                        bool _10110;
                        bool _10111;
                        bool _10115;
                        float _10116;
                        float _10117;
                        for (;;)
                        {
                            if (!(_10101 < 128))
                            {
                                _10103 = -1.0;
                                break;
                            }
                            if (_10102 >= _10188)
                            {
                                _10103 = -1.0;
                                break;
                            }
                            float _10218 = (((float(_10102) + 1.0) - _10071) / _10195) * _10547;
                            float _10220 = 1.0 / mix(_10190, _10503.z, _10218);
                            float _10223 = (_10097 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_10093)
                            {
                                _10105 = !_10095;
                            }
                            else
                            {
                                _10105 = false;
                            }
                            if (_10105)
                            {
                                _10106 = _10097 > 0.0;
                            }
                            else
                            {
                                _10106 = false;
                            }
                            if (_10106)
                            {
                                _10107 = _10098 < _10223;
                            }
                            else
                            {
                                _10107 = false;
                            }
                            if (_10107)
                            {
                                _10108 = _10223 < _10220;
                            }
                            else
                            {
                                _10108 = false;
                            }
                            if (_10108)
                            {
                                float _10253 = ((1.0 / _10223) - _10190) / _10199;
                                if (_10253 > _10099)
                                {
                                    _10109 = _10253 < _10218;
                                }
                                else
                                {
                                    _10109 = false;
                                }
                                if (_10109)
                                {
                                    _10103 = _10253;
                                    _10104 = _10223;
                                }
                                else
                                {
                                    _10103 = _10218;
                                    _10104 = _10220;
                                }
                            }
                            else
                            {
                                _10109 = _10108;
                                _10103 = _10218;
                                _10104 = _10220;
                            }
                            if (!_10109)
                            {
                                _10102++;
                            }
                            if ((_10103 * _10179) >= 1.5)
                            {
                                float _10275 = _10103;
                                vec2 _10277 = mix(_10177, _10503.xy, vec2(_10275));
                                vec4 _10557 = texelFetch(tex11, ivec2(int(_10277.x), int(_10277.y)), 0);
                                float _10559 = _10557.w;
                                float _10280 = _10104 - _10559;
                                if (_10280 > 0.0)
                                {
                                    _10110 = _10093;
                                }
                                else
                                {
                                    _10110 = false;
                                }
                                if (_10110)
                                {
                                    _10111 = _10280 < (SceneWater_1.gWaterSsr.params.y + abs(_10104 - _10098));
                                }
                                else
                                {
                                    _10111 = false;
                                }
                                if (_10111)
                                {
                                    float _10112 = _10099;
                                    float _10113 = _10103;
                                    int _10114 = 0;
                                    for (;;)
                                    {
                                        if (!(_10114 < 5))
                                        {
                                            break;
                                        }
                                        float _10311 = (_10112 + _10113) * 0.5;
                                        vec2 _10315 = mix(_10177, _10503.xy, vec2(_10311));
                                        if ((1.0 / mix(_10190, _10503.z, _10311)) > texelFetch(tex11, ivec2(int(_10315.x), int(_10315.y)), 0).w)
                                        {
                                            _10116 = _10112;
                                            _10117 = _10311;
                                        }
                                        else
                                        {
                                            _10116 = _10311;
                                            _10117 = _10113;
                                        }
                                        _10112 = _10116;
                                        _10113 = _10117;
                                        _10114++;
                                        continue;
                                    }
                                    float _10333 = 1.0 / mix(_10190, _10503.z, _10112);
                                    float _10336 = 1.0 / mix(_10190, _10503.z, _10113);
                                    vec2 _10341 = mix(_10177, _10503.xy, vec2(_10113));
                                    if ((_10336 - texelFetch(tex11, ivec2(int(_10341.x), int(_10341.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_10336 - _10333)))
                                    {
                                        vec2 _10587 = mix(_10177, _10503.xy, vec2(_10112)) - vec2(0.5);
                                        vec2 _10588 = floor(_10587);
                                        vec2 _10589 = _10587 - _10588;
                                        vec2 _10591 = _10588 + vec2(0.5);
                                        vec2 _10593 = _10588 + vec2(1.5, 0.5);
                                        float _10595 = _10589.x;
                                        vec2 _10597 = _10588 + vec2(0.5, 1.5);
                                        vec2 _10599 = _10588 + vec2(1.5);
                                        float _10351 = _10333 - mix(mix(texelFetch(tex11, ivec2(int(_10591.x), int(_10591.y)), 0).w, texelFetch(tex11, ivec2(int(_10593.x), int(_10593.y)), 0).w, _10595), mix(texelFetch(tex11, ivec2(int(_10597.x), int(_10597.y)), 0).w, texelFetch(tex11, ivec2(int(_10599.x), int(_10599.y)), 0).w, _10595), _10589.y);
                                        vec2 _10655 = mix(_10177, _10503.xy, vec2(_10113)) - vec2(0.5);
                                        vec2 _10656 = floor(_10655);
                                        vec2 _10657 = _10655 - _10656;
                                        vec2 _10659 = _10656 + vec2(0.5);
                                        vec2 _10661 = _10656 + vec2(1.5, 0.5);
                                        float _10663 = _10657.x;
                                        vec2 _10665 = _10656 + vec2(0.5, 1.5);
                                        vec2 _10667 = _10656 + vec2(1.5);
                                        float _10356 = _10336 - mix(mix(texelFetch(tex11, ivec2(int(_10659.x), int(_10659.y)), 0).w, texelFetch(tex11, ivec2(int(_10661.x), int(_10661.y)), 0).w, _10663), mix(texelFetch(tex11, ivec2(int(_10665.x), int(_10665.y)), 0).w, texelFetch(tex11, ivec2(int(_10667.x), int(_10667.y)), 0).w, _10663), _10657.y);
                                        if (_10356 > _10351)
                                        {
                                            _10097 = max(_10112 + ((_10113 - _10112) * clamp((-_10351) / (_10356 - _10351), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _10097 = _10113;
                                        }
                                        _10103 = _10097;
                                        break;
                                    }
                                }
                                bool _10376 = _10280 <= 0.0;
                                if (_10096)
                                {
                                    _10115 = _10376;
                                }
                                else
                                {
                                    _10115 = false;
                                }
                                _10096 = _10115;
                                _10097 = _10559;
                                _10093 = _10376;
                            }
                            if (_10096)
                            {
                                _10100 = _10103;
                            }
                            _10095 = _10109;
                            _10098 = _10104;
                            _10099 = _10103;
                            _10101++;
                            continue;
                        }
                        if (_10103 < 0.0)
                        {
                            float _10726 = _10033.z;
                            float _10727 = _10165.z - _10726;
                            float _10720;
                            if (abs(_10727) > 9.9999997473787516355514526367188e-05)
                            {
                                _10720 = clamp(((1.0 / mix(_10190, _10503.z, _10100)) - _10726) / _10727, 0.0, 1.0);
                            }
                            else
                            {
                                _10720 = _10100;
                            }
                            float _10737 = _10720 * _10094;
                            _20032 = _10737;
                            _19992 = _20028;
                            _19993 = _20029;
                            _19994 = _20030;
                            _19995 = _20031;
                            _19996 = _10737;
                            break;
                        }
                        vec2 _20057 = mix(_10177, _10503.xy, vec2(_10103));
                        float _20058 = 1.0 / mix(_10190, _10503.z, _10103);
                        float _10744 = _10033.z;
                        float _10745 = _10165.z - _10744;
                        float _10738;
                        if (abs(_10745) > 9.9999997473787516355514526367188e-05)
                        {
                            _10738 = clamp(((1.0 / mix(_10190, _10503.z, _10103)) - _10744) / _10745, 0.0, 1.0);
                        }
                        else
                        {
                            _10738 = _10103;
                        }
                        float _10755 = _10738 * _10094;
                        float _20059 = _10755;
                        float _20061 = _10755;
                        vec2 _10422 = min(_20057 - SceneWater_1.gWaterSsr.viewport.xy, _10175 - _20057) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _10104 = clamp(min(_10422.x, _10422.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _10104 = 1.0;
                        }
                        _19992 = _20057;
                        _19993 = _20058;
                        _19994 = _20059;
                        _19995 = ((_10104 * clamp((_10148 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_20059 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _9965));
                        _19996 = _20061;
                        break;
                    } while(false);
                    vec3 _19958;
                    bool _19959;
                    do
                    {
                        vec3 _19971 = _9401;
                        bool _19972 = false;
                        if (_19994 > 0.0)
                        {
                            vec3 _10769 = (_9657 + (_9401 * _19994)) - SceneWater_1.gWaterProbe.xyz;
                            float _10770 = length(_10769);
                            if (_10770 > 0.5)
                            {
                                vec3 _10774 = _10769 / vec3(_10770);
                                _19971 = _10774;
                                _19958 = _10774;
                                _19959 = _19972;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _10802;
                            do
                            {
                                vec3 _10803 = _9657;
                                int _10812 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_10812 == 1)
                                {
                                    vec3 _10822 = _10803;
                                    vec2 _10828 = abs(_10822.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _10833 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_10828.x, _10828.y));
                                    if (_10833 <= 0.0)
                                    {
                                        _10802 = _9401;
                                        break;
                                    }
                                    vec3 _10838 = _10803;
                                    _10838.z = clamp(_10838.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _10803 = _10838;
                                    float _10804;
                                    if (abs(_9401.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10804 = _9401.x;
                                    }
                                    else
                                    {
                                        _10804 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10805;
                                    if (abs(_9401.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10805 = _9401.y;
                                    }
                                    else
                                    {
                                        _10805 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10806;
                                    if (abs(_9401.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _10806 = _9401.z;
                                    }
                                    else
                                    {
                                        _10806 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _10863 = _10804;
                                    vec3 _10866 = vec3(_10863, _10805, _10806);
                                    vec3 _10873 = max((SceneWater_1.gWaterBoxMax.xyz - _10803) / _10866, (SceneWater_1.gWaterBoxMin.xyz - _10803) / _10866);
                                    float _10878 = min(_10873.x, min(_10873.y, _10873.z));
                                    if (_10878 <= 0.0)
                                    {
                                        _10802 = _9401;
                                        break;
                                    }
                                    vec3 _10886 = normalize((_10803 + (_9401 * _10878)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_9401.z > 0.0)
                                    {
                                        _10804 = _10833 * clamp((_10886.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _10804 = _10833;
                                    }
                                    _10802 = normalize(mix(_9401, _10886, vec3(_10804)));
                                    break;
                                }
                                if (_10812 == 2)
                                {
                                    vec3 _10910;
                                    do
                                    {
                                        vec3 _10914 = _10803 - SceneWater_1.gWaterProbe.xyz;
                                        float _10915 = dot(_10914, _9401);
                                        float _10918 = dot(_10914, _10914) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_10918 >= 0.0)
                                        {
                                            _10910 = _9401;
                                            break;
                                        }
                                        _10910 = normalize(_10914 + (_9401 * ((-_10915) + sqrt(max((_10915 * _10915) - _10918, 0.0)))));
                                        break;
                                    } while(false);
                                    _10802 = _10910;
                                    break;
                                }
                                _10802 = _9401;
                                break;
                            } while(false);
                            _19971 = _10802;
                            _19958 = _10802;
                            _19959 = _19972;
                            break;
                        }
                        _10933 = false;
                        vec3 _10759;
                        bool _10934;
                        do
                        {
                            _10759 = _9401;
                            float _11084 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _10948 = _9657 - SceneWater_1.gWaterProbe.xyz;
                            float _10950 = max(length(_10948), 0.5);
                            float _10935;
                            if (length(_10948) > 0.5)
                            {
                                _10935 = length(_10948) - textureLod(tex10, vec3(_10948.xzy), 0.0).w;
                            }
                            else
                            {
                                _10935 = -1.0;
                            }
                            float _10936;
                            if (_19996 > 0.0)
                            {
                                vec3 _10962 = _10948 + (_9401 * _19996);
                                vec3 _11115 = vec3(_10962.xzy);
                                vec3 _11117;
                                do
                                {
                                    vec3 _11121 = abs(_11115);
                                    float _11122 = _11121.x;
                                    float _11123 = _11121.y;
                                    float _11126 = max(_11122, max(_11123, _11121.z));
                                    vec3 _11128 = _11115 / vec3(_11126);
                                    vec3 _11143 = (((min(floor(((_11128 * 0.5) + vec3(0.5)) * _11084), vec3(_11084 - 1.0)) + vec3(0.5)) / vec3(_11084)) * 2.0) - vec3(1.0);
                                    if (_11122 >= _11126)
                                    {
                                        _11117 = vec3(_11128.x, _11143.yz);
                                        break;
                                    }
                                    if (_11123 >= _11126)
                                    {
                                        _11117 = vec3(_11143.x, _11128.y, _11143.z);
                                        break;
                                    }
                                    _11117 = vec3(_11143.xy, _11128.z);
                                    break;
                                } while(false);
                                _10935 = _19996;
                                _10936 = length(_10962) - textureLod(tex10, _11117, 0.0).w;
                            }
                            else
                            {
                                float _10959 = _10935;
                                _10935 = 0.0;
                                _10936 = _10959;
                            }
                            int _10937 = 1;
                            bool _10938;
                            float _10943;
                            vec3 _11181;
                            vec3 _11245;
                            for (;;)
                            {
                                bool _10967_ladder_break = false;
                                do
                                {
                                    if (!(_10937 <= 12))
                                    {
                                        _10967_ladder_break = true;
                                        break;
                                    }
                                    float _10976 = float(_10937) * 0.07916666567325592041015625;
                                    float _10979 = (_10950 * _10976) / (1.0 - _10976);
                                    if (_10979 <= _10935)
                                    {
                                        break;
                                    }
                                    vec3 _10985 = _10948 + (_9401 * _10979);
                                    vec3 _11179 = vec3(_10985.xzy);
                                    do
                                    {
                                        vec3 _11185 = abs(_11179);
                                        float _11186 = _11185.x;
                                        float _11187 = _11185.y;
                                        float _11190 = max(_11186, max(_11187, _11185.z));
                                        vec3 _11192 = _11179 / vec3(_11190);
                                        vec3 _11207 = (((min(floor(((_11192 * 0.5) + vec3(0.5)) * _11084), vec3(_11084 - 1.0)) + vec3(0.5)) / vec3(_11084)) * 2.0) - vec3(1.0);
                                        if (_11186 >= _11190)
                                        {
                                            _11181 = vec3(_11192.x, _11207.yz);
                                            break;
                                        }
                                        if (_11187 >= _11190)
                                        {
                                            _11181 = vec3(_11207.x, _11192.y, _11207.z);
                                            break;
                                        }
                                        _11181 = vec3(_11207.xy, _11192.z);
                                        break;
                                    } while(false);
                                    float _11173 = length(_10985) - textureLod(tex10, _11181, 0.0).w;
                                    if (_11173 >= 0.0)
                                    {
                                        _10938 = _10936 < 0.0;
                                    }
                                    else
                                    {
                                        _10938 = false;
                                    }
                                    if (_10938)
                                    {
                                        float _10939 = _10935;
                                        float _10940 = _10979;
                                        float _10941 = _11173;
                                        int _10942 = 0;
                                        for (;;)
                                        {
                                            if (!(_10942 < 5))
                                            {
                                                break;
                                            }
                                            float _11005 = _10940;
                                            float _11007 = (_10939 + _11005) * 0.5;
                                            vec3 _11009 = _10948 + (_9401 * _11007);
                                            vec3 _11243 = vec3(_11009.xzy);
                                            do
                                            {
                                                vec3 _11249 = abs(_11243);
                                                float _11250 = _11249.x;
                                                float _11251 = _11249.y;
                                                float _11254 = max(_11250, max(_11251, _11249.z));
                                                vec3 _11256 = _11243 / vec3(_11254);
                                                vec3 _11271 = (((min(floor(((_11256 * 0.5) + vec3(0.5)) * _11084), vec3(_11084 - 1.0)) + vec3(0.5)) / vec3(_11084)) * 2.0) - vec3(1.0);
                                                if (_11250 >= _11254)
                                                {
                                                    _11245 = vec3(_11256.x, _11271.yz);
                                                    break;
                                                }
                                                if (_11251 >= _11254)
                                                {
                                                    _11245 = vec3(_11271.x, _11256.y, _11271.z);
                                                    break;
                                                }
                                                _11245 = vec3(_11271.xy, _11256.z);
                                                break;
                                            } while(false);
                                            float _11237 = length(_11009) - textureLod(tex10, _11245, 0.0).w;
                                            if (_11237 >= 0.0)
                                            {
                                                _10940 = _11007;
                                                _10941 = _11237;
                                            }
                                            else
                                            {
                                                _10939 = _11007;
                                            }
                                            _10942++;
                                            continue;
                                        }
                                        vec3 _11023 = _10948 + (_9401 * _10940);
                                        if (_10941 <= ((0.5 + ((length(_11023) * 12.0) / _11084)) + (_10940 - _10939)))
                                        {
                                            vec3 _11038 = _10948 + (_9401 * _10939);
                                            float _11300 = length(_11038) - textureLod(tex10, vec3(_11038.xzy), 0.0).w;
                                            float _11315 = length(_11023) - textureLod(tex10, vec3(_11023.xzy), 0.0).w;
                                            if (_11315 > _11300)
                                            {
                                                _10943 = max(_10939 + ((_10940 - _10939) * clamp((-_11300) / (_11315 - _11300), -1.0, 2.0)), 0.5 * _10940);
                                            }
                                            else
                                            {
                                                _10943 = _10940;
                                            }
                                            _10759 = _10948 + (_9401 * _10943);
                                            _10933 = true;
                                            _10934 = true;
                                            _10967_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _10935 = _10979;
                                    _10936 = _11173;
                                    break;
                                } while(false);
                                if (_10967_ladder_break)
                                {
                                    break;
                                }
                                _10937++;
                                continue;
                            }
                            if (_10933)
                            {
                                break;
                            }
                            _10933 = true;
                            _10934 = false;
                            break;
                        } while(false);
                        if (_10934)
                        {
                            vec3 _10789 = normalize(_10759);
                            _19971 = _10789;
                            _19958 = _10789;
                            _19959 = _19972;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _19972 = true;
                            vec3 _11323;
                            do
                            {
                                vec3 _11327 = _9657 - SceneWater_1.gWaterFarProbe.xyz;
                                float _11328 = dot(_11327, _9401);
                                float _11331 = dot(_11327, _11327) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_11331 >= 0.0)
                                {
                                    _11323 = _9401;
                                    break;
                                }
                                _11323 = normalize(_11327 + (_9401 * ((-_11328) + sqrt(max((_11328 * _11328) - _11331, 0.0)))));
                                break;
                            } while(false);
                            _19971 = _11323;
                        }
                        _19958 = _19971;
                        _19959 = _19972;
                        break;
                    } while(false);
                    vec3 _11351 = vec3(_19958.xzy);
                    float _11366 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _11368;
                    do
                    {
                        if (_19959)
                        {
                            _11368 = textureLod(tex14, _11351, _11366);
                            break;
                        }
                        _11368 = textureLod(tex10, _11351, _11366);
                        break;
                    } while(false);
                    vec3 _9402;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _11388 = vec2(max(_9965, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _19931 = _9401;
                        vec3 _19932 = _9434;
                        vec2 _19935 = _11388 * _11388;
                        vec3 _11395 = _9434 - (_9401 * dot(_9434, _9401));
                        float _11396 = length(_11395);
                        vec3 _11383;
                        if (_11396 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_9401.z) < 0.89999997615814208984375)
                            {
                                _11383 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _11383 = vec3(1.0, 0.0, 0.0);
                            }
                            _11383 = normalize(cross(cross(_9401, _11383), _9401));
                        }
                        else
                        {
                            _11383 = _11395 / vec3(_11396);
                        }
                        vec3 _11417 = cross(_9401, _11383);
                        int _9403 = 0;
                        _9402 = _11368.xyz;
                        vec3 _11427;
                        bool _11428;
                        vec3 _11429;
                        for (;;)
                        {
                            if (!(_9403 < 32))
                            {
                                break;
                            }
                            if (_9403 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _11434 = SceneWater_1.gWaterLights.data[_9403].xyz - _9657;
                                float _11435 = length(_11434);
                                if (_11435 < 0.00999999977648258209228515625)
                                {
                                    _11427 = vec3(0.0);
                                    break;
                                }
                                vec3 _11440 = _11434 / vec3(_11435);
                                float _11442 = dot(_11440, _19931);
                                float _11446 = clamp(dot(_11440, _19932) * 20.0, 0.0, 1.0);
                                if (_11442 < 0.001000000047497451305389404296875)
                                {
                                    _11428 = true;
                                }
                                else
                                {
                                    _11428 = _11446 <= 0.0;
                                }
                                if (_11428)
                                {
                                    _11427 = vec3(0.0);
                                    break;
                                }
                                float _11458 = atan(SceneWater_1.gWaterLights.data[_9403].w / max(_11435, 5.0));
                                float _11459 = _11458 * _11458;
                                vec2 _11462 = _19935 + vec2(_11459);
                                vec2 _11469 = vec2(dot(_11440, _11417), dot(_11440, _11383)) / vec2(_11442);
                                float _11470 = _11469.x;
                                float _11472 = _11462.x;
                                float _11475 = _11469.y;
                                float _11477 = _11462.y;
                                float _11479 = (1.0 + ((_11470 * _11470) / _11472)) + ((_11475 * _11475) / _11477);
                                vec3 _11490 = SceneWater_1.gWaterLightColors.data[_9403].xyz * ((_11459 * _11446) / (((((sqrt(_11472 * _11477) * _11479) * _11479) * _11442) * _11442) * _11442));
                                if (max(_11490.x, max(_11490.y, _11490.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _11427 = vec3(0.0);
                                    break;
                                }
                                vec3 _11499 = SceneWater_1.gWaterLights.data[_9403].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _11500 = length(_11499);
                                if (_11500 > 0.00999999977648258209228515625)
                                {
                                    _11429 = _11490 * clamp(((textureLod(tex10, vec3((_11499 / vec3(_11500)).xzy), 0.0).w - _11500) / max(SceneWater_1.gWaterLightColors.data[_9403].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _11429 = _11490;
                                }
                                _11427 = _11429;
                                break;
                            } while(false);
                            _9403++;
                            _9402 += _11427;
                            continue;
                        }
                    }
                    else
                    {
                        _9402 = _11368.xyz;
                    }
                    vec4 _11547;
                    do
                    {
                        if (_19995 <= 0.0)
                        {
                            _11547 = vec4(0.0);
                            break;
                        }
                        float _11564 = ((_9965 * SceneWater_1.gWaterSsr.fade.y) * _19994) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19993, 0.0500000007450580596923828125)));
                        vec3 _11548;
                        if (false)
                        {
                            float _11580 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _11589 = clamp(log2(max(max(_11564, _11564 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _11549 = 0;
                            _11548 = vec3(0.0);
                            vec3 _11846;
                            float _12001;
                            float _12018;
                            float _12035;
                            for (;;)
                            {
                                if (!(_11549 < 4))
                                {
                                    break;
                                }
                                vec2 _11610 = vec2(_19992.x, clamp(_19992.y + ((((float(_11549) + _10071) * 0.5) - 1.0) * _11564), SceneWater_1.gWaterSsr.viewport.y, _11580));
                                _11845 = false;
                                do
                                {
                                    float _11859 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19993, 0.0500000007450580596923828125)));
                                    vec2 _11862 = _11610 / SceneWater_1.gWaterSsr.target.xy;
                                    int _11847 = 0;
                                    float _11848 = _11589;
                                    float _11849 = 1.0;
                                    vec3 _11850 = vec3(0.0);
                                    vec2 _11864 = _11610 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_11847 < 8))
                                        {
                                            break;
                                        }
                                        if (_11848 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _11878 = _11848;
                                        vec4 _11879 = textureLod(tex11, _11862, _11878);
                                        float _12006 = (0.25 + (0.0500000007450580596923828125 * _19993)) + (exp2(_11878) * _11859);
                                        float _12008 = abs(_11879.w - _19993);
                                        if (_12008 < (2.0 * _12006))
                                        {
                                            _12001 = clamp(2.0 - (_12008 / _12006), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _12001 = 0.0;
                                        }
                                        float _11886 = _11849;
                                        float _11887 = _12001 * _11886;
                                        vec3 _11891 = _11850 + (_11879.xyz * _11887);
                                        float _11893 = _11886 - _11887;
                                        if (_11893 <= 0.001000000047497451305389404296875)
                                        {
                                            _11845 = true;
                                            _11846 = _11891;
                                            break;
                                        }
                                        _11847++;
                                        _11848 -= 1.0;
                                        _11849 = _11893;
                                        _11850 = _11891;
                                        continue;
                                    }
                                    if (_11845)
                                    {
                                        break;
                                    }
                                    vec4 _11908 = textureLod(tex11, _11862, 0.0);
                                    vec4 _11851 = _11908;
                                    float _12023 = (0.25 + (0.0500000007450580596923828125 * _19993)) + _11859;
                                    float _12025 = abs(_11908.w - _19993);
                                    if (_12025 < (2.0 * _12023))
                                    {
                                        _12018 = clamp(2.0 - (_12025 / _12023), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _12018 = 0.0;
                                    }
                                    if (_12018 < 1.0)
                                    {
                                        vec2 _11914 = floor(_11864);
                                        vec2 _11915 = _11864 - _11914;
                                        int _11852 = 0;
                                        vec3 _11854 = vec3(0.0);
                                        float _11853 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_11852 < 4))
                                            {
                                                break;
                                            }
                                            int _11924 = _11852;
                                            vec2 _11930 = vec2(float(_11924 & 1), float(_11924 >> 1));
                                            vec2 _11933 = (_11914 + _11930) + vec2(0.5);
                                            vec4 _11941 = texelFetch(tex11, ivec2(int(_11933.x), int(_11933.y)), 0);
                                            vec2 _11945 = mix(vec2(1.0) - _11915, _11915, _11930);
                                            float _12040 = (0.25 + (0.0500000007450580596923828125 * _19993)) + _11859;
                                            float _12042 = abs(_11941.w - _19993);
                                            if (_12042 < (2.0 * _12040))
                                            {
                                                _12035 = clamp(2.0 - (_12042 / _12040), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _12035 = 0.0;
                                            }
                                            float _11951 = (_11945.x * _11945.y) * _12035;
                                            _11852++;
                                            _11854 += (_11941.xyz * _11951);
                                            _11853 += _11951;
                                            continue;
                                        }
                                        if (_11853 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _11971 = _11851;
                                            vec3 _11974 = mix(_11854 / vec3(_11853), _11971.xyz, vec3(_12018));
                                            vec4 _20611 = _11971;
                                            _20611.x = _11974.x;
                                            _20611.y = _11974.y;
                                            _20611.z = _11974.z;
                                            _11851 = _20611;
                                        }
                                    }
                                    _11845 = true;
                                    _11846 = _11850 + (_11851.xyz * _11849);
                                    break;
                                } while(false);
                                _11549++;
                                _11548 += _11846;
                                continue;
                            }
                            _11548 *= vec3(0.25);
                        }
                        else
                        {
                            _11638 = false;
                            vec3 _11639;
                            do
                            {
                                float _11652 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19993, 0.0500000007450580596923828125)));
                                vec2 _11655 = _19992 / SceneWater_1.gWaterSsr.target.xy;
                                int _11640 = 0;
                                float _11641 = clamp(log2(max(_11564, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _11642 = 1.0;
                                vec3 _11643 = vec3(0.0);
                                vec2 _11657 = _19992 - vec2(0.5);
                                float _11794;
                                for (;;)
                                {
                                    if (!(_11640 < 8))
                                    {
                                        break;
                                    }
                                    if (_11641 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _11671 = _11641;
                                    vec4 _11672 = textureLod(tex11, _11655, _11671);
                                    float _11799 = (0.25 + (0.0500000007450580596923828125 * _19993)) + (exp2(_11671) * _11652);
                                    float _11801 = abs(_11672.w - _19993);
                                    if (_11801 < (2.0 * _11799))
                                    {
                                        _11794 = clamp(2.0 - (_11801 / _11799), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11794 = 0.0;
                                    }
                                    float _11679 = _11642;
                                    float _11680 = _11794 * _11679;
                                    vec3 _11684 = _11643 + (_11672.xyz * _11680);
                                    float _11686 = _11679 - _11680;
                                    if (_11686 <= 0.001000000047497451305389404296875)
                                    {
                                        _11638 = true;
                                        _11639 = _11684;
                                        break;
                                    }
                                    _11640++;
                                    _11641 -= 1.0;
                                    _11642 = _11686;
                                    _11643 = _11684;
                                    continue;
                                }
                                if (_11638)
                                {
                                    break;
                                }
                                vec4 _11701 = textureLod(tex11, _11655, 0.0);
                                vec4 _11644 = _11701;
                                float _11816 = (0.25 + (0.0500000007450580596923828125 * _19993)) + _11652;
                                float _11818 = abs(_11701.w - _19993);
                                float _11811;
                                if (_11818 < (2.0 * _11816))
                                {
                                    _11811 = clamp(2.0 - (_11818 / _11816), 0.0, 1.0);
                                }
                                else
                                {
                                    _11811 = 0.0;
                                }
                                if (_11811 < 1.0)
                                {
                                    vec2 _11707 = floor(_11657);
                                    vec2 _11708 = _11657 - _11707;
                                    int _11645 = 0;
                                    vec3 _11647 = vec3(0.0);
                                    float _11646 = 0.0;
                                    float _11828;
                                    for (;;)
                                    {
                                        if (!(_11645 < 4))
                                        {
                                            break;
                                        }
                                        int _11717 = _11645;
                                        vec2 _11723 = vec2(float(_11717 & 1), float(_11717 >> 1));
                                        vec2 _11726 = (_11707 + _11723) + vec2(0.5);
                                        vec4 _11734 = texelFetch(tex11, ivec2(int(_11726.x), int(_11726.y)), 0);
                                        vec2 _11738 = mix(vec2(1.0) - _11708, _11708, _11723);
                                        float _11833 = (0.25 + (0.0500000007450580596923828125 * _19993)) + _11652;
                                        float _11835 = abs(_11734.w - _19993);
                                        if (_11835 < (2.0 * _11833))
                                        {
                                            _11828 = clamp(2.0 - (_11835 / _11833), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _11828 = 0.0;
                                        }
                                        float _11744 = (_11738.x * _11738.y) * _11828;
                                        _11645++;
                                        _11647 += (_11734.xyz * _11744);
                                        _11646 += _11744;
                                        continue;
                                    }
                                    if (_11646 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _11764 = _11644;
                                        vec3 _11767 = mix(_11647 / vec3(_11646), _11764.xyz, vec3(_11811));
                                        vec4 _20605 = _11764;
                                        _20605.x = _11767.x;
                                        _20605.y = _11767.y;
                                        _20605.z = _11767.z;
                                        _11644 = _20605;
                                    }
                                }
                                _11638 = true;
                                _11639 = _11643 + (_11644.xyz * _11642);
                                break;
                            } while(false);
                            _11548 = _11639;
                        }
                        _11547 = vec4(_11548, _19995);
                        break;
                    } while(false);
                    vec3 _12071;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _12071 = _11547.xyz * _11547.w;
                            break;
                        }
                        _12071 = mix(_9402, _11547.xyz, vec3(_11547.w));
                        break;
                    } while(false);
                    float _9565 = 1.0 - clamp(dot(_9455, _9426), 0.0, 1.0);
                    float _9566 = _9565 * _9565;
                    float _9404;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _9404 = 1.0;
                    }
                    else
                    {
                        _9404 = _5574.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _9566) * _9566) * _9565), SceneWater_1.gWaterParams.y);
                    }
                    _5576 = max(_12071 - vec3(1.0), vec3(0.0)) * _9404;
                    vec3 _12127 = clamp(_12071, vec3(0.0), vec3(1.0));
                    vec3 _12095 = _12127 * 12.9200000762939453125;
                    vec3 _12099 = (pow(_12127, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _12089;
                    if (_12127.x <= 0.003130800090730190277099609375)
                    {
                        _12089 = _12095.x;
                    }
                    else
                    {
                        _12089 = _12099.x;
                    }
                    float _12090;
                    if (_12127.y <= 0.003130800090730190277099609375)
                    {
                        _12090 = _12095.y;
                    }
                    else
                    {
                        _12090 = _12099.y;
                    }
                    float _12091;
                    if (_12127.z <= 0.003130800090730190277099609375)
                    {
                        _12091 = _12095.z;
                    }
                    else
                    {
                        _12091 = _12099.z;
                    }
                    _5574 = vec4(vec3(_12089, _12090, _12091), _9404);
                }
            }
        }
        if (STAGES > 3)
        {
            if (S3_TEX != 0)
            {
                if (_6450 == 3)
                {
                    vec3 _12128;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _12128 = vNormal.xyz;
                    }
                    else
                    {
                        _12128 = _5589;
                    }
                    if (dot(_12128, vView.xyz) > 0.0)
                    {
                        _12128 = -_12128;
                    }
                    vec3 _12332 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12368 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12372 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12376 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12377 = cross(_12372, _12376);
                    vec3 _12386 = vec3(dot(_12332, _12377), dot(_12332, cross(_12376, _12368)), dot(_12332, cross(_12368, _12372))) / vec3(dot(_12368, _12377));
                    vec3 _12153 = -vView.xyz;
                    vec3 _12477 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12481 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12485 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12486 = cross(_12481, _12485);
                    vec3 _12155 = normalize(vec3(dot(_12153, _12486), dot(_12153, cross(_12485, _12477)), dot(_12153, cross(_12477, _12481))) / vec3(dot(_12477, _12486)));
                    vec3 _12586 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12590 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12594 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _12595 = cross(_12590, _12594);
                    vec3 _12158 = normalize(vec3(dot(_12128, _12595), dot(_12128, cross(_12594, _12586)), dot(_12128, cross(_12586, _12590))) / vec3(dot(_12586, _12595)));
                    vec3 _12163 = normalize(vec3(_12158.xy * 0.00999999977648258209228515625, _12158.z));
                    vec3 _12129;
                    if (abs(_12163.z) < 0.89999997615814208984375)
                    {
                        _12129 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _12129 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _12172 = normalize(cross(_12129, _12163));
                    vec2 _12176 = _6437 * SceneWater_1.gWaterParams.x;
                    vec3 _12184 = normalize((_12163 + (_12172 * _12176.x)) + (cross(_12163, _12172) * _12176.y));
                    vec3 _12186 = reflect(-_12155, _12184);
                    float _12187 = dot(_12186, _12163);
                    vec3 _12130;
                    if (_12187 < 0.0)
                    {
                        _12130 = normalize(_12186 - (_12163 * (2.0 * _12187)));
                    }
                    else
                    {
                        _12130 = _12186;
                    }
                    float _12694 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _12715 = vec4(_12386, 1.0);
                    vec3 _12723 = vec3(dot(_12715, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_12715, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_12715, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _12762 = _12723 + (vec3(dot(_12163, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_12163, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_12163, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_12723.z))));
                    vec3 _12211 = normalize(vec3(dot(_12130, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_12130, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_12130, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _12800 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _19734;
                    float _19735;
                    float _19736;
                    float _19737;
                    float _19738;
                    do
                    {
                        vec2 _19770 = vec2(0.0);
                        float _19771 = 0.0;
                        float _19772 = 0.0;
                        float _19773 = 0.0;
                        float _19774 = 0.0;
                        bool _12822;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _12822 = true;
                        }
                        else
                        {
                            _12822 = _12694 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_12822)
                        {
                            _12822 = true;
                        }
                        else
                        {
                            _12822 = _12762.z <= 0.0500000007450580596923828125;
                        }
                        if (_12822)
                        {
                            _19734 = _19770;
                            _19735 = _19771;
                            _19736 = _19772;
                            _19737 = _19773;
                            _19738 = _19774;
                            break;
                        }
                        float _12877 = _12211.z;
                        float _12823;
                        if (_12877 < 0.0)
                        {
                            _12823 = min(SceneWater_1.gWaterSsr.params.z, (_12762.z - 0.0500000007450580596923828125) / (-_12877));
                        }
                        else
                        {
                            _12823 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_12823 <= 0.0)
                        {
                            _19734 = _19770;
                            _19735 = _19771;
                            _19736 = _19772;
                            _19737 = _19773;
                            _19738 = _19774;
                            break;
                        }
                        vec3 _12894 = _12762 + (_12211 * _12823);
                        float _13183 = _12762.z;
                        vec3 _13204 = vec3((((vec2(((_12762.x * SceneWater_1.gWaterSsr.projection.x) / _13183) + SceneWater_1.gWaterSsr.projection.z, -(((_12762.y * SceneWater_1.gWaterSsr.projection.y) / _13183) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _13183);
                        float _13211 = _12894.z;
                        vec3 _13232 = vec3((((vec2(((_12894.x * SceneWater_1.gWaterSsr.projection.x) / _13211) + SceneWater_1.gWaterSsr.projection.z, -(((_12894.y * SceneWater_1.gWaterSsr.projection.y) / _13211) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _13211);
                        vec2 _12904 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _12906 = _13204.xy;
                        vec2 _12907 = _13232.xy - _12906;
                        float _12908 = length(_12907);
                        float _13236 = _12907.x;
                        float _13233;
                        if (_13236 > 0.0)
                        {
                            _13233 = min(1.0, (_12904.x - _13204.x) / _13236);
                        }
                        else
                        {
                            if (_13236 < 0.0)
                            {
                                _13233 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _13204.x) / _13236);
                            }
                            else
                            {
                                _13233 = 1.0;
                            }
                        }
                        float _13255 = _12907.y;
                        if (_13255 > 0.0)
                        {
                            _13233 = min(_13233, (_12904.y - _13204.y) / _13255);
                        }
                        else
                        {
                            if (_13255 < 0.0)
                            {
                                _13233 = min(_13233, (SceneWater_1.gWaterSsr.viewport.y - _13204.y) / _13255);
                            }
                        }
                        float _13276 = max(_13233, 0.0);
                        if ((_12908 * _13276) < 1.5)
                        {
                            _19734 = _19770;
                            _19735 = _19771;
                            _19736 = _19772;
                            _19737 = _19773;
                            _19738 = _19774;
                            break;
                        }
                        int _12917 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _12826 = -1.0;
                        _12822 = true;
                        bool _12824 = false;
                        float _12827 = _12762.z;
                        float _12828 = 0.0;
                        bool _12825 = true;
                        float _12829 = 0.0;
                        int _12830 = 0;
                        int _12831 = 0;
                        float _12919 = _13204.z;
                        float _12924 = float(_12917);
                        float _12928 = _13232.z - _12919;
                        float _12832;
                        float _12833;
                        bool _12834;
                        bool _12835;
                        bool _12836;
                        bool _12837;
                        bool _12838;
                        bool _12839;
                        bool _12840;
                        bool _12844;
                        float _12845;
                        float _12846;
                        for (;;)
                        {
                            if (!(_12830 < 128))
                            {
                                _12832 = -1.0;
                                break;
                            }
                            if (_12831 >= _12917)
                            {
                                _12832 = -1.0;
                                break;
                            }
                            float _12947 = (((float(_12831) + 1.0) - _12800) / _12924) * _13276;
                            float _12949 = 1.0 / mix(_12919, _13232.z, _12947);
                            float _12952 = (_12826 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_12822)
                            {
                                _12834 = !_12824;
                            }
                            else
                            {
                                _12834 = false;
                            }
                            if (_12834)
                            {
                                _12835 = _12826 > 0.0;
                            }
                            else
                            {
                                _12835 = false;
                            }
                            if (_12835)
                            {
                                _12836 = _12827 < _12952;
                            }
                            else
                            {
                                _12836 = false;
                            }
                            if (_12836)
                            {
                                _12837 = _12952 < _12949;
                            }
                            else
                            {
                                _12837 = false;
                            }
                            if (_12837)
                            {
                                float _12982 = ((1.0 / _12952) - _12919) / _12928;
                                if (_12982 > _12828)
                                {
                                    _12838 = _12982 < _12947;
                                }
                                else
                                {
                                    _12838 = false;
                                }
                                if (_12838)
                                {
                                    _12832 = _12982;
                                    _12833 = _12952;
                                }
                                else
                                {
                                    _12832 = _12947;
                                    _12833 = _12949;
                                }
                            }
                            else
                            {
                                _12838 = _12837;
                                _12832 = _12947;
                                _12833 = _12949;
                            }
                            if (!_12838)
                            {
                                _12831++;
                            }
                            if ((_12832 * _12908) >= 1.5)
                            {
                                float _13004 = _12832;
                                vec2 _13006 = mix(_12906, _13232.xy, vec2(_13004));
                                vec4 _13286 = texelFetch(tex11, ivec2(int(_13006.x), int(_13006.y)), 0);
                                float _13288 = _13286.w;
                                float _13009 = _12833 - _13288;
                                if (_13009 > 0.0)
                                {
                                    _12839 = _12822;
                                }
                                else
                                {
                                    _12839 = false;
                                }
                                if (_12839)
                                {
                                    _12840 = _13009 < (SceneWater_1.gWaterSsr.params.y + abs(_12833 - _12827));
                                }
                                else
                                {
                                    _12840 = false;
                                }
                                if (_12840)
                                {
                                    float _12841 = _12828;
                                    float _12842 = _12832;
                                    int _12843 = 0;
                                    for (;;)
                                    {
                                        if (!(_12843 < 5))
                                        {
                                            break;
                                        }
                                        float _13040 = (_12841 + _12842) * 0.5;
                                        vec2 _13044 = mix(_12906, _13232.xy, vec2(_13040));
                                        if ((1.0 / mix(_12919, _13232.z, _13040)) > texelFetch(tex11, ivec2(int(_13044.x), int(_13044.y)), 0).w)
                                        {
                                            _12845 = _12841;
                                            _12846 = _13040;
                                        }
                                        else
                                        {
                                            _12845 = _13040;
                                            _12846 = _12842;
                                        }
                                        _12841 = _12845;
                                        _12842 = _12846;
                                        _12843++;
                                        continue;
                                    }
                                    float _13062 = 1.0 / mix(_12919, _13232.z, _12841);
                                    float _13065 = 1.0 / mix(_12919, _13232.z, _12842);
                                    vec2 _13070 = mix(_12906, _13232.xy, vec2(_12842));
                                    if ((_13065 - texelFetch(tex11, ivec2(int(_13070.x), int(_13070.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_13065 - _13062)))
                                    {
                                        vec2 _13316 = mix(_12906, _13232.xy, vec2(_12841)) - vec2(0.5);
                                        vec2 _13317 = floor(_13316);
                                        vec2 _13318 = _13316 - _13317;
                                        vec2 _13320 = _13317 + vec2(0.5);
                                        vec2 _13322 = _13317 + vec2(1.5, 0.5);
                                        float _13324 = _13318.x;
                                        vec2 _13326 = _13317 + vec2(0.5, 1.5);
                                        vec2 _13328 = _13317 + vec2(1.5);
                                        float _13080 = _13062 - mix(mix(texelFetch(tex11, ivec2(int(_13320.x), int(_13320.y)), 0).w, texelFetch(tex11, ivec2(int(_13322.x), int(_13322.y)), 0).w, _13324), mix(texelFetch(tex11, ivec2(int(_13326.x), int(_13326.y)), 0).w, texelFetch(tex11, ivec2(int(_13328.x), int(_13328.y)), 0).w, _13324), _13318.y);
                                        vec2 _13384 = mix(_12906, _13232.xy, vec2(_12842)) - vec2(0.5);
                                        vec2 _13385 = floor(_13384);
                                        vec2 _13386 = _13384 - _13385;
                                        vec2 _13388 = _13385 + vec2(0.5);
                                        vec2 _13390 = _13385 + vec2(1.5, 0.5);
                                        float _13392 = _13386.x;
                                        vec2 _13394 = _13385 + vec2(0.5, 1.5);
                                        vec2 _13396 = _13385 + vec2(1.5);
                                        float _13085 = _13065 - mix(mix(texelFetch(tex11, ivec2(int(_13388.x), int(_13388.y)), 0).w, texelFetch(tex11, ivec2(int(_13390.x), int(_13390.y)), 0).w, _13392), mix(texelFetch(tex11, ivec2(int(_13394.x), int(_13394.y)), 0).w, texelFetch(tex11, ivec2(int(_13396.x), int(_13396.y)), 0).w, _13392), _13386.y);
                                        if (_13085 > _13080)
                                        {
                                            _12826 = max(_12841 + ((_12842 - _12841) * clamp((-_13080) / (_13085 - _13080), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _12826 = _12842;
                                        }
                                        _12832 = _12826;
                                        break;
                                    }
                                }
                                bool _13105 = _13009 <= 0.0;
                                if (_12825)
                                {
                                    _12844 = _13105;
                                }
                                else
                                {
                                    _12844 = false;
                                }
                                _12825 = _12844;
                                _12826 = _13288;
                                _12822 = _13105;
                            }
                            if (_12825)
                            {
                                _12829 = _12832;
                            }
                            _12824 = _12838;
                            _12827 = _12833;
                            _12828 = _12832;
                            _12830++;
                            continue;
                        }
                        if (_12832 < 0.0)
                        {
                            float _13455 = _12762.z;
                            float _13456 = _12894.z - _13455;
                            float _13449;
                            if (abs(_13456) > 9.9999997473787516355514526367188e-05)
                            {
                                _13449 = clamp(((1.0 / mix(_12919, _13232.z, _12829)) - _13455) / _13456, 0.0, 1.0);
                            }
                            else
                            {
                                _13449 = _12829;
                            }
                            float _13466 = _13449 * _12823;
                            _19774 = _13466;
                            _19734 = _19770;
                            _19735 = _19771;
                            _19736 = _19772;
                            _19737 = _19773;
                            _19738 = _13466;
                            break;
                        }
                        vec2 _19799 = mix(_12906, _13232.xy, vec2(_12832));
                        float _19800 = 1.0 / mix(_12919, _13232.z, _12832);
                        float _13473 = _12762.z;
                        float _13474 = _12894.z - _13473;
                        float _13467;
                        if (abs(_13474) > 9.9999997473787516355514526367188e-05)
                        {
                            _13467 = clamp(((1.0 / mix(_12919, _13232.z, _12832)) - _13473) / _13474, 0.0, 1.0);
                        }
                        else
                        {
                            _13467 = _12832;
                        }
                        float _13484 = _13467 * _12823;
                        float _19801 = _13484;
                        float _19803 = _13484;
                        vec2 _13151 = min(_19799 - SceneWater_1.gWaterSsr.viewport.xy, _12904 - _19799) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _12833 = clamp(min(_13151.x, _13151.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _12833 = 1.0;
                        }
                        _19734 = _19799;
                        _19735 = _19800;
                        _19736 = _19801;
                        _19737 = ((_12833 * clamp((_12877 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_19801 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _12694));
                        _19738 = _19803;
                        break;
                    } while(false);
                    vec3 _19700;
                    bool _19701;
                    do
                    {
                        vec3 _19713 = _12130;
                        bool _19714 = false;
                        if (_19736 > 0.0)
                        {
                            vec3 _13498 = (_12386 + (_12130 * _19736)) - SceneWater_1.gWaterProbe.xyz;
                            float _13499 = length(_13498);
                            if (_13499 > 0.5)
                            {
                                vec3 _13503 = _13498 / vec3(_13499);
                                _19713 = _13503;
                                _19700 = _13503;
                                _19701 = _19714;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _13531;
                            do
                            {
                                vec3 _13532 = _12386;
                                int _13541 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_13541 == 1)
                                {
                                    vec3 _13551 = _13532;
                                    vec2 _13557 = abs(_13551.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _13562 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_13557.x, _13557.y));
                                    if (_13562 <= 0.0)
                                    {
                                        _13531 = _12130;
                                        break;
                                    }
                                    vec3 _13567 = _13532;
                                    _13567.z = clamp(_13567.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _13532 = _13567;
                                    float _13533;
                                    if (abs(_12130.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13533 = _12130.x;
                                    }
                                    else
                                    {
                                        _13533 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13534;
                                    if (abs(_12130.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13534 = _12130.y;
                                    }
                                    else
                                    {
                                        _13534 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13535;
                                    if (abs(_12130.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _13535 = _12130.z;
                                    }
                                    else
                                    {
                                        _13535 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _13592 = _13533;
                                    vec3 _13595 = vec3(_13592, _13534, _13535);
                                    vec3 _13602 = max((SceneWater_1.gWaterBoxMax.xyz - _13532) / _13595, (SceneWater_1.gWaterBoxMin.xyz - _13532) / _13595);
                                    float _13607 = min(_13602.x, min(_13602.y, _13602.z));
                                    if (_13607 <= 0.0)
                                    {
                                        _13531 = _12130;
                                        break;
                                    }
                                    vec3 _13615 = normalize((_13532 + (_12130 * _13607)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_12130.z > 0.0)
                                    {
                                        _13533 = _13562 * clamp((_13615.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _13533 = _13562;
                                    }
                                    _13531 = normalize(mix(_12130, _13615, vec3(_13533)));
                                    break;
                                }
                                if (_13541 == 2)
                                {
                                    vec3 _13639;
                                    do
                                    {
                                        vec3 _13643 = _13532 - SceneWater_1.gWaterProbe.xyz;
                                        float _13644 = dot(_13643, _12130);
                                        float _13647 = dot(_13643, _13643) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_13647 >= 0.0)
                                        {
                                            _13639 = _12130;
                                            break;
                                        }
                                        _13639 = normalize(_13643 + (_12130 * ((-_13644) + sqrt(max((_13644 * _13644) - _13647, 0.0)))));
                                        break;
                                    } while(false);
                                    _13531 = _13639;
                                    break;
                                }
                                _13531 = _12130;
                                break;
                            } while(false);
                            _19713 = _13531;
                            _19700 = _13531;
                            _19701 = _19714;
                            break;
                        }
                        _13662 = false;
                        vec3 _13488;
                        bool _13663;
                        do
                        {
                            _13488 = _12130;
                            float _13813 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _13677 = _12386 - SceneWater_1.gWaterProbe.xyz;
                            float _13679 = max(length(_13677), 0.5);
                            float _13664;
                            if (length(_13677) > 0.5)
                            {
                                _13664 = length(_13677) - textureLod(tex10, vec3(_13677.xzy), 0.0).w;
                            }
                            else
                            {
                                _13664 = -1.0;
                            }
                            float _13665;
                            if (_19738 > 0.0)
                            {
                                vec3 _13691 = _13677 + (_12130 * _19738);
                                vec3 _13844 = vec3(_13691.xzy);
                                vec3 _13846;
                                do
                                {
                                    vec3 _13850 = abs(_13844);
                                    float _13851 = _13850.x;
                                    float _13852 = _13850.y;
                                    float _13855 = max(_13851, max(_13852, _13850.z));
                                    vec3 _13857 = _13844 / vec3(_13855);
                                    vec3 _13872 = (((min(floor(((_13857 * 0.5) + vec3(0.5)) * _13813), vec3(_13813 - 1.0)) + vec3(0.5)) / vec3(_13813)) * 2.0) - vec3(1.0);
                                    if (_13851 >= _13855)
                                    {
                                        _13846 = vec3(_13857.x, _13872.yz);
                                        break;
                                    }
                                    if (_13852 >= _13855)
                                    {
                                        _13846 = vec3(_13872.x, _13857.y, _13872.z);
                                        break;
                                    }
                                    _13846 = vec3(_13872.xy, _13857.z);
                                    break;
                                } while(false);
                                _13664 = _19738;
                                _13665 = length(_13691) - textureLod(tex10, _13846, 0.0).w;
                            }
                            else
                            {
                                float _13688 = _13664;
                                _13664 = 0.0;
                                _13665 = _13688;
                            }
                            int _13666 = 1;
                            bool _13667;
                            float _13672;
                            vec3 _13910;
                            vec3 _13974;
                            for (;;)
                            {
                                bool _13696_ladder_break = false;
                                do
                                {
                                    if (!(_13666 <= 12))
                                    {
                                        _13696_ladder_break = true;
                                        break;
                                    }
                                    float _13705 = float(_13666) * 0.07916666567325592041015625;
                                    float _13708 = (_13679 * _13705) / (1.0 - _13705);
                                    if (_13708 <= _13664)
                                    {
                                        break;
                                    }
                                    vec3 _13714 = _13677 + (_12130 * _13708);
                                    vec3 _13908 = vec3(_13714.xzy);
                                    do
                                    {
                                        vec3 _13914 = abs(_13908);
                                        float _13915 = _13914.x;
                                        float _13916 = _13914.y;
                                        float _13919 = max(_13915, max(_13916, _13914.z));
                                        vec3 _13921 = _13908 / vec3(_13919);
                                        vec3 _13936 = (((min(floor(((_13921 * 0.5) + vec3(0.5)) * _13813), vec3(_13813 - 1.0)) + vec3(0.5)) / vec3(_13813)) * 2.0) - vec3(1.0);
                                        if (_13915 >= _13919)
                                        {
                                            _13910 = vec3(_13921.x, _13936.yz);
                                            break;
                                        }
                                        if (_13916 >= _13919)
                                        {
                                            _13910 = vec3(_13936.x, _13921.y, _13936.z);
                                            break;
                                        }
                                        _13910 = vec3(_13936.xy, _13921.z);
                                        break;
                                    } while(false);
                                    float _13902 = length(_13714) - textureLod(tex10, _13910, 0.0).w;
                                    if (_13902 >= 0.0)
                                    {
                                        _13667 = _13665 < 0.0;
                                    }
                                    else
                                    {
                                        _13667 = false;
                                    }
                                    if (_13667)
                                    {
                                        float _13668 = _13664;
                                        float _13669 = _13708;
                                        float _13670 = _13902;
                                        int _13671 = 0;
                                        for (;;)
                                        {
                                            if (!(_13671 < 5))
                                            {
                                                break;
                                            }
                                            float _13734 = _13669;
                                            float _13736 = (_13668 + _13734) * 0.5;
                                            vec3 _13738 = _13677 + (_12130 * _13736);
                                            vec3 _13972 = vec3(_13738.xzy);
                                            do
                                            {
                                                vec3 _13978 = abs(_13972);
                                                float _13979 = _13978.x;
                                                float _13980 = _13978.y;
                                                float _13983 = max(_13979, max(_13980, _13978.z));
                                                vec3 _13985 = _13972 / vec3(_13983);
                                                vec3 _14000 = (((min(floor(((_13985 * 0.5) + vec3(0.5)) * _13813), vec3(_13813 - 1.0)) + vec3(0.5)) / vec3(_13813)) * 2.0) - vec3(1.0);
                                                if (_13979 >= _13983)
                                                {
                                                    _13974 = vec3(_13985.x, _14000.yz);
                                                    break;
                                                }
                                                if (_13980 >= _13983)
                                                {
                                                    _13974 = vec3(_14000.x, _13985.y, _14000.z);
                                                    break;
                                                }
                                                _13974 = vec3(_14000.xy, _13985.z);
                                                break;
                                            } while(false);
                                            float _13966 = length(_13738) - textureLod(tex10, _13974, 0.0).w;
                                            if (_13966 >= 0.0)
                                            {
                                                _13669 = _13736;
                                                _13670 = _13966;
                                            }
                                            else
                                            {
                                                _13668 = _13736;
                                            }
                                            _13671++;
                                            continue;
                                        }
                                        vec3 _13752 = _13677 + (_12130 * _13669);
                                        if (_13670 <= ((0.5 + ((length(_13752) * 12.0) / _13813)) + (_13669 - _13668)))
                                        {
                                            vec3 _13767 = _13677 + (_12130 * _13668);
                                            float _14029 = length(_13767) - textureLod(tex10, vec3(_13767.xzy), 0.0).w;
                                            float _14044 = length(_13752) - textureLod(tex10, vec3(_13752.xzy), 0.0).w;
                                            if (_14044 > _14029)
                                            {
                                                _13672 = max(_13668 + ((_13669 - _13668) * clamp((-_14029) / (_14044 - _14029), -1.0, 2.0)), 0.5 * _13669);
                                            }
                                            else
                                            {
                                                _13672 = _13669;
                                            }
                                            _13488 = _13677 + (_12130 * _13672);
                                            _13662 = true;
                                            _13663 = true;
                                            _13696_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _13664 = _13708;
                                    _13665 = _13902;
                                    break;
                                } while(false);
                                if (_13696_ladder_break)
                                {
                                    break;
                                }
                                _13666++;
                                continue;
                            }
                            if (_13662)
                            {
                                break;
                            }
                            _13662 = true;
                            _13663 = false;
                            break;
                        } while(false);
                        if (_13663)
                        {
                            vec3 _13518 = normalize(_13488);
                            _19713 = _13518;
                            _19700 = _13518;
                            _19701 = _19714;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _19714 = true;
                            vec3 _14052;
                            do
                            {
                                vec3 _14056 = _12386 - SceneWater_1.gWaterFarProbe.xyz;
                                float _14057 = dot(_14056, _12130);
                                float _14060 = dot(_14056, _14056) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_14060 >= 0.0)
                                {
                                    _14052 = _12130;
                                    break;
                                }
                                _14052 = normalize(_14056 + (_12130 * ((-_14057) + sqrt(max((_14057 * _14057) - _14060, 0.0)))));
                                break;
                            } while(false);
                            _19713 = _14052;
                        }
                        _19700 = _19713;
                        _19701 = _19714;
                        break;
                    } while(false);
                    vec3 _14080 = vec3(_19700.xzy);
                    float _14095 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _14097;
                    do
                    {
                        if (_19701)
                        {
                            _14097 = textureLod(tex14, _14080, _14095);
                            break;
                        }
                        _14097 = textureLod(tex10, _14080, _14095);
                        break;
                    } while(false);
                    vec3 _12131;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _14117 = vec2(max(_12694, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _19673 = _12130;
                        vec3 _19674 = _12163;
                        vec2 _19677 = _14117 * _14117;
                        vec3 _14124 = _12163 - (_12130 * dot(_12163, _12130));
                        float _14125 = length(_14124);
                        vec3 _14112;
                        if (_14125 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_12130.z) < 0.89999997615814208984375)
                            {
                                _14112 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _14112 = vec3(1.0, 0.0, 0.0);
                            }
                            _14112 = normalize(cross(cross(_12130, _14112), _12130));
                        }
                        else
                        {
                            _14112 = _14124 / vec3(_14125);
                        }
                        vec3 _14146 = cross(_12130, _14112);
                        int _12132 = 0;
                        _12131 = _14097.xyz;
                        vec3 _14156;
                        bool _14157;
                        vec3 _14158;
                        for (;;)
                        {
                            if (!(_12132 < 32))
                            {
                                break;
                            }
                            if (_12132 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _14163 = SceneWater_1.gWaterLights.data[_12132].xyz - _12386;
                                float _14164 = length(_14163);
                                if (_14164 < 0.00999999977648258209228515625)
                                {
                                    _14156 = vec3(0.0);
                                    break;
                                }
                                vec3 _14169 = _14163 / vec3(_14164);
                                float _14171 = dot(_14169, _19673);
                                float _14175 = clamp(dot(_14169, _19674) * 20.0, 0.0, 1.0);
                                if (_14171 < 0.001000000047497451305389404296875)
                                {
                                    _14157 = true;
                                }
                                else
                                {
                                    _14157 = _14175 <= 0.0;
                                }
                                if (_14157)
                                {
                                    _14156 = vec3(0.0);
                                    break;
                                }
                                float _14187 = atan(SceneWater_1.gWaterLights.data[_12132].w / max(_14164, 5.0));
                                float _14188 = _14187 * _14187;
                                vec2 _14191 = _19677 + vec2(_14188);
                                vec2 _14198 = vec2(dot(_14169, _14146), dot(_14169, _14112)) / vec2(_14171);
                                float _14199 = _14198.x;
                                float _14201 = _14191.x;
                                float _14204 = _14198.y;
                                float _14206 = _14191.y;
                                float _14208 = (1.0 + ((_14199 * _14199) / _14201)) + ((_14204 * _14204) / _14206);
                                vec3 _14219 = SceneWater_1.gWaterLightColors.data[_12132].xyz * ((_14188 * _14175) / (((((sqrt(_14201 * _14206) * _14208) * _14208) * _14171) * _14171) * _14171));
                                if (max(_14219.x, max(_14219.y, _14219.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _14156 = vec3(0.0);
                                    break;
                                }
                                vec3 _14228 = SceneWater_1.gWaterLights.data[_12132].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _14229 = length(_14228);
                                if (_14229 > 0.00999999977648258209228515625)
                                {
                                    _14158 = _14219 * clamp(((textureLod(tex10, vec3((_14228 / vec3(_14229)).xzy), 0.0).w - _14229) / max(SceneWater_1.gWaterLightColors.data[_12132].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _14158 = _14219;
                                }
                                _14156 = _14158;
                                break;
                            } while(false);
                            _12132++;
                            _12131 += _14156;
                            continue;
                        }
                    }
                    else
                    {
                        _12131 = _14097.xyz;
                    }
                    vec4 _14276;
                    do
                    {
                        if (_19737 <= 0.0)
                        {
                            _14276 = vec4(0.0);
                            break;
                        }
                        float _14293 = ((_12694 * SceneWater_1.gWaterSsr.fade.y) * _19736) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19735, 0.0500000007450580596923828125)));
                        vec3 _14277;
                        if (false)
                        {
                            float _14309 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _14318 = clamp(log2(max(max(_14293, _14293 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _14278 = 0;
                            _14277 = vec3(0.0);
                            vec3 _14575;
                            float _14730;
                            float _14747;
                            float _14764;
                            for (;;)
                            {
                                if (!(_14278 < 4))
                                {
                                    break;
                                }
                                vec2 _14339 = vec2(_19734.x, clamp(_19734.y + ((((float(_14278) + _12800) * 0.5) - 1.0) * _14293), SceneWater_1.gWaterSsr.viewport.y, _14309));
                                _14574 = false;
                                do
                                {
                                    float _14588 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19735, 0.0500000007450580596923828125)));
                                    vec2 _14591 = _14339 / SceneWater_1.gWaterSsr.target.xy;
                                    int _14576 = 0;
                                    float _14577 = _14318;
                                    float _14578 = 1.0;
                                    vec3 _14579 = vec3(0.0);
                                    vec2 _14593 = _14339 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_14576 < 8))
                                        {
                                            break;
                                        }
                                        if (_14577 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _14607 = _14577;
                                        vec4 _14608 = textureLod(tex11, _14591, _14607);
                                        float _14735 = (0.25 + (0.0500000007450580596923828125 * _19735)) + (exp2(_14607) * _14588);
                                        float _14737 = abs(_14608.w - _19735);
                                        if (_14737 < (2.0 * _14735))
                                        {
                                            _14730 = clamp(2.0 - (_14737 / _14735), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _14730 = 0.0;
                                        }
                                        float _14615 = _14578;
                                        float _14616 = _14730 * _14615;
                                        vec3 _14620 = _14579 + (_14608.xyz * _14616);
                                        float _14622 = _14615 - _14616;
                                        if (_14622 <= 0.001000000047497451305389404296875)
                                        {
                                            _14574 = true;
                                            _14575 = _14620;
                                            break;
                                        }
                                        _14576++;
                                        _14577 -= 1.0;
                                        _14578 = _14622;
                                        _14579 = _14620;
                                        continue;
                                    }
                                    if (_14574)
                                    {
                                        break;
                                    }
                                    vec4 _14637 = textureLod(tex11, _14591, 0.0);
                                    vec4 _14580 = _14637;
                                    float _14752 = (0.25 + (0.0500000007450580596923828125 * _19735)) + _14588;
                                    float _14754 = abs(_14637.w - _19735);
                                    if (_14754 < (2.0 * _14752))
                                    {
                                        _14747 = clamp(2.0 - (_14754 / _14752), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _14747 = 0.0;
                                    }
                                    if (_14747 < 1.0)
                                    {
                                        vec2 _14643 = floor(_14593);
                                        vec2 _14644 = _14593 - _14643;
                                        int _14581 = 0;
                                        vec3 _14583 = vec3(0.0);
                                        float _14582 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_14581 < 4))
                                            {
                                                break;
                                            }
                                            int _14653 = _14581;
                                            vec2 _14659 = vec2(float(_14653 & 1), float(_14653 >> 1));
                                            vec2 _14662 = (_14643 + _14659) + vec2(0.5);
                                            vec4 _14670 = texelFetch(tex11, ivec2(int(_14662.x), int(_14662.y)), 0);
                                            vec2 _14674 = mix(vec2(1.0) - _14644, _14644, _14659);
                                            float _14769 = (0.25 + (0.0500000007450580596923828125 * _19735)) + _14588;
                                            float _14771 = abs(_14670.w - _19735);
                                            if (_14771 < (2.0 * _14769))
                                            {
                                                _14764 = clamp(2.0 - (_14771 / _14769), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _14764 = 0.0;
                                            }
                                            float _14680 = (_14674.x * _14674.y) * _14764;
                                            _14581++;
                                            _14583 += (_14670.xyz * _14680);
                                            _14582 += _14680;
                                            continue;
                                        }
                                        if (_14582 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _14700 = _14580;
                                            vec3 _14703 = mix(_14583 / vec3(_14582), _14700.xyz, vec3(_14747));
                                            vec4 _20625 = _14700;
                                            _20625.x = _14703.x;
                                            _20625.y = _14703.y;
                                            _20625.z = _14703.z;
                                            _14580 = _20625;
                                        }
                                    }
                                    _14574 = true;
                                    _14575 = _14579 + (_14580.xyz * _14578);
                                    break;
                                } while(false);
                                _14278++;
                                _14277 += _14575;
                                continue;
                            }
                            _14277 *= vec3(0.25);
                        }
                        else
                        {
                            _14367 = false;
                            vec3 _14368;
                            do
                            {
                                float _14381 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_19735, 0.0500000007450580596923828125)));
                                vec2 _14384 = _19734 / SceneWater_1.gWaterSsr.target.xy;
                                int _14369 = 0;
                                float _14370 = clamp(log2(max(_14293, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _14371 = 1.0;
                                vec3 _14372 = vec3(0.0);
                                vec2 _14386 = _19734 - vec2(0.5);
                                float _14523;
                                for (;;)
                                {
                                    if (!(_14369 < 8))
                                    {
                                        break;
                                    }
                                    if (_14370 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _14400 = _14370;
                                    vec4 _14401 = textureLod(tex11, _14384, _14400);
                                    float _14528 = (0.25 + (0.0500000007450580596923828125 * _19735)) + (exp2(_14400) * _14381);
                                    float _14530 = abs(_14401.w - _19735);
                                    if (_14530 < (2.0 * _14528))
                                    {
                                        _14523 = clamp(2.0 - (_14530 / _14528), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _14523 = 0.0;
                                    }
                                    float _14408 = _14371;
                                    float _14409 = _14523 * _14408;
                                    vec3 _14413 = _14372 + (_14401.xyz * _14409);
                                    float _14415 = _14408 - _14409;
                                    if (_14415 <= 0.001000000047497451305389404296875)
                                    {
                                        _14367 = true;
                                        _14368 = _14413;
                                        break;
                                    }
                                    _14369++;
                                    _14370 -= 1.0;
                                    _14371 = _14415;
                                    _14372 = _14413;
                                    continue;
                                }
                                if (_14367)
                                {
                                    break;
                                }
                                vec4 _14430 = textureLod(tex11, _14384, 0.0);
                                vec4 _14373 = _14430;
                                float _14545 = (0.25 + (0.0500000007450580596923828125 * _19735)) + _14381;
                                float _14547 = abs(_14430.w - _19735);
                                float _14540;
                                if (_14547 < (2.0 * _14545))
                                {
                                    _14540 = clamp(2.0 - (_14547 / _14545), 0.0, 1.0);
                                }
                                else
                                {
                                    _14540 = 0.0;
                                }
                                if (_14540 < 1.0)
                                {
                                    vec2 _14436 = floor(_14386);
                                    vec2 _14437 = _14386 - _14436;
                                    int _14374 = 0;
                                    vec3 _14376 = vec3(0.0);
                                    float _14375 = 0.0;
                                    float _14557;
                                    for (;;)
                                    {
                                        if (!(_14374 < 4))
                                        {
                                            break;
                                        }
                                        int _14446 = _14374;
                                        vec2 _14452 = vec2(float(_14446 & 1), float(_14446 >> 1));
                                        vec2 _14455 = (_14436 + _14452) + vec2(0.5);
                                        vec4 _14463 = texelFetch(tex11, ivec2(int(_14455.x), int(_14455.y)), 0);
                                        vec2 _14467 = mix(vec2(1.0) - _14437, _14437, _14452);
                                        float _14562 = (0.25 + (0.0500000007450580596923828125 * _19735)) + _14381;
                                        float _14564 = abs(_14463.w - _19735);
                                        if (_14564 < (2.0 * _14562))
                                        {
                                            _14557 = clamp(2.0 - (_14564 / _14562), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _14557 = 0.0;
                                        }
                                        float _14473 = (_14467.x * _14467.y) * _14557;
                                        _14374++;
                                        _14376 += (_14463.xyz * _14473);
                                        _14375 += _14473;
                                        continue;
                                    }
                                    if (_14375 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _14493 = _14373;
                                        vec3 _14496 = mix(_14376 / vec3(_14375), _14493.xyz, vec3(_14540));
                                        vec4 _20619 = _14493;
                                        _20619.x = _14496.x;
                                        _20619.y = _14496.y;
                                        _20619.z = _14496.z;
                                        _14373 = _20619;
                                    }
                                }
                                _14367 = true;
                                _14368 = _14372 + (_14373.xyz * _14371);
                                break;
                            } while(false);
                            _14277 = _14368;
                        }
                        _14276 = vec4(_14277, _19737);
                        break;
                    } while(false);
                    vec3 _14800;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _14800 = _14276.xyz * _14276.w;
                            break;
                        }
                        _14800 = mix(_12131, _14276.xyz, vec3(_14276.w));
                        break;
                    } while(false);
                    float _12294 = 1.0 - clamp(dot(_12184, _12155), 0.0, 1.0);
                    float _12295 = _12294 * _12294;
                    float _12133;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _12133 = 1.0;
                    }
                    else
                    {
                        _12133 = _5575.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _12295) * _12295) * _12294), SceneWater_1.gWaterParams.y);
                    }
                    _5576 = max(_14800 - vec3(1.0), vec3(0.0)) * _12133;
                    vec3 _14856 = clamp(_14800, vec3(0.0), vec3(1.0));
                    vec3 _14824 = _14856 * 12.9200000762939453125;
                    vec3 _14828 = (pow(_14856, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _14818;
                    if (_14856.x <= 0.003130800090730190277099609375)
                    {
                        _14818 = _14824.x;
                    }
                    else
                    {
                        _14818 = _14828.x;
                    }
                    float _14819;
                    if (_14856.y <= 0.003130800090730190277099609375)
                    {
                        _14819 = _14824.y;
                    }
                    else
                    {
                        _14819 = _14828.y;
                    }
                    float _14820;
                    if (_14856.z <= 0.003130800090730190277099609375)
                    {
                        _14820 = _14824.z;
                    }
                    else
                    {
                        _14820 = _14828.z;
                    }
                    _5575 = vec4(vec3(_14818, _14819, _14820), _12133);
                }
            }
        }
        break;
    } while(false);
    if (lit)
    {
        _5567 = _203;
    }
    else
    {
        _5567 = vDiffuse;
    }
    vec4 _14857;
    if (STAGES > 0)
    {
        int _14897 = S0_COLOR_ARG1 & 15;
        vec4 _14894;
        if (_14897 == 0)
        {
            _14894 = _5567;
        }
        else
        {
            if (_14897 == 2)
            {
                _14894 = _6099;
            }
            else
            {
                if (_14897 == 3)
                {
                    _14894 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14894 = _5567;
                }
            }
        }
        int _14914 = S0_COLOR_ARG2 & 15;
        vec4 _14911;
        if (_14914 == 0)
        {
            _14911 = _5567;
        }
        else
        {
            if (_14914 == 2)
            {
                _14911 = _6099;
            }
            else
            {
                if (_14914 == 3)
                {
                    _14911 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14911 = _5567;
                }
            }
        }
        vec4 _14928;
        if (S0_COLOR_OP == 2)
        {
            _14928 = _14894;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _14928 = _14911;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _14928 = _14894 * _14911;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _14928 = (_14894 * _14911) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _14928 = _14894 + _14911;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _14928 = mix(_14911, _14894, vec4(_6099.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _14928 = mix(_14911, _14894, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _14928 = mix(_14911, _14894, vec4(_5567.w));
                                    }
                                    else
                                    {
                                        _14928 = _5567;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _14980 = S0_ALPHA_ARG1 & 15;
        vec4 _14977;
        if (_14980 == 0)
        {
            _14977 = _5567;
        }
        else
        {
            if (_14980 == 2)
            {
                _14977 = _6099;
            }
            else
            {
                if (_14980 == 3)
                {
                    _14977 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14977 = _5567;
                }
            }
        }
        int _14997 = S0_ALPHA_ARG2 & 15;
        vec4 _14994;
        if (_14997 == 0)
        {
            _14994 = _5567;
        }
        else
        {
            if (_14997 == 2)
            {
                _14994 = _6099;
            }
            else
            {
                if (_14997 == 3)
                {
                    _14994 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _14994 = _5567;
                }
            }
        }
        vec4 _15011;
        if (S0_ALPHA_OP == 2)
        {
            _15011 = _14977;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _15011 = _14994;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _15011 = _14977 * _14994;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _15011 = (_14977 * _14994) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _15011 = _14977 + _14994;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _15011 = mix(_14994, _14977, vec4(_6099.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _15011 = mix(_14994, _14977, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _15011 = mix(_14994, _14977, vec4(_5567.w));
                                    }
                                    else
                                    {
                                        _15011 = _5567;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14857 = vec4(_14928.xyz, _15011.w);
    }
    else
    {
        _14857 = _5567;
    }
    if (STAGES > 1)
    {
        int _15074 = S1_COLOR_ARG1 & 15;
        vec4 _15071;
        if (_15074 == 0)
        {
            _15071 = _5567;
        }
        else
        {
            if (_15074 == 2)
            {
                _15071 = _5573;
            }
            else
            {
                if (_15074 == 3)
                {
                    _15071 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15071 = _14857;
                }
            }
        }
        int _15091 = S1_COLOR_ARG2 & 15;
        vec4 _15088;
        if (_15091 == 0)
        {
            _15088 = _5567;
        }
        else
        {
            if (_15091 == 2)
            {
                _15088 = _5573;
            }
            else
            {
                if (_15091 == 3)
                {
                    _15088 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15088 = _14857;
                }
            }
        }
        vec4 _15105;
        if (S1_COLOR_OP == 2)
        {
            _15105 = _15071;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _15105 = _15088;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _15105 = _15071 * _15088;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _15105 = (_15071 * _15088) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _15105 = _15071 + _15088;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _15105 = mix(_15088, _15071, vec4(_5573.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _15105 = mix(_15088, _15071, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _15105 = mix(_15088, _15071, vec4(_14857.w));
                                    }
                                    else
                                    {
                                        _15105 = _14857;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15157 = S1_ALPHA_ARG1 & 15;
        vec4 _15154;
        if (_15157 == 0)
        {
            _15154 = _5567;
        }
        else
        {
            if (_15157 == 2)
            {
                _15154 = _5573;
            }
            else
            {
                if (_15157 == 3)
                {
                    _15154 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15154 = _14857;
                }
            }
        }
        int _15174 = S1_ALPHA_ARG2 & 15;
        vec4 _15171;
        if (_15174 == 0)
        {
            _15171 = _5567;
        }
        else
        {
            if (_15174 == 2)
            {
                _15171 = _5573;
            }
            else
            {
                if (_15174 == 3)
                {
                    _15171 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15171 = _14857;
                }
            }
        }
        vec4 _15188;
        if (S1_ALPHA_OP == 2)
        {
            _15188 = _15154;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _15188 = _15171;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _15188 = _15154 * _15171;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _15188 = (_15154 * _15171) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _15188 = _15154 + _15171;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _15188 = mix(_15171, _15154, vec4(_5573.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _15188 = mix(_15171, _15154, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _15188 = mix(_15171, _15154, vec4(_14857.w));
                                    }
                                    else
                                    {
                                        _15188 = _14857;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14857 = vec4(_15105.xyz, _15188.w);
    }
    if (STAGES > 2)
    {
        int _15251 = S2_COLOR_ARG1 & 15;
        vec4 _15248;
        if (_15251 == 0)
        {
            _15248 = _5567;
        }
        else
        {
            if (_15251 == 2)
            {
                _15248 = _5574;
            }
            else
            {
                if (_15251 == 3)
                {
                    _15248 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15248 = _14857;
                }
            }
        }
        int _15268 = S2_COLOR_ARG2 & 15;
        vec4 _15265;
        if (_15268 == 0)
        {
            _15265 = _5567;
        }
        else
        {
            if (_15268 == 2)
            {
                _15265 = _5574;
            }
            else
            {
                if (_15268 == 3)
                {
                    _15265 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15265 = _14857;
                }
            }
        }
        vec4 _15282;
        if (S2_COLOR_OP == 2)
        {
            _15282 = _15248;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _15282 = _15265;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _15282 = _15248 * _15265;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _15282 = (_15248 * _15265) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _15282 = _15248 + _15265;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _15282 = mix(_15265, _15248, vec4(_5574.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _15282 = mix(_15265, _15248, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _15282 = mix(_15265, _15248, vec4(_14857.w));
                                    }
                                    else
                                    {
                                        _15282 = _14857;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15334 = S2_ALPHA_ARG1 & 15;
        vec4 _15331;
        if (_15334 == 0)
        {
            _15331 = _5567;
        }
        else
        {
            if (_15334 == 2)
            {
                _15331 = _5574;
            }
            else
            {
                if (_15334 == 3)
                {
                    _15331 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15331 = _14857;
                }
            }
        }
        int _15351 = S2_ALPHA_ARG2 & 15;
        vec4 _15348;
        if (_15351 == 0)
        {
            _15348 = _5567;
        }
        else
        {
            if (_15351 == 2)
            {
                _15348 = _5574;
            }
            else
            {
                if (_15351 == 3)
                {
                    _15348 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15348 = _14857;
                }
            }
        }
        vec4 _15365;
        if (S2_ALPHA_OP == 2)
        {
            _15365 = _15331;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _15365 = _15348;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _15365 = _15331 * _15348;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _15365 = (_15331 * _15348) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _15365 = _15331 + _15348;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _15365 = mix(_15348, _15331, vec4(_5574.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _15365 = mix(_15348, _15331, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _15365 = mix(_15348, _15331, vec4(_14857.w));
                                    }
                                    else
                                    {
                                        _15365 = _14857;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14857 = vec4(_15282.xyz, _15365.w);
    }
    if (STAGES > 3)
    {
        int _15428 = S3_COLOR_ARG1 & 15;
        vec4 _15425;
        if (_15428 == 0)
        {
            _15425 = _5567;
        }
        else
        {
            if (_15428 == 2)
            {
                _15425 = _5575;
            }
            else
            {
                if (_15428 == 3)
                {
                    _15425 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15425 = _14857;
                }
            }
        }
        int _15445 = S3_COLOR_ARG2 & 15;
        vec4 _15442;
        if (_15445 == 0)
        {
            _15442 = _5567;
        }
        else
        {
            if (_15445 == 2)
            {
                _15442 = _5575;
            }
            else
            {
                if (_15445 == 3)
                {
                    _15442 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15442 = _14857;
                }
            }
        }
        vec4 _15459;
        if (S3_COLOR_OP == 2)
        {
            _15459 = _15425;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _15459 = _15442;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _15459 = _15425 * _15442;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _15459 = (_15425 * _15442) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _15459 = _15425 + _15442;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _15459 = mix(_15442, _15425, vec4(_5575.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _15459 = mix(_15442, _15425, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _15459 = mix(_15442, _15425, vec4(_14857.w));
                                    }
                                    else
                                    {
                                        _15459 = _14857;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _15511 = S3_ALPHA_ARG1 & 15;
        vec4 _15508;
        if (_15511 == 0)
        {
            _15508 = _5567;
        }
        else
        {
            if (_15511 == 2)
            {
                _15508 = _5575;
            }
            else
            {
                if (_15511 == 3)
                {
                    _15508 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15508 = _14857;
                }
            }
        }
        int _15528 = S3_ALPHA_ARG2 & 15;
        vec4 _15525;
        if (_15528 == 0)
        {
            _15525 = _5567;
        }
        else
        {
            if (_15528 == 2)
            {
                _15525 = _5575;
            }
            else
            {
                if (_15528 == 3)
                {
                    _15525 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _15525 = _14857;
                }
            }
        }
        vec4 _15542;
        if (S3_ALPHA_OP == 2)
        {
            _15542 = _15508;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _15542 = _15525;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _15542 = _15508 * _15525;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _15542 = (_15508 * _15525) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _15542 = _15508 + _15525;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _15542 = mix(_15525, _15508, vec4(_5575.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _15542 = mix(_15525, _15508, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _15542 = mix(_15525, _15508, vec4(_14857.w));
                                    }
                                    else
                                    {
                                        _15542 = _14857;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _14857 = vec4(_15459.xyz, _15542.w);
    }
    vec4 _20410 = _14857;
    vec4 _20411 = _14857;
    vec4 _20412 = _14857;
    vec3 _20413 = _5576;
    if (lit)
    {
        vec4 _5788 = vec4(0.0, 0.0, 0.0, _5519);
        vec4 _15591;
        if (STAGES > 0)
        {
            int _15631 = S0_COLOR_ARG1 & 15;
            vec4 _15628;
            if (_15631 == 0)
            {
                _15628 = _5788;
            }
            else
            {
                if (_15631 == 2)
                {
                    _15628 = _6099;
                }
                else
                {
                    if (_15631 == 3)
                    {
                        _15628 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15628 = _5788;
                    }
                }
            }
            int _15648 = S0_COLOR_ARG2 & 15;
            vec4 _15645;
            if (_15648 == 0)
            {
                _15645 = _5788;
            }
            else
            {
                if (_15648 == 2)
                {
                    _15645 = _6099;
                }
                else
                {
                    if (_15648 == 3)
                    {
                        _15645 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15645 = _5788;
                    }
                }
            }
            vec4 _15662;
            if (S0_COLOR_OP == 2)
            {
                _15662 = _15628;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _15662 = _15645;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _15662 = _15628 * _15645;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _15662 = (_15628 * _15645) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _15662 = _15628 + _15645;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _15662 = mix(_15645, _15628, vec4(_6099.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _15662 = mix(_15645, _15628, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _15662 = mix(_15645, _15628, vec4(_5519));
                                        }
                                        else
                                        {
                                            _15662 = _5788;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15714 = S0_ALPHA_ARG1 & 15;
            vec4 _15711;
            if (_15714 == 0)
            {
                _15711 = _5788;
            }
            else
            {
                if (_15714 == 2)
                {
                    _15711 = _6099;
                }
                else
                {
                    if (_15714 == 3)
                    {
                        _15711 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15711 = _5788;
                    }
                }
            }
            int _15731 = S0_ALPHA_ARG2 & 15;
            vec4 _15728;
            if (_15731 == 0)
            {
                _15728 = _5788;
            }
            else
            {
                if (_15731 == 2)
                {
                    _15728 = _6099;
                }
                else
                {
                    if (_15731 == 3)
                    {
                        _15728 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15728 = _5788;
                    }
                }
            }
            vec4 _15745;
            if (S0_ALPHA_OP == 2)
            {
                _15745 = _15711;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _15745 = _15728;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _15745 = _15711 * _15728;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _15745 = (_15711 * _15728) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _15745 = _15711 + _15728;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _15745 = mix(_15728, _15711, vec4(_6099.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _15745 = mix(_15728, _15711, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _15745 = mix(_15728, _15711, vec4(_5519));
                                        }
                                        else
                                        {
                                            _15745 = _5788;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15591 = vec4(_15662.xyz, _15745.w);
        }
        else
        {
            _15591 = _5788;
        }
        if (STAGES > 1)
        {
            int _15808 = S1_COLOR_ARG1 & 15;
            vec4 _15805;
            if (_15808 == 0)
            {
                _15805 = _5788;
            }
            else
            {
                if (_15808 == 2)
                {
                    _15805 = _5573;
                }
                else
                {
                    if (_15808 == 3)
                    {
                        _15805 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15805 = _15591;
                    }
                }
            }
            int _15825 = S1_COLOR_ARG2 & 15;
            vec4 _15822;
            if (_15825 == 0)
            {
                _15822 = _5788;
            }
            else
            {
                if (_15825 == 2)
                {
                    _15822 = _5573;
                }
                else
                {
                    if (_15825 == 3)
                    {
                        _15822 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15822 = _15591;
                    }
                }
            }
            vec4 _15839;
            if (S1_COLOR_OP == 2)
            {
                _15839 = _15805;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _15839 = _15822;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _15839 = _15805 * _15822;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _15839 = (_15805 * _15822) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _15839 = _15805 + _15822;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _15839 = mix(_15822, _15805, vec4(_5573.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _15839 = mix(_15822, _15805, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _15839 = mix(_15822, _15805, vec4(_15591.w));
                                        }
                                        else
                                        {
                                            _15839 = _15591;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15891 = S1_ALPHA_ARG1 & 15;
            vec4 _15888;
            if (_15891 == 0)
            {
                _15888 = _5788;
            }
            else
            {
                if (_15891 == 2)
                {
                    _15888 = _5573;
                }
                else
                {
                    if (_15891 == 3)
                    {
                        _15888 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15888 = _15591;
                    }
                }
            }
            int _15908 = S1_ALPHA_ARG2 & 15;
            vec4 _15905;
            if (_15908 == 0)
            {
                _15905 = _5788;
            }
            else
            {
                if (_15908 == 2)
                {
                    _15905 = _5573;
                }
                else
                {
                    if (_15908 == 3)
                    {
                        _15905 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15905 = _15591;
                    }
                }
            }
            vec4 _15922;
            if (S1_ALPHA_OP == 2)
            {
                _15922 = _15888;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _15922 = _15905;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _15922 = _15888 * _15905;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _15922 = (_15888 * _15905) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _15922 = _15888 + _15905;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _15922 = mix(_15905, _15888, vec4(_5573.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _15922 = mix(_15905, _15888, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _15922 = mix(_15905, _15888, vec4(_15591.w));
                                        }
                                        else
                                        {
                                            _15922 = _15591;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15591 = vec4(_15839.xyz, _15922.w);
        }
        if (STAGES > 2)
        {
            int _15985 = S2_COLOR_ARG1 & 15;
            vec4 _15982;
            if (_15985 == 0)
            {
                _15982 = _5788;
            }
            else
            {
                if (_15985 == 2)
                {
                    _15982 = _5574;
                }
                else
                {
                    if (_15985 == 3)
                    {
                        _15982 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15982 = _15591;
                    }
                }
            }
            int _16002 = S2_COLOR_ARG2 & 15;
            vec4 _15999;
            if (_16002 == 0)
            {
                _15999 = _5788;
            }
            else
            {
                if (_16002 == 2)
                {
                    _15999 = _5574;
                }
                else
                {
                    if (_16002 == 3)
                    {
                        _15999 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15999 = _15591;
                    }
                }
            }
            vec4 _16016;
            if (S2_COLOR_OP == 2)
            {
                _16016 = _15982;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _16016 = _15999;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _16016 = _15982 * _15999;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _16016 = (_15982 * _15999) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _16016 = _15982 + _15999;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _16016 = mix(_15999, _15982, vec4(_5574.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _16016 = mix(_15999, _15982, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _16016 = mix(_15999, _15982, vec4(_15591.w));
                                        }
                                        else
                                        {
                                            _16016 = _15591;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16068 = S2_ALPHA_ARG1 & 15;
            vec4 _16065;
            if (_16068 == 0)
            {
                _16065 = _5788;
            }
            else
            {
                if (_16068 == 2)
                {
                    _16065 = _5574;
                }
                else
                {
                    if (_16068 == 3)
                    {
                        _16065 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16065 = _15591;
                    }
                }
            }
            int _16085 = S2_ALPHA_ARG2 & 15;
            vec4 _16082;
            if (_16085 == 0)
            {
                _16082 = _5788;
            }
            else
            {
                if (_16085 == 2)
                {
                    _16082 = _5574;
                }
                else
                {
                    if (_16085 == 3)
                    {
                        _16082 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16082 = _15591;
                    }
                }
            }
            vec4 _16099;
            if (S2_ALPHA_OP == 2)
            {
                _16099 = _16065;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _16099 = _16082;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _16099 = _16065 * _16082;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _16099 = (_16065 * _16082) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _16099 = _16065 + _16082;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _16099 = mix(_16082, _16065, vec4(_5574.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _16099 = mix(_16082, _16065, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _16099 = mix(_16082, _16065, vec4(_15591.w));
                                        }
                                        else
                                        {
                                            _16099 = _15591;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15591 = vec4(_16016.xyz, _16099.w);
        }
        if (STAGES > 3)
        {
            int _16162 = S3_COLOR_ARG1 & 15;
            vec4 _16159;
            if (_16162 == 0)
            {
                _16159 = _5788;
            }
            else
            {
                if (_16162 == 2)
                {
                    _16159 = _5575;
                }
                else
                {
                    if (_16162 == 3)
                    {
                        _16159 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16159 = _15591;
                    }
                }
            }
            int _16179 = S3_COLOR_ARG2 & 15;
            vec4 _16176;
            if (_16179 == 0)
            {
                _16176 = _5788;
            }
            else
            {
                if (_16179 == 2)
                {
                    _16176 = _5575;
                }
                else
                {
                    if (_16179 == 3)
                    {
                        _16176 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16176 = _15591;
                    }
                }
            }
            vec4 _16193;
            if (S3_COLOR_OP == 2)
            {
                _16193 = _16159;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _16193 = _16176;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _16193 = _16159 * _16176;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _16193 = (_16159 * _16176) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _16193 = _16159 + _16176;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _16193 = mix(_16176, _16159, vec4(_5575.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _16193 = mix(_16176, _16159, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _16193 = mix(_16176, _16159, vec4(_15591.w));
                                        }
                                        else
                                        {
                                            _16193 = _15591;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16245 = S3_ALPHA_ARG1 & 15;
            vec4 _16242;
            if (_16245 == 0)
            {
                _16242 = _5788;
            }
            else
            {
                if (_16245 == 2)
                {
                    _16242 = _5575;
                }
                else
                {
                    if (_16245 == 3)
                    {
                        _16242 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16242 = _15591;
                    }
                }
            }
            int _16262 = S3_ALPHA_ARG2 & 15;
            vec4 _16259;
            if (_16262 == 0)
            {
                _16259 = _5788;
            }
            else
            {
                if (_16262 == 2)
                {
                    _16259 = _5575;
                }
                else
                {
                    if (_16262 == 3)
                    {
                        _16259 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16259 = _15591;
                    }
                }
            }
            vec4 _16276;
            if (S3_ALPHA_OP == 2)
            {
                _16276 = _16242;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _16276 = _16259;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _16276 = _16242 * _16259;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _16276 = (_16242 * _16259) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _16276 = _16242 + _16259;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _16276 = mix(_16259, _16242, vec4(_5575.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _16276 = mix(_16259, _16242, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _16276 = mix(_16259, _16242, vec4(_15591.w));
                                        }
                                        else
                                        {
                                            _16276 = _15591;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _15591 = vec4(_16193.xyz, _16276.w);
        }
        _20411 = _15591;
        vec4 _16326;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _16326 = vec4(clamp(_203.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _5519);
                break;
            }
            _16326 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _5519);
            break;
        } while(false);
        vec4 _16370;
        if (STAGES > 0)
        {
            int _16410 = S0_COLOR_ARG1 & 15;
            vec4 _16407;
            if (_16410 == 0)
            {
                _16407 = _16326;
            }
            else
            {
                if (_16410 == 2)
                {
                    _16407 = _6099;
                }
                else
                {
                    if (_16410 == 3)
                    {
                        _16407 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16407 = _16326;
                    }
                }
            }
            int _16427 = S0_COLOR_ARG2 & 15;
            vec4 _16424;
            if (_16427 == 0)
            {
                _16424 = _16326;
            }
            else
            {
                if (_16427 == 2)
                {
                    _16424 = _6099;
                }
                else
                {
                    if (_16427 == 3)
                    {
                        _16424 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16424 = _16326;
                    }
                }
            }
            vec4 _16441;
            if (S0_COLOR_OP == 2)
            {
                _16441 = _16407;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _16441 = _16424;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _16441 = _16407 * _16424;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _16441 = (_16407 * _16424) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _16441 = _16407 + _16424;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _16441 = mix(_16424, _16407, vec4(_6099.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _16441 = mix(_16424, _16407, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _16441 = mix(_16424, _16407, vec4(_16326.w));
                                        }
                                        else
                                        {
                                            _16441 = _16326;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16493 = S0_ALPHA_ARG1 & 15;
            vec4 _16490;
            if (_16493 == 0)
            {
                _16490 = _16326;
            }
            else
            {
                if (_16493 == 2)
                {
                    _16490 = _6099;
                }
                else
                {
                    if (_16493 == 3)
                    {
                        _16490 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16490 = _16326;
                    }
                }
            }
            int _16510 = S0_ALPHA_ARG2 & 15;
            vec4 _16507;
            if (_16510 == 0)
            {
                _16507 = _16326;
            }
            else
            {
                if (_16510 == 2)
                {
                    _16507 = _6099;
                }
                else
                {
                    if (_16510 == 3)
                    {
                        _16507 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16507 = _16326;
                    }
                }
            }
            vec4 _16524;
            if (S0_ALPHA_OP == 2)
            {
                _16524 = _16490;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _16524 = _16507;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _16524 = _16490 * _16507;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _16524 = (_16490 * _16507) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _16524 = _16490 + _16507;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _16524 = mix(_16507, _16490, vec4(_6099.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _16524 = mix(_16507, _16490, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _16524 = mix(_16507, _16490, vec4(_16326.w));
                                        }
                                        else
                                        {
                                            _16524 = _16326;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16370 = vec4(_16441.xyz, _16524.w);
        }
        else
        {
            _16370 = _16326;
        }
        if (STAGES > 1)
        {
            int _16587 = S1_COLOR_ARG1 & 15;
            vec4 _16584;
            if (_16587 == 0)
            {
                _16584 = _16326;
            }
            else
            {
                if (_16587 == 2)
                {
                    _16584 = _5573;
                }
                else
                {
                    if (_16587 == 3)
                    {
                        _16584 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16584 = _16370;
                    }
                }
            }
            int _16604 = S1_COLOR_ARG2 & 15;
            vec4 _16601;
            if (_16604 == 0)
            {
                _16601 = _16326;
            }
            else
            {
                if (_16604 == 2)
                {
                    _16601 = _5573;
                }
                else
                {
                    if (_16604 == 3)
                    {
                        _16601 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16601 = _16370;
                    }
                }
            }
            vec4 _16618;
            if (S1_COLOR_OP == 2)
            {
                _16618 = _16584;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _16618 = _16601;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _16618 = _16584 * _16601;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _16618 = (_16584 * _16601) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _16618 = _16584 + _16601;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _16618 = mix(_16601, _16584, vec4(_5573.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _16618 = mix(_16601, _16584, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _16618 = mix(_16601, _16584, vec4(_16370.w));
                                        }
                                        else
                                        {
                                            _16618 = _16370;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16670 = S1_ALPHA_ARG1 & 15;
            vec4 _16667;
            if (_16670 == 0)
            {
                _16667 = _16326;
            }
            else
            {
                if (_16670 == 2)
                {
                    _16667 = _5573;
                }
                else
                {
                    if (_16670 == 3)
                    {
                        _16667 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16667 = _16370;
                    }
                }
            }
            int _16687 = S1_ALPHA_ARG2 & 15;
            vec4 _16684;
            if (_16687 == 0)
            {
                _16684 = _16326;
            }
            else
            {
                if (_16687 == 2)
                {
                    _16684 = _5573;
                }
                else
                {
                    if (_16687 == 3)
                    {
                        _16684 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16684 = _16370;
                    }
                }
            }
            vec4 _16701;
            if (S1_ALPHA_OP == 2)
            {
                _16701 = _16667;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _16701 = _16684;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _16701 = _16667 * _16684;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _16701 = (_16667 * _16684) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _16701 = _16667 + _16684;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _16701 = mix(_16684, _16667, vec4(_5573.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _16701 = mix(_16684, _16667, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _16701 = mix(_16684, _16667, vec4(_16370.w));
                                        }
                                        else
                                        {
                                            _16701 = _16370;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16370 = vec4(_16618.xyz, _16701.w);
        }
        if (STAGES > 2)
        {
            int _16764 = S2_COLOR_ARG1 & 15;
            vec4 _16761;
            if (_16764 == 0)
            {
                _16761 = _16326;
            }
            else
            {
                if (_16764 == 2)
                {
                    _16761 = _5574;
                }
                else
                {
                    if (_16764 == 3)
                    {
                        _16761 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16761 = _16370;
                    }
                }
            }
            int _16781 = S2_COLOR_ARG2 & 15;
            vec4 _16778;
            if (_16781 == 0)
            {
                _16778 = _16326;
            }
            else
            {
                if (_16781 == 2)
                {
                    _16778 = _5574;
                }
                else
                {
                    if (_16781 == 3)
                    {
                        _16778 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16778 = _16370;
                    }
                }
            }
            vec4 _16795;
            if (S2_COLOR_OP == 2)
            {
                _16795 = _16761;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _16795 = _16778;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _16795 = _16761 * _16778;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _16795 = (_16761 * _16778) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _16795 = _16761 + _16778;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _16795 = mix(_16778, _16761, vec4(_5574.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _16795 = mix(_16778, _16761, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _16795 = mix(_16778, _16761, vec4(_16370.w));
                                        }
                                        else
                                        {
                                            _16795 = _16370;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _16847 = S2_ALPHA_ARG1 & 15;
            vec4 _16844;
            if (_16847 == 0)
            {
                _16844 = _16326;
            }
            else
            {
                if (_16847 == 2)
                {
                    _16844 = _5574;
                }
                else
                {
                    if (_16847 == 3)
                    {
                        _16844 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16844 = _16370;
                    }
                }
            }
            int _16864 = S2_ALPHA_ARG2 & 15;
            vec4 _16861;
            if (_16864 == 0)
            {
                _16861 = _16326;
            }
            else
            {
                if (_16864 == 2)
                {
                    _16861 = _5574;
                }
                else
                {
                    if (_16864 == 3)
                    {
                        _16861 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16861 = _16370;
                    }
                }
            }
            vec4 _16878;
            if (S2_ALPHA_OP == 2)
            {
                _16878 = _16844;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _16878 = _16861;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _16878 = _16844 * _16861;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _16878 = (_16844 * _16861) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _16878 = _16844 + _16861;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _16878 = mix(_16861, _16844, vec4(_5574.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _16878 = mix(_16861, _16844, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _16878 = mix(_16861, _16844, vec4(_16370.w));
                                        }
                                        else
                                        {
                                            _16878 = _16370;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16370 = vec4(_16795.xyz, _16878.w);
        }
        if (STAGES > 3)
        {
            int _16941 = S3_COLOR_ARG1 & 15;
            vec4 _16938;
            if (_16941 == 0)
            {
                _16938 = _16326;
            }
            else
            {
                if (_16941 == 2)
                {
                    _16938 = _5575;
                }
                else
                {
                    if (_16941 == 3)
                    {
                        _16938 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16938 = _16370;
                    }
                }
            }
            int _16958 = S3_COLOR_ARG2 & 15;
            vec4 _16955;
            if (_16958 == 0)
            {
                _16955 = _16326;
            }
            else
            {
                if (_16958 == 2)
                {
                    _16955 = _5575;
                }
                else
                {
                    if (_16958 == 3)
                    {
                        _16955 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _16955 = _16370;
                    }
                }
            }
            vec4 _16972;
            if (S3_COLOR_OP == 2)
            {
                _16972 = _16938;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _16972 = _16955;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _16972 = _16938 * _16955;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _16972 = (_16938 * _16955) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _16972 = _16938 + _16955;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _16972 = mix(_16955, _16938, vec4(_5575.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _16972 = mix(_16955, _16938, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _16972 = mix(_16955, _16938, vec4(_16370.w));
                                        }
                                        else
                                        {
                                            _16972 = _16370;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _17024 = S3_ALPHA_ARG1 & 15;
            vec4 _17021;
            if (_17024 == 0)
            {
                _17021 = _16326;
            }
            else
            {
                if (_17024 == 2)
                {
                    _17021 = _5575;
                }
                else
                {
                    if (_17024 == 3)
                    {
                        _17021 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _17021 = _16370;
                    }
                }
            }
            int _17041 = S3_ALPHA_ARG2 & 15;
            vec4 _17038;
            if (_17041 == 0)
            {
                _17038 = _16326;
            }
            else
            {
                if (_17041 == 2)
                {
                    _17038 = _5575;
                }
                else
                {
                    if (_17041 == 3)
                    {
                        _17038 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _17038 = _16370;
                    }
                }
            }
            vec4 _17055;
            if (S3_ALPHA_OP == 2)
            {
                _17055 = _17021;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _17055 = _17038;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _17055 = _17021 * _17038;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _17055 = (_17021 * _17038) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _17055 = _17021 + _17038;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _17055 = mix(_17038, _17021, vec4(_5575.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _17055 = mix(_17038, _17021, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _17055 = mix(_17038, _17021, vec4(_16370.w));
                                        }
                                        else
                                        {
                                            _17055 = _16370;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _16370 = vec4(_16972.xyz, _17055.w);
        }
        _20412 = _16370;
    }
    if (ALPHA_TEST != 0)
    {
        if (_20410.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _20419 = _20410;
    vec4 _20420 = _20411;
    vec4 _20421 = _20412;
    vec3 _20422 = _20413;
    vec4 _17105;
    do
    {
        float _17265;
        if (vView.w != 0.0)
        {
            _17265 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        else
        {
            _17265 = 1.0;
        }
        if ((SceneObject_1.gObjectFlags.x & 8) != 0)
        {
            vec3 _17290 = clamp(_20419.xyz, vec3(0.0), vec3(1.0));
            vec3 _17128 = _17290 * clamp(_20419.w, 0.0, 1.0);
            vec3 _17296 = abs(_17128);
            vec3 _17298 = _17296 * vec3(0.077399380505084991455078125);
            vec3 _17303 = pow((_17296 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17291;
            if (_17296.x <= 0.040449999272823333740234375)
            {
                _17291 = _17298.x;
            }
            else
            {
                _17291 = _17303.x;
            }
            float _17292;
            if (_17296.y <= 0.040449999272823333740234375)
            {
                _17292 = _17298.y;
            }
            else
            {
                _17292 = _17303.y;
            }
            float _17293;
            if (_17296.z <= 0.040449999272823333740234375)
            {
                _17293 = _17298.z;
            }
            else
            {
                _17293 = _17303.z;
            }
            vec3 _17338 = abs(_17290);
            vec3 _17340 = _17338 * vec3(0.077399380505084991455078125);
            vec3 _17345 = pow((_17338 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17333;
            if (_17338.x <= 0.040449999272823333740234375)
            {
                _17333 = _17340.x;
            }
            else
            {
                _17333 = _17345.x;
            }
            float _17334;
            if (_17338.y <= 0.040449999272823333740234375)
            {
                _17334 = _17340.y;
            }
            else
            {
                _17334 = _17345.y;
            }
            float _17335;
            if (_17338.z <= 0.040449999272823333740234375)
            {
                _17335 = _17340.z;
            }
            else
            {
                _17335 = _17345.z;
            }
            _17105 = vec4(min((vec3(ivec3(sign(_17128))) * vec3(_17291, _17292, _17293)) * SceneLights_1.gLateParams.x, vec3(ivec3(sign(_17290))) * vec3(_17333, _17334, _17335)) * _17265, 1.0);
            break;
        }
        vec3 _17377 = clamp(_20419.xyz, vec3(0.0), vec3(1.0));
        vec3 _17383 = abs(_17377);
        vec3 _17385 = _17383 * vec3(0.077399380505084991455078125);
        vec3 _17390 = pow((_17383 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _17378;
        if (_17383.x <= 0.040449999272823333740234375)
        {
            _17378 = _17385.x;
        }
        else
        {
            _17378 = _17390.x;
        }
        float _17379;
        if (_17383.y <= 0.040449999272823333740234375)
        {
            _17379 = _17385.y;
        }
        else
        {
            _17379 = _17390.y;
        }
        float _17380;
        if (_17383.z <= 0.040449999272823333740234375)
        {
            _17380 = _17385.z;
        }
        else
        {
            _17380 = _17390.z;
        }
        vec3 _17419 = vec3(ivec3(sign(_17377))) * vec3(_17378, _17379, _17380);
        vec3 _17106;
        vec3 _17107;
        if ((SceneObject_1.gObjectFlags.x & 2) != 0)
        {
            vec3 _17422 = clamp(_20420.xyz, vec3(0.0), vec3(1.0));
            vec3 _17428 = abs(_17422);
            vec3 _17430 = _17428 * vec3(0.077399380505084991455078125);
            vec3 _17435 = pow((_17428 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17423;
            if (_17428.x <= 0.040449999272823333740234375)
            {
                _17423 = _17430.x;
            }
            else
            {
                _17423 = _17435.x;
            }
            float _17424;
            if (_17428.y <= 0.040449999272823333740234375)
            {
                _17424 = _17430.y;
            }
            else
            {
                _17424 = _17435.y;
            }
            float _17425;
            if (_17428.z <= 0.040449999272823333740234375)
            {
                _17425 = _17430.z;
            }
            else
            {
                _17425 = _17435.z;
            }
            vec3 _17464 = vec3(ivec3(sign(_17422))) * vec3(_17423, _17424, _17425);
            vec3 _17157 = normalize(-vView.xyz);
            float _17161 = clamp(SceneMaterial_1.gMatParams.x, 1.0, 256.0);
            vec3 _17108 = vec3(0.0);
            vec3 _17109 = vec3(0.0);
            float _17110 = 1.0;
            int _17111 = 0;
            vec3 _17467 = clamp(_20421.xyz, vec3(0.0), vec3(1.0));
            vec3 _17473 = abs(_17467);
            vec3 _17475 = _17473 * vec3(0.077399380505084991455078125);
            vec3 _17480 = pow((_17473 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
            float _17468;
            if (_17473.x <= 0.040449999272823333740234375)
            {
                _17468 = _17475.x;
            }
            else
            {
                _17468 = _17480.x;
            }
            float _17469;
            if (_17473.y <= 0.040449999272823333740234375)
            {
                _17469 = _17475.y;
            }
            else
            {
                _17469 = _17480.y;
            }
            float _17470;
            if (_17473.z <= 0.040449999272823333740234375)
            {
                _17470 = _17475.z;
            }
            else
            {
                _17470 = _17480.z;
            }
            vec3 _17509 = vec3(ivec3(sign(_17467))) * vec3(_17468, _17469, _17470);
            float _17112;
            float _17524;
            bool _17528;
            float _17529;
            float _17679;
            bool _17680;
            float _17709;
            bool _17722;
            bool _17724;
            float _17725;
            float _17817;
            bool _17836;
            int _17837;
            float _17838;
            float _17923;
            bool _17924;
            float _17968;
            bool _17969;
            float _17998;
            bool _18039;
            int _18040;
            float _18041;
            float _18126;
            bool _18127;
            float _18171;
            bool _18172;
            float _18201;
            float _18243;
            float _18260;
            bool _18261;
            float _18361;
            float _18383;
            float _18405;
            float _18427;
            float _18449;
            vec4 _18470;
            vec4 _18471;
            vec4 _18472;
            vec4 _18473;
            float _18672;
            float _18746;
            float _18768;
            float _18790;
            float _18807;
            bool _18808;
            float _18908;
            float _18930;
            float _18952;
            float _18974;
            float _18996;
            vec4 _19017;
            vec4 _19018;
            vec4 _19019;
            vec4 _19020;
            float _19219;
            float _19293;
            float _19315;
            float _19337;
            float _19338;
            vec3 _19339;
            vec2 _19555;
            float _19556;
            int _19557;
            float _19558;
            float _19559;
            vec2 _19582;
            float _19583;
            int _19584;
            float _19585;
            float _19586;
            vec4 _20432;
            float _20433;
            float _20434;
            vec4 _20453;
            float _20454;
            float _20455;
            for (;;)
            {
                if (!(_17111 < 10))
                {
                    break;
                }
                if (_17111 >= SceneLights_1.gObjectLightCount.x)
                {
                    break;
                }
                if (SceneLights_1.gObjectLights.data[_17111].shadow.x > 0.5)
                {
                    do
                    {
                        int _17537 = int(SceneLights_1.gObjectLights.data[_17111].shadow.x + 0.5) - 1;
                        if (SceneLights_1.gObjectLights.data[_17111].shadow.y <= 0.0)
                        {
                            _17524 = 1.0;
                            break;
                        }
                        float _17527 = 0.0;
                        if (_17537 == 16)
                        {
                            _17721 = false;
                            do
                            {
                                int _17733 = int(DeferredShadows_1.gCascadeParams.x + 0.5);
                                _17527 = 0.0;
                                int _17723 = 0;
                                for (;;)
                                {
                                    bool _17741_ladder_break = false;
                                    do
                                    {
                                        if (!(_17723 < 4))
                                        {
                                            _17741_ladder_break = true;
                                            break;
                                        }
                                        if (_17723 >= _17733)
                                        {
                                            _17741_ladder_break = true;
                                            break;
                                        }
                                        if (DeferredShadows_1.gCascadeParams.w > 0.5)
                                        {
                                            _17817 = length(vView.xyz - DeferredShadows_1.gCascadeCenter.data[_17723].xyz);
                                        }
                                        else
                                        {
                                            _17817 = vView.z;
                                        }
                                        if (_17817 > DeferredShadows_1.gCascadeSplit[_17723])
                                        {
                                            _17724 = true;
                                        }
                                        else
                                        {
                                            int _17845 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                            do
                                            {
                                                if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                {
                                                    _17924 = true;
                                                }
                                                else
                                                {
                                                    _17924 = DeferredShadows_1.gCascadeTexel[_17723] <= 0.0;
                                                }
                                                if (_17924)
                                                {
                                                    _17923 = 1.0;
                                                    break;
                                                }
                                                _17923 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_17723]);
                                                break;
                                            } while(false);
                                            if (_17845 >= 3)
                                            {
                                                _17836 = _17845 <= 5;
                                            }
                                            else
                                            {
                                                _17836 = false;
                                            }
                                            if (_17836)
                                            {
                                                _17837 = clamp(int(floor((((float(3 + (2 * (_17845 - 3))) * _17923) - 1.0) * 0.5) + 0.5)), 1, _17845 + (-2)) + 2;
                                                _17838 = 1.0;
                                            }
                                            else
                                            {
                                                _17837 = _17845;
                                                _17838 = _17923;
                                            }
                                            do
                                            {
                                                if (_17837 == 1)
                                                {
                                                    _17968 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                    break;
                                                }
                                                if (_17837 == 2)
                                                {
                                                    _17969 = true;
                                                }
                                                else
                                                {
                                                    _17969 = _17837 == 6;
                                                }
                                                if (_17969)
                                                {
                                                    _17968 = DeferredShadows_1.gCascadePcf.y;
                                                    break;
                                                }
                                                if (_17837 >= 3)
                                                {
                                                    _17969 = _17837 <= 5;
                                                }
                                                else
                                                {
                                                    _17969 = false;
                                                }
                                                if (_17969)
                                                {
                                                    _17968 = float(_17837 - 3) + 1.5;
                                                    break;
                                                }
                                                _17968 = 0.0;
                                                break;
                                            } while(false);
                                            float _17861 = _17838;
                                            float _17862 = _17968 * _17861;
                                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                            {
                                                _17998 = max(1.0, _17862);
                                            }
                                            else
                                            {
                                                _17998 = 1.0;
                                            }
                                            vec3 _17870 = vView.xyz + (_5483 * ((SceneLights_1.gObjectLights.data[_17111].shadow.z * _17998) * DeferredShadows_1.gCascadeTexel[_17723]));
                                            int _18012 = _17723 * 4;
                                            vec3 _18038 = (((DeferredShadows_1.gCascadeMatrix.data[_18012].xyz * _17870.x) + (DeferredShadows_1.gCascadeMatrix.data[_18012 + 1].xyz * _17870.y)) + (DeferredShadows_1.gCascadeMatrix.data[_18012 + 2].xyz * _17870.z)) + DeferredShadows_1.gCascadeMatrix.data[_18012 + 3].xyz;
                                            float _17876 = (_17862 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                            float _17877 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                            float _17879 = 1.0 - _17877;
                                            float _17882 = _18038.z;
                                            _20432 = vec4(_17877, _17877, _17879, _17879);
                                            _20433 = float(_17723);
                                            _20434 = _17882;
                                            _19555 = _18038.xy;
                                            _19556 = DeferredShadows_1.gCascadeParams.z * _17838;
                                            _19557 = _17837;
                                            _19558 = DeferredShadows_1.gCascadePcf.y;
                                            if (_17882 >= 1.0)
                                            {
                                                _17838 = 1.0;
                                            }
                                            else
                                            {
                                                _17838 = -1.0;
                                            }
                                            _19559 = _17838;
                                            float _17900 = _18038.x;
                                            if (_17900 < _17876)
                                            {
                                                _17836 = true;
                                            }
                                            else
                                            {
                                                _17836 = _18038.y < _17876;
                                            }
                                            if (_17836)
                                            {
                                                _17836 = true;
                                            }
                                            else
                                            {
                                                _17836 = _17900 > (1.0 - _17876);
                                            }
                                            if (_17836)
                                            {
                                                _17836 = true;
                                            }
                                            else
                                            {
                                                _17836 = _18038.y > (1.0 - _17876);
                                            }
                                            _17724 = !(!_17836);
                                        }
                                        if (_17724)
                                        {
                                            break;
                                        }
                                        _20453 = _20432;
                                        _20454 = _20433;
                                        _20455 = _20434;
                                        _19582 = _19555;
                                        _19583 = _19556;
                                        _19584 = _19557;
                                        _19585 = _19558;
                                        _19586 = _19559;
                                        if (_17723 > 0)
                                        {
                                            _17725 = DeferredShadows_1.gCascadeSplit[_17723 - 1];
                                        }
                                        else
                                        {
                                            _17725 = DeferredShadows_1.gCascadePcf.w;
                                        }
                                        float _17782 = (DeferredShadows_1.gCascadeSplit[_17723] - _17725) * DeferredShadows_1.gCascadeParams.y;
                                        if (_17782 > 0.0)
                                        {
                                            _17725 = clamp((_17817 - (DeferredShadows_1.gCascadeSplit[_17723] - _17782)) / _17782, 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _17725 = 0.0;
                                        }
                                        _17527 = _17725;
                                        if (_17725 > 0.0)
                                        {
                                            if ((_17723 + 1) >= _17733)
                                            {
                                                _19586 = 1.0;
                                            }
                                            else
                                            {
                                                int _17799 = _17723 + 1;
                                                int _18048 = int(DeferredShadows_1.gCascadePcf.x + 0.5);
                                                do
                                                {
                                                    if (DeferredShadows_1.gShadowFilter.z < 0.5)
                                                    {
                                                        _18127 = true;
                                                    }
                                                    else
                                                    {
                                                        _18127 = DeferredShadows_1.gCascadeTexel[_17799] <= 0.0;
                                                    }
                                                    if (_18127)
                                                    {
                                                        _18126 = 1.0;
                                                        break;
                                                    }
                                                    _18126 = min(1.0, DeferredShadows_1.gCascadeTexel.x / DeferredShadows_1.gCascadeTexel[_17799]);
                                                    break;
                                                } while(false);
                                                if (_18048 >= 3)
                                                {
                                                    _18039 = _18048 <= 5;
                                                }
                                                else
                                                {
                                                    _18039 = false;
                                                }
                                                if (_18039)
                                                {
                                                    _18040 = clamp(int(floor((((float(3 + (2 * (_18048 - 3))) * _18126) - 1.0) * 0.5) + 0.5)), 1, _18048 + (-2)) + 2;
                                                    _18041 = 1.0;
                                                }
                                                else
                                                {
                                                    _18040 = _18048;
                                                    _18041 = _18126;
                                                }
                                                do
                                                {
                                                    if (_18040 == 1)
                                                    {
                                                        _18171 = DeferredShadows_1.gCascadePcf.y * 0.5;
                                                        break;
                                                    }
                                                    if (_18040 == 2)
                                                    {
                                                        _18172 = true;
                                                    }
                                                    else
                                                    {
                                                        _18172 = _18040 == 6;
                                                    }
                                                    if (_18172)
                                                    {
                                                        _18171 = DeferredShadows_1.gCascadePcf.y;
                                                        break;
                                                    }
                                                    if (_18040 >= 3)
                                                    {
                                                        _18172 = _18040 <= 5;
                                                    }
                                                    else
                                                    {
                                                        _18172 = false;
                                                    }
                                                    if (_18172)
                                                    {
                                                        _18171 = float(_18040 - 3) + 1.5;
                                                        break;
                                                    }
                                                    _18171 = 0.0;
                                                    break;
                                                } while(false);
                                                float _18064 = _18041;
                                                float _18065 = _18171 * _18064;
                                                if (DeferredShadows_1.gShadowFilter.y > 0.5)
                                                {
                                                    _18201 = max(1.0, _18065);
                                                }
                                                else
                                                {
                                                    _18201 = 1.0;
                                                }
                                                vec3 _18073 = vView.xyz + (_5483 * ((SceneLights_1.gObjectLights.data[_17111].shadow.z * _18201) * DeferredShadows_1.gCascadeTexel[_17799]));
                                                int _18215 = _17799 * 4;
                                                vec3 _18241 = (((DeferredShadows_1.gCascadeMatrix.data[_18215].xyz * _18073.x) + (DeferredShadows_1.gCascadeMatrix.data[_18215 + 1].xyz * _18073.y)) + (DeferredShadows_1.gCascadeMatrix.data[_18215 + 2].xyz * _18073.z)) + DeferredShadows_1.gCascadeMatrix.data[_18215 + 3].xyz;
                                                float _18079 = (_18065 + 1.0) * DeferredShadows_1.gCascadeParams.z;
                                                float _18080 = DeferredShadows_1.gCascadeParams.z * 0.5;
                                                float _18082 = 1.0 - _18080;
                                                float _18085 = _18241.z;
                                                _20453 = vec4(_18080, _18080, _18082, _18082);
                                                _20454 = float(_17799);
                                                _20455 = _18085;
                                                _19582 = _18241.xy;
                                                _19583 = DeferredShadows_1.gCascadeParams.z * _18041;
                                                _19584 = _18040;
                                                _19585 = DeferredShadows_1.gCascadePcf.y;
                                                if (_18085 >= 1.0)
                                                {
                                                    _18041 = 1.0;
                                                }
                                                else
                                                {
                                                    _18041 = -1.0;
                                                }
                                                _19586 = _18041;
                                                float _18103 = _18241.x;
                                                if (_18103 < _18079)
                                                {
                                                    _18039 = true;
                                                }
                                                else
                                                {
                                                    _18039 = _18241.y < _18079;
                                                }
                                                if (_18039)
                                                {
                                                    _18039 = true;
                                                }
                                                else
                                                {
                                                    _18039 = _18103 > (1.0 - _18079);
                                                }
                                                if (_18039)
                                                {
                                                    _18039 = true;
                                                }
                                                else
                                                {
                                                    _18039 = _18241.y > (1.0 - _18079);
                                                }
                                                if (!(!_18039))
                                                {
                                                    _17527 = 0.0;
                                                }
                                            }
                                        }
                                        _17721 = true;
                                        _17722 = true;
                                        _17741_ladder_break = true;
                                        break;
                                    } while(false);
                                    if (_17741_ladder_break)
                                    {
                                        break;
                                    }
                                    _17723++;
                                    continue;
                                }
                                if (_17721)
                                {
                                    break;
                                }
                                _17721 = true;
                                _17722 = false;
                                break;
                            } while(false);
                            if (!_17722)
                            {
                                _17524 = 1.0;
                                break;
                            }
                        }
                        else
                        {
                            if (_17537 < 0)
                            {
                                _17528 = true;
                            }
                            else
                            {
                                _17528 = _17537 >= 16;
                            }
                            if (_17528)
                            {
                                _17524 = 1.0;
                                break;
                            }
                            int _17556 = int(DeferredShadows_1.gShadowParams.y + 0.5);
                            do
                            {
                                if (_17556 == 1)
                                {
                                    _17679 = DeferredShadows_1.gShadowParams.z * 0.5;
                                    break;
                                }
                                if (_17556 == 2)
                                {
                                    _17680 = true;
                                }
                                else
                                {
                                    _17680 = _17556 == 6;
                                }
                                if (_17680)
                                {
                                    _17679 = DeferredShadows_1.gShadowParams.z;
                                    break;
                                }
                                if (_17556 >= 3)
                                {
                                    _17680 = _17556 <= 5;
                                }
                                else
                                {
                                    _17680 = false;
                                }
                                if (_17680)
                                {
                                    _17679 = float(_17556 - 3) + 1.5;
                                    break;
                                }
                                _17679 = 0.0;
                                break;
                            } while(false);
                            if (DeferredShadows_1.gShadowFilter.y > 0.5)
                            {
                                _17709 = max(1.0, _17679);
                            }
                            else
                            {
                                _17709 = 1.0;
                            }
                            vec3 _17569 = vView.xyz + (_5483 * ((SceneLights_1.gObjectLights.data[_17111].shadow.z * _17709) * length(SceneLights_1.gObjectLights.data[_17111].position.xyz - vView.xyz)));
                            int _17570 = _17537 * 4;
                            vec4 _17592 = (((DeferredShadows_1.gShadowMatrix.data[_17570] * _17569.x) + (DeferredShadows_1.gShadowMatrix.data[_17570 + 1] * _17569.y)) + (DeferredShadows_1.gShadowMatrix.data[_17570 + 2] * _17569.z)) + DeferredShadows_1.gShadowMatrix.data[_17570 + 3];
                            float _17593 = _17592.w;
                            if (_17593 <= 0.0)
                            {
                                _17524 = 1.0;
                                break;
                            }
                            vec3 _17599 = _17592.xyz / vec3(_17593);
                            float _17604 = _17599.z;
                            if (_17604 >= 1.0)
                            {
                                _17528 = true;
                            }
                            else
                            {
                                _17528 = _17599.x < DeferredShadows_1.gShadowRect.data[_17537].x;
                            }
                            if (_17528)
                            {
                                _17528 = true;
                            }
                            else
                            {
                                _17528 = _17599.y < DeferredShadows_1.gShadowRect.data[_17537].y;
                            }
                            if (_17528)
                            {
                                _17528 = true;
                            }
                            else
                            {
                                _17528 = _17599.x > DeferredShadows_1.gShadowRect.data[_17537].z;
                            }
                            if (_17528)
                            {
                                _17528 = true;
                            }
                            else
                            {
                                _17528 = _17599.y > DeferredShadows_1.gShadowRect.data[_17537].w;
                            }
                            if (_17528)
                            {
                                _17524 = 1.0;
                                break;
                            }
                            float _17638 = DeferredShadows_1.gShadowParams.x * 0.5;
                            vec4 _17646 = vec4(DeferredShadows_1.gShadowRect.data[_17537].xy + vec2(_17638), DeferredShadows_1.gShadowRect.data[_17537].zw - vec2(_17638));
                            _20432 = _17646;
                            _20433 = -1.0;
                            _20434 = _17604;
                            vec2 _17649 = _17599.xy;
                            _19555 = _17649;
                            _19556 = DeferredShadows_1.gShadowParams.x;
                            _19557 = _17556;
                            _19558 = DeferredShadows_1.gShadowParams.z;
                            _19559 = -1.0;
                            _20453 = _17646;
                            _20454 = -1.0;
                            _20455 = _17604;
                            _19582 = _17649;
                            _19583 = DeferredShadows_1.gShadowParams.x;
                            _19584 = _17556;
                            _19585 = DeferredShadows_1.gShadowParams.z;
                            _19586 = -1.0;
                        }
                        do
                        {
                            if (_19559 >= 0.0)
                            {
                                _18243 = _19559;
                                break;
                            }
                            do
                            {
                                if (_19557 == 1)
                                {
                                    float _18270 = _19558 * _19556;
                                    float _18271 = _18270 * 0.5;
                                    float _18272 = _18270 * (-0.5);
                                    do
                                    {
                                        vec2 _18368 = clamp(_19555 + vec2(_18272), _20432.xy, _20432.zw);
                                        if (_20433 < 0.0)
                                        {
                                            _18361 = texture(tex8, vec3(_18368, _20434));
                                            break;
                                        }
                                        _18361 = texture(tex9, vec4(vec3(_18368, _20433), _20434));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18390 = clamp(_19555 + vec2(_18271, _18272), _20432.xy, _20432.zw);
                                        if (_20433 < 0.0)
                                        {
                                            _18383 = texture(tex8, vec3(_18390, _20434));
                                            break;
                                        }
                                        _18383 = texture(tex9, vec4(vec3(_18390, _20433), _20434));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18412 = clamp(_19555 + vec2(_18272, _18271), _20432.xy, _20432.zw);
                                        if (_20433 < 0.0)
                                        {
                                            _18405 = texture(tex8, vec3(_18412, _20434));
                                            break;
                                        }
                                        _18405 = texture(tex9, vec4(vec3(_18412, _20433), _20434));
                                        break;
                                    } while(false);
                                    do
                                    {
                                        vec2 _18434 = clamp(_19555 + vec2(_18271), _20432.xy, _20432.zw);
                                        if (_20433 < 0.0)
                                        {
                                            _18427 = texture(tex8, vec3(_18434, _20434));
                                            break;
                                        }
                                        _18427 = texture(tex9, vec4(vec3(_18434, _20433), _20434));
                                        break;
                                    } while(false);
                                    _18260 = (((_18361 + _18383) + _18405) + _18427) * 0.25;
                                    break;
                                }
                                if (_19557 == 2)
                                {
                                    int _18262 = -1;
                                    float _18263 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_18262 <= 1))
                                        {
                                            break;
                                        }
                                        int _18264 = -1;
                                        for (;;)
                                        {
                                            if (!(_18264 <= 1))
                                            {
                                                break;
                                            }
                                            do
                                            {
                                                vec2 _18456 = clamp(_19555 + (vec2(float(_18264), float(_18262)) * (_19558 * _19556)), _20432.xy, _20432.zw);
                                                if (_20433 < 0.0)
                                                {
                                                    _18449 = texture(tex8, vec3(_18456, _20434));
                                                    break;
                                                }
                                                _18449 = texture(tex9, vec4(vec3(_18456, _20433), _20434));
                                                break;
                                            } while(false);
                                            _18264++;
                                            _18263 += _18449;
                                            continue;
                                        }
                                        _18262++;
                                        continue;
                                    }
                                    _18260 = _18263 * 0.111111111938953399658203125;
                                    break;
                                }
                                if (_19557 >= 3)
                                {
                                    _18261 = _19557 <= 5;
                                }
                                else
                                {
                                    _18261 = false;
                                }
                                if (_18261)
                                {
                                    int _18343 = 3 + (2 * (_19557 - 3));
                                    vec2 _18482 = (_19555 / vec2(_19556)) + vec2(0.5);
                                    vec2 _18483 = floor(_18482);
                                    vec2 _18484 = _18482 - _18483;
                                    vec2 _18487 = (_18483 - vec2(0.5)) * _19556;
                                    float _18488 = _18484.x;
                                    if (_18343 == 3)
                                    {
                                        float _18603 = 2.0 * _18488;
                                        float _18604 = 3.0 - _18603;
                                        float _18605 = 1.0 + _18603;
                                        _18470 = vec4(_18604, _18605, 0.0, 0.0);
                                        _18471 = vec4(((2.0 - _18488) / _18604) - 1.0, (_18488 / _18605) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_18343 == 5)
                                        {
                                            float _18588 = 3.0 * _18488;
                                            float _18589 = 4.0 - _18588;
                                            float _18590 = 1.0 + _18588;
                                            _18470 = vec4(_18589, 7.0, _18590, 0.0);
                                            _18471 = vec4(((3.0 - (2.0 * _18488)) / _18589) - 2.0, (3.0 + _18488) * 0.14285714924335479736328125, (_18488 / _18590) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _18562 = 5.0 * _18488;
                                            float _18563 = _18562 - 6.0;
                                            float _18564 = 11.0 * _18488;
                                            float _18565 = _18564 - 28.0;
                                            float _18567 = (-17.0) - _18564;
                                            float _18569 = (-1.0) - _18562;
                                            _18470 = vec4(_18563, _18565, _18567, _18569);
                                            float _18571 = 4.0 * _18488;
                                            _18471 = vec4(((_18571 - 5.0) / _18563) - 3.0, ((_18571 - 16.0) / _18565) - 1.0, (((-5.0) - (7.0 * _18488)) / _18567) + 1.0, ((-_18488) / _18569) + 3.0);
                                        }
                                    }
                                    float _18490 = _18484.y;
                                    if (_18343 == 3)
                                    {
                                        float _18660 = 2.0 * _18490;
                                        float _18661 = 3.0 - _18660;
                                        float _18662 = 1.0 + _18660;
                                        _18472 = vec4(_18661, _18662, 0.0, 0.0);
                                        _18473 = vec4(((2.0 - _18490) / _18661) - 1.0, (_18490 / _18662) + 1.0, 0.0, 0.0);
                                    }
                                    else
                                    {
                                        if (_18343 == 5)
                                        {
                                            float _18645 = 3.0 * _18490;
                                            float _18646 = 4.0 - _18645;
                                            float _18647 = 1.0 + _18645;
                                            _18472 = vec4(_18646, 7.0, _18647, 0.0);
                                            _18473 = vec4(((3.0 - (2.0 * _18490)) / _18646) - 2.0, (3.0 + _18490) * 0.14285714924335479736328125, (_18490 / _18647) + 2.0, 0.0);
                                        }
                                        else
                                        {
                                            float _18619 = 5.0 * _18490;
                                            float _18620 = _18619 - 6.0;
                                            float _18621 = 11.0 * _18490;
                                            float _18622 = _18621 - 28.0;
                                            float _18624 = (-17.0) - _18621;
                                            float _18626 = (-1.0) - _18619;
                                            _18472 = vec4(_18620, _18622, _18624, _18626);
                                            float _18628 = 4.0 * _18490;
                                            _18473 = vec4(((_18628 - 5.0) / _18620) - 3.0, ((_18628 - 16.0) / _18622) - 1.0, (((-5.0) - (7.0 * _18490)) / _18624) + 1.0, ((-_18490) / _18626) + 3.0);
                                        }
                                    }
                                    int _18493 = (_18343 / 2) + 1;
                                    int _18474 = 0;
                                    float _18475 = 0.0;
                                    for (;;)
                                    {
                                        if (!(_18474 < 4))
                                        {
                                            break;
                                        }
                                        if (_18474 >= _18493)
                                        {
                                            break;
                                        }
                                        int _18476 = 0;
                                        for (;;)
                                        {
                                            if (!(_18476 < 4))
                                            {
                                                break;
                                            }
                                            if (_18476 >= _18493)
                                            {
                                                break;
                                            }
                                            int _18518 = _18476;
                                            do
                                            {
                                                vec2 _18679 = clamp(_18487 + (vec2(_18471[_18518], _18473[_18474]) * _19556), _20432.xy, _20432.zw);
                                                if (_20433 < 0.0)
                                                {
                                                    _18672 = texture(tex8, vec3(_18679, _20434));
                                                    break;
                                                }
                                                _18672 = texture(tex9, vec4(vec3(_18679, _20433), _20434));
                                                break;
                                            } while(false);
                                            _18476++;
                                            _18475 += ((_18470[_18518] * _18472[_18474]) * _18672);
                                            continue;
                                        }
                                        _18474++;
                                        continue;
                                    }
                                    _18260 = _18475 / (dot(_18470, vec4(1.0)) * dot(_18472, vec4(1.0)));
                                    break;
                                }
                                if (_19557 == 6)
                                {
                                    int _18353 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                    float _18354 = _19558 * _19556;
                                    float _18698 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                    int _18693 = 0;
                                    float _18694 = 0.0;
                                    float _18699 = float(_18353);
                                    for (;;)
                                    {
                                        if (!(_18693 < 32))
                                        {
                                            break;
                                        }
                                        if (_18693 >= _18353)
                                        {
                                            break;
                                        }
                                        float _18720 = (float(_18693) * 2.3999631404876708984375) + _18698;
                                        do
                                        {
                                            vec2 _18753 = clamp(_19555 + (vec2(cos(_18720), sin(_18720)) * (sqrt((float(_18693) + 0.5) / _18699) * _18354)), _20432.xy, _20432.zw);
                                            if (_20433 < 0.0)
                                            {
                                                _18746 = texture(tex8, vec3(_18753, _20434));
                                                break;
                                            }
                                            _18746 = texture(tex9, vec4(vec3(_18753, _20433), _20434));
                                            break;
                                        } while(false);
                                        _18693++;
                                        _18694 += _18746;
                                        continue;
                                    }
                                    _18260 = _18694 / _18699;
                                    break;
                                }
                                do
                                {
                                    vec2 _18775 = clamp(_19555, _20432.xy, _20432.zw);
                                    if (_20433 < 0.0)
                                    {
                                        _18768 = texture(tex8, vec3(_18775, _20434));
                                        break;
                                    }
                                    _18768 = texture(tex9, vec4(vec3(_18775, _20433), _20434));
                                    break;
                                } while(false);
                                _18260 = _18768;
                                break;
                            } while(false);
                            _18243 = _18260;
                            break;
                        } while(false);
                        if (_17527 > 0.0)
                        {
                            do
                            {
                                if (_19586 >= 0.0)
                                {
                                    _18790 = _19586;
                                    break;
                                }
                                do
                                {
                                    if (_19584 == 1)
                                    {
                                        float _18817 = _19585 * _19583;
                                        float _18818 = _18817 * 0.5;
                                        float _18819 = _18817 * (-0.5);
                                        do
                                        {
                                            vec2 _18915 = clamp(_19582 + vec2(_18819), _20453.xy, _20453.zw);
                                            if (_20454 < 0.0)
                                            {
                                                _18908 = texture(tex8, vec3(_18915, _20455));
                                                break;
                                            }
                                            _18908 = texture(tex9, vec4(vec3(_18915, _20454), _20455));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _18937 = clamp(_19582 + vec2(_18818, _18819), _20453.xy, _20453.zw);
                                            if (_20454 < 0.0)
                                            {
                                                _18930 = texture(tex8, vec3(_18937, _20455));
                                                break;
                                            }
                                            _18930 = texture(tex9, vec4(vec3(_18937, _20454), _20455));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _18959 = clamp(_19582 + vec2(_18819, _18818), _20453.xy, _20453.zw);
                                            if (_20454 < 0.0)
                                            {
                                                _18952 = texture(tex8, vec3(_18959, _20455));
                                                break;
                                            }
                                            _18952 = texture(tex9, vec4(vec3(_18959, _20454), _20455));
                                            break;
                                        } while(false);
                                        do
                                        {
                                            vec2 _18981 = clamp(_19582 + vec2(_18818), _20453.xy, _20453.zw);
                                            if (_20454 < 0.0)
                                            {
                                                _18974 = texture(tex8, vec3(_18981, _20455));
                                                break;
                                            }
                                            _18974 = texture(tex9, vec4(vec3(_18981, _20454), _20455));
                                            break;
                                        } while(false);
                                        _18807 = (((_18908 + _18930) + _18952) + _18974) * 0.25;
                                        break;
                                    }
                                    if (_19584 == 2)
                                    {
                                        int _18809 = -1;
                                        float _18810 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_18809 <= 1))
                                            {
                                                break;
                                            }
                                            int _18811 = -1;
                                            for (;;)
                                            {
                                                if (!(_18811 <= 1))
                                                {
                                                    break;
                                                }
                                                do
                                                {
                                                    vec2 _19003 = clamp(_19582 + (vec2(float(_18811), float(_18809)) * (_19585 * _19583)), _20453.xy, _20453.zw);
                                                    if (_20454 < 0.0)
                                                    {
                                                        _18996 = texture(tex8, vec3(_19003, _20455));
                                                        break;
                                                    }
                                                    _18996 = texture(tex9, vec4(vec3(_19003, _20454), _20455));
                                                    break;
                                                } while(false);
                                                _18811++;
                                                _18810 += _18996;
                                                continue;
                                            }
                                            _18809++;
                                            continue;
                                        }
                                        _18807 = _18810 * 0.111111111938953399658203125;
                                        break;
                                    }
                                    if (_19584 >= 3)
                                    {
                                        _18808 = _19584 <= 5;
                                    }
                                    else
                                    {
                                        _18808 = false;
                                    }
                                    if (_18808)
                                    {
                                        int _18890 = 3 + (2 * (_19584 - 3));
                                        vec2 _19029 = (_19582 / vec2(_19583)) + vec2(0.5);
                                        vec2 _19030 = floor(_19029);
                                        vec2 _19031 = _19029 - _19030;
                                        vec2 _19034 = (_19030 - vec2(0.5)) * _19583;
                                        float _19035 = _19031.x;
                                        if (_18890 == 3)
                                        {
                                            float _19150 = 2.0 * _19035;
                                            float _19151 = 3.0 - _19150;
                                            float _19152 = 1.0 + _19150;
                                            _19017 = vec4(_19151, _19152, 0.0, 0.0);
                                            _19018 = vec4(((2.0 - _19035) / _19151) - 1.0, (_19035 / _19152) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_18890 == 5)
                                            {
                                                float _19135 = 3.0 * _19035;
                                                float _19136 = 4.0 - _19135;
                                                float _19137 = 1.0 + _19135;
                                                _19017 = vec4(_19136, 7.0, _19137, 0.0);
                                                _19018 = vec4(((3.0 - (2.0 * _19035)) / _19136) - 2.0, (3.0 + _19035) * 0.14285714924335479736328125, (_19035 / _19137) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _19109 = 5.0 * _19035;
                                                float _19110 = _19109 - 6.0;
                                                float _19111 = 11.0 * _19035;
                                                float _19112 = _19111 - 28.0;
                                                float _19114 = (-17.0) - _19111;
                                                float _19116 = (-1.0) - _19109;
                                                _19017 = vec4(_19110, _19112, _19114, _19116);
                                                float _19118 = 4.0 * _19035;
                                                _19018 = vec4(((_19118 - 5.0) / _19110) - 3.0, ((_19118 - 16.0) / _19112) - 1.0, (((-5.0) - (7.0 * _19035)) / _19114) + 1.0, ((-_19035) / _19116) + 3.0);
                                            }
                                        }
                                        float _19037 = _19031.y;
                                        if (_18890 == 3)
                                        {
                                            float _19207 = 2.0 * _19037;
                                            float _19208 = 3.0 - _19207;
                                            float _19209 = 1.0 + _19207;
                                            _19019 = vec4(_19208, _19209, 0.0, 0.0);
                                            _19020 = vec4(((2.0 - _19037) / _19208) - 1.0, (_19037 / _19209) + 1.0, 0.0, 0.0);
                                        }
                                        else
                                        {
                                            if (_18890 == 5)
                                            {
                                                float _19192 = 3.0 * _19037;
                                                float _19193 = 4.0 - _19192;
                                                float _19194 = 1.0 + _19192;
                                                _19019 = vec4(_19193, 7.0, _19194, 0.0);
                                                _19020 = vec4(((3.0 - (2.0 * _19037)) / _19193) - 2.0, (3.0 + _19037) * 0.14285714924335479736328125, (_19037 / _19194) + 2.0, 0.0);
                                            }
                                            else
                                            {
                                                float _19166 = 5.0 * _19037;
                                                float _19167 = _19166 - 6.0;
                                                float _19168 = 11.0 * _19037;
                                                float _19169 = _19168 - 28.0;
                                                float _19171 = (-17.0) - _19168;
                                                float _19173 = (-1.0) - _19166;
                                                _19019 = vec4(_19167, _19169, _19171, _19173);
                                                float _19175 = 4.0 * _19037;
                                                _19020 = vec4(((_19175 - 5.0) / _19167) - 3.0, ((_19175 - 16.0) / _19169) - 1.0, (((-5.0) - (7.0 * _19037)) / _19171) + 1.0, ((-_19037) / _19173) + 3.0);
                                            }
                                        }
                                        int _19040 = (_18890 / 2) + 1;
                                        int _19021 = 0;
                                        float _19022 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_19021 < 4))
                                            {
                                                break;
                                            }
                                            if (_19021 >= _19040)
                                            {
                                                break;
                                            }
                                            int _19023 = 0;
                                            for (;;)
                                            {
                                                if (!(_19023 < 4))
                                                {
                                                    break;
                                                }
                                                if (_19023 >= _19040)
                                                {
                                                    break;
                                                }
                                                int _19065 = _19023;
                                                do
                                                {
                                                    vec2 _19226 = clamp(_19034 + (vec2(_19018[_19065], _19020[_19021]) * _19583), _20453.xy, _20453.zw);
                                                    if (_20454 < 0.0)
                                                    {
                                                        _19219 = texture(tex8, vec3(_19226, _20455));
                                                        break;
                                                    }
                                                    _19219 = texture(tex9, vec4(vec3(_19226, _20454), _20455));
                                                    break;
                                                } while(false);
                                                _19023++;
                                                _19022 += ((_19017[_19065] * _19019[_19021]) * _19219);
                                                continue;
                                            }
                                            _19021++;
                                            continue;
                                        }
                                        _18807 = _19022 / (dot(_19017, vec4(1.0)) * dot(_19019, vec4(1.0)));
                                        break;
                                    }
                                    if (_19584 == 6)
                                    {
                                        int _18900 = clamp(int(DeferredShadows_1.gShadowFilter.x + 0.5), 1, 32);
                                        float _18901 = _19585 * _19583;
                                        float _19245 = 6.283185482025146484375 * fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                                        int _19240 = 0;
                                        float _19241 = 0.0;
                                        float _19246 = float(_18900);
                                        for (;;)
                                        {
                                            if (!(_19240 < 32))
                                            {
                                                break;
                                            }
                                            if (_19240 >= _18900)
                                            {
                                                break;
                                            }
                                            float _19267 = (float(_19240) * 2.3999631404876708984375) + _19245;
                                            do
                                            {
                                                vec2 _19300 = clamp(_19582 + (vec2(cos(_19267), sin(_19267)) * (sqrt((float(_19240) + 0.5) / _19246) * _18901)), _20453.xy, _20453.zw);
                                                if (_20454 < 0.0)
                                                {
                                                    _19293 = texture(tex8, vec3(_19300, _20455));
                                                    break;
                                                }
                                                _19293 = texture(tex9, vec4(vec3(_19300, _20454), _20455));
                                                break;
                                            } while(false);
                                            _19240++;
                                            _19241 += _19293;
                                            continue;
                                        }
                                        _18807 = _19241 / _19246;
                                        break;
                                    }
                                    do
                                    {
                                        vec2 _19322 = clamp(_19582, _20453.xy, _20453.zw);
                                        if (_20454 < 0.0)
                                        {
                                            _19315 = texture(tex8, vec3(_19322, _20455));
                                            break;
                                        }
                                        _19315 = texture(tex9, vec4(vec3(_19322, _20454), _20455));
                                        break;
                                    } while(false);
                                    _18807 = _19315;
                                    break;
                                } while(false);
                                _18790 = _18807;
                                break;
                            } while(false);
                            _17529 = mix(_18243, _18790, _17527);
                        }
                        else
                        {
                            _17529 = _18243;
                        }
                        _17524 = mix(1.0, _17529, SceneLights_1.gObjectLights.data[_17111].shadow.y);
                        break;
                    } while(false);
                    _17112 = _17524;
                }
                else
                {
                    _17112 = 1.0;
                }
                if ((int(SceneLights_1.gObjectLights.data[_17111].shadow.x + 0.5) - 1) == 16)
                {
                    _17110 = _17112;
                }
                do
                {
                    int _19344 = int(SceneLights_1.gObjectLights.data[_17111].color.w);
                    if (_19344 == 3)
                    {
                        _19339 = -SceneLights_1.gObjectLights.data[_17111].direction.xyz;
                        _19337 = 0.0;
                        _19338 = 1.0;
                    }
                    else
                    {
                        vec3 _19349 = SceneLights_1.gObjectLights.data[_17111].position.xyz - vView.xyz;
                        float _19351 = max(length(_19349), 9.9999999747524270787835121154785e-07);
                        if (_19351 >= SceneLights_1.gObjectLights.data[_17111].position.w)
                        {
                            break;
                        }
                        vec3 _19357 = _19349 / vec3(_19351);
                        float _19358 = _19351 / SceneLights_1.gObjectLights.data[_17111].position.w;
                        float _19363 = clamp(1.0 - (((_19358 * _19358) * _19358) * _19358), 0.0, 1.0);
                        float _19375 = (_19363 * _19363) / max((SceneLights_1.gObjectLights.data[_17111].attenuation.x + (SceneLights_1.gObjectLights.data[_17111].attenuation.y * _19351)) + ((SceneLights_1.gObjectLights.data[_17111].attenuation.z * _19351) * _19351), 9.9999999747524270787835121154785e-07);
                        if (_19344 == 2)
                        {
                            float _19417 = dot(-_19357, SceneLights_1.gObjectLights.data[_17111].direction.xyz);
                            if (_19417 <= SceneLights_1.gObjectLights.data[_17111].spot.y)
                            {
                                break;
                            }
                            if (_19417 < SceneLights_1.gObjectLights.data[_17111].spot.x)
                            {
                                _19338 = _19375 * pow(max((_19417 - SceneLights_1.gObjectLights.data[_17111].spot.y) / max(SceneLights_1.gObjectLights.data[_17111].spot.x - SceneLights_1.gObjectLights.data[_17111].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneLights_1.gObjectLights.data[_17111].direction.w);
                            }
                            else
                            {
                                _19338 = _19375;
                            }
                            _19337 = 0.0;
                        }
                        else
                        {
                            if (_19344 == 4)
                            {
                                vec3 _19382 = -_19349;
                                float _19385 = dot(_19382, SceneLights_1.gObjectLights.data[_17111].direction.xyz);
                                if (_19385 <= SceneLights_1.gObjectLights.data[_17111].attenuation.w)
                                {
                                    break;
                                }
                                float _19397 = sqrt(SceneLights_1.gObjectLights.data[_17111].attenuation.w * 0.5);
                                if (_19397 > 0.0)
                                {
                                    _19337 = smoothstep(SceneLights_1.gObjectLights.data[_17111].attenuation.w, SceneLights_1.gObjectLights.data[_17111].attenuation.w + _19397, _19385);
                                }
                                else
                                {
                                    _19337 = 1.0;
                                }
                                float _19405 = dot(_19382, cross(SceneLights_1.gObjectLights.data[_17111].direction.xyz, SceneLights_1.gObjectLights.data[_17111].up.xyz) * SceneLights_1.gObjectLights.data[_17111].up.w) / _19385;
                                float _19407 = dot(_19382, SceneLights_1.gObjectLights.data[_17111].up.xyz) / _19385;
                                float _19488 = SceneLights_1.gObjectLights.data[_17111].beam.y + (SceneLights_1.gObjectLights.data[_17111].beam.w * clamp(_19405 / SceneLights_1.gObjectLights.data[_17111].shape.z, 0.0, 1.0));
                                float _19505 = SceneLights_1.gObjectLights.data[_17111].spot.y / max(abs(_19407 - SceneLights_1.gObjectLights.data[_17111].spot.x), SceneLights_1.gObjectLights.data[_17111].spot.y);
                                float _19409 = _19337;
                                _19337 = max(0.0, SceneLights_1.gObjectLights.data[_17111].direction.w);
                                _19338 = _19375 * (((((1.0 - smoothstep(SceneLights_1.gObjectLights.data[_17111].shape.x, SceneLights_1.gObjectLights.data[_17111].beam.x, abs(_19405))) * (1.0 - smoothstep(_19488 - SceneLights_1.gObjectLights.data[_17111].spot.w, _19488 + SceneLights_1.gObjectLights.data[_17111].spot.w, _19407))) * (1.0 - smoothstep(SceneLights_1.gObjectLights.data[_17111].shape.y, SceneLights_1.gObjectLights.data[_17111].beam.z, -_19407))) * mix(SceneLights_1.gObjectLights.data[_17111].shape.w, 1.0, _19505 * _19505)) * _19409);
                            }
                            else
                            {
                                _19337 = 0.0;
                                _19338 = _19375;
                            }
                        }
                        _19339 = _19357;
                    }
                    float _19443 = _19338 * _17112;
                    float _19445 = dot(_5483, _19339);
                    float _19450 = (_19445 + _19337) / (1.0 + _19337);
                    if (_19450 <= 0.0)
                    {
                        break;
                    }
                    _17108 += ((SceneLights_1.gObjectLights.data[_17111].color.xyz * _19450) * _19443);
                    if (_19445 <= 0.0)
                    {
                        break;
                    }
                    _17109 += ((SceneLights_1.gObjectLights.data[_17111].color.xyz * pow(max(dot(_5483, normalize(_19339 + _17157)), 0.0), _17161)) * _19443);
                    break;
                } while(false);
                _17111++;
                continue;
            }
            if ((SceneObject_1.gObjectFlags.x & 4) != 0)
            {
                _17112 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
            }
            else
            {
                _17112 = 0.0;
            }
            if ((SceneObject_1.gObjectFlags.x & 32) != 0)
            {
                _17106 = max(_17509 - (_17464 * ((1.0 - _17110) * SceneLights_1.gLateParams.y)), vec3(0.0));
                _17107 = _20422 * (1.0 - ((1.0 - _17110) * SceneLights_1.gLateParams.y));
            }
            else
            {
                _17106 = _17509;
                _17107 = _20422;
            }
            _17106 = (_17106 + (max(_17419 - _17464, vec3(0.0)) * min(_17108, vec3(1.0)))) + min(_17109 * _17112, vec3(1.0));
        }
        else
        {
            _17107 = _20422;
            _17106 = _17419;
        }
        vec3 _19517 = abs(SceneEnvironment_1.gFogColor.xyz);
        vec3 _19519 = _19517 * vec3(0.077399380505084991455078125);
        vec3 _19524 = pow((_19517 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _19512;
        if (_19517.x <= 0.040449999272823333740234375)
        {
            _19512 = _19519.x;
        }
        else
        {
            _19512 = _19524.x;
        }
        float _19513;
        if (_19517.y <= 0.040449999272823333740234375)
        {
            _19513 = _19519.y;
        }
        else
        {
            _19513 = _19524.y;
        }
        float _19514;
        if (_19517.z <= 0.040449999272823333740234375)
        {
            _19514 = _19519.z;
        }
        else
        {
            _19514 = _19524.z;
        }
        _17105 = vec4(mix(vec3(ivec3(sign(SceneEnvironment_1.gFogColor.xyz))) * vec3(_19512, _19513, _19514), _17106 + _17107, vec3(_17265)), _20419.w);
        break;
    } while(false);
    rhi_FragColor = _17105;
}

