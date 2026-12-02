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
float _6186;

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
    vec4 _1930;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        _1930 = vDiffuse;
    }
    else
    {
        _1930 = SceneMaterial_1.gMatDiffuse;
    }
    bool _1962 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    bool _1963 = STAGES > 0;
    vec4 _1948;
    if (_1963)
    {
        if (S0_TEX != 0)
        {
            vec2 _2174;
            if (S0_UV == 1)
            {
                _2174 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _2174 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _2174 = vUv3;
                    }
                    else
                    {
                        _2174 = vUv0;
                    }
                }
            }
            _1948 = texture(tex0, _2174);
        }
        else
        {
            _1948 = vec4(1.0);
        }
    }
    else
    {
        _1948 = vec4(1.0);
    }
    bool _1975 = STAGES > 1;
    vec4 _1949;
    vec2 _1950;
    if (_1975)
    {
        if (S1_TEX != 0)
        {
            vec2 _2194;
            if (S1_UV == 1)
            {
                _2194 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _2194 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _2194 = vUv3;
                    }
                    else
                    {
                        _2194 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _2214;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _2233 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _2236 = cos(_2233) * SceneMaterial_1.gStageBump.data[0].x;
                        float _2238 = sin(_2233) * SceneMaterial_1.gStageBump.data[0].x;
                        _2214 = vec4(_2236, _2238, -_2238, _2236);
                    }
                    else
                    {
                        _2214 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _2250 = ((_1948.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _2252 = _2250.x;
                    float _2255 = _2250.y;
                    _1950 = _2194 + vec2((_2214.x * _2252) + (_2214.z * _2255), (_2214.y * _2252) + (_2214.w * _2255));
                }
                else
                {
                    _1950 = _2194;
                }
            }
            else
            {
                _1950 = _2194;
            }
            _1949 = texture(tex1, _1950);
        }
        else
        {
            _1949 = vec4(1.0);
        }
    }
    else
    {
        _1949 = vec4(1.0);
    }
    bool _2000 = STAGES > 2;
    vec4 _1951;
    if (_2000)
    {
        if (S2_TEX != 0)
        {
            vec2 _2264;
            if (S2_UV == 1)
            {
                _2264 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _2264 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _2264 = vUv3;
                    }
                    else
                    {
                        _2264 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _2284;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _2303 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _2306 = cos(_2303) * SceneMaterial_1.gStageBump.data[1].x;
                        float _2308 = sin(_2303) * SceneMaterial_1.gStageBump.data[1].x;
                        _2284 = vec4(_2306, _2308, -_2308, _2306);
                    }
                    else
                    {
                        _2284 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _2320 = ((_1949.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _2322 = _2320.x;
                    float _2325 = _2320.y;
                    _1950 = _2264 + vec2((_2284.x * _2322) + (_2284.z * _2325), (_2284.y * _2322) + (_2284.w * _2325));
                }
                else
                {
                    _1950 = _2264;
                }
            }
            else
            {
                _1950 = _2264;
            }
            _1951 = texture(tex2, _1950);
        }
        else
        {
            _1951 = vec4(1.0);
        }
    }
    else
    {
        _1951 = vec4(1.0);
    }
    bool _2025 = STAGES > 3;
    vec4 _1952;
    if (_2025)
    {
        if (S3_TEX != 0)
        {
            vec2 _2334;
            if (S3_UV == 1)
            {
                _2334 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _2334 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _2334 = vUv3;
                    }
                    else
                    {
                        _2334 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _2354;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _2373 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _2376 = cos(_2373) * SceneMaterial_1.gStageBump.data[2].x;
                        float _2378 = sin(_2373) * SceneMaterial_1.gStageBump.data[2].x;
                        _2354 = vec4(_2376, _2378, -_2378, _2376);
                    }
                    else
                    {
                        _2354 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _2390 = ((_1951.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _2392 = _2390.x;
                    float _2395 = _2390.y;
                    _1950 = _2334 + vec2((_2354.x * _2392) + (_2354.z * _2395), (_2354.y * _2392) + (_2354.w * _2395));
                }
                else
                {
                    _1950 = _2334;
                }
            }
            else
            {
                _1950 = _2334;
            }
            _1952 = texture(tex3, _1950);
        }
        else
        {
            _1952 = vec4(1.0);
        }
    }
    else
    {
        _1952 = vec4(1.0);
    }
    if (_1963)
    {
        if (S0_TEX == 2)
        {
            if (_1948.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_1975)
    {
        if (S1_TEX == 2)
        {
            if (_1949.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_2000)
    {
        if (S2_TEX == 2)
        {
            if (_1951.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_2025)
    {
        if (S3_TEX == 2)
        {
            if (_1952.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _1953;
    if (_1962)
    {
        _1953 = S0_COLOR_OP != 22;
    }
    else
    {
        _1953 = false;
    }
    vec4 _2404;
    if (_1953)
    {
        vec3 _2453 = clamp(_1948.xyz, vec3(0.0), vec3(1.0));
        vec3 _2421 = _2453 * 12.9200000762939453125;
        vec3 _2425 = (pow(_2453, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2415;
        if (_2453.x <= 0.003130800090730190277099609375)
        {
            _2415 = _2421.x;
        }
        else
        {
            _2415 = _2425.x;
        }
        float _2416;
        if (_2453.y <= 0.003130800090730190277099609375)
        {
            _2416 = _2421.y;
        }
        else
        {
            _2416 = _2425.y;
        }
        float _2417;
        if (_2453.z <= 0.003130800090730190277099609375)
        {
            _2417 = _2421.z;
        }
        else
        {
            _2417 = _2425.z;
        }
        _2404 = vec4(vec3(_2415, _2416, _2417), _1948.w);
    }
    else
    {
        _2404 = _1948;
    }
    bool _2454;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2454 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _2454 = false;
    }
    vec4 _2455;
    if (_2454)
    {
        _2455 = vec4(0.0, 0.0, 0.0, _2404.w);
    }
    else
    {
        _2455 = _2404;
    }
    if (_1962)
    {
        _1953 = S1_COLOR_OP != 22;
    }
    else
    {
        _1953 = false;
    }
    vec4 _2482;
    if (_1953)
    {
        vec3 _2531 = clamp(_1949.xyz, vec3(0.0), vec3(1.0));
        vec3 _2499 = _2531 * 12.9200000762939453125;
        vec3 _2503 = (pow(_2531, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2493;
        if (_2531.x <= 0.003130800090730190277099609375)
        {
            _2493 = _2499.x;
        }
        else
        {
            _2493 = _2503.x;
        }
        float _2494;
        if (_2531.y <= 0.003130800090730190277099609375)
        {
            _2494 = _2499.y;
        }
        else
        {
            _2494 = _2503.y;
        }
        float _2495;
        if (_2531.z <= 0.003130800090730190277099609375)
        {
            _2495 = _2499.z;
        }
        else
        {
            _2495 = _2503.z;
        }
        _2482 = vec4(vec3(_2493, _2494, _2495), _1949.w);
    }
    else
    {
        _2482 = _1949;
    }
    bool _2532;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2532 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _2532 = false;
    }
    vec4 _2533;
    if (_2532)
    {
        _2533 = vec4(0.0, 0.0, 0.0, _2482.w);
    }
    else
    {
        _2533 = _2482;
    }
    if (_1962)
    {
        _1953 = S2_COLOR_OP != 22;
    }
    else
    {
        _1953 = false;
    }
    vec4 _2560;
    if (_1953)
    {
        vec3 _2609 = clamp(_1951.xyz, vec3(0.0), vec3(1.0));
        vec3 _2577 = _2609 * 12.9200000762939453125;
        vec3 _2581 = (pow(_2609, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2571;
        if (_2609.x <= 0.003130800090730190277099609375)
        {
            _2571 = _2577.x;
        }
        else
        {
            _2571 = _2581.x;
        }
        float _2572;
        if (_2609.y <= 0.003130800090730190277099609375)
        {
            _2572 = _2577.y;
        }
        else
        {
            _2572 = _2581.y;
        }
        float _2573;
        if (_2609.z <= 0.003130800090730190277099609375)
        {
            _2573 = _2577.z;
        }
        else
        {
            _2573 = _2581.z;
        }
        _2560 = vec4(vec3(_2571, _2572, _2573), _1951.w);
    }
    else
    {
        _2560 = _1951;
    }
    bool _2610;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2610 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _2610 = false;
    }
    vec4 _2611;
    if (_2610)
    {
        _2611 = vec4(0.0, 0.0, 0.0, _2560.w);
    }
    else
    {
        _2611 = _2560;
    }
    vec4 _2638;
    if (_1962)
    {
        vec3 _2687 = clamp(_1952.xyz, vec3(0.0), vec3(1.0));
        vec3 _2655 = _2687 * 12.9200000762939453125;
        vec3 _2659 = (pow(_2687, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2649;
        if (_2687.x <= 0.003130800090730190277099609375)
        {
            _2649 = _2655.x;
        }
        else
        {
            _2649 = _2659.x;
        }
        float _2650;
        if (_2687.y <= 0.003130800090730190277099609375)
        {
            _2650 = _2655.y;
        }
        else
        {
            _2650 = _2659.y;
        }
        float _2651;
        if (_2687.z <= 0.003130800090730190277099609375)
        {
            _2651 = _2655.z;
        }
        else
        {
            _2651 = _2659.z;
        }
        _2638 = vec4(vec3(_2649, _2650, _2651), _1952.w);
    }
    else
    {
        _2638 = _1952;
    }
    bool _2688;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2688 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _2688 = false;
    }
    vec4 _2689;
    if (_2688)
    {
        _2689 = vec4(0.0, 0.0, 0.0, _2638.w);
    }
    else
    {
        _2689 = _2638;
    }
    if (_1975)
    {
        _1953 = S1_TEX != 0;
    }
    else
    {
        _1953 = false;
    }
    if (_1953)
    {
        _1953 = S1_COLOR_OP != 22;
    }
    else
    {
        _1953 = false;
    }
    if (_1953)
    {
        _1953 = (SceneMaterial_1.gMatFlags.w & 256) != 0;
    }
    else
    {
        _1953 = false;
    }
    vec4 _1954;
    if (_1953)
    {
        vec4 _2717;
        do
        {
            if ((SceneMaterial_1.gMatFlags.w & 256) == 0)
            {
                _2717 = _1949;
                break;
            }
            bool _2729 = _1949.w > 0.5;
            vec3 _2718;
            if (_2729)
            {
                _2718 = vec3(SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z);
            }
            else
            {
                _2718 = SceneEnvironment_1.gDialTint.xyz * SceneEnvironment_1.gDialParams.y;
            }
            vec3 _2749 = _2718;
            vec3 _2750 = _1949.xyz * _2749;
            float _2756 = max(max(_2750.x, _2750.y), max(_2750.z, 0.001000000047497451305389404296875));
            vec3 _2763 = _2750 * ((0.800000011920928955078125 * (1.0 - exp(_2756 * (-1.25)))) / _2756);
            if (!_2729)
            {
                _2718 = _2763 + (SceneEnvironment_1.gDialTint.xyz * ((SceneEnvironment_1.gDialParams.x * _1949.w) * (1.0 - dot(_2455.xyz, vec3(0.2989999949932098388671875, 0.58700001239776611328125, 0.114000000059604644775390625)))));
            }
            else
            {
                _2718 = _2763;
            }
            _2717 = vec4(_2718 * SceneEnvironment_1.gDialTint.w, _1949.w);
            break;
        } while(false);
        _1954 = _2717;
    }
    else
    {
        _1954 = _2533;
    }
    if (lit)
    {
        _1948 = _1930;
    }
    else
    {
        _1948 = vDiffuse;
    }
    vec4 _2790;
    if (STAGES > 0)
    {
        int _2830 = S0_COLOR_ARG1 & 15;
        vec4 _2827;
        if (_2830 == 0)
        {
            _2827 = _1948;
        }
        else
        {
            if (_2830 == 2)
            {
                _2827 = _2455;
            }
            else
            {
                if (_2830 == 3)
                {
                    _2827 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2827 = _1948;
                }
            }
        }
        int _2847 = S0_COLOR_ARG2 & 15;
        vec4 _2844;
        if (_2847 == 0)
        {
            _2844 = _1948;
        }
        else
        {
            if (_2847 == 2)
            {
                _2844 = _2455;
            }
            else
            {
                if (_2847 == 3)
                {
                    _2844 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2844 = _1948;
                }
            }
        }
        vec4 _2861;
        if (S0_COLOR_OP == 2)
        {
            _2861 = _2827;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _2861 = _2844;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _2861 = _2827 * _2844;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _2861 = (_2827 * _2844) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _2861 = _2827 + _2844;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _2861 = mix(_2844, _2827, vec4(_2455.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _2861 = mix(_2844, _2827, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _2861 = mix(_2844, _2827, vec4(_1948.w));
                                    }
                                    else
                                    {
                                        _2861 = _1948;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _2913 = S0_ALPHA_ARG1 & 15;
        vec4 _2910;
        if (_2913 == 0)
        {
            _2910 = _1948;
        }
        else
        {
            if (_2913 == 2)
            {
                _2910 = _2455;
            }
            else
            {
                if (_2913 == 3)
                {
                    _2910 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2910 = _1948;
                }
            }
        }
        int _2930 = S0_ALPHA_ARG2 & 15;
        vec4 _2927;
        if (_2930 == 0)
        {
            _2927 = _1948;
        }
        else
        {
            if (_2930 == 2)
            {
                _2927 = _2455;
            }
            else
            {
                if (_2930 == 3)
                {
                    _2927 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2927 = _1948;
                }
            }
        }
        vec4 _2944;
        if (S0_ALPHA_OP == 2)
        {
            _2944 = _2910;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _2944 = _2927;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _2944 = _2910 * _2927;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _2944 = (_2910 * _2927) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _2944 = _2910 + _2927;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _2944 = mix(_2927, _2910, vec4(_2455.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _2944 = mix(_2927, _2910, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _2944 = mix(_2927, _2910, vec4(_1948.w));
                                    }
                                    else
                                    {
                                        _2944 = _1948;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2790 = vec4(_2861.xyz, _2944.w);
    }
    else
    {
        _2790 = _1948;
    }
    if (STAGES > 1)
    {
        int _3007 = S1_COLOR_ARG1 & 15;
        vec4 _3004;
        if (_3007 == 0)
        {
            _3004 = _1948;
        }
        else
        {
            if (_3007 == 2)
            {
                _3004 = _1954;
            }
            else
            {
                if (_3007 == 3)
                {
                    _3004 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3004 = _2790;
                }
            }
        }
        int _3024 = S1_COLOR_ARG2 & 15;
        vec4 _3021;
        if (_3024 == 0)
        {
            _3021 = _1948;
        }
        else
        {
            if (_3024 == 2)
            {
                _3021 = _1954;
            }
            else
            {
                if (_3024 == 3)
                {
                    _3021 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3021 = _2790;
                }
            }
        }
        vec4 _3038;
        if (S1_COLOR_OP == 2)
        {
            _3038 = _3004;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _3038 = _3021;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _3038 = _3004 * _3021;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _3038 = (_3004 * _3021) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _3038 = _3004 + _3021;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _3038 = mix(_3021, _3004, vec4(_1954.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _3038 = mix(_3021, _3004, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _3038 = mix(_3021, _3004, vec4(_2790.w));
                                    }
                                    else
                                    {
                                        _3038 = _2790;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _3090 = S1_ALPHA_ARG1 & 15;
        vec4 _3087;
        if (_3090 == 0)
        {
            _3087 = _1948;
        }
        else
        {
            if (_3090 == 2)
            {
                _3087 = _1954;
            }
            else
            {
                if (_3090 == 3)
                {
                    _3087 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3087 = _2790;
                }
            }
        }
        int _3107 = S1_ALPHA_ARG2 & 15;
        vec4 _3104;
        if (_3107 == 0)
        {
            _3104 = _1948;
        }
        else
        {
            if (_3107 == 2)
            {
                _3104 = _1954;
            }
            else
            {
                if (_3107 == 3)
                {
                    _3104 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3104 = _2790;
                }
            }
        }
        vec4 _3121;
        if (S1_ALPHA_OP == 2)
        {
            _3121 = _3087;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _3121 = _3104;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _3121 = _3087 * _3104;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _3121 = (_3087 * _3104) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _3121 = _3087 + _3104;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _3121 = mix(_3104, _3087, vec4(_1954.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _3121 = mix(_3104, _3087, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _3121 = mix(_3104, _3087, vec4(_2790.w));
                                    }
                                    else
                                    {
                                        _3121 = _2790;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2790 = vec4(_3038.xyz, _3121.w);
    }
    if (STAGES > 2)
    {
        int _3184 = S2_COLOR_ARG1 & 15;
        vec4 _3181;
        if (_3184 == 0)
        {
            _3181 = _1948;
        }
        else
        {
            if (_3184 == 2)
            {
                _3181 = _2611;
            }
            else
            {
                if (_3184 == 3)
                {
                    _3181 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3181 = _2790;
                }
            }
        }
        int _3201 = S2_COLOR_ARG2 & 15;
        vec4 _3198;
        if (_3201 == 0)
        {
            _3198 = _1948;
        }
        else
        {
            if (_3201 == 2)
            {
                _3198 = _2611;
            }
            else
            {
                if (_3201 == 3)
                {
                    _3198 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3198 = _2790;
                }
            }
        }
        vec4 _3215;
        if (S2_COLOR_OP == 2)
        {
            _3215 = _3181;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _3215 = _3198;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _3215 = _3181 * _3198;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _3215 = (_3181 * _3198) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _3215 = _3181 + _3198;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _3215 = mix(_3198, _3181, vec4(_2611.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _3215 = mix(_3198, _3181, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _3215 = mix(_3198, _3181, vec4(_2790.w));
                                    }
                                    else
                                    {
                                        _3215 = _2790;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _3267 = S2_ALPHA_ARG1 & 15;
        vec4 _3264;
        if (_3267 == 0)
        {
            _3264 = _1948;
        }
        else
        {
            if (_3267 == 2)
            {
                _3264 = _2611;
            }
            else
            {
                if (_3267 == 3)
                {
                    _3264 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3264 = _2790;
                }
            }
        }
        int _3284 = S2_ALPHA_ARG2 & 15;
        vec4 _3281;
        if (_3284 == 0)
        {
            _3281 = _1948;
        }
        else
        {
            if (_3284 == 2)
            {
                _3281 = _2611;
            }
            else
            {
                if (_3284 == 3)
                {
                    _3281 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3281 = _2790;
                }
            }
        }
        vec4 _3298;
        if (S2_ALPHA_OP == 2)
        {
            _3298 = _3264;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _3298 = _3281;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _3298 = _3264 * _3281;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _3298 = (_3264 * _3281) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _3298 = _3264 + _3281;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _3298 = mix(_3281, _3264, vec4(_2611.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _3298 = mix(_3281, _3264, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _3298 = mix(_3281, _3264, vec4(_2790.w));
                                    }
                                    else
                                    {
                                        _3298 = _2790;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2790 = vec4(_3215.xyz, _3298.w);
    }
    if (STAGES > 3)
    {
        int _3361 = S3_COLOR_ARG1 & 15;
        vec4 _3358;
        if (_3361 == 0)
        {
            _3358 = _1948;
        }
        else
        {
            if (_3361 == 2)
            {
                _3358 = _2689;
            }
            else
            {
                if (_3361 == 3)
                {
                    _3358 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3358 = _2790;
                }
            }
        }
        int _3378 = S3_COLOR_ARG2 & 15;
        vec4 _3375;
        if (_3378 == 0)
        {
            _3375 = _1948;
        }
        else
        {
            if (_3378 == 2)
            {
                _3375 = _2689;
            }
            else
            {
                if (_3378 == 3)
                {
                    _3375 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3375 = _2790;
                }
            }
        }
        vec4 _3392;
        if (S3_COLOR_OP == 2)
        {
            _3392 = _3358;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _3392 = _3375;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _3392 = _3358 * _3375;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _3392 = (_3358 * _3375) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _3392 = _3358 + _3375;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _3392 = mix(_3375, _3358, vec4(_2689.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _3392 = mix(_3375, _3358, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _3392 = mix(_3375, _3358, vec4(_2790.w));
                                    }
                                    else
                                    {
                                        _3392 = _2790;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _3444 = S3_ALPHA_ARG1 & 15;
        vec4 _3441;
        if (_3444 == 0)
        {
            _3441 = _1948;
        }
        else
        {
            if (_3444 == 2)
            {
                _3441 = _2689;
            }
            else
            {
                if (_3444 == 3)
                {
                    _3441 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3441 = _2790;
                }
            }
        }
        int _3461 = S3_ALPHA_ARG2 & 15;
        vec4 _3458;
        if (_3461 == 0)
        {
            _3458 = _1948;
        }
        else
        {
            if (_3461 == 2)
            {
                _3458 = _2689;
            }
            else
            {
                if (_3461 == 3)
                {
                    _3458 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3458 = _2790;
                }
            }
        }
        vec4 _3475;
        if (S3_ALPHA_OP == 2)
        {
            _3475 = _3441;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _3475 = _3458;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _3475 = _3441 * _3458;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _3475 = (_3441 * _3458) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _3475 = _3441 + _3458;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _3475 = mix(_3458, _3441, vec4(_2689.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _3475 = mix(_3458, _3441, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _3475 = mix(_3458, _3441, vec4(_2790.w));
                                    }
                                    else
                                    {
                                        _3475 = _2790;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2790 = vec4(_3392.xyz, _3475.w);
    }
    vec4 _6141 = _2790;
    vec4 _6142 = _2790;
    vec4 _6143 = _2790;
    if (lit)
    {
        vec4 _2154 = vec4(0.0, 0.0, 0.0, _1930.w);
        vec4 _3524;
        if (STAGES > 0)
        {
            int _3564 = S0_COLOR_ARG1 & 15;
            vec4 _3561;
            if (_3564 == 0)
            {
                _3561 = _2154;
            }
            else
            {
                if (_3564 == 2)
                {
                    _3561 = _2455;
                }
                else
                {
                    if (_3564 == 3)
                    {
                        _3561 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3561 = _2154;
                    }
                }
            }
            int _3581 = S0_COLOR_ARG2 & 15;
            vec4 _3578;
            if (_3581 == 0)
            {
                _3578 = _2154;
            }
            else
            {
                if (_3581 == 2)
                {
                    _3578 = _2455;
                }
                else
                {
                    if (_3581 == 3)
                    {
                        _3578 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3578 = _2154;
                    }
                }
            }
            vec4 _3595;
            if (S0_COLOR_OP == 2)
            {
                _3595 = _3561;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _3595 = _3578;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _3595 = _3561 * _3578;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _3595 = (_3561 * _3578) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _3595 = _3561 + _3578;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _3595 = mix(_3578, _3561, vec4(_2455.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _3595 = mix(_3578, _3561, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _3595 = mix(_3578, _3561, vec4(_1930.w));
                                        }
                                        else
                                        {
                                            _3595 = _2154;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3647 = S0_ALPHA_ARG1 & 15;
            vec4 _3644;
            if (_3647 == 0)
            {
                _3644 = _2154;
            }
            else
            {
                if (_3647 == 2)
                {
                    _3644 = _2455;
                }
                else
                {
                    if (_3647 == 3)
                    {
                        _3644 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3644 = _2154;
                    }
                }
            }
            int _3664 = S0_ALPHA_ARG2 & 15;
            vec4 _3661;
            if (_3664 == 0)
            {
                _3661 = _2154;
            }
            else
            {
                if (_3664 == 2)
                {
                    _3661 = _2455;
                }
                else
                {
                    if (_3664 == 3)
                    {
                        _3661 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3661 = _2154;
                    }
                }
            }
            vec4 _3678;
            if (S0_ALPHA_OP == 2)
            {
                _3678 = _3644;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _3678 = _3661;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _3678 = _3644 * _3661;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _3678 = (_3644 * _3661) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _3678 = _3644 + _3661;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _3678 = mix(_3661, _3644, vec4(_2455.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _3678 = mix(_3661, _3644, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _3678 = mix(_3661, _3644, vec4(_1930.w));
                                        }
                                        else
                                        {
                                            _3678 = _2154;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3524 = vec4(_3595.xyz, _3678.w);
        }
        else
        {
            _3524 = _2154;
        }
        if (STAGES > 1)
        {
            int _3741 = S1_COLOR_ARG1 & 15;
            vec4 _3738;
            if (_3741 == 0)
            {
                _3738 = _2154;
            }
            else
            {
                if (_3741 == 2)
                {
                    _3738 = _1954;
                }
                else
                {
                    if (_3741 == 3)
                    {
                        _3738 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3738 = _3524;
                    }
                }
            }
            int _3758 = S1_COLOR_ARG2 & 15;
            vec4 _3755;
            if (_3758 == 0)
            {
                _3755 = _2154;
            }
            else
            {
                if (_3758 == 2)
                {
                    _3755 = _1954;
                }
                else
                {
                    if (_3758 == 3)
                    {
                        _3755 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3755 = _3524;
                    }
                }
            }
            vec4 _3772;
            if (S1_COLOR_OP == 2)
            {
                _3772 = _3738;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _3772 = _3755;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _3772 = _3738 * _3755;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _3772 = (_3738 * _3755) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _3772 = _3738 + _3755;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _3772 = mix(_3755, _3738, vec4(_1954.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _3772 = mix(_3755, _3738, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _3772 = mix(_3755, _3738, vec4(_3524.w));
                                        }
                                        else
                                        {
                                            _3772 = _3524;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3824 = S1_ALPHA_ARG1 & 15;
            vec4 _3821;
            if (_3824 == 0)
            {
                _3821 = _2154;
            }
            else
            {
                if (_3824 == 2)
                {
                    _3821 = _1954;
                }
                else
                {
                    if (_3824 == 3)
                    {
                        _3821 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3821 = _3524;
                    }
                }
            }
            int _3841 = S1_ALPHA_ARG2 & 15;
            vec4 _3838;
            if (_3841 == 0)
            {
                _3838 = _2154;
            }
            else
            {
                if (_3841 == 2)
                {
                    _3838 = _1954;
                }
                else
                {
                    if (_3841 == 3)
                    {
                        _3838 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3838 = _3524;
                    }
                }
            }
            vec4 _3855;
            if (S1_ALPHA_OP == 2)
            {
                _3855 = _3821;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _3855 = _3838;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _3855 = _3821 * _3838;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _3855 = (_3821 * _3838) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _3855 = _3821 + _3838;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _3855 = mix(_3838, _3821, vec4(_1954.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _3855 = mix(_3838, _3821, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _3855 = mix(_3838, _3821, vec4(_3524.w));
                                        }
                                        else
                                        {
                                            _3855 = _3524;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3524 = vec4(_3772.xyz, _3855.w);
        }
        if (STAGES > 2)
        {
            int _3918 = S2_COLOR_ARG1 & 15;
            vec4 _3915;
            if (_3918 == 0)
            {
                _3915 = _2154;
            }
            else
            {
                if (_3918 == 2)
                {
                    _3915 = _2611;
                }
                else
                {
                    if (_3918 == 3)
                    {
                        _3915 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3915 = _3524;
                    }
                }
            }
            int _3935 = S2_COLOR_ARG2 & 15;
            vec4 _3932;
            if (_3935 == 0)
            {
                _3932 = _2154;
            }
            else
            {
                if (_3935 == 2)
                {
                    _3932 = _2611;
                }
                else
                {
                    if (_3935 == 3)
                    {
                        _3932 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3932 = _3524;
                    }
                }
            }
            vec4 _3949;
            if (S2_COLOR_OP == 2)
            {
                _3949 = _3915;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _3949 = _3932;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _3949 = _3915 * _3932;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _3949 = (_3915 * _3932) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _3949 = _3915 + _3932;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _3949 = mix(_3932, _3915, vec4(_2611.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _3949 = mix(_3932, _3915, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _3949 = mix(_3932, _3915, vec4(_3524.w));
                                        }
                                        else
                                        {
                                            _3949 = _3524;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4001 = S2_ALPHA_ARG1 & 15;
            vec4 _3998;
            if (_4001 == 0)
            {
                _3998 = _2154;
            }
            else
            {
                if (_4001 == 2)
                {
                    _3998 = _2611;
                }
                else
                {
                    if (_4001 == 3)
                    {
                        _3998 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3998 = _3524;
                    }
                }
            }
            int _4018 = S2_ALPHA_ARG2 & 15;
            vec4 _4015;
            if (_4018 == 0)
            {
                _4015 = _2154;
            }
            else
            {
                if (_4018 == 2)
                {
                    _4015 = _2611;
                }
                else
                {
                    if (_4018 == 3)
                    {
                        _4015 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4015 = _3524;
                    }
                }
            }
            vec4 _4032;
            if (S2_ALPHA_OP == 2)
            {
                _4032 = _3998;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _4032 = _4015;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _4032 = _3998 * _4015;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _4032 = (_3998 * _4015) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _4032 = _3998 + _4015;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _4032 = mix(_4015, _3998, vec4(_2611.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _4032 = mix(_4015, _3998, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _4032 = mix(_4015, _3998, vec4(_3524.w));
                                        }
                                        else
                                        {
                                            _4032 = _3524;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3524 = vec4(_3949.xyz, _4032.w);
        }
        if (STAGES > 3)
        {
            int _4095 = S3_COLOR_ARG1 & 15;
            vec4 _4092;
            if (_4095 == 0)
            {
                _4092 = _2154;
            }
            else
            {
                if (_4095 == 2)
                {
                    _4092 = _2689;
                }
                else
                {
                    if (_4095 == 3)
                    {
                        _4092 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4092 = _3524;
                    }
                }
            }
            int _4112 = S3_COLOR_ARG2 & 15;
            vec4 _4109;
            if (_4112 == 0)
            {
                _4109 = _2154;
            }
            else
            {
                if (_4112 == 2)
                {
                    _4109 = _2689;
                }
                else
                {
                    if (_4112 == 3)
                    {
                        _4109 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4109 = _3524;
                    }
                }
            }
            vec4 _4126;
            if (S3_COLOR_OP == 2)
            {
                _4126 = _4092;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _4126 = _4109;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _4126 = _4092 * _4109;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _4126 = (_4092 * _4109) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _4126 = _4092 + _4109;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _4126 = mix(_4109, _4092, vec4(_2689.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _4126 = mix(_4109, _4092, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _4126 = mix(_4109, _4092, vec4(_3524.w));
                                        }
                                        else
                                        {
                                            _4126 = _3524;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4178 = S3_ALPHA_ARG1 & 15;
            vec4 _4175;
            if (_4178 == 0)
            {
                _4175 = _2154;
            }
            else
            {
                if (_4178 == 2)
                {
                    _4175 = _2689;
                }
                else
                {
                    if (_4178 == 3)
                    {
                        _4175 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4175 = _3524;
                    }
                }
            }
            int _4195 = S3_ALPHA_ARG2 & 15;
            vec4 _4192;
            if (_4195 == 0)
            {
                _4192 = _2154;
            }
            else
            {
                if (_4195 == 2)
                {
                    _4192 = _2689;
                }
                else
                {
                    if (_4195 == 3)
                    {
                        _4192 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4192 = _3524;
                    }
                }
            }
            vec4 _4209;
            if (S3_ALPHA_OP == 2)
            {
                _4209 = _4175;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _4209 = _4192;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _4209 = _4175 * _4192;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _4209 = (_4175 * _4192) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _4209 = _4175 + _4192;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _4209 = mix(_4192, _4175, vec4(_2689.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _4209 = mix(_4192, _4175, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _4209 = mix(_4192, _4175, vec4(_3524.w));
                                        }
                                        else
                                        {
                                            _4209 = _3524;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3524 = vec4(_4126.xyz, _4209.w);
        }
        _6142 = _3524;
        vec4 _4259;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _4259 = vec4(clamp(_1930.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _1930.w);
                break;
            }
            _4259 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _1930.w);
            break;
        } while(false);
        vec4 _4303;
        if (STAGES > 0)
        {
            int _4343 = S0_COLOR_ARG1 & 15;
            vec4 _4340;
            if (_4343 == 0)
            {
                _4340 = _4259;
            }
            else
            {
                if (_4343 == 2)
                {
                    _4340 = _2455;
                }
                else
                {
                    if (_4343 == 3)
                    {
                        _4340 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4340 = _4259;
                    }
                }
            }
            int _4360 = S0_COLOR_ARG2 & 15;
            vec4 _4357;
            if (_4360 == 0)
            {
                _4357 = _4259;
            }
            else
            {
                if (_4360 == 2)
                {
                    _4357 = _2455;
                }
                else
                {
                    if (_4360 == 3)
                    {
                        _4357 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4357 = _4259;
                    }
                }
            }
            vec4 _4374;
            if (S0_COLOR_OP == 2)
            {
                _4374 = _4340;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _4374 = _4357;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _4374 = _4340 * _4357;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _4374 = (_4340 * _4357) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _4374 = _4340 + _4357;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _4374 = mix(_4357, _4340, vec4(_2455.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _4374 = mix(_4357, _4340, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _4374 = mix(_4357, _4340, vec4(_4259.w));
                                        }
                                        else
                                        {
                                            _4374 = _4259;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4426 = S0_ALPHA_ARG1 & 15;
            vec4 _4423;
            if (_4426 == 0)
            {
                _4423 = _4259;
            }
            else
            {
                if (_4426 == 2)
                {
                    _4423 = _2455;
                }
                else
                {
                    if (_4426 == 3)
                    {
                        _4423 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4423 = _4259;
                    }
                }
            }
            int _4443 = S0_ALPHA_ARG2 & 15;
            vec4 _4440;
            if (_4443 == 0)
            {
                _4440 = _4259;
            }
            else
            {
                if (_4443 == 2)
                {
                    _4440 = _2455;
                }
                else
                {
                    if (_4443 == 3)
                    {
                        _4440 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4440 = _4259;
                    }
                }
            }
            vec4 _4457;
            if (S0_ALPHA_OP == 2)
            {
                _4457 = _4423;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _4457 = _4440;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _4457 = _4423 * _4440;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _4457 = (_4423 * _4440) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _4457 = _4423 + _4440;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _4457 = mix(_4440, _4423, vec4(_2455.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _4457 = mix(_4440, _4423, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _4457 = mix(_4440, _4423, vec4(_4259.w));
                                        }
                                        else
                                        {
                                            _4457 = _4259;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4303 = vec4(_4374.xyz, _4457.w);
        }
        else
        {
            _4303 = _4259;
        }
        if (STAGES > 1)
        {
            int _4520 = S1_COLOR_ARG1 & 15;
            vec4 _4517;
            if (_4520 == 0)
            {
                _4517 = _4259;
            }
            else
            {
                if (_4520 == 2)
                {
                    _4517 = _1954;
                }
                else
                {
                    if (_4520 == 3)
                    {
                        _4517 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4517 = _4303;
                    }
                }
            }
            int _4537 = S1_COLOR_ARG2 & 15;
            vec4 _4534;
            if (_4537 == 0)
            {
                _4534 = _4259;
            }
            else
            {
                if (_4537 == 2)
                {
                    _4534 = _1954;
                }
                else
                {
                    if (_4537 == 3)
                    {
                        _4534 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4534 = _4303;
                    }
                }
            }
            vec4 _4551;
            if (S1_COLOR_OP == 2)
            {
                _4551 = _4517;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _4551 = _4534;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _4551 = _4517 * _4534;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _4551 = (_4517 * _4534) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _4551 = _4517 + _4534;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _4551 = mix(_4534, _4517, vec4(_1954.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _4551 = mix(_4534, _4517, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _4551 = mix(_4534, _4517, vec4(_4303.w));
                                        }
                                        else
                                        {
                                            _4551 = _4303;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4603 = S1_ALPHA_ARG1 & 15;
            vec4 _4600;
            if (_4603 == 0)
            {
                _4600 = _4259;
            }
            else
            {
                if (_4603 == 2)
                {
                    _4600 = _1954;
                }
                else
                {
                    if (_4603 == 3)
                    {
                        _4600 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4600 = _4303;
                    }
                }
            }
            int _4620 = S1_ALPHA_ARG2 & 15;
            vec4 _4617;
            if (_4620 == 0)
            {
                _4617 = _4259;
            }
            else
            {
                if (_4620 == 2)
                {
                    _4617 = _1954;
                }
                else
                {
                    if (_4620 == 3)
                    {
                        _4617 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4617 = _4303;
                    }
                }
            }
            vec4 _4634;
            if (S1_ALPHA_OP == 2)
            {
                _4634 = _4600;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _4634 = _4617;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _4634 = _4600 * _4617;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _4634 = (_4600 * _4617) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _4634 = _4600 + _4617;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _4634 = mix(_4617, _4600, vec4(_1954.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _4634 = mix(_4617, _4600, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _4634 = mix(_4617, _4600, vec4(_4303.w));
                                        }
                                        else
                                        {
                                            _4634 = _4303;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4303 = vec4(_4551.xyz, _4634.w);
        }
        if (STAGES > 2)
        {
            int _4697 = S2_COLOR_ARG1 & 15;
            vec4 _4694;
            if (_4697 == 0)
            {
                _4694 = _4259;
            }
            else
            {
                if (_4697 == 2)
                {
                    _4694 = _2611;
                }
                else
                {
                    if (_4697 == 3)
                    {
                        _4694 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4694 = _4303;
                    }
                }
            }
            int _4714 = S2_COLOR_ARG2 & 15;
            vec4 _4711;
            if (_4714 == 0)
            {
                _4711 = _4259;
            }
            else
            {
                if (_4714 == 2)
                {
                    _4711 = _2611;
                }
                else
                {
                    if (_4714 == 3)
                    {
                        _4711 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4711 = _4303;
                    }
                }
            }
            vec4 _4728;
            if (S2_COLOR_OP == 2)
            {
                _4728 = _4694;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _4728 = _4711;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _4728 = _4694 * _4711;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _4728 = (_4694 * _4711) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _4728 = _4694 + _4711;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _4728 = mix(_4711, _4694, vec4(_2611.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _4728 = mix(_4711, _4694, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _4728 = mix(_4711, _4694, vec4(_4303.w));
                                        }
                                        else
                                        {
                                            _4728 = _4303;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4780 = S2_ALPHA_ARG1 & 15;
            vec4 _4777;
            if (_4780 == 0)
            {
                _4777 = _4259;
            }
            else
            {
                if (_4780 == 2)
                {
                    _4777 = _2611;
                }
                else
                {
                    if (_4780 == 3)
                    {
                        _4777 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4777 = _4303;
                    }
                }
            }
            int _4797 = S2_ALPHA_ARG2 & 15;
            vec4 _4794;
            if (_4797 == 0)
            {
                _4794 = _4259;
            }
            else
            {
                if (_4797 == 2)
                {
                    _4794 = _2611;
                }
                else
                {
                    if (_4797 == 3)
                    {
                        _4794 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4794 = _4303;
                    }
                }
            }
            vec4 _4811;
            if (S2_ALPHA_OP == 2)
            {
                _4811 = _4777;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _4811 = _4794;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _4811 = _4777 * _4794;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _4811 = (_4777 * _4794) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _4811 = _4777 + _4794;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _4811 = mix(_4794, _4777, vec4(_2611.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _4811 = mix(_4794, _4777, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _4811 = mix(_4794, _4777, vec4(_4303.w));
                                        }
                                        else
                                        {
                                            _4811 = _4303;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4303 = vec4(_4728.xyz, _4811.w);
        }
        if (STAGES > 3)
        {
            int _4874 = S3_COLOR_ARG1 & 15;
            vec4 _4871;
            if (_4874 == 0)
            {
                _4871 = _4259;
            }
            else
            {
                if (_4874 == 2)
                {
                    _4871 = _2689;
                }
                else
                {
                    if (_4874 == 3)
                    {
                        _4871 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4871 = _4303;
                    }
                }
            }
            int _4891 = S3_COLOR_ARG2 & 15;
            vec4 _4888;
            if (_4891 == 0)
            {
                _4888 = _4259;
            }
            else
            {
                if (_4891 == 2)
                {
                    _4888 = _2689;
                }
                else
                {
                    if (_4891 == 3)
                    {
                        _4888 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4888 = _4303;
                    }
                }
            }
            vec4 _4905;
            if (S3_COLOR_OP == 2)
            {
                _4905 = _4871;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _4905 = _4888;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _4905 = _4871 * _4888;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _4905 = (_4871 * _4888) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _4905 = _4871 + _4888;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _4905 = mix(_4888, _4871, vec4(_2689.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _4905 = mix(_4888, _4871, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _4905 = mix(_4888, _4871, vec4(_4303.w));
                                        }
                                        else
                                        {
                                            _4905 = _4303;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4957 = S3_ALPHA_ARG1 & 15;
            vec4 _4954;
            if (_4957 == 0)
            {
                _4954 = _4259;
            }
            else
            {
                if (_4957 == 2)
                {
                    _4954 = _2689;
                }
                else
                {
                    if (_4957 == 3)
                    {
                        _4954 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4954 = _4303;
                    }
                }
            }
            int _4974 = S3_ALPHA_ARG2 & 15;
            vec4 _4971;
            if (_4974 == 0)
            {
                _4971 = _4259;
            }
            else
            {
                if (_4974 == 2)
                {
                    _4971 = _2689;
                }
                else
                {
                    if (_4974 == 3)
                    {
                        _4971 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4971 = _4303;
                    }
                }
            }
            vec4 _4988;
            if (S3_ALPHA_OP == 2)
            {
                _4988 = _4954;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _4988 = _4971;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _4988 = _4954 * _4971;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _4988 = (_4954 * _4971) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _4988 = _4954 + _4971;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _4988 = mix(_4971, _4954, vec4(_2689.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _4988 = mix(_4971, _4954, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _4988 = mix(_4971, _4954, vec4(_4303.w));
                                        }
                                        else
                                        {
                                            _4988 = _4303;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _4303 = vec4(_4905.xyz, _4988.w);
        }
        _6143 = _4303;
    }
    if (ALPHA_TEST != 0)
    {
        if (_6141.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _6148 = _6141;
    vec4 _6149 = _6142;
    vec4 _6150 = _6143;
    vec3 _5037;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        float _5098 = length(vNormal.xyz);
        vec3 _5095;
        if (_5098 > 9.9999999747524270787835121154785e-07)
        {
            _5095 = vNormal.xyz / vec3(_5098);
        }
        else
        {
            _5095 = vec3(0.0, 0.0, -1.0);
        }
        _5037 = _5095;
    }
    else
    {
        vec3 _5091 = dFdx(vView.xyz);
        vec3 _5094 = dFdy(vView.xyz);
        vec3 _5066 = normalize(cross(_5091, _5094));
        vec3 _5060;
        if (dot(_5066, vView.xyz) > 0.0)
        {
            _5060 = -_5066;
        }
        else
        {
            _5060 = _5066;
        }
        float _5073 = length(vNormal.xyz);
        if (_5073 > 9.9999999747524270787835121154785e-07)
        {
            _5060 = vNormal.xyz / vec3(_5073);
        }
        else
        {
            _5060 = vec3(0.0, 0.0, -1.0);
        }
        if (dot(_5060, _5060) < (-0.89999997615814208984375))
        {
            _5060 = -_5060;
        }
        _5037 = _5060;
    }
    vec3 _5107;
    if (lit)
    {
        vec3 _5231 = clamp(_6148.xyz, vec3(0.0), vec3(1.0));
        vec3 _5237 = abs(_5231);
        vec3 _5239 = _5237 * vec3(0.077399380505084991455078125);
        vec3 _5244 = pow((_5237 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _5232;
        if (_5237.x <= 0.040449999272823333740234375)
        {
            _5232 = _5239.x;
        }
        else
        {
            _5232 = _5244.x;
        }
        float _5233;
        if (_5237.y <= 0.040449999272823333740234375)
        {
            _5233 = _5239.y;
        }
        else
        {
            _5233 = _5244.y;
        }
        float _5234;
        if (_5237.z <= 0.040449999272823333740234375)
        {
            _5234 = _5239.z;
        }
        else
        {
            _5234 = _5244.z;
        }
        vec3 _5276 = clamp(_6149.xyz, vec3(0.0), vec3(1.0));
        vec3 _5282 = abs(_5276);
        vec3 _5284 = _5282 * vec3(0.077399380505084991455078125);
        vec3 _5289 = pow((_5282 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _5277;
        if (_5282.x <= 0.040449999272823333740234375)
        {
            _5277 = _5284.x;
        }
        else
        {
            _5277 = _5289.x;
        }
        float _5278;
        if (_5282.y <= 0.040449999272823333740234375)
        {
            _5278 = _5284.y;
        }
        else
        {
            _5278 = _5289.y;
        }
        float _5279;
        if (_5282.z <= 0.040449999272823333740234375)
        {
            _5279 = _5284.z;
        }
        else
        {
            _5279 = _5289.z;
        }
        _5107 = max((vec3(ivec3(sign(_5231))) * vec3(_5232, _5233, _5234)) - (vec3(ivec3(sign(_5276))) * vec3(_5277, _5278, _5279)), vec3(0.0));
    }
    else
    {
        _5107 = vec3(0.0);
    }
    bool _5325 = (SceneObject_1.gObjectFlags.x & 64) != 0;
    bool _5108;
    if (lit)
    {
        _5108 = (SceneObject_1.gObjectFlags.x & 4) != 0;
    }
    else
    {
        _5108 = false;
    }
    float _5109;
    if (_5108)
    {
        _5109 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
    }
    else
    {
        _5109 = 0.0;
    }
    vec3 _5110;
    float _5111;
    if (_5325)
    {
        vec3 _5333 = vView.xyz - (vec4(0.0, 0.0, 0.0, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        vec3 _5370 = (vec4(1.0, 0.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        vec3 _5374 = (vec4(0.0, 1.0, 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        vec3 _5378 = (vec4(0.0, 0.0, 1.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        vec3 _5379 = cross(_5374, _5378);
        vec2 _5153 = (vec3(dot(_5333, _5379), dot(_5333, cross(_5378, _5370)), _6186) / vec3(dot(_5370, _5379))).xy;
        float _5474;
        do
        {
            if (ScenePuddles_1.gPuddleShape.y >= 1.0)
            {
                _5474 = 0.0;
                break;
            }
            vec2 _5485 = _5153 * ScenePuddles_1.gPuddleShape.x;
            float _5486 = _5485.x;
            float _5488 = _5485.y;
            vec2 _5497 = (vec2((_5486 * 0.800000011920928955078125) - (_5488 * 0.60000002384185791015625), (_5486 * 0.60000002384185791015625) + (_5488 * 0.800000011920928955078125)) * 2.730000019073486328125) + vec2(17.299999237060546875);
            vec2 _5513 = floor(_5485);
            vec2 _5514 = _5485 - _5513;
            vec2 _5519 = (_5514 * _5514) * (vec2(3.0) - (_5514 * 2.0));
            vec3 _5538 = fract(vec3(_5513.xyx) * 0.103100001811981201171875);
            vec3 _5544 = _5538 + vec3(dot(_5538, _5538.yzx + vec3(33.3300018310546875)));
            vec3 _5557 = fract(vec3((_5513 + vec2(1.0, 0.0)).xyx) * 0.103100001811981201171875);
            vec3 _5563 = _5557 + vec3(dot(_5557, _5557.yzx + vec3(33.3300018310546875)));
            vec3 _5576 = fract(vec3((_5513 + vec2(0.0, 1.0)).xyx) * 0.103100001811981201171875);
            vec3 _5582 = _5576 + vec3(dot(_5576, _5576.yzx + vec3(33.3300018310546875)));
            vec3 _5595 = fract(vec3((_5513 + vec2(1.0)).xyx) * 0.103100001811981201171875);
            vec3 _5601 = _5595 + vec3(dot(_5595, _5595.yzx + vec3(33.3300018310546875)));
            float _5527 = _5519.x;
            vec2 _5610 = floor(_5497);
            vec2 _5611 = _5497 - _5610;
            vec2 _5616 = (_5611 * _5611) * (vec2(3.0) - (_5611 * 2.0));
            vec3 _5635 = fract(vec3(_5610.xyx) * 0.103100001811981201171875);
            vec3 _5641 = _5635 + vec3(dot(_5635, _5635.yzx + vec3(33.3300018310546875)));
            vec3 _5654 = fract(vec3((_5610 + vec2(1.0, 0.0)).xyx) * 0.103100001811981201171875);
            vec3 _5660 = _5654 + vec3(dot(_5654, _5654.yzx + vec3(33.3300018310546875)));
            vec3 _5673 = fract(vec3((_5610 + vec2(0.0, 1.0)).xyx) * 0.103100001811981201171875);
            vec3 _5679 = _5673 + vec3(dot(_5673, _5673.yzx + vec3(33.3300018310546875)));
            vec3 _5692 = fract(vec3((_5610 + vec2(1.0)).xyx) * 0.103100001811981201171875);
            vec3 _5698 = _5692 + vec3(dot(_5692, _5692.yzx + vec3(33.3300018310546875)));
            float _5624 = _5616.x;
            float _5503 = mix(mix(mix(fract((_5544.x + _5544.y) * _5544.z), fract((_5563.x + _5563.y) * _5563.z), _5527), mix(fract((_5582.x + _5582.y) * _5582.z), fract((_5601.x + _5601.y) * _5601.z), _5527), _5519.y), mix(mix(fract((_5641.x + _5641.y) * _5641.z), fract((_5660.x + _5660.y) * _5660.z), _5624), mix(fract((_5679.x + _5679.y) * _5679.z), fract((_5698.x + _5698.y) * _5698.z), _5624), _5616.y), 0.3499999940395355224609375) - ScenePuddles_1.gPuddleShape.y;
            _5474 = clamp(_5503 * ScenePuddles_1.gPuddleShape.z, 0.0, 1.0);
            break;
        } while(false);
        vec3 _5159 = _5107;
        vec3 _5706;
        do
        {
            bool _5707;
            if (ScenePuddles_1.gPuddleRipple.x <= 0.0)
            {
                _5707 = true;
            }
            else
            {
                _5707 = _5474 <= 0.0;
            }
            if (_5707)
            {
                _5706 = _5037;
                break;
            }
            vec2 _5723 = _5153 * ScenePuddles_1.gPuddleRipple.y;
            vec2 _5749;
            do
            {
                vec2 _5754 = floor(_5723);
                vec3 _5808 = fract(vec3(_5754.xyx) * 0.103100001811981201171875);
                vec3 _5814 = _5808 + vec3(dot(_5808, _5808.yzx + vec3(33.3300018310546875)));
                float _5820 = fract((_5814.x + _5814.y) * _5814.z);
                vec3 _5827 = fract(vec3(_5754.yxy) * 0.103100001811981201171875);
                vec3 _5833 = _5827 + vec3(dot(_5827, _5827.yzx + vec3(33.3300018310546875)));
                float _5839 = fract((_5833.x + _5833.y) * _5833.z);
                float _5773 = fract(((SceneFrame_1.gFrameTime.x * ScenePuddles_1.gPuddleRipple.z) + _5820) + _5839);
                vec2 _5774 = (_5723 - _5754) - (vec2(0.300000011920928955078125) + (vec2(_5820, _5839) * 0.39999997615814208984375));
                float _5775 = length(_5774);
                float _5777 = _5775 - (_5773 * 0.300000011920928955078125);
                bool _5750;
                if (abs(_5777 * 16.666667938232421875) >= 1.0)
                {
                    _5750 = true;
                }
                else
                {
                    _5750 = _5775 < 9.9999999747524270787835121154785e-07;
                }
                if (_5750)
                {
                    _5749 = vec2(0.0);
                    break;
                }
                float _5787 = 1.0 - _5773;
                _5749 = (_5774 / vec2(_5775)) * (((_5787 * _5787) * 0.5) * (cos(_5777 * 52.359882354736328125) + cos(_5777 * 104.71976470947265625)));
                break;
            } while(false);
            vec2 _5729 = _5723 + vec2(0.5);
            vec2 _5841;
            do
            {
                vec2 _5846 = floor(_5729);
                vec3 _5900 = fract(vec3((_5846 + vec2(41.0)).xyx) * 0.103100001811981201171875);
                vec3 _5906 = _5900 + vec3(dot(_5900, _5900.yzx + vec3(33.3300018310546875)));
                float _5912 = fract((_5906.x + _5906.y) * _5906.z);
                vec3 _5919 = fract(vec3((_5846.yx - vec2(41.0)).xyx) * 0.103100001811981201171875);
                vec3 _5925 = _5919 + vec3(dot(_5919, _5919.yzx + vec3(33.3300018310546875)));
                float _5931 = fract((_5925.x + _5925.y) * _5925.z);
                float _5865 = fract((((SceneFrame_1.gFrameTime.x + 0.37000000476837158203125) * ScenePuddles_1.gPuddleRipple.z) + _5912) + _5931);
                vec2 _5866 = (_5729 - _5846) - (vec2(0.300000011920928955078125) + (vec2(_5912, _5931) * 0.39999997615814208984375));
                float _5867 = length(_5866);
                float _5869 = _5867 - (_5865 * 0.300000011920928955078125);
                bool _5842;
                if (abs(_5869 * 16.666667938232421875) >= 1.0)
                {
                    _5842 = true;
                }
                else
                {
                    _5842 = _5867 < 9.9999999747524270787835121154785e-07;
                }
                if (_5842)
                {
                    _5841 = vec2(0.0);
                    break;
                }
                float _5879 = 1.0 - _5865;
                _5841 = (_5866 / vec2(_5867)) * (((_5879 * _5879) * 0.5) * (cos(_5869 * 52.359882354736328125) + cos(_5869 * 104.71976470947265625)));
                break;
            } while(false);
            _5706 = normalize(_5037 - (vec4((_5749 + _5841) * (ScenePuddles_1.gPuddleRipple.x * _5474), 0.0, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz);
            break;
        } while(false);
        _5107 = _5706;
        _5111 = _5474;
        _5110 = _5159 * mix(1.0, ScenePuddles_1.gPuddleShape.w, _5474);
    }
    else
    {
        vec3 _5148 = _5107;
        _5107 = _5037;
        _5111 = clamp(log2(max(SceneMaterial_1.gMatParams.x, 1.0)) * 0.125, 0.0, 1.0);
        _5110 = _5148;
    }
    if (_5325)
    {
        _5109 = clamp(SceneMaterial_1.gTextureFactor.w, 0.0, 1.0);
    }
    vec4 _6119 = vec4(_5110, _5109);
    int _5112;
    if (lit)
    {
        if ((SceneObject_1.gObjectFlags.x & 16) != 0)
        {
            _5112 = 3;
        }
        else
        {
            _5112 = 1;
        }
    }
    else
    {
        _5112 = 0;
    }
    vec3 _5981 = _5107 / vec3((abs(_5107.x) + abs(_5107.y)) + abs(_5107.z));
    vec2 _5967;
    if (_5981.z < 0.0)
    {
        float _5968;
        if (_5981.x >= 0.0)
        {
            _5968 = 1.0;
        }
        else
        {
            _5968 = -1.0;
        }
        float _5969;
        if (_5981.y >= 0.0)
        {
            _5969 = 1.0;
        }
        else
        {
            _5969 = -1.0;
        }
        _5967 = (vec2(1.0) - abs(_5981.yx)) * vec2(_5968, _5969);
    }
    else
    {
        _5967 = _5981.xy;
    }
    if (lit)
    {
        int _5191 = _5112;
        if (_5325)
        {
            _5112 = 1024;
        }
        else
        {
            _5112 = 0;
        }
        _5109 = float((_5191 + (((SceneObject_1.gObjectFlags.x >> 8) & 255) << 2)) + _5112);
    }
    else
    {
        _5109 = 0.0;
    }
    vec4 _6120 = vec4((_5967 * 0.5) + vec2(0.5), _5111, _5109);
    if (_5325)
    {
        vec3 _6025 = _5107.xzy / vec3((abs(_5107.x) + abs(_5107.y)) + abs(_5107.z));
        vec2 _6010;
        if (_6025.z < 0.0)
        {
            float _6011;
            if (_6025.x >= 0.0)
            {
                _6011 = 1.0;
            }
            else
            {
                _6011 = -1.0;
            }
            float _6012;
            if (_6025.y >= 0.0)
            {
                _6012 = 1.0;
            }
            else
            {
                _6012 = -1.0;
            }
            _6010 = (vec2(1.0) - abs(_6025.yx)) * vec2(_6011, _6012);
        }
        else
        {
            _6010 = _6025.xy;
        }
        vec4 _6180 = _6120;
        _6180.x = _6010.x;
        _6180.y = _6010.y;
        _6180.z = 2.0 + _5111;
        _6120 = _6180;
    }
    float _6051;
    if (vView.w != 0.0)
    {
        _6051 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
    }
    else
    {
        _6051 = 1.0;
    }
    vec4 _6121 = vec4(SceneEnvironment_1.gFogColor.xyz, _6051);
    vec3 _6076 = clamp(_6150.xyz, vec3(0.0), vec3(1.0));
    vec3 _6082 = abs(_6076);
    vec3 _6084 = _6082 * vec3(0.077399380505084991455078125);
    vec3 _6089 = pow((_6082 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _6077;
    if (_6082.x <= 0.040449999272823333740234375)
    {
        _6077 = _6084.x;
    }
    else
    {
        _6077 = _6089.x;
    }
    float _6078;
    if (_6082.y <= 0.040449999272823333740234375)
    {
        _6078 = _6084.y;
    }
    else
    {
        _6078 = _6089.y;
    }
    float _6079;
    if (_6082.z <= 0.040449999272823333740234375)
    {
        _6079 = _6084.z;
    }
    else
    {
        _6079 = _6089.z;
    }
    rhi_FragColor = _6119;
    rhi_FragColor1 = _6120;
    rhi_FragColor2 = _6121;
    rhi_FragColor3 = vec4(vec3(ivec3(sign(_6076))) * vec3(_6077, _6078, _6079), 1.0);
}

