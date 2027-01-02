#version 330
// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (VSGMeshColorAnimated), не править
invariant gl_Position;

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

layout(location = 2) in vec4 inDiffuse;
layout(location = 0) in vec3 inPos;
layout(location = 4) in vec2 inUv0;
layout(location = 5) in vec2 inUv1;
layout(location = 6) in vec2 inUv2;
layout(location = 7) in vec2 inUv3;
out vec4 vDiffuse;
out vec4 vNormal;
out vec4 vView;
out vec2 vUv0;
out vec2 vUv1;
out vec2 vUv2;
out vec2 vUv3;

void main()
{
    vec4 _745 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
    vec4 _750 = _745 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
    vec4 _2832 = vec4(_750.x, _750.y * rhi.flipY, (2.0 * _750.z) - _750.w, _750.w);
    vec4 _2834 = vec4(((vec4(vec3(0.0), 0.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz, 0.0);
    float _734;
    if ((SceneObject_1.gObjectFlags.w & 1) != 0)
    {
        _734 = 1.0;
    }
    else
    {
        _734 = 0.0;
    }
    vec4 _2874 = _2832;
    vec4 _2875 = inDiffuse.zyxw;
    vec4 _2876 = _2834;
    vec4 _2877 = vec4(_745.xyz, _734);
    vec2 _2878 = vec2(0.0);
    vec2 _2879 = vec2(0.0);
    vec2 _2880 = vec2(0.0);
    vec2 _929;
    do
    {
        vec2 _930 = inUv0;
        if (SceneMaterial_1.gUvMode.x == 0)
        {
            _929 = _930;
            break;
        }
        bool _956 = (SceneMaterial_1.gUvMode.x & 16) != 0;
        bool _958 = (SceneMaterial_1.gUvMode.x & 2) != 0;
        float _931;
        float _932;
        if (_958)
        {
            float _962 = SceneMaterial_1.gUvMove.data[0].z * SceneFrame_1.gFrameTime.x;
            _931 = sin(_962);
            _932 = cos(_962);
        }
        else
        {
            _931 = 0.0;
            _932 = 1.0;
        }
        bool _967 = (SceneMaterial_1.gUvMode.x & 1) != 0;
        bool _933;
        if (_967)
        {
            if (_956)
            {
                _933 = _958;
            }
            else
            {
                _933 = false;
            }
            _933 = !_933;
        }
        else
        {
            _933 = false;
        }
        vec2 _934;
        if (_933)
        {
            vec2 _980 = SceneMaterial_1.gUvMove.data[0].xy * SceneFrame_1.gFrameTime.x;
            _934 = _980 - trunc(_980);
        }
        else
        {
            _934 = vec2(0.0);
        }
        bool _985 = (SceneMaterial_1.gUvMode.x & 8) != 0;
        if (_985)
        {
            float _987 = SceneFrame_1.gFrameTime.x * 4.5;
            _931 = sin(_987);
            _932 = cos(_987);
        }
        int _991 = SceneMaterial_1.gUvMode.x >> 8;
        if (_956)
        {
            if (_967)
            {
                _930 += _934;
            }
            else
            {
                if (_958)
                {
                    vec2 _1078 = _930 - SceneMaterial_1.gUvParams.data[0].xy;
                    float _1079 = _1078.y;
                    float _1082 = _1078.x;
                    _930 = vec2(((_1079 * _931) + (_932 * _1082)) + SceneMaterial_1.gUvParams.data[0].x, ((_1079 * _932) - (_931 * _1082)) + SceneMaterial_1.gUvParams.data[0].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.x & 4) != 0)
                    {
                        vec2 _1251;
                        do
                        {
                            vec3 _1252 = inPos;
                            bool _1259 = _991 == 3;
                            if (_1259)
                            {
                                _1252 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _1265 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _1270 = _1265.z;
                                _1252 = vec3(-_1265.x, -_1265.y, _1270);
                                if (abs(_1270) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2919 = _1252;
                                    _2919.z = 0.001000000047497451305389404296875;
                                    _1252 = _2919;
                                }
                                else
                                {
                                    if (_1252.z > 1.0)
                                    {
                                        vec3 _2917 = _1252;
                                        _2917.z = 1.0;
                                        _1252 = _2917;
                                    }
                                    else
                                    {
                                        if (_1252.z < (-1.0))
                                        {
                                            vec3 _2915 = _1252;
                                            _2915.z = -1.0;
                                            _1252 = _2915;
                                        }
                                    }
                                }
                                vec3 _1292 = _1252;
                                _1292.x = clamp(_1292.x, -1.0, 1.0);
                                _1252 = _1292;
                            }
                            if (_991 == 0)
                            {
                                if (_1252.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2923 = _1252;
                                    _2923.z = 9.9999997473787516355514526367188e-06;
                                    _1252 = _2923;
                                }
                                float _1375 = abs(_1252.z);
                                _1251 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _1252.x) * 0.5) / _1375) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _1252.y) * 0.5) / _1375) + 0.5);
                                break;
                            }
                            bool _1322 = _991 == 1;
                            bool _1253;
                            if (_1322)
                            {
                                _1253 = true;
                            }
                            else
                            {
                                _1253 = _991 == 2;
                            }
                            if (_1253)
                            {
                                float _1254;
                                if (_1322)
                                {
                                    _1254 = acos(_1252.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _1254 = 1.0 - (_1252.z * 0.5);
                                }
                                float _1354 = acos(_1252.x);
                                float _1255;
                                if (_1252.y < 0.0)
                                {
                                    _1255 = 6.28318500518798828125 - _1354;
                                }
                                else
                                {
                                    _1255 = _1354;
                                }
                                _1251 = vec2(_1255 * 0.15915493667125701904296875, _1254);
                                break;
                            }
                            if (_1259)
                            {
                                _1251 = vec2((_1252.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1252.z * 0.25));
                                break;
                            }
                            _1251 = _930;
                            break;
                        } while(false);
                        _930 = _1251;
                    }
                }
            }
            _929 = _930;
            break;
        }
        if (_967)
        {
            _930 += _934;
        }
        if (_958)
        {
            vec2 _1001 = _930 - SceneMaterial_1.gUvParams.data[0].xy;
            float _1002 = _1001.y;
            float _1005 = _1001.x;
            _930 = vec2(((_1002 * _931) + (_932 * _1005)) + SceneMaterial_1.gUvParams.data[0].x, ((_1002 * _932) - (_931 * _1005)) + SceneMaterial_1.gUvParams.data[0].y);
        }
        bool _1021 = (SceneMaterial_1.gUvMode.x & 4) != 0;
        if (_1021)
        {
            vec2 _1108;
            do
            {
                vec3 _1109 = inPos;
                bool _1116 = _991 == 3;
                if (_1116)
                {
                    _1109 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _1122 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _1127 = _1122.z;
                    _1109 = vec3(-_1122.x, -_1122.y, _1127);
                    if (abs(_1127) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2903 = _1109;
                        _2903.z = 9.9999997473787516355514526367188e-06;
                        _1109 = _2903;
                    }
                    else
                    {
                        if (_1109.z > 1.0)
                        {
                            vec3 _2901 = _1109;
                            _2901.z = 1.0;
                            _1109 = _2901;
                        }
                        else
                        {
                            if (_1109.z < (-1.0))
                            {
                                vec3 _2899 = _1109;
                                _2899.z = -1.0;
                                _1109 = _2899;
                            }
                        }
                    }
                    vec3 _1149 = _1109;
                    _1149.x = clamp(_1149.x, -1.0, 1.0);
                    _1109 = _1149;
                }
                if (_991 == 0)
                {
                    if (_1109.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2907 = _1109;
                        _2907.z = 9.9999997473787516355514526367188e-06;
                        _1109 = _2907;
                    }
                    float _1232 = abs(_1109.z);
                    _1108 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _1109.x) * 0.5) / _1232) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _1109.y) * 0.5) / _1232) + 0.5);
                    break;
                }
                bool _1179 = _991 == 1;
                bool _1110;
                if (_1179)
                {
                    _1110 = true;
                }
                else
                {
                    _1110 = _991 == 2;
                }
                if (_1110)
                {
                    float _1111;
                    if (_1179)
                    {
                        _1111 = acos(_1109.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _1111 = 1.0 - (_1109.z * 0.5);
                    }
                    float _1211 = acos(_1109.x);
                    float _1112;
                    if (_1109.y < 0.0)
                    {
                        _1112 = 6.28318500518798828125 - _1211;
                    }
                    else
                    {
                        _1112 = _1211;
                    }
                    _1108 = vec2(_1112 * 0.15915493667125701904296875, _1111);
                    break;
                }
                if (_1116)
                {
                    _1108 = vec2((_1109.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1109.z * 0.25));
                    break;
                }
                _1108 = _930;
                break;
            } while(false);
            _930 = _1108;
        }
        if (_985)
        {
            float _1033 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1040 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _935;
            if (_1021)
            {
                _935 = 0.00124999997206032276153564453125;
            }
            else
            {
                _935 = 0.00999999977648258209228515625;
            }
            vec2 _2909 = _930;
            _2909.y = _2909.y + (((_1040 * _932) - (_1033 * _931)) * _935);
            _2909.x = _2909.x + (((_1033 * _932) + (_1040 * _931)) * _935);
            _930 = _2909;
        }
        _929 = _930;
        break;
    } while(false);
    vec2 _1393;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _1393 = _929;
    }
    else
    {
        _1393 = vec2(0.0);
    }
    _2878 = _1393;
    vec2 _1405;
    do
    {
        vec2 _1406 = inUv1;
        if (SceneMaterial_1.gUvMode.y == 0)
        {
            _1405 = _1406;
            break;
        }
        bool _1432 = (SceneMaterial_1.gUvMode.y & 16) != 0;
        bool _1434 = (SceneMaterial_1.gUvMode.y & 2) != 0;
        float _1407;
        float _1408;
        if (_1434)
        {
            float _1438 = SceneMaterial_1.gUvMove.data[1].z * SceneFrame_1.gFrameTime.x;
            _1407 = sin(_1438);
            _1408 = cos(_1438);
        }
        else
        {
            _1407 = 0.0;
            _1408 = 1.0;
        }
        bool _1443 = (SceneMaterial_1.gUvMode.y & 1) != 0;
        bool _1409;
        if (_1443)
        {
            if (_1432)
            {
                _1409 = _1434;
            }
            else
            {
                _1409 = false;
            }
            _1409 = !_1409;
        }
        else
        {
            _1409 = false;
        }
        vec2 _1410;
        if (_1409)
        {
            vec2 _1456 = SceneMaterial_1.gUvMove.data[1].xy * SceneFrame_1.gFrameTime.x;
            _1410 = _1456 - trunc(_1456);
        }
        else
        {
            _1410 = vec2(0.0);
        }
        bool _1461 = (SceneMaterial_1.gUvMode.y & 8) != 0;
        if (_1461)
        {
            float _1463 = SceneFrame_1.gFrameTime.x * 4.5;
            _1407 = sin(_1463);
            _1408 = cos(_1463);
        }
        int _1467 = SceneMaterial_1.gUvMode.y >> 8;
        if (_1432)
        {
            if (_1443)
            {
                _1406 += _1410;
            }
            else
            {
                if (_1434)
                {
                    vec2 _1554 = _1406 - SceneMaterial_1.gUvParams.data[1].xy;
                    float _1555 = _1554.y;
                    float _1558 = _1554.x;
                    _1406 = vec2(((_1555 * _1407) + (_1408 * _1558)) + SceneMaterial_1.gUvParams.data[1].x, ((_1555 * _1408) - (_1407 * _1558)) + SceneMaterial_1.gUvParams.data[1].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.y & 4) != 0)
                    {
                        vec2 _1727;
                        do
                        {
                            vec3 _1728 = inPos;
                            bool _1735 = _1467 == 3;
                            if (_1735)
                            {
                                _1728 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _1741 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _1746 = _1741.z;
                                _1728 = vec3(-_1741.x, -_1741.y, _1746);
                                if (abs(_1746) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2945 = _1728;
                                    _2945.z = 0.001000000047497451305389404296875;
                                    _1728 = _2945;
                                }
                                else
                                {
                                    if (_1728.z > 1.0)
                                    {
                                        vec3 _2943 = _1728;
                                        _2943.z = 1.0;
                                        _1728 = _2943;
                                    }
                                    else
                                    {
                                        if (_1728.z < (-1.0))
                                        {
                                            vec3 _2941 = _1728;
                                            _2941.z = -1.0;
                                            _1728 = _2941;
                                        }
                                    }
                                }
                                vec3 _1768 = _1728;
                                _1768.x = clamp(_1768.x, -1.0, 1.0);
                                _1728 = _1768;
                            }
                            if (_1467 == 0)
                            {
                                if (_1728.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2949 = _1728;
                                    _2949.z = 9.9999997473787516355514526367188e-06;
                                    _1728 = _2949;
                                }
                                float _1851 = abs(_1728.z);
                                _1727 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _1728.x) * 0.5) / _1851) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _1728.y) * 0.5) / _1851) + 0.5);
                                break;
                            }
                            bool _1798 = _1467 == 1;
                            bool _1729;
                            if (_1798)
                            {
                                _1729 = true;
                            }
                            else
                            {
                                _1729 = _1467 == 2;
                            }
                            if (_1729)
                            {
                                float _1730;
                                if (_1798)
                                {
                                    _1730 = acos(_1728.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _1730 = 1.0 - (_1728.z * 0.5);
                                }
                                float _1830 = acos(_1728.x);
                                float _1731;
                                if (_1728.y < 0.0)
                                {
                                    _1731 = 6.28318500518798828125 - _1830;
                                }
                                else
                                {
                                    _1731 = _1830;
                                }
                                _1727 = vec2(_1731 * 0.15915493667125701904296875, _1730);
                                break;
                            }
                            if (_1735)
                            {
                                _1727 = vec2((_1728.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1728.z * 0.25));
                                break;
                            }
                            _1727 = _1406;
                            break;
                        } while(false);
                        _1406 = _1727;
                    }
                }
            }
            _1405 = _1406;
            break;
        }
        if (_1443)
        {
            _1406 += _1410;
        }
        if (_1434)
        {
            vec2 _1477 = _1406 - SceneMaterial_1.gUvParams.data[1].xy;
            float _1478 = _1477.y;
            float _1481 = _1477.x;
            _1406 = vec2(((_1478 * _1407) + (_1408 * _1481)) + SceneMaterial_1.gUvParams.data[1].x, ((_1478 * _1408) - (_1407 * _1481)) + SceneMaterial_1.gUvParams.data[1].y);
        }
        bool _1497 = (SceneMaterial_1.gUvMode.y & 4) != 0;
        if (_1497)
        {
            vec2 _1584;
            do
            {
                vec3 _1585 = inPos;
                bool _1592 = _1467 == 3;
                if (_1592)
                {
                    _1585 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _1598 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _1603 = _1598.z;
                    _1585 = vec3(-_1598.x, -_1598.y, _1603);
                    if (abs(_1603) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2929 = _1585;
                        _2929.z = 9.9999997473787516355514526367188e-06;
                        _1585 = _2929;
                    }
                    else
                    {
                        if (_1585.z > 1.0)
                        {
                            vec3 _2927 = _1585;
                            _2927.z = 1.0;
                            _1585 = _2927;
                        }
                        else
                        {
                            if (_1585.z < (-1.0))
                            {
                                vec3 _2925 = _1585;
                                _2925.z = -1.0;
                                _1585 = _2925;
                            }
                        }
                    }
                    vec3 _1625 = _1585;
                    _1625.x = clamp(_1625.x, -1.0, 1.0);
                    _1585 = _1625;
                }
                if (_1467 == 0)
                {
                    if (_1585.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2933 = _1585;
                        _2933.z = 9.9999997473787516355514526367188e-06;
                        _1585 = _2933;
                    }
                    float _1708 = abs(_1585.z);
                    _1584 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _1585.x) * 0.5) / _1708) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _1585.y) * 0.5) / _1708) + 0.5);
                    break;
                }
                bool _1655 = _1467 == 1;
                bool _1586;
                if (_1655)
                {
                    _1586 = true;
                }
                else
                {
                    _1586 = _1467 == 2;
                }
                if (_1586)
                {
                    float _1587;
                    if (_1655)
                    {
                        _1587 = acos(_1585.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _1587 = 1.0 - (_1585.z * 0.5);
                    }
                    float _1687 = acos(_1585.x);
                    float _1588;
                    if (_1585.y < 0.0)
                    {
                        _1588 = 6.28318500518798828125 - _1687;
                    }
                    else
                    {
                        _1588 = _1687;
                    }
                    _1584 = vec2(_1588 * 0.15915493667125701904296875, _1587);
                    break;
                }
                if (_1592)
                {
                    _1584 = vec2((_1585.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1585.z * 0.25));
                    break;
                }
                _1584 = _1406;
                break;
            } while(false);
            _1406 = _1584;
        }
        if (_1461)
        {
            float _1509 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1516 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1411;
            if (_1497)
            {
                _1411 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1411 = 0.00999999977648258209228515625;
            }
            vec2 _2935 = _1406;
            _2935.y = _2935.y + (((_1516 * _1408) - (_1509 * _1407)) * _1411);
            _2935.x = _2935.x + (((_1509 * _1408) + (_1516 * _1407)) * _1411);
            _1406 = _2935;
        }
        _1405 = _1406;
        break;
    } while(false);
    vec2 _1869;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _1869 = _1405;
    }
    else
    {
        _1869 = vec2(0.0);
    }
    _2879 = _1869;
    vec2 _1881;
    do
    {
        vec2 _1882 = inUv2;
        if (SceneMaterial_1.gUvMode.z == 0)
        {
            _1881 = _1882;
            break;
        }
        bool _1908 = (SceneMaterial_1.gUvMode.z & 16) != 0;
        bool _1910 = (SceneMaterial_1.gUvMode.z & 2) != 0;
        float _1883;
        float _1884;
        if (_1910)
        {
            float _1914 = SceneMaterial_1.gUvMove.data[2].z * SceneFrame_1.gFrameTime.x;
            _1883 = sin(_1914);
            _1884 = cos(_1914);
        }
        else
        {
            _1883 = 0.0;
            _1884 = 1.0;
        }
        bool _1919 = (SceneMaterial_1.gUvMode.z & 1) != 0;
        bool _1885;
        if (_1919)
        {
            if (_1908)
            {
                _1885 = _1910;
            }
            else
            {
                _1885 = false;
            }
            _1885 = !_1885;
        }
        else
        {
            _1885 = false;
        }
        vec2 _1886;
        if (_1885)
        {
            vec2 _1932 = SceneMaterial_1.gUvMove.data[2].xy * SceneFrame_1.gFrameTime.x;
            _1886 = _1932 - trunc(_1932);
        }
        else
        {
            _1886 = vec2(0.0);
        }
        bool _1937 = (SceneMaterial_1.gUvMode.z & 8) != 0;
        if (_1937)
        {
            float _1939 = SceneFrame_1.gFrameTime.x * 4.5;
            _1883 = sin(_1939);
            _1884 = cos(_1939);
        }
        int _1943 = SceneMaterial_1.gUvMode.z >> 8;
        if (_1908)
        {
            if (_1919)
            {
                _1882 += _1886;
            }
            else
            {
                if (_1910)
                {
                    vec2 _2030 = _1882 - SceneMaterial_1.gUvParams.data[2].xy;
                    float _2031 = _2030.y;
                    float _2034 = _2030.x;
                    _1882 = vec2(((_2031 * _1883) + (_1884 * _2034)) + SceneMaterial_1.gUvParams.data[2].x, ((_2031 * _1884) - (_1883 * _2034)) + SceneMaterial_1.gUvParams.data[2].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.z & 4) != 0)
                    {
                        vec2 _2203;
                        do
                        {
                            vec3 _2204 = inPos;
                            bool _2211 = _1943 == 3;
                            if (_2211)
                            {
                                _2204 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2217 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2222 = _2217.z;
                                _2204 = vec3(-_2217.x, -_2217.y, _2222);
                                if (abs(_2222) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2971 = _2204;
                                    _2971.z = 0.001000000047497451305389404296875;
                                    _2204 = _2971;
                                }
                                else
                                {
                                    if (_2204.z > 1.0)
                                    {
                                        vec3 _2969 = _2204;
                                        _2969.z = 1.0;
                                        _2204 = _2969;
                                    }
                                    else
                                    {
                                        if (_2204.z < (-1.0))
                                        {
                                            vec3 _2967 = _2204;
                                            _2967.z = -1.0;
                                            _2204 = _2967;
                                        }
                                    }
                                }
                                vec3 _2244 = _2204;
                                _2244.x = clamp(_2244.x, -1.0, 1.0);
                                _2204 = _2244;
                            }
                            if (_1943 == 0)
                            {
                                if (_2204.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2975 = _2204;
                                    _2975.z = 9.9999997473787516355514526367188e-06;
                                    _2204 = _2975;
                                }
                                float _2327 = abs(_2204.z);
                                _2203 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _2204.x) * 0.5) / _2327) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _2204.y) * 0.5) / _2327) + 0.5);
                                break;
                            }
                            bool _2274 = _1943 == 1;
                            bool _2205;
                            if (_2274)
                            {
                                _2205 = true;
                            }
                            else
                            {
                                _2205 = _1943 == 2;
                            }
                            if (_2205)
                            {
                                float _2206;
                                if (_2274)
                                {
                                    _2206 = acos(_2204.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2206 = 1.0 - (_2204.z * 0.5);
                                }
                                float _2306 = acos(_2204.x);
                                float _2207;
                                if (_2204.y < 0.0)
                                {
                                    _2207 = 6.28318500518798828125 - _2306;
                                }
                                else
                                {
                                    _2207 = _2306;
                                }
                                _2203 = vec2(_2207 * 0.15915493667125701904296875, _2206);
                                break;
                            }
                            if (_2211)
                            {
                                _2203 = vec2((_2204.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2204.z * 0.25));
                                break;
                            }
                            _2203 = _1882;
                            break;
                        } while(false);
                        _1882 = _2203;
                    }
                }
            }
            _1881 = _1882;
            break;
        }
        if (_1919)
        {
            _1882 += _1886;
        }
        if (_1910)
        {
            vec2 _1953 = _1882 - SceneMaterial_1.gUvParams.data[2].xy;
            float _1954 = _1953.y;
            float _1957 = _1953.x;
            _1882 = vec2(((_1954 * _1883) + (_1884 * _1957)) + SceneMaterial_1.gUvParams.data[2].x, ((_1954 * _1884) - (_1883 * _1957)) + SceneMaterial_1.gUvParams.data[2].y);
        }
        bool _1973 = (SceneMaterial_1.gUvMode.z & 4) != 0;
        if (_1973)
        {
            vec2 _2060;
            do
            {
                vec3 _2061 = inPos;
                bool _2068 = _1943 == 3;
                if (_2068)
                {
                    _2061 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2074 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2079 = _2074.z;
                    _2061 = vec3(-_2074.x, -_2074.y, _2079);
                    if (abs(_2079) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2955 = _2061;
                        _2955.z = 9.9999997473787516355514526367188e-06;
                        _2061 = _2955;
                    }
                    else
                    {
                        if (_2061.z > 1.0)
                        {
                            vec3 _2953 = _2061;
                            _2953.z = 1.0;
                            _2061 = _2953;
                        }
                        else
                        {
                            if (_2061.z < (-1.0))
                            {
                                vec3 _2951 = _2061;
                                _2951.z = -1.0;
                                _2061 = _2951;
                            }
                        }
                    }
                    vec3 _2101 = _2061;
                    _2101.x = clamp(_2101.x, -1.0, 1.0);
                    _2061 = _2101;
                }
                if (_1943 == 0)
                {
                    if (_2061.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2959 = _2061;
                        _2959.z = 9.9999997473787516355514526367188e-06;
                        _2061 = _2959;
                    }
                    float _2184 = abs(_2061.z);
                    _2060 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _2061.x) * 0.5) / _2184) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _2061.y) * 0.5) / _2184) + 0.5);
                    break;
                }
                bool _2131 = _1943 == 1;
                bool _2062;
                if (_2131)
                {
                    _2062 = true;
                }
                else
                {
                    _2062 = _1943 == 2;
                }
                if (_2062)
                {
                    float _2063;
                    if (_2131)
                    {
                        _2063 = acos(_2061.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2063 = 1.0 - (_2061.z * 0.5);
                    }
                    float _2163 = acos(_2061.x);
                    float _2064;
                    if (_2061.y < 0.0)
                    {
                        _2064 = 6.28318500518798828125 - _2163;
                    }
                    else
                    {
                        _2064 = _2163;
                    }
                    _2060 = vec2(_2064 * 0.15915493667125701904296875, _2063);
                    break;
                }
                if (_2068)
                {
                    _2060 = vec2((_2061.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2061.z * 0.25));
                    break;
                }
                _2060 = _1882;
                break;
            } while(false);
            _1882 = _2060;
        }
        if (_1937)
        {
            float _1985 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1992 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1887;
            if (_1973)
            {
                _1887 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1887 = 0.00999999977648258209228515625;
            }
            vec2 _2961 = _1882;
            _2961.y = _2961.y + (((_1992 * _1884) - (_1985 * _1883)) * _1887);
            _2961.x = _2961.x + (((_1985 * _1884) + (_1992 * _1883)) * _1887);
            _1882 = _2961;
        }
        _1881 = _1882;
        break;
    } while(false);
    vec2 _2345;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _2345 = _1881;
    }
    else
    {
        _2345 = vec2(0.0);
    }
    _2880 = _2345;
    vec2 _2357;
    do
    {
        vec2 _2358 = inUv3;
        if (SceneMaterial_1.gUvMode.w == 0)
        {
            _2357 = _2358;
            break;
        }
        bool _2384 = (SceneMaterial_1.gUvMode.w & 16) != 0;
        bool _2386 = (SceneMaterial_1.gUvMode.w & 2) != 0;
        float _2359;
        float _2360;
        if (_2386)
        {
            float _2390 = SceneMaterial_1.gUvMove.data[3].z * SceneFrame_1.gFrameTime.x;
            _2359 = sin(_2390);
            _2360 = cos(_2390);
        }
        else
        {
            _2359 = 0.0;
            _2360 = 1.0;
        }
        bool _2395 = (SceneMaterial_1.gUvMode.w & 1) != 0;
        bool _2361;
        if (_2395)
        {
            if (_2384)
            {
                _2361 = _2386;
            }
            else
            {
                _2361 = false;
            }
            _2361 = !_2361;
        }
        else
        {
            _2361 = false;
        }
        vec2 _2362;
        if (_2361)
        {
            vec2 _2408 = SceneMaterial_1.gUvMove.data[3].xy * SceneFrame_1.gFrameTime.x;
            _2362 = _2408 - trunc(_2408);
        }
        else
        {
            _2362 = vec2(0.0);
        }
        bool _2413 = (SceneMaterial_1.gUvMode.w & 8) != 0;
        if (_2413)
        {
            float _2415 = SceneFrame_1.gFrameTime.x * 4.5;
            _2359 = sin(_2415);
            _2360 = cos(_2415);
        }
        int _2419 = SceneMaterial_1.gUvMode.w >> 8;
        if (_2384)
        {
            if (_2395)
            {
                _2358 += _2362;
            }
            else
            {
                if (_2386)
                {
                    vec2 _2506 = _2358 - SceneMaterial_1.gUvParams.data[3].xy;
                    float _2507 = _2506.y;
                    float _2510 = _2506.x;
                    _2358 = vec2(((_2507 * _2359) + (_2360 * _2510)) + SceneMaterial_1.gUvParams.data[3].x, ((_2507 * _2360) - (_2359 * _2510)) + SceneMaterial_1.gUvParams.data[3].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.w & 4) != 0)
                    {
                        vec2 _2679;
                        do
                        {
                            vec3 _2680 = inPos;
                            bool _2687 = _2419 == 3;
                            if (_2687)
                            {
                                _2680 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2693 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2698 = _2693.z;
                                _2680 = vec3(-_2693.x, -_2693.y, _2698);
                                if (abs(_2698) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2997 = _2680;
                                    _2997.z = 0.001000000047497451305389404296875;
                                    _2680 = _2997;
                                }
                                else
                                {
                                    if (_2680.z > 1.0)
                                    {
                                        vec3 _2995 = _2680;
                                        _2995.z = 1.0;
                                        _2680 = _2995;
                                    }
                                    else
                                    {
                                        if (_2680.z < (-1.0))
                                        {
                                            vec3 _2993 = _2680;
                                            _2993.z = -1.0;
                                            _2680 = _2993;
                                        }
                                    }
                                }
                                vec3 _2720 = _2680;
                                _2720.x = clamp(_2720.x, -1.0, 1.0);
                                _2680 = _2720;
                            }
                            if (_2419 == 0)
                            {
                                if (_2680.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _3001 = _2680;
                                    _3001.z = 9.9999997473787516355514526367188e-06;
                                    _2680 = _3001;
                                }
                                float _2803 = abs(_2680.z);
                                _2679 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _2680.x) * 0.5) / _2803) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _2680.y) * 0.5) / _2803) + 0.5);
                                break;
                            }
                            bool _2750 = _2419 == 1;
                            bool _2681;
                            if (_2750)
                            {
                                _2681 = true;
                            }
                            else
                            {
                                _2681 = _2419 == 2;
                            }
                            if (_2681)
                            {
                                float _2682;
                                if (_2750)
                                {
                                    _2682 = acos(_2680.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2682 = 1.0 - (_2680.z * 0.5);
                                }
                                float _2782 = acos(_2680.x);
                                float _2683;
                                if (_2680.y < 0.0)
                                {
                                    _2683 = 6.28318500518798828125 - _2782;
                                }
                                else
                                {
                                    _2683 = _2782;
                                }
                                _2679 = vec2(_2683 * 0.15915493667125701904296875, _2682);
                                break;
                            }
                            if (_2687)
                            {
                                _2679 = vec2((_2680.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2680.z * 0.25));
                                break;
                            }
                            _2679 = _2358;
                            break;
                        } while(false);
                        _2358 = _2679;
                    }
                }
            }
            _2357 = _2358;
            break;
        }
        if (_2395)
        {
            _2358 += _2362;
        }
        if (_2386)
        {
            vec2 _2429 = _2358 - SceneMaterial_1.gUvParams.data[3].xy;
            float _2430 = _2429.y;
            float _2433 = _2429.x;
            _2358 = vec2(((_2430 * _2359) + (_2360 * _2433)) + SceneMaterial_1.gUvParams.data[3].x, ((_2430 * _2360) - (_2359 * _2433)) + SceneMaterial_1.gUvParams.data[3].y);
        }
        bool _2449 = (SceneMaterial_1.gUvMode.w & 4) != 0;
        if (_2449)
        {
            vec2 _2536;
            do
            {
                vec3 _2537 = inPos;
                bool _2544 = _2419 == 3;
                if (_2544)
                {
                    _2537 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2550 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2555 = _2550.z;
                    _2537 = vec3(-_2550.x, -_2550.y, _2555);
                    if (abs(_2555) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2981 = _2537;
                        _2981.z = 9.9999997473787516355514526367188e-06;
                        _2537 = _2981;
                    }
                    else
                    {
                        if (_2537.z > 1.0)
                        {
                            vec3 _2979 = _2537;
                            _2979.z = 1.0;
                            _2537 = _2979;
                        }
                        else
                        {
                            if (_2537.z < (-1.0))
                            {
                                vec3 _2977 = _2537;
                                _2977.z = -1.0;
                                _2537 = _2977;
                            }
                        }
                    }
                    vec3 _2577 = _2537;
                    _2577.x = clamp(_2577.x, -1.0, 1.0);
                    _2537 = _2577;
                }
                if (_2419 == 0)
                {
                    if (_2537.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2985 = _2537;
                        _2985.z = 9.9999997473787516355514526367188e-06;
                        _2537 = _2985;
                    }
                    float _2660 = abs(_2537.z);
                    _2536 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _2537.x) * 0.5) / _2660) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _2537.y) * 0.5) / _2660) + 0.5);
                    break;
                }
                bool _2607 = _2419 == 1;
                bool _2538;
                if (_2607)
                {
                    _2538 = true;
                }
                else
                {
                    _2538 = _2419 == 2;
                }
                if (_2538)
                {
                    float _2539;
                    if (_2607)
                    {
                        _2539 = acos(_2537.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2539 = 1.0 - (_2537.z * 0.5);
                    }
                    float _2639 = acos(_2537.x);
                    float _2540;
                    if (_2537.y < 0.0)
                    {
                        _2540 = 6.28318500518798828125 - _2639;
                    }
                    else
                    {
                        _2540 = _2639;
                    }
                    _2536 = vec2(_2540 * 0.15915493667125701904296875, _2539);
                    break;
                }
                if (_2544)
                {
                    _2536 = vec2((_2537.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2537.z * 0.25));
                    break;
                }
                _2536 = _2358;
                break;
            } while(false);
            _2358 = _2536;
        }
        if (_2413)
        {
            float _2461 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2468 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _2363;
            if (_2449)
            {
                _2363 = 0.00124999997206032276153564453125;
            }
            else
            {
                _2363 = 0.00999999977648258209228515625;
            }
            vec2 _2987 = _2358;
            _2987.y = _2987.y + (((_2468 * _2360) - (_2461 * _2359)) * _2363);
            _2987.x = _2987.x + (((_2461 * _2360) + (_2468 * _2359)) * _2363);
            _2358 = _2987;
        }
        _2357 = _2358;
        break;
    } while(false);
    vec2 _2821;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _2821 = _2357;
    }
    else
    {
        _2821 = vec2(0.0);
    }
    gl_Position = _2874;
    vDiffuse = _2875;
    vNormal = _2876;
    vView = _2877;
    vUv0 = _2878;
    vUv1 = _2879;
    vUv2 = _2880;
    vUv3 = _2821;
}

