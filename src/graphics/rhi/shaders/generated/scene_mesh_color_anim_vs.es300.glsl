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
    vec4 _2834 = inDiffuse.zyxw;
    if (SceneEnvironment_1.gCabDimming.x != 0.0)
    {
        vec4 _769 = _2834;
        vec3 _774 = _769.xyz * (1.0 - SceneEnvironment_1.gCabDimming.x);
        vec4 _2901 = _769;
        _2901.x = _774.x;
        _2901.y = _774.y;
        _2901.z = _774.z;
        _2834 = _2901;
    }
    vec4 _2835 = vec4(0.0);
    vec2 _2836 = vec2(0.0);
    vec2 _2837 = vec2(0.0);
    vec2 _2838 = vec2(0.0);
    float _2840 = 1.0;
    vec4 _796 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
    vec4 _801 = _796 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
    vec4 _2833 = vec4(_801.x, _801.y * rhi.flipY, (2.0 * _801.z) - _801.w, _801.w);
    if ((SceneObject_1.gObjectFlags.w & 1) != 0)
    {
        _2840 = clamp((SceneEnvironment_1.gFogRange.y - abs(_796.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
    }
    vec4 _2875 = _2833;
    vec4 _2876 = _2834;
    vec4 _2877 = _2835;
    vec2 _2878 = _2836;
    vec2 _2879 = _2837;
    vec2 _2880 = _2838;
    float _2882 = _2840;
    vec2 _930;
    do
    {
        vec2 _931 = inUv0;
        if (SceneMaterial_1.gUvMode.x == 0)
        {
            _930 = _931;
            break;
        }
        bool _957 = (SceneMaterial_1.gUvMode.x & 16) != 0;
        bool _959 = (SceneMaterial_1.gUvMode.x & 2) != 0;
        float _932;
        float _933;
        if (_959)
        {
            float _963 = SceneMaterial_1.gUvMove.data[0].z * SceneFrame_1.gFrameTime.x;
            _932 = sin(_963);
            _933 = cos(_963);
        }
        else
        {
            _932 = 0.0;
            _933 = 1.0;
        }
        bool _968 = (SceneMaterial_1.gUvMode.x & 1) != 0;
        bool _934;
        if (_968)
        {
            if (_957)
            {
                _934 = _959;
            }
            else
            {
                _934 = false;
            }
            _934 = !_934;
        }
        else
        {
            _934 = false;
        }
        vec2 _935;
        if (_934)
        {
            vec2 _981 = SceneMaterial_1.gUvMove.data[0].xy * SceneFrame_1.gFrameTime.x;
            _935 = _981 - trunc(_981);
        }
        else
        {
            _935 = vec2(0.0);
        }
        bool _986 = (SceneMaterial_1.gUvMode.x & 8) != 0;
        if (_986)
        {
            float _988 = SceneFrame_1.gFrameTime.x * 4.5;
            _932 = sin(_988);
            _933 = cos(_988);
        }
        int _992 = SceneMaterial_1.gUvMode.x >> 8;
        if (_957)
        {
            if (_968)
            {
                _931 += _935;
            }
            else
            {
                if (_959)
                {
                    vec2 _1079 = _931 - SceneMaterial_1.gUvParams.data[0].xy;
                    float _1080 = _1079.y;
                    float _1083 = _1079.x;
                    _931 = vec2(((_1080 * _932) + (_933 * _1083)) + SceneMaterial_1.gUvParams.data[0].x, ((_1080 * _933) - (_932 * _1083)) + SceneMaterial_1.gUvParams.data[0].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.x & 4) != 0)
                    {
                        vec2 _1252;
                        do
                        {
                            vec3 _1253 = inPos;
                            bool _1260 = _992 == 3;
                            if (_1260)
                            {
                                _1253 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _1266 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _1271 = _1266.z;
                                _1253 = vec3(-_1266.x, -_1266.y, _1271);
                                if (abs(_1271) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2926 = _1253;
                                    _2926.z = 0.001000000047497451305389404296875;
                                    _1253 = _2926;
                                }
                                else
                                {
                                    if (_1253.z > 1.0)
                                    {
                                        vec3 _2924 = _1253;
                                        _2924.z = 1.0;
                                        _1253 = _2924;
                                    }
                                    else
                                    {
                                        if (_1253.z < (-1.0))
                                        {
                                            vec3 _2922 = _1253;
                                            _2922.z = -1.0;
                                            _1253 = _2922;
                                        }
                                    }
                                }
                                vec3 _1293 = _1253;
                                _1293.x = clamp(_1293.x, -1.0, 1.0);
                                _1253 = _1293;
                            }
                            if (_992 == 0)
                            {
                                if (_1253.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2930 = _1253;
                                    _2930.z = 9.9999997473787516355514526367188e-06;
                                    _1253 = _2930;
                                }
                                float _1376 = abs(_1253.z);
                                _1252 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _1253.x) * 0.5) / _1376) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _1253.y) * 0.5) / _1376) + 0.5);
                                break;
                            }
                            bool _1323 = _992 == 1;
                            bool _1254;
                            if (_1323)
                            {
                                _1254 = true;
                            }
                            else
                            {
                                _1254 = _992 == 2;
                            }
                            if (_1254)
                            {
                                float _1255;
                                if (_1323)
                                {
                                    _1255 = acos(_1253.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _1255 = 1.0 - (_1253.z * 0.5);
                                }
                                float _1355 = acos(_1253.x);
                                float _1256;
                                if (_1253.y < 0.0)
                                {
                                    _1256 = 6.28318500518798828125 - _1355;
                                }
                                else
                                {
                                    _1256 = _1355;
                                }
                                _1252 = vec2(_1256 * 0.15915493667125701904296875, _1255);
                                break;
                            }
                            if (_1260)
                            {
                                _1252 = vec2((_1253.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1253.z * 0.25));
                                break;
                            }
                            _1252 = _931;
                            break;
                        } while(false);
                        _931 = _1252;
                    }
                }
            }
            _930 = _931;
            break;
        }
        if (_968)
        {
            _931 += _935;
        }
        if (_959)
        {
            vec2 _1002 = _931 - SceneMaterial_1.gUvParams.data[0].xy;
            float _1003 = _1002.y;
            float _1006 = _1002.x;
            _931 = vec2(((_1003 * _932) + (_933 * _1006)) + SceneMaterial_1.gUvParams.data[0].x, ((_1003 * _933) - (_932 * _1006)) + SceneMaterial_1.gUvParams.data[0].y);
        }
        bool _1022 = (SceneMaterial_1.gUvMode.x & 4) != 0;
        if (_1022)
        {
            vec2 _1109;
            do
            {
                vec3 _1110 = inPos;
                bool _1117 = _992 == 3;
                if (_1117)
                {
                    _1110 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _1123 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _1128 = _1123.z;
                    _1110 = vec3(-_1123.x, -_1123.y, _1128);
                    if (abs(_1128) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2910 = _1110;
                        _2910.z = 9.9999997473787516355514526367188e-06;
                        _1110 = _2910;
                    }
                    else
                    {
                        if (_1110.z > 1.0)
                        {
                            vec3 _2908 = _1110;
                            _2908.z = 1.0;
                            _1110 = _2908;
                        }
                        else
                        {
                            if (_1110.z < (-1.0))
                            {
                                vec3 _2906 = _1110;
                                _2906.z = -1.0;
                                _1110 = _2906;
                            }
                        }
                    }
                    vec3 _1150 = _1110;
                    _1150.x = clamp(_1150.x, -1.0, 1.0);
                    _1110 = _1150;
                }
                if (_992 == 0)
                {
                    if (_1110.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2914 = _1110;
                        _2914.z = 9.9999997473787516355514526367188e-06;
                        _1110 = _2914;
                    }
                    float _1233 = abs(_1110.z);
                    _1109 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _1110.x) * 0.5) / _1233) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _1110.y) * 0.5) / _1233) + 0.5);
                    break;
                }
                bool _1180 = _992 == 1;
                bool _1111;
                if (_1180)
                {
                    _1111 = true;
                }
                else
                {
                    _1111 = _992 == 2;
                }
                if (_1111)
                {
                    float _1112;
                    if (_1180)
                    {
                        _1112 = acos(_1110.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _1112 = 1.0 - (_1110.z * 0.5);
                    }
                    float _1212 = acos(_1110.x);
                    float _1113;
                    if (_1110.y < 0.0)
                    {
                        _1113 = 6.28318500518798828125 - _1212;
                    }
                    else
                    {
                        _1113 = _1212;
                    }
                    _1109 = vec2(_1113 * 0.15915493667125701904296875, _1112);
                    break;
                }
                if (_1117)
                {
                    _1109 = vec2((_1110.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1110.z * 0.25));
                    break;
                }
                _1109 = _931;
                break;
            } while(false);
            _931 = _1109;
        }
        if (_986)
        {
            float _1034 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1041 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _936;
            if (_1022)
            {
                _936 = 0.00124999997206032276153564453125;
            }
            else
            {
                _936 = 0.00999999977648258209228515625;
            }
            vec2 _2916 = _931;
            _2916.y = _2916.y + (((_1041 * _933) - (_1034 * _932)) * _936);
            _2916.x = _2916.x + (((_1034 * _933) + (_1041 * _932)) * _936);
            _931 = _2916;
        }
        _930 = _931;
        break;
    } while(false);
    vec2 _1394;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _1394 = _930;
    }
    else
    {
        _1394 = vec2(0.0);
    }
    _2878 = _1394;
    vec2 _1406;
    do
    {
        vec2 _1407 = inUv1;
        if (SceneMaterial_1.gUvMode.y == 0)
        {
            _1406 = _1407;
            break;
        }
        bool _1433 = (SceneMaterial_1.gUvMode.y & 16) != 0;
        bool _1435 = (SceneMaterial_1.gUvMode.y & 2) != 0;
        float _1408;
        float _1409;
        if (_1435)
        {
            float _1439 = SceneMaterial_1.gUvMove.data[1].z * SceneFrame_1.gFrameTime.x;
            _1408 = sin(_1439);
            _1409 = cos(_1439);
        }
        else
        {
            _1408 = 0.0;
            _1409 = 1.0;
        }
        bool _1444 = (SceneMaterial_1.gUvMode.y & 1) != 0;
        bool _1410;
        if (_1444)
        {
            if (_1433)
            {
                _1410 = _1435;
            }
            else
            {
                _1410 = false;
            }
            _1410 = !_1410;
        }
        else
        {
            _1410 = false;
        }
        vec2 _1411;
        if (_1410)
        {
            vec2 _1457 = SceneMaterial_1.gUvMove.data[1].xy * SceneFrame_1.gFrameTime.x;
            _1411 = _1457 - trunc(_1457);
        }
        else
        {
            _1411 = vec2(0.0);
        }
        bool _1462 = (SceneMaterial_1.gUvMode.y & 8) != 0;
        if (_1462)
        {
            float _1464 = SceneFrame_1.gFrameTime.x * 4.5;
            _1408 = sin(_1464);
            _1409 = cos(_1464);
        }
        int _1468 = SceneMaterial_1.gUvMode.y >> 8;
        if (_1433)
        {
            if (_1444)
            {
                _1407 += _1411;
            }
            else
            {
                if (_1435)
                {
                    vec2 _1555 = _1407 - SceneMaterial_1.gUvParams.data[1].xy;
                    float _1556 = _1555.y;
                    float _1559 = _1555.x;
                    _1407 = vec2(((_1556 * _1408) + (_1409 * _1559)) + SceneMaterial_1.gUvParams.data[1].x, ((_1556 * _1409) - (_1408 * _1559)) + SceneMaterial_1.gUvParams.data[1].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.y & 4) != 0)
                    {
                        vec2 _1728;
                        do
                        {
                            vec3 _1729 = inPos;
                            bool _1736 = _1468 == 3;
                            if (_1736)
                            {
                                _1729 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _1742 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _1747 = _1742.z;
                                _1729 = vec3(-_1742.x, -_1742.y, _1747);
                                if (abs(_1747) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2952 = _1729;
                                    _2952.z = 0.001000000047497451305389404296875;
                                    _1729 = _2952;
                                }
                                else
                                {
                                    if (_1729.z > 1.0)
                                    {
                                        vec3 _2950 = _1729;
                                        _2950.z = 1.0;
                                        _1729 = _2950;
                                    }
                                    else
                                    {
                                        if (_1729.z < (-1.0))
                                        {
                                            vec3 _2948 = _1729;
                                            _2948.z = -1.0;
                                            _1729 = _2948;
                                        }
                                    }
                                }
                                vec3 _1769 = _1729;
                                _1769.x = clamp(_1769.x, -1.0, 1.0);
                                _1729 = _1769;
                            }
                            if (_1468 == 0)
                            {
                                if (_1729.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2956 = _1729;
                                    _2956.z = 9.9999997473787516355514526367188e-06;
                                    _1729 = _2956;
                                }
                                float _1852 = abs(_1729.z);
                                _1728 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _1729.x) * 0.5) / _1852) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _1729.y) * 0.5) / _1852) + 0.5);
                                break;
                            }
                            bool _1799 = _1468 == 1;
                            bool _1730;
                            if (_1799)
                            {
                                _1730 = true;
                            }
                            else
                            {
                                _1730 = _1468 == 2;
                            }
                            if (_1730)
                            {
                                float _1731;
                                if (_1799)
                                {
                                    _1731 = acos(_1729.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _1731 = 1.0 - (_1729.z * 0.5);
                                }
                                float _1831 = acos(_1729.x);
                                float _1732;
                                if (_1729.y < 0.0)
                                {
                                    _1732 = 6.28318500518798828125 - _1831;
                                }
                                else
                                {
                                    _1732 = _1831;
                                }
                                _1728 = vec2(_1732 * 0.15915493667125701904296875, _1731);
                                break;
                            }
                            if (_1736)
                            {
                                _1728 = vec2((_1729.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1729.z * 0.25));
                                break;
                            }
                            _1728 = _1407;
                            break;
                        } while(false);
                        _1407 = _1728;
                    }
                }
            }
            _1406 = _1407;
            break;
        }
        if (_1444)
        {
            _1407 += _1411;
        }
        if (_1435)
        {
            vec2 _1478 = _1407 - SceneMaterial_1.gUvParams.data[1].xy;
            float _1479 = _1478.y;
            float _1482 = _1478.x;
            _1407 = vec2(((_1479 * _1408) + (_1409 * _1482)) + SceneMaterial_1.gUvParams.data[1].x, ((_1479 * _1409) - (_1408 * _1482)) + SceneMaterial_1.gUvParams.data[1].y);
        }
        bool _1498 = (SceneMaterial_1.gUvMode.y & 4) != 0;
        if (_1498)
        {
            vec2 _1585;
            do
            {
                vec3 _1586 = inPos;
                bool _1593 = _1468 == 3;
                if (_1593)
                {
                    _1586 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _1599 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _1604 = _1599.z;
                    _1586 = vec3(-_1599.x, -_1599.y, _1604);
                    if (abs(_1604) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2936 = _1586;
                        _2936.z = 9.9999997473787516355514526367188e-06;
                        _1586 = _2936;
                    }
                    else
                    {
                        if (_1586.z > 1.0)
                        {
                            vec3 _2934 = _1586;
                            _2934.z = 1.0;
                            _1586 = _2934;
                        }
                        else
                        {
                            if (_1586.z < (-1.0))
                            {
                                vec3 _2932 = _1586;
                                _2932.z = -1.0;
                                _1586 = _2932;
                            }
                        }
                    }
                    vec3 _1626 = _1586;
                    _1626.x = clamp(_1626.x, -1.0, 1.0);
                    _1586 = _1626;
                }
                if (_1468 == 0)
                {
                    if (_1586.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2940 = _1586;
                        _2940.z = 9.9999997473787516355514526367188e-06;
                        _1586 = _2940;
                    }
                    float _1709 = abs(_1586.z);
                    _1585 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _1586.x) * 0.5) / _1709) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _1586.y) * 0.5) / _1709) + 0.5);
                    break;
                }
                bool _1656 = _1468 == 1;
                bool _1587;
                if (_1656)
                {
                    _1587 = true;
                }
                else
                {
                    _1587 = _1468 == 2;
                }
                if (_1587)
                {
                    float _1588;
                    if (_1656)
                    {
                        _1588 = acos(_1586.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _1588 = 1.0 - (_1586.z * 0.5);
                    }
                    float _1688 = acos(_1586.x);
                    float _1589;
                    if (_1586.y < 0.0)
                    {
                        _1589 = 6.28318500518798828125 - _1688;
                    }
                    else
                    {
                        _1589 = _1688;
                    }
                    _1585 = vec2(_1589 * 0.15915493667125701904296875, _1588);
                    break;
                }
                if (_1593)
                {
                    _1585 = vec2((_1586.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1586.z * 0.25));
                    break;
                }
                _1585 = _1407;
                break;
            } while(false);
            _1407 = _1585;
        }
        if (_1462)
        {
            float _1510 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1517 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1412;
            if (_1498)
            {
                _1412 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1412 = 0.00999999977648258209228515625;
            }
            vec2 _2942 = _1407;
            _2942.y = _2942.y + (((_1517 * _1409) - (_1510 * _1408)) * _1412);
            _2942.x = _2942.x + (((_1510 * _1409) + (_1517 * _1408)) * _1412);
            _1407 = _2942;
        }
        _1406 = _1407;
        break;
    } while(false);
    vec2 _1870;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _1870 = _1406;
    }
    else
    {
        _1870 = vec2(0.0);
    }
    _2879 = _1870;
    vec2 _1882;
    do
    {
        vec2 _1883 = inUv2;
        if (SceneMaterial_1.gUvMode.z == 0)
        {
            _1882 = _1883;
            break;
        }
        bool _1909 = (SceneMaterial_1.gUvMode.z & 16) != 0;
        bool _1911 = (SceneMaterial_1.gUvMode.z & 2) != 0;
        float _1884;
        float _1885;
        if (_1911)
        {
            float _1915 = SceneMaterial_1.gUvMove.data[2].z * SceneFrame_1.gFrameTime.x;
            _1884 = sin(_1915);
            _1885 = cos(_1915);
        }
        else
        {
            _1884 = 0.0;
            _1885 = 1.0;
        }
        bool _1920 = (SceneMaterial_1.gUvMode.z & 1) != 0;
        bool _1886;
        if (_1920)
        {
            if (_1909)
            {
                _1886 = _1911;
            }
            else
            {
                _1886 = false;
            }
            _1886 = !_1886;
        }
        else
        {
            _1886 = false;
        }
        vec2 _1887;
        if (_1886)
        {
            vec2 _1933 = SceneMaterial_1.gUvMove.data[2].xy * SceneFrame_1.gFrameTime.x;
            _1887 = _1933 - trunc(_1933);
        }
        else
        {
            _1887 = vec2(0.0);
        }
        bool _1938 = (SceneMaterial_1.gUvMode.z & 8) != 0;
        if (_1938)
        {
            float _1940 = SceneFrame_1.gFrameTime.x * 4.5;
            _1884 = sin(_1940);
            _1885 = cos(_1940);
        }
        int _1944 = SceneMaterial_1.gUvMode.z >> 8;
        if (_1909)
        {
            if (_1920)
            {
                _1883 += _1887;
            }
            else
            {
                if (_1911)
                {
                    vec2 _2031 = _1883 - SceneMaterial_1.gUvParams.data[2].xy;
                    float _2032 = _2031.y;
                    float _2035 = _2031.x;
                    _1883 = vec2(((_2032 * _1884) + (_1885 * _2035)) + SceneMaterial_1.gUvParams.data[2].x, ((_2032 * _1885) - (_1884 * _2035)) + SceneMaterial_1.gUvParams.data[2].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.z & 4) != 0)
                    {
                        vec2 _2204;
                        do
                        {
                            vec3 _2205 = inPos;
                            bool _2212 = _1944 == 3;
                            if (_2212)
                            {
                                _2205 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2218 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2223 = _2218.z;
                                _2205 = vec3(-_2218.x, -_2218.y, _2223);
                                if (abs(_2223) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2978 = _2205;
                                    _2978.z = 0.001000000047497451305389404296875;
                                    _2205 = _2978;
                                }
                                else
                                {
                                    if (_2205.z > 1.0)
                                    {
                                        vec3 _2976 = _2205;
                                        _2976.z = 1.0;
                                        _2205 = _2976;
                                    }
                                    else
                                    {
                                        if (_2205.z < (-1.0))
                                        {
                                            vec3 _2974 = _2205;
                                            _2974.z = -1.0;
                                            _2205 = _2974;
                                        }
                                    }
                                }
                                vec3 _2245 = _2205;
                                _2245.x = clamp(_2245.x, -1.0, 1.0);
                                _2205 = _2245;
                            }
                            if (_1944 == 0)
                            {
                                if (_2205.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2982 = _2205;
                                    _2982.z = 9.9999997473787516355514526367188e-06;
                                    _2205 = _2982;
                                }
                                float _2328 = abs(_2205.z);
                                _2204 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _2205.x) * 0.5) / _2328) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _2205.y) * 0.5) / _2328) + 0.5);
                                break;
                            }
                            bool _2275 = _1944 == 1;
                            bool _2206;
                            if (_2275)
                            {
                                _2206 = true;
                            }
                            else
                            {
                                _2206 = _1944 == 2;
                            }
                            if (_2206)
                            {
                                float _2207;
                                if (_2275)
                                {
                                    _2207 = acos(_2205.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2207 = 1.0 - (_2205.z * 0.5);
                                }
                                float _2307 = acos(_2205.x);
                                float _2208;
                                if (_2205.y < 0.0)
                                {
                                    _2208 = 6.28318500518798828125 - _2307;
                                }
                                else
                                {
                                    _2208 = _2307;
                                }
                                _2204 = vec2(_2208 * 0.15915493667125701904296875, _2207);
                                break;
                            }
                            if (_2212)
                            {
                                _2204 = vec2((_2205.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2205.z * 0.25));
                                break;
                            }
                            _2204 = _1883;
                            break;
                        } while(false);
                        _1883 = _2204;
                    }
                }
            }
            _1882 = _1883;
            break;
        }
        if (_1920)
        {
            _1883 += _1887;
        }
        if (_1911)
        {
            vec2 _1954 = _1883 - SceneMaterial_1.gUvParams.data[2].xy;
            float _1955 = _1954.y;
            float _1958 = _1954.x;
            _1883 = vec2(((_1955 * _1884) + (_1885 * _1958)) + SceneMaterial_1.gUvParams.data[2].x, ((_1955 * _1885) - (_1884 * _1958)) + SceneMaterial_1.gUvParams.data[2].y);
        }
        bool _1974 = (SceneMaterial_1.gUvMode.z & 4) != 0;
        if (_1974)
        {
            vec2 _2061;
            do
            {
                vec3 _2062 = inPos;
                bool _2069 = _1944 == 3;
                if (_2069)
                {
                    _2062 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2075 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2080 = _2075.z;
                    _2062 = vec3(-_2075.x, -_2075.y, _2080);
                    if (abs(_2080) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2962 = _2062;
                        _2962.z = 9.9999997473787516355514526367188e-06;
                        _2062 = _2962;
                    }
                    else
                    {
                        if (_2062.z > 1.0)
                        {
                            vec3 _2960 = _2062;
                            _2960.z = 1.0;
                            _2062 = _2960;
                        }
                        else
                        {
                            if (_2062.z < (-1.0))
                            {
                                vec3 _2958 = _2062;
                                _2958.z = -1.0;
                                _2062 = _2958;
                            }
                        }
                    }
                    vec3 _2102 = _2062;
                    _2102.x = clamp(_2102.x, -1.0, 1.0);
                    _2062 = _2102;
                }
                if (_1944 == 0)
                {
                    if (_2062.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2966 = _2062;
                        _2966.z = 9.9999997473787516355514526367188e-06;
                        _2062 = _2966;
                    }
                    float _2185 = abs(_2062.z);
                    _2061 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _2062.x) * 0.5) / _2185) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _2062.y) * 0.5) / _2185) + 0.5);
                    break;
                }
                bool _2132 = _1944 == 1;
                bool _2063;
                if (_2132)
                {
                    _2063 = true;
                }
                else
                {
                    _2063 = _1944 == 2;
                }
                if (_2063)
                {
                    float _2064;
                    if (_2132)
                    {
                        _2064 = acos(_2062.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2064 = 1.0 - (_2062.z * 0.5);
                    }
                    float _2164 = acos(_2062.x);
                    float _2065;
                    if (_2062.y < 0.0)
                    {
                        _2065 = 6.28318500518798828125 - _2164;
                    }
                    else
                    {
                        _2065 = _2164;
                    }
                    _2061 = vec2(_2065 * 0.15915493667125701904296875, _2064);
                    break;
                }
                if (_2069)
                {
                    _2061 = vec2((_2062.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2062.z * 0.25));
                    break;
                }
                _2061 = _1883;
                break;
            } while(false);
            _1883 = _2061;
        }
        if (_1938)
        {
            float _1986 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1993 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1888;
            if (_1974)
            {
                _1888 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1888 = 0.00999999977648258209228515625;
            }
            vec2 _2968 = _1883;
            _2968.y = _2968.y + (((_1993 * _1885) - (_1986 * _1884)) * _1888);
            _2968.x = _2968.x + (((_1986 * _1885) + (_1993 * _1884)) * _1888);
            _1883 = _2968;
        }
        _1882 = _1883;
        break;
    } while(false);
    vec2 _2346;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _2346 = _1882;
    }
    else
    {
        _2346 = vec2(0.0);
    }
    _2880 = _2346;
    vec2 _2358;
    do
    {
        vec2 _2359 = inUv3;
        if (SceneMaterial_1.gUvMode.w == 0)
        {
            _2358 = _2359;
            break;
        }
        bool _2385 = (SceneMaterial_1.gUvMode.w & 16) != 0;
        bool _2387 = (SceneMaterial_1.gUvMode.w & 2) != 0;
        float _2360;
        float _2361;
        if (_2387)
        {
            float _2391 = SceneMaterial_1.gUvMove.data[3].z * SceneFrame_1.gFrameTime.x;
            _2360 = sin(_2391);
            _2361 = cos(_2391);
        }
        else
        {
            _2360 = 0.0;
            _2361 = 1.0;
        }
        bool _2396 = (SceneMaterial_1.gUvMode.w & 1) != 0;
        bool _2362;
        if (_2396)
        {
            if (_2385)
            {
                _2362 = _2387;
            }
            else
            {
                _2362 = false;
            }
            _2362 = !_2362;
        }
        else
        {
            _2362 = false;
        }
        vec2 _2363;
        if (_2362)
        {
            vec2 _2409 = SceneMaterial_1.gUvMove.data[3].xy * SceneFrame_1.gFrameTime.x;
            _2363 = _2409 - trunc(_2409);
        }
        else
        {
            _2363 = vec2(0.0);
        }
        bool _2414 = (SceneMaterial_1.gUvMode.w & 8) != 0;
        if (_2414)
        {
            float _2416 = SceneFrame_1.gFrameTime.x * 4.5;
            _2360 = sin(_2416);
            _2361 = cos(_2416);
        }
        int _2420 = SceneMaterial_1.gUvMode.w >> 8;
        if (_2385)
        {
            if (_2396)
            {
                _2359 += _2363;
            }
            else
            {
                if (_2387)
                {
                    vec2 _2507 = _2359 - SceneMaterial_1.gUvParams.data[3].xy;
                    float _2508 = _2507.y;
                    float _2511 = _2507.x;
                    _2359 = vec2(((_2508 * _2360) + (_2361 * _2511)) + SceneMaterial_1.gUvParams.data[3].x, ((_2508 * _2361) - (_2360 * _2511)) + SceneMaterial_1.gUvParams.data[3].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.w & 4) != 0)
                    {
                        vec2 _2680;
                        do
                        {
                            vec3 _2681 = inPos;
                            bool _2688 = _2420 == 3;
                            if (_2688)
                            {
                                _2681 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2694 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2699 = _2694.z;
                                _2681 = vec3(-_2694.x, -_2694.y, _2699);
                                if (abs(_2699) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _3004 = _2681;
                                    _3004.z = 0.001000000047497451305389404296875;
                                    _2681 = _3004;
                                }
                                else
                                {
                                    if (_2681.z > 1.0)
                                    {
                                        vec3 _3002 = _2681;
                                        _3002.z = 1.0;
                                        _2681 = _3002;
                                    }
                                    else
                                    {
                                        if (_2681.z < (-1.0))
                                        {
                                            vec3 _3000 = _2681;
                                            _3000.z = -1.0;
                                            _2681 = _3000;
                                        }
                                    }
                                }
                                vec3 _2721 = _2681;
                                _2721.x = clamp(_2721.x, -1.0, 1.0);
                                _2681 = _2721;
                            }
                            if (_2420 == 0)
                            {
                                if (_2681.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _3008 = _2681;
                                    _3008.z = 9.9999997473787516355514526367188e-06;
                                    _2681 = _3008;
                                }
                                float _2804 = abs(_2681.z);
                                _2680 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _2681.x) * 0.5) / _2804) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _2681.y) * 0.5) / _2804) + 0.5);
                                break;
                            }
                            bool _2751 = _2420 == 1;
                            bool _2682;
                            if (_2751)
                            {
                                _2682 = true;
                            }
                            else
                            {
                                _2682 = _2420 == 2;
                            }
                            if (_2682)
                            {
                                float _2683;
                                if (_2751)
                                {
                                    _2683 = acos(_2681.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2683 = 1.0 - (_2681.z * 0.5);
                                }
                                float _2783 = acos(_2681.x);
                                float _2684;
                                if (_2681.y < 0.0)
                                {
                                    _2684 = 6.28318500518798828125 - _2783;
                                }
                                else
                                {
                                    _2684 = _2783;
                                }
                                _2680 = vec2(_2684 * 0.15915493667125701904296875, _2683);
                                break;
                            }
                            if (_2688)
                            {
                                _2680 = vec2((_2681.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2681.z * 0.25));
                                break;
                            }
                            _2680 = _2359;
                            break;
                        } while(false);
                        _2359 = _2680;
                    }
                }
            }
            _2358 = _2359;
            break;
        }
        if (_2396)
        {
            _2359 += _2363;
        }
        if (_2387)
        {
            vec2 _2430 = _2359 - SceneMaterial_1.gUvParams.data[3].xy;
            float _2431 = _2430.y;
            float _2434 = _2430.x;
            _2359 = vec2(((_2431 * _2360) + (_2361 * _2434)) + SceneMaterial_1.gUvParams.data[3].x, ((_2431 * _2361) - (_2360 * _2434)) + SceneMaterial_1.gUvParams.data[3].y);
        }
        bool _2450 = (SceneMaterial_1.gUvMode.w & 4) != 0;
        if (_2450)
        {
            vec2 _2537;
            do
            {
                vec3 _2538 = inPos;
                bool _2545 = _2420 == 3;
                if (_2545)
                {
                    _2538 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2551 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2556 = _2551.z;
                    _2538 = vec3(-_2551.x, -_2551.y, _2556);
                    if (abs(_2556) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2988 = _2538;
                        _2988.z = 9.9999997473787516355514526367188e-06;
                        _2538 = _2988;
                    }
                    else
                    {
                        if (_2538.z > 1.0)
                        {
                            vec3 _2986 = _2538;
                            _2986.z = 1.0;
                            _2538 = _2986;
                        }
                        else
                        {
                            if (_2538.z < (-1.0))
                            {
                                vec3 _2984 = _2538;
                                _2984.z = -1.0;
                                _2538 = _2984;
                            }
                        }
                    }
                    vec3 _2578 = _2538;
                    _2578.x = clamp(_2578.x, -1.0, 1.0);
                    _2538 = _2578;
                }
                if (_2420 == 0)
                {
                    if (_2538.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2992 = _2538;
                        _2992.z = 9.9999997473787516355514526367188e-06;
                        _2538 = _2992;
                    }
                    float _2661 = abs(_2538.z);
                    _2537 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _2538.x) * 0.5) / _2661) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _2538.y) * 0.5) / _2661) + 0.5);
                    break;
                }
                bool _2608 = _2420 == 1;
                bool _2539;
                if (_2608)
                {
                    _2539 = true;
                }
                else
                {
                    _2539 = _2420 == 2;
                }
                if (_2539)
                {
                    float _2540;
                    if (_2608)
                    {
                        _2540 = acos(_2538.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2540 = 1.0 - (_2538.z * 0.5);
                    }
                    float _2640 = acos(_2538.x);
                    float _2541;
                    if (_2538.y < 0.0)
                    {
                        _2541 = 6.28318500518798828125 - _2640;
                    }
                    else
                    {
                        _2541 = _2640;
                    }
                    _2537 = vec2(_2541 * 0.15915493667125701904296875, _2540);
                    break;
                }
                if (_2545)
                {
                    _2537 = vec2((_2538.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2538.z * 0.25));
                    break;
                }
                _2537 = _2359;
                break;
            } while(false);
            _2359 = _2537;
        }
        if (_2414)
        {
            float _2462 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2469 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _2364;
            if (_2450)
            {
                _2364 = 0.00124999997206032276153564453125;
            }
            else
            {
                _2364 = 0.00999999977648258209228515625;
            }
            vec2 _2994 = _2359;
            _2994.y = _2994.y + (((_2469 * _2361) - (_2462 * _2360)) * _2364);
            _2994.x = _2994.x + (((_2462 * _2361) + (_2469 * _2360)) * _2364);
            _2359 = _2994;
        }
        _2358 = _2359;
        break;
    } while(false);
    vec2 _2822;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _2822 = _2358;
    }
    else
    {
        _2822 = vec2(0.0);
    }
    gl_Position = _2875;
    vDiffuse = _2876;
    vSpecular = _2877;
    vUv0 = _2878;
    vUv1 = _2879;
    vUv2 = _2880;
    vUv3 = _2822;
    vFog = _2882;
    gl_PointSize = 1.0;
}

