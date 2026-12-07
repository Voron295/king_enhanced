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
    vec4 _1375;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        _1375 = vDiffuse;
    }
    else
    {
        _1375 = SceneMaterial_1.gMatDiffuse;
    }
    bool _1406 = (SceneObject_1.gObjectFlags.x & 1) == 0;
    bool _1407 = STAGES > 0;
    vec4 _1393;
    if (_1407)
    {
        if (S0_TEX != 0)
        {
            vec2 _1591;
            if (S0_UV == 1)
            {
                _1591 = vUv1;
            }
            else
            {
                if (S0_UV == 2)
                {
                    _1591 = vUv2;
                }
                else
                {
                    if (S0_UV == 3)
                    {
                        _1591 = vUv3;
                    }
                    else
                    {
                        _1591 = vUv0;
                    }
                }
            }
            _1393 = texture(tex0, _1591);
        }
        else
        {
            _1393 = vec4(1.0);
        }
    }
    else
    {
        _1393 = vec4(1.0);
    }
    bool _1419 = STAGES > 1;
    vec4 _1394;
    vec2 _1395;
    if (_1419)
    {
        if (S1_TEX != 0)
        {
            vec2 _1611;
            if (S1_UV == 1)
            {
                _1611 = vUv1;
            }
            else
            {
                if (S1_UV == 2)
                {
                    _1611 = vUv2;
                }
                else
                {
                    if (S1_UV == 3)
                    {
                        _1611 = vUv3;
                    }
                    else
                    {
                        _1611 = vUv0;
                    }
                }
            }
            if (S0_COLOR_OP == 22)
            {
                if (S0_TEX != 0)
                {
                    vec4 _1631;
                    if (((SceneMaterial_1.gMatFlags.w >> 0) & 1) != 0)
                    {
                        float _1650 = SceneMaterial_1.gStageBump.data[0].y * SceneFrame_1.gFrameTime.x;
                        float _1653 = cos(_1650) * SceneMaterial_1.gStageBump.data[0].x;
                        float _1655 = sin(_1650) * SceneMaterial_1.gStageBump.data[0].x;
                        _1631 = vec4(_1653, _1655, -_1655, _1653);
                    }
                    else
                    {
                        _1631 = SceneMaterial_1.gStageBump.data[0];
                    }
                    vec2 _1667 = ((_1393.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _1669 = _1667.x;
                    float _1672 = _1667.y;
                    _1395 = _1611 + vec2((_1631.x * _1669) + (_1631.z * _1672), (_1631.y * _1669) + (_1631.w * _1672));
                }
                else
                {
                    _1395 = _1611;
                }
            }
            else
            {
                _1395 = _1611;
            }
            _1394 = texture(tex1, _1395);
        }
        else
        {
            _1394 = vec4(1.0);
        }
    }
    else
    {
        _1394 = vec4(1.0);
    }
    bool _1444 = STAGES > 2;
    vec4 _1396;
    if (_1444)
    {
        if (S2_TEX != 0)
        {
            vec2 _1681;
            if (S2_UV == 1)
            {
                _1681 = vUv1;
            }
            else
            {
                if (S2_UV == 2)
                {
                    _1681 = vUv2;
                }
                else
                {
                    if (S2_UV == 3)
                    {
                        _1681 = vUv3;
                    }
                    else
                    {
                        _1681 = vUv0;
                    }
                }
            }
            if (S1_COLOR_OP == 22)
            {
                if (S1_TEX != 0)
                {
                    vec4 _1701;
                    if (((SceneMaterial_1.gMatFlags.w >> 1) & 1) != 0)
                    {
                        float _1720 = SceneMaterial_1.gStageBump.data[1].y * SceneFrame_1.gFrameTime.x;
                        float _1723 = cos(_1720) * SceneMaterial_1.gStageBump.data[1].x;
                        float _1725 = sin(_1720) * SceneMaterial_1.gStageBump.data[1].x;
                        _1701 = vec4(_1723, _1725, -_1725, _1723);
                    }
                    else
                    {
                        _1701 = SceneMaterial_1.gStageBump.data[1];
                    }
                    vec2 _1737 = ((_1394.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _1739 = _1737.x;
                    float _1742 = _1737.y;
                    _1395 = _1681 + vec2((_1701.x * _1739) + (_1701.z * _1742), (_1701.y * _1739) + (_1701.w * _1742));
                }
                else
                {
                    _1395 = _1681;
                }
            }
            else
            {
                _1395 = _1681;
            }
            _1396 = texture(tex2, _1395);
        }
        else
        {
            _1396 = vec4(1.0);
        }
    }
    else
    {
        _1396 = vec4(1.0);
    }
    bool _1469 = STAGES > 3;
    vec4 _1397;
    if (_1469)
    {
        if (S3_TEX != 0)
        {
            vec2 _1751;
            if (S3_UV == 1)
            {
                _1751 = vUv1;
            }
            else
            {
                if (S3_UV == 2)
                {
                    _1751 = vUv2;
                }
                else
                {
                    if (S3_UV == 3)
                    {
                        _1751 = vUv3;
                    }
                    else
                    {
                        _1751 = vUv0;
                    }
                }
            }
            if (S2_COLOR_OP == 22)
            {
                if (S2_TEX != 0)
                {
                    vec4 _1771;
                    if (((SceneMaterial_1.gMatFlags.w >> 2) & 1) != 0)
                    {
                        float _1790 = SceneMaterial_1.gStageBump.data[2].y * SceneFrame_1.gFrameTime.x;
                        float _1793 = cos(_1790) * SceneMaterial_1.gStageBump.data[2].x;
                        float _1795 = sin(_1790) * SceneMaterial_1.gStageBump.data[2].x;
                        _1771 = vec4(_1793, _1795, -_1795, _1793);
                    }
                    else
                    {
                        _1771 = SceneMaterial_1.gStageBump.data[2];
                    }
                    vec2 _1807 = ((_1396.xy * 255.0) - vec2(128.0)) * vec2(0.0078125);
                    float _1809 = _1807.x;
                    float _1812 = _1807.y;
                    _1395 = _1751 + vec2((_1771.x * _1809) + (_1771.z * _1812), (_1771.y * _1809) + (_1771.w * _1812));
                }
                else
                {
                    _1395 = _1751;
                }
            }
            else
            {
                _1395 = _1751;
            }
            _1397 = texture(tex3, _1395);
        }
        else
        {
            _1397 = vec4(1.0);
        }
    }
    else
    {
        _1397 = vec4(1.0);
    }
    if (_1407)
    {
        if (S0_TEX == 2)
        {
            if (_1393.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_1419)
    {
        if (S1_TEX == 2)
        {
            if (_1394.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_1444)
    {
        if (S2_TEX == 2)
        {
            if (_1396.w < 0.5)
            {
                discard;
            }
        }
    }
    if (_1469)
    {
        if (S3_TEX == 2)
        {
            if (_1397.w < 0.5)
            {
                discard;
            }
        }
    }
    bool _1398;
    if (_1406)
    {
        _1398 = S0_COLOR_OP != 22;
    }
    else
    {
        _1398 = false;
    }
    vec4 _1821;
    if (_1398)
    {
        vec3 _1870 = clamp(_1393.xyz, vec3(0.0), vec3(1.0));
        vec3 _1838 = _1870 * 12.9200000762939453125;
        vec3 _1842 = (pow(_1870, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _1832;
        if (_1870.x <= 0.003130800090730190277099609375)
        {
            _1832 = _1838.x;
        }
        else
        {
            _1832 = _1842.x;
        }
        float _1833;
        if (_1870.y <= 0.003130800090730190277099609375)
        {
            _1833 = _1838.y;
        }
        else
        {
            _1833 = _1842.y;
        }
        float _1834;
        if (_1870.z <= 0.003130800090730190277099609375)
        {
            _1834 = _1838.z;
        }
        else
        {
            _1834 = _1842.z;
        }
        _1821 = vec4(vec3(_1832, _1833, _1834), _1393.w);
    }
    else
    {
        _1821 = _1393;
    }
    bool _1871;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _1871 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 0;
    }
    else
    {
        _1871 = false;
    }
    vec4 _1872;
    if (_1871)
    {
        _1872 = vec4(0.0, 0.0, 0.0, _1821.w);
    }
    else
    {
        _1872 = _1821;
    }
    if (_1406)
    {
        _1398 = S1_COLOR_OP != 22;
    }
    else
    {
        _1398 = false;
    }
    vec4 _1899;
    if (_1398)
    {
        vec3 _1948 = clamp(_1394.xyz, vec3(0.0), vec3(1.0));
        vec3 _1916 = _1948 * 12.9200000762939453125;
        vec3 _1920 = (pow(_1948, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _1910;
        if (_1948.x <= 0.003130800090730190277099609375)
        {
            _1910 = _1916.x;
        }
        else
        {
            _1910 = _1920.x;
        }
        float _1911;
        if (_1948.y <= 0.003130800090730190277099609375)
        {
            _1911 = _1916.y;
        }
        else
        {
            _1911 = _1920.y;
        }
        float _1912;
        if (_1948.z <= 0.003130800090730190277099609375)
        {
            _1912 = _1916.z;
        }
        else
        {
            _1912 = _1920.z;
        }
        _1899 = vec4(vec3(_1910, _1911, _1912), _1394.w);
    }
    else
    {
        _1899 = _1394;
    }
    bool _1949;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _1949 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 1;
    }
    else
    {
        _1949 = false;
    }
    vec4 _1950;
    if (_1949)
    {
        _1950 = vec4(0.0, 0.0, 0.0, _1899.w);
    }
    else
    {
        _1950 = _1899;
    }
    if (_1406)
    {
        _1398 = S2_COLOR_OP != 22;
    }
    else
    {
        _1398 = false;
    }
    vec4 _1977;
    if (_1398)
    {
        vec3 _2026 = clamp(_1396.xyz, vec3(0.0), vec3(1.0));
        vec3 _1994 = _2026 * 12.9200000762939453125;
        vec3 _1998 = (pow(_2026, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _1988;
        if (_2026.x <= 0.003130800090730190277099609375)
        {
            _1988 = _1994.x;
        }
        else
        {
            _1988 = _1998.x;
        }
        float _1989;
        if (_2026.y <= 0.003130800090730190277099609375)
        {
            _1989 = _1994.y;
        }
        else
        {
            _1989 = _1998.y;
        }
        float _1990;
        if (_2026.z <= 0.003130800090730190277099609375)
        {
            _1990 = _1994.z;
        }
        else
        {
            _1990 = _1998.z;
        }
        _1977 = vec4(vec3(_1988, _1989, _1990), _1396.w);
    }
    else
    {
        _1977 = _1396;
    }
    bool _2027;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2027 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 2;
    }
    else
    {
        _2027 = false;
    }
    vec4 _2028;
    if (_2027)
    {
        _2028 = vec4(0.0, 0.0, 0.0, _1977.w);
    }
    else
    {
        _2028 = _1977;
    }
    vec4 _2055;
    if (_1406)
    {
        vec3 _2104 = clamp(_1397.xyz, vec3(0.0), vec3(1.0));
        vec3 _2072 = _2104 * 12.9200000762939453125;
        vec3 _2076 = (pow(_2104, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
        float _2066;
        if (_2104.x <= 0.003130800090730190277099609375)
        {
            _2066 = _2072.x;
        }
        else
        {
            _2066 = _2076.x;
        }
        float _2067;
        if (_2104.y <= 0.003130800090730190277099609375)
        {
            _2067 = _2072.y;
        }
        else
        {
            _2067 = _2076.y;
        }
        float _2068;
        if (_2104.z <= 0.003130800090730190277099609375)
        {
            _2068 = _2072.z;
        }
        else
        {
            _2068 = _2076.z;
        }
        _2055 = vec4(vec3(_2066, _2067, _2068), _1397.w);
    }
    else
    {
        _2055 = _1397;
    }
    bool _2105;
    if ((SceneObject_1.gObjectFlags.x & 64) != 0)
    {
        _2105 = ((SceneObject_1.gObjectFlags.x >> 16) & 3) == 3;
    }
    else
    {
        _2105 = false;
    }
    vec4 _2106;
    if (_2105)
    {
        _2106 = vec4(0.0, 0.0, 0.0, _2055.w);
    }
    else
    {
        _2106 = _2055;
    }
    if (lit)
    {
        _1393 = _1375;
    }
    else
    {
        _1393 = vDiffuse;
    }
    vec4 _2133;
    if (STAGES > 0)
    {
        int _2173 = S0_COLOR_ARG1 & 15;
        vec4 _2170;
        if (_2173 == 0)
        {
            _2170 = _1393;
        }
        else
        {
            if (_2173 == 2)
            {
                _2170 = _1872;
            }
            else
            {
                if (_2173 == 3)
                {
                    _2170 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2170 = _1393;
                }
            }
        }
        int _2190 = S0_COLOR_ARG2 & 15;
        vec4 _2187;
        if (_2190 == 0)
        {
            _2187 = _1393;
        }
        else
        {
            if (_2190 == 2)
            {
                _2187 = _1872;
            }
            else
            {
                if (_2190 == 3)
                {
                    _2187 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2187 = _1393;
                }
            }
        }
        vec4 _2204;
        if (S0_COLOR_OP == 2)
        {
            _2204 = _2170;
        }
        else
        {
            if (S0_COLOR_OP == 3)
            {
                _2204 = _2187;
            }
            else
            {
                if (S0_COLOR_OP == 4)
                {
                    _2204 = _2170 * _2187;
                }
                else
                {
                    if (S0_COLOR_OP == 5)
                    {
                        _2204 = (_2170 * _2187) * 2.0;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 7)
                        {
                            _2204 = _2170 + _2187;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 13)
                            {
                                _2204 = mix(_2187, _2170, vec4(_1872.w));
                            }
                            else
                            {
                                if (S0_COLOR_OP == 14)
                                {
                                    _2204 = mix(_2187, _2170, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 16)
                                    {
                                        _2204 = mix(_2187, _2170, vec4(_1393.w));
                                    }
                                    else
                                    {
                                        _2204 = _1393;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _2256 = S0_ALPHA_ARG1 & 15;
        vec4 _2253;
        if (_2256 == 0)
        {
            _2253 = _1393;
        }
        else
        {
            if (_2256 == 2)
            {
                _2253 = _1872;
            }
            else
            {
                if (_2256 == 3)
                {
                    _2253 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2253 = _1393;
                }
            }
        }
        int _2273 = S0_ALPHA_ARG2 & 15;
        vec4 _2270;
        if (_2273 == 0)
        {
            _2270 = _1393;
        }
        else
        {
            if (_2273 == 2)
            {
                _2270 = _1872;
            }
            else
            {
                if (_2273 == 3)
                {
                    _2270 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2270 = _1393;
                }
            }
        }
        vec4 _2287;
        if (S0_ALPHA_OP == 2)
        {
            _2287 = _2253;
        }
        else
        {
            if (S0_ALPHA_OP == 3)
            {
                _2287 = _2270;
            }
            else
            {
                if (S0_ALPHA_OP == 4)
                {
                    _2287 = _2253 * _2270;
                }
                else
                {
                    if (S0_ALPHA_OP == 5)
                    {
                        _2287 = (_2253 * _2270) * 2.0;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 7)
                        {
                            _2287 = _2253 + _2270;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 13)
                            {
                                _2287 = mix(_2270, _2253, vec4(_1872.w));
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 14)
                                {
                                    _2287 = mix(_2270, _2253, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 16)
                                    {
                                        _2287 = mix(_2270, _2253, vec4(_1393.w));
                                    }
                                    else
                                    {
                                        _2287 = _1393;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2133 = vec4(_2204.xyz, _2287.w);
    }
    else
    {
        _2133 = _1393;
    }
    if (STAGES > 1)
    {
        int _2350 = S1_COLOR_ARG1 & 15;
        vec4 _2347;
        if (_2350 == 0)
        {
            _2347 = _1393;
        }
        else
        {
            if (_2350 == 2)
            {
                _2347 = _1950;
            }
            else
            {
                if (_2350 == 3)
                {
                    _2347 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2347 = _2133;
                }
            }
        }
        int _2367 = S1_COLOR_ARG2 & 15;
        vec4 _2364;
        if (_2367 == 0)
        {
            _2364 = _1393;
        }
        else
        {
            if (_2367 == 2)
            {
                _2364 = _1950;
            }
            else
            {
                if (_2367 == 3)
                {
                    _2364 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2364 = _2133;
                }
            }
        }
        vec4 _2381;
        if (S1_COLOR_OP == 2)
        {
            _2381 = _2347;
        }
        else
        {
            if (S1_COLOR_OP == 3)
            {
                _2381 = _2364;
            }
            else
            {
                if (S1_COLOR_OP == 4)
                {
                    _2381 = _2347 * _2364;
                }
                else
                {
                    if (S1_COLOR_OP == 5)
                    {
                        _2381 = (_2347 * _2364) * 2.0;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 7)
                        {
                            _2381 = _2347 + _2364;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 13)
                            {
                                _2381 = mix(_2364, _2347, vec4(_1950.w));
                            }
                            else
                            {
                                if (S1_COLOR_OP == 14)
                                {
                                    _2381 = mix(_2364, _2347, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 16)
                                    {
                                        _2381 = mix(_2364, _2347, vec4(_2133.w));
                                    }
                                    else
                                    {
                                        _2381 = _2133;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _2433 = S1_ALPHA_ARG1 & 15;
        vec4 _2430;
        if (_2433 == 0)
        {
            _2430 = _1393;
        }
        else
        {
            if (_2433 == 2)
            {
                _2430 = _1950;
            }
            else
            {
                if (_2433 == 3)
                {
                    _2430 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2430 = _2133;
                }
            }
        }
        int _2450 = S1_ALPHA_ARG2 & 15;
        vec4 _2447;
        if (_2450 == 0)
        {
            _2447 = _1393;
        }
        else
        {
            if (_2450 == 2)
            {
                _2447 = _1950;
            }
            else
            {
                if (_2450 == 3)
                {
                    _2447 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2447 = _2133;
                }
            }
        }
        vec4 _2464;
        if (S1_ALPHA_OP == 2)
        {
            _2464 = _2430;
        }
        else
        {
            if (S1_ALPHA_OP == 3)
            {
                _2464 = _2447;
            }
            else
            {
                if (S1_ALPHA_OP == 4)
                {
                    _2464 = _2430 * _2447;
                }
                else
                {
                    if (S1_ALPHA_OP == 5)
                    {
                        _2464 = (_2430 * _2447) * 2.0;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 7)
                        {
                            _2464 = _2430 + _2447;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 13)
                            {
                                _2464 = mix(_2447, _2430, vec4(_1950.w));
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 14)
                                {
                                    _2464 = mix(_2447, _2430, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 16)
                                    {
                                        _2464 = mix(_2447, _2430, vec4(_2133.w));
                                    }
                                    else
                                    {
                                        _2464 = _2133;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2133 = vec4(_2381.xyz, _2464.w);
    }
    if (STAGES > 2)
    {
        int _2527 = S2_COLOR_ARG1 & 15;
        vec4 _2524;
        if (_2527 == 0)
        {
            _2524 = _1393;
        }
        else
        {
            if (_2527 == 2)
            {
                _2524 = _2028;
            }
            else
            {
                if (_2527 == 3)
                {
                    _2524 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2524 = _2133;
                }
            }
        }
        int _2544 = S2_COLOR_ARG2 & 15;
        vec4 _2541;
        if (_2544 == 0)
        {
            _2541 = _1393;
        }
        else
        {
            if (_2544 == 2)
            {
                _2541 = _2028;
            }
            else
            {
                if (_2544 == 3)
                {
                    _2541 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2541 = _2133;
                }
            }
        }
        vec4 _2558;
        if (S2_COLOR_OP == 2)
        {
            _2558 = _2524;
        }
        else
        {
            if (S2_COLOR_OP == 3)
            {
                _2558 = _2541;
            }
            else
            {
                if (S2_COLOR_OP == 4)
                {
                    _2558 = _2524 * _2541;
                }
                else
                {
                    if (S2_COLOR_OP == 5)
                    {
                        _2558 = (_2524 * _2541) * 2.0;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 7)
                        {
                            _2558 = _2524 + _2541;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 13)
                            {
                                _2558 = mix(_2541, _2524, vec4(_2028.w));
                            }
                            else
                            {
                                if (S2_COLOR_OP == 14)
                                {
                                    _2558 = mix(_2541, _2524, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 16)
                                    {
                                        _2558 = mix(_2541, _2524, vec4(_2133.w));
                                    }
                                    else
                                    {
                                        _2558 = _2133;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _2610 = S2_ALPHA_ARG1 & 15;
        vec4 _2607;
        if (_2610 == 0)
        {
            _2607 = _1393;
        }
        else
        {
            if (_2610 == 2)
            {
                _2607 = _2028;
            }
            else
            {
                if (_2610 == 3)
                {
                    _2607 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2607 = _2133;
                }
            }
        }
        int _2627 = S2_ALPHA_ARG2 & 15;
        vec4 _2624;
        if (_2627 == 0)
        {
            _2624 = _1393;
        }
        else
        {
            if (_2627 == 2)
            {
                _2624 = _2028;
            }
            else
            {
                if (_2627 == 3)
                {
                    _2624 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2624 = _2133;
                }
            }
        }
        vec4 _2641;
        if (S2_ALPHA_OP == 2)
        {
            _2641 = _2607;
        }
        else
        {
            if (S2_ALPHA_OP == 3)
            {
                _2641 = _2624;
            }
            else
            {
                if (S2_ALPHA_OP == 4)
                {
                    _2641 = _2607 * _2624;
                }
                else
                {
                    if (S2_ALPHA_OP == 5)
                    {
                        _2641 = (_2607 * _2624) * 2.0;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 7)
                        {
                            _2641 = _2607 + _2624;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 13)
                            {
                                _2641 = mix(_2624, _2607, vec4(_2028.w));
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 14)
                                {
                                    _2641 = mix(_2624, _2607, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 16)
                                    {
                                        _2641 = mix(_2624, _2607, vec4(_2133.w));
                                    }
                                    else
                                    {
                                        _2641 = _2133;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2133 = vec4(_2558.xyz, _2641.w);
    }
    if (STAGES > 3)
    {
        int _2704 = S3_COLOR_ARG1 & 15;
        vec4 _2701;
        if (_2704 == 0)
        {
            _2701 = _1393;
        }
        else
        {
            if (_2704 == 2)
            {
                _2701 = _2106;
            }
            else
            {
                if (_2704 == 3)
                {
                    _2701 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2701 = _2133;
                }
            }
        }
        int _2721 = S3_COLOR_ARG2 & 15;
        vec4 _2718;
        if (_2721 == 0)
        {
            _2718 = _1393;
        }
        else
        {
            if (_2721 == 2)
            {
                _2718 = _2106;
            }
            else
            {
                if (_2721 == 3)
                {
                    _2718 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2718 = _2133;
                }
            }
        }
        vec4 _2735;
        if (S3_COLOR_OP == 2)
        {
            _2735 = _2701;
        }
        else
        {
            if (S3_COLOR_OP == 3)
            {
                _2735 = _2718;
            }
            else
            {
                if (S3_COLOR_OP == 4)
                {
                    _2735 = _2701 * _2718;
                }
                else
                {
                    if (S3_COLOR_OP == 5)
                    {
                        _2735 = (_2701 * _2718) * 2.0;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 7)
                        {
                            _2735 = _2701 + _2718;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 13)
                            {
                                _2735 = mix(_2718, _2701, vec4(_2106.w));
                            }
                            else
                            {
                                if (S3_COLOR_OP == 14)
                                {
                                    _2735 = mix(_2718, _2701, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 16)
                                    {
                                        _2735 = mix(_2718, _2701, vec4(_2133.w));
                                    }
                                    else
                                    {
                                        _2735 = _2133;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        int _2787 = S3_ALPHA_ARG1 & 15;
        vec4 _2784;
        if (_2787 == 0)
        {
            _2784 = _1393;
        }
        else
        {
            if (_2787 == 2)
            {
                _2784 = _2106;
            }
            else
            {
                if (_2787 == 3)
                {
                    _2784 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2784 = _2133;
                }
            }
        }
        int _2804 = S3_ALPHA_ARG2 & 15;
        vec4 _2801;
        if (_2804 == 0)
        {
            _2801 = _1393;
        }
        else
        {
            if (_2804 == 2)
            {
                _2801 = _2106;
            }
            else
            {
                if (_2804 == 3)
                {
                    _2801 = SceneMaterial_1.gTextureFactor;
                }
                else
                {
                    _2801 = _2133;
                }
            }
        }
        vec4 _2818;
        if (S3_ALPHA_OP == 2)
        {
            _2818 = _2784;
        }
        else
        {
            if (S3_ALPHA_OP == 3)
            {
                _2818 = _2801;
            }
            else
            {
                if (S3_ALPHA_OP == 4)
                {
                    _2818 = _2784 * _2801;
                }
                else
                {
                    if (S3_ALPHA_OP == 5)
                    {
                        _2818 = (_2784 * _2801) * 2.0;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 7)
                        {
                            _2818 = _2784 + _2801;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 13)
                            {
                                _2818 = mix(_2801, _2784, vec4(_2106.w));
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 14)
                                {
                                    _2818 = mix(_2801, _2784, vec4(SceneMaterial_1.gTextureFactor.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 16)
                                    {
                                        _2818 = mix(_2801, _2784, vec4(_2133.w));
                                    }
                                    else
                                    {
                                        _2818 = _2133;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        _2133 = vec4(_2735.xyz, _2818.w);
    }
    vec4 _4776 = _2133;
    vec4 _4777 = _2133;
    vec4 _4778 = _2133;
    if (lit)
    {
        vec4 _1573 = vec4(0.0, 0.0, 0.0, _1375.w);
        vec4 _2867;
        if (STAGES > 0)
        {
            int _2907 = S0_COLOR_ARG1 & 15;
            vec4 _2904;
            if (_2907 == 0)
            {
                _2904 = _1573;
            }
            else
            {
                if (_2907 == 2)
                {
                    _2904 = _1872;
                }
                else
                {
                    if (_2907 == 3)
                    {
                        _2904 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _2904 = _1573;
                    }
                }
            }
            int _2924 = S0_COLOR_ARG2 & 15;
            vec4 _2921;
            if (_2924 == 0)
            {
                _2921 = _1573;
            }
            else
            {
                if (_2924 == 2)
                {
                    _2921 = _1872;
                }
                else
                {
                    if (_2924 == 3)
                    {
                        _2921 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _2921 = _1573;
                    }
                }
            }
            vec4 _2938;
            if (S0_COLOR_OP == 2)
            {
                _2938 = _2904;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _2938 = _2921;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _2938 = _2904 * _2921;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _2938 = (_2904 * _2921) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _2938 = _2904 + _2921;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _2938 = mix(_2921, _2904, vec4(_1872.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _2938 = mix(_2921, _2904, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _2938 = mix(_2921, _2904, vec4(_1375.w));
                                        }
                                        else
                                        {
                                            _2938 = _1573;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _2990 = S0_ALPHA_ARG1 & 15;
            vec4 _2987;
            if (_2990 == 0)
            {
                _2987 = _1573;
            }
            else
            {
                if (_2990 == 2)
                {
                    _2987 = _1872;
                }
                else
                {
                    if (_2990 == 3)
                    {
                        _2987 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _2987 = _1573;
                    }
                }
            }
            int _3007 = S0_ALPHA_ARG2 & 15;
            vec4 _3004;
            if (_3007 == 0)
            {
                _3004 = _1573;
            }
            else
            {
                if (_3007 == 2)
                {
                    _3004 = _1872;
                }
                else
                {
                    if (_3007 == 3)
                    {
                        _3004 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3004 = _1573;
                    }
                }
            }
            vec4 _3021;
            if (S0_ALPHA_OP == 2)
            {
                _3021 = _2987;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _3021 = _3004;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _3021 = _2987 * _3004;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _3021 = (_2987 * _3004) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _3021 = _2987 + _3004;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _3021 = mix(_3004, _2987, vec4(_1872.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _3021 = mix(_3004, _2987, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _3021 = mix(_3004, _2987, vec4(_1375.w));
                                        }
                                        else
                                        {
                                            _3021 = _1573;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _2867 = vec4(_2938.xyz, _3021.w);
        }
        else
        {
            _2867 = _1573;
        }
        if (STAGES > 1)
        {
            int _3084 = S1_COLOR_ARG1 & 15;
            vec4 _3081;
            if (_3084 == 0)
            {
                _3081 = _1573;
            }
            else
            {
                if (_3084 == 2)
                {
                    _3081 = _1950;
                }
                else
                {
                    if (_3084 == 3)
                    {
                        _3081 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3081 = _2867;
                    }
                }
            }
            int _3101 = S1_COLOR_ARG2 & 15;
            vec4 _3098;
            if (_3101 == 0)
            {
                _3098 = _1573;
            }
            else
            {
                if (_3101 == 2)
                {
                    _3098 = _1950;
                }
                else
                {
                    if (_3101 == 3)
                    {
                        _3098 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3098 = _2867;
                    }
                }
            }
            vec4 _3115;
            if (S1_COLOR_OP == 2)
            {
                _3115 = _3081;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _3115 = _3098;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _3115 = _3081 * _3098;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _3115 = (_3081 * _3098) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _3115 = _3081 + _3098;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _3115 = mix(_3098, _3081, vec4(_1950.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _3115 = mix(_3098, _3081, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _3115 = mix(_3098, _3081, vec4(_2867.w));
                                        }
                                        else
                                        {
                                            _3115 = _2867;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3167 = S1_ALPHA_ARG1 & 15;
            vec4 _3164;
            if (_3167 == 0)
            {
                _3164 = _1573;
            }
            else
            {
                if (_3167 == 2)
                {
                    _3164 = _1950;
                }
                else
                {
                    if (_3167 == 3)
                    {
                        _3164 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3164 = _2867;
                    }
                }
            }
            int _3184 = S1_ALPHA_ARG2 & 15;
            vec4 _3181;
            if (_3184 == 0)
            {
                _3181 = _1573;
            }
            else
            {
                if (_3184 == 2)
                {
                    _3181 = _1950;
                }
                else
                {
                    if (_3184 == 3)
                    {
                        _3181 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3181 = _2867;
                    }
                }
            }
            vec4 _3198;
            if (S1_ALPHA_OP == 2)
            {
                _3198 = _3164;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _3198 = _3181;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _3198 = _3164 * _3181;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _3198 = (_3164 * _3181) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _3198 = _3164 + _3181;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _3198 = mix(_3181, _3164, vec4(_1950.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _3198 = mix(_3181, _3164, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _3198 = mix(_3181, _3164, vec4(_2867.w));
                                        }
                                        else
                                        {
                                            _3198 = _2867;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _2867 = vec4(_3115.xyz, _3198.w);
        }
        if (STAGES > 2)
        {
            int _3261 = S2_COLOR_ARG1 & 15;
            vec4 _3258;
            if (_3261 == 0)
            {
                _3258 = _1573;
            }
            else
            {
                if (_3261 == 2)
                {
                    _3258 = _2028;
                }
                else
                {
                    if (_3261 == 3)
                    {
                        _3258 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3258 = _2867;
                    }
                }
            }
            int _3278 = S2_COLOR_ARG2 & 15;
            vec4 _3275;
            if (_3278 == 0)
            {
                _3275 = _1573;
            }
            else
            {
                if (_3278 == 2)
                {
                    _3275 = _2028;
                }
                else
                {
                    if (_3278 == 3)
                    {
                        _3275 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3275 = _2867;
                    }
                }
            }
            vec4 _3292;
            if (S2_COLOR_OP == 2)
            {
                _3292 = _3258;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _3292 = _3275;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _3292 = _3258 * _3275;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _3292 = (_3258 * _3275) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _3292 = _3258 + _3275;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _3292 = mix(_3275, _3258, vec4(_2028.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _3292 = mix(_3275, _3258, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _3292 = mix(_3275, _3258, vec4(_2867.w));
                                        }
                                        else
                                        {
                                            _3292 = _2867;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3344 = S2_ALPHA_ARG1 & 15;
            vec4 _3341;
            if (_3344 == 0)
            {
                _3341 = _1573;
            }
            else
            {
                if (_3344 == 2)
                {
                    _3341 = _2028;
                }
                else
                {
                    if (_3344 == 3)
                    {
                        _3341 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3341 = _2867;
                    }
                }
            }
            int _3361 = S2_ALPHA_ARG2 & 15;
            vec4 _3358;
            if (_3361 == 0)
            {
                _3358 = _1573;
            }
            else
            {
                if (_3361 == 2)
                {
                    _3358 = _2028;
                }
                else
                {
                    if (_3361 == 3)
                    {
                        _3358 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3358 = _2867;
                    }
                }
            }
            vec4 _3375;
            if (S2_ALPHA_OP == 2)
            {
                _3375 = _3341;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _3375 = _3358;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _3375 = _3341 * _3358;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _3375 = (_3341 * _3358) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _3375 = _3341 + _3358;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _3375 = mix(_3358, _3341, vec4(_2028.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _3375 = mix(_3358, _3341, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _3375 = mix(_3358, _3341, vec4(_2867.w));
                                        }
                                        else
                                        {
                                            _3375 = _2867;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _2867 = vec4(_3292.xyz, _3375.w);
        }
        if (STAGES > 3)
        {
            int _3438 = S3_COLOR_ARG1 & 15;
            vec4 _3435;
            if (_3438 == 0)
            {
                _3435 = _1573;
            }
            else
            {
                if (_3438 == 2)
                {
                    _3435 = _2106;
                }
                else
                {
                    if (_3438 == 3)
                    {
                        _3435 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3435 = _2867;
                    }
                }
            }
            int _3455 = S3_COLOR_ARG2 & 15;
            vec4 _3452;
            if (_3455 == 0)
            {
                _3452 = _1573;
            }
            else
            {
                if (_3455 == 2)
                {
                    _3452 = _2106;
                }
                else
                {
                    if (_3455 == 3)
                    {
                        _3452 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3452 = _2867;
                    }
                }
            }
            vec4 _3469;
            if (S3_COLOR_OP == 2)
            {
                _3469 = _3435;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _3469 = _3452;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _3469 = _3435 * _3452;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _3469 = (_3435 * _3452) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _3469 = _3435 + _3452;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _3469 = mix(_3452, _3435, vec4(_2106.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _3469 = mix(_3452, _3435, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _3469 = mix(_3452, _3435, vec4(_2867.w));
                                        }
                                        else
                                        {
                                            _3469 = _2867;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3521 = S3_ALPHA_ARG1 & 15;
            vec4 _3518;
            if (_3521 == 0)
            {
                _3518 = _1573;
            }
            else
            {
                if (_3521 == 2)
                {
                    _3518 = _2106;
                }
                else
                {
                    if (_3521 == 3)
                    {
                        _3518 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3518 = _2867;
                    }
                }
            }
            int _3538 = S3_ALPHA_ARG2 & 15;
            vec4 _3535;
            if (_3538 == 0)
            {
                _3535 = _1573;
            }
            else
            {
                if (_3538 == 2)
                {
                    _3535 = _2106;
                }
                else
                {
                    if (_3538 == 3)
                    {
                        _3535 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3535 = _2867;
                    }
                }
            }
            vec4 _3552;
            if (S3_ALPHA_OP == 2)
            {
                _3552 = _3518;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _3552 = _3535;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _3552 = _3518 * _3535;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _3552 = (_3518 * _3535) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _3552 = _3518 + _3535;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _3552 = mix(_3535, _3518, vec4(_2106.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _3552 = mix(_3535, _3518, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _3552 = mix(_3535, _3518, vec4(_2867.w));
                                        }
                                        else
                                        {
                                            _3552 = _2867;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _2867 = vec4(_3469.xyz, _3552.w);
        }
        _4777 = _2867;
        vec4 _3602;
        do
        {
            if ((SceneObject_1.gObjectFlags.x & 16) != 0)
            {
                _3602 = vec4(clamp(_1375.xyz * SceneEnvironment_1.gAmbient.xyz, vec3(0.0), vec3(1.0)), _1375.w);
                break;
            }
            _3602 = vec4(clamp(SceneMaterial_1.gMatEmissive.xyz + (SceneMaterial_1.gMatAmbient.xyz * SceneEnvironment_1.gAmbient.xyz), vec3(0.0), vec3(1.0)), _1375.w);
            break;
        } while(false);
        vec4 _3646;
        if (STAGES > 0)
        {
            int _3686 = S0_COLOR_ARG1 & 15;
            vec4 _3683;
            if (_3686 == 0)
            {
                _3683 = _3602;
            }
            else
            {
                if (_3686 == 2)
                {
                    _3683 = _1872;
                }
                else
                {
                    if (_3686 == 3)
                    {
                        _3683 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3683 = _3602;
                    }
                }
            }
            int _3703 = S0_COLOR_ARG2 & 15;
            vec4 _3700;
            if (_3703 == 0)
            {
                _3700 = _3602;
            }
            else
            {
                if (_3703 == 2)
                {
                    _3700 = _1872;
                }
                else
                {
                    if (_3703 == 3)
                    {
                        _3700 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3700 = _3602;
                    }
                }
            }
            vec4 _3717;
            if (S0_COLOR_OP == 2)
            {
                _3717 = _3683;
            }
            else
            {
                if (S0_COLOR_OP == 3)
                {
                    _3717 = _3700;
                }
                else
                {
                    if (S0_COLOR_OP == 4)
                    {
                        _3717 = _3683 * _3700;
                    }
                    else
                    {
                        if (S0_COLOR_OP == 5)
                        {
                            _3717 = (_3683 * _3700) * 2.0;
                        }
                        else
                        {
                            if (S0_COLOR_OP == 7)
                            {
                                _3717 = _3683 + _3700;
                            }
                            else
                            {
                                if (S0_COLOR_OP == 13)
                                {
                                    _3717 = mix(_3700, _3683, vec4(_1872.w));
                                }
                                else
                                {
                                    if (S0_COLOR_OP == 14)
                                    {
                                        _3717 = mix(_3700, _3683, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_COLOR_OP == 16)
                                        {
                                            _3717 = mix(_3700, _3683, vec4(_3602.w));
                                        }
                                        else
                                        {
                                            _3717 = _3602;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3769 = S0_ALPHA_ARG1 & 15;
            vec4 _3766;
            if (_3769 == 0)
            {
                _3766 = _3602;
            }
            else
            {
                if (_3769 == 2)
                {
                    _3766 = _1872;
                }
                else
                {
                    if (_3769 == 3)
                    {
                        _3766 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3766 = _3602;
                    }
                }
            }
            int _3786 = S0_ALPHA_ARG2 & 15;
            vec4 _3783;
            if (_3786 == 0)
            {
                _3783 = _3602;
            }
            else
            {
                if (_3786 == 2)
                {
                    _3783 = _1872;
                }
                else
                {
                    if (_3786 == 3)
                    {
                        _3783 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3783 = _3602;
                    }
                }
            }
            vec4 _3800;
            if (S0_ALPHA_OP == 2)
            {
                _3800 = _3766;
            }
            else
            {
                if (S0_ALPHA_OP == 3)
                {
                    _3800 = _3783;
                }
                else
                {
                    if (S0_ALPHA_OP == 4)
                    {
                        _3800 = _3766 * _3783;
                    }
                    else
                    {
                        if (S0_ALPHA_OP == 5)
                        {
                            _3800 = (_3766 * _3783) * 2.0;
                        }
                        else
                        {
                            if (S0_ALPHA_OP == 7)
                            {
                                _3800 = _3766 + _3783;
                            }
                            else
                            {
                                if (S0_ALPHA_OP == 13)
                                {
                                    _3800 = mix(_3783, _3766, vec4(_1872.w));
                                }
                                else
                                {
                                    if (S0_ALPHA_OP == 14)
                                    {
                                        _3800 = mix(_3783, _3766, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S0_ALPHA_OP == 16)
                                        {
                                            _3800 = mix(_3783, _3766, vec4(_3602.w));
                                        }
                                        else
                                        {
                                            _3800 = _3602;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3646 = vec4(_3717.xyz, _3800.w);
        }
        else
        {
            _3646 = _3602;
        }
        if (STAGES > 1)
        {
            int _3863 = S1_COLOR_ARG1 & 15;
            vec4 _3860;
            if (_3863 == 0)
            {
                _3860 = _3602;
            }
            else
            {
                if (_3863 == 2)
                {
                    _3860 = _1950;
                }
                else
                {
                    if (_3863 == 3)
                    {
                        _3860 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3860 = _3646;
                    }
                }
            }
            int _3880 = S1_COLOR_ARG2 & 15;
            vec4 _3877;
            if (_3880 == 0)
            {
                _3877 = _3602;
            }
            else
            {
                if (_3880 == 2)
                {
                    _3877 = _1950;
                }
                else
                {
                    if (_3880 == 3)
                    {
                        _3877 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3877 = _3646;
                    }
                }
            }
            vec4 _3894;
            if (S1_COLOR_OP == 2)
            {
                _3894 = _3860;
            }
            else
            {
                if (S1_COLOR_OP == 3)
                {
                    _3894 = _3877;
                }
                else
                {
                    if (S1_COLOR_OP == 4)
                    {
                        _3894 = _3860 * _3877;
                    }
                    else
                    {
                        if (S1_COLOR_OP == 5)
                        {
                            _3894 = (_3860 * _3877) * 2.0;
                        }
                        else
                        {
                            if (S1_COLOR_OP == 7)
                            {
                                _3894 = _3860 + _3877;
                            }
                            else
                            {
                                if (S1_COLOR_OP == 13)
                                {
                                    _3894 = mix(_3877, _3860, vec4(_1950.w));
                                }
                                else
                                {
                                    if (S1_COLOR_OP == 14)
                                    {
                                        _3894 = mix(_3877, _3860, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_COLOR_OP == 16)
                                        {
                                            _3894 = mix(_3877, _3860, vec4(_3646.w));
                                        }
                                        else
                                        {
                                            _3894 = _3646;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _3946 = S1_ALPHA_ARG1 & 15;
            vec4 _3943;
            if (_3946 == 0)
            {
                _3943 = _3602;
            }
            else
            {
                if (_3946 == 2)
                {
                    _3943 = _1950;
                }
                else
                {
                    if (_3946 == 3)
                    {
                        _3943 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3943 = _3646;
                    }
                }
            }
            int _3963 = S1_ALPHA_ARG2 & 15;
            vec4 _3960;
            if (_3963 == 0)
            {
                _3960 = _3602;
            }
            else
            {
                if (_3963 == 2)
                {
                    _3960 = _1950;
                }
                else
                {
                    if (_3963 == 3)
                    {
                        _3960 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _3960 = _3646;
                    }
                }
            }
            vec4 _3977;
            if (S1_ALPHA_OP == 2)
            {
                _3977 = _3943;
            }
            else
            {
                if (S1_ALPHA_OP == 3)
                {
                    _3977 = _3960;
                }
                else
                {
                    if (S1_ALPHA_OP == 4)
                    {
                        _3977 = _3943 * _3960;
                    }
                    else
                    {
                        if (S1_ALPHA_OP == 5)
                        {
                            _3977 = (_3943 * _3960) * 2.0;
                        }
                        else
                        {
                            if (S1_ALPHA_OP == 7)
                            {
                                _3977 = _3943 + _3960;
                            }
                            else
                            {
                                if (S1_ALPHA_OP == 13)
                                {
                                    _3977 = mix(_3960, _3943, vec4(_1950.w));
                                }
                                else
                                {
                                    if (S1_ALPHA_OP == 14)
                                    {
                                        _3977 = mix(_3960, _3943, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S1_ALPHA_OP == 16)
                                        {
                                            _3977 = mix(_3960, _3943, vec4(_3646.w));
                                        }
                                        else
                                        {
                                            _3977 = _3646;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3646 = vec4(_3894.xyz, _3977.w);
        }
        if (STAGES > 2)
        {
            int _4040 = S2_COLOR_ARG1 & 15;
            vec4 _4037;
            if (_4040 == 0)
            {
                _4037 = _3602;
            }
            else
            {
                if (_4040 == 2)
                {
                    _4037 = _2028;
                }
                else
                {
                    if (_4040 == 3)
                    {
                        _4037 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4037 = _3646;
                    }
                }
            }
            int _4057 = S2_COLOR_ARG2 & 15;
            vec4 _4054;
            if (_4057 == 0)
            {
                _4054 = _3602;
            }
            else
            {
                if (_4057 == 2)
                {
                    _4054 = _2028;
                }
                else
                {
                    if (_4057 == 3)
                    {
                        _4054 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4054 = _3646;
                    }
                }
            }
            vec4 _4071;
            if (S2_COLOR_OP == 2)
            {
                _4071 = _4037;
            }
            else
            {
                if (S2_COLOR_OP == 3)
                {
                    _4071 = _4054;
                }
                else
                {
                    if (S2_COLOR_OP == 4)
                    {
                        _4071 = _4037 * _4054;
                    }
                    else
                    {
                        if (S2_COLOR_OP == 5)
                        {
                            _4071 = (_4037 * _4054) * 2.0;
                        }
                        else
                        {
                            if (S2_COLOR_OP == 7)
                            {
                                _4071 = _4037 + _4054;
                            }
                            else
                            {
                                if (S2_COLOR_OP == 13)
                                {
                                    _4071 = mix(_4054, _4037, vec4(_2028.w));
                                }
                                else
                                {
                                    if (S2_COLOR_OP == 14)
                                    {
                                        _4071 = mix(_4054, _4037, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_COLOR_OP == 16)
                                        {
                                            _4071 = mix(_4054, _4037, vec4(_3646.w));
                                        }
                                        else
                                        {
                                            _4071 = _3646;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4123 = S2_ALPHA_ARG1 & 15;
            vec4 _4120;
            if (_4123 == 0)
            {
                _4120 = _3602;
            }
            else
            {
                if (_4123 == 2)
                {
                    _4120 = _2028;
                }
                else
                {
                    if (_4123 == 3)
                    {
                        _4120 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4120 = _3646;
                    }
                }
            }
            int _4140 = S2_ALPHA_ARG2 & 15;
            vec4 _4137;
            if (_4140 == 0)
            {
                _4137 = _3602;
            }
            else
            {
                if (_4140 == 2)
                {
                    _4137 = _2028;
                }
                else
                {
                    if (_4140 == 3)
                    {
                        _4137 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4137 = _3646;
                    }
                }
            }
            vec4 _4154;
            if (S2_ALPHA_OP == 2)
            {
                _4154 = _4120;
            }
            else
            {
                if (S2_ALPHA_OP == 3)
                {
                    _4154 = _4137;
                }
                else
                {
                    if (S2_ALPHA_OP == 4)
                    {
                        _4154 = _4120 * _4137;
                    }
                    else
                    {
                        if (S2_ALPHA_OP == 5)
                        {
                            _4154 = (_4120 * _4137) * 2.0;
                        }
                        else
                        {
                            if (S2_ALPHA_OP == 7)
                            {
                                _4154 = _4120 + _4137;
                            }
                            else
                            {
                                if (S2_ALPHA_OP == 13)
                                {
                                    _4154 = mix(_4137, _4120, vec4(_2028.w));
                                }
                                else
                                {
                                    if (S2_ALPHA_OP == 14)
                                    {
                                        _4154 = mix(_4137, _4120, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S2_ALPHA_OP == 16)
                                        {
                                            _4154 = mix(_4137, _4120, vec4(_3646.w));
                                        }
                                        else
                                        {
                                            _4154 = _3646;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3646 = vec4(_4071.xyz, _4154.w);
        }
        if (STAGES > 3)
        {
            int _4217 = S3_COLOR_ARG1 & 15;
            vec4 _4214;
            if (_4217 == 0)
            {
                _4214 = _3602;
            }
            else
            {
                if (_4217 == 2)
                {
                    _4214 = _2106;
                }
                else
                {
                    if (_4217 == 3)
                    {
                        _4214 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4214 = _3646;
                    }
                }
            }
            int _4234 = S3_COLOR_ARG2 & 15;
            vec4 _4231;
            if (_4234 == 0)
            {
                _4231 = _3602;
            }
            else
            {
                if (_4234 == 2)
                {
                    _4231 = _2106;
                }
                else
                {
                    if (_4234 == 3)
                    {
                        _4231 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4231 = _3646;
                    }
                }
            }
            vec4 _4248;
            if (S3_COLOR_OP == 2)
            {
                _4248 = _4214;
            }
            else
            {
                if (S3_COLOR_OP == 3)
                {
                    _4248 = _4231;
                }
                else
                {
                    if (S3_COLOR_OP == 4)
                    {
                        _4248 = _4214 * _4231;
                    }
                    else
                    {
                        if (S3_COLOR_OP == 5)
                        {
                            _4248 = (_4214 * _4231) * 2.0;
                        }
                        else
                        {
                            if (S3_COLOR_OP == 7)
                            {
                                _4248 = _4214 + _4231;
                            }
                            else
                            {
                                if (S3_COLOR_OP == 13)
                                {
                                    _4248 = mix(_4231, _4214, vec4(_2106.w));
                                }
                                else
                                {
                                    if (S3_COLOR_OP == 14)
                                    {
                                        _4248 = mix(_4231, _4214, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_COLOR_OP == 16)
                                        {
                                            _4248 = mix(_4231, _4214, vec4(_3646.w));
                                        }
                                        else
                                        {
                                            _4248 = _3646;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _4300 = S3_ALPHA_ARG1 & 15;
            vec4 _4297;
            if (_4300 == 0)
            {
                _4297 = _3602;
            }
            else
            {
                if (_4300 == 2)
                {
                    _4297 = _2106;
                }
                else
                {
                    if (_4300 == 3)
                    {
                        _4297 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4297 = _3646;
                    }
                }
            }
            int _4317 = S3_ALPHA_ARG2 & 15;
            vec4 _4314;
            if (_4317 == 0)
            {
                _4314 = _3602;
            }
            else
            {
                if (_4317 == 2)
                {
                    _4314 = _2106;
                }
                else
                {
                    if (_4317 == 3)
                    {
                        _4314 = SceneMaterial_1.gTextureFactor;
                    }
                    else
                    {
                        _4314 = _3646;
                    }
                }
            }
            vec4 _4331;
            if (S3_ALPHA_OP == 2)
            {
                _4331 = _4297;
            }
            else
            {
                if (S3_ALPHA_OP == 3)
                {
                    _4331 = _4314;
                }
                else
                {
                    if (S3_ALPHA_OP == 4)
                    {
                        _4331 = _4297 * _4314;
                    }
                    else
                    {
                        if (S3_ALPHA_OP == 5)
                        {
                            _4331 = (_4297 * _4314) * 2.0;
                        }
                        else
                        {
                            if (S3_ALPHA_OP == 7)
                            {
                                _4331 = _4297 + _4314;
                            }
                            else
                            {
                                if (S3_ALPHA_OP == 13)
                                {
                                    _4331 = mix(_4314, _4297, vec4(_2106.w));
                                }
                                else
                                {
                                    if (S3_ALPHA_OP == 14)
                                    {
                                        _4331 = mix(_4314, _4297, vec4(SceneMaterial_1.gTextureFactor.w));
                                    }
                                    else
                                    {
                                        if (S3_ALPHA_OP == 16)
                                        {
                                            _4331 = mix(_4314, _4297, vec4(_3646.w));
                                        }
                                        else
                                        {
                                            _4331 = _3646;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            _3646 = vec4(_4248.xyz, _4331.w);
        }
        _4778 = _3646;
    }
    if (ALPHA_TEST != 0)
    {
        if (_4776.w <= SceneMaterial_1.gAlphaRef.x)
        {
            discard;
        }
    }
    vec4 _4783 = _4776;
    vec4 _4784 = _4777;
    vec4 _4785 = _4778;
    vec3 _4380;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        float _4441 = length(vNormal.xyz);
        vec3 _4438;
        if (_4441 > 9.9999999747524270787835121154785e-07)
        {
            _4438 = vNormal.xyz / vec3(_4441);
        }
        else
        {
            _4438 = vec3(0.0, 0.0, -1.0);
        }
        _4380 = _4438;
    }
    else
    {
        vec3 _4434 = dFdx(vView.xyz);
        vec3 _4437 = dFdy(vView.xyz);
        vec3 _4409 = normalize(cross(_4434, _4437));
        vec3 _4403;
        if (dot(_4409, vView.xyz) > 0.0)
        {
            _4403 = -_4409;
        }
        else
        {
            _4403 = _4409;
        }
        float _4416 = length(vNormal.xyz);
        if (_4416 > 9.9999999747524270787835121154785e-07)
        {
            _4403 = vNormal.xyz / vec3(_4416);
        }
        else
        {
            _4403 = vec3(0.0, 0.0, -1.0);
        }
        if (dot(_4403, _4403) < (-0.89999997615814208984375))
        {
            _4403 = -_4403;
        }
        _4380 = _4403;
    }
    vec3 _4450;
    if (lit)
    {
        vec3 _4541 = clamp(_4783.xyz, vec3(0.0), vec3(1.0));
        vec3 _4547 = abs(_4541);
        vec3 _4549 = _4547 * vec3(0.077399380505084991455078125);
        vec3 _4554 = pow((_4547 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _4542;
        if (_4547.x <= 0.040449999272823333740234375)
        {
            _4542 = _4549.x;
        }
        else
        {
            _4542 = _4554.x;
        }
        float _4543;
        if (_4547.y <= 0.040449999272823333740234375)
        {
            _4543 = _4549.y;
        }
        else
        {
            _4543 = _4554.y;
        }
        float _4544;
        if (_4547.z <= 0.040449999272823333740234375)
        {
            _4544 = _4549.z;
        }
        else
        {
            _4544 = _4554.z;
        }
        vec3 _4586 = clamp(_4784.xyz, vec3(0.0), vec3(1.0));
        vec3 _4592 = abs(_4586);
        vec3 _4594 = _4592 * vec3(0.077399380505084991455078125);
        vec3 _4599 = pow((_4592 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
        float _4587;
        if (_4592.x <= 0.040449999272823333740234375)
        {
            _4587 = _4594.x;
        }
        else
        {
            _4587 = _4599.x;
        }
        float _4588;
        if (_4592.y <= 0.040449999272823333740234375)
        {
            _4588 = _4594.y;
        }
        else
        {
            _4588 = _4599.y;
        }
        float _4589;
        if (_4592.z <= 0.040449999272823333740234375)
        {
            _4589 = _4594.z;
        }
        else
        {
            _4589 = _4599.z;
        }
        _4450 = max((vec3(ivec3(sign(_4541))) * vec3(_4542, _4543, _4544)) - (vec3(ivec3(sign(_4586))) * vec3(_4587, _4588, _4589)), vec3(0.0));
    }
    else
    {
        _4450 = vec3(0.0);
    }
    bool _4635 = (SceneObject_1.gObjectFlags.x & 64) != 0;
    bool _4451;
    if (lit)
    {
        _4451 = (SceneObject_1.gObjectFlags.x & 4) != 0;
    }
    else
    {
        _4451 = false;
    }
    float _4452;
    if (_4451)
    {
        _4452 = clamp(SceneMaterial_1.gMatSpecular.x, 0.0, 1.0);
    }
    else
    {
        _4452 = 0.0;
    }
    if (_4635)
    {
        _4452 = clamp(SceneMaterial_1.gTextureFactor.w, 0.0, 1.0);
    }
    vec4 _4754 = vec4(_4450, _4452);
    int _4453;
    if (lit)
    {
        if ((SceneObject_1.gObjectFlags.x & 16) != 0)
        {
            _4453 = 3;
        }
        else
        {
            _4453 = 1;
        }
    }
    else
    {
        _4453 = 0;
    }
    vec3 _4657 = _4380 / vec3((abs(_4380.x) + abs(_4380.y)) + abs(_4380.z));
    vec2 _4643;
    if (_4657.z < 0.0)
    {
        float _4644;
        if (_4657.x >= 0.0)
        {
            _4644 = 1.0;
        }
        else
        {
            _4644 = -1.0;
        }
        float _4645;
        if (_4657.y >= 0.0)
        {
            _4645 = 1.0;
        }
        else
        {
            _4645 = -1.0;
        }
        _4643 = (vec2(1.0) - abs(_4657.yx)) * vec2(_4644, _4645);
    }
    else
    {
        _4643 = _4657.xy;
    }
    if (lit)
    {
        int _4515 = _4453;
        if (_4635)
        {
            _4453 = 1024;
        }
        else
        {
            _4453 = 0;
        }
        _4452 = float((_4515 + (((SceneObject_1.gObjectFlags.x >> 8) & 255) << 2)) + _4453);
    }
    else
    {
        _4452 = 0.0;
    }
    vec4 _4755 = vec4((_4643 * 0.5) + vec2(0.5), clamp(log2(max(SceneMaterial_1.gMatParams.x, 1.0)) * 0.125, 0.0, 1.0), _4452);
    float _4686;
    if (vView.w != 0.0)
    {
        _4686 = clamp((SceneEnvironment_1.gFogRange.y - abs(vView.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
    }
    else
    {
        _4686 = 1.0;
    }
    vec4 _4756 = vec4(SceneEnvironment_1.gFogColor.xyz, _4686);
    vec3 _4711 = clamp(_4785.xyz, vec3(0.0), vec3(1.0));
    vec3 _4717 = abs(_4711);
    vec3 _4719 = _4717 * vec3(0.077399380505084991455078125);
    vec3 _4724 = pow((_4717 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _4712;
    if (_4717.x <= 0.040449999272823333740234375)
    {
        _4712 = _4719.x;
    }
    else
    {
        _4712 = _4724.x;
    }
    float _4713;
    if (_4717.y <= 0.040449999272823333740234375)
    {
        _4713 = _4719.y;
    }
    else
    {
        _4713 = _4724.y;
    }
    float _4714;
    if (_4717.z <= 0.040449999272823333740234375)
    {
        _4714 = _4719.z;
    }
    else
    {
        _4714 = _4724.z;
    }
    rhi_FragColor = _4754;
    rhi_FragColor1 = _4755;
    rhi_FragColor2 = _4756;
    rhi_FragColor3 = vec4(vec3(ivec3(sign(_4711))) * vec3(_4712, _4713, _4714), 1.0);
}

