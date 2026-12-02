#version 330
// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (PSGBufferVariant), не править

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
    vec4 _1520;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        _1520 = vDiffuse;
    }
    else
    {
        _1520 = SceneMaterial_1.gMatDiffuse;
    }
    bool _1552 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    bool _1553 = STAGES > 0;
    vec4 _1538;
    if (_1553)
    {
        if (S0_TEX != 0)
        {
            vec2 _1764;
            if (S0_UV == 1)
            {
                _1764 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _1764 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _1764 = vUv3;
                    }
                    else
                    {
                        _1764 = vUv0;
                    }
                }
            }
            _1538 = texture(tex0, _1764);
        }
        else
        {
            _1538 = vec4(1.0);
        }
    }
    else
    {
        _1538 = vec4(1.0);
    }
    bool _1565 = STAGES > 1;
    vec4 _1539;
    vec2 _1540;
    if (_1565)
    {
        if (S1_TEX != 0)
        {
            vec2 _1784;
            if (S1_UV == 1)
            {
                _1784 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _1784 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _1784 = vUv3;
                    }
                    else
                    {
                        _1784 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _1804;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _1823 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _1826 = cos(_1823) * SceneMaterial_1.gStageBump.data[0].x;
                        float _1828 = sin(_1823) * SceneMaterial_1.gStageBump.data[0].x;
                        _1804 = vec4(_1826, _1828, -_1828, _1826);
                    }
                    else
                    {
                        _1804 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _1840 = ((_1538.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _1842 = _1840.x;
                    float _1845 = _1840.y;
                    _1540 = _1784 + vec2((_1804.x * _1842) + (_1804.z * _1845), (_1804.y * _1842) + (_1804.w * _1845));
                }
                else
                {
                    _1540 = _1784;
                }
            }
            else
            {
                _1540 = _1784;
            }
            _1539 = texture(tex1, _1540);
        }
        else
        {
            _1539 = vec4(1.0);
        }
    }
    else
    {
        _1539 = vec4(1.0);
    }
    bool _1590 = STAGES > 2;
    vec4 _1541;
    if (_1590)
    {
        if (S2_TEX != 0)
        {
            vec2 _1854;
            if (S2_UV == 1)
            {
                _1854 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _1854 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _1854 = vUv3;
                    }
                    else
                    {
                        _1854 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _1874;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _1893 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _1896 = cos(_1893) * SceneMaterial_1.gStageBump.data[1].x;
                        float _1898 = sin(_1893) * SceneMaterial_1.gStageBump.data[1].x;
                        _1874 = vec4(_1896, _1898, -_1898, _1896);
                    }
                    else
                    {
                        _1874 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _1910 = ((_1539.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _1912 = _1910.x;
                    float _1915 = _1910.y;
                    _1540 = _1854 + vec2((_1874.x * _1912) + (_1874.z * _1915), (_1874.y * _1912) + (_1874.w * _1915));
                }
                else
                {
                    _1540 = _1854;
                }
            }
            else
            {
                _1540 = _1854;
            }
            _1541 = texture(tex2, _1540);
        }
        else
        {
            _1541 = vec4(1.0);
        }
    }
    else
    {
        _1541 = vec4(1.0);
    }
    bool _1615 = STAGES > 3;
    vec4 _1542;
    if (_1615)
    {
        if (S3_TEX != 0)
        {
            vec2 _1924;
            if (S3_UV == 1)
            {
                _1924 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _1924 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _1924 = vUv3;
                    }
                    else
                    {
                        _1924 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _1944;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _1963 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _1966 = cos(_1963) * SceneMaterial_1.gStageBump.data[2].x;
                        float _1968 = sin(_1963) * SceneMaterial_1.gStageBump.data[2].x;
                        _1944 = vec4(_1966, _1968, -_1968, _1966);
                    }
                    else
                    {
                        _1944 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _1980 = ((_1541.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _1982 = _1980.x;
                    float _1985 = _1980.y;
                    _1540 = _1924 + vec2((_1944.x * _1982) + (_1944.z * _1985), (_1944.y * _1982) + (_1944.w * _1985));
                }
                else
                {
                    _1540 = _1924;
                }
            }
            else
            {
                _1540 = _1924;
            }
            _1542 = texture(tex3, _1540);
        }
        else
        {
            _1542 = vec4(1.0);
        }
    }
    else
    {
        _1542 = vec4(1.0);
    }
    if (_1553)
    {
        if (S0_TEX == 2)
        {
            if (_1538.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_1565)
    {
        if (S1_TEX == 2)
        {
            if (_1539.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_1590)
    {
        if (S2_TEX == 2)
        {
            if (_1541.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_1615)
    {
        if (S3_TEX == 2)
        {
            if (_1542.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _1543;
    if (_1552)
    {
        _1543 = S0_COLOR_OP != 22;
    }
    else
    {
        _1543 = false;
    }
    vec4 _1994;
    if (_1543)
    {
        vec3 _2043 = clamp(_1538.xyz, vec3(0.0), vec3(1.0));
        vec3 _2011 = _2043 * 12.9200000762939453125;
        vec3 _2015 = (pow(_2043, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2005;
        if (_2043.x <= 0.003130800090730190277099609375)
        {
            _2005 = _2011.x;
        }
        else
        {
            _2005 = _2015.x;
        }
        float _2006;
        if (_2043.y <= 0.003130800090730190277099609375)
        {
            _2006 = _2011.y;
        }
        else
        {
            _2006 = _2015.y;
        }
        float _2007;
        if (_2043.z <= 0.003130800090730190277099609375)
        {
            _2007 = _2011.z;
        }
        else
        {
            _2007 = _2015.z;
        }
        _1994 = vec4(vec3(_2005, _2006, _2007), _1538.w);
    }
    else
    {
        _1994 = _1538;
    }
    bool _2044;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2044 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _2044 = false;
    }
    vec4 _2045;
    if (_2044)
    {
        _2045 = vec4(0.0, 0.0, 0.0, _1994.w);
    }
    else
    {
        _2045 = _1994;
    }
    if (_1552)
    {
        _1543 = S1_COLOR_OP != 22;
    }
    else
    {
        _1543 = false;
    }
    vec4 _2072;
    if (_1543)
    {
        vec3 _2121 = clamp(_1539.xyz, vec3(0.0), vec3(1.0));
        vec3 _2089 = _2121 * 12.9200000762939453125;
        vec3 _2093 = (pow(_2121, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2083;
        if (_2121.x <= 0.003130800090730190277099609375)
        {
            _2083 = _2089.x;
        }
        else
        {
            _2083 = _2093.x;
        }
        float _2084;
        if (_2121.y <= 0.003130800090730190277099609375)
        {
            _2084 = _2089.y;
        }
        else
        {
            _2084 = _2093.y;
        }
        float _2085;
        if (_2121.z <= 0.003130800090730190277099609375)
        {
            _2085 = _2089.z;
        }
        else
        {
            _2085 = _2093.z;
        }
        _2072 = vec4(vec3(_2083, _2084, _2085), _1539.w);
    }
    else
    {
        _2072 = _1539;
    }
    bool _2122;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2122 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _2122 = false;
    }
    vec4 _2123;
    if (_2122)
    {
        _2123 = vec4(0.0, 0.0, 0.0, _2072.w);
    }
    else
    {
        _2123 = _2072;
    }
    if (_1552)
    {
        _1543 = S2_COLOR_OP != 22;
    }
    else
    {
        _1543 = false;
    }
    vec4 _2150;
    if (_1543)
    {
        vec3 _2199 = clamp(_1541.xyz, vec3(0.0), vec3(1.0));
        vec3 _2167 = _2199 * 12.9200000762939453125;
        vec3 _2171 = (pow(_2199, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2161;
        if (_2199.x <= 0.003130800090730190277099609375)
        {
            _2161 = _2167.x;
        }
        else
        {
            _2161 = _2171.x;
        }
        float _2162;
        if (_2199.y <= 0.003130800090730190277099609375)
        {
            _2162 = _2167.y;
        }
        else
        {
            _2162 = _2171.y;
        }
        float _2163;
        if (_2199.z <= 0.003130800090730190277099609375)
        {
            _2163 = _2167.z;
        }
        else
        {
            _2163 = _2171.z;
        }
        _2150 = vec4(vec3(_2161, _2162, _2163), _1541.w);
    }
    else
    {
        _2150 = _1541;
    }
    bool _2200;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2200 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _2200 = false;
    }
    vec4 _2201;
    if (_2200)
    {
        _2201 = vec4(0.0, 0.0, 0.0, _2150.w);
    }
    else
    {
        _2201 = _2150;
    }
    vec4 _2228;
    if (_1552)
    {
        vec3 _2277 = clamp(_1542.xyz, vec3(0.0), vec3(1.0));
        vec3 _2245 = _2277 * 12.9200000762939453125;
        vec3 _2249 = (pow(_2277, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2239;
        if (_2277.x <= 0.003130800090730190277099609375)
        {
            _2239 = _2245.x;
        }
        else
        {
            _2239 = _2249.x;
        }
        float _2240;
        if (_2277.y <= 0.003130800090730190277099609375)
        {
            _2240 = _2245.y;
        }
        else
        {
            _2240 = _2249.y;
        }
        float _2241;
        if (_2277.z <= 0.003130800090730190277099609375)
        {
            _2241 = _2245.z;
        }
        else
        {
            _2241 = _2249.z;
        }
        _2228 = vec4(vec3(_2239, _2240, _2241), _1542.w);
    }
    else
    {
        _2228 = _1542;
    }
    bool _2278;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2278 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _2278 = false;
    }
    vec4 _2279;
    if (_2278)
    {
        _2279 = vec4(0.0, 0.0, 0.0, _2228.w);
    }
    else
    {
        _2279 = _2228;
    }
    if (_1565)
    {
        _1543 = S1_TEX != 0;
    }
    else
    {
        _1543 = false;
    }
    if (_1543)
    {
        _1543 = S1_COLOR_OP != 22;
    }
    else
    {
        _1543 = false;
    }
    if (_1543)
    {
        _1543 = (SceneMaterial_1.gMatFlags.w & 256) != 0;
    }
    else
    {
        _1543 = false;
    }
    vec4 _1544;
    if (_1543)
    {
        vec4 _2307;
        do
        {
            if ((SceneMaterial_1.gMatFlags.w & 256) == 0)
            {
                _2307 = _1539;
                break;
            }
            bool _2319 = _1539.w > 0.5;
            vec3 _2308;
            if (_2319)
            {
                _2308 = vec3(SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z, SceneEnvironment_1.gDialParams.z);
            }
            else
            {
                _2308 = SceneEnvironment_1.gDialTint.xyz * SceneEnvironment_1.gDialParams.y;
            }
            vec3 _2339 = _2308;
            vec3 _2340 = _1539.xyz * _2339;
            float _2346 = max(max(_2340.x, _2340.y), max(_2340.z, 0.001000000047497451305389404296875));
            vec3 _2353 = _2340 * ((0.800000011920928955078125 * (1.0 - exp(_2346 * (-1.25)))) / _2346);
            if (!_2319)
            {
                _2308 = _2353 + (SceneEnvironment_1.gDialTint.xyz * ((SceneEnvironment_1.gDialParams.x * _1539.w) * (1.0 - dot(_2045.xyz, vec3(0.2989999949932098388671875, 0.58700001239776611328125, 0.114000000059604644775390625)))));
            }
            else
            {
                _2308 = _2353;
            }
            _2307 = vec4(_2308 * SceneEnvironment_1.gDialTint.w, _1539.w);
            break;
        } while(false);
        _1544 = _2307;
    }
    else
    {
        _1544 = _2123;
    }
    if (lit)
    {
        _1538 = _1520;
    }
    else
    {
        _1538 = vDiffuse;
    }
    vec4 _2380;
    if (STAGES > 0)
    {
        int _2420 = S0_COLOR_ARG1 & 15;
        vec4 _2417;
        if (_2420 == 0)
        {
            _2417 = _1538;
        }
        else
        {
            if (_2420 == 2)
            {
                _2417 = _2045;
            }
            else
            {
                if (_2420 == 3)
                {
                    _2417 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2417 = _1538;
                }
            }
        }
        int _2437 = S0_COLOR_ARG2 & 15;
        vec4 _2434;
        if (_2437 == 0)
        {
            _2434 = _1538;
        }
        else
        {
            if (_2437 == 2)
            {
                _2434 = _2045;
            }
            else
            {
                if (_2437 == 3)
                {
                    _2434 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2434 = _1538;
                }
            }
        }
        vec4 _2451;
        if (S0_COLOR_OP == 2)
        {
            _2451 = _2417;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _2451 = _2434;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _2451 = _2417 * _2434;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _2451 = (_2417 * _2434) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _2451 = _2417 + _2434;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _2451 = mix(_2434, _2417, vec4(_2045.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _2451 = mix(_2434, _2417, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _2451 = mix(_2434, _2417, vec4(_1538.w));
                                    }
                                    else
                                    {
                                        _2451 = _1538;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _2503 = S0_ALPHA_ARG1 & 15;
        vec4 _2500;
        if (_2503 == 0)
        {
            _2500 = _1538;
        }
        else
        {
            if (_2503 == 2)
            {
                _2500 = _2045;
            }
            else
            {
                if (_2503 == 3)
                {
                    _2500 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2500 = _1538;
                }
            }
        }
        int _2520 = S0_ALPHA_ARG2 & 15;
        vec4 _2517;
        if (_2520 == 0)
        {
            _2517 = _1538;
        }
        else
        {
            if (_2520 == 2)
            {
                _2517 = _2045;
            }
            else
            {
                if (_2520 == 3)
                {
                    _2517 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2517 = _1538;
                }
            }
        }
        vec4 _2534;
        if (S0_ALPHA_OP == 2)
        {
            _2534 = _2500;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _2534 = _2517;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _2534 = _2500 * _2517;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _2534 = (_2500 * _2517) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _2534 = _2500 + _2517;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _2534 = mix(_2517, _2500, vec4(_2045.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _2534 = mix(_2517, _2500, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _2534 = mix(_2517, _2500, vec4(_1538.w));
                                    }
                                    else
                                    {
                                        _2534 = _1538;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2380 = vec4(_2451.xyz, _2534.w);
    }
    else
    {
        _2380 = _1538;
    }
    if (STAGES > 1)
    {
        int _2597 = S1_COLOR_ARG1 & 15;
        vec4 _2594;
        if (_2597 == 0)
        {
            _2594 = _1538;
        }
        else
        {
            if (_2597 == 2)
            {
                _2594 = _1544;
            }
            else
            {
                if (_2597 == 3)
                {
                    _2594 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2594 = _2380;
                }
            }
        }
        int _2614 = S1_COLOR_ARG2 & 15;
        vec4 _2611;
        if (_2614 == 0)
        {
            _2611 = _1538;
        }
        else
        {
            if (_2614 == 2)
            {
                _2611 = _1544;
            }
            else
            {
                if (_2614 == 3)
                {
                    _2611 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2611 = _2380;
                }
            }
        }
        vec4 _2628;
        if (S1_COLOR_OP == 2)
        {
            _2628 = _2594;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _2628 = _2611;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _2628 = _2594 * _2611;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _2628 = (_2594 * _2611) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _2628 = _2594 + _2611;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _2628 = mix(_2611, _2594, vec4(_1544.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _2628 = mix(_2611, _2594, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _2628 = mix(_2611, _2594, vec4(_2380.w));
                                    }
                                    else
                                    {
                                        _2628 = _2380;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _2680 = S1_ALPHA_ARG1 & 15;
        vec4 _2677;
        if (_2680 == 0)
        {
            _2677 = _1538;
        }
        else
        {
            if (_2680 == 2)
            {
                _2677 = _1544;
            }
            else
            {
                if (_2680 == 3)
                {
                    _2677 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2677 = _2380;
                }
            }
        }
        int _2697 = S1_ALPHA_ARG2 & 15;
        vec4 _2694;
        if (_2697 == 0)
        {
            _2694 = _1538;
        }
        else
        {
            if (_2697 == 2)
            {
                _2694 = _1544;
            }
            else
            {
                if (_2697 == 3)
                {
                    _2694 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2694 = _2380;
                }
            }
        }
        vec4 _2711;
        if (S1_ALPHA_OP == 2)
        {
            _2711 = _2677;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _2711 = _2694;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _2711 = _2677 * _2694;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _2711 = (_2677 * _2694) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _2711 = _2677 + _2694;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _2711 = mix(_2694, _2677, vec4(_1544.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _2711 = mix(_2694, _2677, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _2711 = mix(_2694, _2677, vec4(_2380.w));
                                    }
                                    else
                                    {
                                        _2711 = _2380;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2380 = vec4(_2628.xyz, _2711.w);
    }
    if (STAGES > 2)
    {
        int _2774 = S2_COLOR_ARG1 & 15;
        vec4 _2771;
        if (_2774 == 0)
        {
            _2771 = _1538;
        }
        else
        {
            if (_2774 == 2)
            {
                _2771 = _2201;
            }
            else
            {
                if (_2774 == 3)
                {
                    _2771 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2771 = _2380;
                }
            }
        }
        int _2791 = S2_COLOR_ARG2 & 15;
        vec4 _2788;
        if (_2791 == 0)
        {
            _2788 = _1538;
        }
        else
        {
            if (_2791 == 2)
            {
                _2788 = _2201;
            }
            else
            {
                if (_2791 == 3)
                {
                    _2788 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2788 = _2380;
                }
            }
        }
        vec4 _2805;
        if (S2_COLOR_OP == 2)
        {
            _2805 = _2771;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _2805 = _2788;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _2805 = _2771 * _2788;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _2805 = (_2771 * _2788) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _2805 = _2771 + _2788;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _2805 = mix(_2788, _2771, vec4(_2201.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _2805 = mix(_2788, _2771, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _2805 = mix(_2788, _2771, vec4(_2380.w));
                                    }
                                    else
                                    {
                                        _2805 = _2380;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _2857 = S2_ALPHA_ARG1 & 15;
        vec4 _2854;
        if (_2857 == 0)
        {
            _2854 = _1538;
        }
        else
        {
            if (_2857 == 2)
            {
                _2854 = _2201;
            }
            else
            {
                if (_2857 == 3)
                {
                    _2854 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2854 = _2380;
                }
            }
        }
        int _2874 = S2_ALPHA_ARG2 & 15;
        vec4 _2871;
        if (_2874 == 0)
        {
            _2871 = _1538;
        }
        else
        {
            if (_2874 == 2)
            {
                _2871 = _2201;
            }
            else
            {
                if (_2874 == 3)
                {
                    _2871 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2871 = _2380;
                }
            }
        }
        vec4 _2888;
        if (S2_ALPHA_OP == 2)
        {
            _2888 = _2854;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _2888 = _2871;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _2888 = _2854 * _2871;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _2888 = (_2854 * _2871) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _2888 = _2854 + _2871;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _2888 = mix(_2871, _2854, vec4(_2201.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _2888 = mix(_2871, _2854, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _2888 = mix(_2871, _2854, vec4(_2380.w));
                                    }
                                    else
                                    {
                                        _2888 = _2380;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2380 = vec4(_2805.xyz, _2888.w);
    }
    if (STAGES > 3)
    {
        int _2951 = S3_COLOR_ARG1 & 15;
        vec4 _2948;
        if (_2951 == 0)
        {
            _2948 = _1538;
        }
        else
        {
            if (_2951 == 2)
            {
                _2948 = _2279;
            }
            else
            {
                if (_2951 == 3)
                {
                    _2948 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2948 = _2380;
                }
            }
        }
        int _2968 = S3_COLOR_ARG2 & 15;
        vec4 _2965;
        if (_2968 == 0)
        {
            _2965 = _1538;
        }
        else
        {
            if (_2968 == 2)
            {
                _2965 = _2279;
            }
            else
            {
                if (_2968 == 3)
                {
                    _2965 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2965 = _2380;
                }
            }
        }
        vec4 _2982;
        if (S3_COLOR_OP == 2)
        {
            _2982 = _2948;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _2982 = _2965;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _2982 = _2948 * _2965;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _2982 = (_2948 * _2965) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _2982 = _2948 + _2965;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _2982 = mix(_2965, _2948, vec4(_2279.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _2982 = mix(_2965, _2948, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _2982 = mix(_2965, _2948, vec4(_2380.w));
                                    }
                                    else
                                    {
                                        _2982 = _2380;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _3034 = S3_ALPHA_ARG1 & 15;
        vec4 _3031;
        if (_3034 == 0)
        {
            _3031 = _1538;
        }
        else
        {
            if (_3034 == 2)
            {
                _3031 = _2279;
            }
            else
            {
                if (_3034 == 3)
                {
                    _3031 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3031 = _2380;
                }
            }
        }
        int _3051 = S3_ALPHA_ARG2 & 15;
        vec4 _3048;
        if (_3051 == 0)
        {
            _3048 = _1538;
        }
        else
        {
            if (_3051 == 2)
            {
                _3048 = _2279;
            }
            else
            {
                if (_3051 == 3)
                {
                    _3048 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _3048 = _2380;
                }
            }
        }
        vec4 _3065;
        if (S3_ALPHA_OP == 2)
        {
            _3065 = _3031;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _3065 = _3048;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _3065 = _3031 * _3048;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _3065 = (_3031 * _3048) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _3065 = _3031 + _3048;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _3065 = mix(_3048, _3031, vec4(_2279.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _3065 = mix(_3048, _3031, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _3065 = mix(_3048, _3031, vec4(_2380.w));
                                    }
                                    else
                                    {
                                        _3065 = _2380;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2380 = vec4(_2982.xyz, _3065.w);
    }
    vec4 _5023 = _2380;
    vec4 _5024 = _2380;
    vec4 _5025 = _2380;
    if (lit)
    {
        vec4 _1744 = vec4(0.0, 0.0, 0.0, _1520.w);
        vec4 _3114;
        if (STAGES > 0)
        {
            int _3154 = S0_COLOR_ARG1 & 15;
            vec4 _3151;
            if (_3154 == 0)
            {
                _3151 = _1744;
            }
            else
            {
                if (_3154 == 2)
                {
                    _3151 = _2045;
                }
                else
                {
                    if (_3154 == 3)
                    {
                        _3151 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3151 = _1744;
                    }
                }
            }
            int _3171 = S0_COLOR_ARG2 & 15;
            vec4 _3168;
            if (_3171 == 0)
            {
                _3168 = _1744;
            }
            else
            {
                if (_3171 == 2)
                {
                    _3168 = _2045;
                }
                else
                {
                    if (_3171 == 3)
                    {
                        _3168 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3168 = _1744;
                    }
                }
            }
            vec4 _3185;
            if (S0_COLOR_OP == 2)
            {
                _3185 = _3151;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _3185 = _3168;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _3185 = _3151 * _3168;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _3185 = (_3151 * _3168) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _3185 = _3151 + _3168;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _3185 = mix(_3168, _3151, vec4(_2045.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _3185 = mix(_3168, _3151, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _3185 = mix(_3168, _3151, vec4(_1520.w));
                                        }
                                        else
                                        {
                                            _3185 = _1744;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3237 = S0_ALPHA_ARG1 & 15;
            vec4 _3234;
            if (_3237 == 0)
            {
                _3234 = _1744;
            }
            else
            {
                if (_3237 == 2)
                {
                    _3234 = _2045;
                }
                else
                {
                    if (_3237 == 3)
                    {
                        _3234 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3234 = _1744;
                    }
                }
            }
            int _3254 = S0_ALPHA_ARG2 & 15;
            vec4 _3251;
            if (_3254 == 0)
            {
                _3251 = _1744;
            }
            else
            {
                if (_3254 == 2)
                {
                    _3251 = _2045;
                }
                else
                {
                    if (_3254 == 3)
                    {
                        _3251 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3251 = _1744;
                    }
                }
            }
            vec4 _3268;
            if (S0_ALPHA_OP == 2)
            {
                _3268 = _3234;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _3268 = _3251;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _3268 = _3234 * _3251;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _3268 = (_3234 * _3251) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _3268 = _3234 + _3251;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _3268 = mix(_3251, _3234, vec4(_2045.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _3268 = mix(_3251, _3234, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _3268 = mix(_3251, _3234, vec4(_1520.w));
                                        }
                                        else
                                        {
                                            _3268 = _1744;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3114 = vec4(_3185.xyz, _3268.w);
        }
        else
        {
            _3114 = _1744;
        }
        if (STAGES > 1)
        {
            int _3331 = S1_COLOR_ARG1 & 15;
            vec4 _3328;
            if (_3331 == 0)
            {
                _3328 = _1744;
            }
            else
            {
                if (_3331 == 2)
                {
                    _3328 = _1544;
                }
                else
                {
                    if (_3331 == 3)
                    {
                        _3328 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3328 = _3114;
                    }
                }
            }
            int _3348 = S1_COLOR_ARG2 & 15;
            vec4 _3345;
            if (_3348 == 0)
            {
                _3345 = _1744;
            }
            else
            {
                if (_3348 == 2)
                {
                    _3345 = _1544;
                }
                else
                {
                    if (_3348 == 3)
                    {
                        _3345 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3345 = _3114;
                    }
                }
            }
            vec4 _3362;
            if (S1_COLOR_OP == 2)
            {
                _3362 = _3328;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _3362 = _3345;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _3362 = _3328 * _3345;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _3362 = (_3328 * _3345) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _3362 = _3328 + _3345;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _3362 = mix(_3345, _3328, vec4(_1544.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _3362 = mix(_3345, _3328, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _3362 = mix(_3345, _3328, vec4(_3114.w));
                                        }
                                        else
                                        {
                                            _3362 = _3114;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3414 = S1_ALPHA_ARG1 & 15;
            vec4 _3411;
            if (_3414 == 0)
            {
                _3411 = _1744;
            }
            else
            {
                if (_3414 == 2)
                {
                    _3411 = _1544;
                }
                else
                {
                    if (_3414 == 3)
                    {
                        _3411 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3411 = _3114;
                    }
                }
            }
            int _3431 = S1_ALPHA_ARG2 & 15;
            vec4 _3428;
            if (_3431 == 0)
            {
                _3428 = _1744;
            }
            else
            {
                if (_3431 == 2)
                {
                    _3428 = _1544;
                }
                else
                {
                    if (_3431 == 3)
                    {
                        _3428 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3428 = _3114;
                    }
                }
            }
            vec4 _3445;
            if (S1_ALPHA_OP == 2)
            {
                _3445 = _3411;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _3445 = _3428;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _3445 = _3411 * _3428;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _3445 = (_3411 * _3428) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _3445 = _3411 + _3428;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _3445 = mix(_3428, _3411, vec4(_1544.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _3445 = mix(_3428, _3411, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _3445 = mix(_3428, _3411, vec4(_3114.w));
                                        }
                                        else
                                        {
                                            _3445 = _3114;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3114 = vec4(_3362.xyz, _3445.w);
        }
        if (STAGES > 2)
        {
            int _3508 = S2_COLOR_ARG1 & 15;
            vec4 _3505;
            if (_3508 == 0)
            {
                _3505 = _1744;
            }
            else
            {
                if (_3508 == 2)
                {
                    _3505 = _2201;
                }
                else
                {
                    if (_3508 == 3)
                    {
                        _3505 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3505 = _3114;
                    }
                }
            }
            int _3525 = S2_COLOR_ARG2 & 15;
            vec4 _3522;
            if (_3525 == 0)
            {
                _3522 = _1744;
            }
            else
            {
                if (_3525 == 2)
                {
                    _3522 = _2201;
                }
                else
                {
                    if (_3525 == 3)
                    {
                        _3522 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3522 = _3114;
                    }
                }
            }
            vec4 _3539;
            if (S2_COLOR_OP == 2)
            {
                _3539 = _3505;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _3539 = _3522;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _3539 = _3505 * _3522;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _3539 = (_3505 * _3522) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _3539 = _3505 + _3522;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _3539 = mix(_3522, _3505, vec4(_2201.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _3539 = mix(_3522, _3505, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _3539 = mix(_3522, _3505, vec4(_3114.w));
                                        }
                                        else
                                        {
                                            _3539 = _3114;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3591 = S2_ALPHA_ARG1 & 15;
            vec4 _3588;
            if (_3591 == 0)
            {
                _3588 = _1744;
            }
            else
            {
                if (_3591 == 2)
                {
                    _3588 = _2201;
                }
                else
                {
                    if (_3591 == 3)
                    {
                        _3588 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3588 = _3114;
                    }
                }
            }
            int _3608 = S2_ALPHA_ARG2 & 15;
            vec4 _3605;
            if (_3608 == 0)
            {
                _3605 = _1744;
            }
            else
            {
                if (_3608 == 2)
                {
                    _3605 = _2201;
                }
                else
                {
                    if (_3608 == 3)
                    {
                        _3605 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3605 = _3114;
                    }
                }
            }
            vec4 _3622;
            if (S2_ALPHA_OP == 2)
            {
                _3622 = _3588;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _3622 = _3605;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _3622 = _3588 * _3605;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _3622 = (_3588 * _3605) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _3622 = _3588 + _3605;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _3622 = mix(_3605, _3588, vec4(_2201.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _3622 = mix(_3605, _3588, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _3622 = mix(_3605, _3588, vec4(_3114.w));
                                        }
                                        else
                                        {
                                            _3622 = _3114;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3114 = vec4(_3539.xyz, _3622.w);
        }
        if (STAGES > 3)
        {
            int _3685 = S3_COLOR_ARG1 & 15;
            vec4 _3682;
            if (_3685 == 0)
            {
                _3682 = _1744;
            }
            else
            {
                if (_3685 == 2)
                {
                    _3682 = _2279;
                }
                else
                {
                    if (_3685 == 3)
                    {
                        _3682 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3682 = _3114;
                    }
                }
            }
            int _3702 = S3_COLOR_ARG2 & 15;
            vec4 _3699;
            if (_3702 == 0)
            {
                _3699 = _1744;
            }
            else
            {
                if (_3702 == 2)
                {
                    _3699 = _2279;
                }
                else
                {
                    if (_3702 == 3)
                    {
                        _3699 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3699 = _3114;
                    }
                }
            }
            vec4 _3716;
            if (S3_COLOR_OP == 2)
            {
                _3716 = _3682;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _3716 = _3699;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _3716 = _3682 * _3699;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _3716 = (_3682 * _3699) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _3716 = _3682 + _3699;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _3716 = mix(_3699, _3682, vec4(_2279.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _3716 = mix(_3699, _3682, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _3716 = mix(_3699, _3682, vec4(_3114.w));
                                        }
                                        else
                                        {
                                            _3716 = _3114;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3768 = S3_ALPHA_ARG1 & 15;
            vec4 _3765;
            if (_3768 == 0)
            {
                _3765 = _1744;
            }
            else
            {
                if (_3768 == 2)
                {
                    _3765 = _2279;
                }
                else
                {
                    if (_3768 == 3)
                    {
                        _3765 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3765 = _3114;
                    }
                }
            }
            int _3785 = S3_ALPHA_ARG2 & 15;
            vec4 _3782;
            if (_3785 == 0)
            {
                _3782 = _1744;
            }
            else
            {
                if (_3785 == 2)
                {
                    _3782 = _2279;
                }
                else
                {
                    if (_3785 == 3)
                    {
                        _3782 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3782 = _3114;
                    }
                }
            }
            vec4 _3799;
            if (S3_ALPHA_OP == 2)
            {
                _3799 = _3765;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _3799 = _3782;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _3799 = _3765 * _3782;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _3799 = (_3765 * _3782) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _3799 = _3765 + _3782;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _3799 = mix(_3782, _3765, vec4(_2279.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _3799 = mix(_3782, _3765, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _3799 = mix(_3782, _3765, vec4(_3114.w));
                                        }
                                        else
                                        {
                                            _3799 = _3114;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3114 = vec4(_3716.xyz, _3799.w);
        }
        _5024 = _3114;
        vec4 _3849;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _3849 = vec4(clamp(_1520.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _1520.w);
                break;
            }
            _3849 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _1520.w);
            break;
        } while(false);
        vec4 _3893;
        if (STAGES > 0)
        {
            int _3933 = S0_COLOR_ARG1 & 15;
            vec4 _3930;
            if (_3933 == 0)
            {
                _3930 = _3849;
            }
            else
            {
                if (_3933 == 2)
                {
                    _3930 = _2045;
                }
                else
                {
                    if (_3933 == 3)
                    {
                        _3930 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3930 = _3849;
                    }
                }
            }
            int _3950 = S0_COLOR_ARG2 & 15;
            vec4 _3947;
            if (_3950 == 0)
            {
                _3947 = _3849;
            }
            else
            {
                if (_3950 == 2)
                {
                    _3947 = _2045;
                }
                else
                {
                    if (_3950 == 3)
                    {
                        _3947 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3947 = _3849;
                    }
                }
            }
            vec4 _3964;
            if (S0_COLOR_OP == 2)
            {
                _3964 = _3930;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _3964 = _3947;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _3964 = _3930 * _3947;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _3964 = (_3930 * _3947) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _3964 = _3930 + _3947;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _3964 = mix(_3947, _3930, vec4(_2045.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _3964 = mix(_3947, _3930, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _3964 = mix(_3947, _3930, vec4(_3849.w));
                                        }
                                        else
                                        {
                                            _3964 = _3849;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4016 = S0_ALPHA_ARG1 & 15;
            vec4 _4013;
            if (_4016 == 0)
            {
                _4013 = _3849;
            }
            else
            {
                if (_4016 == 2)
                {
                    _4013 = _2045;
                }
                else
                {
                    if (_4016 == 3)
                    {
                        _4013 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4013 = _3849;
                    }
                }
            }
            int _4033 = S0_ALPHA_ARG2 & 15;
            vec4 _4030;
            if (_4033 == 0)
            {
                _4030 = _3849;
            }
            else
            {
                if (_4033 == 2)
                {
                    _4030 = _2045;
                }
                else
                {
                    if (_4033 == 3)
                    {
                        _4030 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4030 = _3849;
                    }
                }
            }
            vec4 _4047;
            if (S0_ALPHA_OP == 2)
            {
                _4047 = _4013;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _4047 = _4030;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _4047 = _4013 * _4030;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _4047 = (_4013 * _4030) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _4047 = _4013 + _4030;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _4047 = mix(_4030, _4013, vec4(_2045.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _4047 = mix(_4030, _4013, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _4047 = mix(_4030, _4013, vec4(_3849.w));
                                        }
                                        else
                                        {
                                            _4047 = _3849;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3893 = vec4(_3964.xyz, _4047.w);
        }
        else
        {
            _3893 = _3849;
        }
        if (STAGES > 1)
        {
            int _4110 = S1_COLOR_ARG1 & 15;
            vec4 _4107;
            if (_4110 == 0)
            {
                _4107 = _3849;
            }
            else
            {
                if (_4110 == 2)
                {
                    _4107 = _1544;
                }
                else
                {
                    if (_4110 == 3)
                    {
                        _4107 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4107 = _3893;
                    }
                }
            }
            int _4127 = S1_COLOR_ARG2 & 15;
            vec4 _4124;
            if (_4127 == 0)
            {
                _4124 = _3849;
            }
            else
            {
                if (_4127 == 2)
                {
                    _4124 = _1544;
                }
                else
                {
                    if (_4127 == 3)
                    {
                        _4124 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4124 = _3893;
                    }
                }
            }
            vec4 _4141;
            if (S1_COLOR_OP == 2)
            {
                _4141 = _4107;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _4141 = _4124;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _4141 = _4107 * _4124;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _4141 = (_4107 * _4124) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _4141 = _4107 + _4124;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _4141 = mix(_4124, _4107, vec4(_1544.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _4141 = mix(_4124, _4107, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _4141 = mix(_4124, _4107, vec4(_3893.w));
                                        }
                                        else
                                        {
                                            _4141 = _3893;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4193 = S1_ALPHA_ARG1 & 15;
            vec4 _4190;
            if (_4193 == 0)
            {
                _4190 = _3849;
            }
            else
            {
                if (_4193 == 2)
                {
                    _4190 = _1544;
                }
                else
                {
                    if (_4193 == 3)
                    {
                        _4190 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4190 = _3893;
                    }
                }
            }
            int _4210 = S1_ALPHA_ARG2 & 15;
            vec4 _4207;
            if (_4210 == 0)
            {
                _4207 = _3849;
            }
            else
            {
                if (_4210 == 2)
                {
                    _4207 = _1544;
                }
                else
                {
                    if (_4210 == 3)
                    {
                        _4207 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4207 = _3893;
                    }
                }
            }
            vec4 _4224;
            if (S1_ALPHA_OP == 2)
            {
                _4224 = _4190;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _4224 = _4207;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _4224 = _4190 * _4207;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _4224 = (_4190 * _4207) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _4224 = _4190 + _4207;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _4224 = mix(_4207, _4190, vec4(_1544.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _4224 = mix(_4207, _4190, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _4224 = mix(_4207, _4190, vec4(_3893.w));
                                        }
                                        else
                                        {
                                            _4224 = _3893;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3893 = vec4(_4141.xyz, _4224.w);
        }
        if (STAGES > 2)
        {
            int _4287 = S2_COLOR_ARG1 & 15;
            vec4 _4284;
            if (_4287 == 0)
            {
                _4284 = _3849;
            }
            else
            {
                if (_4287 == 2)
                {
                    _4284 = _2201;
                }
                else
                {
                    if (_4287 == 3)
                    {
                        _4284 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4284 = _3893;
                    }
                }
            }
            int _4304 = S2_COLOR_ARG2 & 15;
            vec4 _4301;
            if (_4304 == 0)
            {
                _4301 = _3849;
            }
            else
            {
                if (_4304 == 2)
                {
                    _4301 = _2201;
                }
                else
                {
                    if (_4304 == 3)
                    {
                        _4301 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4301 = _3893;
                    }
                }
            }
            vec4 _4318;
            if (S2_COLOR_OP == 2)
            {
                _4318 = _4284;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _4318 = _4301;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _4318 = _4284 * _4301;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _4318 = (_4284 * _4301) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _4318 = _4284 + _4301;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _4318 = mix(_4301, _4284, vec4(_2201.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _4318 = mix(_4301, _4284, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _4318 = mix(_4301, _4284, vec4(_3893.w));
                                        }
                                        else
                                        {
                                            _4318 = _3893;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4370 = S2_ALPHA_ARG1 & 15;
            vec4 _4367;
            if (_4370 == 0)
            {
                _4367 = _3849;
            }
            else
            {
                if (_4370 == 2)
                {
                    _4367 = _2201;
                }
                else
                {
                    if (_4370 == 3)
                    {
                        _4367 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4367 = _3893;
                    }
                }
            }
            int _4387 = S2_ALPHA_ARG2 & 15;
            vec4 _4384;
            if (_4387 == 0)
            {
                _4384 = _3849;
            }
            else
            {
                if (_4387 == 2)
                {
                    _4384 = _2201;
                }
                else
                {
                    if (_4387 == 3)
                    {
                        _4384 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4384 = _3893;
                    }
                }
            }
            vec4 _4401;
            if (S2_ALPHA_OP == 2)
            {
                _4401 = _4367;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _4401 = _4384;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _4401 = _4367 * _4384;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _4401 = (_4367 * _4384) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _4401 = _4367 + _4384;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _4401 = mix(_4384, _4367, vec4(_2201.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _4401 = mix(_4384, _4367, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _4401 = mix(_4384, _4367, vec4(_3893.w));
                                        }
                                        else
                                        {
                                            _4401 = _3893;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3893 = vec4(_4318.xyz, _4401.w);
        }
        if (STAGES > 3)
        {
            int _4464 = S3_COLOR_ARG1 & 15;
            vec4 _4461;
            if (_4464 == 0)
            {
                _4461 = _3849;
            }
            else
            {
                if (_4464 == 2)
                {
                    _4461 = _2279;
                }
                else
                {
                    if (_4464 == 3)
                    {
                        _4461 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4461 = _3893;
                    }
                }
            }
            int _4481 = S3_COLOR_ARG2 & 15;
            vec4 _4478;
            if (_4481 == 0)
            {
                _4478 = _3849;
            }
            else
            {
                if (_4481 == 2)
                {
                    _4478 = _2279;
                }
                else
                {
                    if (_4481 == 3)
                    {
                        _4478 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4478 = _3893;
                    }
                }
            }
            vec4 _4495;
            if (S3_COLOR_OP == 2)
            {
                _4495 = _4461;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _4495 = _4478;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _4495 = _4461 * _4478;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _4495 = (_4461 * _4478) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _4495 = _4461 + _4478;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _4495 = mix(_4478, _4461, vec4(_2279.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _4495 = mix(_4478, _4461, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _4495 = mix(_4478, _4461, vec4(_3893.w));
                                        }
                                        else
                                        {
                                            _4495 = _3893;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4547 = S3_ALPHA_ARG1 & 15;
            vec4 _4544;
            if (_4547 == 0)
            {
                _4544 = _3849;
            }
            else
            {
                if (_4547 == 2)
                {
                    _4544 = _2279;
                }
                else
                {
                    if (_4547 == 3)
                    {
                        _4544 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4544 = _3893;
                    }
                }
            }
            int _4564 = S3_ALPHA_ARG2 & 15;
            vec4 _4561;
            if (_4564 == 0)
            {
                _4561 = _3849;
            }
            else
            {
                if (_4564 == 2)
                {
                    _4561 = _2279;
                }
                else
                {
                    if (_4564 == 3)
                    {
                        _4561 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4561 = _3893;
                    }
                }
            }
            vec4 _4578;
            if (S3_ALPHA_OP == 2)
            {
                _4578 = _4544;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _4578 = _4561;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _4578 = _4544 * _4561;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _4578 = (_4544 * _4561) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _4578 = _4544 + _4561;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _4578 = mix(_4561, _4544, vec4(_2279.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _4578 = mix(_4561, _4544, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _4578 = mix(_4561, _4544, vec4(_3893.w));
                                        }
                                        else
                                        {
                                            _4578 = _3893;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3893 = vec4(_4495.xyz, _4578.w);
        }
        _5025 = _3893;
    }
    if (ALPHA_TEST != 0)
    {
        if (_5023.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _5030 = _5023;
    vec4 _5031 = _5024;
    vec4 _5032 = _5025;
    vec3 _4627;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        float _4688 = length(vNormal.xyz);
        vec3 _4685;
        if (_4688 > 9.9999999747524270787835121154785e-07)
        {
            _4685 = vNormal.xyz / vec3(_4688);
        }
        else
        {
            _4685 = vec3(0.0, 0.0, -1.0);
        }
        _4627 = _4685;
    }
    else
    {
        vec3 _4681 = dFdx(vView.xyz);
        vec3 _4684 = dFdy(vView.xyz);
        vec3 _4656 = normalize(cross(_4681, _4684));
        vec3 _4650;
        if (dot(_4656, vView.xyz) > 0.0)
        {
            _4650 = -_4656;
        }
        else
        {
            _4650 = _4656;
        }
        float _4663 = length(vNormal.xyz);
        if (_4663 > 9.9999999747524270787835121154785e-07)
        {
            _4650 = vNormal.xyz / vec3(_4663);
        }
        else
        {
            _4650 = vec3(0.0, 0.0, -1.0);
        }
        if (dot(_4650, _4650) < (-0.89999997615814208984375))
        {
            _4650 = -_4650;
        }
        _4627 = _4650;
    }
    vec3 _4697;
    if (lit)
    {
        vec3 _4788 = clamp(_5030.xyz, vec3(0.0), vec3(1.0));
        vec3 _4794 = abs(_4788);
        vec3 _4796 = _4794 * vec3(0.077399380505084991455078125);
        vec3 _4801 = pow((_4794 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _4789;
        if (_4794.x <= 0.040449999272823333740234375)
        {
            _4789 = _4796.x;
        }
        else
        {
            _4789 = _4801.x;
        }
        float _4790;
        if (_4794.y <= 0.040449999272823333740234375)
        {
            _4790 = _4796.y;
        }
        else
        {
            _4790 = _4801.y;
        }
        float _4791;
        if (_4794.z <= 0.040449999272823333740234375)
        {
            _4791 = _4796.z;
        }
        else
        {
            _4791 = _4801.z;
        }
        vec3 _4833 = clamp(_5031.xyz, vec3(0.0), vec3(1.0));
        vec3 _4839 = abs(_4833);
        vec3 _4841 = _4839 * vec3(0.077399380505084991455078125);
        vec3 _4846 = pow((_4839 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _4834;
        if (_4839.x <= 0.040449999272823333740234375)
        {
            _4834 = _4841.x;
        }
        else
        {
            _4834 = _4846.x;
        }
        float _4835;
        if (_4839.y <= 0.040449999272823333740234375)
        {
            _4835 = _4841.y;
        }
        else
        {
            _4835 = _4846.y;
        }
        float _4836;
        if (_4839.z <= 0.040449999272823333740234375)
        {
            _4836 = _4841.z;
        }
        else
        {
            _4836 = _4846.z;
        }
        _4697 = max((vec3(ivec3(sign(_4788))) * vec3(_4789, _4790, _4791)) - (vec3(ivec3(sign(_4833))) * vec3(_4834, _4835, _4836)), vec3(0.0));
    }
    else
    {
        _4697 = vec3(0.0);
    }
    bool _4882 = (SceneObject_1.gObjectFlags.x & 64) != 0;
    bool _4698;
    if (lit)
    {
        _4698 = (SceneObject_1.gObjectFlags.x & 4) != 0;
    }
    else
    {
        _4698 = false;
    }
    float _4699;
    if (_4698)
    {
        _4699 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
    }
    else
    {
        _4699 = 0.0;
    }
    if (_4882)
    {
        _4699 = clamp(SceneMaterial_1.gTextureFactor.w, 0.0, 1.0);
    }
    vec4 _5001 = vec4(_4697, _4699);
    int _4700;
    if (lit)
    {
        if ((SceneObject_1.gObjectFlags.x & 16) != 0)
        {
            _4700 = 3;
        }
        else
        {
            _4700 = 1;
        }
    }
    else
    {
        _4700 = 0;
    }
    vec3 _4904 = _4627 / vec3((abs(_4627.x) + abs(_4627.y)) + abs(_4627.z));
    vec2 _4890;
    if (_4904.z < 0.0)
    {
        float _4891;
        if (_4904.x >= 0.0)
        {
            _4891 = 1.0;
        }
        else
        {
            _4891 = -1.0;
        }
        float _4892;
        if (_4904.y >= 0.0)
        {
            _4892 = 1.0;
        }
        else
        {
            _4892 = -1.0;
        }
        _4890 = (vec2(1.0) - abs(_4904.yx)) * vec2(_4891, _4892);
    }
    else
    {
        _4890 = _4904.xy;
    }
    if (lit)
    {
        int _4762 = _4700;
        if (_4882)
        {
            _4700 = 1024;
        }
        else
        {
            _4700 = 0;
        }
        _4699 = float((_4762 + (((SceneObject_1.gObjectFlags.x >> 8) & 255) << 2)) + _4700);
    }
    else
    {
        _4699 = 0.0;
    }
    vec4 _5002 = vec4((_4890 * 0.5) + vec2(0.5), clamp(log2(max(SceneMaterial_1.gMatParams.x, 1.0)) * 0.125, 0.0, 1.0), _4699);
    float _4933;
    if (vView.w != 0.0)
    {
        _4933 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
    }
    else
    {
        _4933 = 1.0;
    }
    vec4 _5003 = vec4(SceneEnvironment_1.gFogColor.xyz, _4933);
    vec3 _4958 = clamp(_5032.xyz, vec3(0.0), vec3(1.0));
    vec3 _4964 = abs(_4958);
    vec3 _4966 = _4964 * vec3(0.077399380505084991455078125);
    vec3 _4971 = pow((_4964 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _4959;
    if (_4964.x <= 0.040449999272823333740234375)
    {
        _4959 = _4966.x;
    }
    else
    {
        _4959 = _4971.x;
    }
    float _4960;
    if (_4964.y <= 0.040449999272823333740234375)
    {
        _4960 = _4966.y;
    }
    else
    {
        _4960 = _4971.y;
    }
    float _4961;
    if (_4964.z <= 0.040449999272823333740234375)
    {
        _4961 = _4966.z;
    }
    else
    {
        _4961 = _4971.z;
    }
    rhi_FragColor = _5001;
    rhi_FragColor1 = _5002;
    rhi_FragColor2 = _5003;
    rhi_FragColor3 = vec4(vec3(ivec3(sign(_4958))) * vec3(_4959, _4960, _4961), 1.0);
}

