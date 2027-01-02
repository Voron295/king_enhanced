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
    bool _12793 = false;
    bool _12586 = false;
    bool _11881 = false;
    bool _10064 = false;
    bool _9857 = false;
    bool _9152 = false;
    bool _7335 = false;
    bool _7128 = false;
    bool _6423 = false;
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    vec4 _3865;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        _3865 = vDiffuse;
    }
    else
    {
        _3865 = SceneMaterial_1.gMatDiffuse;
    }
    bool _3900 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    vec3 _4107 = dFdx(vView.xyz);
    vec3 _4110 = dFdy(vView.xyz);
    vec3 _3905 = cross(_4107, _4110);
    bool _3906 = STAGES > 0;
    vec4 _3883;
    if (_3906)
    {
        if (S0_TEX != 0)
        {
            vec2 _4111;
            if (S0_UV == 1)
            {
                _4111 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _4111 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _4111 = vUv3;
                    }
                    else
                    {
                        _4111 = vUv0;
                    }
                }
            }
            _3883 = texture(tex0, _4111);
        }
        else
        {
            _3883 = vec4(1.0);
        }
    }
    else
    {
        _3883 = vec4(1.0);
    }
    bool _3918 = STAGES > 1;
    vec4 _3884;
    vec2 _3885;
    if (_3918)
    {
        if (S1_TEX != 0)
        {
            vec2 _4131;
            if (S1_UV == 1)
            {
                _4131 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _4131 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _4131 = vUv3;
                    }
                    else
                    {
                        _4131 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _4151;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _4170 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _4173 = cos(_4170) * SceneMaterial_1.gStageBump.data[0].x;
                        float _4175 = sin(_4170) * SceneMaterial_1.gStageBump.data[0].x;
                        _4151 = vec4(_4173, _4175, -_4175, _4173);
                    }
                    else
                    {
                        _4151 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _4187 = ((_3883.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _4189 = _4187.x;
                    float _4192 = _4187.y;
                    _3885 = _4131 + vec2((_4151.x * _4189) + (_4151.z * _4192), (_4151.y * _4189) + (_4151.w * _4192));
                }
                else
                {
                    _3885 = _4131;
                }
            }
            else
            {
                _3885 = _4131;
            }
            _3884 = texture(tex1, _3885);
        }
        else
        {
            _3884 = vec4(1.0);
        }
    }
    else
    {
        _3884 = vec4(1.0);
    }
    bool _3943 = STAGES > 2;
    vec4 _3886;
    if (_3943)
    {
        if (S2_TEX != 0)
        {
            vec2 _4201;
            if (S2_UV == 1)
            {
                _4201 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _4201 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _4201 = vUv3;
                    }
                    else
                    {
                        _4201 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _4221;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _4240 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _4243 = cos(_4240) * SceneMaterial_1.gStageBump.data[1].x;
                        float _4245 = sin(_4240) * SceneMaterial_1.gStageBump.data[1].x;
                        _4221 = vec4(_4243, _4245, -_4245, _4243);
                    }
                    else
                    {
                        _4221 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _4257 = ((_3884.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _4259 = _4257.x;
                    float _4262 = _4257.y;
                    _3885 = _4201 + vec2((_4221.x * _4259) + (_4221.z * _4262), (_4221.y * _4259) + (_4221.w * _4262));
                }
                else
                {
                    _3885 = _4201;
                }
            }
            else
            {
                _3885 = _4201;
            }
            _3886 = texture(tex2, _3885);
        }
        else
        {
            _3886 = vec4(1.0);
        }
    }
    else
    {
        _3886 = vec4(1.0);
    }
    bool _3968 = STAGES > 3;
    vec4 _3887;
    if (_3968)
    {
        if (S3_TEX != 0)
        {
            vec2 _4271;
            if (S3_UV == 1)
            {
                _4271 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _4271 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _4271 = vUv3;
                    }
                    else
                    {
                        _4271 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _4291;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _4310 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _4313 = cos(_4310) * SceneMaterial_1.gStageBump.data[2].x;
                        float _4315 = sin(_4310) * SceneMaterial_1.gStageBump.data[2].x;
                        _4291 = vec4(_4313, _4315, -_4315, _4313);
                    }
                    else
                    {
                        _4291 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _4327 = ((_3886.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _4329 = _4327.x;
                    float _4332 = _4327.y;
                    _3885 = _4271 + vec2((_4291.x * _4329) + (_4291.z * _4332), (_4291.y * _4329) + (_4291.w * _4332));
                }
                else
                {
                    _3885 = _4271;
                }
            }
            else
            {
                _3885 = _4271;
            }
            _3887 = texture(tex3, _3885);
        }
        else
        {
            _3887 = vec4(1.0);
        }
    }
    else
    {
        _3887 = vec4(1.0);
    }
    if (_3906)
    {
        if (S0_TEX == 2)
        {
            if (_3883.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3918)
    {
        if (S1_TEX == 2)
        {
            if (_3884.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3943)
    {
        if (S2_TEX == 2)
        {
            if (_3886.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_3968)
    {
        if (S3_TEX == 2)
        {
            if (_3887.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _3888;
    if (_3900)
    {
        _3888 = S0_COLOR_OP != 22;
    }
    else
    {
        _3888 = false;
    }
    vec4 _4341;
    if (_3888)
    {
        vec3 _4390 = clamp(_3883.xyz, vec3(0.0), vec3(1.0));
        vec3 _4358 = _4390 * 12.9200000762939453125;
        vec3 _4362 = (pow(_4390, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _4352;
        if (_4390.x <= 0.003130800090730190277099609375)
        {
            _4352 = _4358.x;
        }
        else
        {
            _4352 = _4362.x;
        }
        float _4353;
        if (_4390.y <= 0.003130800090730190277099609375)
        {
            _4353 = _4358.y;
        }
        else
        {
            _4353 = _4362.y;
        }
        float _4354;
        if (_4390.z <= 0.003130800090730190277099609375)
        {
            _4354 = _4358.z;
        }
        else
        {
            _4354 = _4362.z;
        }
        _4341 = vec4(vec3(_4352, _4353, _4354), _3883.w);
    }
    else
    {
        _4341 = _3883;
    }
    bool _4391;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4391 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _4391 = false;
    }
    vec4 _4392;
    if (_4391)
    {
        _4392 = vec4(0.0, 0.0, 0.0, _4341.w);
    }
    else
    {
        _4392 = _4341;
    }
    if (_3900)
    {
        _3888 = S1_COLOR_OP != 22;
    }
    else
    {
        _3888 = false;
    }
    vec4 _4419;
    if (_3888)
    {
        vec3 _4468 = clamp(_3884.xyz, vec3(0.0), vec3(1.0));
        vec3 _4436 = _4468 * 12.9200000762939453125;
        vec3 _4440 = (pow(_4468, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _4430;
        if (_4468.x <= 0.003130800090730190277099609375)
        {
            _4430 = _4436.x;
        }
        else
        {
            _4430 = _4440.x;
        }
        float _4431;
        if (_4468.y <= 0.003130800090730190277099609375)
        {
            _4431 = _4436.y;
        }
        else
        {
            _4431 = _4440.y;
        }
        float _4432;
        if (_4468.z <= 0.003130800090730190277099609375)
        {
            _4432 = _4436.z;
        }
        else
        {
            _4432 = _4440.z;
        }
        _4419 = vec4(vec3(_4430, _4431, _4432), _3884.w);
    }
    else
    {
        _4419 = _3884;
    }
    bool _4469;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4469 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _4469 = false;
    }
    vec4 _4470;
    if (_4469)
    {
        _4470 = vec4(0.0, 0.0, 0.0, _4419.w);
    }
    else
    {
        _4470 = _4419;
    }
    vec4 _3889 = _4470;
    if (_3900)
    {
        _3888 = S2_COLOR_OP != 22;
    }
    else
    {
        _3888 = false;
    }
    vec4 _4497;
    if (_3888)
    {
        vec3 _4546 = clamp(_3886.xyz, vec3(0.0), vec3(1.0));
        vec3 _4514 = _4546 * 12.9200000762939453125;
        vec3 _4518 = (pow(_4546, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _4508;
        if (_4546.x <= 0.003130800090730190277099609375)
        {
            _4508 = _4514.x;
        }
        else
        {
            _4508 = _4518.x;
        }
        float _4509;
        if (_4546.y <= 0.003130800090730190277099609375)
        {
            _4509 = _4514.y;
        }
        else
        {
            _4509 = _4518.y;
        }
        float _4510;
        if (_4546.z <= 0.003130800090730190277099609375)
        {
            _4510 = _4514.z;
        }
        else
        {
            _4510 = _4518.z;
        }
        _4497 = vec4(vec3(_4508, _4509, _4510), _3886.w);
    }
    else
    {
        _4497 = _3886;
    }
    bool _4547;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4547 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _4547 = false;
    }
    vec4 _4548;
    if (_4547)
    {
        _4548 = vec4(0.0, 0.0, 0.0, _4497.w);
    }
    else
    {
        _4548 = _4497;
    }
    vec4 _3890 = _4548;
    vec4 _4575;
    if (_3900)
    {
        vec3 _4624 = clamp(_3887.xyz, vec3(0.0), vec3(1.0));
        vec3 _4592 = _4624 * 12.9200000762939453125;
        vec3 _4596 = (pow(_4624, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _4586;
        if (_4624.x <= 0.003130800090730190277099609375)
        {
            _4586 = _4592.x;
        }
        else
        {
            _4586 = _4596.x;
        }
        float _4587;
        if (_4624.y <= 0.003130800090730190277099609375)
        {
            _4587 = _4592.y;
        }
        else
        {
            _4587 = _4596.y;
        }
        float _4588;
        if (_4624.z <= 0.003130800090730190277099609375)
        {
            _4588 = _4592.z;
        }
        else
        {
            _4588 = _4596.z;
        }
        _4575 = vec4(vec3(_4586, _4587, _4588), _3887.w);
    }
    else
    {
        _4575 = _3887;
    }
    bool _4625;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _4625 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _4625 = false;
    }
    vec4 _4626;
    if (_4625)
    {
        _4626 = vec4(0.0, 0.0, 0.0, _4575.w);
    }
    else
    {
        _4626 = _4575;
    }
    vec4 _3891 = _4626;
    vec3 _3892 = vec3(0.0);
    do
    {
        if (SceneWater_1.gWaterProbe.w < 0.0)
        {
            break;
        }
        int _4669 = (SceneObject_1.gObjectFlags.x >> 16) & 3;
        vec2 _4654;
        if (S0_COLOR_OP == 22)
        {
            if (S0_TEX != 0)
            {
                vec4 _4737;
                if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                {
                    float _4756 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                    float _4759 = cos(_4756) * SceneMaterial_1.gStageBump.data[0].x;
                    float _4761 = sin(_4756) * SceneMaterial_1.gStageBump.data[0].x;
                    _4737 = vec4(_4759, _4761, -_4761, _4759);
                }
                else
                {
                    _4737 = SceneMaterial_1.gStageBump.data[0];
                }
                vec2 _4773 = ((_3883.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _4775 = _4773.x;
                float _4778 = _4773.y;
                _4654 = vec2((_4737.x * _4775) + (_4737.z * _4778), (_4737.y * _4775) + (_4737.w * _4778));
            }
            else
            {
                _4654 = vec2(0.0);
            }
        }
        else
        {
            _4654 = vec2(0.0);
        }
        vec2 _4655;
        if (S1_COLOR_OP == 22)
        {
            if (S1_TEX != 0)
            {
                vec4 _4787;
                if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                {
                    float _4806 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                    float _4809 = cos(_4806) * SceneMaterial_1.gStageBump.data[1].x;
                    float _4811 = sin(_4806) * SceneMaterial_1.gStageBump.data[1].x;
                    _4787 = vec4(_4809, _4811, -_4811, _4809);
                }
                else
                {
                    _4787 = SceneMaterial_1.gStageBump.data[1];
                }
                vec2 _4823 = ((_3884.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _4825 = _4823.x;
                float _4828 = _4823.y;
                _4655 = vec2((_4787.x * _4825) + (_4787.z * _4828), (_4787.y * _4825) + (_4787.w * _4828));
            }
            else
            {
                _4655 = vec2(0.0);
            }
        }
        else
        {
            _4655 = vec2(0.0);
        }
        vec2 _4656;
        if (S2_COLOR_OP == 22)
        {
            if (S2_TEX != 0)
            {
                vec4 _4837;
                if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                {
                    float _4856 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                    float _4859 = cos(_4856) * SceneMaterial_1.gStageBump.data[2].x;
                    float _4861 = sin(_4856) * SceneMaterial_1.gStageBump.data[2].x;
                    _4837 = vec4(_4859, _4861, -_4861, _4859);
                }
                else
                {
                    _4837 = SceneMaterial_1.gStageBump.data[2];
                }
                vec2 _4873 = ((_3886.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                float _4875 = _4873.x;
                float _4878 = _4873.y;
                _4656 = vec2((_4837.x * _4875) + (_4837.z * _4878), (_4837.y * _4875) + (_4837.w * _4878));
            }
            else
            {
                _4656 = vec2(0.0);
            }
        }
        else
        {
            _4656 = vec2(0.0);
        }
        if (STAGES > 1)
        {
            if (S1_TEX != 0)
            {
                if (_4669 == 1)
                {
                    vec3 _4887;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _4887 = vNormal.xyz;
                    }
                    else
                    {
                        _4887 = _3905;
                    }
                    if (dot(_4887, vView.xyz) > 0.0)
                    {
                        _4887 = -_4887;
                    }
                    vec3 _5091 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5128 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5132 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5136 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5137 = cross(_5132, _5136);
                    vec3 _5146 = vec3(dot(_5091, _5137), dot(_5091, cross(_5136, _5128)), dot(_5091, cross(_5128, _5132))) / vec3(dot(_5128, _5137));
                    vec3 _4912 = -vView.xyz;
                    vec3 _5237 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5241 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5245 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5246 = cross(_5241, _5245);
                    vec3 _4914 = normalize(vec3(dot(_4912, _5246), dot(_4912, cross(_5245, _5237)), dot(_4912, cross(_5237, _5241))) / vec3(dot(_5237, _5246)));
                    vec3 _5346 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5350 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5354 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _5355 = cross(_5350, _5354);
                    vec3 _4917 = normalize(vec3(dot(_4887, _5355), dot(_4887, cross(_5354, _5346)), dot(_4887, cross(_5346, _5350))) / vec3(dot(_5346, _5355)));
                    vec3 _4922 = normalize(vec3(_4917.xy * 0.00999999977648258209228515625, _4917.z));
                    vec3 _4888;
                    if (abs(_4922.z) < 0.89999997615814208984375)
                    {
                        _4888 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _4888 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _4931 = normalize(cross(_4888, _4922));
                    vec2 _4935 = _4654 * SceneWater_1.gWaterParams.x;
                    vec3 _4943 = normalize((_4922 + (_4931 * _4935.x)) + (cross(_4922, _4931) * _4935.y));
                    vec3 _4945 = reflect(-_4914, _4943);
                    float _4946 = dot(_4945, _4922);
                    vec3 _4889;
                    if (_4946 < 0.0)
                    {
                        _4889 = normalize(_4945 - (_4922 * (2.0 * _4946)));
                    }
                    else
                    {
                        _4889 = _4945;
                    }
                    float _5454 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _5476 = vec4(_5146, 1.0);
                    vec3 _5484 = vec3(dot(_5476, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_5476, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_5476, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _5523 = _5484 + (vec3(dot(_4922, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_4922, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_4922, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_5484.z))));
                    vec3 _4970 = normalize(vec3(dot(_4889, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_4889, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_4889, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _5561 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _16345;
                    float _16346;
                    float _16347;
                    float _16348;
                    float _16349;
                    do
                    {
                        vec2 _16381 = vec2(0.0);
                        float _16382 = 0.0;
                        float _16383 = 0.0;
                        float _16384 = 0.0;
                        float _16385 = 0.0;
                        bool _5583;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _5583 = true;
                        }
                        else
                        {
                            _5583 = _5454 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_5583)
                        {
                            _5583 = true;
                        }
                        else
                        {
                            _5583 = _5523.z <= 0.0500000007450580596923828125;
                        }
                        if (_5583)
                        {
                            _16345 = _16381;
                            _16346 = _16382;
                            _16347 = _16383;
                            _16348 = _16384;
                            _16349 = _16385;
                            break;
                        }
                        float _5638 = _4970.z;
                        float _5584;
                        if (_5638 < 0.0)
                        {
                            _5584 = min(SceneWater_1.gWaterSsr.params.z, (_5523.z - 0.0500000007450580596923828125) / (-_5638));
                        }
                        else
                        {
                            _5584 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_5584 <= 0.0)
                        {
                            _16345 = _16381;
                            _16346 = _16382;
                            _16347 = _16383;
                            _16348 = _16384;
                            _16349 = _16385;
                            break;
                        }
                        vec3 _5655 = _5523 + (_4970 * _5584);
                        float _5944 = _5523.z;
                        vec3 _5965 = vec3((((vec2(((_5523.x * SceneWater_1.gWaterSsr.projection.x) / _5944) + SceneWater_1.gWaterSsr.projection.z, -(((_5523.y * SceneWater_1.gWaterSsr.projection.y) / _5944) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _5944);
                        float _5972 = _5655.z;
                        vec3 _5993 = vec3((((vec2(((_5655.x * SceneWater_1.gWaterSsr.projection.x) / _5972) + SceneWater_1.gWaterSsr.projection.z, -(((_5655.y * SceneWater_1.gWaterSsr.projection.y) / _5972) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _5972);
                        vec2 _5665 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _5667 = _5965.xy;
                        vec2 _5668 = _5993.xy - _5667;
                        float _5669 = length(_5668);
                        float _5997 = _5668.x;
                        float _5994;
                        if (_5997 > 0.0)
                        {
                            _5994 = min(1.0, (_5665.x - _5965.x) / _5997);
                        }
                        else
                        {
                            if (_5997 < 0.0)
                            {
                                _5994 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _5965.x) / _5997);
                            }
                            else
                            {
                                _5994 = 1.0;
                            }
                        }
                        float _6016 = _5668.y;
                        if (_6016 > 0.0)
                        {
                            _5994 = min(_5994, (_5665.y - _5965.y) / _6016);
                        }
                        else
                        {
                            if (_6016 < 0.0)
                            {
                                _5994 = min(_5994, (SceneWater_1.gWaterSsr.viewport.y - _5965.y) / _6016);
                            }
                        }
                        float _6037 = max(_5994, 0.0);
                        if ((_5669 * _6037) < 1.5)
                        {
                            _16345 = _16381;
                            _16346 = _16382;
                            _16347 = _16383;
                            _16348 = _16384;
                            _16349 = _16385;
                            break;
                        }
                        int _5678 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _5587 = -1.0;
                        _5583 = true;
                        bool _5585 = false;
                        float _5588 = _5523.z;
                        float _5589 = 0.0;
                        bool _5586 = true;
                        float _5590 = 0.0;
                        int _5591 = 0;
                        int _5592 = 0;
                        float _5680 = _5965.z;
                        float _5685 = float(_5678);
                        float _5689 = _5993.z - _5680;
                        float _5593;
                        float _5594;
                        bool _5595;
                        bool _5596;
                        bool _5597;
                        bool _5598;
                        bool _5599;
                        bool _5600;
                        bool _5601;
                        bool _5605;
                        float _5606;
                        float _5607;
                        for (;;)
                        {
                            if (!(_5591 < 128))
                            {
                                _5593 = -1.0;
                                break;
                            }
                            if (_5592 >= _5678)
                            {
                                _5593 = -1.0;
                                break;
                            }
                            float _5708 = (((float(_5592) + 1.0) - _5561) / _5685) * _6037;
                            float _5710 = 1.0 / mix(_5680, _5993.z, _5708);
                            float _5713 = (_5587 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_5583)
                            {
                                _5595 = !_5585;
                            }
                            else
                            {
                                _5595 = false;
                            }
                            if (_5595)
                            {
                                _5596 = _5587 > 0.0;
                            }
                            else
                            {
                                _5596 = false;
                            }
                            if (_5596)
                            {
                                _5597 = _5588 < _5713;
                            }
                            else
                            {
                                _5597 = false;
                            }
                            if (_5597)
                            {
                                _5598 = _5713 < _5710;
                            }
                            else
                            {
                                _5598 = false;
                            }
                            if (_5598)
                            {
                                float _5743 = ((1.0 / _5713) - _5680) / _5689;
                                if (_5743 > _5589)
                                {
                                    _5599 = _5743 < _5708;
                                }
                                else
                                {
                                    _5599 = false;
                                }
                                if (_5599)
                                {
                                    _5593 = _5743;
                                    _5594 = _5713;
                                }
                                else
                                {
                                    _5593 = _5708;
                                    _5594 = _5710;
                                }
                            }
                            else
                            {
                                _5599 = _5598;
                                _5593 = _5708;
                                _5594 = _5710;
                            }
                            if (!_5599)
                            {
                                _5592++;
                            }
                            if ((_5593 * _5669) >= 1.5)
                            {
                                float _5765 = _5593;
                                vec2 _5767 = mix(_5667, _5993.xy, vec2(_5765));
                                vec4 _6047 = texelFetch(tex11, ivec2(int(_5767.x), int(_5767.y)), 0);
                                float _6049 = _6047.w;
                                float _5770 = _5594 - _6049;
                                if (_5770 > 0.0)
                                {
                                    _5600 = _5583;
                                }
                                else
                                {
                                    _5600 = false;
                                }
                                if (_5600)
                                {
                                    _5601 = _5770 < (SceneWater_1.gWaterSsr.params.y + abs(_5594 - _5588));
                                }
                                else
                                {
                                    _5601 = false;
                                }
                                if (_5601)
                                {
                                    float _5602 = _5589;
                                    float _5603 = _5593;
                                    int _5604 = 0;
                                    for (;;)
                                    {
                                        if (!(_5604 < 5))
                                        {
                                            break;
                                        }
                                        float _5801 = (_5602 + _5603) * 0.5;
                                        vec2 _5805 = mix(_5667, _5993.xy, vec2(_5801));
                                        if ((1.0 / mix(_5680, _5993.z, _5801)) > texelFetch(tex11, ivec2(int(_5805.x), int(_5805.y)), 0).w)
                                        {
                                            _5606 = _5602;
                                            _5607 = _5801;
                                        }
                                        else
                                        {
                                            _5606 = _5801;
                                            _5607 = _5603;
                                        }
                                        _5602 = _5606;
                                        _5603 = _5607;
                                        _5604++;
                                        continue;
                                    }
                                    float _5823 = 1.0 / mix(_5680, _5993.z, _5602);
                                    float _5826 = 1.0 / mix(_5680, _5993.z, _5603);
                                    vec2 _5831 = mix(_5667, _5993.xy, vec2(_5603));
                                    if ((_5826 - texelFetch(tex11, ivec2(int(_5831.x), int(_5831.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_5826 - _5823)))
                                    {
                                        vec2 _6077 = mix(_5667, _5993.xy, vec2(_5602)) - vec2(0.5);
                                        vec2 _6078 = floor(_6077);
                                        vec2 _6079 = _6077 - _6078;
                                        vec2 _6081 = _6078 + vec2(0.5);
                                        vec2 _6083 = _6078 + vec2(1.5, 0.5);
                                        float _6085 = _6079.x;
                                        vec2 _6087 = _6078 + vec2(0.5, 1.5);
                                        vec2 _6089 = _6078 + vec2(1.5);
                                        float _5841 = _5823 - mix(mix(texelFetch(tex11, ivec2(int(_6081.x), int(_6081.y)), 0).w, texelFetch(tex11, ivec2(int(_6083.x), int(_6083.y)), 0).w, _6085), mix(texelFetch(tex11, ivec2(int(_6087.x), int(_6087.y)), 0).w, texelFetch(tex11, ivec2(int(_6089.x), int(_6089.y)), 0).w, _6085), _6079.y);
                                        vec2 _6145 = mix(_5667, _5993.xy, vec2(_5603)) - vec2(0.5);
                                        vec2 _6146 = floor(_6145);
                                        vec2 _6147 = _6145 - _6146;
                                        vec2 _6149 = _6146 + vec2(0.5);
                                        vec2 _6151 = _6146 + vec2(1.5, 0.5);
                                        float _6153 = _6147.x;
                                        vec2 _6155 = _6146 + vec2(0.5, 1.5);
                                        vec2 _6157 = _6146 + vec2(1.5);
                                        float _5846 = _5826 - mix(mix(texelFetch(tex11, ivec2(int(_6149.x), int(_6149.y)), 0).w, texelFetch(tex11, ivec2(int(_6151.x), int(_6151.y)), 0).w, _6153), mix(texelFetch(tex11, ivec2(int(_6155.x), int(_6155.y)), 0).w, texelFetch(tex11, ivec2(int(_6157.x), int(_6157.y)), 0).w, _6153), _6147.y);
                                        if (_5846 > _5841)
                                        {
                                            _5587 = max(_5602 + ((_5603 - _5602) * clamp((-_5841) / (_5846 - _5841), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _5587 = _5603;
                                        }
                                        _5593 = _5587;
                                        break;
                                    }
                                }
                                bool _5866 = _5770 <= 0.0;
                                if (_5586)
                                {
                                    _5605 = _5866;
                                }
                                else
                                {
                                    _5605 = false;
                                }
                                _5586 = _5605;
                                _5587 = _6049;
                                _5583 = _5866;
                            }
                            if (_5586)
                            {
                                _5590 = _5593;
                            }
                            _5585 = _5599;
                            _5588 = _5594;
                            _5589 = _5593;
                            _5591++;
                            continue;
                        }
                        if (_5593 < 0.0)
                        {
                            float _6216 = _5523.z;
                            float _6217 = _5655.z - _6216;
                            float _6210;
                            if (abs(_6217) > 9.9999997473787516355514526367188e-05)
                            {
                                _6210 = clamp(((1.0 / mix(_5680, _5993.z, _5590)) - _6216) / _6217, 0.0, 1.0);
                            }
                            else
                            {
                                _6210 = _5590;
                            }
                            float _6227 = _6210 * _5584;
                            _16385 = _6227;
                            _16345 = _16381;
                            _16346 = _16382;
                            _16347 = _16383;
                            _16348 = _16384;
                            _16349 = _6227;
                            break;
                        }
                        vec2 _16410 = mix(_5667, _5993.xy, vec2(_5593));
                        float _16411 = 1.0 / mix(_5680, _5993.z, _5593);
                        float _6234 = _5523.z;
                        float _6235 = _5655.z - _6234;
                        float _6228;
                        if (abs(_6235) > 9.9999997473787516355514526367188e-05)
                        {
                            _6228 = clamp(((1.0 / mix(_5680, _5993.z, _5593)) - _6234) / _6235, 0.0, 1.0);
                        }
                        else
                        {
                            _6228 = _5593;
                        }
                        float _6245 = _6228 * _5584;
                        float _16412 = _6245;
                        float _16414 = _6245;
                        vec2 _5912 = min(_16410 - SceneWater_1.gWaterSsr.viewport.xy, _5665 - _16410) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _5594 = clamp(min(_5912.x, _5912.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _5594 = 1.0;
                        }
                        _16345 = _16410;
                        _16346 = _16411;
                        _16347 = _16412;
                        _16348 = ((_5594 * clamp((_5638 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_16412 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _5454));
                        _16349 = _16414;
                        break;
                    } while(false);
                    vec3 _16311;
                    bool _16312;
                    do
                    {
                        vec3 _16324 = _4889;
                        bool _16325 = false;
                        if (_16347 > 0.0)
                        {
                            vec3 _6259 = (_5146 + (_4889 * _16347)) - SceneWater_1.gWaterProbe.xyz;
                            float _6260 = length(_6259);
                            if (_6260 > 0.5)
                            {
                                vec3 _6264 = _6259 / vec3(_6260);
                                _16324 = _6264;
                                _16311 = _6264;
                                _16312 = _16325;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _6292;
                            do
                            {
                                vec3 _6293 = _5146;
                                int _6302 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_6302 == 1)
                                {
                                    vec3 _6312 = _6293;
                                    vec2 _6318 = abs(_6312.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _6323 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_6318.x, _6318.y));
                                    if (_6323 <= 0.0)
                                    {
                                        _6292 = _4889;
                                        break;
                                    }
                                    vec3 _6328 = _6293;
                                    _6328.z = clamp(_6328.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _6293 = _6328;
                                    float _6294;
                                    if (abs(_4889.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _6294 = _4889.x;
                                    }
                                    else
                                    {
                                        _6294 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _6295;
                                    if (abs(_4889.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _6295 = _4889.y;
                                    }
                                    else
                                    {
                                        _6295 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _6296;
                                    if (abs(_4889.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _6296 = _4889.z;
                                    }
                                    else
                                    {
                                        _6296 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _6353 = _6294;
                                    vec3 _6356 = vec3(_6353, _6295, _6296);
                                    vec3 _6363 = max((SceneWater_1.gWaterBoxMax.xyz - _6293) / _6356, (SceneWater_1.gWaterBoxMin.xyz - _6293) / _6356);
                                    float _6368 = min(_6363.x, min(_6363.y, _6363.z));
                                    if (_6368 <= 0.0)
                                    {
                                        _6292 = _4889;
                                        break;
                                    }
                                    vec3 _6376 = normalize((_6293 + (_4889 * _6368)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_4889.z > 0.0)
                                    {
                                        _6294 = _6323 * clamp((_6376.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _6294 = _6323;
                                    }
                                    _6292 = normalize(mix(_4889, _6376, vec3(_6294)));
                                    break;
                                }
                                if (_6302 == 2)
                                {
                                    vec3 _6400;
                                    do
                                    {
                                        vec3 _6404 = _6293 - SceneWater_1.gWaterProbe.xyz;
                                        float _6405 = dot(_6404, _4889);
                                        float _6408 = dot(_6404, _6404) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_6408 >= 0.0)
                                        {
                                            _6400 = _4889;
                                            break;
                                        }
                                        _6400 = normalize(_6404 + (_4889 * ((-_6405) + sqrt(max((_6405 * _6405) - _6408, 0.0)))));
                                        break;
                                    } while(false);
                                    _6292 = _6400;
                                    break;
                                }
                                _6292 = _4889;
                                break;
                            } while(false);
                            _16324 = _6292;
                            _16311 = _6292;
                            _16312 = _16325;
                            break;
                        }
                        _6423 = false;
                        vec3 _6249;
                        bool _6424;
                        do
                        {
                            _6249 = _4889;
                            float _6574 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _6438 = _5146 - SceneWater_1.gWaterProbe.xyz;
                            float _6440 = max(length(_6438), 0.5);
                            float _6425;
                            if (length(_6438) > 0.5)
                            {
                                _6425 = length(_6438) - textureLod(tex10, vec3(_6438.xzy), 0.0).w;
                            }
                            else
                            {
                                _6425 = -1.0;
                            }
                            float _6426;
                            if (_16349 > 0.0)
                            {
                                vec3 _6452 = _6438 + (_4889 * _16349);
                                vec3 _6605 = vec3(_6452.xzy);
                                vec3 _6607;
                                do
                                {
                                    vec3 _6611 = abs(_6605);
                                    float _6612 = _6611.x;
                                    float _6613 = _6611.y;
                                    float _6616 = max(_6612, max(_6613, _6611.z));
                                    vec3 _6618 = _6605 / vec3(_6616);
                                    vec3 _6633 = (((min(floor(((_6618 * 0.5) + vec3(0.5)) * _6574), vec3(_6574 - 1.0)) + vec3(0.5)) / vec3(_6574)) * 2.0) - vec3(1.0);
                                    if (_6612 >= _6616)
                                    {
                                        _6607 = vec3(_6618.x, _6633.yz);
                                        break;
                                    }
                                    if (_6613 >= _6616)
                                    {
                                        _6607 = vec3(_6633.x, _6618.y, _6633.z);
                                        break;
                                    }
                                    _6607 = vec3(_6633.xy, _6618.z);
                                    break;
                                } while(false);
                                _6425 = _16349;
                                _6426 = length(_6452) - textureLod(tex10, _6607, 0.0).w;
                            }
                            else
                            {
                                float _6449 = _6425;
                                _6425 = 0.0;
                                _6426 = _6449;
                            }
                            int _6427 = 1;
                            bool _6428;
                            float _6433;
                            vec3 _6671;
                            vec3 _6735;
                            for (;;)
                            {
                                bool _6457_ladder_break = false;
                                do
                                {
                                    if (!(_6427 <= 12))
                                    {
                                        _6457_ladder_break = true;
                                        break;
                                    }
                                    float _6466 = float(_6427) * 0.07916666567325592041015625;
                                    float _6469 = (_6440 * _6466) / (1.0 - _6466);
                                    if (_6469 <= _6425)
                                    {
                                        break;
                                    }
                                    vec3 _6475 = _6438 + (_4889 * _6469);
                                    vec3 _6669 = vec3(_6475.xzy);
                                    do
                                    {
                                        vec3 _6675 = abs(_6669);
                                        float _6676 = _6675.x;
                                        float _6677 = _6675.y;
                                        float _6680 = max(_6676, max(_6677, _6675.z));
                                        vec3 _6682 = _6669 / vec3(_6680);
                                        vec3 _6697 = (((min(floor(((_6682 * 0.5) + vec3(0.5)) * _6574), vec3(_6574 - 1.0)) + vec3(0.5)) / vec3(_6574)) * 2.0) - vec3(1.0);
                                        if (_6676 >= _6680)
                                        {
                                            _6671 = vec3(_6682.x, _6697.yz);
                                            break;
                                        }
                                        if (_6677 >= _6680)
                                        {
                                            _6671 = vec3(_6697.x, _6682.y, _6697.z);
                                            break;
                                        }
                                        _6671 = vec3(_6697.xy, _6682.z);
                                        break;
                                    } while(false);
                                    float _6663 = length(_6475) - textureLod(tex10, _6671, 0.0).w;
                                    if (_6663 >= 0.0)
                                    {
                                        _6428 = _6426 < 0.0;
                                    }
                                    else
                                    {
                                        _6428 = false;
                                    }
                                    if (_6428)
                                    {
                                        float _6429 = _6425;
                                        float _6430 = _6469;
                                        float _6431 = _6663;
                                        int _6432 = 0;
                                        for (;;)
                                        {
                                            if (!(_6432 < 5))
                                            {
                                                break;
                                            }
                                            float _6495 = _6430;
                                            float _6497 = (_6429 + _6495) * 0.5;
                                            vec3 _6499 = _6438 + (_4889 * _6497);
                                            vec3 _6733 = vec3(_6499.xzy);
                                            do
                                            {
                                                vec3 _6739 = abs(_6733);
                                                float _6740 = _6739.x;
                                                float _6741 = _6739.y;
                                                float _6744 = max(_6740, max(_6741, _6739.z));
                                                vec3 _6746 = _6733 / vec3(_6744);
                                                vec3 _6761 = (((min(floor(((_6746 * 0.5) + vec3(0.5)) * _6574), vec3(_6574 - 1.0)) + vec3(0.5)) / vec3(_6574)) * 2.0) - vec3(1.0);
                                                if (_6740 >= _6744)
                                                {
                                                    _6735 = vec3(_6746.x, _6761.yz);
                                                    break;
                                                }
                                                if (_6741 >= _6744)
                                                {
                                                    _6735 = vec3(_6761.x, _6746.y, _6761.z);
                                                    break;
                                                }
                                                _6735 = vec3(_6761.xy, _6746.z);
                                                break;
                                            } while(false);
                                            float _6727 = length(_6499) - textureLod(tex10, _6735, 0.0).w;
                                            if (_6727 >= 0.0)
                                            {
                                                _6430 = _6497;
                                                _6431 = _6727;
                                            }
                                            else
                                            {
                                                _6429 = _6497;
                                            }
                                            _6432++;
                                            continue;
                                        }
                                        vec3 _6513 = _6438 + (_4889 * _6430);
                                        if (_6431 <= ((0.5 + ((length(_6513) * 12.0) / _6574)) + (_6430 - _6429)))
                                        {
                                            vec3 _6528 = _6438 + (_4889 * _6429);
                                            float _6790 = length(_6528) - textureLod(tex10, vec3(_6528.xzy), 0.0).w;
                                            float _6805 = length(_6513) - textureLod(tex10, vec3(_6513.xzy), 0.0).w;
                                            if (_6805 > _6790)
                                            {
                                                _6433 = max(_6429 + ((_6430 - _6429) * clamp((-_6790) / (_6805 - _6790), -1.0, 2.0)), 0.5 * _6430);
                                            }
                                            else
                                            {
                                                _6433 = _6430;
                                            }
                                            _6249 = _6438 + (_4889 * _6433);
                                            _6423 = true;
                                            _6424 = true;
                                            _6457_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _6425 = _6469;
                                    _6426 = _6663;
                                    break;
                                } while(false);
                                if (_6457_ladder_break)
                                {
                                    break;
                                }
                                _6427++;
                                continue;
                            }
                            if (_6423)
                            {
                                break;
                            }
                            _6423 = true;
                            _6424 = false;
                            break;
                        } while(false);
                        if (_6424)
                        {
                            vec3 _6279 = normalize(_6249);
                            _16324 = _6279;
                            _16311 = _6279;
                            _16312 = _16325;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _16325 = true;
                            vec3 _6813;
                            do
                            {
                                vec3 _6817 = _5146 - SceneWater_1.gWaterFarProbe.xyz;
                                float _6818 = dot(_6817, _4889);
                                float _6821 = dot(_6817, _6817) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_6821 >= 0.0)
                                {
                                    _6813 = _4889;
                                    break;
                                }
                                _6813 = normalize(_6817 + (_4889 * ((-_6818) + sqrt(max((_6818 * _6818) - _6821, 0.0)))));
                                break;
                            } while(false);
                            _16324 = _6813;
                        }
                        _16311 = _16324;
                        _16312 = _16325;
                        break;
                    } while(false);
                    vec3 _6841 = vec3(_16311.xzy);
                    float _6856 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _6858;
                    do
                    {
                        if (_16312)
                        {
                            _6858 = textureLod(tex14, _6841, _6856);
                            break;
                        }
                        _6858 = textureLod(tex10, _6841, _6856);
                        break;
                    } while(false);
                    vec3 _4890;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _6878 = vec2(max(_5454, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _16284 = _4889;
                        vec3 _16285 = _4922;
                        vec2 _16288 = _6878 * _6878;
                        vec3 _6885 = _4922 - (_4889 * dot(_4922, _4889));
                        float _6886 = length(_6885);
                        vec3 _6873;
                        if (_6886 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_4889.z) < 0.89999997615814208984375)
                            {
                                _6873 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _6873 = vec3(1.0, 0.0, 0.0);
                            }
                            _6873 = normalize(cross(cross(_4889, _6873), _4889));
                        }
                        else
                        {
                            _6873 = _6885 / vec3(_6886);
                        }
                        vec3 _6907 = cross(_4889, _6873);
                        int _4891 = 0;
                        _4890 = _6858.xyz;
                        vec3 _6917;
                        bool _6918;
                        vec3 _6919;
                        for (;;)
                        {
                            if (!(_4891 < 32))
                            {
                                break;
                            }
                            if (_4891 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _6924 = SceneWater_1.gWaterLights.data[_4891].xyz - _5146;
                                float _6925 = length(_6924);
                                if (_6925 < 0.00999999977648258209228515625)
                                {
                                    _6917 = vec3(0.0);
                                    break;
                                }
                                vec3 _6930 = _6924 / vec3(_6925);
                                float _6932 = dot(_6930, _16284);
                                float _6936 = clamp(dot(_6930, _16285) * 20.0, 0.0, 1.0);
                                if (_6932 < 0.001000000047497451305389404296875)
                                {
                                    _6918 = true;
                                }
                                else
                                {
                                    _6918 = _6936 <= 0.0;
                                }
                                if (_6918)
                                {
                                    _6917 = vec3(0.0);
                                    break;
                                }
                                float _6948 = atan(SceneWater_1.gWaterLights.data[_4891].w / max(_6925, 5.0));
                                float _6949 = _6948 * _6948;
                                vec2 _6952 = _16288 + vec2(_6949);
                                vec2 _6959 = vec2(dot(_6930, _6907), dot(_6930, _6873)) / vec2(_6932);
                                float _6960 = _6959.x;
                                float _6962 = _6952.x;
                                float _6965 = _6959.y;
                                float _6967 = _6952.y;
                                float _6969 = (1.0 + ((_6960 * _6960) / _6962)) + ((_6965 * _6965) / _6967);
                                vec3 _6980 = SceneWater_1.gWaterLightColors.data[_4891].xyz * ((_6949 * _6936) / (((((sqrt(_6962 * _6967) * _6969) * _6969) * _6932) * _6932) * _6932));
                                if (max(_6980.x, max(_6980.y, _6980.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _6917 = vec3(0.0);
                                    break;
                                }
                                vec3 _6989 = SceneWater_1.gWaterLights.data[_4891].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _6990 = length(_6989);
                                if (_6990 > 0.00999999977648258209228515625)
                                {
                                    _6919 = _6980 * clamp(((textureLod(tex10, vec3((_6989 / vec3(_6990)).xzy), 0.0).w - _6990) / max(SceneWater_1.gWaterLightColors.data[_4891].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _6919 = _6980;
                                }
                                _6917 = _6919;
                                break;
                            } while(false);
                            _4891++;
                            _4890 += _6917;
                            continue;
                        }
                    }
                    else
                    {
                        _4890 = _6858.xyz;
                    }
                    vec4 _7037;
                    do
                    {
                        if (_16348 <= 0.0)
                        {
                            _7037 = vec4(0.0);
                            break;
                        }
                        float _7054 = ((_5454 * SceneWater_1.gWaterSsr.fade.y) * _16347) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16346, 0.0500000007450580596923828125)));
                        vec3 _7038;
                        if (false)
                        {
                            float _7070 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _7079 = clamp(log2(max(max(_7054, _7054 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _7039 = 0;
                            _7038 = vec3(0.0);
                            vec3 _7336;
                            float _7491;
                            float _7508;
                            float _7525;
                            for (;;)
                            {
                                if (!(_7039 < 4))
                                {
                                    break;
                                }
                                vec2 _7100 = vec2(_16345.x, clamp(_16345.y + ((((float(_7039) + _5561) * 0.5) - 1.0) * _7054), SceneWater_1.gWaterSsr.viewport.y, _7070));
                                _7335 = false;
                                do
                                {
                                    float _7349 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16346, 0.0500000007450580596923828125)));
                                    vec2 _7352 = _7100 / SceneWater_1.gWaterSsr.target.xy;
                                    int _7337 = 0;
                                    float _7338 = _7079;
                                    float _7339 = 1.0;
                                    vec3 _7340 = vec3(0.0);
                                    vec2 _7354 = _7100 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_7337 < 8))
                                        {
                                            break;
                                        }
                                        if (_7338 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _7368 = _7338;
                                        vec4 _7369 = textureLod(tex11, _7352, _7368);
                                        float _7496 = (0.25 + (0.0500000007450580596923828125 * _16346)) + (exp2(_7368) * _7349);
                                        float _7498 = abs(_7369.w - _16346);
                                        if (_7498 < (2.0 * _7496))
                                        {
                                            _7491 = clamp(2.0 - (_7498 / _7496), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _7491 = 0.0;
                                        }
                                        float _7376 = _7339;
                                        float _7377 = _7491 * _7376;
                                        vec3 _7381 = _7340 + (_7369.xyz * _7377);
                                        float _7383 = _7376 - _7377;
                                        if (_7383 <= 0.001000000047497451305389404296875)
                                        {
                                            _7335 = true;
                                            _7336 = _7381;
                                            break;
                                        }
                                        _7337++;
                                        _7338 -= 1.0;
                                        _7339 = _7383;
                                        _7340 = _7381;
                                        continue;
                                    }
                                    if (_7335)
                                    {
                                        break;
                                    }
                                    vec4 _7398 = textureLod(tex11, _7352, 0.0);
                                    vec4 _7341 = _7398;
                                    float _7513 = (0.25 + (0.0500000007450580596923828125 * _16346)) + _7349;
                                    float _7515 = abs(_7398.w - _16346);
                                    if (_7515 < (2.0 * _7513))
                                    {
                                        _7508 = clamp(2.0 - (_7515 / _7513), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _7508 = 0.0;
                                    }
                                    if (_7508 < 1.0)
                                    {
                                        vec2 _7404 = floor(_7354);
                                        vec2 _7405 = _7354 - _7404;
                                        int _7342 = 0;
                                        vec3 _7344 = vec3(0.0);
                                        float _7343 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_7342 < 4))
                                            {
                                                break;
                                            }
                                            int _7414 = _7342;
                                            vec2 _7420 = vec2(float(_7414 & 1), float(_7414 >> 1));
                                            vec2 _7423 = (_7404 + _7420) + vec2(0.5);
                                            vec4 _7431 = texelFetch(tex11, ivec2(int(_7423.x), int(_7423.y)), 0);
                                            vec2 _7435 = mix(vec2(1.0) - _7405, _7405, _7420);
                                            float _7530 = (0.25 + (0.0500000007450580596923828125 * _16346)) + _7349;
                                            float _7532 = abs(_7431.w - _16346);
                                            if (_7532 < (2.0 * _7530))
                                            {
                                                _7525 = clamp(2.0 - (_7532 / _7530), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _7525 = 0.0;
                                            }
                                            float _7441 = (_7435.x * _7435.y) * _7525;
                                            _7342++;
                                            _7344 += (_7431.xyz * _7441);
                                            _7343 += _7441;
                                            continue;
                                        }
                                        if (_7343 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _7461 = _7341;
                                            vec3 _7464 = mix(_7344 / vec3(_7343), _7461.xyz, vec3(_7508));
                                            vec4 _16649 = _7461;
                                            _16649.x = _7464.x;
                                            _16649.y = _7464.y;
                                            _16649.z = _7464.z;
                                            _7341 = _16649;
                                        }
                                    }
                                    _7335 = true;
                                    _7336 = _7340 + (_7341.xyz * _7339);
                                    break;
                                } while(false);
                                _7039++;
                                _7038 += _7336;
                                continue;
                            }
                            _7038 *= vec3(0.25);
                        }
                        else
                        {
                            _7128 = false;
                            vec3 _7129;
                            do
                            {
                                float _7142 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16346, 0.0500000007450580596923828125)));
                                vec2 _7145 = _16345 / SceneWater_1.gWaterSsr.target.xy;
                                int _7130 = 0;
                                float _7131 = clamp(log2(max(_7054, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _7132 = 1.0;
                                vec3 _7133 = vec3(0.0);
                                vec2 _7147 = _16345 - vec2(0.5);
                                float _7284;
                                for (;;)
                                {
                                    if (!(_7130 < 8))
                                    {
                                        break;
                                    }
                                    if (_7131 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _7161 = _7131;
                                    vec4 _7162 = textureLod(tex11, _7145, _7161);
                                    float _7289 = (0.25 + (0.0500000007450580596923828125 * _16346)) + (exp2(_7161) * _7142);
                                    float _7291 = abs(_7162.w - _16346);
                                    if (_7291 < (2.0 * _7289))
                                    {
                                        _7284 = clamp(2.0 - (_7291 / _7289), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _7284 = 0.0;
                                    }
                                    float _7169 = _7132;
                                    float _7170 = _7284 * _7169;
                                    vec3 _7174 = _7133 + (_7162.xyz * _7170);
                                    float _7176 = _7169 - _7170;
                                    if (_7176 <= 0.001000000047497451305389404296875)
                                    {
                                        _7128 = true;
                                        _7129 = _7174;
                                        break;
                                    }
                                    _7130++;
                                    _7131 -= 1.0;
                                    _7132 = _7176;
                                    _7133 = _7174;
                                    continue;
                                }
                                if (_7128)
                                {
                                    break;
                                }
                                vec4 _7191 = textureLod(tex11, _7145, 0.0);
                                vec4 _7134 = _7191;
                                float _7306 = (0.25 + (0.0500000007450580596923828125 * _16346)) + _7142;
                                float _7308 = abs(_7191.w - _16346);
                                float _7301;
                                if (_7308 < (2.0 * _7306))
                                {
                                    _7301 = clamp(2.0 - (_7308 / _7306), 0.0, 1.0);
                                }
                                else
                                {
                                    _7301 = 0.0;
                                }
                                if (_7301 < 1.0)
                                {
                                    vec2 _7197 = floor(_7147);
                                    vec2 _7198 = _7147 - _7197;
                                    int _7135 = 0;
                                    vec3 _7137 = vec3(0.0);
                                    float _7136 = 0.0;
                                    float _7318;
                                    for (;;)
                                    {
                                        if (!(_7135 < 4))
                                        {
                                            break;
                                        }
                                        int _7207 = _7135;
                                        vec2 _7213 = vec2(float(_7207 & 1), float(_7207 >> 1));
                                        vec2 _7216 = (_7197 + _7213) + vec2(0.5);
                                        vec4 _7224 = texelFetch(tex11, ivec2(int(_7216.x), int(_7216.y)), 0);
                                        vec2 _7228 = mix(vec2(1.0) - _7198, _7198, _7213);
                                        float _7323 = (0.25 + (0.0500000007450580596923828125 * _16346)) + _7142;
                                        float _7325 = abs(_7224.w - _16346);
                                        if (_7325 < (2.0 * _7323))
                                        {
                                            _7318 = clamp(2.0 - (_7325 / _7323), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _7318 = 0.0;
                                        }
                                        float _7234 = (_7228.x * _7228.y) * _7318;
                                        _7135++;
                                        _7137 += (_7224.xyz * _7234);
                                        _7136 += _7234;
                                        continue;
                                    }
                                    if (_7136 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _7254 = _7134;
                                        vec3 _7257 = mix(_7137 / vec3(_7136), _7254.xyz, vec3(_7301));
                                        vec4 _16643 = _7254;
                                        _16643.x = _7257.x;
                                        _16643.y = _7257.y;
                                        _16643.z = _7257.z;
                                        _7134 = _16643;
                                    }
                                }
                                _7128 = true;
                                _7129 = _7133 + (_7134.xyz * _7132);
                                break;
                            } while(false);
                            _7038 = _7129;
                        }
                        _7037 = vec4(_7038, _16348);
                        break;
                    } while(false);
                    vec3 _7561;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _7561 = _7037.xyz * _7037.w;
                            break;
                        }
                        _7561 = mix(_4890, _7037.xyz, vec3(_7037.w));
                        break;
                    } while(false);
                    float _5053 = 1.0 - clamp(dot(_4943, _4914), 0.0, 1.0);
                    float _5054 = _5053 * _5053;
                    float _4892;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _4892 = 1.0;
                    }
                    else
                    {
                        _4892 = _3889.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _5054) * _5054) * _5053), SceneWater_1.gWaterParams.y);
                    }
                    _3892 = max(_7561 - vec3(1.0), vec3(0.0)) * _4892;
                    vec3 _7617 = clamp(_7561, vec3(0.0), vec3(1.0));
                    vec3 _7585 = _7617 * 12.9200000762939453125;
                    vec3 _7589 = (pow(_7617, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _7579;
                    if (_7617.x <= 0.003130800090730190277099609375)
                    {
                        _7579 = _7585.x;
                    }
                    else
                    {
                        _7579 = _7589.x;
                    }
                    float _7580;
                    if (_7617.y <= 0.003130800090730190277099609375)
                    {
                        _7580 = _7585.y;
                    }
                    else
                    {
                        _7580 = _7589.y;
                    }
                    float _7581;
                    if (_7617.z <= 0.003130800090730190277099609375)
                    {
                        _7581 = _7585.z;
                    }
                    else
                    {
                        _7581 = _7589.z;
                    }
                    _3889 = vec4(vec3(_7579, _7580, _7581), _4892);
                }
            }
        }
        if (STAGES > 2)
        {
            if (S2_TEX != 0)
            {
                if (_4669 == 2)
                {
                    vec3 _7618;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _7618 = vNormal.xyz;
                    }
                    else
                    {
                        _7618 = _3905;
                    }
                    if (dot(_7618, vView.xyz) > 0.0)
                    {
                        _7618 = -_7618;
                    }
                    vec3 _7822 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7858 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7862 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7866 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7867 = cross(_7862, _7866);
                    vec3 _7876 = vec3(dot(_7822, _7867), dot(_7822, cross(_7866, _7858)), dot(_7822, cross(_7858, _7862))) / vec3(dot(_7858, _7867));
                    vec3 _7643 = -vView.xyz;
                    vec3 _7967 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7971 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7975 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _7976 = cross(_7971, _7975);
                    vec3 _7645 = normalize(vec3(dot(_7643, _7976), dot(_7643, cross(_7975, _7967)), dot(_7643, cross(_7967, _7971))) / vec3(dot(_7967, _7976)));
                    vec3 _8076 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8080 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8084 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _8085 = cross(_8080, _8084);
                    vec3 _7648 = normalize(vec3(dot(_7618, _8085), dot(_7618, cross(_8084, _8076)), dot(_7618, cross(_8076, _8080))) / vec3(dot(_8076, _8085)));
                    vec3 _7653 = normalize(vec3(_7648.xy * 0.00999999977648258209228515625, _7648.z));
                    vec3 _7619;
                    if (abs(_7653.z) < 0.89999997615814208984375)
                    {
                        _7619 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _7619 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _7662 = normalize(cross(_7619, _7653));
                    vec2 _7666 = _4655 * SceneWater_1.gWaterParams.x;
                    vec3 _7674 = normalize((_7653 + (_7662 * _7666.x)) + (cross(_7653, _7662) * _7666.y));
                    vec3 _7676 = reflect(-_7645, _7674);
                    float _7677 = dot(_7676, _7653);
                    vec3 _7620;
                    if (_7677 < 0.0)
                    {
                        _7620 = normalize(_7676 - (_7653 * (2.0 * _7677)));
                    }
                    else
                    {
                        _7620 = _7676;
                    }
                    float _8184 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _8205 = vec4(_7876, 1.0);
                    vec3 _8213 = vec3(dot(_8205, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_8205, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_8205, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _8252 = _8213 + (vec3(dot(_7653, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_7653, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_7653, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_8213.z))));
                    vec3 _7701 = normalize(vec3(dot(_7620, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_7620, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_7620, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _8290 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _16087;
                    float _16088;
                    float _16089;
                    float _16090;
                    float _16091;
                    do
                    {
                        vec2 _16123 = vec2(0.0);
                        float _16124 = 0.0;
                        float _16125 = 0.0;
                        float _16126 = 0.0;
                        float _16127 = 0.0;
                        bool _8312;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _8312 = true;
                        }
                        else
                        {
                            _8312 = _8184 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_8312)
                        {
                            _8312 = true;
                        }
                        else
                        {
                            _8312 = _8252.z <= 0.0500000007450580596923828125;
                        }
                        if (_8312)
                        {
                            _16087 = _16123;
                            _16088 = _16124;
                            _16089 = _16125;
                            _16090 = _16126;
                            _16091 = _16127;
                            break;
                        }
                        float _8367 = _7701.z;
                        float _8313;
                        if (_8367 < 0.0)
                        {
                            _8313 = min(SceneWater_1.gWaterSsr.params.z, (_8252.z - 0.0500000007450580596923828125) / (-_8367));
                        }
                        else
                        {
                            _8313 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_8313 <= 0.0)
                        {
                            _16087 = _16123;
                            _16088 = _16124;
                            _16089 = _16125;
                            _16090 = _16126;
                            _16091 = _16127;
                            break;
                        }
                        vec3 _8384 = _8252 + (_7701 * _8313);
                        float _8673 = _8252.z;
                        vec3 _8694 = vec3((((vec2(((_8252.x * SceneWater_1.gWaterSsr.projection.x) / _8673) + SceneWater_1.gWaterSsr.projection.z, -(((_8252.y * SceneWater_1.gWaterSsr.projection.y) / _8673) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _8673);
                        float _8701 = _8384.z;
                        vec3 _8722 = vec3((((vec2(((_8384.x * SceneWater_1.gWaterSsr.projection.x) / _8701) + SceneWater_1.gWaterSsr.projection.z, -(((_8384.y * SceneWater_1.gWaterSsr.projection.y) / _8701) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _8701);
                        vec2 _8394 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _8396 = _8694.xy;
                        vec2 _8397 = _8722.xy - _8396;
                        float _8398 = length(_8397);
                        float _8726 = _8397.x;
                        float _8723;
                        if (_8726 > 0.0)
                        {
                            _8723 = min(1.0, (_8394.x - _8694.x) / _8726);
                        }
                        else
                        {
                            if (_8726 < 0.0)
                            {
                                _8723 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _8694.x) / _8726);
                            }
                            else
                            {
                                _8723 = 1.0;
                            }
                        }
                        float _8745 = _8397.y;
                        if (_8745 > 0.0)
                        {
                            _8723 = min(_8723, (_8394.y - _8694.y) / _8745);
                        }
                        else
                        {
                            if (_8745 < 0.0)
                            {
                                _8723 = min(_8723, (SceneWater_1.gWaterSsr.viewport.y - _8694.y) / _8745);
                            }
                        }
                        float _8766 = max(_8723, 0.0);
                        if ((_8398 * _8766) < 1.5)
                        {
                            _16087 = _16123;
                            _16088 = _16124;
                            _16089 = _16125;
                            _16090 = _16126;
                            _16091 = _16127;
                            break;
                        }
                        int _8407 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _8316 = -1.0;
                        _8312 = true;
                        bool _8314 = false;
                        float _8317 = _8252.z;
                        float _8318 = 0.0;
                        bool _8315 = true;
                        float _8319 = 0.0;
                        int _8320 = 0;
                        int _8321 = 0;
                        float _8409 = _8694.z;
                        float _8414 = float(_8407);
                        float _8418 = _8722.z - _8409;
                        float _8322;
                        float _8323;
                        bool _8324;
                        bool _8325;
                        bool _8326;
                        bool _8327;
                        bool _8328;
                        bool _8329;
                        bool _8330;
                        bool _8334;
                        float _8335;
                        float _8336;
                        for (;;)
                        {
                            if (!(_8320 < 128))
                            {
                                _8322 = -1.0;
                                break;
                            }
                            if (_8321 >= _8407)
                            {
                                _8322 = -1.0;
                                break;
                            }
                            float _8437 = (((float(_8321) + 1.0) - _8290) / _8414) * _8766;
                            float _8439 = 1.0 / mix(_8409, _8722.z, _8437);
                            float _8442 = (_8316 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_8312)
                            {
                                _8324 = !_8314;
                            }
                            else
                            {
                                _8324 = false;
                            }
                            if (_8324)
                            {
                                _8325 = _8316 > 0.0;
                            }
                            else
                            {
                                _8325 = false;
                            }
                            if (_8325)
                            {
                                _8326 = _8317 < _8442;
                            }
                            else
                            {
                                _8326 = false;
                            }
                            if (_8326)
                            {
                                _8327 = _8442 < _8439;
                            }
                            else
                            {
                                _8327 = false;
                            }
                            if (_8327)
                            {
                                float _8472 = ((1.0 / _8442) - _8409) / _8418;
                                if (_8472 > _8318)
                                {
                                    _8328 = _8472 < _8437;
                                }
                                else
                                {
                                    _8328 = false;
                                }
                                if (_8328)
                                {
                                    _8322 = _8472;
                                    _8323 = _8442;
                                }
                                else
                                {
                                    _8322 = _8437;
                                    _8323 = _8439;
                                }
                            }
                            else
                            {
                                _8328 = _8327;
                                _8322 = _8437;
                                _8323 = _8439;
                            }
                            if (!_8328)
                            {
                                _8321++;
                            }
                            if ((_8322 * _8398) >= 1.5)
                            {
                                float _8494 = _8322;
                                vec2 _8496 = mix(_8396, _8722.xy, vec2(_8494));
                                vec4 _8776 = texelFetch(tex11, ivec2(int(_8496.x), int(_8496.y)), 0);
                                float _8778 = _8776.w;
                                float _8499 = _8323 - _8778;
                                if (_8499 > 0.0)
                                {
                                    _8329 = _8312;
                                }
                                else
                                {
                                    _8329 = false;
                                }
                                if (_8329)
                                {
                                    _8330 = _8499 < (SceneWater_1.gWaterSsr.params.y + abs(_8323 - _8317));
                                }
                                else
                                {
                                    _8330 = false;
                                }
                                if (_8330)
                                {
                                    float _8331 = _8318;
                                    float _8332 = _8322;
                                    int _8333 = 0;
                                    for (;;)
                                    {
                                        if (!(_8333 < 5))
                                        {
                                            break;
                                        }
                                        float _8530 = (_8331 + _8332) * 0.5;
                                        vec2 _8534 = mix(_8396, _8722.xy, vec2(_8530));
                                        if ((1.0 / mix(_8409, _8722.z, _8530)) > texelFetch(tex11, ivec2(int(_8534.x), int(_8534.y)), 0).w)
                                        {
                                            _8335 = _8331;
                                            _8336 = _8530;
                                        }
                                        else
                                        {
                                            _8335 = _8530;
                                            _8336 = _8332;
                                        }
                                        _8331 = _8335;
                                        _8332 = _8336;
                                        _8333++;
                                        continue;
                                    }
                                    float _8552 = 1.0 / mix(_8409, _8722.z, _8331);
                                    float _8555 = 1.0 / mix(_8409, _8722.z, _8332);
                                    vec2 _8560 = mix(_8396, _8722.xy, vec2(_8332));
                                    if ((_8555 - texelFetch(tex11, ivec2(int(_8560.x), int(_8560.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_8555 - _8552)))
                                    {
                                        vec2 _8806 = mix(_8396, _8722.xy, vec2(_8331)) - vec2(0.5);
                                        vec2 _8807 = floor(_8806);
                                        vec2 _8808 = _8806 - _8807;
                                        vec2 _8810 = _8807 + vec2(0.5);
                                        vec2 _8812 = _8807 + vec2(1.5, 0.5);
                                        float _8814 = _8808.x;
                                        vec2 _8816 = _8807 + vec2(0.5, 1.5);
                                        vec2 _8818 = _8807 + vec2(1.5);
                                        float _8570 = _8552 - mix(mix(texelFetch(tex11, ivec2(int(_8810.x), int(_8810.y)), 0).w, texelFetch(tex11, ivec2(int(_8812.x), int(_8812.y)), 0).w, _8814), mix(texelFetch(tex11, ivec2(int(_8816.x), int(_8816.y)), 0).w, texelFetch(tex11, ivec2(int(_8818.x), int(_8818.y)), 0).w, _8814), _8808.y);
                                        vec2 _8874 = mix(_8396, _8722.xy, vec2(_8332)) - vec2(0.5);
                                        vec2 _8875 = floor(_8874);
                                        vec2 _8876 = _8874 - _8875;
                                        vec2 _8878 = _8875 + vec2(0.5);
                                        vec2 _8880 = _8875 + vec2(1.5, 0.5);
                                        float _8882 = _8876.x;
                                        vec2 _8884 = _8875 + vec2(0.5, 1.5);
                                        vec2 _8886 = _8875 + vec2(1.5);
                                        float _8575 = _8555 - mix(mix(texelFetch(tex11, ivec2(int(_8878.x), int(_8878.y)), 0).w, texelFetch(tex11, ivec2(int(_8880.x), int(_8880.y)), 0).w, _8882), mix(texelFetch(tex11, ivec2(int(_8884.x), int(_8884.y)), 0).w, texelFetch(tex11, ivec2(int(_8886.x), int(_8886.y)), 0).w, _8882), _8876.y);
                                        if (_8575 > _8570)
                                        {
                                            _8316 = max(_8331 + ((_8332 - _8331) * clamp((-_8570) / (_8575 - _8570), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _8316 = _8332;
                                        }
                                        _8322 = _8316;
                                        break;
                                    }
                                }
                                bool _8595 = _8499 <= 0.0;
                                if (_8315)
                                {
                                    _8334 = _8595;
                                }
                                else
                                {
                                    _8334 = false;
                                }
                                _8315 = _8334;
                                _8316 = _8778;
                                _8312 = _8595;
                            }
                            if (_8315)
                            {
                                _8319 = _8322;
                            }
                            _8314 = _8328;
                            _8317 = _8323;
                            _8318 = _8322;
                            _8320++;
                            continue;
                        }
                        if (_8322 < 0.0)
                        {
                            float _8945 = _8252.z;
                            float _8946 = _8384.z - _8945;
                            float _8939;
                            if (abs(_8946) > 9.9999997473787516355514526367188e-05)
                            {
                                _8939 = clamp(((1.0 / mix(_8409, _8722.z, _8319)) - _8945) / _8946, 0.0, 1.0);
                            }
                            else
                            {
                                _8939 = _8319;
                            }
                            float _8956 = _8939 * _8313;
                            _16127 = _8956;
                            _16087 = _16123;
                            _16088 = _16124;
                            _16089 = _16125;
                            _16090 = _16126;
                            _16091 = _8956;
                            break;
                        }
                        vec2 _16152 = mix(_8396, _8722.xy, vec2(_8322));
                        float _16153 = 1.0 / mix(_8409, _8722.z, _8322);
                        float _8963 = _8252.z;
                        float _8964 = _8384.z - _8963;
                        float _8957;
                        if (abs(_8964) > 9.9999997473787516355514526367188e-05)
                        {
                            _8957 = clamp(((1.0 / mix(_8409, _8722.z, _8322)) - _8963) / _8964, 0.0, 1.0);
                        }
                        else
                        {
                            _8957 = _8322;
                        }
                        float _8974 = _8957 * _8313;
                        float _16154 = _8974;
                        float _16156 = _8974;
                        vec2 _8641 = min(_16152 - SceneWater_1.gWaterSsr.viewport.xy, _8394 - _16152) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _8323 = clamp(min(_8641.x, _8641.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _8323 = 1.0;
                        }
                        _16087 = _16152;
                        _16088 = _16153;
                        _16089 = _16154;
                        _16090 = ((_8323 * clamp((_8367 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_16154 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _8184));
                        _16091 = _16156;
                        break;
                    } while(false);
                    vec3 _16053;
                    bool _16054;
                    do
                    {
                        vec3 _16066 = _7620;
                        bool _16067 = false;
                        if (_16089 > 0.0)
                        {
                            vec3 _8988 = (_7876 + (_7620 * _16089)) - SceneWater_1.gWaterProbe.xyz;
                            float _8989 = length(_8988);
                            if (_8989 > 0.5)
                            {
                                vec3 _8993 = _8988 / vec3(_8989);
                                _16066 = _8993;
                                _16053 = _8993;
                                _16054 = _16067;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _9021;
                            do
                            {
                                vec3 _9022 = _7876;
                                int _9031 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_9031 == 1)
                                {
                                    vec3 _9041 = _9022;
                                    vec2 _9047 = abs(_9041.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _9052 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_9047.x, _9047.y));
                                    if (_9052 <= 0.0)
                                    {
                                        _9021 = _7620;
                                        break;
                                    }
                                    vec3 _9057 = _9022;
                                    _9057.z = clamp(_9057.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _9022 = _9057;
                                    float _9023;
                                    if (abs(_7620.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _9023 = _7620.x;
                                    }
                                    else
                                    {
                                        _9023 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _9024;
                                    if (abs(_7620.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _9024 = _7620.y;
                                    }
                                    else
                                    {
                                        _9024 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _9025;
                                    if (abs(_7620.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _9025 = _7620.z;
                                    }
                                    else
                                    {
                                        _9025 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _9082 = _9023;
                                    vec3 _9085 = vec3(_9082, _9024, _9025);
                                    vec3 _9092 = max((SceneWater_1.gWaterBoxMax.xyz - _9022) / _9085, (SceneWater_1.gWaterBoxMin.xyz - _9022) / _9085);
                                    float _9097 = min(_9092.x, min(_9092.y, _9092.z));
                                    if (_9097 <= 0.0)
                                    {
                                        _9021 = _7620;
                                        break;
                                    }
                                    vec3 _9105 = normalize((_9022 + (_7620 * _9097)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_7620.z > 0.0)
                                    {
                                        _9023 = _9052 * clamp((_9105.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _9023 = _9052;
                                    }
                                    _9021 = normalize(mix(_7620, _9105, vec3(_9023)));
                                    break;
                                }
                                if (_9031 == 2)
                                {
                                    vec3 _9129;
                                    do
                                    {
                                        vec3 _9133 = _9022 - SceneWater_1.gWaterProbe.xyz;
                                        float _9134 = dot(_9133, _7620);
                                        float _9137 = dot(_9133, _9133) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_9137 >= 0.0)
                                        {
                                            _9129 = _7620;
                                            break;
                                        }
                                        _9129 = normalize(_9133 + (_7620 * ((-_9134) + sqrt(max((_9134 * _9134) - _9137, 0.0)))));
                                        break;
                                    } while(false);
                                    _9021 = _9129;
                                    break;
                                }
                                _9021 = _7620;
                                break;
                            } while(false);
                            _16066 = _9021;
                            _16053 = _9021;
                            _16054 = _16067;
                            break;
                        }
                        _9152 = false;
                        vec3 _8978;
                        bool _9153;
                        do
                        {
                            _8978 = _7620;
                            float _9303 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _9167 = _7876 - SceneWater_1.gWaterProbe.xyz;
                            float _9169 = max(length(_9167), 0.5);
                            float _9154;
                            if (length(_9167) > 0.5)
                            {
                                _9154 = length(_9167) - textureLod(tex10, vec3(_9167.xzy), 0.0).w;
                            }
                            else
                            {
                                _9154 = -1.0;
                            }
                            float _9155;
                            if (_16091 > 0.0)
                            {
                                vec3 _9181 = _9167 + (_7620 * _16091);
                                vec3 _9334 = vec3(_9181.xzy);
                                vec3 _9336;
                                do
                                {
                                    vec3 _9340 = abs(_9334);
                                    float _9341 = _9340.x;
                                    float _9342 = _9340.y;
                                    float _9345 = max(_9341, max(_9342, _9340.z));
                                    vec3 _9347 = _9334 / vec3(_9345);
                                    vec3 _9362 = (((min(floor(((_9347 * 0.5) + vec3(0.5)) * _9303), vec3(_9303 - 1.0)) + vec3(0.5)) / vec3(_9303)) * 2.0) - vec3(1.0);
                                    if (_9341 >= _9345)
                                    {
                                        _9336 = vec3(_9347.x, _9362.yz);
                                        break;
                                    }
                                    if (_9342 >= _9345)
                                    {
                                        _9336 = vec3(_9362.x, _9347.y, _9362.z);
                                        break;
                                    }
                                    _9336 = vec3(_9362.xy, _9347.z);
                                    break;
                                } while(false);
                                _9154 = _16091;
                                _9155 = length(_9181) - textureLod(tex10, _9336, 0.0).w;
                            }
                            else
                            {
                                float _9178 = _9154;
                                _9154 = 0.0;
                                _9155 = _9178;
                            }
                            int _9156 = 1;
                            bool _9157;
                            float _9162;
                            vec3 _9400;
                            vec3 _9464;
                            for (;;)
                            {
                                bool _9186_ladder_break = false;
                                do
                                {
                                    if (!(_9156 <= 12))
                                    {
                                        _9186_ladder_break = true;
                                        break;
                                    }
                                    float _9195 = float(_9156) * 0.07916666567325592041015625;
                                    float _9198 = (_9169 * _9195) / (1.0 - _9195);
                                    if (_9198 <= _9154)
                                    {
                                        break;
                                    }
                                    vec3 _9204 = _9167 + (_7620 * _9198);
                                    vec3 _9398 = vec3(_9204.xzy);
                                    do
                                    {
                                        vec3 _9404 = abs(_9398);
                                        float _9405 = _9404.x;
                                        float _9406 = _9404.y;
                                        float _9409 = max(_9405, max(_9406, _9404.z));
                                        vec3 _9411 = _9398 / vec3(_9409);
                                        vec3 _9426 = (((min(floor(((_9411 * 0.5) + vec3(0.5)) * _9303), vec3(_9303 - 1.0)) + vec3(0.5)) / vec3(_9303)) * 2.0) - vec3(1.0);
                                        if (_9405 >= _9409)
                                        {
                                            _9400 = vec3(_9411.x, _9426.yz);
                                            break;
                                        }
                                        if (_9406 >= _9409)
                                        {
                                            _9400 = vec3(_9426.x, _9411.y, _9426.z);
                                            break;
                                        }
                                        _9400 = vec3(_9426.xy, _9411.z);
                                        break;
                                    } while(false);
                                    float _9392 = length(_9204) - textureLod(tex10, _9400, 0.0).w;
                                    if (_9392 >= 0.0)
                                    {
                                        _9157 = _9155 < 0.0;
                                    }
                                    else
                                    {
                                        _9157 = false;
                                    }
                                    if (_9157)
                                    {
                                        float _9158 = _9154;
                                        float _9159 = _9198;
                                        float _9160 = _9392;
                                        int _9161 = 0;
                                        for (;;)
                                        {
                                            if (!(_9161 < 5))
                                            {
                                                break;
                                            }
                                            float _9224 = _9159;
                                            float _9226 = (_9158 + _9224) * 0.5;
                                            vec3 _9228 = _9167 + (_7620 * _9226);
                                            vec3 _9462 = vec3(_9228.xzy);
                                            do
                                            {
                                                vec3 _9468 = abs(_9462);
                                                float _9469 = _9468.x;
                                                float _9470 = _9468.y;
                                                float _9473 = max(_9469, max(_9470, _9468.z));
                                                vec3 _9475 = _9462 / vec3(_9473);
                                                vec3 _9490 = (((min(floor(((_9475 * 0.5) + vec3(0.5)) * _9303), vec3(_9303 - 1.0)) + vec3(0.5)) / vec3(_9303)) * 2.0) - vec3(1.0);
                                                if (_9469 >= _9473)
                                                {
                                                    _9464 = vec3(_9475.x, _9490.yz);
                                                    break;
                                                }
                                                if (_9470 >= _9473)
                                                {
                                                    _9464 = vec3(_9490.x, _9475.y, _9490.z);
                                                    break;
                                                }
                                                _9464 = vec3(_9490.xy, _9475.z);
                                                break;
                                            } while(false);
                                            float _9456 = length(_9228) - textureLod(tex10, _9464, 0.0).w;
                                            if (_9456 >= 0.0)
                                            {
                                                _9159 = _9226;
                                                _9160 = _9456;
                                            }
                                            else
                                            {
                                                _9158 = _9226;
                                            }
                                            _9161++;
                                            continue;
                                        }
                                        vec3 _9242 = _9167 + (_7620 * _9159);
                                        if (_9160 <= ((0.5 + ((length(_9242) * 12.0) / _9303)) + (_9159 - _9158)))
                                        {
                                            vec3 _9257 = _9167 + (_7620 * _9158);
                                            float _9519 = length(_9257) - textureLod(tex10, vec3(_9257.xzy), 0.0).w;
                                            float _9534 = length(_9242) - textureLod(tex10, vec3(_9242.xzy), 0.0).w;
                                            if (_9534 > _9519)
                                            {
                                                _9162 = max(_9158 + ((_9159 - _9158) * clamp((-_9519) / (_9534 - _9519), -1.0, 2.0)), 0.5 * _9159);
                                            }
                                            else
                                            {
                                                _9162 = _9159;
                                            }
                                            _8978 = _9167 + (_7620 * _9162);
                                            _9152 = true;
                                            _9153 = true;
                                            _9186_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _9154 = _9198;
                                    _9155 = _9392;
                                    break;
                                } while(false);
                                if (_9186_ladder_break)
                                {
                                    break;
                                }
                                _9156++;
                                continue;
                            }
                            if (_9152)
                            {
                                break;
                            }
                            _9152 = true;
                            _9153 = false;
                            break;
                        } while(false);
                        if (_9153)
                        {
                            vec3 _9008 = normalize(_8978);
                            _16066 = _9008;
                            _16053 = _9008;
                            _16054 = _16067;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _16067 = true;
                            vec3 _9542;
                            do
                            {
                                vec3 _9546 = _7876 - SceneWater_1.gWaterFarProbe.xyz;
                                float _9547 = dot(_9546, _7620);
                                float _9550 = dot(_9546, _9546) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_9550 >= 0.0)
                                {
                                    _9542 = _7620;
                                    break;
                                }
                                _9542 = normalize(_9546 + (_7620 * ((-_9547) + sqrt(max((_9547 * _9547) - _9550, 0.0)))));
                                break;
                            } while(false);
                            _16066 = _9542;
                        }
                        _16053 = _16066;
                        _16054 = _16067;
                        break;
                    } while(false);
                    vec3 _9570 = vec3(_16053.xzy);
                    float _9585 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _9587;
                    do
                    {
                        if (_16054)
                        {
                            _9587 = textureLod(tex14, _9570, _9585);
                            break;
                        }
                        _9587 = textureLod(tex10, _9570, _9585);
                        break;
                    } while(false);
                    vec3 _7621;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _9607 = vec2(max(_8184, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _16026 = _7620;
                        vec3 _16027 = _7653;
                        vec2 _16030 = _9607 * _9607;
                        vec3 _9614 = _7653 - (_7620 * dot(_7653, _7620));
                        float _9615 = length(_9614);
                        vec3 _9602;
                        if (_9615 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_7620.z) < 0.89999997615814208984375)
                            {
                                _9602 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _9602 = vec3(1.0, 0.0, 0.0);
                            }
                            _9602 = normalize(cross(cross(_7620, _9602), _7620));
                        }
                        else
                        {
                            _9602 = _9614 / vec3(_9615);
                        }
                        vec3 _9636 = cross(_7620, _9602);
                        int _7622 = 0;
                        _7621 = _9587.xyz;
                        vec3 _9646;
                        bool _9647;
                        vec3 _9648;
                        for (;;)
                        {
                            if (!(_7622 < 32))
                            {
                                break;
                            }
                            if (_7622 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _9653 = SceneWater_1.gWaterLights.data[_7622].xyz - _7876;
                                float _9654 = length(_9653);
                                if (_9654 < 0.00999999977648258209228515625)
                                {
                                    _9646 = vec3(0.0);
                                    break;
                                }
                                vec3 _9659 = _9653 / vec3(_9654);
                                float _9661 = dot(_9659, _16026);
                                float _9665 = clamp(dot(_9659, _16027) * 20.0, 0.0, 1.0);
                                if (_9661 < 0.001000000047497451305389404296875)
                                {
                                    _9647 = true;
                                }
                                else
                                {
                                    _9647 = _9665 <= 0.0;
                                }
                                if (_9647)
                                {
                                    _9646 = vec3(0.0);
                                    break;
                                }
                                float _9677 = atan(SceneWater_1.gWaterLights.data[_7622].w / max(_9654, 5.0));
                                float _9678 = _9677 * _9677;
                                vec2 _9681 = _16030 + vec2(_9678);
                                vec2 _9688 = vec2(dot(_9659, _9636), dot(_9659, _9602)) / vec2(_9661);
                                float _9689 = _9688.x;
                                float _9691 = _9681.x;
                                float _9694 = _9688.y;
                                float _9696 = _9681.y;
                                float _9698 = (1.0 + ((_9689 * _9689) / _9691)) + ((_9694 * _9694) / _9696);
                                vec3 _9709 = SceneWater_1.gWaterLightColors.data[_7622].xyz * ((_9678 * _9665) / (((((sqrt(_9691 * _9696) * _9698) * _9698) * _9661) * _9661) * _9661));
                                if (max(_9709.x, max(_9709.y, _9709.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _9646 = vec3(0.0);
                                    break;
                                }
                                vec3 _9718 = SceneWater_1.gWaterLights.data[_7622].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _9719 = length(_9718);
                                if (_9719 > 0.00999999977648258209228515625)
                                {
                                    _9648 = _9709 * clamp(((textureLod(tex10, vec3((_9718 / vec3(_9719)).xzy), 0.0).w - _9719) / max(SceneWater_1.gWaterLightColors.data[_7622].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _9648 = _9709;
                                }
                                _9646 = _9648;
                                break;
                            } while(false);
                            _7622++;
                            _7621 += _9646;
                            continue;
                        }
                    }
                    else
                    {
                        _7621 = _9587.xyz;
                    }
                    vec4 _9766;
                    do
                    {
                        if (_16090 <= 0.0)
                        {
                            _9766 = vec4(0.0);
                            break;
                        }
                        float _9783 = ((_8184 * SceneWater_1.gWaterSsr.fade.y) * _16089) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16088, 0.0500000007450580596923828125)));
                        vec3 _9767;
                        if (false)
                        {
                            float _9799 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _9808 = clamp(log2(max(max(_9783, _9783 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _9768 = 0;
                            _9767 = vec3(0.0);
                            vec3 _10065;
                            float _10220;
                            float _10237;
                            float _10254;
                            for (;;)
                            {
                                if (!(_9768 < 4))
                                {
                                    break;
                                }
                                vec2 _9829 = vec2(_16087.x, clamp(_16087.y + ((((float(_9768) + _8290) * 0.5) - 1.0) * _9783), SceneWater_1.gWaterSsr.viewport.y, _9799));
                                _10064 = false;
                                do
                                {
                                    float _10078 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16088, 0.0500000007450580596923828125)));
                                    vec2 _10081 = _9829 / SceneWater_1.gWaterSsr.target.xy;
                                    int _10066 = 0;
                                    float _10067 = _9808;
                                    float _10068 = 1.0;
                                    vec3 _10069 = vec3(0.0);
                                    vec2 _10083 = _9829 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_10066 < 8))
                                        {
                                            break;
                                        }
                                        if (_10067 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _10097 = _10067;
                                        vec4 _10098 = textureLod(tex11, _10081, _10097);
                                        float _10225 = (0.25 + (0.0500000007450580596923828125 * _16088)) + (exp2(_10097) * _10078);
                                        float _10227 = abs(_10098.w - _16088);
                                        if (_10227 < (2.0 * _10225))
                                        {
                                            _10220 = clamp(2.0 - (_10227 / _10225), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _10220 = 0.0;
                                        }
                                        float _10105 = _10068;
                                        float _10106 = _10220 * _10105;
                                        vec3 _10110 = _10069 + (_10098.xyz * _10106);
                                        float _10112 = _10105 - _10106;
                                        if (_10112 <= 0.001000000047497451305389404296875)
                                        {
                                            _10064 = true;
                                            _10065 = _10110;
                                            break;
                                        }
                                        _10066++;
                                        _10067 -= 1.0;
                                        _10068 = _10112;
                                        _10069 = _10110;
                                        continue;
                                    }
                                    if (_10064)
                                    {
                                        break;
                                    }
                                    vec4 _10127 = textureLod(tex11, _10081, 0.0);
                                    vec4 _10070 = _10127;
                                    float _10242 = (0.25 + (0.0500000007450580596923828125 * _16088)) + _10078;
                                    float _10244 = abs(_10127.w - _16088);
                                    if (_10244 < (2.0 * _10242))
                                    {
                                        _10237 = clamp(2.0 - (_10244 / _10242), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _10237 = 0.0;
                                    }
                                    if (_10237 < 1.0)
                                    {
                                        vec2 _10133 = floor(_10083);
                                        vec2 _10134 = _10083 - _10133;
                                        int _10071 = 0;
                                        vec3 _10073 = vec3(0.0);
                                        float _10072 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_10071 < 4))
                                            {
                                                break;
                                            }
                                            int _10143 = _10071;
                                            vec2 _10149 = vec2(float(_10143 & 1), float(_10143 >> 1));
                                            vec2 _10152 = (_10133 + _10149) + vec2(0.5);
                                            vec4 _10160 = texelFetch(tex11, ivec2(int(_10152.x), int(_10152.y)), 0);
                                            vec2 _10164 = mix(vec2(1.0) - _10134, _10134, _10149);
                                            float _10259 = (0.25 + (0.0500000007450580596923828125 * _16088)) + _10078;
                                            float _10261 = abs(_10160.w - _16088);
                                            if (_10261 < (2.0 * _10259))
                                            {
                                                _10254 = clamp(2.0 - (_10261 / _10259), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _10254 = 0.0;
                                            }
                                            float _10170 = (_10164.x * _10164.y) * _10254;
                                            _10071++;
                                            _10073 += (_10160.xyz * _10170);
                                            _10072 += _10170;
                                            continue;
                                        }
                                        if (_10072 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _10190 = _10070;
                                            vec3 _10193 = mix(_10073 / vec3(_10072), _10190.xyz, vec3(_10237));
                                            vec4 _16663 = _10190;
                                            _16663.x = _10193.x;
                                            _16663.y = _10193.y;
                                            _16663.z = _10193.z;
                                            _10070 = _16663;
                                        }
                                    }
                                    _10064 = true;
                                    _10065 = _10069 + (_10070.xyz * _10068);
                                    break;
                                } while(false);
                                _9768++;
                                _9767 += _10065;
                                continue;
                            }
                            _9767 *= vec3(0.25);
                        }
                        else
                        {
                            _9857 = false;
                            vec3 _9858;
                            do
                            {
                                float _9871 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_16088, 0.0500000007450580596923828125)));
                                vec2 _9874 = _16087 / SceneWater_1.gWaterSsr.target.xy;
                                int _9859 = 0;
                                float _9860 = clamp(log2(max(_9783, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _9861 = 1.0;
                                vec3 _9862 = vec3(0.0);
                                vec2 _9876 = _16087 - vec2(0.5);
                                float _10013;
                                for (;;)
                                {
                                    if (!(_9859 < 8))
                                    {
                                        break;
                                    }
                                    if (_9860 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _9890 = _9860;
                                    vec4 _9891 = textureLod(tex11, _9874, _9890);
                                    float _10018 = (0.25 + (0.0500000007450580596923828125 * _16088)) + (exp2(_9890) * _9871);
                                    float _10020 = abs(_9891.w - _16088);
                                    if (_10020 < (2.0 * _10018))
                                    {
                                        _10013 = clamp(2.0 - (_10020 / _10018), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _10013 = 0.0;
                                    }
                                    float _9898 = _9861;
                                    float _9899 = _10013 * _9898;
                                    vec3 _9903 = _9862 + (_9891.xyz * _9899);
                                    float _9905 = _9898 - _9899;
                                    if (_9905 <= 0.001000000047497451305389404296875)
                                    {
                                        _9857 = true;
                                        _9858 = _9903;
                                        break;
                                    }
                                    _9859++;
                                    _9860 -= 1.0;
                                    _9861 = _9905;
                                    _9862 = _9903;
                                    continue;
                                }
                                if (_9857)
                                {
                                    break;
                                }
                                vec4 _9920 = textureLod(tex11, _9874, 0.0);
                                vec4 _9863 = _9920;
                                float _10035 = (0.25 + (0.0500000007450580596923828125 * _16088)) + _9871;
                                float _10037 = abs(_9920.w - _16088);
                                float _10030;
                                if (_10037 < (2.0 * _10035))
                                {
                                    _10030 = clamp(2.0 - (_10037 / _10035), 0.0, 1.0);
                                }
                                else
                                {
                                    _10030 = 0.0;
                                }
                                if (_10030 < 1.0)
                                {
                                    vec2 _9926 = floor(_9876);
                                    vec2 _9927 = _9876 - _9926;
                                    int _9864 = 0;
                                    vec3 _9866 = vec3(0.0);
                                    float _9865 = 0.0;
                                    float _10047;
                                    for (;;)
                                    {
                                        if (!(_9864 < 4))
                                        {
                                            break;
                                        }
                                        int _9936 = _9864;
                                        vec2 _9942 = vec2(float(_9936 & 1), float(_9936 >> 1));
                                        vec2 _9945 = (_9926 + _9942) + vec2(0.5);
                                        vec4 _9953 = texelFetch(tex11, ivec2(int(_9945.x), int(_9945.y)), 0);
                                        vec2 _9957 = mix(vec2(1.0) - _9927, _9927, _9942);
                                        float _10052 = (0.25 + (0.0500000007450580596923828125 * _16088)) + _9871;
                                        float _10054 = abs(_9953.w - _16088);
                                        if (_10054 < (2.0 * _10052))
                                        {
                                            _10047 = clamp(2.0 - (_10054 / _10052), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _10047 = 0.0;
                                        }
                                        float _9963 = (_9957.x * _9957.y) * _10047;
                                        _9864++;
                                        _9866 += (_9953.xyz * _9963);
                                        _9865 += _9963;
                                        continue;
                                    }
                                    if (_9865 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _9983 = _9863;
                                        vec3 _9986 = mix(_9866 / vec3(_9865), _9983.xyz, vec3(_10030));
                                        vec4 _16657 = _9983;
                                        _16657.x = _9986.x;
                                        _16657.y = _9986.y;
                                        _16657.z = _9986.z;
                                        _9863 = _16657;
                                    }
                                }
                                _9857 = true;
                                _9858 = _9862 + (_9863.xyz * _9861);
                                break;
                            } while(false);
                            _9767 = _9858;
                        }
                        _9766 = vec4(_9767, _16090);
                        break;
                    } while(false);
                    vec3 _10290;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _10290 = _9766.xyz * _9766.w;
                            break;
                        }
                        _10290 = mix(_7621, _9766.xyz, vec3(_9766.w));
                        break;
                    } while(false);
                    float _7784 = 1.0 - clamp(dot(_7674, _7645), 0.0, 1.0);
                    float _7785 = _7784 * _7784;
                    float _7623;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _7623 = 1.0;
                    }
                    else
                    {
                        _7623 = _3890.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _7785) * _7785) * _7784), SceneWater_1.gWaterParams.y);
                    }
                    _3892 = max(_10290 - vec3(1.0), vec3(0.0)) * _7623;
                    vec3 _10346 = clamp(_10290, vec3(0.0), vec3(1.0));
                    vec3 _10314 = _10346 * 12.9200000762939453125;
                    vec3 _10318 = (pow(_10346, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _10308;
                    if (_10346.x <= 0.003130800090730190277099609375)
                    {
                        _10308 = _10314.x;
                    }
                    else
                    {
                        _10308 = _10318.x;
                    }
                    float _10309;
                    if (_10346.y <= 0.003130800090730190277099609375)
                    {
                        _10309 = _10314.y;
                    }
                    else
                    {
                        _10309 = _10318.y;
                    }
                    float _10310;
                    if (_10346.z <= 0.003130800090730190277099609375)
                    {
                        _10310 = _10314.z;
                    }
                    else
                    {
                        _10310 = _10318.z;
                    }
                    _3890 = vec4(vec3(_10308, _10309, _10310), _7623);
                }
            }
        }
        if (STAGES > 3)
        {
            if (S3_TEX != 0)
            {
                if (_4669 == 3)
                {
                    vec3 _10347;
                    if (dot(vNormal.xyz, vNormal.xyz) > 9.9999999747524270787835121154785e-07)
                    {
                        _10347 = vNormal.xyz;
                    }
                    else
                    {
                        _10347 = _3905;
                    }
                    if (dot(_10347, vView.xyz) > 0.0)
                    {
                        _10347 = -_10347;
                    }
                    vec3 _10551 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10587 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10591 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10595 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10596 = cross(_10591, _10595);
                    vec3 _10605 = vec3(dot(_10551, _10596), dot(_10551, cross(_10595, _10587)), dot(_10551, cross(_10587, _10591))) / vec3(dot(_10587, _10596));
                    vec3 _10372 = -vView.xyz;
                    vec3 _10696 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10700 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10704 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10705 = cross(_10700, _10704);
                    vec3 _10374 = normalize(vec3(dot(_10372, _10705), dot(_10372, cross(_10704, _10696)), dot(_10372, cross(_10696, _10700))) / vec3(dot(_10696, _10705)));
                    vec3 _10805 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10809 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10813 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                    vec3 _10814 = cross(_10809, _10813);
                    vec3 _10377 = normalize(vec3(dot(_10347, _10814), dot(_10347, cross(_10813, _10805)), dot(_10347, cross(_10805, _10809))) / vec3(dot(_10805, _10814)));
                    vec3 _10382 = normalize(vec3(_10377.xy * 0.00999999977648258209228515625, _10377.z));
                    vec3 _10348;
                    if (abs(_10382.z) < 0.89999997615814208984375)
                    {
                        _10348 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        _10348 = vec3(1.0, 0.0, 0.0);
                    }
                    vec3 _10391 = normalize(cross(_10348, _10382));
                    vec2 _10395 = _4656 * SceneWater_1.gWaterParams.x;
                    vec3 _10403 = normalize((_10382 + (_10391 * _10395.x)) + (cross(_10382, _10391) * _10395.y));
                    vec3 _10405 = reflect(-_10374, _10403);
                    float _10406 = dot(_10405, _10382);
                    vec3 _10349;
                    if (_10406 < 0.0)
                    {
                        _10349 = normalize(_10405 - (_10382 * (2.0 * _10406)));
                    }
                    else
                    {
                        _10349 = _10405;
                    }
                    float _10913 = sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0));
                    vec4 _10934 = vec4(_10605, 1.0);
                    vec3 _10942 = vec3(dot(_10934, SceneWater_1.gWaterSsr.worldToView.data[0]), dot(_10934, SceneWater_1.gWaterSsr.worldToView.data[1]), dot(_10934, SceneWater_1.gWaterSsr.worldToView.data[2]));
                    vec3 _10981 = _10942 + (vec3(dot(_10382, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_10382, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_10382, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)) * (0.0199999995529651641845703125 + (0.00200000009499490261077880859375 * abs(_10942.z))));
                    vec3 _10430 = normalize(vec3(dot(_10349, SceneWater_1.gWaterSsr.worldToView.data[0].xyz), dot(_10349, SceneWater_1.gWaterSsr.worldToView.data[1].xyz), dot(_10349, SceneWater_1.gWaterSsr.worldToView.data[2].xyz)));
                    float _11019 = fract(52.98291778564453125 * fract(dot(floor(gl_FragCoord.xy), vec2(0.067110560834407806396484375, 0.005837149918079376220703125))));
                    vec2 _15829;
                    float _15830;
                    float _15831;
                    float _15832;
                    float _15833;
                    do
                    {
                        vec2 _15865 = vec2(0.0);
                        float _15866 = 0.0;
                        float _15867 = 0.0;
                        float _15868 = 0.0;
                        float _15869 = 0.0;
                        bool _11041;
                        if (SceneWater_1.gWaterSsr.target.w <= 0.0)
                        {
                            _11041 = true;
                        }
                        else
                        {
                            _11041 = _10913 >= SceneWater_1.gWaterSsr.params.w;
                        }
                        if (_11041)
                        {
                            _11041 = true;
                        }
                        else
                        {
                            _11041 = _10981.z <= 0.0500000007450580596923828125;
                        }
                        if (_11041)
                        {
                            _15829 = _15865;
                            _15830 = _15866;
                            _15831 = _15867;
                            _15832 = _15868;
                            _15833 = _15869;
                            break;
                        }
                        float _11096 = _10430.z;
                        float _11042;
                        if (_11096 < 0.0)
                        {
                            _11042 = min(SceneWater_1.gWaterSsr.params.z, (_10981.z - 0.0500000007450580596923828125) / (-_11096));
                        }
                        else
                        {
                            _11042 = SceneWater_1.gWaterSsr.params.z;
                        }
                        if (_11042 <= 0.0)
                        {
                            _15829 = _15865;
                            _15830 = _15866;
                            _15831 = _15867;
                            _15832 = _15868;
                            _15833 = _15869;
                            break;
                        }
                        vec3 _11113 = _10981 + (_10430 * _11042);
                        float _11402 = _10981.z;
                        vec3 _11423 = vec3((((vec2(((_10981.x * SceneWater_1.gWaterSsr.projection.x) / _11402) + SceneWater_1.gWaterSsr.projection.z, -(((_10981.y * SceneWater_1.gWaterSsr.projection.y) / _11402) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _11402);
                        float _11430 = _11113.z;
                        vec3 _11451 = vec3((((vec2(((_11113.x * SceneWater_1.gWaterSsr.projection.x) / _11430) + SceneWater_1.gWaterSsr.projection.z, -(((_11113.y * SceneWater_1.gWaterSsr.projection.y) / _11430) + SceneWater_1.gWaterSsr.projection.w)) * 0.5) + vec2(0.5)) / SceneWater_1.gWaterSsr.viewport.zw) + SceneWater_1.gWaterSsr.viewport.xy, 1.0 / _11430);
                        vec2 _11123 = (SceneWater_1.gWaterSsr.viewport.xy + (vec2(1.0) / SceneWater_1.gWaterSsr.viewport.zw)) - vec2(1.0);
                        vec2 _11125 = _11423.xy;
                        vec2 _11126 = _11451.xy - _11125;
                        float _11127 = length(_11126);
                        float _11455 = _11126.x;
                        float _11452;
                        if (_11455 > 0.0)
                        {
                            _11452 = min(1.0, (_11123.x - _11423.x) / _11455);
                        }
                        else
                        {
                            if (_11455 < 0.0)
                            {
                                _11452 = min(1.0, (SceneWater_1.gWaterSsr.viewport.x - _11423.x) / _11455);
                            }
                            else
                            {
                                _11452 = 1.0;
                            }
                        }
                        float _11474 = _11126.y;
                        if (_11474 > 0.0)
                        {
                            _11452 = min(_11452, (_11123.y - _11423.y) / _11474);
                        }
                        else
                        {
                            if (_11474 < 0.0)
                            {
                                _11452 = min(_11452, (SceneWater_1.gWaterSsr.viewport.y - _11423.y) / _11474);
                            }
                        }
                        float _11495 = max(_11452, 0.0);
                        if ((_11127 * _11495) < 1.5)
                        {
                            _15829 = _15865;
                            _15830 = _15866;
                            _15831 = _15867;
                            _15832 = _15868;
                            _15833 = _15869;
                            break;
                        }
                        int _11136 = clamp(int(SceneWater_1.gWaterSsr.params.x), 1, 64);
                        float _11045 = -1.0;
                        _11041 = true;
                        bool _11043 = false;
                        float _11046 = _10981.z;
                        float _11047 = 0.0;
                        bool _11044 = true;
                        float _11048 = 0.0;
                        int _11049 = 0;
                        int _11050 = 0;
                        float _11138 = _11423.z;
                        float _11143 = float(_11136);
                        float _11147 = _11451.z - _11138;
                        float _11051;
                        float _11052;
                        bool _11053;
                        bool _11054;
                        bool _11055;
                        bool _11056;
                        bool _11057;
                        bool _11058;
                        bool _11059;
                        bool _11063;
                        float _11064;
                        float _11065;
                        for (;;)
                        {
                            if (!(_11049 < 128))
                            {
                                _11051 = -1.0;
                                break;
                            }
                            if (_11050 >= _11136)
                            {
                                _11051 = -1.0;
                                break;
                            }
                            float _11166 = (((float(_11050) + 1.0) - _11019) / _11143) * _11495;
                            float _11168 = 1.0 / mix(_11138, _11451.z, _11166);
                            float _11171 = (_11045 * 1.00499999523162841796875) + 0.0199999995529651641845703125;
                            if (_11041)
                            {
                                _11053 = !_11043;
                            }
                            else
                            {
                                _11053 = false;
                            }
                            if (_11053)
                            {
                                _11054 = _11045 > 0.0;
                            }
                            else
                            {
                                _11054 = false;
                            }
                            if (_11054)
                            {
                                _11055 = _11046 < _11171;
                            }
                            else
                            {
                                _11055 = false;
                            }
                            if (_11055)
                            {
                                _11056 = _11171 < _11168;
                            }
                            else
                            {
                                _11056 = false;
                            }
                            if (_11056)
                            {
                                float _11201 = ((1.0 / _11171) - _11138) / _11147;
                                if (_11201 > _11047)
                                {
                                    _11057 = _11201 < _11166;
                                }
                                else
                                {
                                    _11057 = false;
                                }
                                if (_11057)
                                {
                                    _11051 = _11201;
                                    _11052 = _11171;
                                }
                                else
                                {
                                    _11051 = _11166;
                                    _11052 = _11168;
                                }
                            }
                            else
                            {
                                _11057 = _11056;
                                _11051 = _11166;
                                _11052 = _11168;
                            }
                            if (!_11057)
                            {
                                _11050++;
                            }
                            if ((_11051 * _11127) >= 1.5)
                            {
                                float _11223 = _11051;
                                vec2 _11225 = mix(_11125, _11451.xy, vec2(_11223));
                                vec4 _11505 = texelFetch(tex11, ivec2(int(_11225.x), int(_11225.y)), 0);
                                float _11507 = _11505.w;
                                float _11228 = _11052 - _11507;
                                if (_11228 > 0.0)
                                {
                                    _11058 = _11041;
                                }
                                else
                                {
                                    _11058 = false;
                                }
                                if (_11058)
                                {
                                    _11059 = _11228 < (SceneWater_1.gWaterSsr.params.y + abs(_11052 - _11046));
                                }
                                else
                                {
                                    _11059 = false;
                                }
                                if (_11059)
                                {
                                    float _11060 = _11047;
                                    float _11061 = _11051;
                                    int _11062 = 0;
                                    for (;;)
                                    {
                                        if (!(_11062 < 5))
                                        {
                                            break;
                                        }
                                        float _11259 = (_11060 + _11061) * 0.5;
                                        vec2 _11263 = mix(_11125, _11451.xy, vec2(_11259));
                                        if ((1.0 / mix(_11138, _11451.z, _11259)) > texelFetch(tex11, ivec2(int(_11263.x), int(_11263.y)), 0).w)
                                        {
                                            _11064 = _11060;
                                            _11065 = _11259;
                                        }
                                        else
                                        {
                                            _11064 = _11259;
                                            _11065 = _11061;
                                        }
                                        _11060 = _11064;
                                        _11061 = _11065;
                                        _11062++;
                                        continue;
                                    }
                                    float _11281 = 1.0 / mix(_11138, _11451.z, _11060);
                                    float _11284 = 1.0 / mix(_11138, _11451.z, _11061);
                                    vec2 _11289 = mix(_11125, _11451.xy, vec2(_11061));
                                    if ((_11284 - texelFetch(tex11, ivec2(int(_11289.x), int(_11289.y)), 0).w) <= (SceneWater_1.gWaterSsr.params.y + abs(_11284 - _11281)))
                                    {
                                        vec2 _11535 = mix(_11125, _11451.xy, vec2(_11060)) - vec2(0.5);
                                        vec2 _11536 = floor(_11535);
                                        vec2 _11537 = _11535 - _11536;
                                        vec2 _11539 = _11536 + vec2(0.5);
                                        vec2 _11541 = _11536 + vec2(1.5, 0.5);
                                        float _11543 = _11537.x;
                                        vec2 _11545 = _11536 + vec2(0.5, 1.5);
                                        vec2 _11547 = _11536 + vec2(1.5);
                                        float _11299 = _11281 - mix(mix(texelFetch(tex11, ivec2(int(_11539.x), int(_11539.y)), 0).w, texelFetch(tex11, ivec2(int(_11541.x), int(_11541.y)), 0).w, _11543), mix(texelFetch(tex11, ivec2(int(_11545.x), int(_11545.y)), 0).w, texelFetch(tex11, ivec2(int(_11547.x), int(_11547.y)), 0).w, _11543), _11537.y);
                                        vec2 _11603 = mix(_11125, _11451.xy, vec2(_11061)) - vec2(0.5);
                                        vec2 _11604 = floor(_11603);
                                        vec2 _11605 = _11603 - _11604;
                                        vec2 _11607 = _11604 + vec2(0.5);
                                        vec2 _11609 = _11604 + vec2(1.5, 0.5);
                                        float _11611 = _11605.x;
                                        vec2 _11613 = _11604 + vec2(0.5, 1.5);
                                        vec2 _11615 = _11604 + vec2(1.5);
                                        float _11304 = _11284 - mix(mix(texelFetch(tex11, ivec2(int(_11607.x), int(_11607.y)), 0).w, texelFetch(tex11, ivec2(int(_11609.x), int(_11609.y)), 0).w, _11611), mix(texelFetch(tex11, ivec2(int(_11613.x), int(_11613.y)), 0).w, texelFetch(tex11, ivec2(int(_11615.x), int(_11615.y)), 0).w, _11611), _11605.y);
                                        if (_11304 > _11299)
                                        {
                                            _11045 = max(_11060 + ((_11061 - _11060) * clamp((-_11299) / (_11304 - _11299), -1.0, 2.0)), 0.0);
                                        }
                                        else
                                        {
                                            _11045 = _11061;
                                        }
                                        _11051 = _11045;
                                        break;
                                    }
                                }
                                bool _11324 = _11228 <= 0.0;
                                if (_11044)
                                {
                                    _11063 = _11324;
                                }
                                else
                                {
                                    _11063 = false;
                                }
                                _11044 = _11063;
                                _11045 = _11507;
                                _11041 = _11324;
                            }
                            if (_11044)
                            {
                                _11048 = _11051;
                            }
                            _11043 = _11057;
                            _11046 = _11052;
                            _11047 = _11051;
                            _11049++;
                            continue;
                        }
                        if (_11051 < 0.0)
                        {
                            float _11674 = _10981.z;
                            float _11675 = _11113.z - _11674;
                            float _11668;
                            if (abs(_11675) > 9.9999997473787516355514526367188e-05)
                            {
                                _11668 = clamp(((1.0 / mix(_11138, _11451.z, _11048)) - _11674) / _11675, 0.0, 1.0);
                            }
                            else
                            {
                                _11668 = _11048;
                            }
                            float _11685 = _11668 * _11042;
                            _15869 = _11685;
                            _15829 = _15865;
                            _15830 = _15866;
                            _15831 = _15867;
                            _15832 = _15868;
                            _15833 = _11685;
                            break;
                        }
                        vec2 _15894 = mix(_11125, _11451.xy, vec2(_11051));
                        float _15895 = 1.0 / mix(_11138, _11451.z, _11051);
                        float _11692 = _10981.z;
                        float _11693 = _11113.z - _11692;
                        float _11686;
                        if (abs(_11693) > 9.9999997473787516355514526367188e-05)
                        {
                            _11686 = clamp(((1.0 / mix(_11138, _11451.z, _11051)) - _11692) / _11693, 0.0, 1.0);
                        }
                        else
                        {
                            _11686 = _11051;
                        }
                        float _11703 = _11686 * _11042;
                        float _15896 = _11703;
                        float _15898 = _11703;
                        vec2 _11370 = min(_15894 - SceneWater_1.gWaterSsr.viewport.xy, _11123 - _15894) * SceneWater_1.gWaterSsr.viewport.zw;
                        if (SceneWater_1.gWaterSsr.fade.x > 0.0)
                        {
                            _11052 = clamp(min(_11370.x, _11370.y) / SceneWater_1.gWaterSsr.fade.x, 0.0, 1.0);
                        }
                        else
                        {
                            _11052 = 1.0;
                        }
                        _15829 = _15894;
                        _15830 = _15895;
                        _15831 = _15896;
                        _15832 = ((_11052 * clamp((_11096 + 0.3499999940395355224609375) * 2.857142925262451171875, 0.0, 1.0)) * clamp((1.0 - (_15896 / SceneWater_1.gWaterSsr.params.z)) * 4.0, 0.0, 1.0)) * (1.0 - smoothstep(SceneWater_1.gWaterSsr.params.w * 0.60000002384185791015625, SceneWater_1.gWaterSsr.params.w, _10913));
                        _15833 = _15898;
                        break;
                    } while(false);
                    vec3 _15795;
                    bool _15796;
                    do
                    {
                        vec3 _15808 = _10349;
                        bool _15809 = false;
                        if (_15831 > 0.0)
                        {
                            vec3 _11717 = (_10605 + (_10349 * _15831)) - SceneWater_1.gWaterProbe.xyz;
                            float _11718 = length(_11717);
                            if (_11718 > 0.5)
                            {
                                vec3 _11722 = _11717 / vec3(_11718);
                                _15808 = _11722;
                                _15795 = _11722;
                                _15796 = _15809;
                                break;
                            }
                        }
                        if (int(SceneWater_1.gWaterBoxMin.w + 0.5) != 3)
                        {
                            vec3 _11750;
                            do
                            {
                                vec3 _11751 = _10605;
                                int _11760 = int(SceneWater_1.gWaterBoxMin.w + 0.5);
                                if (_11760 == 1)
                                {
                                    vec3 _11770 = _11751;
                                    vec2 _11776 = abs(_11770.xy - ((SceneWater_1.gWaterBoxMin.xyz + SceneWater_1.gWaterBoxMax.xyz) * 0.5).xy) / max((SceneWater_1.gWaterBoxMax.xyz - SceneWater_1.gWaterBoxMin.xyz) * 0.5, vec3(9.9999997473787516355514526367188e-06)).xy;
                                    float _11781 = 1.0 - smoothstep(0.3499999940395355224609375, 1.0, max(_11776.x, _11776.y));
                                    if (_11781 <= 0.0)
                                    {
                                        _11750 = _10349;
                                        break;
                                    }
                                    vec3 _11786 = _11751;
                                    _11786.z = clamp(_11786.z, SceneWater_1.gWaterBoxMin.z + 0.00999999977648258209228515625, SceneWater_1.gWaterBoxMax.z - 0.00999999977648258209228515625);
                                    _11751 = _11786;
                                    float _11752;
                                    if (abs(_10349.x) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _11752 = _10349.x;
                                    }
                                    else
                                    {
                                        _11752 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _11753;
                                    if (abs(_10349.y) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _11753 = _10349.y;
                                    }
                                    else
                                    {
                                        _11753 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _11754;
                                    if (abs(_10349.z) > 9.9999997473787516355514526367188e-06)
                                    {
                                        _11754 = _10349.z;
                                    }
                                    else
                                    {
                                        _11754 = 9.9999997473787516355514526367188e-06;
                                    }
                                    float _11811 = _11752;
                                    vec3 _11814 = vec3(_11811, _11753, _11754);
                                    vec3 _11821 = max((SceneWater_1.gWaterBoxMax.xyz - _11751) / _11814, (SceneWater_1.gWaterBoxMin.xyz - _11751) / _11814);
                                    float _11826 = min(_11821.x, min(_11821.y, _11821.z));
                                    if (_11826 <= 0.0)
                                    {
                                        _11750 = _10349;
                                        break;
                                    }
                                    vec3 _11834 = normalize((_11751 + (_10349 * _11826)) - SceneWater_1.gWaterProbe.xyz);
                                    if (_10349.z > 0.0)
                                    {
                                        _11752 = _11781 * clamp((_11834.z + 0.100000001490116119384765625) * 10.0, 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _11752 = _11781;
                                    }
                                    _11750 = normalize(mix(_10349, _11834, vec3(_11752)));
                                    break;
                                }
                                if (_11760 == 2)
                                {
                                    vec3 _11858;
                                    do
                                    {
                                        vec3 _11862 = _11751 - SceneWater_1.gWaterProbe.xyz;
                                        float _11863 = dot(_11862, _10349);
                                        float _11866 = dot(_11862, _11862) - (SceneWater_1.gWaterBoxMax.w * SceneWater_1.gWaterBoxMax.w);
                                        if (_11866 >= 0.0)
                                        {
                                            _11858 = _10349;
                                            break;
                                        }
                                        _11858 = normalize(_11862 + (_10349 * ((-_11863) + sqrt(max((_11863 * _11863) - _11866, 0.0)))));
                                        break;
                                    } while(false);
                                    _11750 = _11858;
                                    break;
                                }
                                _11750 = _10349;
                                break;
                            } while(false);
                            _15808 = _11750;
                            _15795 = _11750;
                            _15796 = _15809;
                            break;
                        }
                        _11881 = false;
                        vec3 _11707;
                        bool _11882;
                        do
                        {
                            _11707 = _10349;
                            float _12032 = float(uvec2(textureSize(tex10, 0)).x);
                            vec3 _11896 = _10605 - SceneWater_1.gWaterProbe.xyz;
                            float _11898 = max(length(_11896), 0.5);
                            float _11883;
                            if (length(_11896) > 0.5)
                            {
                                _11883 = length(_11896) - textureLod(tex10, vec3(_11896.xzy), 0.0).w;
                            }
                            else
                            {
                                _11883 = -1.0;
                            }
                            float _11884;
                            if (_15833 > 0.0)
                            {
                                vec3 _11910 = _11896 + (_10349 * _15833);
                                vec3 _12063 = vec3(_11910.xzy);
                                vec3 _12065;
                                do
                                {
                                    vec3 _12069 = abs(_12063);
                                    float _12070 = _12069.x;
                                    float _12071 = _12069.y;
                                    float _12074 = max(_12070, max(_12071, _12069.z));
                                    vec3 _12076 = _12063 / vec3(_12074);
                                    vec3 _12091 = (((min(floor(((_12076 * 0.5) + vec3(0.5)) * _12032), vec3(_12032 - 1.0)) + vec3(0.5)) / vec3(_12032)) * 2.0) - vec3(1.0);
                                    if (_12070 >= _12074)
                                    {
                                        _12065 = vec3(_12076.x, _12091.yz);
                                        break;
                                    }
                                    if (_12071 >= _12074)
                                    {
                                        _12065 = vec3(_12091.x, _12076.y, _12091.z);
                                        break;
                                    }
                                    _12065 = vec3(_12091.xy, _12076.z);
                                    break;
                                } while(false);
                                _11883 = _15833;
                                _11884 = length(_11910) - textureLod(tex10, _12065, 0.0).w;
                            }
                            else
                            {
                                float _11907 = _11883;
                                _11883 = 0.0;
                                _11884 = _11907;
                            }
                            int _11885 = 1;
                            bool _11886;
                            float _11891;
                            vec3 _12129;
                            vec3 _12193;
                            for (;;)
                            {
                                bool _11915_ladder_break = false;
                                do
                                {
                                    if (!(_11885 <= 12))
                                    {
                                        _11915_ladder_break = true;
                                        break;
                                    }
                                    float _11924 = float(_11885) * 0.07916666567325592041015625;
                                    float _11927 = (_11898 * _11924) / (1.0 - _11924);
                                    if (_11927 <= _11883)
                                    {
                                        break;
                                    }
                                    vec3 _11933 = _11896 + (_10349 * _11927);
                                    vec3 _12127 = vec3(_11933.xzy);
                                    do
                                    {
                                        vec3 _12133 = abs(_12127);
                                        float _12134 = _12133.x;
                                        float _12135 = _12133.y;
                                        float _12138 = max(_12134, max(_12135, _12133.z));
                                        vec3 _12140 = _12127 / vec3(_12138);
                                        vec3 _12155 = (((min(floor(((_12140 * 0.5) + vec3(0.5)) * _12032), vec3(_12032 - 1.0)) + vec3(0.5)) / vec3(_12032)) * 2.0) - vec3(1.0);
                                        if (_12134 >= _12138)
                                        {
                                            _12129 = vec3(_12140.x, _12155.yz);
                                            break;
                                        }
                                        if (_12135 >= _12138)
                                        {
                                            _12129 = vec3(_12155.x, _12140.y, _12155.z);
                                            break;
                                        }
                                        _12129 = vec3(_12155.xy, _12140.z);
                                        break;
                                    } while(false);
                                    float _12121 = length(_11933) - textureLod(tex10, _12129, 0.0).w;
                                    if (_12121 >= 0.0)
                                    {
                                        _11886 = _11884 < 0.0;
                                    }
                                    else
                                    {
                                        _11886 = false;
                                    }
                                    if (_11886)
                                    {
                                        float _11887 = _11883;
                                        float _11888 = _11927;
                                        float _11889 = _12121;
                                        int _11890 = 0;
                                        for (;;)
                                        {
                                            if (!(_11890 < 5))
                                            {
                                                break;
                                            }
                                            float _11953 = _11888;
                                            float _11955 = (_11887 + _11953) * 0.5;
                                            vec3 _11957 = _11896 + (_10349 * _11955);
                                            vec3 _12191 = vec3(_11957.xzy);
                                            do
                                            {
                                                vec3 _12197 = abs(_12191);
                                                float _12198 = _12197.x;
                                                float _12199 = _12197.y;
                                                float _12202 = max(_12198, max(_12199, _12197.z));
                                                vec3 _12204 = _12191 / vec3(_12202);
                                                vec3 _12219 = (((min(floor(((_12204 * 0.5) + vec3(0.5)) * _12032), vec3(_12032 - 1.0)) + vec3(0.5)) / vec3(_12032)) * 2.0) - vec3(1.0);
                                                if (_12198 >= _12202)
                                                {
                                                    _12193 = vec3(_12204.x, _12219.yz);
                                                    break;
                                                }
                                                if (_12199 >= _12202)
                                                {
                                                    _12193 = vec3(_12219.x, _12204.y, _12219.z);
                                                    break;
                                                }
                                                _12193 = vec3(_12219.xy, _12204.z);
                                                break;
                                            } while(false);
                                            float _12185 = length(_11957) - textureLod(tex10, _12193, 0.0).w;
                                            if (_12185 >= 0.0)
                                            {
                                                _11888 = _11955;
                                                _11889 = _12185;
                                            }
                                            else
                                            {
                                                _11887 = _11955;
                                            }
                                            _11890++;
                                            continue;
                                        }
                                        vec3 _11971 = _11896 + (_10349 * _11888);
                                        if (_11889 <= ((0.5 + ((length(_11971) * 12.0) / _12032)) + (_11888 - _11887)))
                                        {
                                            vec3 _11986 = _11896 + (_10349 * _11887);
                                            float _12248 = length(_11986) - textureLod(tex10, vec3(_11986.xzy), 0.0).w;
                                            float _12263 = length(_11971) - textureLod(tex10, vec3(_11971.xzy), 0.0).w;
                                            if (_12263 > _12248)
                                            {
                                                _11891 = max(_11887 + ((_11888 - _11887) * clamp((-_12248) / (_12263 - _12248), -1.0, 2.0)), 0.5 * _11888);
                                            }
                                            else
                                            {
                                                _11891 = _11888;
                                            }
                                            _11707 = _11896 + (_10349 * _11891);
                                            _11881 = true;
                                            _11882 = true;
                                            _11915_ladder_break = true;
                                            break;
                                        }
                                    }
                                    _11883 = _11927;
                                    _11884 = _12121;
                                    break;
                                } while(false);
                                if (_11915_ladder_break)
                                {
                                    break;
                                }
                                _11885++;
                                continue;
                            }
                            if (_11881)
                            {
                                break;
                            }
                            _11881 = true;
                            _11882 = false;
                            break;
                        } while(false);
                        if (_11882)
                        {
                            vec3 _11737 = normalize(_11707);
                            _15808 = _11737;
                            _15795 = _11737;
                            _15796 = _15809;
                            break;
                        }
                        if (SceneWater_1.gWaterFarProbe.w > 0.0)
                        {
                            _15809 = true;
                            vec3 _12271;
                            do
                            {
                                vec3 _12275 = _10605 - SceneWater_1.gWaterFarProbe.xyz;
                                float _12276 = dot(_12275, _10349);
                                float _12279 = dot(_12275, _12275) - (SceneWater_1.gWaterFarProbe.w * SceneWater_1.gWaterFarProbe.w);
                                if (_12279 >= 0.0)
                                {
                                    _12271 = _10349;
                                    break;
                                }
                                _12271 = normalize(_12275 + (_10349 * ((-_12276) + sqrt(max((_12276 * _12276) - _12279, 0.0)))));
                                break;
                            } while(false);
                            _15808 = _12271;
                        }
                        _15795 = _15808;
                        _15796 = _15809;
                        break;
                    } while(false);
                    vec3 _12299 = vec3(_15795.xzy);
                    float _12314 = sqrt(clamp(sqrt(2.0 / (max(SceneWater_1.gWaterParams.w, 0.0) + 2.0)), 0.0, 1.0)) * SceneWater_1.gWaterProbe.w;
                    vec4 _12316;
                    do
                    {
                        if (_15796)
                        {
                            _12316 = textureLod(tex14, _12299, _12314);
                            break;
                        }
                        _12316 = textureLod(tex10, _12299, _12314);
                        break;
                    } while(false);
                    vec3 _10350;
                    if (SceneWater_1.gWaterLightCount.x > 0)
                    {
                        vec2 _12336 = vec2(max(_10913, 0.00200000009499490261077880859375)) * 2.0;
                        vec3 _15768 = _10349;
                        vec3 _15769 = _10382;
                        vec2 _15772 = _12336 * _12336;
                        vec3 _12343 = _10382 - (_10349 * dot(_10382, _10349));
                        float _12344 = length(_12343);
                        vec3 _12331;
                        if (_12344 < 9.9999997473787516355514526367188e-06)
                        {
                            if (abs(_10349.z) < 0.89999997615814208984375)
                            {
                                _12331 = vec3(0.0, 0.0, 1.0);
                            }
                            else
                            {
                                _12331 = vec3(1.0, 0.0, 0.0);
                            }
                            _12331 = normalize(cross(cross(_10349, _12331), _10349));
                        }
                        else
                        {
                            _12331 = _12343 / vec3(_12344);
                        }
                        vec3 _12365 = cross(_10349, _12331);
                        int _10351 = 0;
                        _10350 = _12316.xyz;
                        vec3 _12375;
                        bool _12376;
                        vec3 _12377;
                        for (;;)
                        {
                            if (!(_10351 < 32))
                            {
                                break;
                            }
                            if (_10351 >= SceneWater_1.gWaterLightCount.x)
                            {
                                break;
                            }
                            do
                            {
                                vec3 _12382 = SceneWater_1.gWaterLights.data[_10351].xyz - _10605;
                                float _12383 = length(_12382);
                                if (_12383 < 0.00999999977648258209228515625)
                                {
                                    _12375 = vec3(0.0);
                                    break;
                                }
                                vec3 _12388 = _12382 / vec3(_12383);
                                float _12390 = dot(_12388, _15768);
                                float _12394 = clamp(dot(_12388, _15769) * 20.0, 0.0, 1.0);
                                if (_12390 < 0.001000000047497451305389404296875)
                                {
                                    _12376 = true;
                                }
                                else
                                {
                                    _12376 = _12394 <= 0.0;
                                }
                                if (_12376)
                                {
                                    _12375 = vec3(0.0);
                                    break;
                                }
                                float _12406 = atan(SceneWater_1.gWaterLights.data[_10351].w / max(_12383, 5.0));
                                float _12407 = _12406 * _12406;
                                vec2 _12410 = _15772 + vec2(_12407);
                                vec2 _12417 = vec2(dot(_12388, _12365), dot(_12388, _12331)) / vec2(_12390);
                                float _12418 = _12417.x;
                                float _12420 = _12410.x;
                                float _12423 = _12417.y;
                                float _12425 = _12410.y;
                                float _12427 = (1.0 + ((_12418 * _12418) / _12420)) + ((_12423 * _12423) / _12425);
                                vec3 _12438 = SceneWater_1.gWaterLightColors.data[_10351].xyz * ((_12407 * _12394) / (((((sqrt(_12420 * _12425) * _12427) * _12427) * _12390) * _12390) * _12390));
                                if (max(_12438.x, max(_12438.y, _12438.z)) < 9.9999997473787516355514526367188e-05)
                                {
                                    _12375 = vec3(0.0);
                                    break;
                                }
                                vec3 _12447 = SceneWater_1.gWaterLights.data[_10351].xyz - SceneWater_1.gWaterProbe.xyz;
                                float _12448 = length(_12447);
                                if (_12448 > 0.00999999977648258209228515625)
                                {
                                    _12377 = _12438 * clamp(((textureLod(tex10, vec3((_12447 / vec3(_12448)).xzy), 0.0).w - _12448) / max(SceneWater_1.gWaterLightColors.data[_10351].w, 0.00999999977648258209228515625)) + 1.0, 0.0, 1.0);
                                }
                                else
                                {
                                    _12377 = _12438;
                                }
                                _12375 = _12377;
                                break;
                            } while(false);
                            _10351++;
                            _10350 += _12375;
                            continue;
                        }
                    }
                    else
                    {
                        _10350 = _12316.xyz;
                    }
                    vec4 _12495;
                    do
                    {
                        if (_15832 <= 0.0)
                        {
                            _12495 = vec4(0.0);
                            break;
                        }
                        float _12512 = ((_10913 * SceneWater_1.gWaterSsr.fade.y) * _15831) * ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_15830, 0.0500000007450580596923828125)));
                        vec3 _12496;
                        if (false)
                        {
                            float _12528 = (SceneWater_1.gWaterSsr.viewport.y + (1.0 / SceneWater_1.gWaterSsr.viewport.w)) - 1.0;
                            float _12537 = clamp(log2(max(max(_12512, _12512 * 0.5), 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                            int _12497 = 0;
                            _12496 = vec3(0.0);
                            vec3 _12794;
                            float _12949;
                            float _12966;
                            float _12983;
                            for (;;)
                            {
                                if (!(_12497 < 4))
                                {
                                    break;
                                }
                                vec2 _12558 = vec2(_15829.x, clamp(_15829.y + ((((float(_12497) + _11019) * 0.5) - 1.0) * _12512), SceneWater_1.gWaterSsr.viewport.y, _12528));
                                _12793 = false;
                                do
                                {
                                    float _12807 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_15830, 0.0500000007450580596923828125)));
                                    vec2 _12810 = _12558 / SceneWater_1.gWaterSsr.target.xy;
                                    int _12795 = 0;
                                    float _12796 = _12537;
                                    float _12797 = 1.0;
                                    vec3 _12798 = vec3(0.0);
                                    vec2 _12812 = _12558 - vec2(0.5);
                                    for (;;)
                                    {
                                        if (!(_12795 < 8))
                                        {
                                            break;
                                        }
                                        if (_12796 <= 0.0)
                                        {
                                            break;
                                        }
                                        float _12826 = _12796;
                                        vec4 _12827 = textureLod(tex11, _12810, _12826);
                                        float _12954 = (0.25 + (0.0500000007450580596923828125 * _15830)) + (exp2(_12826) * _12807);
                                        float _12956 = abs(_12827.w - _15830);
                                        if (_12956 < (2.0 * _12954))
                                        {
                                            _12949 = clamp(2.0 - (_12956 / _12954), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _12949 = 0.0;
                                        }
                                        float _12834 = _12797;
                                        float _12835 = _12949 * _12834;
                                        vec3 _12839 = _12798 + (_12827.xyz * _12835);
                                        float _12841 = _12834 - _12835;
                                        if (_12841 <= 0.001000000047497451305389404296875)
                                        {
                                            _12793 = true;
                                            _12794 = _12839;
                                            break;
                                        }
                                        _12795++;
                                        _12796 -= 1.0;
                                        _12797 = _12841;
                                        _12798 = _12839;
                                        continue;
                                    }
                                    if (_12793)
                                    {
                                        break;
                                    }
                                    vec4 _12856 = textureLod(tex11, _12810, 0.0);
                                    vec4 _12799 = _12856;
                                    float _12971 = (0.25 + (0.0500000007450580596923828125 * _15830)) + _12807;
                                    float _12973 = abs(_12856.w - _15830);
                                    if (_12973 < (2.0 * _12971))
                                    {
                                        _12966 = clamp(2.0 - (_12973 / _12971), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _12966 = 0.0;
                                    }
                                    if (_12966 < 1.0)
                                    {
                                        vec2 _12862 = floor(_12812);
                                        vec2 _12863 = _12812 - _12862;
                                        int _12800 = 0;
                                        vec3 _12802 = vec3(0.0);
                                        float _12801 = 0.0;
                                        for (;;)
                                        {
                                            if (!(_12800 < 4))
                                            {
                                                break;
                                            }
                                            int _12872 = _12800;
                                            vec2 _12878 = vec2(float(_12872 & 1), float(_12872 >> 1));
                                            vec2 _12881 = (_12862 + _12878) + vec2(0.5);
                                            vec4 _12889 = texelFetch(tex11, ivec2(int(_12881.x), int(_12881.y)), 0);
                                            vec2 _12893 = mix(vec2(1.0) - _12863, _12863, _12878);
                                            float _12988 = (0.25 + (0.0500000007450580596923828125 * _15830)) + _12807;
                                            float _12990 = abs(_12889.w - _15830);
                                            if (_12990 < (2.0 * _12988))
                                            {
                                                _12983 = clamp(2.0 - (_12990 / _12988), 0.0, 1.0);
                                            }
                                            else
                                            {
                                                _12983 = 0.0;
                                            }
                                            float _12899 = (_12893.x * _12893.y) * _12983;
                                            _12800++;
                                            _12802 += (_12889.xyz * _12899);
                                            _12801 += _12899;
                                            continue;
                                        }
                                        if (_12801 > 0.001000000047497451305389404296875)
                                        {
                                            vec4 _12919 = _12799;
                                            vec3 _12922 = mix(_12802 / vec3(_12801), _12919.xyz, vec3(_12966));
                                            vec4 _16677 = _12919;
                                            _16677.x = _12922.x;
                                            _16677.y = _12922.y;
                                            _16677.z = _12922.z;
                                            _12799 = _16677;
                                        }
                                    }
                                    _12793 = true;
                                    _12794 = _12798 + (_12799.xyz * _12797);
                                    break;
                                } while(false);
                                _12497++;
                                _12496 += _12794;
                                continue;
                            }
                            _12496 *= vec3(0.25);
                        }
                        else
                        {
                            _12586 = false;
                            vec3 _12587;
                            do
                            {
                                float _12600 = 1.0 / ((SceneWater_1.gWaterSsr.projection.y * 0.5) / (SceneWater_1.gWaterSsr.viewport.w * max(_15830, 0.0500000007450580596923828125)));
                                vec2 _12603 = _15829 / SceneWater_1.gWaterSsr.target.xy;
                                int _12588 = 0;
                                float _12589 = clamp(log2(max(_12512, 1.0)), 0.0, SceneWater_1.gWaterSsr.target.z);
                                float _12590 = 1.0;
                                vec3 _12591 = vec3(0.0);
                                vec2 _12605 = _15829 - vec2(0.5);
                                float _12742;
                                for (;;)
                                {
                                    if (!(_12588 < 8))
                                    {
                                        break;
                                    }
                                    if (_12589 <= 0.0)
                                    {
                                        break;
                                    }
                                    float _12619 = _12589;
                                    vec4 _12620 = textureLod(tex11, _12603, _12619);
                                    float _12747 = (0.25 + (0.0500000007450580596923828125 * _15830)) + (exp2(_12619) * _12600);
                                    float _12749 = abs(_12620.w - _15830);
                                    if (_12749 < (2.0 * _12747))
                                    {
                                        _12742 = clamp(2.0 - (_12749 / _12747), 0.0, 1.0);
                                    }
                                    else
                                    {
                                        _12742 = 0.0;
                                    }
                                    float _12627 = _12590;
                                    float _12628 = _12742 * _12627;
                                    vec3 _12632 = _12591 + (_12620.xyz * _12628);
                                    float _12634 = _12627 - _12628;
                                    if (_12634 <= 0.001000000047497451305389404296875)
                                    {
                                        _12586 = true;
                                        _12587 = _12632;
                                        break;
                                    }
                                    _12588++;
                                    _12589 -= 1.0;
                                    _12590 = _12634;
                                    _12591 = _12632;
                                    continue;
                                }
                                if (_12586)
                                {
                                    break;
                                }
                                vec4 _12649 = textureLod(tex11, _12603, 0.0);
                                vec4 _12592 = _12649;
                                float _12764 = (0.25 + (0.0500000007450580596923828125 * _15830)) + _12600;
                                float _12766 = abs(_12649.w - _15830);
                                float _12759;
                                if (_12766 < (2.0 * _12764))
                                {
                                    _12759 = clamp(2.0 - (_12766 / _12764), 0.0, 1.0);
                                }
                                else
                                {
                                    _12759 = 0.0;
                                }
                                if (_12759 < 1.0)
                                {
                                    vec2 _12655 = floor(_12605);
                                    vec2 _12656 = _12605 - _12655;
                                    int _12593 = 0;
                                    vec3 _12595 = vec3(0.0);
                                    float _12594 = 0.0;
                                    float _12776;
                                    for (;;)
                                    {
                                        if (!(_12593 < 4))
                                        {
                                            break;
                                        }
                                        int _12665 = _12593;
                                        vec2 _12671 = vec2(float(_12665 & 1), float(_12665 >> 1));
                                        vec2 _12674 = (_12655 + _12671) + vec2(0.5);
                                        vec4 _12682 = texelFetch(tex11, ivec2(int(_12674.x), int(_12674.y)), 0);
                                        vec2 _12686 = mix(vec2(1.0) - _12656, _12656, _12671);
                                        float _12781 = (0.25 + (0.0500000007450580596923828125 * _15830)) + _12600;
                                        float _12783 = abs(_12682.w - _15830);
                                        if (_12783 < (2.0 * _12781))
                                        {
                                            _12776 = clamp(2.0 - (_12783 / _12781), 0.0, 1.0);
                                        }
                                        else
                                        {
                                            _12776 = 0.0;
                                        }
                                        float _12692 = (_12686.x * _12686.y) * _12776;
                                        _12593++;
                                        _12595 += (_12682.xyz * _12692);
                                        _12594 += _12692;
                                        continue;
                                    }
                                    if (_12594 > 0.001000000047497451305389404296875)
                                    {
                                        vec4 _12712 = _12592;
                                        vec3 _12715 = mix(_12595 / vec3(_12594), _12712.xyz, vec3(_12759));
                                        vec4 _16671 = _12712;
                                        _16671.x = _12715.x;
                                        _16671.y = _12715.y;
                                        _16671.z = _12715.z;
                                        _12592 = _16671;
                                    }
                                }
                                _12586 = true;
                                _12587 = _12591 + (_12592.xyz * _12590);
                                break;
                            } while(false);
                            _12496 = _12587;
                        }
                        _12495 = vec4(_12496, _15832);
                        break;
                    } while(false);
                    vec3 _13019;
                    do
                    {
                        if (SceneWater_1.gWaterSsr.fade.z > 0.5)
                        {
                            _13019 = _12495.xyz * _12495.w;
                            break;
                        }
                        _13019 = mix(_10350, _12495.xyz, vec3(_12495.w));
                        break;
                    } while(false);
                    float _10513 = 1.0 - clamp(dot(_10403, _10374), 0.0, 1.0);
                    float _10514 = _10513 * _10513;
                    float _10352;
                    if (SceneWater_1.gWaterDebug.x > 0.5)
                    {
                        _10352 = 1.0;
                    }
                    else
                    {
                        _10352 = _3891.w * mix(1.0, SceneWater_1.gWaterParams.z + ((((1.0 - SceneWater_1.gWaterParams.z) * _10514) * _10514) * _10513), SceneWater_1.gWaterParams.y);
                    }
                    _3892 = max(_13019 - vec3(1.0), vec3(0.0)) * _10352;
                    vec3 _13075 = clamp(_13019, vec3(0.0), vec3(1.0));
                    vec3 _13043 = _13075 * 12.9200000762939453125;
                    vec3 _13047 = (pow(_13075, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
                    float _13037;
                    if (_13075.x <= 0.003130800090730190277099609375)
                    {
                        _13037 = _13043.x;
                    }
                    else
                    {
                        _13037 = _13047.x;
                    }
                    float _13038;
                    if (_13075.y <= 0.003130800090730190277099609375)
                    {
                        _13038 = _13043.y;
                    }
                    else
                    {
                        _13038 = _13047.y;
                    }
                    float _13039;
                    if (_13075.z <= 0.003130800090730190277099609375)
                    {
                        _13039 = _13043.z;
                    }
                    else
                    {
                        _13039 = _13047.z;
                    }
                    _3891 = vec4(vec3(_13037, _13038, _13039), _10352);
                }
            }
        }
        break;
    } while(false);
    if (lit)
    {
        _3883 = _3865;
    }
    else
    {
        _3883 = vDiffuse;
    }
    vec4 _13076;
    if (STAGES > 0)
    {
        int _13116 = S0_COLOR_ARG1 & 15;
        vec4 _13113;
        if (_13116 == 0)
        {
            _13113 = _3883;
        }
        else
        {
            if (_13116 == 2)
            {
                _13113 = _4392;
            }
            else
            {
                if (_13116 == 3)
                {
                    _13113 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13113 = _3883;
                }
            }
        }
        int _13133 = S0_COLOR_ARG2 & 15;
        vec4 _13130;
        if (_13133 == 0)
        {
            _13130 = _3883;
        }
        else
        {
            if (_13133 == 2)
            {
                _13130 = _4392;
            }
            else
            {
                if (_13133 == 3)
                {
                    _13130 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13130 = _3883;
                }
            }
        }
        vec4 _13147;
        if (S0_COLOR_OP == 2)
        {
            _13147 = _13113;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _13147 = _13130;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _13147 = _13113 * _13130;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _13147 = (_13113 * _13130) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _13147 = _13113 + _13130;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _13147 = mix(_13130, _13113, vec4(_4392.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _13147 = mix(_13130, _13113, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _13147 = mix(_13130, _13113, vec4(_3883.w));
                                    }
                                    else
                                    {
                                        _13147 = _3883;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _13199 = S0_ALPHA_ARG1 & 15;
        vec4 _13196;
        if (_13199 == 0)
        {
            _13196 = _3883;
        }
        else
        {
            if (_13199 == 2)
            {
                _13196 = _4392;
            }
            else
            {
                if (_13199 == 3)
                {
                    _13196 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13196 = _3883;
                }
            }
        }
        int _13216 = S0_ALPHA_ARG2 & 15;
        vec4 _13213;
        if (_13216 == 0)
        {
            _13213 = _3883;
        }
        else
        {
            if (_13216 == 2)
            {
                _13213 = _4392;
            }
            else
            {
                if (_13216 == 3)
                {
                    _13213 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13213 = _3883;
                }
            }
        }
        vec4 _13230;
        if (S0_ALPHA_OP == 2)
        {
            _13230 = _13196;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _13230 = _13213;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _13230 = _13196 * _13213;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _13230 = (_13196 * _13213) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _13230 = _13196 + _13213;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _13230 = mix(_13213, _13196, vec4(_4392.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _13230 = mix(_13213, _13196, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _13230 = mix(_13213, _13196, vec4(_3883.w));
                                    }
                                    else
                                    {
                                        _13230 = _3883;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _13076 = vec4(_13147.xyz, _13230.w);
    }
    else
    {
        _13076 = _3883;
    }
    if (STAGES > 1)
    {
        int _13293 = S1_COLOR_ARG1 & 15;
        vec4 _13290;
        if (_13293 == 0)
        {
            _13290 = _3883;
        }
        else
        {
            if (_13293 == 2)
            {
                _13290 = _3889;
            }
            else
            {
                if (_13293 == 3)
                {
                    _13290 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13290 = _13076;
                }
            }
        }
        int _13310 = S1_COLOR_ARG2 & 15;
        vec4 _13307;
        if (_13310 == 0)
        {
            _13307 = _3883;
        }
        else
        {
            if (_13310 == 2)
            {
                _13307 = _3889;
            }
            else
            {
                if (_13310 == 3)
                {
                    _13307 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13307 = _13076;
                }
            }
        }
        vec4 _13324;
        if (S1_COLOR_OP == 2)
        {
            _13324 = _13290;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _13324 = _13307;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _13324 = _13290 * _13307;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _13324 = (_13290 * _13307) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _13324 = _13290 + _13307;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _13324 = mix(_13307, _13290, vec4(_3889.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _13324 = mix(_13307, _13290, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _13324 = mix(_13307, _13290, vec4(_13076.w));
                                    }
                                    else
                                    {
                                        _13324 = _13076;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _13376 = S1_ALPHA_ARG1 & 15;
        vec4 _13373;
        if (_13376 == 0)
        {
            _13373 = _3883;
        }
        else
        {
            if (_13376 == 2)
            {
                _13373 = _3889;
            }
            else
            {
                if (_13376 == 3)
                {
                    _13373 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13373 = _13076;
                }
            }
        }
        int _13393 = S1_ALPHA_ARG2 & 15;
        vec4 _13390;
        if (_13393 == 0)
        {
            _13390 = _3883;
        }
        else
        {
            if (_13393 == 2)
            {
                _13390 = _3889;
            }
            else
            {
                if (_13393 == 3)
                {
                    _13390 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13390 = _13076;
                }
            }
        }
        vec4 _13407;
        if (S1_ALPHA_OP == 2)
        {
            _13407 = _13373;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _13407 = _13390;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _13407 = _13373 * _13390;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _13407 = (_13373 * _13390) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _13407 = _13373 + _13390;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _13407 = mix(_13390, _13373, vec4(_3889.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _13407 = mix(_13390, _13373, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _13407 = mix(_13390, _13373, vec4(_13076.w));
                                    }
                                    else
                                    {
                                        _13407 = _13076;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _13076 = vec4(_13324.xyz, _13407.w);
    }
    if (STAGES > 2)
    {
        int _13470 = S2_COLOR_ARG1 & 15;
        vec4 _13467;
        if (_13470 == 0)
        {
            _13467 = _3883;
        }
        else
        {
            if (_13470 == 2)
            {
                _13467 = _3890;
            }
            else
            {
                if (_13470 == 3)
                {
                    _13467 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13467 = _13076;
                }
            }
        }
        int _13487 = S2_COLOR_ARG2 & 15;
        vec4 _13484;
        if (_13487 == 0)
        {
            _13484 = _3883;
        }
        else
        {
            if (_13487 == 2)
            {
                _13484 = _3890;
            }
            else
            {
                if (_13487 == 3)
                {
                    _13484 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13484 = _13076;
                }
            }
        }
        vec4 _13501;
        if (S2_COLOR_OP == 2)
        {
            _13501 = _13467;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _13501 = _13484;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _13501 = _13467 * _13484;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _13501 = (_13467 * _13484) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _13501 = _13467 + _13484;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _13501 = mix(_13484, _13467, vec4(_3890.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _13501 = mix(_13484, _13467, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _13501 = mix(_13484, _13467, vec4(_13076.w));
                                    }
                                    else
                                    {
                                        _13501 = _13076;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _13553 = S2_ALPHA_ARG1 & 15;
        vec4 _13550;
        if (_13553 == 0)
        {
            _13550 = _3883;
        }
        else
        {
            if (_13553 == 2)
            {
                _13550 = _3890;
            }
            else
            {
                if (_13553 == 3)
                {
                    _13550 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13550 = _13076;
                }
            }
        }
        int _13570 = S2_ALPHA_ARG2 & 15;
        vec4 _13567;
        if (_13570 == 0)
        {
            _13567 = _3883;
        }
        else
        {
            if (_13570 == 2)
            {
                _13567 = _3890;
            }
            else
            {
                if (_13570 == 3)
                {
                    _13567 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13567 = _13076;
                }
            }
        }
        vec4 _13584;
        if (S2_ALPHA_OP == 2)
        {
            _13584 = _13550;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _13584 = _13567;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _13584 = _13550 * _13567;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _13584 = (_13550 * _13567) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _13584 = _13550 + _13567;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _13584 = mix(_13567, _13550, vec4(_3890.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _13584 = mix(_13567, _13550, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _13584 = mix(_13567, _13550, vec4(_13076.w));
                                    }
                                    else
                                    {
                                        _13584 = _13076;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _13076 = vec4(_13501.xyz, _13584.w);
    }
    if (STAGES > 3)
    {
        int _13647 = S3_COLOR_ARG1 & 15;
        vec4 _13644;
        if (_13647 == 0)
        {
            _13644 = _3883;
        }
        else
        {
            if (_13647 == 2)
            {
                _13644 = _3891;
            }
            else
            {
                if (_13647 == 3)
                {
                    _13644 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13644 = _13076;
                }
            }
        }
        int _13664 = S3_COLOR_ARG2 & 15;
        vec4 _13661;
        if (_13664 == 0)
        {
            _13661 = _3883;
        }
        else
        {
            if (_13664 == 2)
            {
                _13661 = _3891;
            }
            else
            {
                if (_13664 == 3)
                {
                    _13661 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13661 = _13076;
                }
            }
        }
        vec4 _13678;
        if (S3_COLOR_OP == 2)
        {
            _13678 = _13644;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _13678 = _13661;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _13678 = _13644 * _13661;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _13678 = (_13644 * _13661) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _13678 = _13644 + _13661;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _13678 = mix(_13661, _13644, vec4(_3891.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _13678 = mix(_13661, _13644, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _13678 = mix(_13661, _13644, vec4(_13076.w));
                                    }
                                    else
                                    {
                                        _13678 = _13076;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _13730 = S3_ALPHA_ARG1 & 15;
        vec4 _13727;
        if (_13730 == 0)
        {
            _13727 = _3883;
        }
        else
        {
            if (_13730 == 2)
            {
                _13727 = _3891;
            }
            else
            {
                if (_13730 == 3)
                {
                    _13727 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13727 = _13076;
                }
            }
        }
        int _13747 = S3_ALPHA_ARG2 & 15;
        vec4 _13744;
        if (_13747 == 0)
        {
            _13744 = _3883;
        }
        else
        {
            if (_13747 == 2)
            {
                _13744 = _3891;
            }
            else
            {
                if (_13747 == 3)
                {
                    _13744 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _13744 = _13076;
                }
            }
        }
        vec4 _13761;
        if (S3_ALPHA_OP == 2)
        {
            _13761 = _13727;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _13761 = _13744;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _13761 = _13727 * _13744;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _13761 = (_13727 * _13744) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _13761 = _13727 + _13744;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _13761 = mix(_13744, _13727, vec4(_3891.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _13761 = mix(_13744, _13727, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _13761 = mix(_13744, _13727, vec4(_13076.w));
                                    }
                                    else
                                    {
                                        _13761 = _13076;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _13076 = vec4(_13678.xyz, _13761.w);
    }
    vec4 _16505 = _13076;
    vec4 _16506 = _13076;
    vec4 _16507 = _13076;
    vec3 _16508 = _3892;
    if (lit)
    {
        vec4 _4081 = vec4(0.0, 0.0, 0.0, _3865.w);
        vec4 _13810;
        if (STAGES > 0)
        {
            int _13850 = S0_COLOR_ARG1 & 15;
            vec4 _13847;
            if (_13850 == 0)
            {
                _13847 = _4081;
            }
            else
            {
                if (_13850 == 2)
                {
                    _13847 = _4392;
                }
                else
                {
                    if (_13850 == 3)
                    {
                        _13847 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _13847 = _4081;
                    }
                }
            }
            int _13867 = S0_COLOR_ARG2 & 15;
            vec4 _13864;
            if (_13867 == 0)
            {
                _13864 = _4081;
            }
            else
            {
                if (_13867 == 2)
                {
                    _13864 = _4392;
                }
                else
                {
                    if (_13867 == 3)
                    {
                        _13864 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _13864 = _4081;
                    }
                }
            }
            vec4 _13881;
            if (S0_COLOR_OP == 2)
            {
                _13881 = _13847;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _13881 = _13864;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _13881 = _13847 * _13864;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _13881 = (_13847 * _13864) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _13881 = _13847 + _13864;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _13881 = mix(_13864, _13847, vec4(_4392.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _13881 = mix(_13864, _13847, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _13881 = mix(_13864, _13847, vec4(_3865.w));
                                        }
                                        else
                                        {
                                            _13881 = _4081;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _13933 = S0_ALPHA_ARG1 & 15;
            vec4 _13930;
            if (_13933 == 0)
            {
                _13930 = _4081;
            }
            else
            {
                if (_13933 == 2)
                {
                    _13930 = _4392;
                }
                else
                {
                    if (_13933 == 3)
                    {
                        _13930 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _13930 = _4081;
                    }
                }
            }
            int _13950 = S0_ALPHA_ARG2 & 15;
            vec4 _13947;
            if (_13950 == 0)
            {
                _13947 = _4081;
            }
            else
            {
                if (_13950 == 2)
                {
                    _13947 = _4392;
                }
                else
                {
                    if (_13950 == 3)
                    {
                        _13947 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _13947 = _4081;
                    }
                }
            }
            vec4 _13964;
            if (S0_ALPHA_OP == 2)
            {
                _13964 = _13930;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _13964 = _13947;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _13964 = _13930 * _13947;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _13964 = (_13930 * _13947) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _13964 = _13930 + _13947;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _13964 = mix(_13947, _13930, vec4(_4392.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _13964 = mix(_13947, _13930, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _13964 = mix(_13947, _13930, vec4(_3865.w));
                                        }
                                        else
                                        {
                                            _13964 = _4081;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _13810 = vec4(_13881.xyz, _13964.w);
        }
        else
        {
            _13810 = _4081;
        }
        if (STAGES > 1)
        {
            int _14027 = S1_COLOR_ARG1 & 15;
            vec4 _14024;
            if (_14027 == 0)
            {
                _14024 = _4081;
            }
            else
            {
                if (_14027 == 2)
                {
                    _14024 = _3889;
                }
                else
                {
                    if (_14027 == 3)
                    {
                        _14024 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14024 = _13810;
                    }
                }
            }
            int _14044 = S1_COLOR_ARG2 & 15;
            vec4 _14041;
            if (_14044 == 0)
            {
                _14041 = _4081;
            }
            else
            {
                if (_14044 == 2)
                {
                    _14041 = _3889;
                }
                else
                {
                    if (_14044 == 3)
                    {
                        _14041 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14041 = _13810;
                    }
                }
            }
            vec4 _14058;
            if (S1_COLOR_OP == 2)
            {
                _14058 = _14024;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _14058 = _14041;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _14058 = _14024 * _14041;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _14058 = (_14024 * _14041) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _14058 = _14024 + _14041;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _14058 = mix(_14041, _14024, vec4(_3889.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _14058 = mix(_14041, _14024, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _14058 = mix(_14041, _14024, vec4(_13810.w));
                                        }
                                        else
                                        {
                                            _14058 = _13810;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _14110 = S1_ALPHA_ARG1 & 15;
            vec4 _14107;
            if (_14110 == 0)
            {
                _14107 = _4081;
            }
            else
            {
                if (_14110 == 2)
                {
                    _14107 = _3889;
                }
                else
                {
                    if (_14110 == 3)
                    {
                        _14107 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14107 = _13810;
                    }
                }
            }
            int _14127 = S1_ALPHA_ARG2 & 15;
            vec4 _14124;
            if (_14127 == 0)
            {
                _14124 = _4081;
            }
            else
            {
                if (_14127 == 2)
                {
                    _14124 = _3889;
                }
                else
                {
                    if (_14127 == 3)
                    {
                        _14124 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14124 = _13810;
                    }
                }
            }
            vec4 _14141;
            if (S1_ALPHA_OP == 2)
            {
                _14141 = _14107;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _14141 = _14124;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _14141 = _14107 * _14124;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _14141 = (_14107 * _14124) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _14141 = _14107 + _14124;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _14141 = mix(_14124, _14107, vec4(_3889.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _14141 = mix(_14124, _14107, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _14141 = mix(_14124, _14107, vec4(_13810.w));
                                        }
                                        else
                                        {
                                            _14141 = _13810;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _13810 = vec4(_14058.xyz, _14141.w);
        }
        if (STAGES > 2)
        {
            int _14204 = S2_COLOR_ARG1 & 15;
            vec4 _14201;
            if (_14204 == 0)
            {
                _14201 = _4081;
            }
            else
            {
                if (_14204 == 2)
                {
                    _14201 = _3890;
                }
                else
                {
                    if (_14204 == 3)
                    {
                        _14201 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14201 = _13810;
                    }
                }
            }
            int _14221 = S2_COLOR_ARG2 & 15;
            vec4 _14218;
            if (_14221 == 0)
            {
                _14218 = _4081;
            }
            else
            {
                if (_14221 == 2)
                {
                    _14218 = _3890;
                }
                else
                {
                    if (_14221 == 3)
                    {
                        _14218 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14218 = _13810;
                    }
                }
            }
            vec4 _14235;
            if (S2_COLOR_OP == 2)
            {
                _14235 = _14201;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _14235 = _14218;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _14235 = _14201 * _14218;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _14235 = (_14201 * _14218) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _14235 = _14201 + _14218;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _14235 = mix(_14218, _14201, vec4(_3890.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _14235 = mix(_14218, _14201, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _14235 = mix(_14218, _14201, vec4(_13810.w));
                                        }
                                        else
                                        {
                                            _14235 = _13810;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _14287 = S2_ALPHA_ARG1 & 15;
            vec4 _14284;
            if (_14287 == 0)
            {
                _14284 = _4081;
            }
            else
            {
                if (_14287 == 2)
                {
                    _14284 = _3890;
                }
                else
                {
                    if (_14287 == 3)
                    {
                        _14284 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14284 = _13810;
                    }
                }
            }
            int _14304 = S2_ALPHA_ARG2 & 15;
            vec4 _14301;
            if (_14304 == 0)
            {
                _14301 = _4081;
            }
            else
            {
                if (_14304 == 2)
                {
                    _14301 = _3890;
                }
                else
                {
                    if (_14304 == 3)
                    {
                        _14301 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14301 = _13810;
                    }
                }
            }
            vec4 _14318;
            if (S2_ALPHA_OP == 2)
            {
                _14318 = _14284;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _14318 = _14301;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _14318 = _14284 * _14301;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _14318 = (_14284 * _14301) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _14318 = _14284 + _14301;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _14318 = mix(_14301, _14284, vec4(_3890.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _14318 = mix(_14301, _14284, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _14318 = mix(_14301, _14284, vec4(_13810.w));
                                        }
                                        else
                                        {
                                            _14318 = _13810;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _13810 = vec4(_14235.xyz, _14318.w);
        }
        if (STAGES > 3)
        {
            int _14381 = S3_COLOR_ARG1 & 15;
            vec4 _14378;
            if (_14381 == 0)
            {
                _14378 = _4081;
            }
            else
            {
                if (_14381 == 2)
                {
                    _14378 = _3891;
                }
                else
                {
                    if (_14381 == 3)
                    {
                        _14378 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14378 = _13810;
                    }
                }
            }
            int _14398 = S3_COLOR_ARG2 & 15;
            vec4 _14395;
            if (_14398 == 0)
            {
                _14395 = _4081;
            }
            else
            {
                if (_14398 == 2)
                {
                    _14395 = _3891;
                }
                else
                {
                    if (_14398 == 3)
                    {
                        _14395 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14395 = _13810;
                    }
                }
            }
            vec4 _14412;
            if (S3_COLOR_OP == 2)
            {
                _14412 = _14378;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _14412 = _14395;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _14412 = _14378 * _14395;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _14412 = (_14378 * _14395) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _14412 = _14378 + _14395;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _14412 = mix(_14395, _14378, vec4(_3891.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _14412 = mix(_14395, _14378, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _14412 = mix(_14395, _14378, vec4(_13810.w));
                                        }
                                        else
                                        {
                                            _14412 = _13810;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _14464 = S3_ALPHA_ARG1 & 15;
            vec4 _14461;
            if (_14464 == 0)
            {
                _14461 = _4081;
            }
            else
            {
                if (_14464 == 2)
                {
                    _14461 = _3891;
                }
                else
                {
                    if (_14464 == 3)
                    {
                        _14461 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14461 = _13810;
                    }
                }
            }
            int _14481 = S3_ALPHA_ARG2 & 15;
            vec4 _14478;
            if (_14481 == 0)
            {
                _14478 = _4081;
            }
            else
            {
                if (_14481 == 2)
                {
                    _14478 = _3891;
                }
                else
                {
                    if (_14481 == 3)
                    {
                        _14478 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14478 = _13810;
                    }
                }
            }
            vec4 _14495;
            if (S3_ALPHA_OP == 2)
            {
                _14495 = _14461;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _14495 = _14478;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _14495 = _14461 * _14478;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _14495 = (_14461 * _14478) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _14495 = _14461 + _14478;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _14495 = mix(_14478, _14461, vec4(_3891.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _14495 = mix(_14478, _14461, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _14495 = mix(_14478, _14461, vec4(_13810.w));
                                        }
                                        else
                                        {
                                            _14495 = _13810;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _13810 = vec4(_14412.xyz, _14495.w);
        }
        _16506 = _13810;
        vec4 _14545;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _14545 = vec4(clamp(_3865.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _3865.w);
                break;
            }
            _14545 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _3865.w);
            break;
        } while(false);
        vec4 _14589;
        if (STAGES > 0)
        {
            int _14629 = S0_COLOR_ARG1 & 15;
            vec4 _14626;
            if (_14629 == 0)
            {
                _14626 = _14545;
            }
            else
            {
                if (_14629 == 2)
                {
                    _14626 = _4392;
                }
                else
                {
                    if (_14629 == 3)
                    {
                        _14626 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14626 = _14545;
                    }
                }
            }
            int _14646 = S0_COLOR_ARG2 & 15;
            vec4 _14643;
            if (_14646 == 0)
            {
                _14643 = _14545;
            }
            else
            {
                if (_14646 == 2)
                {
                    _14643 = _4392;
                }
                else
                {
                    if (_14646 == 3)
                    {
                        _14643 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14643 = _14545;
                    }
                }
            }
            vec4 _14660;
            if (S0_COLOR_OP == 2)
            {
                _14660 = _14626;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _14660 = _14643;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _14660 = _14626 * _14643;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _14660 = (_14626 * _14643) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _14660 = _14626 + _14643;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _14660 = mix(_14643, _14626, vec4(_4392.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _14660 = mix(_14643, _14626, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _14660 = mix(_14643, _14626, vec4(_14545.w));
                                        }
                                        else
                                        {
                                            _14660 = _14545;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _14712 = S0_ALPHA_ARG1 & 15;
            vec4 _14709;
            if (_14712 == 0)
            {
                _14709 = _14545;
            }
            else
            {
                if (_14712 == 2)
                {
                    _14709 = _4392;
                }
                else
                {
                    if (_14712 == 3)
                    {
                        _14709 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14709 = _14545;
                    }
                }
            }
            int _14729 = S0_ALPHA_ARG2 & 15;
            vec4 _14726;
            if (_14729 == 0)
            {
                _14726 = _14545;
            }
            else
            {
                if (_14729 == 2)
                {
                    _14726 = _4392;
                }
                else
                {
                    if (_14729 == 3)
                    {
                        _14726 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14726 = _14545;
                    }
                }
            }
            vec4 _14743;
            if (S0_ALPHA_OP == 2)
            {
                _14743 = _14709;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _14743 = _14726;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _14743 = _14709 * _14726;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _14743 = (_14709 * _14726) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _14743 = _14709 + _14726;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _14743 = mix(_14726, _14709, vec4(_4392.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _14743 = mix(_14726, _14709, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _14743 = mix(_14726, _14709, vec4(_14545.w));
                                        }
                                        else
                                        {
                                            _14743 = _14545;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14589 = vec4(_14660.xyz, _14743.w);
        }
        else
        {
            _14589 = _14545;
        }
        if (STAGES > 1)
        {
            int _14806 = S1_COLOR_ARG1 & 15;
            vec4 _14803;
            if (_14806 == 0)
            {
                _14803 = _14545;
            }
            else
            {
                if (_14806 == 2)
                {
                    _14803 = _3889;
                }
                else
                {
                    if (_14806 == 3)
                    {
                        _14803 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14803 = _14589;
                    }
                }
            }
            int _14823 = S1_COLOR_ARG2 & 15;
            vec4 _14820;
            if (_14823 == 0)
            {
                _14820 = _14545;
            }
            else
            {
                if (_14823 == 2)
                {
                    _14820 = _3889;
                }
                else
                {
                    if (_14823 == 3)
                    {
                        _14820 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14820 = _14589;
                    }
                }
            }
            vec4 _14837;
            if (S1_COLOR_OP == 2)
            {
                _14837 = _14803;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _14837 = _14820;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _14837 = _14803 * _14820;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _14837 = (_14803 * _14820) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _14837 = _14803 + _14820;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _14837 = mix(_14820, _14803, vec4(_3889.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _14837 = mix(_14820, _14803, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _14837 = mix(_14820, _14803, vec4(_14589.w));
                                        }
                                        else
                                        {
                                            _14837 = _14589;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _14889 = S1_ALPHA_ARG1 & 15;
            vec4 _14886;
            if (_14889 == 0)
            {
                _14886 = _14545;
            }
            else
            {
                if (_14889 == 2)
                {
                    _14886 = _3889;
                }
                else
                {
                    if (_14889 == 3)
                    {
                        _14886 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14886 = _14589;
                    }
                }
            }
            int _14906 = S1_ALPHA_ARG2 & 15;
            vec4 _14903;
            if (_14906 == 0)
            {
                _14903 = _14545;
            }
            else
            {
                if (_14906 == 2)
                {
                    _14903 = _3889;
                }
                else
                {
                    if (_14906 == 3)
                    {
                        _14903 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14903 = _14589;
                    }
                }
            }
            vec4 _14920;
            if (S1_ALPHA_OP == 2)
            {
                _14920 = _14886;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _14920 = _14903;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _14920 = _14886 * _14903;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _14920 = (_14886 * _14903) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _14920 = _14886 + _14903;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _14920 = mix(_14903, _14886, vec4(_3889.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _14920 = mix(_14903, _14886, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _14920 = mix(_14903, _14886, vec4(_14589.w));
                                        }
                                        else
                                        {
                                            _14920 = _14589;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14589 = vec4(_14837.xyz, _14920.w);
        }
        if (STAGES > 2)
        {
            int _14983 = S2_COLOR_ARG1 & 15;
            vec4 _14980;
            if (_14983 == 0)
            {
                _14980 = _14545;
            }
            else
            {
                if (_14983 == 2)
                {
                    _14980 = _3890;
                }
                else
                {
                    if (_14983 == 3)
                    {
                        _14980 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14980 = _14589;
                    }
                }
            }
            int _15000 = S2_COLOR_ARG2 & 15;
            vec4 _14997;
            if (_15000 == 0)
            {
                _14997 = _14545;
            }
            else
            {
                if (_15000 == 2)
                {
                    _14997 = _3890;
                }
                else
                {
                    if (_15000 == 3)
                    {
                        _14997 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _14997 = _14589;
                    }
                }
            }
            vec4 _15014;
            if (S2_COLOR_OP == 2)
            {
                _15014 = _14980;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _15014 = _14997;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _15014 = _14980 * _14997;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _15014 = (_14980 * _14997) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _15014 = _14980 + _14997;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _15014 = mix(_14997, _14980, vec4(_3890.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _15014 = mix(_14997, _14980, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _15014 = mix(_14997, _14980, vec4(_14589.w));
                                        }
                                        else
                                        {
                                            _15014 = _14589;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15066 = S2_ALPHA_ARG1 & 15;
            vec4 _15063;
            if (_15066 == 0)
            {
                _15063 = _14545;
            }
            else
            {
                if (_15066 == 2)
                {
                    _15063 = _3890;
                }
                else
                {
                    if (_15066 == 3)
                    {
                        _15063 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15063 = _14589;
                    }
                }
            }
            int _15083 = S2_ALPHA_ARG2 & 15;
            vec4 _15080;
            if (_15083 == 0)
            {
                _15080 = _14545;
            }
            else
            {
                if (_15083 == 2)
                {
                    _15080 = _3890;
                }
                else
                {
                    if (_15083 == 3)
                    {
                        _15080 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15080 = _14589;
                    }
                }
            }
            vec4 _15097;
            if (S2_ALPHA_OP == 2)
            {
                _15097 = _15063;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _15097 = _15080;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _15097 = _15063 * _15080;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _15097 = (_15063 * _15080) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _15097 = _15063 + _15080;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _15097 = mix(_15080, _15063, vec4(_3890.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _15097 = mix(_15080, _15063, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _15097 = mix(_15080, _15063, vec4(_14589.w));
                                        }
                                        else
                                        {
                                            _15097 = _14589;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14589 = vec4(_15014.xyz, _15097.w);
        }
        if (STAGES > 3)
        {
            int _15160 = S3_COLOR_ARG1 & 15;
            vec4 _15157;
            if (_15160 == 0)
            {
                _15157 = _14545;
            }
            else
            {
                if (_15160 == 2)
                {
                    _15157 = _3891;
                }
                else
                {
                    if (_15160 == 3)
                    {
                        _15157 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15157 = _14589;
                    }
                }
            }
            int _15177 = S3_COLOR_ARG2 & 15;
            vec4 _15174;
            if (_15177 == 0)
            {
                _15174 = _14545;
            }
            else
            {
                if (_15177 == 2)
                {
                    _15174 = _3891;
                }
                else
                {
                    if (_15177 == 3)
                    {
                        _15174 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15174 = _14589;
                    }
                }
            }
            vec4 _15191;
            if (S3_COLOR_OP == 2)
            {
                _15191 = _15157;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _15191 = _15174;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _15191 = _15157 * _15174;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _15191 = (_15157 * _15174) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _15191 = _15157 + _15174;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _15191 = mix(_15174, _15157, vec4(_3891.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _15191 = mix(_15174, _15157, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _15191 = mix(_15174, _15157, vec4(_14589.w));
                                        }
                                        else
                                        {
                                            _15191 = _14589;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _15243 = S3_ALPHA_ARG1 & 15;
            vec4 _15240;
            if (_15243 == 0)
            {
                _15240 = _14545;
            }
            else
            {
                if (_15243 == 2)
                {
                    _15240 = _3891;
                }
                else
                {
                    if (_15243 == 3)
                    {
                        _15240 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15240 = _14589;
                    }
                }
            }
            int _15260 = S3_ALPHA_ARG2 & 15;
            vec4 _15257;
            if (_15260 == 0)
            {
                _15257 = _14545;
            }
            else
            {
                if (_15260 == 2)
                {
                    _15257 = _3891;
                }
                else
                {
                    if (_15260 == 3)
                    {
                        _15257 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _15257 = _14589;
                    }
                }
            }
            vec4 _15274;
            if (S3_ALPHA_OP == 2)
            {
                _15274 = _15240;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _15274 = _15257;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _15274 = _15240 * _15257;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _15274 = (_15240 * _15257) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _15274 = _15240 + _15257;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _15274 = mix(_15257, _15240, vec4(_3891.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _15274 = mix(_15257, _15240, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _15274 = mix(_15257, _15240, vec4(_14589.w));
                                        }
                                        else
                                        {
                                            _15274 = _14589;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _14589 = vec4(_15191.xyz, _15274.w);
        }
        _16507 = _14589;
    }
    if (ALPHA_TEST != 0)
    {
        if (_16505.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _16514 = _16505;
    vec4 _16515 = _16506;
    vec4 _16516 = _16507;
    vec3 _16517 = _16508;
    vec3 _15323;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        float _15384 = length(vNormal.xyz);
        vec3 _15381;
        if (_15384 > 9.9999999747524270787835121154785e-07)
        {
            _15381 = vNormal.xyz / vec3(_15384);
        }
        else
        {
            _15381 = vec3(0.0, 0.0, -1.0);
        }
        _15323 = _15381;
    }
    else
    {
        vec3 _15377 = dFdx(vView.xyz);
        vec3 _15380 = dFdy(vView.xyz);
        vec3 _15352 = normalize(cross(_15377, _15380));
        vec3 _15346;
        if (dot(_15352, vView.xyz) > 0.0)
        {
            _15346 = -_15352;
        }
        else
        {
            _15346 = _15352;
        }
        float _15359 = length(vNormal.xyz);
        if (_15359 > 9.9999999747524270787835121154785e-07)
        {
            _15346 = vNormal.xyz / vec3(_15359);
        }
        else
        {
            _15346 = vec3(0.0, 0.0, -1.0);
        }
        if (dot(_15346, _15346) < (-0.89999997615814208984375))
        {
            _15346 = -_15346;
        }
        _15323 = _15346;
    }
    vec3 _15393;
    if (lit)
    {
        vec3 _15494 = clamp(_16514.xyz, vec3(0.0), vec3(1.0));
        vec3 _15500 = abs(_15494);
        vec3 _15502 = _15500 * vec3(0.077399380505084991455078125);
        vec3 _15507 = pow((_15500 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _15495;
        if (_15500.x <= 0.040449999272823333740234375)
        {
            _15495 = _15502.x;
        }
        else
        {
            _15495 = _15507.x;
        }
        float _15496;
        if (_15500.y <= 0.040449999272823333740234375)
        {
            _15496 = _15502.y;
        }
        else
        {
            _15496 = _15507.y;
        }
        float _15497;
        if (_15500.z <= 0.040449999272823333740234375)
        {
            _15497 = _15502.z;
        }
        else
        {
            _15497 = _15507.z;
        }
        vec3 _15539 = clamp(_16515.xyz, vec3(0.0), vec3(1.0));
        vec3 _15545 = abs(_15539);
        vec3 _15547 = _15545 * vec3(0.077399380505084991455078125);
        vec3 _15552 = pow((_15545 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _15540;
        if (_15545.x <= 0.040449999272823333740234375)
        {
            _15540 = _15547.x;
        }
        else
        {
            _15540 = _15552.x;
        }
        float _15541;
        if (_15545.y <= 0.040449999272823333740234375)
        {
            _15541 = _15547.y;
        }
        else
        {
            _15541 = _15552.y;
        }
        float _15542;
        if (_15545.z <= 0.040449999272823333740234375)
        {
            _15542 = _15547.z;
        }
        else
        {
            _15542 = _15552.z;
        }
        _15393 = max((vec3(ivec3(sign(_15494))) * vec3(_15495, _15496, _15497)) - (vec3(ivec3(sign(_15539))) * vec3(_15540, _15541, _15542)), vec3(0.0));
    }
    else
    {
        _15393 = vec3(0.0);
    }
    bool _15588 = (SceneObject_1.gObjectFlags.x & 64) != 0;
    bool _15394;
    if (lit)
    {
        _15394 = (SceneObject_1.gObjectFlags.x & 4) != 0;
    }
    else
    {
        _15394 = false;
    }
    float _15395;
    if (_15394)
    {
        _15395 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
    }
    else
    {
        _15395 = 0.0;
    }
    if (_15588)
    {
        _15395 = clamp(SceneMaterial_1.gTextureFactor.w, 0.0, 1.0);
    }
    vec4 _15707 = vec4(_15393, _15395);
    int _15396;
    if (lit)
    {
        if ((SceneObject_1.gObjectFlags.x & 16) != 0)
        {
            _15396 = 3;
        }
        else
        {
            _15396 = 1;
        }
    }
    else
    {
        _15396 = 0;
    }
    vec3 _15610 = _15323 / vec3((abs(_15323.x) + abs(_15323.y)) + abs(_15323.z));
    vec2 _15596;
    if (_15610.z < 0.0)
    {
        float _15597;
        if (_15610.x >= 0.0)
        {
            _15597 = 1.0;
        }
        else
        {
            _15597 = -1.0;
        }
        float _15598;
        if (_15610.y >= 0.0)
        {
            _15598 = 1.0;
        }
        else
        {
            _15598 = -1.0;
        }
        _15596 = (vec2(1.0) - abs(_15610.yx)) * vec2(_15597, _15598);
    }
    else
    {
        _15596 = _15610.xy;
    }
    if (lit)
    {
        int _15459 = _15396;
        if (_15588)
        {
            _15396 = 1024;
        }
        else
        {
            _15396 = 0;
        }
        _15395 = float((_15459 + (((SceneObject_1.gObjectFlags.x >> 8) & 255) << 2)) + _15396);
    }
    else
    {
        _15395 = 0.0;
    }
    vec4 _15708 = vec4((_15596 * 0.5) + vec2(0.5), (-1.0) - clamp(log2(max(SceneMaterial_1.gMatParams.x, 1.0)) * 0.125, 0.0, 1.0), _15395);
    float _15639;
    if (vView.w != 0.0)
    {
        _15639 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
    }
    else
    {
        _15639 = 1.0;
    }
    vec4 _15709 = vec4(SceneEnvironment_1.gFogColor.xyz, _15639);
    vec3 _15664 = clamp(_16516.xyz, vec3(0.0), vec3(1.0));
    vec3 _15670 = abs(_15664);
    vec3 _15672 = _15670 * vec3(0.077399380505084991455078125);
    vec3 _15677 = pow((_15670 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _15665;
    if (_15670.x <= 0.040449999272823333740234375)
    {
        _15665 = _15672.x;
    }
    else
    {
        _15665 = _15677.x;
    }
    float _15666;
    if (_15670.y <= 0.040449999272823333740234375)
    {
        _15666 = _15672.y;
    }
    else
    {
        _15666 = _15677.y;
    }
    float _15667;
    if (_15670.z <= 0.040449999272823333740234375)
    {
        _15667 = _15672.z;
    }
    else
    {
        _15667 = _15677.z;
    }
    vec4 _15481 = vec4(vec3(ivec3(sign(_15664))) * vec3(_15665, _15666, _15667), 1.0);
    vec3 _15484 = _15481.xyz + _16517;
    vec4 _16683 = _15481;
    _16683.x = _15484.x;
    _16683.y = _15484.y;
    _16683.z = _15484.z;
    rhi_FragColor = _15707;
    rhi_FragColor1 = _15708;
    rhi_FragColor2 = _15709;
    rhi_FragColor3 = _16683;
}

