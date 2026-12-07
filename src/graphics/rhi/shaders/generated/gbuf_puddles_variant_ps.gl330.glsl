#version 330
// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (PSGBufferVariant SCENE_SURFACE=1), не править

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
float _5938;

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

layout(std140) uniform SceneView
{
    _MatrixStorage_float4x4_ColMajorstd140 gView;
    _MatrixStorage_float4x4_ColMajorstd140 gProj;
} SceneView_1;

layout(std140) uniform ScenePuddles
{
    vec4 gPuddleShape;
    vec4 gPuddleRipple;
} ScenePuddles_1;

uniform sampler2D tex0;
uniform sampler2D tex1;
uniform sampler2D tex2;
uniform sampler2D tex3;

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
    bool lit = (SceneObject_1.gObjectFlags.x & 2) != 0;
    vec4 _1786;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        _1786 = vDiffuse;
    }
    else
    {
        _1786 = SceneMaterial_1.gMatDiffuse;
    }
    bool _1817 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    bool _1818 = STAGES > 0;
    vec4 _1804;
    if (_1818)
    {
        if (S0_TEX != 0)
        {
            vec2 _2002;
            if (S0_UV == 1)
            {
                _2002 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _2002 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _2002 = vUv3;
                    }
                    else
                    {
                        _2002 = vUv0;
                    }
                }
            }
            _1804 = texture(tex0, _2002);
        }
        else
        {
            _1804 = vec4(1.0);
        }
    }
    else
    {
        _1804 = vec4(1.0);
    }
    bool _1830 = STAGES > 1;
    vec4 _1805;
    vec2 _1806;
    if (_1830)
    {
        if (S1_TEX != 0)
        {
            vec2 _2022;
            if (S1_UV == 1)
            {
                _2022 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _2022 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _2022 = vUv3;
                    }
                    else
                    {
                        _2022 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _2042;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _2061 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _2064 = cos(_2061) * SceneMaterial_1.gStageBump.data[0].x;
                        float _2066 = sin(_2061) * SceneMaterial_1.gStageBump.data[0].x;
                        _2042 = vec4(_2064, _2066, -_2066, _2064);
                    }
                    else
                    {
                        _2042 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _2078 = ((_1804.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _2080 = _2078.x;
                    float _2083 = _2078.y;
                    _1806 = _2022 + vec2((_2042.x * _2080) + (_2042.z * _2083), (_2042.y * _2080) + (_2042.w * _2083));
                }
                else
                {
                    _1806 = _2022;
                }
            }
            else
            {
                _1806 = _2022;
            }
            _1805 = texture(tex1, _1806);
        }
        else
        {
            _1805 = vec4(1.0);
        }
    }
    else
    {
        _1805 = vec4(1.0);
    }
    bool _1855 = STAGES > 2;
    vec4 _1807;
    if (_1855)
    {
        if (S2_TEX != 0)
        {
            vec2 _2092;
            if (S2_UV == 1)
            {
                _2092 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _2092 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _2092 = vUv3;
                    }
                    else
                    {
                        _2092 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _2112;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _2131 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _2134 = cos(_2131) * SceneMaterial_1.gStageBump.data[1].x;
                        float _2136 = sin(_2131) * SceneMaterial_1.gStageBump.data[1].x;
                        _2112 = vec4(_2134, _2136, -_2136, _2134);
                    }
                    else
                    {
                        _2112 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _2148 = ((_1805.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _2150 = _2148.x;
                    float _2153 = _2148.y;
                    _1806 = _2092 + vec2((_2112.x * _2150) + (_2112.z * _2153), (_2112.y * _2150) + (_2112.w * _2153));
                }
                else
                {
                    _1806 = _2092;
                }
            }
            else
            {
                _1806 = _2092;
            }
            _1807 = texture(tex2, _1806);
        }
        else
        {
            _1807 = vec4(1.0);
        }
    }
    else
    {
        _1807 = vec4(1.0);
    }
    bool _1880 = STAGES > 3;
    vec4 _1808;
    if (_1880)
    {
        if (S3_TEX != 0)
        {
            vec2 _2162;
            if (S3_UV == 1)
            {
                _2162 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _2162 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _2162 = vUv3;
                    }
                    else
                    {
                        _2162 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _2182;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _2201 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _2204 = cos(_2201) * SceneMaterial_1.gStageBump.data[2].x;
                        float _2206 = sin(_2201) * SceneMaterial_1.gStageBump.data[2].x;
                        _2182 = vec4(_2204, _2206, -_2206, _2204);
                    }
                    else
                    {
                        _2182 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _2218 = ((_1807.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _2220 = _2218.x;
                    float _2223 = _2218.y;
                    _1806 = _2162 + vec2((_2182.x * _2220) + (_2182.z * _2223), (_2182.y * _2220) + (_2182.w * _2223));
                }
                else
                {
                    _1806 = _2162;
                }
            }
            else
            {
                _1806 = _2162;
            }
            _1808 = texture(tex3, _1806);
        }
        else
        {
            _1808 = vec4(1.0);
        }
    }
    else
    {
        _1808 = vec4(1.0);
    }
    if (_1818)
    {
        if (S0_TEX == 2)
        {
            if (_1804.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_1830)
    {
        if (S1_TEX == 2)
        {
            if (_1805.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_1855)
    {
        if (S2_TEX == 2)
        {
            if (_1807.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_1880)
    {
        if (S3_TEX == 2)
        {
            if (_1808.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _1809;
    if (_1817)
    {
        _1809 = S0_COLOR_OP != 22;
    }
    else
    {
        _1809 = false;
    }
    vec4 _2232;
    if (_1809)
    {
        vec3 _2281 = clamp(_1804.xyz, vec3(0.0), vec3(1.0));
        vec3 _2249 = _2281 * 12.9200000762939453125;
        vec3 _2253 = (pow(_2281, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2243;
        if (_2281.x <= 0.003130800090730190277099609375)
        {
            _2243 = _2249.x;
        }
        else
        {
            _2243 = _2253.x;
        }
        float _2244;
        if (_2281.y <= 0.003130800090730190277099609375)
        {
            _2244 = _2249.y;
        }
        else
        {
            _2244 = _2253.y;
        }
        float _2245;
        if (_2281.z <= 0.003130800090730190277099609375)
        {
            _2245 = _2249.z;
        }
        else
        {
            _2245 = _2253.z;
        }
        _2232 = vec4(vec3(_2243, _2244, _2245), _1804.w);
    }
    else
    {
        _2232 = _1804;
    }
    bool _2282;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2282 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _2282 = false;
    }
    vec4 _2283;
    if (_2282)
    {
        _2283 = vec4(0.0, 0.0, 0.0, _2232.w);
    }
    else
    {
        _2283 = _2232;
    }
    if (_1817)
    {
        _1809 = S1_COLOR_OP != 22;
    }
    else
    {
        _1809 = false;
    }
    vec4 _2310;
    if (_1809)
    {
        vec3 _2359 = clamp(_1805.xyz, vec3(0.0), vec3(1.0));
        vec3 _2327 = _2359 * 12.9200000762939453125;
        vec3 _2331 = (pow(_2359, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2321;
        if (_2359.x <= 0.003130800090730190277099609375)
        {
            _2321 = _2327.x;
        }
        else
        {
            _2321 = _2331.x;
        }
        float _2322;
        if (_2359.y <= 0.003130800090730190277099609375)
        {
            _2322 = _2327.y;
        }
        else
        {
            _2322 = _2331.y;
        }
        float _2323;
        if (_2359.z <= 0.003130800090730190277099609375)
        {
            _2323 = _2327.z;
        }
        else
        {
            _2323 = _2331.z;
        }
        _2310 = vec4(vec3(_2321, _2322, _2323), _1805.w);
    }
    else
    {
        _2310 = _1805;
    }
    bool _2360;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2360 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _2360 = false;
    }
    vec4 _2361;
    if (_2360)
    {
        _2361 = vec4(0.0, 0.0, 0.0, _2310.w);
    }
    else
    {
        _2361 = _2310;
    }
    if (_1817)
    {
        _1809 = S2_COLOR_OP != 22;
    }
    else
    {
        _1809 = false;
    }
    vec4 _2388;
    if (_1809)
    {
        vec3 _2437 = clamp(_1807.xyz, vec3(0.0), vec3(1.0));
        vec3 _2405 = _2437 * 12.9200000762939453125;
        vec3 _2409 = (pow(_2437, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2399;
        if (_2437.x <= 0.003130800090730190277099609375)
        {
            _2399 = _2405.x;
        }
        else
        {
            _2399 = _2409.x;
        }
        float _2400;
        if (_2437.y <= 0.003130800090730190277099609375)
        {
            _2400 = _2405.y;
        }
        else
        {
            _2400 = _2409.y;
        }
        float _2401;
        if (_2437.z <= 0.003130800090730190277099609375)
        {
            _2401 = _2405.z;
        }
        else
        {
            _2401 = _2409.z;
        }
        _2388 = vec4(vec3(_2399, _2400, _2401), _1807.w);
    }
    else
    {
        _2388 = _1807;
    }
    bool _2438;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2438 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _2438 = false;
    }
    vec4 _2439;
    if (_2438)
    {
        _2439 = vec4(0.0, 0.0, 0.0, _2388.w);
    }
    else
    {
        _2439 = _2388;
    }
    vec4 _2466;
    if (_1817)
    {
        vec3 _2515 = clamp(_1808.xyz, vec3(0.0), vec3(1.0));
        vec3 _2483 = _2515 * 12.9200000762939453125;
        vec3 _2487 = (pow(_2515, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2477;
        if (_2515.x <= 0.003130800090730190277099609375)
        {
            _2477 = _2483.x;
        }
        else
        {
            _2477 = _2487.x;
        }
        float _2478;
        if (_2515.y <= 0.003130800090730190277099609375)
        {
            _2478 = _2483.y;
        }
        else
        {
            _2478 = _2487.y;
        }
        float _2479;
        if (_2515.z <= 0.003130800090730190277099609375)
        {
            _2479 = _2483.z;
        }
        else
        {
            _2479 = _2487.z;
        }
        _2466 = vec4(vec3(_2477, _2478, _2479), _1808.w);
    }
    else
    {
        _2466 = _1808;
    }
    bool _2516;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2516 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _2516 = false;
    }
    vec4 _2517;
    if (_2516)
    {
        _2517 = vec4(0.0, 0.0, 0.0, _2466.w);
    }
    else
    {
        _2517 = _2466;
    }
    if (lit)
    {
        _1804 = _1786;
    }
    else
    {
        _1804 = vDiffuse;
    }
    vec4 _2544;
    if (STAGES > 0)
    {
        int _2584 = S0_COLOR_ARG1 & 15;
        vec4 _2581;
        if (_2584 == 0)
        {
            _2581 = _1804;
        }
        else
        {
            if (_2584 == 2)
            {
                _2581 = _2283;
            }
            else
            {
                if (_2584 == 3)
                {
                    _2581 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2581 = _1804;
                }
            }
        }
        int _2601 = S0_COLOR_ARG2 & 15;
        vec4 _2598;
        if (_2601 == 0)
        {
            _2598 = _1804;
        }
        else
        {
            if (_2601 == 2)
            {
                _2598 = _2283;
            }
            else
            {
                if (_2601 == 3)
                {
                    _2598 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2598 = _1804;
                }
            }
        }
        vec4 _2615;
        if (S0_COLOR_OP == 2)
        {
            _2615 = _2581;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _2615 = _2598;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _2615 = _2581 * _2598;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _2615 = (_2581 * _2598) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _2615 = _2581 + _2598;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _2615 = mix(_2598, _2581, vec4(_2283.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _2615 = mix(_2598, _2581, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _2615 = mix(_2598, _2581, vec4(_1804.w));
                                    }
                                    else
                                    {
                                        _2615 = _1804;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _2667 = S0_ALPHA_ARG1 & 15;
        vec4 _2664;
        if (_2667 == 0)
        {
            _2664 = _1804;
        }
        else
        {
            if (_2667 == 2)
            {
                _2664 = _2283;
            }
            else
            {
                if (_2667 == 3)
                {
                    _2664 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2664 = _1804;
                }
            }
        }
        int _2684 = S0_ALPHA_ARG2 & 15;
        vec4 _2681;
        if (_2684 == 0)
        {
            _2681 = _1804;
        }
        else
        {
            if (_2684 == 2)
            {
                _2681 = _2283;
            }
            else
            {
                if (_2684 == 3)
                {
                    _2681 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2681 = _1804;
                }
            }
        }
        vec4 _2698;
        if (S0_ALPHA_OP == 2)
        {
            _2698 = _2664;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _2698 = _2681;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _2698 = _2664 * _2681;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _2698 = (_2664 * _2681) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _2698 = _2664 + _2681;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _2698 = mix(_2681, _2664, vec4(_2283.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _2698 = mix(_2681, _2664, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _2698 = mix(_2681, _2664, vec4(_1804.w));
                                    }
                                    else
                                    {
                                        _2698 = _1804;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2544 = vec4(_2615.xyz, _2698.w);
    }
    else
    {
        _2544 = _1804;
    }
    if (STAGES > 1)
    {
        int _2761 = S1_COLOR_ARG1 & 15;
        vec4 _2758;
        if (_2761 == 0)
        {
            _2758 = _1804;
        }
        else
        {
            if (_2761 == 2)
            {
                _2758 = _2361;
            }
            else
            {
                if (_2761 == 3)
                {
                    _2758 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2758 = _2544;
                }
            }
        }
        int _2778 = S1_COLOR_ARG2 & 15;
        vec4 _2775;
        if (_2778 == 0)
        {
            _2775 = _1804;
        }
        else
        {
            if (_2778 == 2)
            {
                _2775 = _2361;
            }
            else
            {
                if (_2778 == 3)
                {
                    _2775 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2775 = _2544;
                }
            }
        }
        vec4 _2792;
        if (S1_COLOR_OP == 2)
        {
            _2792 = _2758;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _2792 = _2775;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _2792 = _2758 * _2775;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _2792 = (_2758 * _2775) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _2792 = _2758 + _2775;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _2792 = mix(_2775, _2758, vec4(_2361.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _2792 = mix(_2775, _2758, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _2792 = mix(_2775, _2758, vec4(_2544.w));
                                    }
                                    else
                                    {
                                        _2792 = _2544;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _2844 = S1_ALPHA_ARG1 & 15;
        vec4 _2841;
        if (_2844 == 0)
        {
            _2841 = _1804;
        }
        else
        {
            if (_2844 == 2)
            {
                _2841 = _2361;
            }
            else
            {
                if (_2844 == 3)
                {
                    _2841 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2841 = _2544;
                }
            }
        }
        int _2861 = S1_ALPHA_ARG2 & 15;
        vec4 _2858;
        if (_2861 == 0)
        {
            _2858 = _1804;
        }
        else
        {
            if (_2861 == 2)
            {
                _2858 = _2361;
            }
            else
            {
                if (_2861 == 3)
                {
                    _2858 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2858 = _2544;
                }
            }
        }
        vec4 _2875;
        if (S1_ALPHA_OP == 2)
        {
            _2875 = _2841;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _2875 = _2858;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _2875 = _2841 * _2858;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _2875 = (_2841 * _2858) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _2875 = _2841 + _2858;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _2875 = mix(_2858, _2841, vec4(_2361.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _2875 = mix(_2858, _2841, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _2875 = mix(_2858, _2841, vec4(_2544.w));
                                    }
                                    else
                                    {
                                        _2875 = _2544;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2544 = vec4(_2792.xyz, _2875.w);
    }
    if (STAGES > 2)
    {
        int _2938 = S2_COLOR_ARG1 & 15;
        vec4 _2935;
        if (_2938 == 0)
        {
            _2935 = _1804;
        }
        else
        {
            if (_2938 == 2)
            {
                _2935 = _2439;
            }
            else
            {
                if (_2938 == 3)
                {
                    _2935 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2935 = _2544;
                }
            }
        }
        int _2955 = S2_COLOR_ARG2 & 15;
        vec4 _2952;
        if (_2955 == 0)
        {
            _2952 = _1804;
        }
        else
        {
            if (_2955 == 2)
            {
                _2952 = _2439;
            }
            else
            {
                if (_2955 == 3)
                {
                    _2952 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2952 = _2544;
                }
            }
        }
        vec4 _2969;
        if (S2_COLOR_OP == 2)
        {
            _2969 = _2935;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _2969 = _2952;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _2969 = _2935 * _2952;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _2969 = (_2935 * _2952) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _2969 = _2935 + _2952;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _2969 = mix(_2952, _2935, vec4(_2439.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _2969 = mix(_2952, _2935, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _2969 = mix(_2952, _2935, vec4(_2544.w));
                                    }
                                    else
                                    {
                                        _2969 = _2544;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _3021 = S2_ALPHA_ARG1 & 15;
        vec4 _3018;
        if (_3021 == 0)
        {
            _3018 = _1804;
        }
        else
        {
            if (_3021 == 2)
            {
                _3018 = _2439;
            }
            else
            {
                if (_3021 == 3)
                {
                    _3018 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3018 = _2544;
                }
            }
        }
        int _3038 = S2_ALPHA_ARG2 & 15;
        vec4 _3035;
        if (_3038 == 0)
        {
            _3035 = _1804;
        }
        else
        {
            if (_3038 == 2)
            {
                _3035 = _2439;
            }
            else
            {
                if (_3038 == 3)
                {
                    _3035 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3035 = _2544;
                }
            }
        }
        vec4 _3052;
        if (S2_ALPHA_OP == 2)
        {
            _3052 = _3018;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _3052 = _3035;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _3052 = _3018 * _3035;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _3052 = (_3018 * _3035) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _3052 = _3018 + _3035;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _3052 = mix(_3035, _3018, vec4(_2439.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _3052 = mix(_3035, _3018, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _3052 = mix(_3035, _3018, vec4(_2544.w));
                                    }
                                    else
                                    {
                                        _3052 = _2544;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2544 = vec4(_2969.xyz, _3052.w);
    }
    if (STAGES > 3)
    {
        int _3115 = S3_COLOR_ARG1 & 15;
        vec4 _3112;
        if (_3115 == 0)
        {
            _3112 = _1804;
        }
        else
        {
            if (_3115 == 2)
            {
                _3112 = _2517;
            }
            else
            {
                if (_3115 == 3)
                {
                    _3112 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3112 = _2544;
                }
            }
        }
        int _3132 = S3_COLOR_ARG2 & 15;
        vec4 _3129;
        if (_3132 == 0)
        {
            _3129 = _1804;
        }
        else
        {
            if (_3132 == 2)
            {
                _3129 = _2517;
            }
            else
            {
                if (_3132 == 3)
                {
                    _3129 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3129 = _2544;
                }
            }
        }
        vec4 _3146;
        if (S3_COLOR_OP == 2)
        {
            _3146 = _3112;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _3146 = _3129;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _3146 = _3112 * _3129;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _3146 = (_3112 * _3129) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _3146 = _3112 + _3129;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _3146 = mix(_3129, _3112, vec4(_2517.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _3146 = mix(_3129, _3112, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _3146 = mix(_3129, _3112, vec4(_2544.w));
                                    }
                                    else
                                    {
                                        _3146 = _2544;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _3198 = S3_ALPHA_ARG1 & 15;
        vec4 _3195;
        if (_3198 == 0)
        {
            _3195 = _1804;
        }
        else
        {
            if (_3198 == 2)
            {
                _3195 = _2517;
            }
            else
            {
                if (_3198 == 3)
                {
                    _3195 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3195 = _2544;
                }
            }
        }
        int _3215 = S3_ALPHA_ARG2 & 15;
        vec4 _3212;
        if (_3215 == 0)
        {
            _3212 = _1804;
        }
        else
        {
            if (_3215 == 2)
            {
                _3212 = _2517;
            }
            else
            {
                if (_3215 == 3)
                {
                    _3212 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3212 = _2544;
                }
            }
        }
        vec4 _3229;
        if (S3_ALPHA_OP == 2)
        {
            _3229 = _3195;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _3229 = _3212;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _3229 = _3195 * _3212;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _3229 = (_3195 * _3212) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _3229 = _3195 + _3212;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _3229 = mix(_3212, _3195, vec4(_2517.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _3229 = mix(_3212, _3195, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _3229 = mix(_3212, _3195, vec4(_2544.w));
                                    }
                                    else
                                    {
                                        _3229 = _2544;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2544 = vec4(_3146.xyz, _3229.w);
    }
    vec4 _5895 = _2544;
    vec4 _5896 = _2544;
    vec4 _5897 = _2544;
    if (lit)
    {
        vec4 _1984 = vec4(0.0, 0.0, 0.0, _1786.w);
        vec4 _3278;
        if (STAGES > 0)
        {
            int _3318 = S0_COLOR_ARG1 & 15;
            vec4 _3315;
            if (_3318 == 0)
            {
                _3315 = _1984;
            }
            else
            {
                if (_3318 == 2)
                {
                    _3315 = _2283;
                }
                else
                {
                    if (_3318 == 3)
                    {
                        _3315 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3315 = _1984;
                    }
                }
            }
            int _3335 = S0_COLOR_ARG2 & 15;
            vec4 _3332;
            if (_3335 == 0)
            {
                _3332 = _1984;
            }
            else
            {
                if (_3335 == 2)
                {
                    _3332 = _2283;
                }
                else
                {
                    if (_3335 == 3)
                    {
                        _3332 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3332 = _1984;
                    }
                }
            }
            vec4 _3349;
            if (S0_COLOR_OP == 2)
            {
                _3349 = _3315;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _3349 = _3332;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _3349 = _3315 * _3332;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _3349 = (_3315 * _3332) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _3349 = _3315 + _3332;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _3349 = mix(_3332, _3315, vec4(_2283.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _3349 = mix(_3332, _3315, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _3349 = mix(_3332, _3315, vec4(_1786.w));
                                        }
                                        else
                                        {
                                            _3349 = _1984;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3401 = S0_ALPHA_ARG1 & 15;
            vec4 _3398;
            if (_3401 == 0)
            {
                _3398 = _1984;
            }
            else
            {
                if (_3401 == 2)
                {
                    _3398 = _2283;
                }
                else
                {
                    if (_3401 == 3)
                    {
                        _3398 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3398 = _1984;
                    }
                }
            }
            int _3418 = S0_ALPHA_ARG2 & 15;
            vec4 _3415;
            if (_3418 == 0)
            {
                _3415 = _1984;
            }
            else
            {
                if (_3418 == 2)
                {
                    _3415 = _2283;
                }
                else
                {
                    if (_3418 == 3)
                    {
                        _3415 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3415 = _1984;
                    }
                }
            }
            vec4 _3432;
            if (S0_ALPHA_OP == 2)
            {
                _3432 = _3398;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _3432 = _3415;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _3432 = _3398 * _3415;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _3432 = (_3398 * _3415) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _3432 = _3398 + _3415;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _3432 = mix(_3415, _3398, vec4(_2283.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _3432 = mix(_3415, _3398, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _3432 = mix(_3415, _3398, vec4(_1786.w));
                                        }
                                        else
                                        {
                                            _3432 = _1984;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3278 = vec4(_3349.xyz, _3432.w);
        }
        else
        {
            _3278 = _1984;
        }
        if (STAGES > 1)
        {
            int _3495 = S1_COLOR_ARG1 & 15;
            vec4 _3492;
            if (_3495 == 0)
            {
                _3492 = _1984;
            }
            else
            {
                if (_3495 == 2)
                {
                    _3492 = _2361;
                }
                else
                {
                    if (_3495 == 3)
                    {
                        _3492 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3492 = _3278;
                    }
                }
            }
            int _3512 = S1_COLOR_ARG2 & 15;
            vec4 _3509;
            if (_3512 == 0)
            {
                _3509 = _1984;
            }
            else
            {
                if (_3512 == 2)
                {
                    _3509 = _2361;
                }
                else
                {
                    if (_3512 == 3)
                    {
                        _3509 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3509 = _3278;
                    }
                }
            }
            vec4 _3526;
            if (S1_COLOR_OP == 2)
            {
                _3526 = _3492;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _3526 = _3509;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _3526 = _3492 * _3509;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _3526 = (_3492 * _3509) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _3526 = _3492 + _3509;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _3526 = mix(_3509, _3492, vec4(_2361.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _3526 = mix(_3509, _3492, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _3526 = mix(_3509, _3492, vec4(_3278.w));
                                        }
                                        else
                                        {
                                            _3526 = _3278;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3578 = S1_ALPHA_ARG1 & 15;
            vec4 _3575;
            if (_3578 == 0)
            {
                _3575 = _1984;
            }
            else
            {
                if (_3578 == 2)
                {
                    _3575 = _2361;
                }
                else
                {
                    if (_3578 == 3)
                    {
                        _3575 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3575 = _3278;
                    }
                }
            }
            int _3595 = S1_ALPHA_ARG2 & 15;
            vec4 _3592;
            if (_3595 == 0)
            {
                _3592 = _1984;
            }
            else
            {
                if (_3595 == 2)
                {
                    _3592 = _2361;
                }
                else
                {
                    if (_3595 == 3)
                    {
                        _3592 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3592 = _3278;
                    }
                }
            }
            vec4 _3609;
            if (S1_ALPHA_OP == 2)
            {
                _3609 = _3575;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _3609 = _3592;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _3609 = _3575 * _3592;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _3609 = (_3575 * _3592) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _3609 = _3575 + _3592;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _3609 = mix(_3592, _3575, vec4(_2361.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _3609 = mix(_3592, _3575, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _3609 = mix(_3592, _3575, vec4(_3278.w));
                                        }
                                        else
                                        {
                                            _3609 = _3278;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3278 = vec4(_3526.xyz, _3609.w);
        }
        if (STAGES > 2)
        {
            int _3672 = S2_COLOR_ARG1 & 15;
            vec4 _3669;
            if (_3672 == 0)
            {
                _3669 = _1984;
            }
            else
            {
                if (_3672 == 2)
                {
                    _3669 = _2439;
                }
                else
                {
                    if (_3672 == 3)
                    {
                        _3669 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3669 = _3278;
                    }
                }
            }
            int _3689 = S2_COLOR_ARG2 & 15;
            vec4 _3686;
            if (_3689 == 0)
            {
                _3686 = _1984;
            }
            else
            {
                if (_3689 == 2)
                {
                    _3686 = _2439;
                }
                else
                {
                    if (_3689 == 3)
                    {
                        _3686 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3686 = _3278;
                    }
                }
            }
            vec4 _3703;
            if (S2_COLOR_OP == 2)
            {
                _3703 = _3669;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _3703 = _3686;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _3703 = _3669 * _3686;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _3703 = (_3669 * _3686) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _3703 = _3669 + _3686;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _3703 = mix(_3686, _3669, vec4(_2439.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _3703 = mix(_3686, _3669, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _3703 = mix(_3686, _3669, vec4(_3278.w));
                                        }
                                        else
                                        {
                                            _3703 = _3278;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3755 = S2_ALPHA_ARG1 & 15;
            vec4 _3752;
            if (_3755 == 0)
            {
                _3752 = _1984;
            }
            else
            {
                if (_3755 == 2)
                {
                    _3752 = _2439;
                }
                else
                {
                    if (_3755 == 3)
                    {
                        _3752 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3752 = _3278;
                    }
                }
            }
            int _3772 = S2_ALPHA_ARG2 & 15;
            vec4 _3769;
            if (_3772 == 0)
            {
                _3769 = _1984;
            }
            else
            {
                if (_3772 == 2)
                {
                    _3769 = _2439;
                }
                else
                {
                    if (_3772 == 3)
                    {
                        _3769 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3769 = _3278;
                    }
                }
            }
            vec4 _3786;
            if (S2_ALPHA_OP == 2)
            {
                _3786 = _3752;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _3786 = _3769;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _3786 = _3752 * _3769;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _3786 = (_3752 * _3769) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _3786 = _3752 + _3769;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _3786 = mix(_3769, _3752, vec4(_2439.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _3786 = mix(_3769, _3752, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _3786 = mix(_3769, _3752, vec4(_3278.w));
                                        }
                                        else
                                        {
                                            _3786 = _3278;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3278 = vec4(_3703.xyz, _3786.w);
        }
        if (STAGES > 3)
        {
            int _3849 = S3_COLOR_ARG1 & 15;
            vec4 _3846;
            if (_3849 == 0)
            {
                _3846 = _1984;
            }
            else
            {
                if (_3849 == 2)
                {
                    _3846 = _2517;
                }
                else
                {
                    if (_3849 == 3)
                    {
                        _3846 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3846 = _3278;
                    }
                }
            }
            int _3866 = S3_COLOR_ARG2 & 15;
            vec4 _3863;
            if (_3866 == 0)
            {
                _3863 = _1984;
            }
            else
            {
                if (_3866 == 2)
                {
                    _3863 = _2517;
                }
                else
                {
                    if (_3866 == 3)
                    {
                        _3863 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3863 = _3278;
                    }
                }
            }
            vec4 _3880;
            if (S3_COLOR_OP == 2)
            {
                _3880 = _3846;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _3880 = _3863;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _3880 = _3846 * _3863;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _3880 = (_3846 * _3863) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _3880 = _3846 + _3863;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _3880 = mix(_3863, _3846, vec4(_2517.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _3880 = mix(_3863, _3846, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _3880 = mix(_3863, _3846, vec4(_3278.w));
                                        }
                                        else
                                        {
                                            _3880 = _3278;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3932 = S3_ALPHA_ARG1 & 15;
            vec4 _3929;
            if (_3932 == 0)
            {
                _3929 = _1984;
            }
            else
            {
                if (_3932 == 2)
                {
                    _3929 = _2517;
                }
                else
                {
                    if (_3932 == 3)
                    {
                        _3929 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3929 = _3278;
                    }
                }
            }
            int _3949 = S3_ALPHA_ARG2 & 15;
            vec4 _3946;
            if (_3949 == 0)
            {
                _3946 = _1984;
            }
            else
            {
                if (_3949 == 2)
                {
                    _3946 = _2517;
                }
                else
                {
                    if (_3949 == 3)
                    {
                        _3946 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3946 = _3278;
                    }
                }
            }
            vec4 _3963;
            if (S3_ALPHA_OP == 2)
            {
                _3963 = _3929;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _3963 = _3946;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _3963 = _3929 * _3946;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _3963 = (_3929 * _3946) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _3963 = _3929 + _3946;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _3963 = mix(_3946, _3929, vec4(_2517.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _3963 = mix(_3946, _3929, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _3963 = mix(_3946, _3929, vec4(_3278.w));
                                        }
                                        else
                                        {
                                            _3963 = _3278;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3278 = vec4(_3880.xyz, _3963.w);
        }
        _5896 = _3278;
        vec4 _4013;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _4013 = vec4(clamp(_1786.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _1786.w);
                break;
            }
            _4013 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _1786.w);
            break;
        } while(false);
        vec4 _4057;
        if (STAGES > 0)
        {
            int _4097 = S0_COLOR_ARG1 & 15;
            vec4 _4094;
            if (_4097 == 0)
            {
                _4094 = _4013;
            }
            else
            {
                if (_4097 == 2)
                {
                    _4094 = _2283;
                }
                else
                {
                    if (_4097 == 3)
                    {
                        _4094 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4094 = _4013;
                    }
                }
            }
            int _4114 = S0_COLOR_ARG2 & 15;
            vec4 _4111;
            if (_4114 == 0)
            {
                _4111 = _4013;
            }
            else
            {
                if (_4114 == 2)
                {
                    _4111 = _2283;
                }
                else
                {
                    if (_4114 == 3)
                    {
                        _4111 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4111 = _4013;
                    }
                }
            }
            vec4 _4128;
            if (S0_COLOR_OP == 2)
            {
                _4128 = _4094;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _4128 = _4111;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _4128 = _4094 * _4111;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _4128 = (_4094 * _4111) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _4128 = _4094 + _4111;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _4128 = mix(_4111, _4094, vec4(_2283.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _4128 = mix(_4111, _4094, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _4128 = mix(_4111, _4094, vec4(_4013.w));
                                        }
                                        else
                                        {
                                            _4128 = _4013;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4180 = S0_ALPHA_ARG1 & 15;
            vec4 _4177;
            if (_4180 == 0)
            {
                _4177 = _4013;
            }
            else
            {
                if (_4180 == 2)
                {
                    _4177 = _2283;
                }
                else
                {
                    if (_4180 == 3)
                    {
                        _4177 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4177 = _4013;
                    }
                }
            }
            int _4197 = S0_ALPHA_ARG2 & 15;
            vec4 _4194;
            if (_4197 == 0)
            {
                _4194 = _4013;
            }
            else
            {
                if (_4197 == 2)
                {
                    _4194 = _2283;
                }
                else
                {
                    if (_4197 == 3)
                    {
                        _4194 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4194 = _4013;
                    }
                }
            }
            vec4 _4211;
            if (S0_ALPHA_OP == 2)
            {
                _4211 = _4177;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _4211 = _4194;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _4211 = _4177 * _4194;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _4211 = (_4177 * _4194) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _4211 = _4177 + _4194;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _4211 = mix(_4194, _4177, vec4(_2283.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _4211 = mix(_4194, _4177, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _4211 = mix(_4194, _4177, vec4(_4013.w));
                                        }
                                        else
                                        {
                                            _4211 = _4013;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4057 = vec4(_4128.xyz, _4211.w);
        }
        else
        {
            _4057 = _4013;
        }
        if (STAGES > 1)
        {
            int _4274 = S1_COLOR_ARG1 & 15;
            vec4 _4271;
            if (_4274 == 0)
            {
                _4271 = _4013;
            }
            else
            {
                if (_4274 == 2)
                {
                    _4271 = _2361;
                }
                else
                {
                    if (_4274 == 3)
                    {
                        _4271 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4271 = _4057;
                    }
                }
            }
            int _4291 = S1_COLOR_ARG2 & 15;
            vec4 _4288;
            if (_4291 == 0)
            {
                _4288 = _4013;
            }
            else
            {
                if (_4291 == 2)
                {
                    _4288 = _2361;
                }
                else
                {
                    if (_4291 == 3)
                    {
                        _4288 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4288 = _4057;
                    }
                }
            }
            vec4 _4305;
            if (S1_COLOR_OP == 2)
            {
                _4305 = _4271;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _4305 = _4288;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _4305 = _4271 * _4288;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _4305 = (_4271 * _4288) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _4305 = _4271 + _4288;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _4305 = mix(_4288, _4271, vec4(_2361.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _4305 = mix(_4288, _4271, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _4305 = mix(_4288, _4271, vec4(_4057.w));
                                        }
                                        else
                                        {
                                            _4305 = _4057;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4357 = S1_ALPHA_ARG1 & 15;
            vec4 _4354;
            if (_4357 == 0)
            {
                _4354 = _4013;
            }
            else
            {
                if (_4357 == 2)
                {
                    _4354 = _2361;
                }
                else
                {
                    if (_4357 == 3)
                    {
                        _4354 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4354 = _4057;
                    }
                }
            }
            int _4374 = S1_ALPHA_ARG2 & 15;
            vec4 _4371;
            if (_4374 == 0)
            {
                _4371 = _4013;
            }
            else
            {
                if (_4374 == 2)
                {
                    _4371 = _2361;
                }
                else
                {
                    if (_4374 == 3)
                    {
                        _4371 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4371 = _4057;
                    }
                }
            }
            vec4 _4388;
            if (S1_ALPHA_OP == 2)
            {
                _4388 = _4354;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _4388 = _4371;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _4388 = _4354 * _4371;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _4388 = (_4354 * _4371) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _4388 = _4354 + _4371;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _4388 = mix(_4371, _4354, vec4(_2361.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _4388 = mix(_4371, _4354, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _4388 = mix(_4371, _4354, vec4(_4057.w));
                                        }
                                        else
                                        {
                                            _4388 = _4057;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4057 = vec4(_4305.xyz, _4388.w);
        }
        if (STAGES > 2)
        {
            int _4451 = S2_COLOR_ARG1 & 15;
            vec4 _4448;
            if (_4451 == 0)
            {
                _4448 = _4013;
            }
            else
            {
                if (_4451 == 2)
                {
                    _4448 = _2439;
                }
                else
                {
                    if (_4451 == 3)
                    {
                        _4448 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4448 = _4057;
                    }
                }
            }
            int _4468 = S2_COLOR_ARG2 & 15;
            vec4 _4465;
            if (_4468 == 0)
            {
                _4465 = _4013;
            }
            else
            {
                if (_4468 == 2)
                {
                    _4465 = _2439;
                }
                else
                {
                    if (_4468 == 3)
                    {
                        _4465 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4465 = _4057;
                    }
                }
            }
            vec4 _4482;
            if (S2_COLOR_OP == 2)
            {
                _4482 = _4448;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _4482 = _4465;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _4482 = _4448 * _4465;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _4482 = (_4448 * _4465) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _4482 = _4448 + _4465;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _4482 = mix(_4465, _4448, vec4(_2439.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _4482 = mix(_4465, _4448, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _4482 = mix(_4465, _4448, vec4(_4057.w));
                                        }
                                        else
                                        {
                                            _4482 = _4057;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4534 = S2_ALPHA_ARG1 & 15;
            vec4 _4531;
            if (_4534 == 0)
            {
                _4531 = _4013;
            }
            else
            {
                if (_4534 == 2)
                {
                    _4531 = _2439;
                }
                else
                {
                    if (_4534 == 3)
                    {
                        _4531 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4531 = _4057;
                    }
                }
            }
            int _4551 = S2_ALPHA_ARG2 & 15;
            vec4 _4548;
            if (_4551 == 0)
            {
                _4548 = _4013;
            }
            else
            {
                if (_4551 == 2)
                {
                    _4548 = _2439;
                }
                else
                {
                    if (_4551 == 3)
                    {
                        _4548 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4548 = _4057;
                    }
                }
            }
            vec4 _4565;
            if (S2_ALPHA_OP == 2)
            {
                _4565 = _4531;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _4565 = _4548;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _4565 = _4531 * _4548;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _4565 = (_4531 * _4548) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _4565 = _4531 + _4548;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _4565 = mix(_4548, _4531, vec4(_2439.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _4565 = mix(_4548, _4531, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _4565 = mix(_4548, _4531, vec4(_4057.w));
                                        }
                                        else
                                        {
                                            _4565 = _4057;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4057 = vec4(_4482.xyz, _4565.w);
        }
        if (STAGES > 3)
        {
            int _4628 = S3_COLOR_ARG1 & 15;
            vec4 _4625;
            if (_4628 == 0)
            {
                _4625 = _4013;
            }
            else
            {
                if (_4628 == 2)
                {
                    _4625 = _2517;
                }
                else
                {
                    if (_4628 == 3)
                    {
                        _4625 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4625 = _4057;
                    }
                }
            }
            int _4645 = S3_COLOR_ARG2 & 15;
            vec4 _4642;
            if (_4645 == 0)
            {
                _4642 = _4013;
            }
            else
            {
                if (_4645 == 2)
                {
                    _4642 = _2517;
                }
                else
                {
                    if (_4645 == 3)
                    {
                        _4642 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4642 = _4057;
                    }
                }
            }
            vec4 _4659;
            if (S3_COLOR_OP == 2)
            {
                _4659 = _4625;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _4659 = _4642;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _4659 = _4625 * _4642;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _4659 = (_4625 * _4642) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _4659 = _4625 + _4642;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _4659 = mix(_4642, _4625, vec4(_2517.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _4659 = mix(_4642, _4625, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _4659 = mix(_4642, _4625, vec4(_4057.w));
                                        }
                                        else
                                        {
                                            _4659 = _4057;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4711 = S3_ALPHA_ARG1 & 15;
            vec4 _4708;
            if (_4711 == 0)
            {
                _4708 = _4013;
            }
            else
            {
                if (_4711 == 2)
                {
                    _4708 = _2517;
                }
                else
                {
                    if (_4711 == 3)
                    {
                        _4708 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4708 = _4057;
                    }
                }
            }
            int _4728 = S3_ALPHA_ARG2 & 15;
            vec4 _4725;
            if (_4728 == 0)
            {
                _4725 = _4013;
            }
            else
            {
                if (_4728 == 2)
                {
                    _4725 = _2517;
                }
                else
                {
                    if (_4728 == 3)
                    {
                        _4725 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4725 = _4057;
                    }
                }
            }
            vec4 _4742;
            if (S3_ALPHA_OP == 2)
            {
                _4742 = _4708;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _4742 = _4725;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _4742 = _4708 * _4725;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _4742 = (_4708 * _4725) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _4742 = _4708 + _4725;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _4742 = mix(_4725, _4708, vec4(_2517.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _4742 = mix(_4725, _4708, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _4742 = mix(_4725, _4708, vec4(_4057.w));
                                        }
                                        else
                                        {
                                            _4742 = _4057;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4057 = vec4(_4659.xyz, _4742.w);
        }
        _5897 = _4057;
    }
    if (ALPHA_TEST != 0)
    {
        if (_5895.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _5902 = _5895;
    vec4 _5903 = _5896;
    vec4 _5904 = _5897;
    vec3 _4791;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        float _4852 = length(vNormal.xyz);
        vec3 _4849;
        if (_4852 > 9.9999999747524270787835121154785e-07)
        {
            _4849 = vNormal.xyz / vec3(_4852);
        }
        else
        {
            _4849 = vec3(0.0, 0.0, -1.0);
        }
        _4791 = _4849;
    }
    else
    {
        vec3 _4845 = dFdx(vView.xyz);
        vec3 _4848 = dFdy(vView.xyz);
        vec3 _4820 = normalize(cross(_4845, _4848));
        vec3 _4814;
        if (dot(_4820, vView.xyz) > 0.0)
        {
            _4814 = -_4820;
        }
        else
        {
            _4814 = _4820;
        }
        float _4827 = length(vNormal.xyz);
        if (_4827 > 9.9999999747524270787835121154785e-07)
        {
            _4814 = vNormal.xyz / vec3(_4827);
        }
        else
        {
            _4814 = vec3(0.0, 0.0, -1.0);
        }
        if (dot(_4814, _4814) < (-0.89999997615814208984375))
        {
            _4814 = -_4814;
        }
        _4791 = _4814;
    }
    vec3 _4861;
    if (lit)
    {
        vec3 _4985 = clamp(_5902.xyz, vec3(0.0), vec3(1.0));
        vec3 _4991 = abs(_4985);
        vec3 _4993 = _4991 * vec3(0.077399380505084991455078125);
        vec3 _4998 = pow((_4991 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _4986;
        if (_4991.x <= 0.040449999272823333740234375)
        {
            _4986 = _4993.x;
        }
        else
        {
            _4986 = _4998.x;
        }
        float _4987;
        if (_4991.y <= 0.040449999272823333740234375)
        {
            _4987 = _4993.y;
        }
        else
        {
            _4987 = _4998.y;
        }
        float _4988;
        if (_4991.z <= 0.040449999272823333740234375)
        {
            _4988 = _4993.z;
        }
        else
        {
            _4988 = _4998.z;
        }
        vec3 _5030 = clamp(_5903.xyz, vec3(0.0), vec3(1.0));
        vec3 _5036 = abs(_5030);
        vec3 _5038 = _5036 * vec3(0.077399380505084991455078125);
        vec3 _5043 = pow((_5036 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _5031;
        if (_5036.x <= 0.040449999272823333740234375)
        {
            _5031 = _5038.x;
        }
        else
        {
            _5031 = _5043.x;
        }
        float _5032;
        if (_5036.y <= 0.040449999272823333740234375)
        {
            _5032 = _5038.y;
        }
        else
        {
            _5032 = _5043.y;
        }
        float _5033;
        if (_5036.z <= 0.040449999272823333740234375)
        {
            _5033 = _5038.z;
        }
        else
        {
            _5033 = _5043.z;
        }
        _4861 = max((vec3(ivec3(sign(_4985))) * vec3(_4986, _4987, _4988)) - (vec3(ivec3(sign(_5030))) * vec3(_5031, _5032, _5033)), vec3(0.0));
    }
    else
    {
        _4861 = vec3(0.0);
    }
    bool _5079 = (SceneObject_1.gObjectFlags.x & 64) != 0;
    bool _4862;
    if (lit)
    {
        _4862 = (SceneObject_1.gObjectFlags.x & 4) != 0;
    }
    else
    {
        _4862 = false;
    }
    float _4863;
    if (_4862)
    {
        _4863 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
    }
    else
    {
        _4863 = 0.0;
    }
    vec3 _4864;
    float _4865;
    if (_5079)
    {
        vec3 _5087 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        vec3 _5124 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        vec3 _5128 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        vec3 _5132 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        vec3 _5133 = cross(_5128, _5132);
        vec2 _4907 = (vec3(dot(_5087, _5133), dot(_5087, cross(_5132, _5124)), _5938) / vec3(dot(_5124, _5133))).xy;
        float _5228;
        do
        {
            if (ScenePuddles_1.gPuddleShape.y >= 1.0)
            {
                _5228 = 0.0;
                break;
            }
            vec2 _5239 = _4907 * ScenePuddles_1.gPuddleShape.x;
            float _5240 = _5239.x;
            float _5242 = _5239.y;
            vec2 _5251 = (vec2((_5240 * 0.800000011920928955078125) - (_5242 * 0.60000002384185791015625), (_5240 * 0.60000002384185791015625) + (_5242 * 0.800000011920928955078125)) * 2.730000019073486328125) + vec2(17.299999237060546875);
            vec2 _5267 = floor(_5239);
            vec2 _5268 = _5239 - _5267;
            vec2 _5273 = (_5268 * _5268) * (vec2(3.0) - (_5268 * 2.0));
            vec3 _5292 = fract(vec3(_5267.xyx) * 0.103100001811981201171875);
            vec3 _5298 = _5292 + vec3(dot(_5292, _5292.yzx + vec3(33.3300018310546875)));
            vec3 _5311 = fract(vec3((_5267 + vec2(1.0, 0.0)).xyx) * 0.103100001811981201171875);
            vec3 _5317 = _5311 + vec3(dot(_5311, _5311.yzx + vec3(33.3300018310546875)));
            vec3 _5330 = fract(vec3((_5267 + vec2(0.0, 1.0)).xyx) * 0.103100001811981201171875);
            vec3 _5336 = _5330 + vec3(dot(_5330, _5330.yzx + vec3(33.3300018310546875)));
            vec3 _5349 = fract(vec3((_5267 + vec2(1.0)).xyx) * 0.103100001811981201171875);
            vec3 _5355 = _5349 + vec3(dot(_5349, _5349.yzx + vec3(33.3300018310546875)));
            float _5281 = _5273.x;
            vec2 _5364 = floor(_5251);
            vec2 _5365 = _5251 - _5364;
            vec2 _5370 = (_5365 * _5365) * (vec2(3.0) - (_5365 * 2.0));
            vec3 _5389 = fract(vec3(_5364.xyx) * 0.103100001811981201171875);
            vec3 _5395 = _5389 + vec3(dot(_5389, _5389.yzx + vec3(33.3300018310546875)));
            vec3 _5408 = fract(vec3((_5364 + vec2(1.0, 0.0)).xyx) * 0.103100001811981201171875);
            vec3 _5414 = _5408 + vec3(dot(_5408, _5408.yzx + vec3(33.3300018310546875)));
            vec3 _5427 = fract(vec3((_5364 + vec2(0.0, 1.0)).xyx) * 0.103100001811981201171875);
            vec3 _5433 = _5427 + vec3(dot(_5427, _5427.yzx + vec3(33.3300018310546875)));
            vec3 _5446 = fract(vec3((_5364 + vec2(1.0)).xyx) * 0.103100001811981201171875);
            vec3 _5452 = _5446 + vec3(dot(_5446, _5446.yzx + vec3(33.3300018310546875)));
            float _5378 = _5370.x;
            float _5257 = mix(mix(mix(fract((_5298.x + _5298.y) * _5298.z), fract((_5317.x + _5317.y) * _5317.z), _5281), mix(fract((_5336.x + _5336.y) * _5336.z), fract((_5355.x + _5355.y) * _5355.z), _5281), _5273.y), mix(mix(fract((_5395.x + _5395.y) * _5395.z), fract((_5414.x + _5414.y) * _5414.z), _5378), mix(fract((_5433.x + _5433.y) * _5433.z), fract((_5452.x + _5452.y) * _5452.z), _5378), _5370.y), 0.3499999940395355224609375) - ScenePuddles_1.gPuddleShape.y;
            _5228 = clamp(_5257 * ScenePuddles_1.gPuddleShape.z, 0.0, 1.0);
            break;
        } while(false);
        vec3 _4913 = _4861;
        vec3 _5460;
        do
        {
            bool _5461;
            if (ScenePuddles_1.gPuddleRipple.x <= 0.0)
            {
                _5461 = true;
            }
            else
            {
                _5461 = _5228 <= 0.0;
            }
            if (_5461)
            {
                _5460 = _4791;
                break;
            }
            vec2 _5477 = _4907 * ScenePuddles_1.gPuddleRipple.y;
            vec2 _5503;
            do
            {
                vec2 _5508 = floor(_5477);
                vec3 _5562 = fract(vec3(_5508.xyx) * 0.103100001811981201171875);
                vec3 _5568 = _5562 + vec3(dot(_5562, _5562.yzx + vec3(33.3300018310546875)));
                float _5574 = fract((_5568.x + _5568.y) * _5568.z);
                vec3 _5581 = fract(vec3(_5508.yxy) * 0.103100001811981201171875);
                vec3 _5587 = _5581 + vec3(dot(_5581, _5581.yzx + vec3(33.3300018310546875)));
                float _5593 = fract((_5587.x + _5587.y) * _5587.z);
                float _5527 = fract(((SceneFrame_1.gFrameTime.x * ScenePuddles_1.gPuddleRipple.z) + _5574) + _5593);
                vec2 _5528 = (_5477 - _5508) - (vec2(0.300000011920928955078125) + (vec2(_5574, _5593) * 0.39999997615814208984375));
                float _5529 = length(_5528);
                float _5531 = _5529 - (_5527 * 0.300000011920928955078125);
                bool _5504;
                if (abs(_5531 * 16.666667938232421875) >= 1.0)
                {
                    _5504 = true;
                }
                else
                {
                    _5504 = _5529 < 9.9999999747524270787835121154785e-07;
                }
                if (_5504)
                {
                    _5503 = vec2(0.0);
                    break;
                }
                float _5541 = 1.0 - _5527;
                _5503 = (_5528 / vec2(_5529)) * (((_5541 * _5541) * 0.5) * (cos(_5531 * 52.359882354736328125) + cos(_5531 * 104.71976470947265625)));
                break;
            } while(false);
            vec2 _5483 = _5477 + vec2(0.5);
            vec2 _5595;
            do
            {
                vec2 _5600 = floor(_5483);
                vec3 _5654 = fract(vec3((_5600 + vec2(41.0)).xyx) * 0.103100001811981201171875);
                vec3 _5660 = _5654 + vec3(dot(_5654, _5654.yzx + vec3(33.3300018310546875)));
                float _5666 = fract((_5660.x + _5660.y) * _5660.z);
                vec3 _5673 = fract(vec3((_5600.yx - vec2(41.0)).xyx) * 0.103100001811981201171875);
                vec3 _5679 = _5673 + vec3(dot(_5673, _5673.yzx + vec3(33.3300018310546875)));
                float _5685 = fract((_5679.x + _5679.y) * _5679.z);
                float _5619 = fract((((SceneFrame_1.gFrameTime.x + 0.37000000476837158203125) * ScenePuddles_1.gPuddleRipple.z) + _5666) + _5685);
                vec2 _5620 = (_5483 - _5600) - (vec2(0.300000011920928955078125) + (vec2(_5666, _5685) * 0.39999997615814208984375));
                float _5621 = length(_5620);
                float _5623 = _5621 - (_5619 * 0.300000011920928955078125);
                bool _5596;
                if (abs(_5623 * 16.666667938232421875) >= 1.0)
                {
                    _5596 = true;
                }
                else
                {
                    _5596 = _5621 < 9.9999999747524270787835121154785e-07;
                }
                if (_5596)
                {
                    _5595 = vec2(0.0);
                    break;
                }
                float _5633 = 1.0 - _5619;
                _5595 = (_5620 / vec2(_5621)) * (((_5633 * _5633) * 0.5) * (cos(_5623 * 52.359882354736328125) + cos(_5623 * 104.71976470947265625)));
                break;
            } while(false);
            _5460 = normalize(_4791 - (vec4((_5503 + _5595) * (ScenePuddles_1.gPuddleRipple.x * _5228), 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz);
            break;
        } while(false);
        _4861 = _5460;
        _4865 = _5228;
        _4864 = _4913 * mix(1.0, ScenePuddles_1.gPuddleShape.w, _5228);
    }
    else
    {
        vec3 _4902 = _4861;
        _4861 = _4791;
        _4865 = clamp(log2(max(SceneMaterial_1.gMatParams.x, 1.0)) * 0.125, 0.0, 1.0);
        _4864 = _4902;
    }
    if (_5079)
    {
        _4863 = clamp(SceneMaterial_1.gTextureFactor.w, 0.0, 1.0);
    }
    vec4 _5873 = vec4(_4864, _4863);
    int _4866;
    if (lit)
    {
        if ((SceneObject_1.gObjectFlags.x & 16) != 0)
        {
            _4866 = 3;
        }
        else
        {
            _4866 = 1;
        }
    }
    else
    {
        _4866 = 0;
    }
    vec3 _5735 = _4861 / vec3((abs(_4861.x) + abs(_4861.y)) + abs(_4861.z));
    vec2 _5721;
    if (_5735.z < 0.0)
    {
        float _5722;
        if (_5735.x >= 0.0)
        {
            _5722 = 1.0;
        }
        else
        {
            _5722 = -1.0;
        }
        float _5723;
        if (_5735.y >= 0.0)
        {
            _5723 = 1.0;
        }
        else
        {
            _5723 = -1.0;
        }
        _5721 = (vec2(1.0) - abs(_5735.yx)) * vec2(_5722, _5723);
    }
    else
    {
        _5721 = _5735.xy;
    }
    if (lit)
    {
        int _4945 = _4866;
        if (_5079)
        {
            _4866 = 1024;
        }
        else
        {
            _4866 = 0;
        }
        _4863 = float((_4945 + (((SceneObject_1.gObjectFlags.x >> 8) & 255) << 2)) + _4866);
    }
    else
    {
        _4863 = 0.0;
    }
    vec4 _5874 = vec4((_5721 * 0.5) + vec2(0.5), _4865, _4863);
    if (_5079)
    {
        vec3 _5779 = _4861.xzy / vec3((abs(_4861.x) + abs(_4861.y)) + abs(_4861.z));
        vec2 _5764;
        if (_5779.z < 0.0)
        {
            float _5765;
            if (_5779.x >= 0.0)
            {
                _5765 = 1.0;
            }
            else
            {
                _5765 = -1.0;
            }
            float _5766;
            if (_5779.y >= 0.0)
            {
                _5766 = 1.0;
            }
            else
            {
                _5766 = -1.0;
            }
            _5764 = (vec2(1.0) - abs(_5779.yx)) * vec2(_5765, _5766);
        }
        else
        {
            _5764 = _5779.xy;
        }
        vec4 _5932 = _5874;
        _5932.x = _5764.x;
        _5932.y = _5764.y;
        _5932.z = 2.0 + _4865;
        _5874 = _5932;
    }
    float _5805;
    if (vView.w != 0.0)
    {
        _5805 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
    }
    else
    {
        _5805 = 1.0;
    }
    vec4 _5875 = vec4(SceneEnvironment_1.gFogColor.xyz, _5805);
    vec3 _5830 = clamp(_5904.xyz, vec3(0.0), vec3(1.0));
    vec3 _5836 = abs(_5830);
    vec3 _5838 = _5836 * vec3(0.077399380505084991455078125);
    vec3 _5843 = pow((_5836 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _5831;
    if (_5836.x <= 0.040449999272823333740234375)
    {
        _5831 = _5838.x;
    }
    else
    {
        _5831 = _5843.x;
    }
    float _5832;
    if (_5836.y <= 0.040449999272823333740234375)
    {
        _5832 = _5838.y;
    }
    else
    {
        _5832 = _5843.y;
    }
    float _5833;
    if (_5836.z <= 0.040449999272823333740234375)
    {
        _5833 = _5838.z;
    }
    else
    {
        _5833 = _5843.z;
    }
    rhi_FragColor = _5873;
    rhi_FragColor1 = _5874;
    rhi_FragColor2 = _5875;
    rhi_FragColor3 = vec4(vec3(ivec3(sign(_5830))) * vec3(_5831, _5832, _5833), 1.0);
}

