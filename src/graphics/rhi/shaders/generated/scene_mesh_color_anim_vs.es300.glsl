#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Scene3D.slang (VSMeshColorAnimated SCENE_DISCARD=0), не править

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
    vec4 gFrameBackdrop;
    vec4 gFrameRefract;
} SceneFrame_1;

struct RhiConstants_std140
{
    float flipY;
};

uniform RhiConstants_std140 rhi;

layout(location = 0) in vec3 inPos;
layout(location = 2) in vec4 inDiffuse;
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
    vec4 _2795 = inDiffuse.zyxw;
    vec4 _2796 = vec4(0.0);
    vec2 _2797 = vec2(0.0);
    vec2 _2798 = vec2(0.0);
    vec2 _2799 = vec2(0.0);
    float _2801 = 1.0;
    vec4 _757 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
    vec4 _762 = _757 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
    vec4 _2794 = vec4(_762.x, _762.y * rhi.flipY, (2.0 * _762.z) - _762.w, _762.w);
    if ((SceneObject_1.gObjectFlags.w & 1) != 0)
    {
        _2801 = clamp((SceneEnvironment_1.gFogRange.y - abs(_757.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
    }
    vec4 _2836 = _2794;
    vec4 _2837 = _2795;
    vec4 _2838 = _2796;
    vec2 _2839 = _2797;
    vec2 _2840 = _2798;
    vec2 _2841 = _2799;
    float _2843 = _2801;
    vec2 _891;
    do
    {
        vec2 _892 = inUv0;
        if (SceneMaterial_1.gUvMode.x == 0)
        {
            _891 = _892;
            break;
        }
        bool _918 = (SceneMaterial_1.gUvMode.x & 16) != 0;
        bool _920 = (SceneMaterial_1.gUvMode.x & 2) != 0;
        float _893;
        float _894;
        if (_920)
        {
            float _924 = SceneMaterial_1.gUvMove.data[0].z * SceneFrame_1.gFrameTime.x;
            _893 = sin(_924);
            _894 = cos(_924);
        }
        else
        {
            _893 = 0.0;
            _894 = 1.0;
        }
        bool _929 = (SceneMaterial_1.gUvMode.x & 1) != 0;
        bool _895;
        if (_929)
        {
            if (_918)
            {
                _895 = _920;
            }
            else
            {
                _895 = false;
            }
            _895 = !_895;
        }
        else
        {
            _895 = false;
        }
        vec2 _896;
        if (_895)
        {
            vec2 _942 = SceneMaterial_1.gUvMove.data[0].xy * SceneFrame_1.gFrameTime.x;
            _896 = _942 - trunc(_942);
        }
        else
        {
            _896 = vec2(0.0);
        }
        bool _947 = (SceneMaterial_1.gUvMode.x & 8) != 0;
        if (_947)
        {
            float _949 = SceneFrame_1.gFrameTime.x * 4.5;
            _893 = sin(_949);
            _894 = cos(_949);
        }
        int _953 = SceneMaterial_1.gUvMode.x >> 8;
        if (_918)
        {
            if (_929)
            {
                _892 += _896;
            }
            else
            {
                if (_920)
                {
                    vec2 _1040 = _892 - SceneMaterial_1.gUvParams.data[0].xy;
                    float _1041 = _1040.y;
                    float _1044 = _1040.x;
                    _892 = vec2(((_1041 * _893) + (_894 * _1044)) + SceneMaterial_1.gUvParams.data[0].x, ((_1041 * _894) - (_893 * _1044)) + SceneMaterial_1.gUvParams.data[0].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.x & 4) != 0)
                    {
                        vec2 _1213;
                        do
                        {
                            vec3 _1214 = inPos;
                            bool _1221 = _953 == 3;
                            if (_1221)
                            {
                                _1214 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _1227 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _1232 = _1227.z;
                                _1214 = vec3(-_1227.x, -_1227.y, _1232);
                                if (abs(_1232) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2881 = _1214;
                                    _2881.z = 0.001000000047497451305389404296875;
                                    _1214 = _2881;
                                }
                                else
                                {
                                    if (_1214.z > 1.0)
                                    {
                                        vec3 _2879 = _1214;
                                        _2879.z = 1.0;
                                        _1214 = _2879;
                                    }
                                    else
                                    {
                                        if (_1214.z < (-1.0))
                                        {
                                            vec3 _2877 = _1214;
                                            _2877.z = -1.0;
                                            _1214 = _2877;
                                        }
                                    }
                                }
                                vec3 _1254 = _1214;
                                _1254.x = clamp(_1254.x, -1.0, 1.0);
                                _1214 = _1254;
                            }
                            if (_953 == 0)
                            {
                                if (_1214.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2885 = _1214;
                                    _2885.z = 9.9999997473787516355514526367188e-06;
                                    _1214 = _2885;
                                }
                                float _1337 = abs(_1214.z);
                                _1213 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _1214.x) * 0.5) / _1337) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _1214.y) * 0.5) / _1337) + 0.5);
                                break;
                            }
                            bool _1284 = _953 == 1;
                            bool _1215;
                            if (_1284)
                            {
                                _1215 = true;
                            }
                            else
                            {
                                _1215 = _953 == 2;
                            }
                            if (_1215)
                            {
                                float _1216;
                                if (_1284)
                                {
                                    _1216 = acos(_1214.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _1216 = 1.0 - (_1214.z * 0.5);
                                }
                                float _1316 = acos(_1214.x);
                                float _1217;
                                if (_1214.y < 0.0)
                                {
                                    _1217 = 6.28318500518798828125 - _1316;
                                }
                                else
                                {
                                    _1217 = _1316;
                                }
                                _1213 = vec2(_1217 * 0.15915493667125701904296875, _1216);
                                break;
                            }
                            if (_1221)
                            {
                                _1213 = vec2((_1214.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1214.z * 0.25));
                                break;
                            }
                            _1213 = _892;
                            break;
                        } while(false);
                        _892 = _1213;
                    }
                }
            }
            _891 = _892;
            break;
        }
        if (_929)
        {
            _892 += _896;
        }
        if (_920)
        {
            vec2 _963 = _892 - SceneMaterial_1.gUvParams.data[0].xy;
            float _964 = _963.y;
            float _967 = _963.x;
            _892 = vec2(((_964 * _893) + (_894 * _967)) + SceneMaterial_1.gUvParams.data[0].x, ((_964 * _894) - (_893 * _967)) + SceneMaterial_1.gUvParams.data[0].y);
        }
        bool _983 = (SceneMaterial_1.gUvMode.x & 4) != 0;
        if (_983)
        {
            vec2 _1070;
            do
            {
                vec3 _1071 = inPos;
                bool _1078 = _953 == 3;
                if (_1078)
                {
                    _1071 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _1084 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _1089 = _1084.z;
                    _1071 = vec3(-_1084.x, -_1084.y, _1089);
                    if (abs(_1089) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2865 = _1071;
                        _2865.z = 9.9999997473787516355514526367188e-06;
                        _1071 = _2865;
                    }
                    else
                    {
                        if (_1071.z > 1.0)
                        {
                            vec3 _2863 = _1071;
                            _2863.z = 1.0;
                            _1071 = _2863;
                        }
                        else
                        {
                            if (_1071.z < (-1.0))
                            {
                                vec3 _2861 = _1071;
                                _2861.z = -1.0;
                                _1071 = _2861;
                            }
                        }
                    }
                    vec3 _1111 = _1071;
                    _1111.x = clamp(_1111.x, -1.0, 1.0);
                    _1071 = _1111;
                }
                if (_953 == 0)
                {
                    if (_1071.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2869 = _1071;
                        _2869.z = 9.9999997473787516355514526367188e-06;
                        _1071 = _2869;
                    }
                    float _1194 = abs(_1071.z);
                    _1070 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _1071.x) * 0.5) / _1194) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _1071.y) * 0.5) / _1194) + 0.5);
                    break;
                }
                bool _1141 = _953 == 1;
                bool _1072;
                if (_1141)
                {
                    _1072 = true;
                }
                else
                {
                    _1072 = _953 == 2;
                }
                if (_1072)
                {
                    float _1073;
                    if (_1141)
                    {
                        _1073 = acos(_1071.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _1073 = 1.0 - (_1071.z * 0.5);
                    }
                    float _1173 = acos(_1071.x);
                    float _1074;
                    if (_1071.y < 0.0)
                    {
                        _1074 = 6.28318500518798828125 - _1173;
                    }
                    else
                    {
                        _1074 = _1173;
                    }
                    _1070 = vec2(_1074 * 0.15915493667125701904296875, _1073);
                    break;
                }
                if (_1078)
                {
                    _1070 = vec2((_1071.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1071.z * 0.25));
                    break;
                }
                _1070 = _892;
                break;
            } while(false);
            _892 = _1070;
        }
        if (_947)
        {
            float _995 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1002 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _897;
            if (_983)
            {
                _897 = 0.00124999997206032276153564453125;
            }
            else
            {
                _897 = 0.00999999977648258209228515625;
            }
            vec2 _2871 = _892;
            _2871.y = _2871.y + (((_1002 * _894) - (_995 * _893)) * _897);
            _2871.x = _2871.x + (((_995 * _894) + (_1002 * _893)) * _897);
            _892 = _2871;
        }
        _891 = _892;
        break;
    } while(false);
    vec2 _1355;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _1355 = _891;
    }
    else
    {
        _1355 = vec2(0.0);
    }
    _2839 = _1355;
    vec2 _1367;
    do
    {
        vec2 _1368 = inUv1;
        if (SceneMaterial_1.gUvMode.y == 0)
        {
            _1367 = _1368;
            break;
        }
        bool _1394 = (SceneMaterial_1.gUvMode.y & 16) != 0;
        bool _1396 = (SceneMaterial_1.gUvMode.y & 2) != 0;
        float _1369;
        float _1370;
        if (_1396)
        {
            float _1400 = SceneMaterial_1.gUvMove.data[1].z * SceneFrame_1.gFrameTime.x;
            _1369 = sin(_1400);
            _1370 = cos(_1400);
        }
        else
        {
            _1369 = 0.0;
            _1370 = 1.0;
        }
        bool _1405 = (SceneMaterial_1.gUvMode.y & 1) != 0;
        bool _1371;
        if (_1405)
        {
            if (_1394)
            {
                _1371 = _1396;
            }
            else
            {
                _1371 = false;
            }
            _1371 = !_1371;
        }
        else
        {
            _1371 = false;
        }
        vec2 _1372;
        if (_1371)
        {
            vec2 _1418 = SceneMaterial_1.gUvMove.data[1].xy * SceneFrame_1.gFrameTime.x;
            _1372 = _1418 - trunc(_1418);
        }
        else
        {
            _1372 = vec2(0.0);
        }
        bool _1423 = (SceneMaterial_1.gUvMode.y & 8) != 0;
        if (_1423)
        {
            float _1425 = SceneFrame_1.gFrameTime.x * 4.5;
            _1369 = sin(_1425);
            _1370 = cos(_1425);
        }
        int _1429 = SceneMaterial_1.gUvMode.y >> 8;
        if (_1394)
        {
            if (_1405)
            {
                _1368 += _1372;
            }
            else
            {
                if (_1396)
                {
                    vec2 _1516 = _1368 - SceneMaterial_1.gUvParams.data[1].xy;
                    float _1517 = _1516.y;
                    float _1520 = _1516.x;
                    _1368 = vec2(((_1517 * _1369) + (_1370 * _1520)) + SceneMaterial_1.gUvParams.data[1].x, ((_1517 * _1370) - (_1369 * _1520)) + SceneMaterial_1.gUvParams.data[1].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.y & 4) != 0)
                    {
                        vec2 _1689;
                        do
                        {
                            vec3 _1690 = inPos;
                            bool _1697 = _1429 == 3;
                            if (_1697)
                            {
                                _1690 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _1703 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _1708 = _1703.z;
                                _1690 = vec3(-_1703.x, -_1703.y, _1708);
                                if (abs(_1708) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2907 = _1690;
                                    _2907.z = 0.001000000047497451305389404296875;
                                    _1690 = _2907;
                                }
                                else
                                {
                                    if (_1690.z > 1.0)
                                    {
                                        vec3 _2905 = _1690;
                                        _2905.z = 1.0;
                                        _1690 = _2905;
                                    }
                                    else
                                    {
                                        if (_1690.z < (-1.0))
                                        {
                                            vec3 _2903 = _1690;
                                            _2903.z = -1.0;
                                            _1690 = _2903;
                                        }
                                    }
                                }
                                vec3 _1730 = _1690;
                                _1730.x = clamp(_1730.x, -1.0, 1.0);
                                _1690 = _1730;
                            }
                            if (_1429 == 0)
                            {
                                if (_1690.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2911 = _1690;
                                    _2911.z = 9.9999997473787516355514526367188e-06;
                                    _1690 = _2911;
                                }
                                float _1813 = abs(_1690.z);
                                _1689 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _1690.x) * 0.5) / _1813) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _1690.y) * 0.5) / _1813) + 0.5);
                                break;
                            }
                            bool _1760 = _1429 == 1;
                            bool _1691;
                            if (_1760)
                            {
                                _1691 = true;
                            }
                            else
                            {
                                _1691 = _1429 == 2;
                            }
                            if (_1691)
                            {
                                float _1692;
                                if (_1760)
                                {
                                    _1692 = acos(_1690.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _1692 = 1.0 - (_1690.z * 0.5);
                                }
                                float _1792 = acos(_1690.x);
                                float _1693;
                                if (_1690.y < 0.0)
                                {
                                    _1693 = 6.28318500518798828125 - _1792;
                                }
                                else
                                {
                                    _1693 = _1792;
                                }
                                _1689 = vec2(_1693 * 0.15915493667125701904296875, _1692);
                                break;
                            }
                            if (_1697)
                            {
                                _1689 = vec2((_1690.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1690.z * 0.25));
                                break;
                            }
                            _1689 = _1368;
                            break;
                        } while(false);
                        _1368 = _1689;
                    }
                }
            }
            _1367 = _1368;
            break;
        }
        if (_1405)
        {
            _1368 += _1372;
        }
        if (_1396)
        {
            vec2 _1439 = _1368 - SceneMaterial_1.gUvParams.data[1].xy;
            float _1440 = _1439.y;
            float _1443 = _1439.x;
            _1368 = vec2(((_1440 * _1369) + (_1370 * _1443)) + SceneMaterial_1.gUvParams.data[1].x, ((_1440 * _1370) - (_1369 * _1443)) + SceneMaterial_1.gUvParams.data[1].y);
        }
        bool _1459 = (SceneMaterial_1.gUvMode.y & 4) != 0;
        if (_1459)
        {
            vec2 _1546;
            do
            {
                vec3 _1547 = inPos;
                bool _1554 = _1429 == 3;
                if (_1554)
                {
                    _1547 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _1560 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _1565 = _1560.z;
                    _1547 = vec3(-_1560.x, -_1560.y, _1565);
                    if (abs(_1565) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2891 = _1547;
                        _2891.z = 9.9999997473787516355514526367188e-06;
                        _1547 = _2891;
                    }
                    else
                    {
                        if (_1547.z > 1.0)
                        {
                            vec3 _2889 = _1547;
                            _2889.z = 1.0;
                            _1547 = _2889;
                        }
                        else
                        {
                            if (_1547.z < (-1.0))
                            {
                                vec3 _2887 = _1547;
                                _2887.z = -1.0;
                                _1547 = _2887;
                            }
                        }
                    }
                    vec3 _1587 = _1547;
                    _1587.x = clamp(_1587.x, -1.0, 1.0);
                    _1547 = _1587;
                }
                if (_1429 == 0)
                {
                    if (_1547.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2895 = _1547;
                        _2895.z = 9.9999997473787516355514526367188e-06;
                        _1547 = _2895;
                    }
                    float _1670 = abs(_1547.z);
                    _1546 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _1547.x) * 0.5) / _1670) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _1547.y) * 0.5) / _1670) + 0.5);
                    break;
                }
                bool _1617 = _1429 == 1;
                bool _1548;
                if (_1617)
                {
                    _1548 = true;
                }
                else
                {
                    _1548 = _1429 == 2;
                }
                if (_1548)
                {
                    float _1549;
                    if (_1617)
                    {
                        _1549 = acos(_1547.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _1549 = 1.0 - (_1547.z * 0.5);
                    }
                    float _1649 = acos(_1547.x);
                    float _1550;
                    if (_1547.y < 0.0)
                    {
                        _1550 = 6.28318500518798828125 - _1649;
                    }
                    else
                    {
                        _1550 = _1649;
                    }
                    _1546 = vec2(_1550 * 0.15915493667125701904296875, _1549);
                    break;
                }
                if (_1554)
                {
                    _1546 = vec2((_1547.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1547.z * 0.25));
                    break;
                }
                _1546 = _1368;
                break;
            } while(false);
            _1368 = _1546;
        }
        if (_1423)
        {
            float _1471 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1478 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1373;
            if (_1459)
            {
                _1373 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1373 = 0.00999999977648258209228515625;
            }
            vec2 _2897 = _1368;
            _2897.y = _2897.y + (((_1478 * _1370) - (_1471 * _1369)) * _1373);
            _2897.x = _2897.x + (((_1471 * _1370) + (_1478 * _1369)) * _1373);
            _1368 = _2897;
        }
        _1367 = _1368;
        break;
    } while(false);
    vec2 _1831;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _1831 = _1367;
    }
    else
    {
        _1831 = vec2(0.0);
    }
    _2840 = _1831;
    vec2 _1843;
    do
    {
        vec2 _1844 = inUv2;
        if (SceneMaterial_1.gUvMode.z == 0)
        {
            _1843 = _1844;
            break;
        }
        bool _1870 = (SceneMaterial_1.gUvMode.z & 16) != 0;
        bool _1872 = (SceneMaterial_1.gUvMode.z & 2) != 0;
        float _1845;
        float _1846;
        if (_1872)
        {
            float _1876 = SceneMaterial_1.gUvMove.data[2].z * SceneFrame_1.gFrameTime.x;
            _1845 = sin(_1876);
            _1846 = cos(_1876);
        }
        else
        {
            _1845 = 0.0;
            _1846 = 1.0;
        }
        bool _1881 = (SceneMaterial_1.gUvMode.z & 1) != 0;
        bool _1847;
        if (_1881)
        {
            if (_1870)
            {
                _1847 = _1872;
            }
            else
            {
                _1847 = false;
            }
            _1847 = !_1847;
        }
        else
        {
            _1847 = false;
        }
        vec2 _1848;
        if (_1847)
        {
            vec2 _1894 = SceneMaterial_1.gUvMove.data[2].xy * SceneFrame_1.gFrameTime.x;
            _1848 = _1894 - trunc(_1894);
        }
        else
        {
            _1848 = vec2(0.0);
        }
        bool _1899 = (SceneMaterial_1.gUvMode.z & 8) != 0;
        if (_1899)
        {
            float _1901 = SceneFrame_1.gFrameTime.x * 4.5;
            _1845 = sin(_1901);
            _1846 = cos(_1901);
        }
        int _1905 = SceneMaterial_1.gUvMode.z >> 8;
        if (_1870)
        {
            if (_1881)
            {
                _1844 += _1848;
            }
            else
            {
                if (_1872)
                {
                    vec2 _1992 = _1844 - SceneMaterial_1.gUvParams.data[2].xy;
                    float _1993 = _1992.y;
                    float _1996 = _1992.x;
                    _1844 = vec2(((_1993 * _1845) + (_1846 * _1996)) + SceneMaterial_1.gUvParams.data[2].x, ((_1993 * _1846) - (_1845 * _1996)) + SceneMaterial_1.gUvParams.data[2].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.z & 4) != 0)
                    {
                        vec2 _2165;
                        do
                        {
                            vec3 _2166 = inPos;
                            bool _2173 = _1905 == 3;
                            if (_2173)
                            {
                                _2166 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2179 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2184 = _2179.z;
                                _2166 = vec3(-_2179.x, -_2179.y, _2184);
                                if (abs(_2184) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2933 = _2166;
                                    _2933.z = 0.001000000047497451305389404296875;
                                    _2166 = _2933;
                                }
                                else
                                {
                                    if (_2166.z > 1.0)
                                    {
                                        vec3 _2931 = _2166;
                                        _2931.z = 1.0;
                                        _2166 = _2931;
                                    }
                                    else
                                    {
                                        if (_2166.z < (-1.0))
                                        {
                                            vec3 _2929 = _2166;
                                            _2929.z = -1.0;
                                            _2166 = _2929;
                                        }
                                    }
                                }
                                vec3 _2206 = _2166;
                                _2206.x = clamp(_2206.x, -1.0, 1.0);
                                _2166 = _2206;
                            }
                            if (_1905 == 0)
                            {
                                if (_2166.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2937 = _2166;
                                    _2937.z = 9.9999997473787516355514526367188e-06;
                                    _2166 = _2937;
                                }
                                float _2289 = abs(_2166.z);
                                _2165 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _2166.x) * 0.5) / _2289) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _2166.y) * 0.5) / _2289) + 0.5);
                                break;
                            }
                            bool _2236 = _1905 == 1;
                            bool _2167;
                            if (_2236)
                            {
                                _2167 = true;
                            }
                            else
                            {
                                _2167 = _1905 == 2;
                            }
                            if (_2167)
                            {
                                float _2168;
                                if (_2236)
                                {
                                    _2168 = acos(_2166.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2168 = 1.0 - (_2166.z * 0.5);
                                }
                                float _2268 = acos(_2166.x);
                                float _2169;
                                if (_2166.y < 0.0)
                                {
                                    _2169 = 6.28318500518798828125 - _2268;
                                }
                                else
                                {
                                    _2169 = _2268;
                                }
                                _2165 = vec2(_2169 * 0.15915493667125701904296875, _2168);
                                break;
                            }
                            if (_2173)
                            {
                                _2165 = vec2((_2166.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2166.z * 0.25));
                                break;
                            }
                            _2165 = _1844;
                            break;
                        } while(false);
                        _1844 = _2165;
                    }
                }
            }
            _1843 = _1844;
            break;
        }
        if (_1881)
        {
            _1844 += _1848;
        }
        if (_1872)
        {
            vec2 _1915 = _1844 - SceneMaterial_1.gUvParams.data[2].xy;
            float _1916 = _1915.y;
            float _1919 = _1915.x;
            _1844 = vec2(((_1916 * _1845) + (_1846 * _1919)) + SceneMaterial_1.gUvParams.data[2].x, ((_1916 * _1846) - (_1845 * _1919)) + SceneMaterial_1.gUvParams.data[2].y);
        }
        bool _1935 = (SceneMaterial_1.gUvMode.z & 4) != 0;
        if (_1935)
        {
            vec2 _2022;
            do
            {
                vec3 _2023 = inPos;
                bool _2030 = _1905 == 3;
                if (_2030)
                {
                    _2023 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2036 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2041 = _2036.z;
                    _2023 = vec3(-_2036.x, -_2036.y, _2041);
                    if (abs(_2041) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2917 = _2023;
                        _2917.z = 9.9999997473787516355514526367188e-06;
                        _2023 = _2917;
                    }
                    else
                    {
                        if (_2023.z > 1.0)
                        {
                            vec3 _2915 = _2023;
                            _2915.z = 1.0;
                            _2023 = _2915;
                        }
                        else
                        {
                            if (_2023.z < (-1.0))
                            {
                                vec3 _2913 = _2023;
                                _2913.z = -1.0;
                                _2023 = _2913;
                            }
                        }
                    }
                    vec3 _2063 = _2023;
                    _2063.x = clamp(_2063.x, -1.0, 1.0);
                    _2023 = _2063;
                }
                if (_1905 == 0)
                {
                    if (_2023.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2921 = _2023;
                        _2921.z = 9.9999997473787516355514526367188e-06;
                        _2023 = _2921;
                    }
                    float _2146 = abs(_2023.z);
                    _2022 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _2023.x) * 0.5) / _2146) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _2023.y) * 0.5) / _2146) + 0.5);
                    break;
                }
                bool _2093 = _1905 == 1;
                bool _2024;
                if (_2093)
                {
                    _2024 = true;
                }
                else
                {
                    _2024 = _1905 == 2;
                }
                if (_2024)
                {
                    float _2025;
                    if (_2093)
                    {
                        _2025 = acos(_2023.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2025 = 1.0 - (_2023.z * 0.5);
                    }
                    float _2125 = acos(_2023.x);
                    float _2026;
                    if (_2023.y < 0.0)
                    {
                        _2026 = 6.28318500518798828125 - _2125;
                    }
                    else
                    {
                        _2026 = _2125;
                    }
                    _2022 = vec2(_2026 * 0.15915493667125701904296875, _2025);
                    break;
                }
                if (_2030)
                {
                    _2022 = vec2((_2023.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2023.z * 0.25));
                    break;
                }
                _2022 = _1844;
                break;
            } while(false);
            _1844 = _2022;
        }
        if (_1899)
        {
            float _1947 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1954 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1849;
            if (_1935)
            {
                _1849 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1849 = 0.00999999977648258209228515625;
            }
            vec2 _2923 = _1844;
            _2923.y = _2923.y + (((_1954 * _1846) - (_1947 * _1845)) * _1849);
            _2923.x = _2923.x + (((_1947 * _1846) + (_1954 * _1845)) * _1849);
            _1844 = _2923;
        }
        _1843 = _1844;
        break;
    } while(false);
    vec2 _2307;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _2307 = _1843;
    }
    else
    {
        _2307 = vec2(0.0);
    }
    _2841 = _2307;
    vec2 _2319;
    do
    {
        vec2 _2320 = inUv3;
        if (SceneMaterial_1.gUvMode.w == 0)
        {
            _2319 = _2320;
            break;
        }
        bool _2346 = (SceneMaterial_1.gUvMode.w & 16) != 0;
        bool _2348 = (SceneMaterial_1.gUvMode.w & 2) != 0;
        float _2321;
        float _2322;
        if (_2348)
        {
            float _2352 = SceneMaterial_1.gUvMove.data[3].z * SceneFrame_1.gFrameTime.x;
            _2321 = sin(_2352);
            _2322 = cos(_2352);
        }
        else
        {
            _2321 = 0.0;
            _2322 = 1.0;
        }
        bool _2357 = (SceneMaterial_1.gUvMode.w & 1) != 0;
        bool _2323;
        if (_2357)
        {
            if (_2346)
            {
                _2323 = _2348;
            }
            else
            {
                _2323 = false;
            }
            _2323 = !_2323;
        }
        else
        {
            _2323 = false;
        }
        vec2 _2324;
        if (_2323)
        {
            vec2 _2370 = SceneMaterial_1.gUvMove.data[3].xy * SceneFrame_1.gFrameTime.x;
            _2324 = _2370 - trunc(_2370);
        }
        else
        {
            _2324 = vec2(0.0);
        }
        bool _2375 = (SceneMaterial_1.gUvMode.w & 8) != 0;
        if (_2375)
        {
            float _2377 = SceneFrame_1.gFrameTime.x * 4.5;
            _2321 = sin(_2377);
            _2322 = cos(_2377);
        }
        int _2381 = SceneMaterial_1.gUvMode.w >> 8;
        if (_2346)
        {
            if (_2357)
            {
                _2320 += _2324;
            }
            else
            {
                if (_2348)
                {
                    vec2 _2468 = _2320 - SceneMaterial_1.gUvParams.data[3].xy;
                    float _2469 = _2468.y;
                    float _2472 = _2468.x;
                    _2320 = vec2(((_2469 * _2321) + (_2322 * _2472)) + SceneMaterial_1.gUvParams.data[3].x, ((_2469 * _2322) - (_2321 * _2472)) + SceneMaterial_1.gUvParams.data[3].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.w & 4) != 0)
                    {
                        vec2 _2641;
                        do
                        {
                            vec3 _2642 = inPos;
                            bool _2649 = _2381 == 3;
                            if (_2649)
                            {
                                _2642 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2655 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2660 = _2655.z;
                                _2642 = vec3(-_2655.x, -_2655.y, _2660);
                                if (abs(_2660) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2959 = _2642;
                                    _2959.z = 0.001000000047497451305389404296875;
                                    _2642 = _2959;
                                }
                                else
                                {
                                    if (_2642.z > 1.0)
                                    {
                                        vec3 _2957 = _2642;
                                        _2957.z = 1.0;
                                        _2642 = _2957;
                                    }
                                    else
                                    {
                                        if (_2642.z < (-1.0))
                                        {
                                            vec3 _2955 = _2642;
                                            _2955.z = -1.0;
                                            _2642 = _2955;
                                        }
                                    }
                                }
                                vec3 _2682 = _2642;
                                _2682.x = clamp(_2682.x, -1.0, 1.0);
                                _2642 = _2682;
                            }
                            if (_2381 == 0)
                            {
                                if (_2642.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2963 = _2642;
                                    _2963.z = 9.9999997473787516355514526367188e-06;
                                    _2642 = _2963;
                                }
                                float _2765 = abs(_2642.z);
                                _2641 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _2642.x) * 0.5) / _2765) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _2642.y) * 0.5) / _2765) + 0.5);
                                break;
                            }
                            bool _2712 = _2381 == 1;
                            bool _2643;
                            if (_2712)
                            {
                                _2643 = true;
                            }
                            else
                            {
                                _2643 = _2381 == 2;
                            }
                            if (_2643)
                            {
                                float _2644;
                                if (_2712)
                                {
                                    _2644 = acos(_2642.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2644 = 1.0 - (_2642.z * 0.5);
                                }
                                float _2744 = acos(_2642.x);
                                float _2645;
                                if (_2642.y < 0.0)
                                {
                                    _2645 = 6.28318500518798828125 - _2744;
                                }
                                else
                                {
                                    _2645 = _2744;
                                }
                                _2641 = vec2(_2645 * 0.15915493667125701904296875, _2644);
                                break;
                            }
                            if (_2649)
                            {
                                _2641 = vec2((_2642.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2642.z * 0.25));
                                break;
                            }
                            _2641 = _2320;
                            break;
                        } while(false);
                        _2320 = _2641;
                    }
                }
            }
            _2319 = _2320;
            break;
        }
        if (_2357)
        {
            _2320 += _2324;
        }
        if (_2348)
        {
            vec2 _2391 = _2320 - SceneMaterial_1.gUvParams.data[3].xy;
            float _2392 = _2391.y;
            float _2395 = _2391.x;
            _2320 = vec2(((_2392 * _2321) + (_2322 * _2395)) + SceneMaterial_1.gUvParams.data[3].x, ((_2392 * _2322) - (_2321 * _2395)) + SceneMaterial_1.gUvParams.data[3].y);
        }
        bool _2411 = (SceneMaterial_1.gUvMode.w & 4) != 0;
        if (_2411)
        {
            vec2 _2498;
            do
            {
                vec3 _2499 = inPos;
                bool _2506 = _2381 == 3;
                if (_2506)
                {
                    _2499 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2512 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2517 = _2512.z;
                    _2499 = vec3(-_2512.x, -_2512.y, _2517);
                    if (abs(_2517) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2943 = _2499;
                        _2943.z = 9.9999997473787516355514526367188e-06;
                        _2499 = _2943;
                    }
                    else
                    {
                        if (_2499.z > 1.0)
                        {
                            vec3 _2941 = _2499;
                            _2941.z = 1.0;
                            _2499 = _2941;
                        }
                        else
                        {
                            if (_2499.z < (-1.0))
                            {
                                vec3 _2939 = _2499;
                                _2939.z = -1.0;
                                _2499 = _2939;
                            }
                        }
                    }
                    vec3 _2539 = _2499;
                    _2539.x = clamp(_2539.x, -1.0, 1.0);
                    _2499 = _2539;
                }
                if (_2381 == 0)
                {
                    if (_2499.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2947 = _2499;
                        _2947.z = 9.9999997473787516355514526367188e-06;
                        _2499 = _2947;
                    }
                    float _2622 = abs(_2499.z);
                    _2498 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _2499.x) * 0.5) / _2622) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _2499.y) * 0.5) / _2622) + 0.5);
                    break;
                }
                bool _2569 = _2381 == 1;
                bool _2500;
                if (_2569)
                {
                    _2500 = true;
                }
                else
                {
                    _2500 = _2381 == 2;
                }
                if (_2500)
                {
                    float _2501;
                    if (_2569)
                    {
                        _2501 = acos(_2499.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2501 = 1.0 - (_2499.z * 0.5);
                    }
                    float _2601 = acos(_2499.x);
                    float _2502;
                    if (_2499.y < 0.0)
                    {
                        _2502 = 6.28318500518798828125 - _2601;
                    }
                    else
                    {
                        _2502 = _2601;
                    }
                    _2498 = vec2(_2502 * 0.15915493667125701904296875, _2501);
                    break;
                }
                if (_2506)
                {
                    _2498 = vec2((_2499.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2499.z * 0.25));
                    break;
                }
                _2498 = _2320;
                break;
            } while(false);
            _2320 = _2498;
        }
        if (_2375)
        {
            float _2423 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2430 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _2325;
            if (_2411)
            {
                _2325 = 0.00124999997206032276153564453125;
            }
            else
            {
                _2325 = 0.00999999977648258209228515625;
            }
            vec2 _2949 = _2320;
            _2949.y = _2949.y + (((_2430 * _2322) - (_2423 * _2321)) * _2325);
            _2949.x = _2949.x + (((_2423 * _2322) + (_2430 * _2321)) * _2325);
            _2320 = _2949;
        }
        _2319 = _2320;
        break;
    } while(false);
    vec2 _2783;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _2783 = _2319;
    }
    else
    {
        _2783 = vec2(0.0);
    }
    gl_Position = _2836;
    vDiffuse = _2837;
    vSpecular = _2838;
    vUv0 = _2839;
    vUv1 = _2840;
    vUv2 = _2841;
    vUv3 = _2783;
    vFog = _2843;
    gl_PointSize = 1.0;
}

