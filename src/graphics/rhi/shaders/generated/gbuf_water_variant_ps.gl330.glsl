#version 330
// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (PSGBufferVariant SCENE_SURFACE=2), не править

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

uniform sampler2D tex0;
uniform sampler2D tex1;
uniform sampler2D tex2;
uniform sampler2D tex3;
uniform sampler2D tex11;
uniform samplerCube tex10;
uniform samplerCube tex14;

in vec4 vDiffuse;
in vec4 vNormal;
in vec4 vView;
in vec2 vUv0;
in vec2 vUv1;
in vec2 vUv2;
in vec2 vUv3;
layout(location = 0) out vec4 rhi_FragColor;
layout(location = 1) out vec4 rhi_FragColor1;
layout(location = 2) out vec4 rhi_FragColor2;
layout(location = 3) out vec4 rhi_FragColor3;

void main()
{
    bool _13027 = false;
    bool _12820 = false;
    bool _12115 = false;
    bool _10298 = false;
    bool _10091 = false;
    bool _9386 = false;
    bool _7569 = false;
    bool _7362 = false;
    bool _6657 = false;
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    vec4 _4002;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        _4002 = vDiffuse;
    }
    else
    {
        _4002 = SceneMaterial_1.gMatDiffuse;
    }
    bool _4037 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    vec3 _4267 = dFdx(vView.xyz);
    vec3 _4270 = dFdy(vView.xyz);
    vec3 _4042 = cross(_4267, _4270);
    bool _4043 = STAGES > 0;
    vec4 _4020;
    if (_4043)
    {
        if (S0_TEX != 0)
        {
            vec2 _4271;
            if (S0_UV == 1)
            {
                _4271 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _4271 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _4271 = vUv3;
                    }
                    else
                    {
                        _4271 = vUv0;
                    }
                }
            }
            _4020 = texture(tex0, _4271);
        }
        else
        {
            _4020 = vec4(1.0);
        }
    }
    else
    {
        _4020 = vec4(1.0);
    }
    bool _4055 = STAGES > 1;
    vec4 _4021;
    vec2 _4022;
    if (_4055)
    {
        if (S1_TEX != 0)
        {
            vec2 _4291;
            if (S1_UV == 1)
            {
                _4291 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _4291 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _4291 = vUv3;
                    }
                    else
                    {
                        _4291 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _4311;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _4330 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _4333 = cos(_4330) * SceneMaterial_1.gStageBump.data[0].x;
                        float _4335 = sin(_4330) * SceneMaterial_1.gStageBump.data[0].x;
                        _4311 = vec4(_4333, _4335, -_4335, _4333);
                    }
                    else
                    {
                        _4311 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _4347 = ((_4020.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _4349 = _4347.x;
                    float _4352 = _4347.y;
                    _4022 = _4291 + vec2((_4311.x * _4349) + (_4311.z * _4352), (_4311.y * _4349) + (_4311.w * _4352));
                }
                else
                {
                    _4022 = _4291;
                }
            }
            else
            {
                _4022 = _4291;
            }
            _4021 = texture(tex1, _4022);
        }
        else
        {
            _4021 = vec4(1.0);
        }
    }
    else
    {
        _4021 = vec4(1.0);
    }
    bool _4080 = STAGES > 2;
    vec4 _4023;
    if (_4080)
    {
        if (S2_TEX != 0)
        {
            vec2 _4361;
            if (S2_UV == 1)
            {
                _4361 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _4361 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _4361 = vUv3;
                    }
                    else
                    {
                        _4361 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _4381;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _4400 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _4403 = cos(_4400) * SceneMaterial_1.gStageBump.data[1].x;
                        float _4405 = sin(_4400) * SceneMaterial_1.gStageBump.data[1].x;
                        _4381 = vec4(_4403, _4405, -_4405, _4403);
                    }
                    else
                    {
                        _4381 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _4417 = ((_4021.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _4419 = _4417.x;
                    float _4422 = _4417.y;
                    _4022 = _4361 + vec2((_4381.x * _4419) + (_4381.z * _4422), (_4381.y * _4419) + (_4381.w * _4422));
                }
                else
                {
                    _4022 = _4361;
                }
            }
            else
            {
                _4022 = _4361;
            }
            _4023 = texture(tex2, _4022);
        }
        else
        {
            _4023 = vec4(1.0);
        }
    }
    else
    {
        _4023 = vec4(1.0);
    }
    bool _4105 = STAGES > 3;
    vec4 _4024;
    if (_4105)
    {
        if (S3_TEX != 0)
        {
            vec2 _4431;
            if (S3_UV == 1)
            {
                _4431 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _4431 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _4431 = vUv3;
                    }
                    else
                    {
                        _4431 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _4451;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _4470 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _4473 = cos(_4470) * SceneMaterial_1.gStageBump.data[2].x;
                        float _4475 = sin(_4470) * SceneMaterial_1.gStageBump.data[2].x;
                        _4451 = vec4(_4473, _4475, -_4475, _4473);
                    }
                    else
                    {
                        _4451 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _4487 = ((_4023.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _4489 = _4487.x;
                    float _4492 = _4487.y;
                    _4022 = _4431 + vec2((_4451.x * _4489) + (_4451.z * _4492), (_4451.y * _4489) + (_4451.w * _4492));
                }
                else
                {
                    _4022 = _4431;
                }
            }
            else
            {
                _4022 = _4431;
            }
            _4024 = texture(tex3, _4022);
        }
        else
        {
            _4024 = vec4(1.0);
        }
    }
    else
    {
        _4024 = vec4(1.0);
    }
    if (_4043)
    {
        if (S0_TEX == 2)
        {
            if (_4020.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_4055)
    {
        if (S1_TEX == 2)
        {
            if (_4021.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_4080)
    {
        if (S2_TEX == 2)
        {
            if (_4023.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_4105)
    {
        if (S3_TEX == 2)
        {
            if (_4024.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _4025;
    if (_4037)
    {
        _4025 = S0_COLOR_OP != 22;
    }
    else
    {
        _4025 = false;
    }
    vec4 _4501;
    if (_4025)
    {
        vec3 _4550 = clamp(_4020.xyz, vec3(0.0), vec3(1.0));
        vec3 _4518 = _4550 * 12.9200000762939453125;
        vec3 _4522 = (pow(_4550, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _4512;
        if (_4550.x <= 0.003130800090730190277099609375)
        {
            _4512 = _4518.x;
        }
        else
        {
            _4512 = _4522.x;
        }
        float _4513;
        if (_4550.y <= 0.003130800090730190277099609375)
        {
            _4513 = _4518.y;
        }
        else
        {
            _4513 = _4522.y;
        }
        float _4514;
        if (_4550.z <= 0.003130800090730190277099609375)
        {
            _4514 = _4518.z;
        }
        else
        {
            _4514 = _4522.z;
        }
        _4501 = vec4(vec3(_4512, _4513, _4514), _4020.w);
    }
    else
    {
        _4501 = _4020;
    }
    bool _4551;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4551 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _4551 = false;
    }
    vec4 _4552;
    if (_4551)
    {
        _4552 = vec4(0.0, 0.0, 0.0, _4501.w);
    }
    else
    {
        _4552 = _4501;
    }
    if (_4037)
    {
        _4025 = S1_COLOR_OP != 22;
    }
    else
    {
        _4025 = false;
    }
    vec4 _4579;
    if (_4025)
    {
        vec3 _4628 = clamp(_4021.xyz, vec3(0.0), vec3(1.0));
        vec3 _4596 = _4628 * 12.9200000762939453125;
        vec3 _4600 = (pow(_4628, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _4590;
        if (_4628.x <= 0.003130800090730190277099609375)
        {
            _4590 = _4596.x;
        }
        else
        {
            _4590 = _4600.x;
        }
        float _4591;
        if (_4628.y <= 0.003130800090730190277099609375)
        {
            _4591 = _4596.y;
        }
        else
        {
            _4591 = _4600.y;
        }
        float _4592;
        if (_4628.z <= 0.003130800090730190277099609375)
        {
            _4592 = _4596.z;
        }
        else
        {
            _4592 = _4600.z;
        }
        _4579 = vec4(vec3(_4590, _4591, _4592), _4021.w);
    }
    else
    {
        _4579 = _4021;
    }
    bool _4629;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4629 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _4629 = false;
    }
    vec4 _4630;
    if (_4629)
    {
        _4630 = vec4(0.0, 0.0, 0.0, _4579.w);
    }
    else
    {
        _4630 = _4579;
    }
    vec4 _4026 = _4630;
    if (_4037)
    {
        _4025 = S2_COLOR_OP != 22;
    }
    else
    {
        _4025 = false;
    }
    vec4 _4657;
    if (_4025)
    {
        vec3 _4706 = clamp(_4023.xyz, vec3(0.0), vec3(1.0));
        vec3 _4674 = _4706 * 12.9200000762939453125;
        vec3 _4678 = (pow(_4706, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _4668;
        if (_4706.x <= 0.003130800090730190277099609375)
        {
            _4668 = _4674.x;
        }
        else
        {
            _4668 = _4678.x;
        }
        float _4669;
        if (_4706.y <= 0.003130800090730190277099609375)
        {
            _4669 = _4674.y;
        }
        else
        {
            _4669 = _4678.y;
        }
        float _4670;
        if (_4706.z <= 0.003130800090730190277099609375)
        {
            _4670 = _4674.z;
        }
        else
        {
            _4670 = _4678.z;
        }
        _4657 = vec4(vec3(_4668, _4669, _4670), _4023.w);
    }
    else
    {
        _4657 = _4023;
    }
    bool _4707;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4707 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _4707 = false;
    }
    vec4 _4708;
    if (_4707)
    {
        _4708 = vec4(0.0, 0.0, 0.0, _4657.w);
    }
    else
    {
        _4708 = _4657;
    }
    vec4 _4027 = _4708;
    vec4 _4735;
    if (_4037)
    {
        vec3 _4784 = clamp(_4024.xyz, vec3(0.0), vec3(1.0));
        vec3 _4752 = _4784 * 12.9200000762939453125;
        vec3 _4756 = (pow(_4784, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _4746;
        if (_4784.x <= 0.003130800090730190277099609375)
        {
            _4746 = _4752.x;
        }
        else
        {
            _4746 = _4756.x;
        }
        float _4747;
        if (_4784.y <= 0.003130800090730190277099609375)
        {
            _4747 = _4752.y;
        }
        else
        {
            _4747 = _4756.y;
        }
        float _4748;
        if (_4784.z <= 0.003130800090730190277099609375)
        {
            _4748 = _4752.z;
        }
        else
        {
            _4748 = _4756.z;
        }
        _4735 = vec4(vec3(_4746, _4747, _4748), _4024.w);
    }
    else
    {
        _4735 = _4024;
    }
    bool _4785;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4785 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _4785 = false;
    }
    vec4 _4786;
    if (_4785)
    {
        _4786 = vec4(0.0, 0.0, 0.0, _4735.w);
    }
    else
    {
        _4786 = _4735;
    }
    vec4 _4028 = _4786;
    if (_4055)
    {
        _4025 = S1_TEX != 0;
    }
    else
    {
        _4025 = false;
    }
    if (_4025)
    {
        _4025 = S1_COLOR_OP != 22;
    }
    else
    {
        _4025 = false;
    }
    if (_4025)
    {
        _4025 = (SceneMaterial_1.gMatFlags.w & 256) != 0;
    }
    else
    {
        _4025 = false;
    }
    if (_4025)
    {
        vec4 _4814;
        do
        {
            if ((SceneMaterial_1.gMatFlags.w & 256) == 0)
            {
                _4814 = _4021;
                break;
            }
            bool _4827 = _4021.w > 0.5;
            vec3 _4815;
            if (_4827)
            {
                _4815 = vec3(SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z);
            }
            else
            {
                _4815 = SceneEnvironment_1.gDialTint.xyz * SceneEnvironment_1.gDialParams.y;
            }
            vec3 _4847 = _4815;
            vec3 _4848 = _4021.xyz * _4847;
            float _4854 = max(max(_4848.x, _4848.y), max(_4848.z, 0.001000000047497451305389404296875));
            vec3 _4861 = _4848 * ((0.800000011920928955078125 * (1.0 - exp(_4854 * (-1.25)))) / _4854);
            if (!_4827)
            {
                _4815 = _4861 + (SceneEnvironment_1.gDialTint.xyz * ((SceneEnvironment_1.gDialParams.x * _4021.w) * (1.0 - dot(_4552.xyz, vec3(0.2989999949932098388671875, 0.58700001239776611328125, 0.114000000059604644775390625)))));
            }
            else
            {
                _4815 = _4861;
            }
            _4814 = vec4(_4815 * SceneEnvironment_1.gDialTint.w, _4021.w);
            break;
        } while(false);
        _4026 = _4814;
    }
    vec3 _4029 = vec3(0.0);
    do
    {
        if (SceneWater_1.gWaterProbe.w < 0.0)
        {
            break;
        }
        int _4903 = (SceneObject_1.gObjectFlags.x >> 16) & 3;
        vec2 _4888;
        if (S0_COLOR_OP == 22)
        {
            if (S0_TEX != 0)
            {
                vec4 _4971;
                if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                {
                    float _4990 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                    float _4993 = cos(_4990) * SceneMaterial_1.gStageBump.data[0].x;
                    float _4995 = sin(_4990) * SceneMaterial_1.gStageBump.data[0].x;
                    _4971 = vec4(_4993, _4995, -_4995, _4993);
                }
                else
                {
                    _4971 = SceneMaterial_1.gStageBump.data[0];
                }
                vec2 _5007 = ((_4020.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _5009 = _5007.x;
                float _5012 = _5007.y;
                _4888 = vec2((_4971.x * _5009) + (_4971.z * _5012), (_4971.y * _5009) + (_4971.w * _5012));
            }
            else
            {
                _4888 = vec2(0.0);
            }
        }
        else
        {
            _4888 = vec2(0.0);
        }
        vec2 _4889;
        if (S1_COLOR_OP == 22)
        {
            if (S1_TEX != 0)
            {
                vec4 _5021;
                if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                {
                    float _5040 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                    float _5043 = cos(_5040) * SceneMaterial_1.gStageBump.data[1].x;
                    float _5045 = sin(_5040) * SceneMaterial_1.gStageBump.data[1].x;
                    _5021 = vec4(_5043, _5045, -_5045, _5043);
                }
                else
                {
                    _5021 = SceneMaterial_1.gStageBump.data[1];
                }
                vec2 _5057 = ((_4021.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _5059 = _5057.x;
                float _5062 = _5057.y;
                _4889 = vec2((_5021.x * _5059) + (_5021.z * _5062), (_5021.y * _5059) + (_5021.w * _5062));
            }
            else
            {
                _4889 = vec2(0.0);
            }
        }
        else
        {
            _4889 = vec2(0.0);
        }
        vec2 _4890;
        if (S2_COLOR_OP == 22)
        {
            if (S2_TEX != 0)
            {
                vec4 _5071;
                if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                {
                    float _5090 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                    float _5093 = cos(_5090) * SceneMaterial_1.gStageBump.data[2].x;
                    float _5095 = sin(_5090) * SceneMaterial_1.gStageBump.data[2].x;
                    _5071 = vec4(_5093, _5095, -_5095, _5093);
                }
                else
                {
                    _5071 = SceneMaterial_1.gStageBump.data[2];
                }
                vec2 _5107 = ((_4023.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _5109 = _5107.x;
                float _5112 = _5107.y;
                _4890 = vec2((_5071.x * _5109) + (_5071.z * _5112), (_5071.y * _5109) + (_5071.w * _5112));
            }
            else
            {
                _4890 = vec2(0.0);
            }
        }
        else
        {
            _4890 = vec2(0.0);
        }
        if (STAGES > 1)
        {
            if (S1_TEX != 0)
            {
                if (_4903 == 1)
                {
                    vec3 _5121;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _5121 = vNormal.xyz;
                    }
                    else
                    {
                        _5121 = _4042;
                    }
                    if (dot(_5121, vView.xyz) > 0.0)
                    {
                        _5121 = -_5121;
                    }
                    vec3 _5325 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5362 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5366 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5370 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5371 = cross(_5366, _5370);
                    vec3 _5380 = vec3(dot(_5325, _5371), dot(_5325, cross(_5370, _5362)), dot(_5325, cross(_5362, _5366))) / vec3(dot(_5362, _5371));
                    vec3 _5146 = -vView.xyz;
                    vec3 _5471 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5475 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5479 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5480 = cross(_5475, _5479);
                    vec3 _5148 = normalize(vec3(dot(_5146, _5480), dot(_5146, cross(_5479, _5471)), dot(_5146, cross(_5471, _5475))) / vec3(dot(_5471, _5480)));
                    vec3 _5580 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5584 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5588 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5589 = cross(_5584, _5588);
                    vec3 _5151 = normalize(vec3(dot(_5121, _5589), dot(_5121, cross(_5588, _5580)), dot(_5121, cross(_5580, _5584))) / vec3(dot(_5580, _5589)));
                    vec3 _5156 = normalize(vec3(_5151.xy * 0.00999999977648258209228515625, _5151.z));
                    vec3 _5122;
                    if (abs(_5156.z) < 0.89999997615814208984375)
                    {
                        _5122 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _5122 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _5165 = normalize(cross(_5122, _5156));
                    vec2 _5169 = _4888 * SceneWater_1.gWaterParams.x;
                    vec3 _5177 = normalize((_5156 + (_5165 * _5169.x)) + (cross(_5156, _5165) * _5169.y));
                    vec3 _5179 = reflect(-_5148, _5177);
                    float _5180 = dot(_5179, _5156);
                    vec3 _5123;
                    if (_5180 < 0.0)
                    {
                        _5123 = normalize(_5179 - (_5156 * (2.0 * _5180)));
                    }
                    else
                    {
                        _5123 = _5179;
                    }
                    float _5688 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _5710 = vec4(_5380, 1.0);
                    vec3 _5718 = vec3(dot(_5710, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_5710, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_5710, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _5757 = _5718 + (vec3(dot(_5156, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_5156, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_5156, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_5718.z))));
                    vec3 _5204 = normalize(vec3(dot(_5123, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_5123, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_5123, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _5795 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _16579;
                    float _16580;
                    float _16581;
                    float _16582;
                    float _16583;
                    do
                    {
                        vec2 _16615 = vec2(0.0);
                        float _16616 = 0.0;
                        float _16617 = 0.0;
                        float _16618 = 0.0;
                        float _16619 = 0.0;
                        bool _5817;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _5817 = true;
                        }
                        else
                        {
                            _5817 = _5688 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_5817)
                        {
                            _5817 = true;
                        }
                        else
                        {
                            _5817 = _5757.z <= 0.0500000007450580596923828125;
                        }
                        if (_5817)
                        {
                            _16579 = _16615;
                            _16580 = _16616;
                            _16581 = _16617;
                            _16582 = _16618;
                            _16583 = _16619;
                            break;
                        }
                        float _5872 = _5204.z;
                        float _5818;
                        if (_5872 < 0.0)
                        {
                            _5818 = min(SceneWater_1.gWaterSsr.params.z, (_5757.z - 0.0500000007450580596923828125) / (-_5872));
                        }
                        else
                        {
                            _5818 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_5818 <= 0.0)
                        {
                            _16579 = _16615;
                            _16580 = _16616;
                            _16581 = _16617;
                            _16582 = _16618;
                            _16583 = _16619;
                            break;
                        }
                        vec3 _5889 = _5757 + (_5204 * _5818);
                        float _6178 = _5757.z;
                        vec3 _6199 = vec3((((vec2(((_5757.x * SceneWater_1.gWaterSsr.projection.x) / _6178) + SceneWater_1.gWaterSsr.projection.z, -(((_5757.y * SceneWater_1.gWaterSsr.projection.y) / _6178) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _6178);
                        float _6206 = _5889.z;
                        vec3 _6227 = vec3((((vec2(((_5889.x * SceneWater_1.gWaterSsr.projection.x) / _6206) + SceneWater_1.gWaterSsr.projection.z, -(((_5889.y * SceneWater_1.gWaterSsr.projection.y) / _6206) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _6206);
                        vec2 _5899 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _5901 = _6199.xy;
                        vec2 _5902 = _6227.xy - _5901;
                        float _5903 = length(_5902);
                        float _6231 = _5902.x;
                        float _6228;
                        if (_6231 > 0.0)
                        {
                            _6228 = min(1.0, (_5899.x - _6199.x) / _6231);
                        }
                        else
                        {
                            if (_6231 < 0.0)
                            {
                                _6228 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _6199.x) / _6231);
                            }
                            else
                            {
                                _6228 = 1.0;
                            }
                        }
                        float _6250 = _5902.y;
                        if (_6250 > 0.0)
                        {
                            _6228 = min(_6228, (_5899.y - _6199.y) / _6250);
                        }
                        else
                        {
                            if (_6250 < 0.0)
                            {
                                _6228 = min(_6228, (SceneWater_1.gWaterSsr.viewport.y - _6199.y) / _6250);
                            }
                        }
                        float _6271 = max(_6228, 0.0);
                        if ((_5903 * _6271) < 1.5)
                        {
                            _16579 = _16615;
                            _16580 = _16616;
                            _16581 = _16617;
                            _16582 = _16618;
                            _16583 = _16619;
                            break;
                        }
                        int _5912 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _5821 = -1.0;
                        _5817 = true;
                        bool _5819 = false;
                        float _5822 = _5757.z;
                        float _5823 = 0.0;
                        bool _5820 = true;
                        float _5824 = 0.0;
                        int _5825 = 0;
                        int _5826 = 0;
                        float _5914 = _6199.z;
                        float _5919 = float(_5912);
                        float _5923 = _6227.z - _5914;
                        float _5827;
                        float _5828;
                        bool _5829;
                        bool _5830;
                        bool _5831;
                        bool _5832;
                        bool _5833;
                        bool _5834;
                        bool _5835;
                        bool _5839;
                        float _5840;
                        float _5841;
                        for (;;)
                        {
                            if (!(_5825 < 128))
                            {
                                _5827 = -1.0;
                                break;
                            }
                            if (_5826 >= _5912)
                            {
                                _5827 = -1.0;
                                break;
                            }
                            float _5942 = (((float(_5826) + 1.0) - _5795) / _5919) * _6271;
                            float _5944 = 1.0 / mix(_5914, _6227.z, _5942);
                            float _5947 = (_5821 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_5817)
                            {
                                _5829 = !_5819;
                            }
                            else
                            {
                                _5829 = false;
                            }
                            if (_5829)
                            {
                                _5830 = _5821 > 0.0;
                            }
                            else
                            {
                                _5830 = false;
                            }
                            if (_5830)
                            {
                                _5831 = _5822 < _5947;
                            }
                            else
                            {
                                _5831 = false;
                            }
                            if (_5831)
                            {
                                _5832 = _5947 < _5944;
                            }
                            else
                            {
                                _5832 = false;
                            }
                            if (_5832)
                            {
                                float _5977 = ((1.0 / _5947) - _5914) / _5923;
                                if (_5977 > _5823)
                                {
                                    _5833 = _5977 < _5942;
                                }
                                else
                                {
                                    _5833 = false;
                                }
                                if (_5833)
                                {
                                    _5827 = _5977;
                                    _5828 = _5947;
                                }
                                else
                                {
                                    _5827 = _5942;
                                    _5828 = _5944;
                                }
                            }
                            else
                            {
                                _5833 = _5832;
                                _5827 = _5942;
                                _5828 = _5944;
                            }
                            if (!_5833)
                            {
                                _5826++;
                            }
                            if ((_5827 * _5903) >= 1.5)
                            {
                                float _5999 = _5827;
                                vec2 _6001 = mix(_5901, _6227.xy, vec2(_5999));
                                vec4 _6281 = texelFetch(tex11, ivec2(int(_6001.x), int(_6001.y)), 0);
                                float _6283 = _6281.w;
                                float _6004 = _5828 - _6283;
                                if (_6004 > 0.0)
                                {
                                    _5834 = _5817;
                                }
                                else
                                {
                                    _5834 = false;
                                }
                                if (_5834)
                                {
                                    _5835 = _6004 < (SceneWater_1.gWaterSsr.params.y + abs(_5828 - _5822));
                                }
                                else
                                {
                                    _5835 = false;
                                }
                                if (_5835)
                                {
                                    float _5836 = _5823;
                                    float _5837 = _5827;
                                    int _5838 = 0;
                                    for (;;)
                                    {
                                        if (!(_5838 < 5))
                                        {
                                            break;
                                        }
                                        float _6035 = (_5836 + _5837) * 0.5;
                                        vec2 _6039 = mix(_5901, _6227.xy, vec2(_6035));
                                        if ((1.0 / mix(_5914, _6227.z, _6035)) > texelFetch(tex11, ivec2(int(_6039.x), int(_6039.y)), 0).w)
                                        {
                                            _5840 = _5836;
                                            _5841 = _6035;
                                        }
                                        else
                                        {
                                            _5840 = _6035;
                                            _5841 = _5837;
                                        }
                                        _5836 = _5840;
                                        _5837 = _5841;
                                        _5838++;
                                        continue;
                                    }
                                    float _6057 = 1.0 / mix(_5914, _6227.z, _5836);
                                    float _6060 = 1.0 / mix(_5914, _6227.z, _5837);
                                    vec2 _6065 = mix(_5901, _6227.xy, vec2(_5837));
                                    if ((_6060 - texelFetch(tex11, ivec2(int(_6065.x), int(_6065.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_6060 - _6057)))
                                    {
                                        vec2 _6311 = mix(_5901, _6227.xy, vec2(_5836)) - vec2(0.5);
                                        vec2 _6312 = floor(_6311);
                                        vec2 _6313 = _6311 - _6312;
                                        vec2 _6315 = _6312 + vec2(0.5);
                                        vec2 _6317 = _6312 + vec2(1.5, 0.5);
                                        float _6319 = _6313.x;
                                        vec2 _6321 = _6312 + vec2(0.5, 1.5);
                                        vec2 _6323 = _6312 + vec2(1.5);
                                        float _6075 = _6057 - mix(mix(texelFetch(tex11, ivec2(int(_6315.x), int(_6315.y)), 0).w, texelFetch(tex11, ivec2(int(_6317.x), int(_6317.y)), 0).w, _6319), mix(texelFetch(tex11, ivec2(int(_6321.x), int(_6321.y)), 0).w, texelFetch(tex11, ivec2(int(_6323.x), int(_6323.y)), 0).w, _6319), _6313.y);
                                        vec2 _6379 = mix(_5901, _6227.xy, vec2(_5837)) - vec2(0.5);
                                        vec2 _6380 = floor(_6379);
                                        vec2 _6381 = _6379 - _6380;
                                        vec2 _6383 = _6380 + vec2(0.5);
                                        vec2 _6385 = _6380 + vec2(1.5, 0.5);
                                        float _6387 = _6381.x;
                                        vec2 _6389 = _6380 + vec2(0.5, 1.5);
                                        vec2 _6391 = _6380 + vec2(1.5);
                                        float _6080 = _6060 - mix(mix(texelFetch(tex11, ivec2(int(_6383.x), int(_6383.y)), 0).w, texelFetch(tex11, ivec2(int(_6385.x), int(_6385.y)), 0).w, _6387), mix(texelFetch(tex11, ivec2(int(_6389.x), int(_6389.y)), 0).w, texelFetch(tex11, ivec2(int(_6391.x), int(_6391.y)), 0).w, _6387), _6381.y);
                                        if (_6080 > _6075)
                                        {
                                            _5821 = max(_5836 + ((_5837 - _5836) * clamp((-_6075) / (_6080 - _6075), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _5821 = _5837;
                                        }
                                        _5827 = _5821;
                                        break;
                                    }
                                }
                                bool _6100 = _6004 <= 0.0;
                                if (_5820)
                                {
                                    _5839 = _6100;
                                }
                                else
                                {
                                    _5839 = false;
                                }
                                _5820 = _5839;
                                _5821 = _6283;
                                _5817 = _6100;
                            }
                            if (_5820)
                            {
                                _5824 = _5827;
                            }
                            _5819 = _5833;
                            _5822 = _5828;
                            _5823 = _5827;
                            _5825++;
                            continue;
                        }
                        if (_5827 < 0.0)
                        {
                            float _6450 = _5757.z;
                            float _6451 = _5889.z - _6450;
                            float _6444;
                            if (abs(_6451) > 9.9999997473787516355514526367188e-05)
                            {
                                _6444 = clamp(((1.0 / mix(_5914, _6227.z, _5824)) - _6450) / _6451, 0.0, 1.0);
                            }
                            else
                            {
                                _6444 = _5824;
                            }
                            float _6461 = _6444 * _5818;
                            _16619 = _6461;
                            _16579 = _16615;
                            _16580 = _16616;
                            _16581 = _16617;
                            _16582 = _16618;
                            _16583 = _6461;
                            break;
                        }
                        vec2 _16644 = mix(_5901, _6227.xy, vec2(_5827));
                        float _16645 = 1.0 / mix(_5914, _6227.z, _5827);
                        float _6468 = _5757.z;
                        float _6469 = _5889.z - _6468;
                        float _6462;
                        if (abs(_6469) > 9.9999997473787516355514526367188e-05)
                        {
                            _6462 = clamp(((1.0 / mix(_5914, _6227.z, _5827)) - _6468) / _6469, 0.0, 1.0);
                        }
                        else
                        {
                            _6462 = _5827;
                        }
                        float _6479 = _6462 * _5818;
                        float _16646 = _6479;
                        float _16648 = _6479;
                        vec2 _6146 = min(_16644 - SceneWater_1.gWaterSsr.viewport.xy, _5899 - _16644) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _5828 = clamp(min(_6146.x, _6146.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _5828 = 1.0;
                        }
                        _16579 = _16644;
                        _16580 = _16645;
                        _16581 = _16646;
                        _16582 = ((_5828 * clamp((_5872 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_16646 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _5688));
                        _16583 = _16648;
                        break;
                    } while(false);
                    vec3 _16545;
                    bool _16546;
                    do
                    {
                        vec3 _16558 = _5123;
                        bool _16559 = false;
                        if (_16581 > 0.0)
                        {
                            vec3 _6493 = (_5380 + (_5123 * _16581)) - SceneWater_1.gWaterProbe.xyz;
                            float _6494 = length(_6493);
                            if (_6494 > 0.5)
                            {
                                vec3 _6498 = _6493 / vec3(_6494);
                                _16558 = _6498;
                                _16545 = _6498;
                                _16546 = _16559;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _6526;
                            do
                            {
                                vec3 _6527 = _5380;
                                int _6536 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_6536 == 1)
                                {
                                    vec3 _6546 = _6527;
                                    vec2 _6552 = abs(_6546.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _6557 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_6552.x, _6552.y));
                                    if (_6557 <= 0.0)
                                    {
                                        _6526 = _5123;
                                        break;
                                    }
                                    vec3 _6562 = _6527;
                                    _6562.z = clamp(_6562.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _6527 = _6562;
                                    float _6528;
                                    if (abs(_5123.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _6528 = _5123.x;
                                    }
                                    else
                                    {
                                        _6528 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _6529;
                                    if (abs(_5123.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _6529 = _5123.y;
                                    }
                                    else
                                    {
                                        _6529 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _6530;
                                    if (abs(_5123.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _6530 = _5123.z;
                                    }
                                    else
                                    {
                                        _6530 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _6587 = _6528;
                                    vec3 _6590 = vec3(_6587, _6529, _6530);
                                    vec3 _6597 = max((SceneWater_1.gWaterBoxMax.xyz - _6527) / _6590, (SceneWater_1.gWaterBoxMin.xyz - _6527) / _6590);
                                    float _6602 = min(_6597.x, min(_6597.y, _6597.z));
                                    if (_6602 <= 0.0)
                                    {
                                        _6526 = _5123;
                                        break;
                                    }
                                    vec3 _6610 = normalize((_6527 + (_5123 * _6602)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_5123.z > 0.0)
                                    {
                                        _6528 = _6557 * clamp((_6610.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _6528 = _6557;
                                    }
                                    _6526 = normalize(mix(_5123, _6610, vec3(_6528)));
                                    break;
                                }
                                if (_6536 == 2)
                                {
                                    vec3 _6634;
                                    do
                                    {
                                        vec3 _6638 = _6527 - SceneWater_1.gWaterProbe.xyz;
                                        float _6639 = dot(_6638, _5123);
                                        float _6642 = dot(_6638, _6638) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_6642 >= 0.0)
                                        {
                                            _6634 = _5123;
                                            break;
                                        }
                                        _6634 = normalize(_6638 + (_5123 * ((-_6639) + sqrt(max((_6639 * _6639) - _6642, 0.0)))));
                                        break;
                                    } while(false);
                                    _6526 = _6634;
                                    break;
                                }
                                _6526 = _5123;
                                break;
                            } while(false);
                            _16558 = _6526;
                            _16545 = _6526;
                            _16546 = _16559;
                            break;
                        }
                        _6657 = false;
                        vec3 _6483;
                        bool _6658;
                        do
                        {
                            _6483 = _5123;
                            float _6808 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _6672 = _5380 - SceneWater_1.gWaterProbe.xyz;
                            float _6674 = max(length(_6672), 0.5);
                            float _6659;
                            if (length(_6672) > 0.5)
                            {
                                _6659 = length(_6672) - textureLod(tex10, vec3(_6672.xzy), 0.0).w;
                            }
                            else
                            {
                                _6659 = -1.0;
                            }
                            float _6660;
                            if (_16583 > 0.0)
                            {
                                vec3 _6686 = _6672 + (_5123 * _16583);
                                vec3 _6839 = vec3(_6686.xzy);
                                vec3 _6841;
                                do
                                {
                                    vec3 _6845 = abs(_6839);
                                    float _6846 = _6845.x;
                                    float _6847 = _6845.y;
                                    float _6850 = max(_6846, max(_6847, _6845.z));
                                    vec3 _6852 = _6839 / vec3(_6850);
                                    vec3 _6867 = (((min(floor(((_6852 * 0.5) + vec3(0.5)) * _6808), vec3(_6808 - 1.0)) + vec3(0.5)) / vec3(_6808)) * 2.0) - vec3(1.0);
                                    if (_6846 >= _6850)
                                    {
                                        _6841 = vec3(_6852.x, _6867.yz);
                                        break;
                                    }
                                    if (_6847 >= _6850)
                                    {
                                        _6841 = vec3(_6867.x, _6852.y, _6867.z);
                                        break;
                                    }
                                    _6841 = vec3(_6867.xy, _6852.z);
                                    break;
                                } while(false);
                                _6659 = _16583;
                                _6660 = length(_6686) - textureLod(tex10, _6841, 0.0).w;
                            }
                            else
                            {
                                float _6683 = _6659;
                                _6659 = 0.0;
                                _6660 = _6683;
                            }
                            int _6661 = 1;
                            bool _6662;
                            float _6667;
                            vec3 _6905;
                            vec3 _6969;
                            for (;;)
                            {
                                bool _6691_ladder_break = false;
                                do
                                {
                                    if (!(_6661 <= 12))
                                    {
                                        _6691_ladder_break = true;
                                        break;
                                    }
                                    float _6700 = float(_6661) * 0.07916666567325592041015625;
                                    float _6703 = (_6674 * _6700) / (1.0 - _6700);
                                    if (_6703 <= _6659)
                                    {
                                        break;
                                    }
                                    vec3 _6709 = _6672 + (_5123 * _6703);
                                    vec3 _6903 = vec3(_6709.xzy);
                                    do
                                    {
                                        vec3 _6909 = abs(_6903);
                                        float _6910 = _6909.x;
                                        float _6911 = _6909.y;
                                        float _6914 = max(_6910, max(_6911, _6909.z));
                                        vec3 _6916 = _6903 / vec3(_6914);
                                        vec3 _6931 = (((min(floor(((_6916 * 0.5) + vec3(0.5)) * _6808), vec3(_6808 - 1.0)) + vec3(0.5)) / vec3(_6808)) * 2.0) - vec3(1.0);
                                        if (_6910 >= _6914)
                                        {
                                            _6905 = vec3(_6916.x, _6931.yz);
                                            break;
                                        }
                                        if (_6911 >= _6914)
                                        {
                                            _6905 = vec3(_6931.x, _6916.y, _6931.z);
                                            break;
                                        }
                                        _6905 = vec3(_6931.xy, _6916.z);
                                        break;
                                    } while(false);
                                    float _6897 = length(_6709) - textureLod(tex10, _6905, 0.0).w;
                                    if (_6897 >= 0.0)
                                    {
                                        _6662 = _6660 < 0.0;
                                    }
                                    else
                                    {
                                        _6662 = false;
                                    }
                                    if (_6662)
                                    {
                                        float _6663 = _6659;
                                        float _6664 = _6703;
                                        float _6665 = _6897;
                                        int _6666 = 0;
                                        for (;;)
                                        {
                                            if (!(_6666 < 5))
                                            {
                                                break;
                                            }
                                            float _6729 = _6664;
                                            float _6731 = (_6663 + _6729) * 0.5;
                                            vec3 _6733 = _6672 + (_5123 * _6731);
                                            vec3 _6967 = vec3(_6733.xzy);
                                            do
                                            {
                                                vec3 _6973 = abs(_6967);
                                                float _6974 = _6973.x;
                                                float _6975 = _6973.y;
                                                float _6978 = max(_6974, max(_6975, _6973.z));
                                                vec3 _6980 = _6967 / vec3(_6978);
                                                vec3 _6995 = (((min(floor(((_6980 * 0.5) + vec3(0.5)) * _6808), vec3(_6808 - 1.0)) + vec3(0.5)) / vec3(_6808)) * 2.0) - vec3(1.0);
                                                if (_6974 >= _6978)
                                                {
                                                    _6969 = vec3(_6980.x, _6995.yz);
                                                    break;
                                                }
                                                if (_6975 >= _6978)
                                                {
                                                    _6969 = vec3(_6995.x, _6980.y, _6995.z);
                                                    break;
                                                }
                                                _6969 = vec3(_6995.xy, _6980.z);
                                                break;
                                            } while(false);
                                            float _6961 = length(_6733) - textureLod(tex10, _6969, 0.0).w;
                                            if (_6961 >= 0.0)
                                            {
                                                _6664 = _6731;
                                                _6665 = _6961;
                                            }
                                            else
                                            {
                                                _6663 = _6731;
                                            }
                                            _6666++;
                                            continue;
                                        }
                                        vec3 _6747 = _6672 + (_5123 * _6664);
                                        if (_6665 <= ((0.5 + ((length(_6747) * 12.0) / _6808)) + (_6664 - _6663)))
                                        {
                                            vec3 _6762 = _6672 + (_5123 * _6663);
                                            float _7024 = length(_6762) - textureLod(tex10, vec3(_6762.xzy), 0.0).w;
                                            float _7039 = length(_6747) - textureLod(tex10, vec3(_6747.xzy), 0.0).w;
                                            if (_7039 > _7024)
                                            {
                                                _6667 = max(_6663 + ((_6664 - _6663) * clamp((-_7024) / (_7039 - _7024), -1.0, 2.0)), 0.5 * _6664);
                                            }
                                            else
                                            {
                                                _6667 = _6664;
                                            }
                                            _6483 = _6672 + (_5123 * _6667);
                                            _6657 = true;
                                            _6658 = true;
                                            _6691_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _6659 = _6703;
                                    _6660 = _6897;
                                    break;
                                } while(false);
                                if (_6691_ladder_break)
                                {
                                    break;
                                }
                                _6661++;
                                continue;
                            }
                            if (_6657)
                            {
                                break;
                            }
                            _6657 = true;
                            _6658 = false;
                            break;
                        } while(false);
                        if (_6658)
                        {
                            vec3 _6513 = normalize(_6483);
                            _16558 = _6513;
                            _16545 = _6513;
                            _16546 = _16559;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _16559 = true;
                            vec3 _7047;
                            do
                            {
                                vec3 _7051 = _5380 - SceneWater_1.gWaterFarProbe.xyz;
                                float _7052 = dot(_7051, _5123);
                                float _7055 = dot(_7051, _7051) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_7055 >= 0.0)
                                {
                                    _7047 = _5123;
                                    break;
                                }
                                _7047 = normalize(_7051 + (_5123 * ((-_7052) + sqrt(max((_7052 * _7052) - _7055, 0.0)))));
                                break;
                            } while(false);
                            _16558 = _7047;
                        }
                        _16545 = _16558;
                        _16546 = _16559;
                        break;
                    } while(false);
                    vec3 _7075 = vec3(_16545.xzy);
                    float _7090 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _7092;
                    do
                    {
                        if (_16546)
                        {
                            _7092 = textureLod(tex14, _7075, _7090);
                            break;
                        }
                        _7092 = textureLod(tex10, _7075, _7090);
                        break;
                    } while(false);
                    vec3 _5124;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _7112 = vec2(max(_5688, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _16518 = _5123;
                        vec3 _16519 = _5156;
                        vec2 _16522 = _7112 * _7112;
                        vec3 _7119 = _5156 - (_5123 * dot(_5156, _5123));
                        float _7120 = length(_7119);
                        vec3 _7107;
                        if (_7120 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_5123.z) < 0.89999997615814208984375)
                            {
                                _7107 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _7107 = vec3(1.0, 0.0, 0.0);
                            }
                            _7107 = normalize(cross(cross(_5123, _7107), _5123));
                        }
                        else
                        {
                            _7107 = _7119 / vec3(_7120);
                        }
                        vec3 _7141 = cross(_5123, _7107);
                        int _5125 = 0;
                        _5124 = _7092.xyz;
                        vec3 _7151;
                        bool _7152;
                        vec3 _7153;
                        for (;;)
                        {
                            if (!(_5125 < 32))
                            {
                                break;
                            }
                            if (_5125 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _7158 = SceneWater_1.gWaterLights.data[_5125].xyz - _5380;
                                float _7159 = length(_7158);
                                if (_7159 < 0.00999999977648258209228515625)
                                {
                                    _7151 = vec3(0.0);
                                    break;
                                }
                                vec3 _7164 = _7158 / vec3(_7159);
                                float _7166 = dot(_7164, _16518);
                                float _7170 = clamp(dot(_7164, _16519) * 20.0, 0.0, 1.0);
                                if (_7166 < 0.001000000047497451305389404296875)
                                {
                                    _7152 = true;
                                }
                                else
                                {
                                    _7152 = _7170 <= 0.0;
                                }
                                if (_7152)
                                {
                                    _7151 = vec3(0.0);
                                    break;
                                }
                                float _7182 = atan(SceneWater_1.gWaterLights.data[_5125].w / max(_7159, 5.0));
                                float _7183 = _7182 * _7182;
                                vec2 _7186 = _16522 + vec2(_7183);
                                vec2 _7193 = vec2(dot(_7164, _7141), dot(_7164, _7107)) / vec2(_7166);
                                float _7194 = _7193.x;
                                float _7196 = _7186.x;
                                float _7199 = _7193.y;
                                float _7201 = _7186.y;
                                float _7203 = (1.0 + ((_7194 * _7194) / _7196)) + ((_7199 * _7199) / _7201);
                                vec3 _7214 = SceneWater_1.gWaterLightColors.data[_5125].xyz * ((_7183 * _7170) / (((((sqrt(_7196 * _7201) * _7203) * _7203) * _7166) * _7166) * _7166));
                                if (max(_7214.x, max(_7214.y, _7214.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _7151 = vec3(0.0);
                                    break;
                                }
                                vec3 _7223 = SceneWater_1.gWaterLights.data[_5125].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _7224 = length(_7223);
                                if (_7224 > 0.00999999977648258209228515625)
                                {
                                    _7153 = _7214 * clamp(((textureLod(tex10, vec3((_7223 / vec3(_7224)).xzy), 0.0).w - _7224) / max(SceneWater_1.gWaterLightColors.data[_5125].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _7153 = _7214;
                                }
                                _7151 = _7153;
                                break;
                            } while(false);
                            _5125++;
                            _5124 += _7151;
                            continue;
                        }
                    }
                    else
                    {
                        _5124 = _7092.xyz;
                    }
                    vec4 _7271;
                    do
                    {
                        if (_16582 <= 0.0)
                        {
                            _7271 = vec4(0.0);
                            break;
                        }
                        float _7288 = ((_5688 * SceneWater_1.gWaterSsr.fade.y) * _16581) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16580, 0.0500000007450580596923828125)));
                        vec3 _7272;
                        if (false)
                        {
                            float _7304 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _7313 = clamp(log2(max(max(_7288, _7288 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _7273 = 0;
                            _7272 = vec3(0.0);
                            vec3 _7570;
                            float _7725;
                            float _7742;
                            float _7759;
                            for (;;)
                            {
                                if (!(_7273 < 4))
                                {
                                    break;
                                }
                                vec2 _7334 = vec2(_16579.x, clamp(_16579.y + ((((float(_7273) + _5795) * 0.5) - 1.0) * _7288), SceneWater_1.gWaterSsr.viewport.y, _7304));
                                _7569 = false;
                                do
                                {
                                    float _7583 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16580, 0.0500000007450580596923828125)));
                                    vec2 _7586 = _7334 / SceneWater_1.gWaterSsr.target.xy;
                                    int _7571 = 0;
                                    float _7572 = _7313;
                                    float _7573 = 1.0;
                                    vec3 _7574 = vec3(0.0);
                                    vec2 _7588 = _7334 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_7571 < 8))
                                        {
                                            break;
                                        }
                                        if (_7572 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _7602 = _7572;
                                        vec4 _7603 = textureLod(tex11, _7586, _7602);
                                        float _7730 = (0.25 + (0.0500000007450580596923828125 * _16580)) + (exp2(_7602) * _7583);
                                        float _7732 = abs(_7603.w - _16580);
                                        if (_7732 < (2.0 * _7730))
                                        {
                                            _7725 = clamp(2.0 - (_7732 / _7730), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _7725 = 0.0;
                                        }
                                        float _7610 = _7573;
                                        float _7611 = _7725 * _7610;
                                        vec3 _7615 = _7574 + (_7603.xyz * _7611);
                                        float _7617 = _7610 - _7611;
                                        if (_7617 <= 0.001000000047497451305389404296875)
                                        {
                                            _7569 = true;
                                            _7570 = _7615;
                                            break;
                                        }
                                        _7571++;
                                        _7572 -= 1.0;
                                        _7573 = _7617;
                                        _7574 = _7615;
                                        continue;
                                    }
                                    if (_7569)
                                    {
                                        break;
                                    }
                                    vec4 _7632 = textureLod(tex11, _7586, 0.0);
                                    vec4 _7575 = _7632;
                                    float _7747 = (0.25 + (0.0500000007450580596923828125 * _16580)) + _7583;
                                    float _7749 = abs(_7632.w - _16580);
                                    if (_7749 < (2.0 * _7747))
                                    {
                                        _7742 = clamp(2.0 - (_7749 / _7747), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _7742 = 0.0;
                                    }
                                    if (_7742 < 1.0)
                                    {
                                        vec2 _7638 = floor(_7588);
                                        vec2 _7639 = _7588 - _7638;
                                        int _7576 = 0;
                                        vec3 _7578 = vec3(0.0);
                                        float _7577 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_7576 < 4))
                                            {
                                                break;
                                            }
                                            int _7648 = _7576;
                                            vec2 _7654 = vec2(float(_7648 & 1), float(_7648 >> 1));
                                            vec2 _7657 = (_7638 + _7654) + vec2(0.5);
                                            vec4 _7665 = texelFetch(tex11, ivec2(int(_7657.x), int(_7657.y)), 0);
                                            vec2 _7669 = mix(vec2(1.0) - _7639, _7639, _7654);
                                            float _7764 = (0.25 + (0.0500000007450580596923828125 * _16580)) + _7583;
                                            float _7766 = abs(_7665.w - _16580);
                                            if (_7766 < (2.0 * _7764))
                                            {
                                                _7759 = clamp(2.0 - (_7766 / _7764), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _7759 = 0.0;
                                            }
                                            float _7675 = (_7669.x * _7669.y) * _7759;
                                            _7576++;
                                            _7578 += (_7665.xyz * _7675);
                                            _7577 += _7675;
                                            continue;
                                        }
                                        if (_7577 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _7695 = _7575;
                                            vec3 _7698 = mix(_7578 / vec3(_7577), _7695.xyz, vec3(_7742));
                                            vec4 _16885 = _7695;
                                            _16885.x = _7698.x;
                                            _16885.y = _7698.y;
                                            _16885.z = _7698.z;
                                            _7575 = _16885;
                                        }
                                    }
                                    _7569 = true;
                                    _7570 = _7574 + (_7575.xyz * _7573);
                                    break;
                                } while(false);
                                _7273++;
                                _7272 += _7570;
                                continue;
                            }
                            _7272 *= vec3(0.25);
                        }
                        else
                        {
                            _7362 = false;
                            vec3 _7363;
                            do
                            {
                                float _7376 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16580, 0.0500000007450580596923828125)));
                                vec2 _7379 = _16579 / SceneWater_1.gWaterSsr.target.xy;
                                int _7364 = 0;
                                float _7365 = clamp(log2(max(_7288, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _7366 = 1.0;
                                vec3 _7367 = vec3(0.0);
                                vec2 _7381 = _16579 - vec2(0.5);
                                float _7518;
                                for (;;)
                                {
                                    if (!(_7364 < 8))
                                    {
                                        break;
                                    }
                                    if (_7365 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _7395 = _7365;
                                    vec4 _7396 = textureLod(tex11, _7379, _7395);
                                    float _7523 = (0.25 + (0.0500000007450580596923828125 * _16580)) + (exp2(_7395) * _7376);
                                    float _7525 = abs(_7396.w - _16580);
                                    if (_7525 < (2.0 * _7523))
                                    {
                                        _7518 = clamp(2.0 - (_7525 / _7523), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _7518 = 0.0;
                                    }
                                    float _7403 = _7366;
                                    float _7404 = _7518 * _7403;
                                    vec3 _7408 = _7367 + (_7396.xyz * _7404);
                                    float _7410 = _7403 - _7404;
                                    if (_7410 <= 0.001000000047497451305389404296875)
                                    {
                                        _7362 = true;
                                        _7363 = _7408;
                                        break;
                                    }
                                    _7364++;
                                    _7365 -= 1.0;
                                    _7366 = _7410;
                                    _7367 = _7408;
                                    continue;
                                }
                                if (_7362)
                                {
                                    break;
                                }
                                vec4 _7425 = textureLod(tex11, _7379, 0.0);
                                vec4 _7368 = _7425;
                                float _7540 = (0.25 + (0.0500000007450580596923828125 * _16580)) + _7376;
                                float _7542 = abs(_7425.w - _16580);
                                float _7535;
                                if (_7542 < (2.0 * _7540))
                                {
                                    _7535 = clamp(2.0 - (_7542 / _7540), 0.0, 1.0);
                                }
                                else
                                {
                                    _7535 = 0.0;
                                }
                                if (_7535 < 1.0)
                                {
                                    vec2 _7431 = floor(_7381);
                                    vec2 _7432 = _7381 - _7431;
                                    int _7369 = 0;
                                    vec3 _7371 = vec3(0.0);
                                    float _7370 = 0.0;
                                    float _7552;
                                    for (;;)
                                    {
                                        if (!(_7369 < 4))
                                        {
                                            break;
                                        }
                                        int _7441 = _7369;
                                        vec2 _7447 = vec2(float(_7441 & 1), float(_7441 >> 1));
                                        vec2 _7450 = (_7431 + _7447) + vec2(0.5);
                                        vec4 _7458 = texelFetch(tex11, ivec2(int(_7450.x), int(_7450.y)), 0);
                                        vec2 _7462 = mix(vec2(1.0) - _7432, _7432, _7447);
                                        float _7557 = (0.25 + (0.0500000007450580596923828125 * _16580)) + _7376;
                                        float _7559 = abs(_7458.w - _16580);
                                        if (_7559 < (2.0 * _7557))
                                        {
                                            _7552 = clamp(2.0 - (_7559 / _7557), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _7552 = 0.0;
                                        }
                                        float _7468 = (_7462.x * _7462.y) * _7552;
                                        _7369++;
                                        _7371 += (_7458.xyz * _7468);
                                        _7370 += _7468;
                                        continue;
                                    }
                                    if (_7370 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _7488 = _7368;
                                        vec3 _7491 = mix(_7371 / vec3(_7370), _7488.xyz, vec3(_7535));
                                        vec4 _16879 = _7488;
                                        _16879.x = _7491.x;
                                        _16879.y = _7491.y;
                                        _16879.z = _7491.z;
                                        _7368 = _16879;
                                    }
                                }
                                _7362 = true;
                                _7363 = _7367 + (_7368.xyz * _7366);
                                break;
                            } while(false);
                            _7272 = _7363;
                        }
                        _7271 = vec4(_7272, _16582);
                        break;
                    } while(false);
                    vec3 _7795;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _7795 = _7271.xyz * _7271.w;
                            break;
                        }
                        _7795 = mix(_5124, _7271.xyz, vec3(_7271.w));
                        break;
                    } while(false);
                    float _5287 = 1.0 - clamp(dot(_5177, _5148), 0.0, 1.0);
                    float _5288 = _5287 * _5287;
                    float _5126;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _5126 = 1.0;
                    }
                    else
                    {
                        _5126 = _4026.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _5288) * _5288) * _5287), SceneWater_1.gWaterParams.y);
                    }
                    _4029 = max(_7795 - vec3(1.0), vec3(0.0)) * _5126;
                    vec3 _7851 = clamp(_7795, vec3(0.0), vec3(1.0));
                    vec3 _7819 = _7851 * 12.9200000762939453125;
                    vec3 _7823 = (pow(_7851, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _7813;
                    if (_7851.x <= 0.003130800090730190277099609375)
                    {
                        _7813 = _7819.x;
                    }
                    else
                    {
                        _7813 = _7823.x;
                    }
                    float _7814;
                    if (_7851.y <= 0.003130800090730190277099609375)
                    {
                        _7814 = _7819.y;
                    }
                    else
                    {
                        _7814 = _7823.y;
                    }
                    float _7815;
                    if (_7851.z <= 0.003130800090730190277099609375)
                    {
                        _7815 = _7819.z;
                    }
                    else
                    {
                        _7815 = _7823.z;
                    }
                    _4026 = vec4(vec3(_7813, _7814, _7815), _5126);
                }
            }
        }
        if (STAGES > 2)
        {
            if (S2_TEX != 0)
            {
                if (_4903 == 2)
                {
                    vec3 _7852;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _7852 = vNormal.xyz;
                    }
                    else
                    {
                        _7852 = _4042;
                    }
                    if (dot(_7852, vView.xyz) > 0.0)
                    {
                        _7852 = -_7852;
                    }
                    vec3 _8056 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8092 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8096 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8100 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8101 = cross(_8096, _8100);
                    vec3 _8110 = vec3(dot(_8056, _8101), dot(_8056, cross(_8100, _8092)), dot(_8056, cross(_8092, _8096))) / vec3(dot(_8092, _8101));
                    vec3 _7877 = -vView.xyz;
                    vec3 _8201 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8205 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8209 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8210 = cross(_8205, _8209);
                    vec3 _7879 = normalize(vec3(dot(_7877, _8210), dot(_7877, cross(_8209, _8201)), dot(_7877, cross(_8201, _8205))) / vec3(dot(_8201, _8210)));
                    vec3 _8310 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8314 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8318 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8319 = cross(_8314, _8318);
                    vec3 _7882 = normalize(vec3(dot(_7852, _8319), dot(_7852, cross(_8318, _8310)), dot(_7852, cross(_8310, _8314))) / vec3(dot(_8310, _8319)));
                    vec3 _7887 = normalize(vec3(_7882.xy * 0.00999999977648258209228515625, _7882.z));
                    vec3 _7853;
                    if (abs(_7887.z) < 0.89999997615814208984375)
                    {
                        _7853 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _7853 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _7896 = normalize(cross(_7853, _7887));
                    vec2 _7900 = _4889 * SceneWater_1.gWaterParams.x;
                    vec3 _7908 = normalize((_7887 + (_7896 * _7900.x)) + (cross(_7887, _7896) * _7900.y));
                    vec3 _7910 = reflect(-_7879, _7908);
                    float _7911 = dot(_7910, _7887);
                    vec3 _7854;
                    if (_7911 < 0.0)
                    {
                        _7854 = normalize(_7910 - (_7887 * (2.0 * _7911)));
                    }
                    else
                    {
                        _7854 = _7910;
                    }
                    float _8418 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _8439 = vec4(_8110, 1.0);
                    vec3 _8447 = vec3(dot(_8439, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_8439, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_8439, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _8486 = _8447 + (vec3(dot(_7887, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_7887, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_7887, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_8447.z))));
                    vec3 _7935 = normalize(vec3(dot(_7854, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_7854, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_7854, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _8524 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _16321;
                    float _16322;
                    float _16323;
                    float _16324;
                    float _16325;
                    do
                    {
                        vec2 _16357 = vec2(0.0);
                        float _16358 = 0.0;
                        float _16359 = 0.0;
                        float _16360 = 0.0;
                        float _16361 = 0.0;
                        bool _8546;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _8546 = true;
                        }
                        else
                        {
                            _8546 = _8418 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_8546)
                        {
                            _8546 = true;
                        }
                        else
                        {
                            _8546 = _8486.z <= 0.0500000007450580596923828125;
                        }
                        if (_8546)
                        {
                            _16321 = _16357;
                            _16322 = _16358;
                            _16323 = _16359;
                            _16324 = _16360;
                            _16325 = _16361;
                            break;
                        }
                        float _8601 = _7935.z;
                        float _8547;
                        if (_8601 < 0.0)
                        {
                            _8547 = min(SceneWater_1.gWaterSsr.params.z, (_8486.z - 0.0500000007450580596923828125) / (-_8601));
                        }
                        else
                        {
                            _8547 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_8547 <= 0.0)
                        {
                            _16321 = _16357;
                            _16322 = _16358;
                            _16323 = _16359;
                            _16324 = _16360;
                            _16325 = _16361;
                            break;
                        }
                        vec3 _8618 = _8486 + (_7935 * _8547);
                        float _8907 = _8486.z;
                        vec3 _8928 = vec3((((vec2(((_8486.x * SceneWater_1.gWaterSsr.projection.x) / _8907) + SceneWater_1.gWaterSsr.projection.z, -(((_8486.y * SceneWater_1.gWaterSsr.projection.y) / _8907) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _8907);
                        float _8935 = _8618.z;
                        vec3 _8956 = vec3((((vec2(((_8618.x * SceneWater_1.gWaterSsr.projection.x) / _8935) + SceneWater_1.gWaterSsr.projection.z, -(((_8618.y * SceneWater_1.gWaterSsr.projection.y) / _8935) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _8935);
                        vec2 _8628 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _8630 = _8928.xy;
                        vec2 _8631 = _8956.xy - _8630;
                        float _8632 = length(_8631);
                        float _8960 = _8631.x;
                        float _8957;
                        if (_8960 > 0.0)
                        {
                            _8957 = min(1.0, (_8628.x - _8928.x) / _8960);
                        }
                        else
                        {
                            if (_8960 < 0.0)
                            {
                                _8957 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _8928.x) / _8960);
                            }
                            else
                            {
                                _8957 = 1.0;
                            }
                        }
                        float _8979 = _8631.y;
                        if (_8979 > 0.0)
                        {
                            _8957 = min(_8957, (_8628.y - _8928.y) / _8979);
                        }
                        else
                        {
                            if (_8979 < 0.0)
                            {
                                _8957 = min(_8957, (SceneWater_1.gWaterSsr.viewport.y - _8928.y) / _8979);
                            }
                        }
                        float _9000 = max(_8957, 0.0);
                        if ((_8632 * _9000) < 1.5)
                        {
                            _16321 = _16357;
                            _16322 = _16358;
                            _16323 = _16359;
                            _16324 = _16360;
                            _16325 = _16361;
                            break;
                        }
                        int _8641 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _8550 = -1.0;
                        _8546 = true;
                        bool _8548 = false;
                        float _8551 = _8486.z;
                        float _8552 = 0.0;
                        bool _8549 = true;
                        float _8553 = 0.0;
                        int _8554 = 0;
                        int _8555 = 0;
                        float _8643 = _8928.z;
                        float _8648 = float(_8641);
                        float _8652 = _8956.z - _8643;
                        float _8556;
                        float _8557;
                        bool _8558;
                        bool _8559;
                        bool _8560;
                        bool _8561;
                        bool _8562;
                        bool _8563;
                        bool _8564;
                        bool _8568;
                        float _8569;
                        float _8570;
                        for (;;)
                        {
                            if (!(_8554 < 128))
                            {
                                _8556 = -1.0;
                                break;
                            }
                            if (_8555 >= _8641)
                            {
                                _8556 = -1.0;
                                break;
                            }
                            float _8671 = (((float(_8555) + 1.0) - _8524) / _8648) * _9000;
                            float _8673 = 1.0 / mix(_8643, _8956.z, _8671);
                            float _8676 = (_8550 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_8546)
                            {
                                _8558 = !_8548;
                            }
                            else
                            {
                                _8558 = false;
                            }
                            if (_8558)
                            {
                                _8559 = _8550 > 0.0;
                            }
                            else
                            {
                                _8559 = false;
                            }
                            if (_8559)
                            {
                                _8560 = _8551 < _8676;
                            }
                            else
                            {
                                _8560 = false;
                            }
                            if (_8560)
                            {
                                _8561 = _8676 < _8673;
                            }
                            else
                            {
                                _8561 = false;
                            }
                            if (_8561)
                            {
                                float _8706 = ((1.0 / _8676) - _8643) / _8652;
                                if (_8706 > _8552)
                                {
                                    _8562 = _8706 < _8671;
                                }
                                else
                                {
                                    _8562 = false;
                                }
                                if (_8562)
                                {
                                    _8556 = _8706;
                                    _8557 = _8676;
                                }
                                else
                                {
                                    _8556 = _8671;
                                    _8557 = _8673;
                                }
                            }
                            else
                            {
                                _8562 = _8561;
                                _8556 = _8671;
                                _8557 = _8673;
                            }
                            if (!_8562)
                            {
                                _8555++;
                            }
                            if ((_8556 * _8632) >= 1.5)
                            {
                                float _8728 = _8556;
                                vec2 _8730 = mix(_8630, _8956.xy, vec2(_8728));
                                vec4 _9010 = texelFetch(tex11, ivec2(int(_8730.x), int(_8730.y)), 0);
                                float _9012 = _9010.w;
                                float _8733 = _8557 - _9012;
                                if (_8733 > 0.0)
                                {
                                    _8563 = _8546;
                                }
                                else
                                {
                                    _8563 = false;
                                }
                                if (_8563)
                                {
                                    _8564 = _8733 < (SceneWater_1.gWaterSsr.params.y + abs(_8557 - _8551));
                                }
                                else
                                {
                                    _8564 = false;
                                }
                                if (_8564)
                                {
                                    float _8565 = _8552;
                                    float _8566 = _8556;
                                    int _8567 = 0;
                                    for (;;)
                                    {
                                        if (!(_8567 < 5))
                                        {
                                            break;
                                        }
                                        float _8764 = (_8565 + _8566) * 0.5;
                                        vec2 _8768 = mix(_8630, _8956.xy, vec2(_8764));
                                        if ((1.0 / mix(_8643, _8956.z, _8764)) > texelFetch(tex11, ivec2(int(_8768.x), int(_8768.y)), 0).w)
                                        {
                                            _8569 = _8565;
                                            _8570 = _8764;
                                        }
                                        else
                                        {
                                            _8569 = _8764;
                                            _8570 = _8566;
                                        }
                                        _8565 = _8569;
                                        _8566 = _8570;
                                        _8567++;
                                        continue;
                                    }
                                    float _8786 = 1.0 / mix(_8643, _8956.z, _8565);
                                    float _8789 = 1.0 / mix(_8643, _8956.z, _8566);
                                    vec2 _8794 = mix(_8630, _8956.xy, vec2(_8566));
                                    if ((_8789 - texelFetch(tex11, ivec2(int(_8794.x), int(_8794.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_8789 - _8786)))
                                    {
                                        vec2 _9040 = mix(_8630, _8956.xy, vec2(_8565)) - vec2(0.5);
                                        vec2 _9041 = floor(_9040);
                                        vec2 _9042 = _9040 - _9041;
                                        vec2 _9044 = _9041 + vec2(0.5);
                                        vec2 _9046 = _9041 + vec2(1.5, 0.5);
                                        float _9048 = _9042.x;
                                        vec2 _9050 = _9041 + vec2(0.5, 1.5);
                                        vec2 _9052 = _9041 + vec2(1.5);
                                        float _8804 = _8786 - mix(mix(texelFetch(tex11, ivec2(int(_9044.x), int(_9044.y)), 0).w, texelFetch(tex11, ivec2(int(_9046.x), int(_9046.y)), 0).w, _9048), mix(texelFetch(tex11, ivec2(int(_9050.x), int(_9050.y)), 0).w, texelFetch(tex11, ivec2(int(_9052.x), int(_9052.y)), 0).w, _9048), _9042.y);
                                        vec2 _9108 = mix(_8630, _8956.xy, vec2(_8566)) - vec2(0.5);
                                        vec2 _9109 = floor(_9108);
                                        vec2 _9110 = _9108 - _9109;
                                        vec2 _9112 = _9109 + vec2(0.5);
                                        vec2 _9114 = _9109 + vec2(1.5, 0.5);
                                        float _9116 = _9110.x;
                                        vec2 _9118 = _9109 + vec2(0.5, 1.5);
                                        vec2 _9120 = _9109 + vec2(1.5);
                                        float _8809 = _8789 - mix(mix(texelFetch(tex11, ivec2(int(_9112.x), int(_9112.y)), 0).w, texelFetch(tex11, ivec2(int(_9114.x), int(_9114.y)), 0).w, _9116), mix(texelFetch(tex11, ivec2(int(_9118.x), int(_9118.y)), 0).w, texelFetch(tex11, ivec2(int(_9120.x), int(_9120.y)), 0).w, _9116), _9110.y);
                                        if (_8809 > _8804)
                                        {
                                            _8550 = max(_8565 + ((_8566 - _8565) * clamp((-_8804) / (_8809 - _8804), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _8550 = _8566;
                                        }
                                        _8556 = _8550;
                                        break;
                                    }
                                }
                                bool _8829 = _8733 <= 0.0;
                                if (_8549)
                                {
                                    _8568 = _8829;
                                }
                                else
                                {
                                    _8568 = false;
                                }
                                _8549 = _8568;
                                _8550 = _9012;
                                _8546 = _8829;
                            }
                            if (_8549)
                            {
                                _8553 = _8556;
                            }
                            _8548 = _8562;
                            _8551 = _8557;
                            _8552 = _8556;
                            _8554++;
                            continue;
                        }
                        if (_8556 < 0.0)
                        {
                            float _9179 = _8486.z;
                            float _9180 = _8618.z - _9179;
                            float _9173;
                            if (abs(_9180) > 9.9999997473787516355514526367188e-05)
                            {
                                _9173 = clamp(((1.0 / mix(_8643, _8956.z, _8553)) - _9179) / _9180, 0.0, 1.0);
                            }
                            else
                            {
                                _9173 = _8553;
                            }
                            float _9190 = _9173 * _8547;
                            _16361 = _9190;
                            _16321 = _16357;
                            _16322 = _16358;
                            _16323 = _16359;
                            _16324 = _16360;
                            _16325 = _9190;
                            break;
                        }
                        vec2 _16386 = mix(_8630, _8956.xy, vec2(_8556));
                        float _16387 = 1.0 / mix(_8643, _8956.z, _8556);
                        float _9197 = _8486.z;
                        float _9198 = _8618.z - _9197;
                        float _9191;
                        if (abs(_9198) > 9.9999997473787516355514526367188e-05)
                        {
                            _9191 = clamp(((1.0 / mix(_8643, _8956.z, _8556)) - _9197) / _9198, 0.0, 1.0);
                        }
                        else
                        {
                            _9191 = _8556;
                        }
                        float _9208 = _9191 * _8547;
                        float _16388 = _9208;
                        float _16390 = _9208;
                        vec2 _8875 = min(_16386 - SceneWater_1.gWaterSsr.viewport.xy, _8628 - _16386) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _8557 = clamp(min(_8875.x, _8875.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _8557 = 1.0;
                        }
                        _16321 = _16386;
                        _16322 = _16387;
                        _16323 = _16388;
                        _16324 = ((_8557 * clamp((_8601 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_16388 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _8418));
                        _16325 = _16390;
                        break;
                    } while(false);
                    vec3 _16287;
                    bool _16288;
                    do
                    {
                        vec3 _16300 = _7854;
                        bool _16301 = false;
                        if (_16323 > 0.0)
                        {
                            vec3 _9222 = (_8110 + (_7854 * _16323)) - SceneWater_1.gWaterProbe.xyz;
                            float _9223 = length(_9222);
                            if (_9223 > 0.5)
                            {
                                vec3 _9227 = _9222 / vec3(_9223);
                                _16300 = _9227;
                                _16287 = _9227;
                                _16288 = _16301;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _9255;
                            do
                            {
                                vec3 _9256 = _8110;
                                int _9265 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_9265 == 1)
                                {
                                    vec3 _9275 = _9256;
                                    vec2 _9281 = abs(_9275.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _9286 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_9281.x, _9281.y));
                                    if (_9286 <= 0.0)
                                    {
                                        _9255 = _7854;
                                        break;
                                    }
                                    vec3 _9291 = _9256;
                                    _9291.z = clamp(_9291.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _9256 = _9291;
                                    float _9257;
                                    if (abs(_7854.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _9257 = _7854.x;
                                    }
                                    else
                                    {
                                        _9257 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _9258;
                                    if (abs(_7854.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _9258 = _7854.y;
                                    }
                                    else
                                    {
                                        _9258 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _9259;
                                    if (abs(_7854.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _9259 = _7854.z;
                                    }
                                    else
                                    {
                                        _9259 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _9316 = _9257;
                                    vec3 _9319 = vec3(_9316, _9258, _9259);
                                    vec3 _9326 = max((SceneWater_1.gWaterBoxMax.xyz - _9256) / _9319, (SceneWater_1.gWaterBoxMin.xyz - _9256) / _9319);
                                    float _9331 = min(_9326.x, min(_9326.y, _9326.z));
                                    if (_9331 <= 0.0)
                                    {
                                        _9255 = _7854;
                                        break;
                                    }
                                    vec3 _9339 = normalize((_9256 + (_7854 * _9331)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_7854.z > 0.0)
                                    {
                                        _9257 = _9286 * clamp((_9339.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _9257 = _9286;
                                    }
                                    _9255 = normalize(mix(_7854, _9339, vec3(_9257)));
                                    break;
                                }
                                if (_9265 == 2)
                                {
                                    vec3 _9363;
                                    do
                                    {
                                        vec3 _9367 = _9256 - SceneWater_1.gWaterProbe.xyz;
                                        float _9368 = dot(_9367, _7854);
                                        float _9371 = dot(_9367, _9367) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_9371 >= 0.0)
                                        {
                                            _9363 = _7854;
                                            break;
                                        }
                                        _9363 = normalize(_9367 + (_7854 * ((-_9368) + sqrt(max((_9368 * _9368) - _9371, 0.0)))));
                                        break;
                                    } while(false);
                                    _9255 = _9363;
                                    break;
                                }
                                _9255 = _7854;
                                break;
                            } while(false);
                            _16300 = _9255;
                            _16287 = _9255;
                            _16288 = _16301;
                            break;
                        }
                        _9386 = false;
                        vec3 _9212;
                        bool _9387;
                        do
                        {
                            _9212 = _7854;
                            float _9537 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _9401 = _8110 - SceneWater_1.gWaterProbe.xyz;
                            float _9403 = max(length(_9401), 0.5);
                            float _9388;
                            if (length(_9401) > 0.5)
                            {
                                _9388 = length(_9401) - textureLod(tex10, vec3(_9401.xzy), 0.0).w;
                            }
                            else
                            {
                                _9388 = -1.0;
                            }
                            float _9389;
                            if (_16325 > 0.0)
                            {
                                vec3 _9415 = _9401 + (_7854 * _16325);
                                vec3 _9568 = vec3(_9415.xzy);
                                vec3 _9570;
                                do
                                {
                                    vec3 _9574 = abs(_9568);
                                    float _9575 = _9574.x;
                                    float _9576 = _9574.y;
                                    float _9579 = max(_9575, max(_9576, _9574.z));
                                    vec3 _9581 = _9568 / vec3(_9579);
                                    vec3 _9596 = (((min(floor(((_9581 * 0.5) + vec3(0.5)) * _9537), vec3(_9537 - 1.0)) + vec3(0.5)) / vec3(_9537)) * 2.0) - vec3(1.0);
                                    if (_9575 >= _9579)
                                    {
                                        _9570 = vec3(_9581.x, _9596.yz);
                                        break;
                                    }
                                    if (_9576 >= _9579)
                                    {
                                        _9570 = vec3(_9596.x, _9581.y, _9596.z);
                                        break;
                                    }
                                    _9570 = vec3(_9596.xy, _9581.z);
                                    break;
                                } while(false);
                                _9388 = _16325;
                                _9389 = length(_9415) - textureLod(tex10, _9570, 0.0).w;
                            }
                            else
                            {
                                float _9412 = _9388;
                                _9388 = 0.0;
                                _9389 = _9412;
                            }
                            int _9390 = 1;
                            bool _9391;
                            float _9396;
                            vec3 _9634;
                            vec3 _9698;
                            for (;;)
                            {
                                bool _9420_ladder_break = false;
                                do
                                {
                                    if (!(_9390 <= 12))
                                    {
                                        _9420_ladder_break = true;
                                        break;
                                    }
                                    float _9429 = float(_9390) * 0.07916666567325592041015625;
                                    float _9432 = (_9403 * _9429) / (1.0 - _9429);
                                    if (_9432 <= _9388)
                                    {
                                        break;
                                    }
                                    vec3 _9438 = _9401 + (_7854 * _9432);
                                    vec3 _9632 = vec3(_9438.xzy);
                                    do
                                    {
                                        vec3 _9638 = abs(_9632);
                                        float _9639 = _9638.x;
                                        float _9640 = _9638.y;
                                        float _9643 = max(_9639, max(_9640, _9638.z));
                                        vec3 _9645 = _9632 / vec3(_9643);
                                        vec3 _9660 = (((min(floor(((_9645 * 0.5) + vec3(0.5)) * _9537), vec3(_9537 - 1.0)) + vec3(0.5)) / vec3(_9537)) * 2.0) - vec3(1.0);
                                        if (_9639 >= _9643)
                                        {
                                            _9634 = vec3(_9645.x, _9660.yz);
                                            break;
                                        }
                                        if (_9640 >= _9643)
                                        {
                                            _9634 = vec3(_9660.x, _9645.y, _9660.z);
                                            break;
                                        }
                                        _9634 = vec3(_9660.xy, _9645.z);
                                        break;
                                    } while(false);
                                    float _9626 = length(_9438) - textureLod(tex10, _9634, 0.0).w;
                                    if (_9626 >= 0.0)
                                    {
                                        _9391 = _9389 < 0.0;
                                    }
                                    else
                                    {
                                        _9391 = false;
                                    }
                                    if (_9391)
                                    {
                                        float _9392 = _9388;
                                        float _9393 = _9432;
                                        float _9394 = _9626;
                                        int _9395 = 0;
                                        for (;;)
                                        {
                                            if (!(_9395 < 5))
                                            {
                                                break;
                                            }
                                            float _9458 = _9393;
                                            float _9460 = (_9392 + _9458) * 0.5;
                                            vec3 _9462 = _9401 + (_7854 * _9460);
                                            vec3 _9696 = vec3(_9462.xzy);
                                            do
                                            {
                                                vec3 _9702 = abs(_9696);
                                                float _9703 = _9702.x;
                                                float _9704 = _9702.y;
                                                float _9707 = max(_9703, max(_9704, _9702.z));
                                                vec3 _9709 = _9696 / vec3(_9707);
                                                vec3 _9724 = (((min(floor(((_9709 * 0.5) + vec3(0.5)) * _9537), vec3(_9537 - 1.0)) + vec3(0.5)) / vec3(_9537)) * 2.0) - vec3(1.0);
                                                if (_9703 >= _9707)
                                                {
                                                    _9698 = vec3(_9709.x, _9724.yz);
                                                    break;
                                                }
                                                if (_9704 >= _9707)
                                                {
                                                    _9698 = vec3(_9724.x, _9709.y, _9724.z);
                                                    break;
                                                }
                                                _9698 = vec3(_9724.xy, _9709.z);
                                                break;
                                            } while(false);
                                            float _9690 = length(_9462) - textureLod(tex10, _9698, 0.0).w;
                                            if (_9690 >= 0.0)
                                            {
                                                _9393 = _9460;
                                                _9394 = _9690;
                                            }
                                            else
                                            {
                                                _9392 = _9460;
                                            }
                                            _9395++;
                                            continue;
                                        }
                                        vec3 _9476 = _9401 + (_7854 * _9393);
                                        if (_9394 <= ((0.5 + ((length(_9476) * 12.0) / _9537)) + (_9393 - _9392)))
                                        {
                                            vec3 _9491 = _9401 + (_7854 * _9392);
                                            float _9753 = length(_9491) - textureLod(tex10, vec3(_9491.xzy), 0.0).w;
                                            float _9768 = length(_9476) - textureLod(tex10, vec3(_9476.xzy), 0.0).w;
                                            if (_9768 > _9753)
                                            {
                                                _9396 = max(_9392 + ((_9393 - _9392) * clamp((-_9753) / (_9768 - _9753), -1.0, 2.0)), 0.5 * _9393);
                                            }
                                            else
                                            {
                                                _9396 = _9393;
                                            }
                                            _9212 = _9401 + (_7854 * _9396);
                                            _9386 = true;
                                            _9387 = true;
                                            _9420_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _9388 = _9432;
                                    _9389 = _9626;
                                    break;
                                } while(false);
                                if (_9420_ladder_break)
                                {
                                    break;
                                }
                                _9390++;
                                continue;
                            }
                            if (_9386)
                            {
                                break;
                            }
                            _9386 = true;
                            _9387 = false;
                            break;
                        } while(false);
                        if (_9387)
                        {
                            vec3 _9242 = normalize(_9212);
                            _16300 = _9242;
                            _16287 = _9242;
                            _16288 = _16301;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _16301 = true;
                            vec3 _9776;
                            do
                            {
                                vec3 _9780 = _8110 - SceneWater_1.gWaterFarProbe.xyz;
                                float _9781 = dot(_9780, _7854);
                                float _9784 = dot(_9780, _9780) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_9784 >= 0.0)
                                {
                                    _9776 = _7854;
                                    break;
                                }
                                _9776 = normalize(_9780 + (_7854 * ((-_9781) + sqrt(max((_9781 * _9781) - _9784, 0.0)))));
                                break;
                            } while(false);
                            _16300 = _9776;
                        }
                        _16287 = _16300;
                        _16288 = _16301;
                        break;
                    } while(false);
                    vec3 _9804 = vec3(_16287.xzy);
                    float _9819 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _9821;
                    do
                    {
                        if (_16288)
                        {
                            _9821 = textureLod(tex14, _9804, _9819);
                            break;
                        }
                        _9821 = textureLod(tex10, _9804, _9819);
                        break;
                    } while(false);
                    vec3 _7855;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _9841 = vec2(max(_8418, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _16260 = _7854;
                        vec3 _16261 = _7887;
                        vec2 _16264 = _9841 * _9841;
                        vec3 _9848 = _7887 - (_7854 * dot(_7887, _7854));
                        float _9849 = length(_9848);
                        vec3 _9836;
                        if (_9849 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_7854.z) < 0.89999997615814208984375)
                            {
                                _9836 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _9836 = vec3(1.0, 0.0, 0.0);
                            }
                            _9836 = normalize(cross(cross(_7854, _9836), _7854));
                        }
                        else
                        {
                            _9836 = _9848 / vec3(_9849);
                        }
                        vec3 _9870 = cross(_7854, _9836);
                        int _7856 = 0;
                        _7855 = _9821.xyz;
                        vec3 _9880;
                        bool _9881;
                        vec3 _9882;
                        for (;;)
                        {
                            if (!(_7856 < 32))
                            {
                                break;
                            }
                            if (_7856 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _9887 = SceneWater_1.gWaterLights.data[_7856].xyz - _8110;
                                float _9888 = length(_9887);
                                if (_9888 < 0.00999999977648258209228515625)
                                {
                                    _9880 = vec3(0.0);
                                    break;
                                }
                                vec3 _9893 = _9887 / vec3(_9888);
                                float _9895 = dot(_9893, _16260);
                                float _9899 = clamp(dot(_9893, _16261) * 20.0, 0.0, 1.0);
                                if (_9895 < 0.001000000047497451305389404296875)
                                {
                                    _9881 = true;
                                }
                                else
                                {
                                    _9881 = _9899 <= 0.0;
                                }
                                if (_9881)
                                {
                                    _9880 = vec3(0.0);
                                    break;
                                }
                                float _9911 = atan(SceneWater_1.gWaterLights.data[_7856].w / max(_9888, 5.0));
                                float _9912 = _9911 * _9911;
                                vec2 _9915 = _16264 + vec2(_9912);
                                vec2 _9922 = vec2(dot(_9893, _9870), dot(_9893, _9836)) / vec2(_9895);
                                float _9923 = _9922.x;
                                float _9925 = _9915.x;
                                float _9928 = _9922.y;
                                float _9930 = _9915.y;
                                float _9932 = (1.0 + ((_9923 * _9923) / _9925)) + ((_9928 * _9928) / _9930);
                                vec3 _9943 = SceneWater_1.gWaterLightColors.data[_7856].xyz * ((_9912 * _9899) / (((((sqrt(_9925 * _9930) * _9932) * _9932) * _9895) * _9895) * _9895));
                                if (max(_9943.x, max(_9943.y, _9943.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _9880 = vec3(0.0);
                                    break;
                                }
                                vec3 _9952 = SceneWater_1.gWaterLights.data[_7856].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _9953 = length(_9952);
                                if (_9953 > 0.00999999977648258209228515625)
                                {
                                    _9882 = _9943 * clamp(((textureLod(tex10, vec3((_9952 / vec3(_9953)).xzy), 0.0).w - _9953) / max(SceneWater_1.gWaterLightColors.data[_7856].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _9882 = _9943;
                                }
                                _9880 = _9882;
                                break;
                            } while(false);
                            _7856++;
                            _7855 += _9880;
                            continue;
                        }
                    }
                    else
                    {
                        _7855 = _9821.xyz;
                    }
                    vec4 _10000;
                    do
                    {
                        if (_16324 <= 0.0)
                        {
                            _10000 = vec4(0.0);
                            break;
                        }
                        float _10017 = ((_8418 * SceneWater_1.gWaterSsr.fade.y) * _16323) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16322, 0.0500000007450580596923828125)));
                        vec3 _10001;
                        if (false)
                        {
                            float _10033 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _10042 = clamp(log2(max(max(_10017, _10017 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _10002 = 0;
                            _10001 = vec3(0.0);
                            vec3 _10299;
                            float _10454;
                            float _10471;
                            float _10488;
                            for (;;)
                            {
                                if (!(_10002 < 4))
                                {
                                    break;
                                }
                                vec2 _10063 = vec2(_16321.x, clamp(_16321.y + ((((float(_10002) + _8524) * 0.5) - 1.0) * _10017), SceneWater_1.gWaterSsr.viewport.y, _10033));
                                _10298 = false;
                                do
                                {
                                    float _10312 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16322, 0.0500000007450580596923828125)));
                                    vec2 _10315 = _10063 / SceneWater_1.gWaterSsr.target.xy;
                                    int _10300 = 0;
                                    float _10301 = _10042;
                                    float _10302 = 1.0;
                                    vec3 _10303 = vec3(0.0);
                                    vec2 _10317 = _10063 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_10300 < 8))
                                        {
                                            break;
                                        }
                                        if (_10301 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _10331 = _10301;
                                        vec4 _10332 = textureLod(tex11, _10315, _10331);
                                        float _10459 = (0.25 + (0.0500000007450580596923828125 * _16322)) + (exp2(_10331) * _10312);
                                        float _10461 = abs(_10332.w - _16322);
                                        if (_10461 < (2.0 * _10459))
                                        {
                                            _10454 = clamp(2.0 - (_10461 / _10459), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _10454 = 0.0;
                                        }
                                        float _10339 = _10302;
                                        float _10340 = _10454 * _10339;
                                        vec3 _10344 = _10303 + (_10332.xyz * _10340);
                                        float _10346 = _10339 - _10340;
                                        if (_10346 <= 0.001000000047497451305389404296875)
                                        {
                                            _10298 = true;
                                            _10299 = _10344;
                                            break;
                                        }
                                        _10300++;
                                        _10301 -= 1.0;
                                        _10302 = _10346;
                                        _10303 = _10344;
                                        continue;
                                    }
                                    if (_10298)
                                    {
                                        break;
                                    }
                                    vec4 _10361 = textureLod(tex11, _10315, 0.0);
                                    vec4 _10304 = _10361;
                                    float _10476 = (0.25 + (0.0500000007450580596923828125 * _16322)) + _10312;
                                    float _10478 = abs(_10361.w - _16322);
                                    if (_10478 < (2.0 * _10476))
                                    {
                                        _10471 = clamp(2.0 - (_10478 / _10476), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _10471 = 0.0;
                                    }
                                    if (_10471 < 1.0)
                                    {
                                        vec2 _10367 = floor(_10317);
                                        vec2 _10368 = _10317 - _10367;
                                        int _10305 = 0;
                                        vec3 _10307 = vec3(0.0);
                                        float _10306 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_10305 < 4))
                                            {
                                                break;
                                            }
                                            int _10377 = _10305;
                                            vec2 _10383 = vec2(float(_10377 & 1), float(_10377 >> 1));
                                            vec2 _10386 = (_10367 + _10383) + vec2(0.5);
                                            vec4 _10394 = texelFetch(tex11, ivec2(int(_10386.x), int(_10386.y)), 0);
                                            vec2 _10398 = mix(vec2(1.0) - _10368, _10368, _10383);
                                            float _10493 = (0.25 + (0.0500000007450580596923828125 * _16322)) + _10312;
                                            float _10495 = abs(_10394.w - _16322);
                                            if (_10495 < (2.0 * _10493))
                                            {
                                                _10488 = clamp(2.0 - (_10495 / _10493), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _10488 = 0.0;
                                            }
                                            float _10404 = (_10398.x * _10398.y) * _10488;
                                            _10305++;
                                            _10307 += (_10394.xyz * _10404);
                                            _10306 += _10404;
                                            continue;
                                        }
                                        if (_10306 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _10424 = _10304;
                                            vec3 _10427 = mix(_10307 / vec3(_10306), _10424.xyz, vec3(_10471));
                                            vec4 _16899 = _10424;
                                            _16899.x = _10427.x;
                                            _16899.y = _10427.y;
                                            _16899.z = _10427.z;
                                            _10304 = _16899;
                                        }
                                    }
                                    _10298 = true;
                                    _10299 = _10303 + (_10304.xyz * _10302);
                                    break;
                                } while(false);
                                _10002++;
                                _10001 += _10299;
                                continue;
                            }
                            _10001 *= vec3(0.25);
                        }
                        else
                        {
                            _10091 = false;
                            vec3 _10092;
                            do
                            {
                                float _10105 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16322, 0.0500000007450580596923828125)));
                                vec2 _10108 = _16321 / SceneWater_1.gWaterSsr.target.xy;
                                int _10093 = 0;
                                float _10094 = clamp(log2(max(_10017, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _10095 = 1.0;
                                vec3 _10096 = vec3(0.0);
                                vec2 _10110 = _16321 - vec2(0.5);
                                float _10247;
                                for (;;)
                                {
                                    if (!(_10093 < 8))
                                    {
                                        break;
                                    }
                                    if (_10094 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _10124 = _10094;
                                    vec4 _10125 = textureLod(tex11, _10108, _10124);
                                    float _10252 = (0.25 + (0.0500000007450580596923828125 * _16322)) + (exp2(_10124) * _10105);
                                    float _10254 = abs(_10125.w - _16322);
                                    if (_10254 < (2.0 * _10252))
                                    {
                                        _10247 = clamp(2.0 - (_10254 / _10252), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _10247 = 0.0;
                                    }
                                    float _10132 = _10095;
                                    float _10133 = _10247 * _10132;
                                    vec3 _10137 = _10096 + (_10125.xyz * _10133);
                                    float _10139 = _10132 - _10133;
                                    if (_10139 <= 0.001000000047497451305389404296875)
                                    {
                                        _10091 = true;
                                        _10092 = _10137;
                                        break;
                                    }
                                    _10093++;
                                    _10094 -= 1.0;
                                    _10095 = _10139;
                                    _10096 = _10137;
                                    continue;
                                }
                                if (_10091)
                                {
                                    break;
                                }
                                vec4 _10154 = textureLod(tex11, _10108, 0.0);
                                vec4 _10097 = _10154;
                                float _10269 = (0.25 + (0.0500000007450580596923828125 * _16322)) + _10105;
                                float _10271 = abs(_10154.w - _16322);
                                float _10264;
                                if (_10271 < (2.0 * _10269))
                                {
                                    _10264 = clamp(2.0 - (_10271 / _10269), 0.0, 1.0);
                                }
                                else
                                {
                                    _10264 = 0.0;
                                }
                                if (_10264 < 1.0)
                                {
                                    vec2 _10160 = floor(_10110);
                                    vec2 _10161 = _10110 - _10160;
                                    int _10098 = 0;
                                    vec3 _10100 = vec3(0.0);
                                    float _10099 = 0.0;
                                    float _10281;
                                    for (;;)
                                    {
                                        if (!(_10098 < 4))
                                        {
                                            break;
                                        }
                                        int _10170 = _10098;
                                        vec2 _10176 = vec2(float(_10170 & 1), float(_10170 >> 1));
                                        vec2 _10179 = (_10160 + _10176) + vec2(0.5);
                                        vec4 _10187 = texelFetch(tex11, ivec2(int(_10179.x), int(_10179.y)), 0);
                                        vec2 _10191 = mix(vec2(1.0) - _10161, _10161, _10176);
                                        float _10286 = (0.25 + (0.0500000007450580596923828125 * _16322)) + _10105;
                                        float _10288 = abs(_10187.w - _16322);
                                        if (_10288 < (2.0 * _10286))
                                        {
                                            _10281 = clamp(2.0 - (_10288 / _10286), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _10281 = 0.0;
                                        }
                                        float _10197 = (_10191.x * _10191.y) * _10281;
                                        _10098++;
                                        _10100 += (_10187.xyz * _10197);
                                        _10099 += _10197;
                                        continue;
                                    }
                                    if (_10099 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _10217 = _10097;
                                        vec3 _10220 = mix(_10100 / vec3(_10099), _10217.xyz, vec3(_10264));
                                        vec4 _16893 = _10217;
                                        _16893.x = _10220.x;
                                        _16893.y = _10220.y;
                                        _16893.z = _10220.z;
                                        _10097 = _16893;
                                    }
                                }
                                _10091 = true;
                                _10092 = _10096 + (_10097.xyz * _10095);
                                break;
                            } while(false);
                            _10001 = _10092;
                        }
                        _10000 = vec4(_10001, _16324);
                        break;
                    } while(false);
                    vec3 _10524;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _10524 = _10000.xyz * _10000.w;
                            break;
                        }
                        _10524 = mix(_7855, _10000.xyz, vec3(_10000.w));
                        break;
                    } while(false);
                    float _8018 = 1.0 - clamp(dot(_7908, _7879), 0.0, 1.0);
                    float _8019 = _8018 * _8018;
                    float _7857;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _7857 = 1.0;
                    }
                    else
                    {
                        _7857 = _4027.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _8019) * _8019) * _8018), SceneWater_1.gWaterParams.y);
                    }
                    _4029 = max(_10524 - vec3(1.0), vec3(0.0)) * _7857;
                    vec3 _10580 = clamp(_10524, vec3(0.0), vec3(1.0));
                    vec3 _10548 = _10580 * 12.9200000762939453125;
                    vec3 _10552 = (pow(_10580, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _10542;
                    if (_10580.x <= 0.003130800090730190277099609375)
                    {
                        _10542 = _10548.x;
                    }
                    else
                    {
                        _10542 = _10552.x;
                    }
                    float _10543;
                    if (_10580.y <= 0.003130800090730190277099609375)
                    {
                        _10543 = _10548.y;
                    }
                    else
                    {
                        _10543 = _10552.y;
                    }
                    float _10544;
                    if (_10580.z <= 0.003130800090730190277099609375)
                    {
                        _10544 = _10548.z;
                    }
                    else
                    {
                        _10544 = _10552.z;
                    }
                    _4027 = vec4(vec3(_10542, _10543, _10544), _7857);
                }
            }
        }
        if (STAGES > 3)
        {
            if (S3_TEX != 0)
            {
                if (_4903 == 3)
                {
                    vec3 _10581;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _10581 = vNormal.xyz;
                    }
                    else
                    {
                        _10581 = _4042;
                    }
                    if (dot(_10581, vView.xyz) > 0.0)
                    {
                        _10581 = -_10581;
                    }
                    vec3 _10785 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10821 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10825 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10829 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10830 = cross(_10825, _10829);
                    vec3 _10839 = vec3(dot(_10785, _10830), dot(_10785, cross(_10829, _10821)), dot(_10785, cross(_10821, _10825))) / vec3(dot(_10821, _10830));
                    vec3 _10606 = -vView.xyz;
                    vec3 _10930 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10934 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10938 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10939 = cross(_10934, _10938);
                    vec3 _10608 = normalize(vec3(dot(_10606, _10939), dot(_10606, cross(_10938, _10930)), dot(_10606, cross(_10930, _10934))) / vec3(dot(_10930, _10939)));
                    vec3 _11039 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _11043 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _11047 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _11048 = cross(_11043, _11047);
                    vec3 _10611 = normalize(vec3(dot(_10581, _11048), dot(_10581, cross(_11047, _11039)), dot(_10581, cross(_11039, _11043))) / vec3(dot(_11039, _11048)));
                    vec3 _10616 = normalize(vec3(_10611.xy * 0.00999999977648258209228515625, _10611.z));
                    vec3 _10582;
                    if (abs(_10616.z) < 0.89999997615814208984375)
                    {
                        _10582 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _10582 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _10625 = normalize(cross(_10582, _10616));
                    vec2 _10629 = _4890 * SceneWater_1.gWaterParams.x;
                    vec3 _10637 = normalize((_10616 + (_10625 * _10629.x)) + (cross(_10616, _10625) * _10629.y));
                    vec3 _10639 = reflect(-_10608, _10637);
                    float _10640 = dot(_10639, _10616);
                    vec3 _10583;
                    if (_10640 < 0.0)
                    {
                        _10583 = normalize(_10639 - (_10616 * (2.0 * _10640)));
                    }
                    else
                    {
                        _10583 = _10639;
                    }
                    float _11147 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _11168 = vec4(_10839, 1.0);
                    vec3 _11176 = vec3(dot(_11168, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_11168, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_11168, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _11215 = _11176 + (vec3(dot(_10616, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_10616, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_10616, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_11176.z))));
                    vec3 _10664 = normalize(vec3(dot(_10583, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_10583, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_10583, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _11253 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _16063;
                    float _16064;
                    float _16065;
                    float _16066;
                    float _16067;
                    do
                    {
                        vec2 _16099 = vec2(0.0);
                        float _16100 = 0.0;
                        float _16101 = 0.0;
                        float _16102 = 0.0;
                        float _16103 = 0.0;
                        bool _11275;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _11275 = true;
                        }
                        else
                        {
                            _11275 = _11147 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_11275)
                        {
                            _11275 = true;
                        }
                        else
                        {
                            _11275 = _11215.z <= 0.0500000007450580596923828125;
                        }
                        if (_11275)
                        {
                            _16063 = _16099;
                            _16064 = _16100;
                            _16065 = _16101;
                            _16066 = _16102;
                            _16067 = _16103;
                            break;
                        }
                        float _11330 = _10664.z;
                        float _11276;
                        if (_11330 < 0.0)
                        {
                            _11276 = min(SceneWater_1.gWaterSsr.params.z, (_11215.z - 0.0500000007450580596923828125) / (-_11330));
                        }
                        else
                        {
                            _11276 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_11276 <= 0.0)
                        {
                            _16063 = _16099;
                            _16064 = _16100;
                            _16065 = _16101;
                            _16066 = _16102;
                            _16067 = _16103;
                            break;
                        }
                        vec3 _11347 = _11215 + (_10664 * _11276);
                        float _11636 = _11215.z;
                        vec3 _11657 = vec3((((vec2(((_11215.x * SceneWater_1.gWaterSsr.projection.x) / _11636) + SceneWater_1.gWaterSsr.projection.z, -(((_11215.y * SceneWater_1.gWaterSsr.projection.y) / _11636) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _11636);
                        float _11664 = _11347.z;
                        vec3 _11685 = vec3((((vec2(((_11347.x * SceneWater_1.gWaterSsr.projection.x) / _11664) + SceneWater_1.gWaterSsr.projection.z, -(((_11347.y * SceneWater_1.gWaterSsr.projection.y) / _11664) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _11664);
                        vec2 _11357 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _11359 = _11657.xy;
                        vec2 _11360 = _11685.xy - _11359;
                        float _11361 = length(_11360);
                        float _11689 = _11360.x;
                        float _11686;
                        if (_11689 > 0.0)
                        {
                            _11686 = min(1.0, (_11357.x - _11657.x) / _11689);
                        }
                        else
                        {
                            if (_11689 < 0.0)
                            {
                                _11686 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _11657.x) / _11689);
                            }
                            else
                            {
                                _11686 = 1.0;
                            }
                        }
                        float _11708 = _11360.y;
                        if (_11708 > 0.0)
                        {
                            _11686 = min(_11686, (_11357.y - _11657.y) / _11708);
                        }
                        else
                        {
                            if (_11708 < 0.0)
                            {
                                _11686 = min(_11686, (SceneWater_1.gWaterSsr.viewport.y - _11657.y) / _11708);
                            }
                        }
                        float _11729 = max(_11686, 0.0);
                        if ((_11361 * _11729) < 1.5)
                        {
                            _16063 = _16099;
                            _16064 = _16100;
                            _16065 = _16101;
                            _16066 = _16102;
                            _16067 = _16103;
                            break;
                        }
                        int _11370 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _11279 = -1.0;
                        _11275 = true;
                        bool _11277 = false;
                        float _11280 = _11215.z;
                        float _11281 = 0.0;
                        bool _11278 = true;
                        float _11282 = 0.0;
                        int _11283 = 0;
                        int _11284 = 0;
                        float _11372 = _11657.z;
                        float _11377 = float(_11370);
                        float _11381 = _11685.z - _11372;
                        float _11285;
                        float _11286;
                        bool _11287;
                        bool _11288;
                        bool _11289;
                        bool _11290;
                        bool _11291;
                        bool _11292;
                        bool _11293;
                        bool _11297;
                        float _11298;
                        float _11299;
                        for (;;)
                        {
                            if (!(_11283 < 128))
                            {
                                _11285 = -1.0;
                                break;
                            }
                            if (_11284 >= _11370)
                            {
                                _11285 = -1.0;
                                break;
                            }
                            float _11400 = (((float(_11284) + 1.0) - _11253) / _11377) * _11729;
                            float _11402 = 1.0 / mix(_11372, _11685.z, _11400);
                            float _11405 = (_11279 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_11275)
                            {
                                _11287 = !_11277;
                            }
                            else
                            {
                                _11287 = false;
                            }
                            if (_11287)
                            {
                                _11288 = _11279 > 0.0;
                            }
                            else
                            {
                                _11288 = false;
                            }
                            if (_11288)
                            {
                                _11289 = _11280 < _11405;
                            }
                            else
                            {
                                _11289 = false;
                            }
                            if (_11289)
                            {
                                _11290 = _11405 < _11402;
                            }
                            else
                            {
                                _11290 = false;
                            }
                            if (_11290)
                            {
                                float _11435 = ((1.0 / _11405) - _11372) / _11381;
                                if (_11435 > _11281)
                                {
                                    _11291 = _11435 < _11400;
                                }
                                else
                                {
                                    _11291 = false;
                                }
                                if (_11291)
                                {
                                    _11285 = _11435;
                                    _11286 = _11405;
                                }
                                else
                                {
                                    _11285 = _11400;
                                    _11286 = _11402;
                                }
                            }
                            else
                            {
                                _11291 = _11290;
                                _11285 = _11400;
                                _11286 = _11402;
                            }
                            if (!_11291)
                            {
                                _11284++;
                            }
                            if ((_11285 * _11361) >= 1.5)
                            {
                                float _11457 = _11285;
                                vec2 _11459 = mix(_11359, _11685.xy, vec2(_11457));
                                vec4 _11739 = texelFetch(tex11, ivec2(int(_11459.x), int(_11459.y)), 0);
                                float _11741 = _11739.w;
                                float _11462 = _11286 - _11741;
                                if (_11462 > 0.0)
                                {
                                    _11292 = _11275;
                                }
                                else
                                {
                                    _11292 = false;
                                }
                                if (_11292)
                                {
                                    _11293 = _11462 < (SceneWater_1.gWaterSsr.params.y + abs(_11286 - _11280));
                                }
                                else
                                {
                                    _11293 = false;
                                }
                                if (_11293)
                                {
                                    float _11294 = _11281;
                                    float _11295 = _11285;
                                    int _11296 = 0;
                                    for (;;)
                                    {
                                        if (!(_11296 < 5))
                                        {
                                            break;
                                        }
                                        float _11493 = (_11294 + _11295) * 0.5;
                                        vec2 _11497 = mix(_11359, _11685.xy, vec2(_11493));
                                        if ((1.0 / mix(_11372, _11685.z, _11493)) > texelFetch(tex11, ivec2(int(_11497.x), int(_11497.y)), 0).w)
                                        {
                                            _11298 = _11294;
                                            _11299 = _11493;
                                        }
                                        else
                                        {
                                            _11298 = _11493;
                                            _11299 = _11295;
                                        }
                                        _11294 = _11298;
                                        _11295 = _11299;
                                        _11296++;
                                        continue;
                                    }
                                    float _11515 = 1.0 / mix(_11372, _11685.z, _11294);
                                    float _11518 = 1.0 / mix(_11372, _11685.z, _11295);
                                    vec2 _11523 = mix(_11359, _11685.xy, vec2(_11295));
                                    if ((_11518 - texelFetch(tex11, ivec2(int(_11523.x), int(_11523.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_11518 - _11515)))
                                    {
                                        vec2 _11769 = mix(_11359, _11685.xy, vec2(_11294)) - vec2(0.5);
                                        vec2 _11770 = floor(_11769);
                                        vec2 _11771 = _11769 - _11770;
                                        vec2 _11773 = _11770 + vec2(0.5);
                                        vec2 _11775 = _11770 + vec2(1.5, 0.5);
                                        float _11777 = _11771.x;
                                        vec2 _11779 = _11770 + vec2(0.5, 1.5);
                                        vec2 _11781 = _11770 + vec2(1.5);
                                        float _11533 = _11515 - mix(mix(texelFetch(tex11, ivec2(int(_11773.x), int(_11773.y)), 0).w, texelFetch(tex11, ivec2(int(_11775.x), int(_11775.y)), 0).w, _11777), mix(texelFetch(tex11, ivec2(int(_11779.x), int(_11779.y)), 0).w, texelFetch(tex11, ivec2(int(_11781.x), int(_11781.y)), 0).w, _11777), _11771.y);
                                        vec2 _11837 = mix(_11359, _11685.xy, vec2(_11295)) - vec2(0.5);
                                        vec2 _11838 = floor(_11837);
                                        vec2 _11839 = _11837 - _11838;
                                        vec2 _11841 = _11838 + vec2(0.5);
                                        vec2 _11843 = _11838 + vec2(1.5, 0.5);
                                        float _11845 = _11839.x;
                                        vec2 _11847 = _11838 + vec2(0.5, 1.5);
                                        vec2 _11849 = _11838 + vec2(1.5);
                                        float _11538 = _11518 - mix(mix(texelFetch(tex11, ivec2(int(_11841.x), int(_11841.y)), 0).w, texelFetch(tex11, ivec2(int(_11843.x), int(_11843.y)), 0).w, _11845), mix(texelFetch(tex11, ivec2(int(_11847.x), int(_11847.y)), 0).w, texelFetch(tex11, ivec2(int(_11849.x), int(_11849.y)), 0).w, _11845), _11839.y);
                                        if (_11538 > _11533)
                                        {
                                            _11279 = max(_11294 + ((_11295 - _11294) * clamp((-_11533) / (_11538 - _11533), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _11279 = _11295;
                                        }
                                        _11285 = _11279;
                                        break;
                                    }
                                }
                                bool _11558 = _11462 <= 0.0;
                                if (_11278)
                                {
                                    _11297 = _11558;
                                }
                                else
                                {
                                    _11297 = false;
                                }
                                _11278 = _11297;
                                _11279 = _11741;
                                _11275 = _11558;
                            }
                            if (_11278)
                            {
                                _11282 = _11285;
                            }
                            _11277 = _11291;
                            _11280 = _11286;
                            _11281 = _11285;
                            _11283++;
                            continue;
                        }
                        if (_11285 < 0.0)
                        {
                            float _11908 = _11215.z;
                            float _11909 = _11347.z - _11908;
                            float _11902;
                            if (abs(_11909) > 9.9999997473787516355514526367188e-05)
                            {
                                _11902 = clamp(((1.0 / mix(_11372, _11685.z, _11282)) - _11908) / _11909, 0.0, 1.0);
                            }
                            else
                            {
                                _11902 = _11282;
                            }
                            float _11919 = _11902 * _11276;
                            _16103 = _11919;
                            _16063 = _16099;
                            _16064 = _16100;
                            _16065 = _16101;
                            _16066 = _16102;
                            _16067 = _11919;
                            break;
                        }
                        vec2 _16128 = mix(_11359, _11685.xy, vec2(_11285));
                        float _16129 = 1.0 / mix(_11372, _11685.z, _11285);
                        float _11926 = _11215.z;
                        float _11927 = _11347.z - _11926;
                        float _11920;
                        if (abs(_11927) > 9.9999997473787516355514526367188e-05)
                        {
                            _11920 = clamp(((1.0 / mix(_11372, _11685.z, _11285)) - _11926) / _11927, 0.0, 1.0);
                        }
                        else
                        {
                            _11920 = _11285;
                        }
                        float _11937 = _11920 * _11276;
                        float _16130 = _11937;
                        float _16132 = _11937;
                        vec2 _11604 = min(_16128 - SceneWater_1.gWaterSsr.viewport.xy, _11357 - _16128) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _11286 = clamp(min(_11604.x, _11604.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _11286 = 1.0;
                        }
                        _16063 = _16128;
                        _16064 = _16129;
                        _16065 = _16130;
                        _16066 = ((_11286 * clamp((_11330 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_16130 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _11147));
                        _16067 = _16132;
                        break;
                    } while(false);
                    vec3 _16029;
                    bool _16030;
                    do
                    {
                        vec3 _16042 = _10583;
                        bool _16043 = false;
                        if (_16065 > 0.0)
                        {
                            vec3 _11951 = (_10839 + (_10583 * _16065)) - SceneWater_1.gWaterProbe.xyz;
                            float _11952 = length(_11951);
                            if (_11952 > 0.5)
                            {
                                vec3 _11956 = _11951 / vec3(_11952);
                                _16042 = _11956;
                                _16029 = _11956;
                                _16030 = _16043;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _11984;
                            do
                            {
                                vec3 _11985 = _10839;
                                int _11994 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_11994 == 1)
                                {
                                    vec3 _12004 = _11985;
                                    vec2 _12010 = abs(_12004.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _12015 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_12010.x, _12010.y));
                                    if (_12015 <= 0.0)
                                    {
                                        _11984 = _10583;
                                        break;
                                    }
                                    vec3 _12020 = _11985;
                                    _12020.z = clamp(_12020.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _11985 = _12020;
                                    float _11986;
                                    if (abs(_10583.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _11986 = _10583.x;
                                    }
                                    else
                                    {
                                        _11986 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _11987;
                                    if (abs(_10583.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _11987 = _10583.y;
                                    }
                                    else
                                    {
                                        _11987 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _11988;
                                    if (abs(_10583.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _11988 = _10583.z;
                                    }
                                    else
                                    {
                                        _11988 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _12045 = _11986;
                                    vec3 _12048 = vec3(_12045, _11987, _11988);
                                    vec3 _12055 = max((SceneWater_1.gWaterBoxMax.xyz - _11985) / _12048, (SceneWater_1.gWaterBoxMin.xyz - _11985) / _12048);
                                    float _12060 = min(_12055.x, min(_12055.y, _12055.z));
                                    if (_12060 <= 0.0)
                                    {
                                        _11984 = _10583;
                                        break;
                                    }
                                    vec3 _12068 = normalize((_11985 + (_10583 * _12060)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_10583.z > 0.0)
                                    {
                                        _11986 = _12015 * clamp((_12068.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11986 = _12015;
                                    }
                                    _11984 = normalize(mix(_10583, _12068, vec3(_11986)));
                                    break;
                                }
                                if (_11994 == 2)
                                {
                                    vec3 _12092;
                                    do
                                    {
                                        vec3 _12096 = _11985 - SceneWater_1.gWaterProbe.xyz;
                                        float _12097 = dot(_12096, _10583);
                                        float _12100 = dot(_12096, _12096) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_12100 >= 0.0)
                                        {
                                            _12092 = _10583;
                                            break;
                                        }
                                        _12092 = normalize(_12096 + (_10583 * ((-_12097) + sqrt(max((_12097 * _12097) - _12100, 0.0)))));
                                        break;
                                    } while(false);
                                    _11984 = _12092;
                                    break;
                                }
                                _11984 = _10583;
                                break;
                            } while(false);
                            _16042 = _11984;
                            _16029 = _11984;
                            _16030 = _16043;
                            break;
                        }
                        _12115 = false;
                        vec3 _11941;
                        bool _12116;
                        do
                        {
                            _11941 = _10583;
                            float _12266 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _12130 = _10839 - SceneWater_1.gWaterProbe.xyz;
                            float _12132 = max(length(_12130), 0.5);
                            float _12117;
                            if (length(_12130) > 0.5)
                            {
                                _12117 = length(_12130) - textureLod(tex10, vec3(_12130.xzy), 0.0).w;
                            }
                            else
                            {
                                _12117 = -1.0;
                            }
                            float _12118;
                            if (_16067 > 0.0)
                            {
                                vec3 _12144 = _12130 + (_10583 * _16067);
                                vec3 _12297 = vec3(_12144.xzy);
                                vec3 _12299;
                                do
                                {
                                    vec3 _12303 = abs(_12297);
                                    float _12304 = _12303.x;
                                    float _12305 = _12303.y;
                                    float _12308 = max(_12304, max(_12305, _12303.z));
                                    vec3 _12310 = _12297 / vec3(_12308);
                                    vec3 _12325 = (((min(floor(((_12310 * 0.5) + vec3(0.5)) * _12266), vec3(_12266 - 1.0)) + vec3(0.5)) / vec3(_12266)) * 2.0) - vec3(1.0);
                                    if (_12304 >= _12308)
                                    {
                                        _12299 = vec3(_12310.x, _12325.yz);
                                        break;
                                    }
                                    if (_12305 >= _12308)
                                    {
                                        _12299 = vec3(_12325.x, _12310.y, _12325.z);
                                        break;
                                    }
                                    _12299 = vec3(_12325.xy, _12310.z);
                                    break;
                                } while(false);
                                _12117 = _16067;
                                _12118 = length(_12144) - textureLod(tex10, _12299, 0.0).w;
                            }
                            else
                            {
                                float _12141 = _12117;
                                _12117 = 0.0;
                                _12118 = _12141;
                            }
                            int _12119 = 1;
                            bool _12120;
                            float _12125;
                            vec3 _12363;
                            vec3 _12427;
                            for (;;)
                            {
                                bool _12149_ladder_break = false;
                                do
                                {
                                    if (!(_12119 <= 12))
                                    {
                                        _12149_ladder_break = true;
                                        break;
                                    }
                                    float _12158 = float(_12119) * 0.07916666567325592041015625;
                                    float _12161 = (_12132 * _12158) / (1.0 - _12158);
                                    if (_12161 <= _12117)
                                    {
                                        break;
                                    }
                                    vec3 _12167 = _12130 + (_10583 * _12161);
                                    vec3 _12361 = vec3(_12167.xzy);
                                    do
                                    {
                                        vec3 _12367 = abs(_12361);
                                        float _12368 = _12367.x;
                                        float _12369 = _12367.y;
                                        float _12372 = max(_12368, max(_12369, _12367.z));
                                        vec3 _12374 = _12361 / vec3(_12372);
                                        vec3 _12389 = (((min(floor(((_12374 * 0.5) + vec3(0.5)) * _12266), vec3(_12266 - 1.0)) + vec3(0.5)) / vec3(_12266)) * 2.0) - vec3(1.0);
                                        if (_12368 >= _12372)
                                        {
                                            _12363 = vec3(_12374.x, _12389.yz);
                                            break;
                                        }
                                        if (_12369 >= _12372)
                                        {
                                            _12363 = vec3(_12389.x, _12374.y, _12389.z);
                                            break;
                                        }
                                        _12363 = vec3(_12389.xy, _12374.z);
                                        break;
                                    } while(false);
                                    float _12355 = length(_12167) - textureLod(tex10, _12363, 0.0).w;
                                    if (_12355 >= 0.0)
                                    {
                                        _12120 = _12118 < 0.0;
                                    }
                                    else
                                    {
                                        _12120 = false;
                                    }
                                    if (_12120)
                                    {
                                        float _12121 = _12117;
                                        float _12122 = _12161;
                                        float _12123 = _12355;
                                        int _12124 = 0;
                                        for (;;)
                                        {
                                            if (!(_12124 < 5))
                                            {
                                                break;
                                            }
                                            float _12187 = _12122;
                                            float _12189 = (_12121 + _12187) * 0.5;
                                            vec3 _12191 = _12130 + (_10583 * _12189);
                                            vec3 _12425 = vec3(_12191.xzy);
                                            do
                                            {
                                                vec3 _12431 = abs(_12425);
                                                float _12432 = _12431.x;
                                                float _12433 = _12431.y;
                                                float _12436 = max(_12432, max(_12433, _12431.z));
                                                vec3 _12438 = _12425 / vec3(_12436);
                                                vec3 _12453 = (((min(floor(((_12438 * 0.5) + vec3(0.5)) * _12266), vec3(_12266 - 1.0)) + vec3(0.5)) / vec3(_12266)) * 2.0) - vec3(1.0);
                                                if (_12432 >= _12436)
                                                {
                                                    _12427 = vec3(_12438.x, _12453.yz);
                                                    break;
                                                }
                                                if (_12433 >= _12436)
                                                {
                                                    _12427 = vec3(_12453.x, _12438.y, _12453.z);
                                                    break;
                                                }
                                                _12427 = vec3(_12453.xy, _12438.z);
                                                break;
                                            } while(false);
                                            float _12419 = length(_12191) - textureLod(tex10, _12427, 0.0).w;
                                            if (_12419 >= 0.0)
                                            {
                                                _12122 = _12189;
                                                _12123 = _12419;
                                            }
                                            else
                                            {
                                                _12121 = _12189;
                                            }
                                            _12124++;
                                            continue;
                                        }
                                        vec3 _12205 = _12130 + (_10583 * _12122);
                                        if (_12123 <= ((0.5 + ((length(_12205) * 12.0) / _12266)) + (_12122 - _12121)))
                                        {
                                            vec3 _12220 = _12130 + (_10583 * _12121);
                                            float _12482 = length(_12220) - textureLod(tex10, vec3(_12220.xzy), 0.0).w;
                                            float _12497 = length(_12205) - textureLod(tex10, vec3(_12205.xzy), 0.0).w;
                                            if (_12497 > _12482)
                                            {
                                                _12125 = max(_12121 + ((_12122 - _12121) * clamp((-_12482) / (_12497 - _12482), -1.0, 2.0)), 0.5 * _12122);
                                            }
                                            else
                                            {
                                                _12125 = _12122;
                                            }
                                            _11941 = _12130 + (_10583 * _12125);
                                            _12115 = true;
                                            _12116 = true;
                                            _12149_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _12117 = _12161;
                                    _12118 = _12355;
                                    break;
                                } while(false);
                                if (_12149_ladder_break)
                                {
                                    break;
                                }
                                _12119++;
                                continue;
                            }
                            if (_12115)
                            {
                                break;
                            }
                            _12115 = true;
                            _12116 = false;
                            break;
                        } while(false);
                        if (_12116)
                        {
                            vec3 _11971 = normalize(_11941);
                            _16042 = _11971;
                            _16029 = _11971;
                            _16030 = _16043;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _16043 = true;
                            vec3 _12505;
                            do
                            {
                                vec3 _12509 = _10839 - SceneWater_1.gWaterFarProbe.xyz;
                                float _12510 = dot(_12509, _10583);
                                float _12513 = dot(_12509, _12509) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_12513 >= 0.0)
                                {
                                    _12505 = _10583;
                                    break;
                                }
                                _12505 = normalize(_12509 + (_10583 * ((-_12510) + sqrt(max((_12510 * _12510) - _12513, 0.0)))));
                                break;
                            } while(false);
                            _16042 = _12505;
                        }
                        _16029 = _16042;
                        _16030 = _16043;
                        break;
                    } while(false);
                    vec3 _12533 = vec3(_16029.xzy);
                    float _12548 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _12550;
                    do
                    {
                        if (_16030)
                        {
                            _12550 = textureLod(tex14, _12533, _12548);
                            break;
                        }
                        _12550 = textureLod(tex10, _12533, _12548);
                        break;
                    } while(false);
                    vec3 _10584;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _12570 = vec2(max(_11147, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _16002 = _10583;
                        vec3 _16003 = _10616;
                        vec2 _16006 = _12570 * _12570;
                        vec3 _12577 = _10616 - (_10583 * dot(_10616, _10583));
                        float _12578 = length(_12577);
                        vec3 _12565;
                        if (_12578 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_10583.z) < 0.89999997615814208984375)
                            {
                                _12565 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _12565 = vec3(1.0, 0.0, 0.0);
                            }
                            _12565 = normalize(cross(cross(_10583, _12565), _10583));
                        }
                        else
                        {
                            _12565 = _12577 / vec3(_12578);
                        }
                        vec3 _12599 = cross(_10583, _12565);
                        int _10585 = 0;
                        _10584 = _12550.xyz;
                        vec3 _12609;
                        bool _12610;
                        vec3 _12611;
                        for (;;)
                        {
                            if (!(_10585 < 32))
                            {
                                break;
                            }
                            if (_10585 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _12616 = SceneWater_1.gWaterLights.data[_10585].xyz - _10839;
                                float _12617 = length(_12616);
                                if (_12617 < 0.00999999977648258209228515625)
                                {
                                    _12609 = vec3(0.0);
                                    break;
                                }
                                vec3 _12622 = _12616 / vec3(_12617);
                                float _12624 = dot(_12622, _16002);
                                float _12628 = clamp(dot(_12622, _16003) * 20.0, 0.0, 1.0);
                                if (_12624 < 0.001000000047497451305389404296875)
                                {
                                    _12610 = true;
                                }
                                else
                                {
                                    _12610 = _12628 <= 0.0;
                                }
                                if (_12610)
                                {
                                    _12609 = vec3(0.0);
                                    break;
                                }
                                float _12640 = atan(SceneWater_1.gWaterLights.data[_10585].w / max(_12617, 5.0));
                                float _12641 = _12640 * _12640;
                                vec2 _12644 = _16006 + vec2(_12641);
                                vec2 _12651 = vec2(dot(_12622, _12599), dot(_12622, _12565)) / vec2(_12624);
                                float _12652 = _12651.x;
                                float _12654 = _12644.x;
                                float _12657 = _12651.y;
                                float _12659 = _12644.y;
                                float _12661 = (1.0 + ((_12652 * _12652) / _12654)) + ((_12657 * _12657) / _12659);
                                vec3 _12672 = SceneWater_1.gWaterLightColors.data[_10585].xyz * ((_12641 * _12628) / (((((sqrt(_12654 * _12659) * _12661) * _12661) * _12624) * _12624) * _12624));
                                if (max(_12672.x, max(_12672.y, _12672.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _12609 = vec3(0.0);
                                    break;
                                }
                                vec3 _12681 = SceneWater_1.gWaterLights.data[_10585].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _12682 = length(_12681);
                                if (_12682 > 0.00999999977648258209228515625)
                                {
                                    _12611 = _12672 * clamp(((textureLod(tex10, vec3((_12681 / vec3(_12682)).xzy), 0.0).w - _12682) / max(SceneWater_1.gWaterLightColors.data[_10585].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _12611 = _12672;
                                }
                                _12609 = _12611;
                                break;
                            } while(false);
                            _10585++;
                            _10584 += _12609;
                            continue;
                        }
                    }
                    else
                    {
                        _10584 = _12550.xyz;
                    }
                    vec4 _12729;
                    do
                    {
                        if (_16066 <= 0.0)
                        {
                            _12729 = vec4(0.0);
                            break;
                        }
                        float _12746 = ((_11147 * SceneWater_1.gWaterSsr.fade.y) * _16065) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16064, 0.0500000007450580596923828125)));
                        vec3 _12730;
                        if (false)
                        {
                            float _12762 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _12771 = clamp(log2(max(max(_12746, _12746 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _12731 = 0;
                            _12730 = vec3(0.0);
                            vec3 _13028;
                            float _13183;
                            float _13200;
                            float _13217;
                            for (;;)
                            {
                                if (!(_12731 < 4))
                                {
                                    break;
                                }
                                vec2 _12792 = vec2(_16063.x, clamp(_16063.y + ((((float(_12731) + _11253) * 0.5) - 1.0) * _12746), SceneWater_1.gWaterSsr.viewport.y, _12762));
                                _13027 = false;
                                do
                                {
                                    float _13041 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16064, 0.0500000007450580596923828125)));
                                    vec2 _13044 = _12792 / SceneWater_1.gWaterSsr.target.xy;
                                    int _13029 = 0;
                                    float _13030 = _12771;
                                    float _13031 = 1.0;
                                    vec3 _13032 = vec3(0.0);
                                    vec2 _13046 = _12792 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_13029 < 8))
                                        {
                                            break;
                                        }
                                        if (_13030 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _13060 = _13030;
                                        vec4 _13061 = textureLod(tex11, _13044, _13060);
                                        float _13188 = (0.25 + (0.0500000007450580596923828125 * _16064)) + (exp2(_13060) * _13041);
                                        float _13190 = abs(_13061.w - _16064);
                                        if (_13190 < (2.0 * _13188))
                                        {
                                            _13183 = clamp(2.0 - (_13190 / _13188), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _13183 = 0.0;
                                        }
                                        float _13068 = _13031;
                                        float _13069 = _13183 * _13068;
                                        vec3 _13073 = _13032 + (_13061.xyz * _13069);
                                        float _13075 = _13068 - _13069;
                                        if (_13075 <= 0.001000000047497451305389404296875)
                                        {
                                            _13027 = true;
                                            _13028 = _13073;
                                            break;
                                        }
                                        _13029++;
                                        _13030 -= 1.0;
                                        _13031 = _13075;
                                        _13032 = _13073;
                                        continue;
                                    }
                                    if (_13027)
                                    {
                                        break;
                                    }
                                    vec4 _13090 = textureLod(tex11, _13044, 0.0);
                                    vec4 _13033 = _13090;
                                    float _13205 = (0.25 + (0.0500000007450580596923828125 * _16064)) + _13041;
                                    float _13207 = abs(_13090.w - _16064);
                                    if (_13207 < (2.0 * _13205))
                                    {
                                        _13200 = clamp(2.0 - (_13207 / _13205), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _13200 = 0.0;
                                    }
                                    if (_13200 < 1.0)
                                    {
                                        vec2 _13096 = floor(_13046);
                                        vec2 _13097 = _13046 - _13096;
                                        int _13034 = 0;
                                        vec3 _13036 = vec3(0.0);
                                        float _13035 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_13034 < 4))
                                            {
                                                break;
                                            }
                                            int _13106 = _13034;
                                            vec2 _13112 = vec2(float(_13106 & 1), float(_13106 >> 1));
                                            vec2 _13115 = (_13096 + _13112) + vec2(0.5);
                                            vec4 _13123 = texelFetch(tex11, ivec2(int(_13115.x), int(_13115.y)), 0);
                                            vec2 _13127 = mix(vec2(1.0) - _13097, _13097, _13112);
                                            float _13222 = (0.25 + (0.0500000007450580596923828125 * _16064)) + _13041;
                                            float _13224 = abs(_13123.w - _16064);
                                            if (_13224 < (2.0 * _13222))
                                            {
                                                _13217 = clamp(2.0 - (_13224 / _13222), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _13217 = 0.0;
                                            }
                                            float _13133 = (_13127.x * _13127.y) * _13217;
                                            _13034++;
                                            _13036 += (_13123.xyz * _13133);
                                            _13035 += _13133;
                                            continue;
                                        }
                                        if (_13035 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _13153 = _13033;
                                            vec3 _13156 = mix(_13036 / vec3(_13035), _13153.xyz, vec3(_13200));
                                            vec4 _16913 = _13153;
                                            _16913.x = _13156.x;
                                            _16913.y = _13156.y;
                                            _16913.z = _13156.z;
                                            _13033 = _16913;
                                        }
                                    }
                                    _13027 = true;
                                    _13028 = _13032 + (_13033.xyz * _13031);
                                    break;
                                } while(false);
                                _12731++;
                                _12730 += _13028;
                                continue;
                            }
                            _12730 *= vec3(0.25);
                        }
                        else
                        {
                            _12820 = false;
                            vec3 _12821;
                            do
                            {
                                float _12834 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16064, 0.0500000007450580596923828125)));
                                vec2 _12837 = _16063 / SceneWater_1.gWaterSsr.target.xy;
                                int _12822 = 0;
                                float _12823 = clamp(log2(max(_12746, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _12824 = 1.0;
                                vec3 _12825 = vec3(0.0);
                                vec2 _12839 = _16063 - vec2(0.5);
                                float _12976;
                                for (;;)
                                {
                                    if (!(_12822 < 8))
                                    {
                                        break;
                                    }
                                    if (_12823 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _12853 = _12823;
                                    vec4 _12854 = textureLod(tex11, _12837, _12853);
                                    float _12981 = (0.25 + (0.0500000007450580596923828125 * _16064)) + (exp2(_12853) * _12834);
                                    float _12983 = abs(_12854.w - _16064);
                                    if (_12983 < (2.0 * _12981))
                                    {
                                        _12976 = clamp(2.0 - (_12983 / _12981), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _12976 = 0.0;
                                    }
                                    float _12861 = _12824;
                                    float _12862 = _12976 * _12861;
                                    vec3 _12866 = _12825 + (_12854.xyz * _12862);
                                    float _12868 = _12861 - _12862;
                                    if (_12868 <= 0.001000000047497451305389404296875)
                                    {
                                        _12820 = true;
                                        _12821 = _12866;
                                        break;
                                    }
                                    _12822++;
                                    _12823 -= 1.0;
                                    _12824 = _12868;
                                    _12825 = _12866;
                                    continue;
                                }
                                if (_12820)
                                {
                                    break;
                                }
                                vec4 _12883 = textureLod(tex11, _12837, 0.0);
                                vec4 _12826 = _12883;
                                float _12998 = (0.25 + (0.0500000007450580596923828125 * _16064)) + _12834;
                                float _13000 = abs(_12883.w - _16064);
                                float _12993;
                                if (_13000 < (2.0 * _12998))
                                {
                                    _12993 = clamp(2.0 - (_13000 / _12998), 0.0, 1.0);
                                }
                                else
                                {
                                    _12993 = 0.0;
                                }
                                if (_12993 < 1.0)
                                {
                                    vec2 _12889 = floor(_12839);
                                    vec2 _12890 = _12839 - _12889;
                                    int _12827 = 0;
                                    vec3 _12829 = vec3(0.0);
                                    float _12828 = 0.0;
                                    float _13010;
                                    for (;;)
                                    {
                                        if (!(_12827 < 4))
                                        {
                                            break;
                                        }
                                        int _12899 = _12827;
                                        vec2 _12905 = vec2(float(_12899 & 1), float(_12899 >> 1));
                                        vec2 _12908 = (_12889 + _12905) + vec2(0.5);
                                        vec4 _12916 = texelFetch(tex11, ivec2(int(_12908.x), int(_12908.y)), 0);
                                        vec2 _12920 = mix(vec2(1.0) - _12890, _12890, _12905);
                                        float _13015 = (0.25 + (0.0500000007450580596923828125 * _16064)) + _12834;
                                        float _13017 = abs(_12916.w - _16064);
                                        if (_13017 < (2.0 * _13015))
                                        {
                                            _13010 = clamp(2.0 - (_13017 / _13015), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _13010 = 0.0;
                                        }
                                        float _12926 = (_12920.x * _12920.y) * _13010;
                                        _12827++;
                                        _12829 += (_12916.xyz * _12926);
                                        _12828 += _12926;
                                        continue;
                                    }
                                    if (_12828 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _12946 = _12826;
                                        vec3 _12949 = mix(_12829 / vec3(_12828), _12946.xyz, vec3(_12993));
                                        vec4 _16907 = _12946;
                                        _16907.x = _12949.x;
                                        _16907.y = _12949.y;
                                        _16907.z = _12949.z;
                                        _12826 = _16907;
                                    }
                                }
                                _12820 = true;
                                _12821 = _12825 + (_12826.xyz * _12824);
                                break;
                            } while(false);
                            _12730 = _12821;
                        }
                        _12729 = vec4(_12730, _16066);
                        break;
                    } while(false);
                    vec3 _13253;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _13253 = _12729.xyz * _12729.w;
                            break;
                        }
                        _13253 = mix(_10584, _12729.xyz, vec3(_12729.w));
                        break;
                    } while(false);
                    float _10747 = 1.0 - clamp(dot(_10637, _10608), 0.0, 1.0);
                    float _10748 = _10747 * _10747;
                    float _10586;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _10586 = 1.0;
                    }
                    else
                    {
                        _10586 = _4028.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _10748) * _10748) * _10747), SceneWater_1.gWaterParams.y);
                    }
                    _4029 = max(_13253 - vec3(1.0), vec3(0.0)) * _10586;
                    vec3 _13309 = clamp(_13253, vec3(0.0), vec3(1.0));
                    vec3 _13277 = _13309 * 12.9200000762939453125;
                    vec3 _13281 = (pow(_13309, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _13271;
                    if (_13309.x <= 0.003130800090730190277099609375)
                    {
                        _13271 = _13277.x;
                    }
                    else
                    {
                        _13271 = _13281.x;
                    }
                    float _13272;
                    if (_13309.y <= 0.003130800090730190277099609375)
                    {
                        _13272 = _13277.y;
                    }
                    else
                    {
                        _13272 = _13281.y;
                    }
                    float _13273;
                    if (_13309.z <= 0.003130800090730190277099609375)
                    {
                        _13273 = _13277.z;
                    }
                    else
                    {
                        _13273 = _13281.z;
                    }
                    _4028 = vec4(vec3(_13271, _13272, _13273), _10586);
                }
            }
        }
        break;
    } while(false);
    if (lit)
    {
        _4020 = _4002;
    }
    else
    {
        _4020 = vDiffuse;
    }
    vec4 _13310;
    if (STAGES > 0)
    {
        int _13350 = S0_COLOR_ARG1 & 15;
        vec4 _13347;
        if (_13350 == 0)
        {
            _13347 = _4020;
        }
        else
        {
            if (_13350 == 2)
            {
                _13347 = _4552;
            }
            else
            {
                if (_13350 == 3)
                {
                    _13347 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13347 = _4020;
                }
            }
        }
        int _13367 = S0_COLOR_ARG2 & 15;
        vec4 _13364;
        if (_13367 == 0)
        {
            _13364 = _4020;
        }
        else
        {
            if (_13367 == 2)
            {
                _13364 = _4552;
            }
            else
            {
                if (_13367 == 3)
                {
                    _13364 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13364 = _4020;
                }
            }
        }
        vec4 _13381;
        if (S0_COLOR_OP == 2)
        {
            _13381 = _13347;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _13381 = _13364;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _13381 = _13347 * _13364;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _13381 = (_13347 * _13364) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _13381 = _13347 + _13364;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _13381 = mix(_13364, _13347, vec4(_4552.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _13381 = mix(_13364, _13347, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _13381 = mix(_13364, _13347, vec4(_4020.w));
                                    }
                                    else
                                    {
                                        _13381 = _4020;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _13433 = S0_ALPHA_ARG1 & 15;
        vec4 _13430;
        if (_13433 == 0)
        {
            _13430 = _4020;
        }
        else
        {
            if (_13433 == 2)
            {
                _13430 = _4552;
            }
            else
            {
                if (_13433 == 3)
                {
                    _13430 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13430 = _4020;
                }
            }
        }
        int _13450 = S0_ALPHA_ARG2 & 15;
        vec4 _13447;
        if (_13450 == 0)
        {
            _13447 = _4020;
        }
        else
        {
            if (_13450 == 2)
            {
                _13447 = _4552;
            }
            else
            {
                if (_13450 == 3)
                {
                    _13447 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13447 = _4020;
                }
            }
        }
        vec4 _13464;
        if (S0_ALPHA_OP == 2)
        {
            _13464 = _13430;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _13464 = _13447;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _13464 = _13430 * _13447;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _13464 = (_13430 * _13447) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _13464 = _13430 + _13447;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _13464 = mix(_13447, _13430, vec4(_4552.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _13464 = mix(_13447, _13430, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _13464 = mix(_13447, _13430, vec4(_4020.w));
                                    }
                                    else
                                    {
                                        _13464 = _4020;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _13310 = vec4(_13381.xyz, _13464.w);
    }
    else
    {
        _13310 = _4020;
    }
    if (STAGES > 1)
    {
        int _13527 = S1_COLOR_ARG1 & 15;
        vec4 _13524;
        if (_13527 == 0)
        {
            _13524 = _4020;
        }
        else
        {
            if (_13527 == 2)
            {
                _13524 = _4026;
            }
            else
            {
                if (_13527 == 3)
                {
                    _13524 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13524 = _13310;
                }
            }
        }
        int _13544 = S1_COLOR_ARG2 & 15;
        vec4 _13541;
        if (_13544 == 0)
        {
            _13541 = _4020;
        }
        else
        {
            if (_13544 == 2)
            {
                _13541 = _4026;
            }
            else
            {
                if (_13544 == 3)
                {
                    _13541 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13541 = _13310;
                }
            }
        }
        vec4 _13558;
        if (S1_COLOR_OP == 2)
        {
            _13558 = _13524;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _13558 = _13541;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _13558 = _13524 * _13541;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _13558 = (_13524 * _13541) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _13558 = _13524 + _13541;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _13558 = mix(_13541, _13524, vec4(_4026.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _13558 = mix(_13541, _13524, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _13558 = mix(_13541, _13524, vec4(_13310.w));
                                    }
                                    else
                                    {
                                        _13558 = _13310;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _13610 = S1_ALPHA_ARG1 & 15;
        vec4 _13607;
        if (_13610 == 0)
        {
            _13607 = _4020;
        }
        else
        {
            if (_13610 == 2)
            {
                _13607 = _4026;
            }
            else
            {
                if (_13610 == 3)
                {
                    _13607 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13607 = _13310;
                }
            }
        }
        int _13627 = S1_ALPHA_ARG2 & 15;
        vec4 _13624;
        if (_13627 == 0)
        {
            _13624 = _4020;
        }
        else
        {
            if (_13627 == 2)
            {
                _13624 = _4026;
            }
            else
            {
                if (_13627 == 3)
                {
                    _13624 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13624 = _13310;
                }
            }
        }
        vec4 _13641;
        if (S1_ALPHA_OP == 2)
        {
            _13641 = _13607;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _13641 = _13624;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _13641 = _13607 * _13624;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _13641 = (_13607 * _13624) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _13641 = _13607 + _13624;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _13641 = mix(_13624, _13607, vec4(_4026.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _13641 = mix(_13624, _13607, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _13641 = mix(_13624, _13607, vec4(_13310.w));
                                    }
                                    else
                                    {
                                        _13641 = _13310;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _13310 = vec4(_13558.xyz, _13641.w);
    }
    if (STAGES > 2)
    {
        int _13704 = S2_COLOR_ARG1 & 15;
        vec4 _13701;
        if (_13704 == 0)
        {
            _13701 = _4020;
        }
        else
        {
            if (_13704 == 2)
            {
                _13701 = _4027;
            }
            else
            {
                if (_13704 == 3)
                {
                    _13701 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13701 = _13310;
                }
            }
        }
        int _13721 = S2_COLOR_ARG2 & 15;
        vec4 _13718;
        if (_13721 == 0)
        {
            _13718 = _4020;
        }
        else
        {
            if (_13721 == 2)
            {
                _13718 = _4027;
            }
            else
            {
                if (_13721 == 3)
                {
                    _13718 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13718 = _13310;
                }
            }
        }
        vec4 _13735;
        if (S2_COLOR_OP == 2)
        {
            _13735 = _13701;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _13735 = _13718;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _13735 = _13701 * _13718;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _13735 = (_13701 * _13718) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _13735 = _13701 + _13718;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _13735 = mix(_13718, _13701, vec4(_4027.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _13735 = mix(_13718, _13701, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _13735 = mix(_13718, _13701, vec4(_13310.w));
                                    }
                                    else
                                    {
                                        _13735 = _13310;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _13787 = S2_ALPHA_ARG1 & 15;
        vec4 _13784;
        if (_13787 == 0)
        {
            _13784 = _4020;
        }
        else
        {
            if (_13787 == 2)
            {
                _13784 = _4027;
            }
            else
            {
                if (_13787 == 3)
                {
                    _13784 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13784 = _13310;
                }
            }
        }
        int _13804 = S2_ALPHA_ARG2 & 15;
        vec4 _13801;
        if (_13804 == 0)
        {
            _13801 = _4020;
        }
        else
        {
            if (_13804 == 2)
            {
                _13801 = _4027;
            }
            else
            {
                if (_13804 == 3)
                {
                    _13801 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13801 = _13310;
                }
            }
        }
        vec4 _13818;
        if (S2_ALPHA_OP == 2)
        {
            _13818 = _13784;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _13818 = _13801;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _13818 = _13784 * _13801;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _13818 = (_13784 * _13801) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _13818 = _13784 + _13801;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _13818 = mix(_13801, _13784, vec4(_4027.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _13818 = mix(_13801, _13784, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _13818 = mix(_13801, _13784, vec4(_13310.w));
                                    }
                                    else
                                    {
                                        _13818 = _13310;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _13310 = vec4(_13735.xyz, _13818.w);
    }
    if (STAGES > 3)
    {
        int _13881 = S3_COLOR_ARG1 & 15;
        vec4 _13878;
        if (_13881 == 0)
        {
            _13878 = _4020;
        }
        else
        {
            if (_13881 == 2)
            {
                _13878 = _4028;
            }
            else
            {
                if (_13881 == 3)
                {
                    _13878 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13878 = _13310;
                }
            }
        }
        int _13898 = S3_COLOR_ARG2 & 15;
        vec4 _13895;
        if (_13898 == 0)
        {
            _13895 = _4020;
        }
        else
        {
            if (_13898 == 2)
            {
                _13895 = _4028;
            }
            else
            {
                if (_13898 == 3)
                {
                    _13895 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13895 = _13310;
                }
            }
        }
        vec4 _13912;
        if (S3_COLOR_OP == 2)
        {
            _13912 = _13878;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _13912 = _13895;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _13912 = _13878 * _13895;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _13912 = (_13878 * _13895) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _13912 = _13878 + _13895;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _13912 = mix(_13895, _13878, vec4(_4028.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _13912 = mix(_13895, _13878, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _13912 = mix(_13895, _13878, vec4(_13310.w));
                                    }
                                    else
                                    {
                                        _13912 = _13310;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _13964 = S3_ALPHA_ARG1 & 15;
        vec4 _13961;
        if (_13964 == 0)
        {
            _13961 = _4020;
        }
        else
        {
            if (_13964 == 2)
            {
                _13961 = _4028;
            }
            else
            {
                if (_13964 == 3)
                {
                    _13961 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13961 = _13310;
                }
            }
        }
        int _13981 = S3_ALPHA_ARG2 & 15;
        vec4 _13978;
        if (_13981 == 0)
        {
            _13978 = _4020;
        }
        else
        {
            if (_13981 == 2)
            {
                _13978 = _4028;
            }
            else
            {
                if (_13981 == 3)
                {
                    _13978 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13978 = _13310;
                }
            }
        }
        vec4 _13995;
        if (S3_ALPHA_OP == 2)
        {
            _13995 = _13961;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _13995 = _13978;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _13995 = _13961 * _13978;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _13995 = (_13961 * _13978) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _13995 = _13961 + _13978;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _13995 = mix(_13978, _13961, vec4(_4028.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _13995 = mix(_13978, _13961, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _13995 = mix(_13978, _13961, vec4(_13310.w));
                                    }
                                    else
                                    {
                                        _13995 = _13310;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _13310 = vec4(_13912.xyz, _13995.w);
    }
    vec4 _16739 = _13310;
    vec4 _16740 = _13310;
    vec4 _16741 = _13310;
    vec3 _16742 = _4029;
    if (lit)
    {
        vec4 _4241 = vec4(0.0, 0.0, 0.0, _4002.w);
        vec4 _14044;
        if (STAGES > 0)
        {
            int _14084 = S0_COLOR_ARG1 & 15;
            vec4 _14081;
            if (_14084 == 0)
            {
                _14081 = _4241;
            }
            else
            {
                if (_14084 == 2)
                {
                    _14081 = _4552;
                }
                else
                {
                    if (_14084 == 3)
                    {
                        _14081 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14081 = _4241;
                    }
                }
            }
            int _14101 = S0_COLOR_ARG2 & 15;
            vec4 _14098;
            if (_14101 == 0)
            {
                _14098 = _4241;
            }
            else
            {
                if (_14101 == 2)
                {
                    _14098 = _4552;
                }
                else
                {
                    if (_14101 == 3)
                    {
                        _14098 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14098 = _4241;
                    }
                }
            }
            vec4 _14115;
            if (S0_COLOR_OP == 2)
            {
                _14115 = _14081;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _14115 = _14098;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _14115 = _14081 * _14098;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _14115 = (_14081 * _14098) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _14115 = _14081 + _14098;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _14115 = mix(_14098, _14081, vec4(_4552.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _14115 = mix(_14098, _14081, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _14115 = mix(_14098, _14081, vec4(_4002.w));
                                        }
                                        else
                                        {
                                            _14115 = _4241;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _14167 = S0_ALPHA_ARG1 & 15;
            vec4 _14164;
            if (_14167 == 0)
            {
                _14164 = _4241;
            }
            else
            {
                if (_14167 == 2)
                {
                    _14164 = _4552;
                }
                else
                {
                    if (_14167 == 3)
                    {
                        _14164 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14164 = _4241;
                    }
                }
            }
            int _14184 = S0_ALPHA_ARG2 & 15;
            vec4 _14181;
            if (_14184 == 0)
            {
                _14181 = _4241;
            }
            else
            {
                if (_14184 == 2)
                {
                    _14181 = _4552;
                }
                else
                {
                    if (_14184 == 3)
                    {
                        _14181 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14181 = _4241;
                    }
                }
            }
            vec4 _14198;
            if (S0_ALPHA_OP == 2)
            {
                _14198 = _14164;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _14198 = _14181;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _14198 = _14164 * _14181;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _14198 = (_14164 * _14181) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _14198 = _14164 + _14181;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _14198 = mix(_14181, _14164, vec4(_4552.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _14198 = mix(_14181, _14164, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _14198 = mix(_14181, _14164, vec4(_4002.w));
                                        }
                                        else
                                        {
                                            _14198 = _4241;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14044 = vec4(_14115.xyz, _14198.w);
        }
        else
        {
            _14044 = _4241;
        }
        if (STAGES > 1)
        {
            int _14261 = S1_COLOR_ARG1 & 15;
            vec4 _14258;
            if (_14261 == 0)
            {
                _14258 = _4241;
            }
            else
            {
                if (_14261 == 2)
                {
                    _14258 = _4026;
                }
                else
                {
                    if (_14261 == 3)
                    {
                        _14258 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14258 = _14044;
                    }
                }
            }
            int _14278 = S1_COLOR_ARG2 & 15;
            vec4 _14275;
            if (_14278 == 0)
            {
                _14275 = _4241;
            }
            else
            {
                if (_14278 == 2)
                {
                    _14275 = _4026;
                }
                else
                {
                    if (_14278 == 3)
                    {
                        _14275 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14275 = _14044;
                    }
                }
            }
            vec4 _14292;
            if (S1_COLOR_OP == 2)
            {
                _14292 = _14258;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _14292 = _14275;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _14292 = _14258 * _14275;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _14292 = (_14258 * _14275) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _14292 = _14258 + _14275;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _14292 = mix(_14275, _14258, vec4(_4026.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _14292 = mix(_14275, _14258, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _14292 = mix(_14275, _14258, vec4(_14044.w));
                                        }
                                        else
                                        {
                                            _14292 = _14044;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _14344 = S1_ALPHA_ARG1 & 15;
            vec4 _14341;
            if (_14344 == 0)
            {
                _14341 = _4241;
            }
            else
            {
                if (_14344 == 2)
                {
                    _14341 = _4026;
                }
                else
                {
                    if (_14344 == 3)
                    {
                        _14341 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14341 = _14044;
                    }
                }
            }
            int _14361 = S1_ALPHA_ARG2 & 15;
            vec4 _14358;
            if (_14361 == 0)
            {
                _14358 = _4241;
            }
            else
            {
                if (_14361 == 2)
                {
                    _14358 = _4026;
                }
                else
                {
                    if (_14361 == 3)
                    {
                        _14358 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14358 = _14044;
                    }
                }
            }
            vec4 _14375;
            if (S1_ALPHA_OP == 2)
            {
                _14375 = _14341;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _14375 = _14358;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _14375 = _14341 * _14358;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _14375 = (_14341 * _14358) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _14375 = _14341 + _14358;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _14375 = mix(_14358, _14341, vec4(_4026.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _14375 = mix(_14358, _14341, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _14375 = mix(_14358, _14341, vec4(_14044.w));
                                        }
                                        else
                                        {
                                            _14375 = _14044;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14044 = vec4(_14292.xyz, _14375.w);
        }
        if (STAGES > 2)
        {
            int _14438 = S2_COLOR_ARG1 & 15;
            vec4 _14435;
            if (_14438 == 0)
            {
                _14435 = _4241;
            }
            else
            {
                if (_14438 == 2)
                {
                    _14435 = _4027;
                }
                else
                {
                    if (_14438 == 3)
                    {
                        _14435 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14435 = _14044;
                    }
                }
            }
            int _14455 = S2_COLOR_ARG2 & 15;
            vec4 _14452;
            if (_14455 == 0)
            {
                _14452 = _4241;
            }
            else
            {
                if (_14455 == 2)
                {
                    _14452 = _4027;
                }
                else
                {
                    if (_14455 == 3)
                    {
                        _14452 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14452 = _14044;
                    }
                }
            }
            vec4 _14469;
            if (S2_COLOR_OP == 2)
            {
                _14469 = _14435;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _14469 = _14452;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _14469 = _14435 * _14452;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _14469 = (_14435 * _14452) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _14469 = _14435 + _14452;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _14469 = mix(_14452, _14435, vec4(_4027.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _14469 = mix(_14452, _14435, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _14469 = mix(_14452, _14435, vec4(_14044.w));
                                        }
                                        else
                                        {
                                            _14469 = _14044;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _14521 = S2_ALPHA_ARG1 & 15;
            vec4 _14518;
            if (_14521 == 0)
            {
                _14518 = _4241;
            }
            else
            {
                if (_14521 == 2)
                {
                    _14518 = _4027;
                }
                else
                {
                    if (_14521 == 3)
                    {
                        _14518 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14518 = _14044;
                    }
                }
            }
            int _14538 = S2_ALPHA_ARG2 & 15;
            vec4 _14535;
            if (_14538 == 0)
            {
                _14535 = _4241;
            }
            else
            {
                if (_14538 == 2)
                {
                    _14535 = _4027;
                }
                else
                {
                    if (_14538 == 3)
                    {
                        _14535 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14535 = _14044;
                    }
                }
            }
            vec4 _14552;
            if (S2_ALPHA_OP == 2)
            {
                _14552 = _14518;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _14552 = _14535;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _14552 = _14518 * _14535;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _14552 = (_14518 * _14535) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _14552 = _14518 + _14535;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _14552 = mix(_14535, _14518, vec4(_4027.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _14552 = mix(_14535, _14518, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _14552 = mix(_14535, _14518, vec4(_14044.w));
                                        }
                                        else
                                        {
                                            _14552 = _14044;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14044 = vec4(_14469.xyz, _14552.w);
        }
        if (STAGES > 3)
        {
            int _14615 = S3_COLOR_ARG1 & 15;
            vec4 _14612;
            if (_14615 == 0)
            {
                _14612 = _4241;
            }
            else
            {
                if (_14615 == 2)
                {
                    _14612 = _4028;
                }
                else
                {
                    if (_14615 == 3)
                    {
                        _14612 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14612 = _14044;
                    }
                }
            }
            int _14632 = S3_COLOR_ARG2 & 15;
            vec4 _14629;
            if (_14632 == 0)
            {
                _14629 = _4241;
            }
            else
            {
                if (_14632 == 2)
                {
                    _14629 = _4028;
                }
                else
                {
                    if (_14632 == 3)
                    {
                        _14629 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14629 = _14044;
                    }
                }
            }
            vec4 _14646;
            if (S3_COLOR_OP == 2)
            {
                _14646 = _14612;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _14646 = _14629;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _14646 = _14612 * _14629;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _14646 = (_14612 * _14629) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _14646 = _14612 + _14629;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _14646 = mix(_14629, _14612, vec4(_4028.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _14646 = mix(_14629, _14612, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _14646 = mix(_14629, _14612, vec4(_14044.w));
                                        }
                                        else
                                        {
                                            _14646 = _14044;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _14698 = S3_ALPHA_ARG1 & 15;
            vec4 _14695;
            if (_14698 == 0)
            {
                _14695 = _4241;
            }
            else
            {
                if (_14698 == 2)
                {
                    _14695 = _4028;
                }
                else
                {
                    if (_14698 == 3)
                    {
                        _14695 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14695 = _14044;
                    }
                }
            }
            int _14715 = S3_ALPHA_ARG2 & 15;
            vec4 _14712;
            if (_14715 == 0)
            {
                _14712 = _4241;
            }
            else
            {
                if (_14715 == 2)
                {
                    _14712 = _4028;
                }
                else
                {
                    if (_14715 == 3)
                    {
                        _14712 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14712 = _14044;
                    }
                }
            }
            vec4 _14729;
            if (S3_ALPHA_OP == 2)
            {
                _14729 = _14695;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _14729 = _14712;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _14729 = _14695 * _14712;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _14729 = (_14695 * _14712) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _14729 = _14695 + _14712;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _14729 = mix(_14712, _14695, vec4(_4028.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _14729 = mix(_14712, _14695, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _14729 = mix(_14712, _14695, vec4(_14044.w));
                                        }
                                        else
                                        {
                                            _14729 = _14044;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14044 = vec4(_14646.xyz, _14729.w);
        }
        _16740 = _14044;
        vec4 _14779;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _14779 = vec4(clamp(_4002.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _4002.w);
                break;
            }
            _14779 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _4002.w);
            break;
        } while(false);
        vec4 _14823;
        if (STAGES > 0)
        {
            int _14863 = S0_COLOR_ARG1 & 15;
            vec4 _14860;
            if (_14863 == 0)
            {
                _14860 = _14779;
            }
            else
            {
                if (_14863 == 2)
                {
                    _14860 = _4552;
                }
                else
                {
                    if (_14863 == 3)
                    {
                        _14860 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14860 = _14779;
                    }
                }
            }
            int _14880 = S0_COLOR_ARG2 & 15;
            vec4 _14877;
            if (_14880 == 0)
            {
                _14877 = _14779;
            }
            else
            {
                if (_14880 == 2)
                {
                    _14877 = _4552;
                }
                else
                {
                    if (_14880 == 3)
                    {
                        _14877 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14877 = _14779;
                    }
                }
            }
            vec4 _14894;
            if (S0_COLOR_OP == 2)
            {
                _14894 = _14860;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _14894 = _14877;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _14894 = _14860 * _14877;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _14894 = (_14860 * _14877) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _14894 = _14860 + _14877;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _14894 = mix(_14877, _14860, vec4(_4552.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _14894 = mix(_14877, _14860, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _14894 = mix(_14877, _14860, vec4(_14779.w));
                                        }
                                        else
                                        {
                                            _14894 = _14779;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _14946 = S0_ALPHA_ARG1 & 15;
            vec4 _14943;
            if (_14946 == 0)
            {
                _14943 = _14779;
            }
            else
            {
                if (_14946 == 2)
                {
                    _14943 = _4552;
                }
                else
                {
                    if (_14946 == 3)
                    {
                        _14943 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14943 = _14779;
                    }
                }
            }
            int _14963 = S0_ALPHA_ARG2 & 15;
            vec4 _14960;
            if (_14963 == 0)
            {
                _14960 = _14779;
            }
            else
            {
                if (_14963 == 2)
                {
                    _14960 = _4552;
                }
                else
                {
                    if (_14963 == 3)
                    {
                        _14960 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14960 = _14779;
                    }
                }
            }
            vec4 _14977;
            if (S0_ALPHA_OP == 2)
            {
                _14977 = _14943;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _14977 = _14960;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _14977 = _14943 * _14960;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _14977 = (_14943 * _14960) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _14977 = _14943 + _14960;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _14977 = mix(_14960, _14943, vec4(_4552.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _14977 = mix(_14960, _14943, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _14977 = mix(_14960, _14943, vec4(_14779.w));
                                        }
                                        else
                                        {
                                            _14977 = _14779;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14823 = vec4(_14894.xyz, _14977.w);
        }
        else
        {
            _14823 = _14779;
        }
        if (STAGES > 1)
        {
            int _15040 = S1_COLOR_ARG1 & 15;
            vec4 _15037;
            if (_15040 == 0)
            {
                _15037 = _14779;
            }
            else
            {
                if (_15040 == 2)
                {
                    _15037 = _4026;
                }
                else
                {
                    if (_15040 == 3)
                    {
                        _15037 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15037 = _14823;
                    }
                }
            }
            int _15057 = S1_COLOR_ARG2 & 15;
            vec4 _15054;
            if (_15057 == 0)
            {
                _15054 = _14779;
            }
            else
            {
                if (_15057 == 2)
                {
                    _15054 = _4026;
                }
                else
                {
                    if (_15057 == 3)
                    {
                        _15054 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15054 = _14823;
                    }
                }
            }
            vec4 _15071;
            if (S1_COLOR_OP == 2)
            {
                _15071 = _15037;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _15071 = _15054;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _15071 = _15037 * _15054;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _15071 = (_15037 * _15054) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _15071 = _15037 + _15054;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _15071 = mix(_15054, _15037, vec4(_4026.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _15071 = mix(_15054, _15037, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _15071 = mix(_15054, _15037, vec4(_14823.w));
                                        }
                                        else
                                        {
                                            _15071 = _14823;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15123 = S1_ALPHA_ARG1 & 15;
            vec4 _15120;
            if (_15123 == 0)
            {
                _15120 = _14779;
            }
            else
            {
                if (_15123 == 2)
                {
                    _15120 = _4026;
                }
                else
                {
                    if (_15123 == 3)
                    {
                        _15120 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15120 = _14823;
                    }
                }
            }
            int _15140 = S1_ALPHA_ARG2 & 15;
            vec4 _15137;
            if (_15140 == 0)
            {
                _15137 = _14779;
            }
            else
            {
                if (_15140 == 2)
                {
                    _15137 = _4026;
                }
                else
                {
                    if (_15140 == 3)
                    {
                        _15137 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15137 = _14823;
                    }
                }
            }
            vec4 _15154;
            if (S1_ALPHA_OP == 2)
            {
                _15154 = _15120;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _15154 = _15137;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _15154 = _15120 * _15137;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _15154 = (_15120 * _15137) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _15154 = _15120 + _15137;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _15154 = mix(_15137, _15120, vec4(_4026.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _15154 = mix(_15137, _15120, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _15154 = mix(_15137, _15120, vec4(_14823.w));
                                        }
                                        else
                                        {
                                            _15154 = _14823;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14823 = vec4(_15071.xyz, _15154.w);
        }
        if (STAGES > 2)
        {
            int _15217 = S2_COLOR_ARG1 & 15;
            vec4 _15214;
            if (_15217 == 0)
            {
                _15214 = _14779;
            }
            else
            {
                if (_15217 == 2)
                {
                    _15214 = _4027;
                }
                else
                {
                    if (_15217 == 3)
                    {
                        _15214 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15214 = _14823;
                    }
                }
            }
            int _15234 = S2_COLOR_ARG2 & 15;
            vec4 _15231;
            if (_15234 == 0)
            {
                _15231 = _14779;
            }
            else
            {
                if (_15234 == 2)
                {
                    _15231 = _4027;
                }
                else
                {
                    if (_15234 == 3)
                    {
                        _15231 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15231 = _14823;
                    }
                }
            }
            vec4 _15248;
            if (S2_COLOR_OP == 2)
            {
                _15248 = _15214;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _15248 = _15231;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _15248 = _15214 * _15231;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _15248 = (_15214 * _15231) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _15248 = _15214 + _15231;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _15248 = mix(_15231, _15214, vec4(_4027.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _15248 = mix(_15231, _15214, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _15248 = mix(_15231, _15214, vec4(_14823.w));
                                        }
                                        else
                                        {
                                            _15248 = _14823;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15300 = S2_ALPHA_ARG1 & 15;
            vec4 _15297;
            if (_15300 == 0)
            {
                _15297 = _14779;
            }
            else
            {
                if (_15300 == 2)
                {
                    _15297 = _4027;
                }
                else
                {
                    if (_15300 == 3)
                    {
                        _15297 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15297 = _14823;
                    }
                }
            }
            int _15317 = S2_ALPHA_ARG2 & 15;
            vec4 _15314;
            if (_15317 == 0)
            {
                _15314 = _14779;
            }
            else
            {
                if (_15317 == 2)
                {
                    _15314 = _4027;
                }
                else
                {
                    if (_15317 == 3)
                    {
                        _15314 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15314 = _14823;
                    }
                }
            }
            vec4 _15331;
            if (S2_ALPHA_OP == 2)
            {
                _15331 = _15297;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _15331 = _15314;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _15331 = _15297 * _15314;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _15331 = (_15297 * _15314) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _15331 = _15297 + _15314;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _15331 = mix(_15314, _15297, vec4(_4027.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _15331 = mix(_15314, _15297, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _15331 = mix(_15314, _15297, vec4(_14823.w));
                                        }
                                        else
                                        {
                                            _15331 = _14823;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14823 = vec4(_15248.xyz, _15331.w);
        }
        if (STAGES > 3)
        {
            int _15394 = S3_COLOR_ARG1 & 15;
            vec4 _15391;
            if (_15394 == 0)
            {
                _15391 = _14779;
            }
            else
            {
                if (_15394 == 2)
                {
                    _15391 = _4028;
                }
                else
                {
                    if (_15394 == 3)
                    {
                        _15391 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15391 = _14823;
                    }
                }
            }
            int _15411 = S3_COLOR_ARG2 & 15;
            vec4 _15408;
            if (_15411 == 0)
            {
                _15408 = _14779;
            }
            else
            {
                if (_15411 == 2)
                {
                    _15408 = _4028;
                }
                else
                {
                    if (_15411 == 3)
                    {
                        _15408 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15408 = _14823;
                    }
                }
            }
            vec4 _15425;
            if (S3_COLOR_OP == 2)
            {
                _15425 = _15391;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _15425 = _15408;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _15425 = _15391 * _15408;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _15425 = (_15391 * _15408) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _15425 = _15391 + _15408;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _15425 = mix(_15408, _15391, vec4(_4028.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _15425 = mix(_15408, _15391, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _15425 = mix(_15408, _15391, vec4(_14823.w));
                                        }
                                        else
                                        {
                                            _15425 = _14823;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15477 = S3_ALPHA_ARG1 & 15;
            vec4 _15474;
            if (_15477 == 0)
            {
                _15474 = _14779;
            }
            else
            {
                if (_15477 == 2)
                {
                    _15474 = _4028;
                }
                else
                {
                    if (_15477 == 3)
                    {
                        _15474 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15474 = _14823;
                    }
                }
            }
            int _15494 = S3_ALPHA_ARG2 & 15;
            vec4 _15491;
            if (_15494 == 0)
            {
                _15491 = _14779;
            }
            else
            {
                if (_15494 == 2)
                {
                    _15491 = _4028;
                }
                else
                {
                    if (_15494 == 3)
                    {
                        _15491 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15491 = _14823;
                    }
                }
            }
            vec4 _15508;
            if (S3_ALPHA_OP == 2)
            {
                _15508 = _15474;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _15508 = _15491;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _15508 = _15474 * _15491;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _15508 = (_15474 * _15491) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _15508 = _15474 + _15491;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _15508 = mix(_15491, _15474, vec4(_4028.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _15508 = mix(_15491, _15474, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _15508 = mix(_15491, _15474, vec4(_14823.w));
                                        }
                                        else
                                        {
                                            _15508 = _14823;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14823 = vec4(_15425.xyz, _15508.w);
        }
        _16741 = _14823;
    }
    if (ALPHA_TEST != 0)
    {
        if (_16739.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _16748 = _16739;
    vec4 _16749 = _16740;
    vec4 _16750 = _16741;
    vec3 _16751 = _16742;
    vec3 _15557;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        float _15618 = length(vNormal.xyz);
        vec3 _15615;
        if (_15618 > 9.9999999747524270787835121154785e-07)
        {
            _15615 = vNormal.xyz / vec3(_15618);
        }
        else
        {
            _15615 = vec3(0.0, 0.0, -1.0);
        }
        _15557 = _15615;
    }
    else
    {
        vec3 _15611 = dFdx(vView.xyz);
        vec3 _15614 = dFdy(vView.xyz);
        vec3 _15586 = normalize(cross(_15611, _15614));
        vec3 _15580;
        if (dot(_15586, vView.xyz) > 0.0)
        {
            _15580 = -_15586;
        }
        else
        {
            _15580 = _15586;
        }
        float _15593 = length(vNormal.xyz);
        if (_15593 > 9.9999999747524270787835121154785e-07)
        {
            _15580 = vNormal.xyz / vec3(_15593);
        }
        else
        {
            _15580 = vec3(0.0, 0.0, -1.0);
        }
        if (dot(_15580, _15580) < (-0.89999997615814208984375))
        {
            _15580 = -_15580;
        }
        _15557 = _15580;
    }
    vec3 _15627;
    if (lit)
    {
        vec3 _15728 = clamp(_16748.xyz, vec3(0.0), vec3(1.0));
        vec3 _15734 = abs(_15728);
        vec3 _15736 = _15734 * vec3(0.077399380505084991455078125);
        vec3 _15741 = pow((_15734 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _15729;
        if (_15734.x <= 0.040449999272823333740234375)
        {
            _15729 = _15736.x;
        }
        else
        {
            _15729 = _15741.x;
        }
        float _15730;
        if (_15734.y <= 0.040449999272823333740234375)
        {
            _15730 = _15736.y;
        }
        else
        {
            _15730 = _15741.y;
        }
        float _15731;
        if (_15734.z <= 0.040449999272823333740234375)
        {
            _15731 = _15736.z;
        }
        else
        {
            _15731 = _15741.z;
        }
        vec3 _15773 = clamp(_16749.xyz, vec3(0.0), vec3(1.0));
        vec3 _15779 = abs(_15773);
        vec3 _15781 = _15779 * vec3(0.077399380505084991455078125);
        vec3 _15786 = pow((_15779 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _15774;
        if (_15779.x <= 0.040449999272823333740234375)
        {
            _15774 = _15781.x;
        }
        else
        {
            _15774 = _15786.x;
        }
        float _15775;
        if (_15779.y <= 0.040449999272823333740234375)
        {
            _15775 = _15781.y;
        }
        else
        {
            _15775 = _15786.y;
        }
        float _15776;
        if (_15779.z <= 0.040449999272823333740234375)
        {
            _15776 = _15781.z;
        }
        else
        {
            _15776 = _15786.z;
        }
        _15627 = max((vec3(ivec3(sign(_15728))) * vec3(_15729, _15730, _15731)) - (vec3(ivec3(sign(_15773))) * vec3(_15774, _15775, _15776)), vec3(0.0));
    }
    else
    {
        _15627 = vec3(0.0);
    }
    bool _15822 = (SceneObject_1.gObjectFlags.x & 64) != 0;
    bool _15628;
    if (lit)
    {
        _15628 = (SceneObject_1.gObjectFlags.x & 4) != 0;
    }
    else
    {
        _15628 = false;
    }
    float _15629;
    if (_15628)
    {
        _15629 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
    }
    else
    {
        _15629 = 0.0;
    }
    if (_15822)
    {
        _15629 = clamp(SceneMaterial_1.gTextureFactor.w, 0.0, 1.0);
    }
    vec4 _15941 = vec4(_15627, _15629);
    int _15630;
    if (lit)
    {
        if ((SceneObject_1.gObjectFlags.x & 16) != 0)
        {
            _15630 = 3;
        }
        else
        {
            _15630 = 1;
        }
    }
    else
    {
        _15630 = 0;
    }
    vec3 _15844 = _15557 / vec3((abs(_15557.x) + abs(_15557.y)) + abs(_15557.z));
    vec2 _15830;
    if (_15844.z < 0.0)
    {
        float _15831;
        if (_15844.x >= 0.0)
        {
            _15831 = 1.0;
        }
        else
        {
            _15831 = -1.0;
        }
        float _15832;
        if (_15844.y >= 0.0)
        {
            _15832 = 1.0;
        }
        else
        {
            _15832 = -1.0;
        }
        _15830 = (vec2(1.0) - abs(_15844.yx)) * vec2(_15831, _15832);
    }
    else
    {
        _15830 = _15844.xy;
    }
    if (lit)
    {
        int _15693 = _15630;
        if (_15822)
        {
            _15630 = 1024;
        }
        else
        {
            _15630 = 0;
        }
        _15629 = float((_15693 + (((SceneObject_1.gObjectFlags.x >> 8) & 255) << 2)) + _15630);
    }
    else
    {
        _15629 = 0.0;
    }
    vec4 _15942 = vec4((_15830 * 0.5) + vec2(0.5), (-1.0) - clamp(log2(max(SceneMaterial_1.gMatParams.x, 1.0)) * 0.125, 0.0, 1.0), _15629);
    float _15873;
    if (vView.w != 0.0)
    {
        _15873 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
    }
    else
    {
        _15873 = 1.0;
    }
    vec4 _15943 = vec4(SceneEnvironment_1.gFogColor.xyz, _15873);
    vec3 _15898 = clamp(_16750.xyz, vec3(0.0), vec3(1.0));
    vec3 _15904 = abs(_15898);
    vec3 _15906 = _15904 * vec3(0.077399380505084991455078125);
    vec3 _15911 = pow((_15904 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _15899;
    if (_15904.x <= 0.040449999272823333740234375)
    {
        _15899 = _15906.x;
    }
    else
    {
        _15899 = _15911.x;
    }
    float _15900;
    if (_15904.y <= 0.040449999272823333740234375)
    {
        _15900 = _15906.y;
    }
    else
    {
        _15900 = _15911.y;
    }
    float _15901;
    if (_15904.z <= 0.040449999272823333740234375)
    {
        _15901 = _15906.z;
    }
    else
    {
        _15901 = _15911.z;
    }
    vec4 _15715 = vec4(vec3(ivec3(sign(_15898))) * vec3(_15899, _15900, _15901), 1.0);
    vec3 _15718 = _15715.xyz + _16751;
    vec4 _16919 = _15715;
    _16919.x = _15718.x;
    _16919.y = _15718.y;
    _16919.z = _15718.z;
    rhi_FragColor = _15941;
    rhi_FragColor1 = _15942;
    rhi_FragColor2 = _15943;
    rhi_FragColor3 = _16919;
}

