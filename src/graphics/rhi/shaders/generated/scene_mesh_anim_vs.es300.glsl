#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Scene3D.slang (VSMeshAnimated SCENE_DISCARD=0), не править

struct _MatrixStorage_float4x4_ColMajorstd140
{
    vec4 data[4];
};

struct _Array_std140_vector_float_4_4
{
    vec4 data[4];
};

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

struct _Array_std140_vector_int_4_4
{
    ivec4 data[4];
};

layout(std140) uniform SceneObject
{
    _MatrixStorage_float4x4_ColMajorstd140 gWorld;
    ivec4 gObjectFlags;
    _Array_std140_vector_float_4_4 gEnvMatrix;
    vec4 gEnvCamera;
} SceneObject_1;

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
    vec4 gCabDimming;
    vec4 gDialTint;
    vec4 gDialParams;
} SceneEnvironment_1;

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

struct RhiConstants_std140
{
    float flipY;
};

uniform RhiConstants_std140 rhi;

layout(location = 0) in vec3 inPos;
layout(location = 1) in vec3 inNormal;
layout(location = 4) in vec2 inUv0;
layout(location = 5) in vec2 inUv1;
layout(location = 6) in vec2 inUv2;
layout(location = 7) in vec2 inUv3;
out vec4 vDiffuse;
out vec4 vSpecular;
out vec2 vUv0;
out vec2 vUv1;
out vec2 vUv2;
out vec2 vUv3;
out float vFog;

void main()
{
    int fade;
    if ((SceneObject_1.gObjectFlags.w & 4) != 0)
    {
        fade = (SceneObject_1.gObjectFlags.w >> 8) & 255;
    }
    else
    {
        fade = -1;
    }
    bool _54 = (SceneObject_1.gObjectFlags.w & 2) != 0;
    vec4 _3890;
    vec4 _3891;
    vec4 _3892;
    vec2 _3893;
    vec2 _3894;
    vec2 _3895;
    float _3897;
    do
    {
        vec2 _3926 = vec2(0.0);
        vec2 _3927 = vec2(0.0);
        vec2 _3928 = vec2(0.0);
        float _3930 = 1.0;
        vec4 _1309 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
        vec4 _1314 = _1309 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
        vec4 _3923 = vec4(_1314.x, _1314.y * rhi.flipY, (2.0 * _1314.z) - _1314.w, _1314.w);
        if ((SceneObject_1.gObjectFlags.w & 1) != 0)
        {
            _3930 = clamp((SceneEnvironment_1.gFogRange.y - abs(_1309.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        vec4 _3924;
        vec4 _3925;
        if (SceneMaterial_1.gMatFlags.x == 0)
        {
            _3924 = vec4(1.0);
            _3925 = vec4(0.0);
            if (SceneEnvironment_1.gCabDimming.x != 0.0)
            {
                vec4 _1343 = _3924;
                vec3 _1348 = _1343.xyz * (1.0 - SceneEnvironment_1.gCabDimming.x);
                vec4 _4000 = _1343;
                _4000.x = _1348.x;
                _4000.y = _1348.y;
                _4000.z = _1348.z;
                _3924 = _4000;
            }
            _3890 = _3923;
            _3891 = _3924;
            _3892 = _3925;
            _3893 = _3926;
            _3894 = _3927;
            _3895 = _3928;
            _3897 = _3930;
            break;
        }
        vec3 _1283;
        if (SceneObject_1.gObjectFlags.y != 0)
        {
            _1283 = ((vec4(inNormal, 0.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        }
        else
        {
            _1283 = vec3(0.0);
        }
        vec4 _1824;
        do
        {
            if (SceneMaterial_1.gMatSources.x == 1)
            {
                _1824 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.x == 2)
            {
                _1824 = vec4(0.0);
                break;
            }
            _1824 = SceneMaterial_1.gMatDiffuse;
            break;
        } while(false);
        vec4 _1837;
        do
        {
            if (SceneMaterial_1.gMatSources.y == 1)
            {
                _1837 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.y == 2)
            {
                _1837 = vec4(0.0);
                break;
            }
            _1837 = SceneMaterial_1.gMatAmbient;
            break;
        } while(false);
        vec4 _1850;
        do
        {
            if (SceneMaterial_1.gMatSources.z == 1)
            {
                _1850 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.z == 2)
            {
                _1850 = vec4(0.0);
                break;
            }
            _1850 = SceneMaterial_1.gMatEmissive;
            break;
        } while(false);
        vec4 _1863;
        do
        {
            if (SceneMaterial_1.gMatSources.w == 1)
            {
                _1863 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.w == 2)
            {
                _1863 = vec4(0.0);
                break;
            }
            _1863 = SceneMaterial_1.gMatSpecular;
            break;
        } while(false);
        int _1287 = 0;
        vec3 _1284 = SceneEnvironment_1.gAmbient.xyz;
        vec3 _1285 = vec3(0.0);
        vec3 _1286 = vec3(0.0);
        vec3 _1411 = _1309.xyz;
        vec3 _1288;
        float _1289;
        bool _1290;
        vec3 _1291;
        float _1292;
        for (;;)
        {
            if (!(_1287 < 8))
            {
                break;
            }
            if (_1287 >= SceneEnvironment_1.gLightCount.x)
            {
                break;
            }
            int _1427 = _1287;
            int _1433 = int(SceneEnvironment_1.gLights.data[_1427].attenuation.w);
            bool _1436 = SceneEnvironment_1.gLights.data[_1427].spot.z != 0.0;
            if (_1436)
            {
                _1288 = SceneEnvironment_1.gLights.data[_1427].direction.xyz;
            }
            else
            {
                _1288 = (vec4(SceneEnvironment_1.gLights.data[_1427].direction.xyz, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
            }
            if (_1433 == 3)
            {
                _1291 = -normalize(_1288);
                _1292 = 1.0;
            }
            else
            {
                if (_1436)
                {
                    _1291 = SceneEnvironment_1.gLights.data[_1427].position.xyz;
                }
                else
                {
                    _1291 = (vec4(SceneEnvironment_1.gLights.data[_1427].position.xyz, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                }
                vec3 _1464 = _1291 - _1411;
                float _1466 = max(length(_1464), 9.9999999747524270787835121154785e-07);
                vec3 _1468 = _1464 / vec3(_1466);
                if (_1466 > SceneEnvironment_1.gLights.data[_1427].position.w)
                {
                    _1289 = 0.0;
                }
                else
                {
                    _1289 = 1.0 / max((SceneEnvironment_1.gLights.data[_1427].attenuation.x + (SceneEnvironment_1.gLights.data[_1427].attenuation.y * _1466)) + ((SceneEnvironment_1.gLights.data[_1427].attenuation.z * _1466) * _1466), 9.9999999747524270787835121154785e-07);
                }
                if (_1433 == 2)
                {
                    float _1492 = dot(-_1468, normalize(_1288));
                    if (_1492 <= SceneEnvironment_1.gLights.data[_1427].spot.y)
                    {
                        _1292 = 0.0;
                    }
                    else
                    {
                        if (_1492 < SceneEnvironment_1.gLights.data[_1427].spot.x)
                        {
                            _1292 = _1289 * pow(max((_1492 - SceneEnvironment_1.gLights.data[_1427].spot.y) / max(SceneEnvironment_1.gLights.data[_1427].spot.x - SceneEnvironment_1.gLights.data[_1427].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneEnvironment_1.gLights.data[_1427].direction.w);
                        }
                        else
                        {
                            _1292 = _1289;
                        }
                    }
                }
                else
                {
                    _1292 = _1289;
                }
                _1291 = _1468;
            }
            float _1523 = max(dot(_1283, _1291), 0.0);
            if (_54)
            {
                _1290 = _1523 > 0.0;
            }
            else
            {
                _1290 = false;
            }
            if (_1290)
            {
                _1286 += ((SceneEnvironment_1.gLights.data[_1427].specular.xyz * pow(max(dot(_1283, normalize(_1291 + vec3(0.0, 0.0, -1.0))), 0.0), max(SceneMaterial_1.gMatParams.x, 9.9999997473787516355514526367188e-05))) * _1292);
            }
            _1287++;
            _1284 += (SceneEnvironment_1.gLights.data[_1427].ambient.xyz * _1292);
            _1285 += ((SceneEnvironment_1.gLights.data[_1427].diffuse.xyz * _1523) * _1292);
            continue;
        }
        if (SceneEnvironment_1.gCabDimming.x == 0.0)
        {
            _1290 = SceneEnvironment_1.gCabDimming.y == 0.0;
        }
        else
        {
            _1290 = false;
        }
        if (_1290)
        {
            vec3 _1947 = clamp((_1850.xyz + (_1837.xyz * _1284)) + (_1824.xyz * _1285), vec3(0.0), vec3(1.0));
            vec4 _4011 = _3924;
            _4011.x = _1947.x;
            _4011.y = _1947.y;
            _4011.z = _1947.z;
            _3924 = _4011;
        }
        else
        {
            vec3 _1593 = min(clamp(((_1850.xyz + (_1837.xyz * _1284)) * (1.0 - SceneEnvironment_1.gCabDimming.x)) + (_1824.xyz * _1285), vec3(0.0), vec3(1.0)), vec3(1.0 - SceneEnvironment_1.gCabDimming.y));
            vec4 _4005 = _3924;
            _4005.x = _1593.x;
            _4005.y = _1593.y;
            _4005.z = _1593.z;
            _3924 = _4005;
        }
        vec4 _4017 = _3924;
        _4017.w = _1824.w;
        _3924 = _4017;
        if (fade >= 0)
        {
            _1290 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _1290 = false;
        }
        if (_1290)
        {
            float _1626 = (SceneMaterial_1.gMatParams.z * float(fade)) * 0.0039215688593685626983642578125;
            if (_1626 > 0.9900000095367431640625)
            {
                _1289 = 1.0;
            }
            else
            {
                _1289 = _1626;
            }
            vec4 _4019 = _3924;
            _4019.w = _1289;
            _3924 = _4019;
        }
        vec3 _1950 = clamp(_1863.xyz * _1286, vec3(0.0), vec3(1.0));
        if (SceneEnvironment_1.gCabDimming.z != 0.0)
        {
            _1290 = true;
        }
        else
        {
            _1290 = SceneEnvironment_1.gCabDimming.x != 0.0;
        }
        if (_1290)
        {
            _1290 = true;
        }
        else
        {
            _1290 = SceneEnvironment_1.gCabDimming.y != 0.0;
        }
        if (_1290)
        {
            _1288 = min(_1950, max((vec3(1.0) - vec3(SceneEnvironment_1.gCabDimming.y)) - _3924.xyz, vec3(0.0)));
        }
        else
        {
            _1288 = _1950;
        }
        vec4 _1666 = vec4(_1288, 0.0);
        _3925 = _1666;
        _3890 = _3923;
        _3891 = _3924;
        _3892 = _1666;
        _3893 = _3926;
        _3894 = _3927;
        _3895 = _3928;
        _3897 = _3930;
        break;
    } while(false);
    vec4 _3974 = _3890;
    vec4 _3975 = _3891;
    vec4 _3976 = _3892;
    vec2 _3977 = _3893;
    vec2 _3978 = _3894;
    vec2 _3979 = _3895;
    float _3981 = _3897;
    vec2 _1965;
    do
    {
        vec2 _1966 = inUv0;
        if (SceneMaterial_1.gUvMode.x == 0)
        {
            _1965 = _1966;
            break;
        }
        bool _1994 = (SceneMaterial_1.gUvMode.x & 16) != 0;
        bool _1996 = (SceneMaterial_1.gUvMode.x & 2) != 0;
        float _1967;
        float _1968;
        if (_1996)
        {
            float _2000 = SceneMaterial_1.gUvMove.data[0].z * SceneFrame_1.gFrameTime.x;
            _1967 = sin(_2000);
            _1968 = cos(_2000);
        }
        else
        {
            _1967 = 0.0;
            _1968 = 1.0;
        }
        bool _2005 = (SceneMaterial_1.gUvMode.x & 1) != 0;
        bool _1969;
        if (_2005)
        {
            if (_1994)
            {
                _1969 = _1996;
            }
            else
            {
                _1969 = false;
            }
            _1969 = !_1969;
        }
        else
        {
            _1969 = false;
        }
        vec2 _1970;
        if (_1969)
        {
            vec2 _2018 = SceneMaterial_1.gUvMove.data[0].xy * SceneFrame_1.gFrameTime.x;
            _1970 = _2018 - trunc(_2018);
        }
        else
        {
            _1970 = vec2(0.0);
        }
        bool _2023 = (SceneMaterial_1.gUvMode.x & 8) != 0;
        if (_2023)
        {
            float _2025 = SceneFrame_1.gFrameTime.x * 4.5;
            _1967 = sin(_2025);
            _1968 = cos(_2025);
        }
        int _2029 = SceneMaterial_1.gUvMode.x >> 8;
        if (_1994)
        {
            if (_2005)
            {
                _1966 += _1970;
            }
            else
            {
                if (_1996)
                {
                    vec2 _2042 = _1966 - SceneMaterial_1.gUvParams.data[0].xy;
                    float _2043 = _2042.y;
                    float _2046 = _2042.x;
                    _1966 = vec2(((_2043 * _1967) + (_1968 * _2046)) + SceneMaterial_1.gUvParams.data[0].x, ((_2043 * _1968) - (_1967 * _2046)) + SceneMaterial_1.gUvParams.data[0].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.x & 4) != 0)
                    {
                        vec2 _2144;
                        do
                        {
                            vec3 _2145 = inPos;
                            bool _2152 = _2029 == 3;
                            if (_2152)
                            {
                                _2145 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2158 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2163 = _2158.z;
                                _2145 = vec3(-_2158.x, -_2158.y, _2163);
                                if (abs(_2163) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _4025 = _2145;
                                    _4025.z = 0.001000000047497451305389404296875;
                                    _2145 = _4025;
                                }
                                else
                                {
                                    if (_2145.z > 1.0)
                                    {
                                        vec3 _4023 = _2145;
                                        _4023.z = 1.0;
                                        _2145 = _4023;
                                    }
                                    else
                                    {
                                        if (_2145.z < (-1.0))
                                        {
                                            vec3 _4021 = _2145;
                                            _4021.z = -1.0;
                                            _2145 = _4021;
                                        }
                                    }
                                }
                                vec3 _2185 = _2145;
                                _2185.x = clamp(_2185.x, -1.0, 1.0);
                                _2145 = _2185;
                            }
                            if (_2029 == 0)
                            {
                                if (_2145.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _4029 = _2145;
                                    _4029.z = 9.9999997473787516355514526367188e-06;
                                    _2145 = _4029;
                                }
                                float _2223 = abs(_2145.z);
                                _2144 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _2145.x) * 0.5) / _2223) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _2145.y) * 0.5) / _2223) + 0.5);
                                break;
                            }
                            bool _2240 = _2029 == 1;
                            bool _2146;
                            if (_2240)
                            {
                                _2146 = true;
                            }
                            else
                            {
                                _2146 = _2029 == 2;
                            }
                            if (_2146)
                            {
                                float _2147;
                                if (_2240)
                                {
                                    _2147 = acos(_2145.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2147 = 1.0 - (_2145.z * 0.5);
                                }
                                float _2260 = acos(_2145.x);
                                float _2148;
                                if (_2145.y < 0.0)
                                {
                                    _2148 = 6.28318500518798828125 - _2260;
                                }
                                else
                                {
                                    _2148 = _2260;
                                }
                                _2144 = vec2(_2148 * 0.15915493667125701904296875, _2147);
                                break;
                            }
                            if (_2152)
                            {
                                _2144 = vec2((_2145.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2145.z * 0.25));
                                break;
                            }
                            _2144 = _1966;
                            break;
                        } while(false);
                        _1966 = _2144;
                    }
                }
            }
            _1965 = _1966;
            break;
        }
        if (_2005)
        {
            _1966 += _1970;
        }
        if (_1996)
        {
            vec2 _2076 = _1966 - SceneMaterial_1.gUvParams.data[0].xy;
            float _2077 = _2076.y;
            float _2080 = _2076.x;
            _1966 = vec2(((_2077 * _1967) + (_1968 * _2080)) + SceneMaterial_1.gUvParams.data[0].x, ((_2077 * _1968) - (_1967 * _2080)) + SceneMaterial_1.gUvParams.data[0].y);
        }
        bool _2096 = (SceneMaterial_1.gUvMode.x & 4) != 0;
        if (_2096)
        {
            vec2 _2287;
            do
            {
                vec3 _2288 = inPos;
                bool _2295 = _2029 == 3;
                if (_2295)
                {
                    _2288 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2301 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2306 = _2301.z;
                    _2288 = vec3(-_2301.x, -_2301.y, _2306);
                    if (abs(_2306) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4035 = _2288;
                        _4035.z = 9.9999997473787516355514526367188e-06;
                        _2288 = _4035;
                    }
                    else
                    {
                        if (_2288.z > 1.0)
                        {
                            vec3 _4033 = _2288;
                            _4033.z = 1.0;
                            _2288 = _4033;
                        }
                        else
                        {
                            if (_2288.z < (-1.0))
                            {
                                vec3 _4031 = _2288;
                                _4031.z = -1.0;
                                _2288 = _4031;
                            }
                        }
                    }
                    vec3 _2328 = _2288;
                    _2328.x = clamp(_2328.x, -1.0, 1.0);
                    _2288 = _2328;
                }
                if (_2029 == 0)
                {
                    if (_2288.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4039 = _2288;
                        _4039.z = 9.9999997473787516355514526367188e-06;
                        _2288 = _4039;
                    }
                    float _2366 = abs(_2288.z);
                    _2287 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _2288.x) * 0.5) / _2366) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _2288.y) * 0.5) / _2366) + 0.5);
                    break;
                }
                bool _2383 = _2029 == 1;
                bool _2289;
                if (_2383)
                {
                    _2289 = true;
                }
                else
                {
                    _2289 = _2029 == 2;
                }
                if (_2289)
                {
                    float _2290;
                    if (_2383)
                    {
                        _2290 = acos(_2288.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2290 = 1.0 - (_2288.z * 0.5);
                    }
                    float _2403 = acos(_2288.x);
                    float _2291;
                    if (_2288.y < 0.0)
                    {
                        _2291 = 6.28318500518798828125 - _2403;
                    }
                    else
                    {
                        _2291 = _2403;
                    }
                    _2287 = vec2(_2291 * 0.15915493667125701904296875, _2290);
                    break;
                }
                if (_2295)
                {
                    _2287 = vec2((_2288.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2288.z * 0.25));
                    break;
                }
                _2287 = _1966;
                break;
            } while(false);
            _1966 = _2287;
        }
        if (_2023)
        {
            float _2108 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2115 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1971;
            if (_2096)
            {
                _1971 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1971 = 0.00999999977648258209228515625;
            }
            vec2 _4041 = _1966;
            _4041.y = _4041.y + (((_2115 * _1968) - (_2108 * _1967)) * _1971);
            _4041.x = _4041.x + (((_2108 * _1968) + (_2115 * _1967)) * _1971);
            _1966 = _4041;
        }
        _1965 = _1966;
        break;
    } while(false);
    vec2 _2429;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _2429 = _1965;
    }
    else
    {
        _2429 = vec2(0.0);
    }
    _3977 = _2429;
    vec2 _2441;
    do
    {
        vec2 _2442 = inUv1;
        if (SceneMaterial_1.gUvMode.y == 0)
        {
            _2441 = _2442;
            break;
        }
        bool _2470 = (SceneMaterial_1.gUvMode.y & 16) != 0;
        bool _2472 = (SceneMaterial_1.gUvMode.y & 2) != 0;
        float _2443;
        float _2444;
        if (_2472)
        {
            float _2476 = SceneMaterial_1.gUvMove.data[1].z * SceneFrame_1.gFrameTime.x;
            _2443 = sin(_2476);
            _2444 = cos(_2476);
        }
        else
        {
            _2443 = 0.0;
            _2444 = 1.0;
        }
        bool _2481 = (SceneMaterial_1.gUvMode.y & 1) != 0;
        bool _2445;
        if (_2481)
        {
            if (_2470)
            {
                _2445 = _2472;
            }
            else
            {
                _2445 = false;
            }
            _2445 = !_2445;
        }
        else
        {
            _2445 = false;
        }
        vec2 _2446;
        if (_2445)
        {
            vec2 _2494 = SceneMaterial_1.gUvMove.data[1].xy * SceneFrame_1.gFrameTime.x;
            _2446 = _2494 - trunc(_2494);
        }
        else
        {
            _2446 = vec2(0.0);
        }
        bool _2499 = (SceneMaterial_1.gUvMode.y & 8) != 0;
        if (_2499)
        {
            float _2501 = SceneFrame_1.gFrameTime.x * 4.5;
            _2443 = sin(_2501);
            _2444 = cos(_2501);
        }
        int _2505 = SceneMaterial_1.gUvMode.y >> 8;
        if (_2470)
        {
            if (_2481)
            {
                _2442 += _2446;
            }
            else
            {
                if (_2472)
                {
                    vec2 _2518 = _2442 - SceneMaterial_1.gUvParams.data[1].xy;
                    float _2519 = _2518.y;
                    float _2522 = _2518.x;
                    _2442 = vec2(((_2519 * _2443) + (_2444 * _2522)) + SceneMaterial_1.gUvParams.data[1].x, ((_2519 * _2444) - (_2443 * _2522)) + SceneMaterial_1.gUvParams.data[1].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.y & 4) != 0)
                    {
                        vec2 _2620;
                        do
                        {
                            vec3 _2621 = inPos;
                            bool _2628 = _2505 == 3;
                            if (_2628)
                            {
                                _2621 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2634 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2639 = _2634.z;
                                _2621 = vec3(-_2634.x, -_2634.y, _2639);
                                if (abs(_2639) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _4051 = _2621;
                                    _4051.z = 0.001000000047497451305389404296875;
                                    _2621 = _4051;
                                }
                                else
                                {
                                    if (_2621.z > 1.0)
                                    {
                                        vec3 _4049 = _2621;
                                        _4049.z = 1.0;
                                        _2621 = _4049;
                                    }
                                    else
                                    {
                                        if (_2621.z < (-1.0))
                                        {
                                            vec3 _4047 = _2621;
                                            _4047.z = -1.0;
                                            _2621 = _4047;
                                        }
                                    }
                                }
                                vec3 _2661 = _2621;
                                _2661.x = clamp(_2661.x, -1.0, 1.0);
                                _2621 = _2661;
                            }
                            if (_2505 == 0)
                            {
                                if (_2621.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _4055 = _2621;
                                    _4055.z = 9.9999997473787516355514526367188e-06;
                                    _2621 = _4055;
                                }
                                float _2699 = abs(_2621.z);
                                _2620 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _2621.x) * 0.5) / _2699) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _2621.y) * 0.5) / _2699) + 0.5);
                                break;
                            }
                            bool _2716 = _2505 == 1;
                            bool _2622;
                            if (_2716)
                            {
                                _2622 = true;
                            }
                            else
                            {
                                _2622 = _2505 == 2;
                            }
                            if (_2622)
                            {
                                float _2623;
                                if (_2716)
                                {
                                    _2623 = acos(_2621.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2623 = 1.0 - (_2621.z * 0.5);
                                }
                                float _2736 = acos(_2621.x);
                                float _2624;
                                if (_2621.y < 0.0)
                                {
                                    _2624 = 6.28318500518798828125 - _2736;
                                }
                                else
                                {
                                    _2624 = _2736;
                                }
                                _2620 = vec2(_2624 * 0.15915493667125701904296875, _2623);
                                break;
                            }
                            if (_2628)
                            {
                                _2620 = vec2((_2621.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2621.z * 0.25));
                                break;
                            }
                            _2620 = _2442;
                            break;
                        } while(false);
                        _2442 = _2620;
                    }
                }
            }
            _2441 = _2442;
            break;
        }
        if (_2481)
        {
            _2442 += _2446;
        }
        if (_2472)
        {
            vec2 _2552 = _2442 - SceneMaterial_1.gUvParams.data[1].xy;
            float _2553 = _2552.y;
            float _2556 = _2552.x;
            _2442 = vec2(((_2553 * _2443) + (_2444 * _2556)) + SceneMaterial_1.gUvParams.data[1].x, ((_2553 * _2444) - (_2443 * _2556)) + SceneMaterial_1.gUvParams.data[1].y);
        }
        bool _2572 = (SceneMaterial_1.gUvMode.y & 4) != 0;
        if (_2572)
        {
            vec2 _2763;
            do
            {
                vec3 _2764 = inPos;
                bool _2771 = _2505 == 3;
                if (_2771)
                {
                    _2764 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2777 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2782 = _2777.z;
                    _2764 = vec3(-_2777.x, -_2777.y, _2782);
                    if (abs(_2782) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4061 = _2764;
                        _4061.z = 9.9999997473787516355514526367188e-06;
                        _2764 = _4061;
                    }
                    else
                    {
                        if (_2764.z > 1.0)
                        {
                            vec3 _4059 = _2764;
                            _4059.z = 1.0;
                            _2764 = _4059;
                        }
                        else
                        {
                            if (_2764.z < (-1.0))
                            {
                                vec3 _4057 = _2764;
                                _4057.z = -1.0;
                                _2764 = _4057;
                            }
                        }
                    }
                    vec3 _2804 = _2764;
                    _2804.x = clamp(_2804.x, -1.0, 1.0);
                    _2764 = _2804;
                }
                if (_2505 == 0)
                {
                    if (_2764.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4065 = _2764;
                        _4065.z = 9.9999997473787516355514526367188e-06;
                        _2764 = _4065;
                    }
                    float _2842 = abs(_2764.z);
                    _2763 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _2764.x) * 0.5) / _2842) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _2764.y) * 0.5) / _2842) + 0.5);
                    break;
                }
                bool _2859 = _2505 == 1;
                bool _2765;
                if (_2859)
                {
                    _2765 = true;
                }
                else
                {
                    _2765 = _2505 == 2;
                }
                if (_2765)
                {
                    float _2766;
                    if (_2859)
                    {
                        _2766 = acos(_2764.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2766 = 1.0 - (_2764.z * 0.5);
                    }
                    float _2879 = acos(_2764.x);
                    float _2767;
                    if (_2764.y < 0.0)
                    {
                        _2767 = 6.28318500518798828125 - _2879;
                    }
                    else
                    {
                        _2767 = _2879;
                    }
                    _2763 = vec2(_2767 * 0.15915493667125701904296875, _2766);
                    break;
                }
                if (_2771)
                {
                    _2763 = vec2((_2764.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2764.z * 0.25));
                    break;
                }
                _2763 = _2442;
                break;
            } while(false);
            _2442 = _2763;
        }
        if (_2499)
        {
            float _2584 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2591 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _2447;
            if (_2572)
            {
                _2447 = 0.00124999997206032276153564453125;
            }
            else
            {
                _2447 = 0.00999999977648258209228515625;
            }
            vec2 _4067 = _2442;
            _4067.y = _4067.y + (((_2591 * _2444) - (_2584 * _2443)) * _2447);
            _4067.x = _4067.x + (((_2584 * _2444) + (_2591 * _2443)) * _2447);
            _2442 = _4067;
        }
        _2441 = _2442;
        break;
    } while(false);
    vec2 _2905;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _2905 = _2441;
    }
    else
    {
        _2905 = vec2(0.0);
    }
    _3978 = _2905;
    vec2 _2917;
    do
    {
        vec2 _2918 = inUv2;
        if (SceneMaterial_1.gUvMode.z == 0)
        {
            _2917 = _2918;
            break;
        }
        bool _2946 = (SceneMaterial_1.gUvMode.z & 16) != 0;
        bool _2948 = (SceneMaterial_1.gUvMode.z & 2) != 0;
        float _2919;
        float _2920;
        if (_2948)
        {
            float _2952 = SceneMaterial_1.gUvMove.data[2].z * SceneFrame_1.gFrameTime.x;
            _2919 = sin(_2952);
            _2920 = cos(_2952);
        }
        else
        {
            _2919 = 0.0;
            _2920 = 1.0;
        }
        bool _2957 = (SceneMaterial_1.gUvMode.z & 1) != 0;
        bool _2921;
        if (_2957)
        {
            if (_2946)
            {
                _2921 = _2948;
            }
            else
            {
                _2921 = false;
            }
            _2921 = !_2921;
        }
        else
        {
            _2921 = false;
        }
        vec2 _2922;
        if (_2921)
        {
            vec2 _2970 = SceneMaterial_1.gUvMove.data[2].xy * SceneFrame_1.gFrameTime.x;
            _2922 = _2970 - trunc(_2970);
        }
        else
        {
            _2922 = vec2(0.0);
        }
        bool _2975 = (SceneMaterial_1.gUvMode.z & 8) != 0;
        if (_2975)
        {
            float _2977 = SceneFrame_1.gFrameTime.x * 4.5;
            _2919 = sin(_2977);
            _2920 = cos(_2977);
        }
        int _2981 = SceneMaterial_1.gUvMode.z >> 8;
        if (_2946)
        {
            if (_2957)
            {
                _2918 += _2922;
            }
            else
            {
                if (_2948)
                {
                    vec2 _2994 = _2918 - SceneMaterial_1.gUvParams.data[2].xy;
                    float _2995 = _2994.y;
                    float _2998 = _2994.x;
                    _2918 = vec2(((_2995 * _2919) + (_2920 * _2998)) + SceneMaterial_1.gUvParams.data[2].x, ((_2995 * _2920) - (_2919 * _2998)) + SceneMaterial_1.gUvParams.data[2].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.z & 4) != 0)
                    {
                        vec2 _3096;
                        do
                        {
                            vec3 _3097 = inPos;
                            bool _3104 = _2981 == 3;
                            if (_3104)
                            {
                                _3097 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _3110 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _3115 = _3110.z;
                                _3097 = vec3(-_3110.x, -_3110.y, _3115);
                                if (abs(_3115) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _4077 = _3097;
                                    _4077.z = 0.001000000047497451305389404296875;
                                    _3097 = _4077;
                                }
                                else
                                {
                                    if (_3097.z > 1.0)
                                    {
                                        vec3 _4075 = _3097;
                                        _4075.z = 1.0;
                                        _3097 = _4075;
                                    }
                                    else
                                    {
                                        if (_3097.z < (-1.0))
                                        {
                                            vec3 _4073 = _3097;
                                            _4073.z = -1.0;
                                            _3097 = _4073;
                                        }
                                    }
                                }
                                vec3 _3137 = _3097;
                                _3137.x = clamp(_3137.x, -1.0, 1.0);
                                _3097 = _3137;
                            }
                            if (_2981 == 0)
                            {
                                if (_3097.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _4081 = _3097;
                                    _4081.z = 9.9999997473787516355514526367188e-06;
                                    _3097 = _4081;
                                }
                                float _3175 = abs(_3097.z);
                                _3096 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _3097.x) * 0.5) / _3175) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _3097.y) * 0.5) / _3175) + 0.5);
                                break;
                            }
                            bool _3192 = _2981 == 1;
                            bool _3098;
                            if (_3192)
                            {
                                _3098 = true;
                            }
                            else
                            {
                                _3098 = _2981 == 2;
                            }
                            if (_3098)
                            {
                                float _3099;
                                if (_3192)
                                {
                                    _3099 = acos(_3097.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _3099 = 1.0 - (_3097.z * 0.5);
                                }
                                float _3212 = acos(_3097.x);
                                float _3100;
                                if (_3097.y < 0.0)
                                {
                                    _3100 = 6.28318500518798828125 - _3212;
                                }
                                else
                                {
                                    _3100 = _3212;
                                }
                                _3096 = vec2(_3100 * 0.15915493667125701904296875, _3099);
                                break;
                            }
                            if (_3104)
                            {
                                _3096 = vec2((_3097.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3097.z * 0.25));
                                break;
                            }
                            _3096 = _2918;
                            break;
                        } while(false);
                        _2918 = _3096;
                    }
                }
            }
            _2917 = _2918;
            break;
        }
        if (_2957)
        {
            _2918 += _2922;
        }
        if (_2948)
        {
            vec2 _3028 = _2918 - SceneMaterial_1.gUvParams.data[2].xy;
            float _3029 = _3028.y;
            float _3032 = _3028.x;
            _2918 = vec2(((_3029 * _2919) + (_2920 * _3032)) + SceneMaterial_1.gUvParams.data[2].x, ((_3029 * _2920) - (_2919 * _3032)) + SceneMaterial_1.gUvParams.data[2].y);
        }
        bool _3048 = (SceneMaterial_1.gUvMode.z & 4) != 0;
        if (_3048)
        {
            vec2 _3239;
            do
            {
                vec3 _3240 = inPos;
                bool _3247 = _2981 == 3;
                if (_3247)
                {
                    _3240 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _3253 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _3258 = _3253.z;
                    _3240 = vec3(-_3253.x, -_3253.y, _3258);
                    if (abs(_3258) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4087 = _3240;
                        _4087.z = 9.9999997473787516355514526367188e-06;
                        _3240 = _4087;
                    }
                    else
                    {
                        if (_3240.z > 1.0)
                        {
                            vec3 _4085 = _3240;
                            _4085.z = 1.0;
                            _3240 = _4085;
                        }
                        else
                        {
                            if (_3240.z < (-1.0))
                            {
                                vec3 _4083 = _3240;
                                _4083.z = -1.0;
                                _3240 = _4083;
                            }
                        }
                    }
                    vec3 _3280 = _3240;
                    _3280.x = clamp(_3280.x, -1.0, 1.0);
                    _3240 = _3280;
                }
                if (_2981 == 0)
                {
                    if (_3240.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4091 = _3240;
                        _4091.z = 9.9999997473787516355514526367188e-06;
                        _3240 = _4091;
                    }
                    float _3318 = abs(_3240.z);
                    _3239 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _3240.x) * 0.5) / _3318) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _3240.y) * 0.5) / _3318) + 0.5);
                    break;
                }
                bool _3335 = _2981 == 1;
                bool _3241;
                if (_3335)
                {
                    _3241 = true;
                }
                else
                {
                    _3241 = _2981 == 2;
                }
                if (_3241)
                {
                    float _3242;
                    if (_3335)
                    {
                        _3242 = acos(_3240.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _3242 = 1.0 - (_3240.z * 0.5);
                    }
                    float _3355 = acos(_3240.x);
                    float _3243;
                    if (_3240.y < 0.0)
                    {
                        _3243 = 6.28318500518798828125 - _3355;
                    }
                    else
                    {
                        _3243 = _3355;
                    }
                    _3239 = vec2(_3243 * 0.15915493667125701904296875, _3242);
                    break;
                }
                if (_3247)
                {
                    _3239 = vec2((_3240.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3240.z * 0.25));
                    break;
                }
                _3239 = _2918;
                break;
            } while(false);
            _2918 = _3239;
        }
        if (_2975)
        {
            float _3060 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _3067 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _2923;
            if (_3048)
            {
                _2923 = 0.00124999997206032276153564453125;
            }
            else
            {
                _2923 = 0.00999999977648258209228515625;
            }
            vec2 _4093 = _2918;
            _4093.y = _4093.y + (((_3067 * _2920) - (_3060 * _2919)) * _2923);
            _4093.x = _4093.x + (((_3060 * _2920) + (_3067 * _2919)) * _2923);
            _2918 = _4093;
        }
        _2917 = _2918;
        break;
    } while(false);
    vec2 _3381;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _3381 = _2917;
    }
    else
    {
        _3381 = vec2(0.0);
    }
    _3979 = _3381;
    vec2 _3393;
    do
    {
        vec2 _3394 = inUv3;
        if (SceneMaterial_1.gUvMode.w == 0)
        {
            _3393 = _3394;
            break;
        }
        bool _3422 = (SceneMaterial_1.gUvMode.w & 16) != 0;
        bool _3424 = (SceneMaterial_1.gUvMode.w & 2) != 0;
        float _3395;
        float _3396;
        if (_3424)
        {
            float _3428 = SceneMaterial_1.gUvMove.data[3].z * SceneFrame_1.gFrameTime.x;
            _3395 = sin(_3428);
            _3396 = cos(_3428);
        }
        else
        {
            _3395 = 0.0;
            _3396 = 1.0;
        }
        bool _3433 = (SceneMaterial_1.gUvMode.w & 1) != 0;
        bool _3397;
        if (_3433)
        {
            if (_3422)
            {
                _3397 = _3424;
            }
            else
            {
                _3397 = false;
            }
            _3397 = !_3397;
        }
        else
        {
            _3397 = false;
        }
        vec2 _3398;
        if (_3397)
        {
            vec2 _3446 = SceneMaterial_1.gUvMove.data[3].xy * SceneFrame_1.gFrameTime.x;
            _3398 = _3446 - trunc(_3446);
        }
        else
        {
            _3398 = vec2(0.0);
        }
        bool _3451 = (SceneMaterial_1.gUvMode.w & 8) != 0;
        if (_3451)
        {
            float _3453 = SceneFrame_1.gFrameTime.x * 4.5;
            _3395 = sin(_3453);
            _3396 = cos(_3453);
        }
        int _3457 = SceneMaterial_1.gUvMode.w >> 8;
        if (_3422)
        {
            if (_3433)
            {
                _3394 += _3398;
            }
            else
            {
                if (_3424)
                {
                    vec2 _3470 = _3394 - SceneMaterial_1.gUvParams.data[3].xy;
                    float _3471 = _3470.y;
                    float _3474 = _3470.x;
                    _3394 = vec2(((_3471 * _3395) + (_3396 * _3474)) + SceneMaterial_1.gUvParams.data[3].x, ((_3471 * _3396) - (_3395 * _3474)) + SceneMaterial_1.gUvParams.data[3].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.w & 4) != 0)
                    {
                        vec2 _3572;
                        do
                        {
                            vec3 _3573 = inPos;
                            bool _3580 = _3457 == 3;
                            if (_3580)
                            {
                                _3573 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _3586 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _3591 = _3586.z;
                                _3573 = vec3(-_3586.x, -_3586.y, _3591);
                                if (abs(_3591) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _4103 = _3573;
                                    _4103.z = 0.001000000047497451305389404296875;
                                    _3573 = _4103;
                                }
                                else
                                {
                                    if (_3573.z > 1.0)
                                    {
                                        vec3 _4101 = _3573;
                                        _4101.z = 1.0;
                                        _3573 = _4101;
                                    }
                                    else
                                    {
                                        if (_3573.z < (-1.0))
                                        {
                                            vec3 _4099 = _3573;
                                            _4099.z = -1.0;
                                            _3573 = _4099;
                                        }
                                    }
                                }
                                vec3 _3613 = _3573;
                                _3613.x = clamp(_3613.x, -1.0, 1.0);
                                _3573 = _3613;
                            }
                            if (_3457 == 0)
                            {
                                if (_3573.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _4107 = _3573;
                                    _4107.z = 9.9999997473787516355514526367188e-06;
                                    _3573 = _4107;
                                }
                                float _3651 = abs(_3573.z);
                                _3572 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _3573.x) * 0.5) / _3651) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _3573.y) * 0.5) / _3651) + 0.5);
                                break;
                            }
                            bool _3668 = _3457 == 1;
                            bool _3574;
                            if (_3668)
                            {
                                _3574 = true;
                            }
                            else
                            {
                                _3574 = _3457 == 2;
                            }
                            if (_3574)
                            {
                                float _3575;
                                if (_3668)
                                {
                                    _3575 = acos(_3573.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _3575 = 1.0 - (_3573.z * 0.5);
                                }
                                float _3688 = acos(_3573.x);
                                float _3576;
                                if (_3573.y < 0.0)
                                {
                                    _3576 = 6.28318500518798828125 - _3688;
                                }
                                else
                                {
                                    _3576 = _3688;
                                }
                                _3572 = vec2(_3576 * 0.15915493667125701904296875, _3575);
                                break;
                            }
                            if (_3580)
                            {
                                _3572 = vec2((_3573.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3573.z * 0.25));
                                break;
                            }
                            _3572 = _3394;
                            break;
                        } while(false);
                        _3394 = _3572;
                    }
                }
            }
            _3393 = _3394;
            break;
        }
        if (_3433)
        {
            _3394 += _3398;
        }
        if (_3424)
        {
            vec2 _3504 = _3394 - SceneMaterial_1.gUvParams.data[3].xy;
            float _3505 = _3504.y;
            float _3508 = _3504.x;
            _3394 = vec2(((_3505 * _3395) + (_3396 * _3508)) + SceneMaterial_1.gUvParams.data[3].x, ((_3505 * _3396) - (_3395 * _3508)) + SceneMaterial_1.gUvParams.data[3].y);
        }
        bool _3524 = (SceneMaterial_1.gUvMode.w & 4) != 0;
        if (_3524)
        {
            vec2 _3715;
            do
            {
                vec3 _3716 = inPos;
                bool _3723 = _3457 == 3;
                if (_3723)
                {
                    _3716 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _3729 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _3734 = _3729.z;
                    _3716 = vec3(-_3729.x, -_3729.y, _3734);
                    if (abs(_3734) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4113 = _3716;
                        _4113.z = 9.9999997473787516355514526367188e-06;
                        _3716 = _4113;
                    }
                    else
                    {
                        if (_3716.z > 1.0)
                        {
                            vec3 _4111 = _3716;
                            _4111.z = 1.0;
                            _3716 = _4111;
                        }
                        else
                        {
                            if (_3716.z < (-1.0))
                            {
                                vec3 _4109 = _3716;
                                _4109.z = -1.0;
                                _3716 = _4109;
                            }
                        }
                    }
                    vec3 _3756 = _3716;
                    _3756.x = clamp(_3756.x, -1.0, 1.0);
                    _3716 = _3756;
                }
                if (_3457 == 0)
                {
                    if (_3716.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4117 = _3716;
                        _4117.z = 9.9999997473787516355514526367188e-06;
                        _3716 = _4117;
                    }
                    float _3794 = abs(_3716.z);
                    _3715 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _3716.x) * 0.5) / _3794) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _3716.y) * 0.5) / _3794) + 0.5);
                    break;
                }
                bool _3811 = _3457 == 1;
                bool _3717;
                if (_3811)
                {
                    _3717 = true;
                }
                else
                {
                    _3717 = _3457 == 2;
                }
                if (_3717)
                {
                    float _3718;
                    if (_3811)
                    {
                        _3718 = acos(_3716.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _3718 = 1.0 - (_3716.z * 0.5);
                    }
                    float _3831 = acos(_3716.x);
                    float _3719;
                    if (_3716.y < 0.0)
                    {
                        _3719 = 6.28318500518798828125 - _3831;
                    }
                    else
                    {
                        _3719 = _3831;
                    }
                    _3715 = vec2(_3719 * 0.15915493667125701904296875, _3718);
                    break;
                }
                if (_3723)
                {
                    _3715 = vec2((_3716.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3716.z * 0.25));
                    break;
                }
                _3715 = _3394;
                break;
            } while(false);
            _3394 = _3715;
        }
        if (_3451)
        {
            float _3536 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _3543 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _3399;
            if (_3524)
            {
                _3399 = 0.00124999997206032276153564453125;
            }
            else
            {
                _3399 = 0.00999999977648258209228515625;
            }
            vec2 _4119 = _3394;
            _4119.y = _4119.y + (((_3543 * _3396) - (_3536 * _3395)) * _3399);
            _4119.x = _4119.x + (((_3536 * _3396) + (_3543 * _3395)) * _3399);
            _3394 = _4119;
        }
        _3393 = _3394;
        break;
    } while(false);
    vec2 _3857;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _3857 = _3393;
    }
    else
    {
        _3857 = vec2(0.0);
    }
    gl_Position = _3974;
    vDiffuse = _3975;
    vSpecular = _3976;
    vUv0 = _3977;
    vUv1 = _3978;
    vUv2 = _3979;
    vUv3 = _3857;
    vFog = _3981;
    gl_PointSize = 1.0;
}

