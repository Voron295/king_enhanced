#version 330
// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (VSGMeshAnimated), не править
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

layout(location = 0) in vec3 inPos;
layout(location = 1) in vec3 inNormal;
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
    vec4 _735 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
    vec4 _740 = _735 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
    vec4 _2822 = vec4(_740.x, _740.y * rhi.flipY, (2.0 * _740.z) - _740.w, _740.w);
    vec4 _2824 = vec4(((vec4(inNormal, 0.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz, 0.0);
    float _724;
    if ((SceneObject_1.gObjectFlags.w & 1) != 0)
    {
        _724 = 1.0;
    }
    else
    {
        _724 = 0.0;
    }
    vec4 _2864 = _2822;
    vec4 _2865 = vec4(1.0);
    vec4 _2866 = _2824;
    vec4 _2867 = vec4(_735.xyz, _724);
    vec2 _2868 = vec2(0.0);
    vec2 _2869 = vec2(0.0);
    vec2 _2870 = vec2(0.0);
    vec2 _919;
    do
    {
        vec2 _920 = inUv0;
        if (SceneMaterial_1.gUvMode.x == 0)
        {
            _919 = _920;
            break;
        }
        bool _946 = (SceneMaterial_1.gUvMode.x & 16) != 0;
        bool _948 = (SceneMaterial_1.gUvMode.x & 2) != 0;
        float _921;
        float _922;
        if (_948)
        {
            float _952 = SceneMaterial_1.gUvMove.data[0].z * SceneFrame_1.gFrameTime.x;
            _921 = sin(_952);
            _922 = cos(_952);
        }
        else
        {
            _921 = 0.0;
            _922 = 1.0;
        }
        bool _957 = (SceneMaterial_1.gUvMode.x & 1) != 0;
        bool _923;
        if (_957)
        {
            if (_946)
            {
                _923 = _948;
            }
            else
            {
                _923 = false;
            }
            _923 = !_923;
        }
        else
        {
            _923 = false;
        }
        vec2 _924;
        if (_923)
        {
            vec2 _970 = SceneMaterial_1.gUvMove.data[0].xy * SceneFrame_1.gFrameTime.x;
            _924 = _970 - trunc(_970);
        }
        else
        {
            _924 = vec2(0.0);
        }
        bool _975 = (SceneMaterial_1.gUvMode.x & 8) != 0;
        if (_975)
        {
            float _977 = SceneFrame_1.gFrameTime.x * 4.5;
            _921 = sin(_977);
            _922 = cos(_977);
        }
        int _981 = SceneMaterial_1.gUvMode.x >> 8;
        if (_946)
        {
            if (_957)
            {
                _920 += _924;
            }
            else
            {
                if (_948)
                {
                    vec2 _1068 = _920 - SceneMaterial_1.gUvParams.data[0].xy;
                    float _1069 = _1068.y;
                    float _1072 = _1068.x;
                    _920 = vec2(((_1069 * _921) + (_922 * _1072)) + SceneMaterial_1.gUvParams.data[0].x, ((_1069 * _922) - (_921 * _1072)) + SceneMaterial_1.gUvParams.data[0].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.x & 4) != 0)
                    {
                        vec2 _1241;
                        do
                        {
                            vec3 _1242 = inPos;
                            bool _1249 = _981 == 3;
                            if (_1249)
                            {
                                _1242 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _1255 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _1260 = _1255.z;
                                _1242 = vec3(-_1255.x, -_1255.y, _1260);
                                if (abs(_1260) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2909 = _1242;
                                    _2909.z = 0.001000000047497451305389404296875;
                                    _1242 = _2909;
                                }
                                else
                                {
                                    if (_1242.z > 1.0)
                                    {
                                        vec3 _2907 = _1242;
                                        _2907.z = 1.0;
                                        _1242 = _2907;
                                    }
                                    else
                                    {
                                        if (_1242.z < (-1.0))
                                        {
                                            vec3 _2905 = _1242;
                                            _2905.z = -1.0;
                                            _1242 = _2905;
                                        }
                                    }
                                }
                                vec3 _1282 = _1242;
                                _1282.x = clamp(_1282.x, -1.0, 1.0);
                                _1242 = _1282;
                            }
                            if (_981 == 0)
                            {
                                if (_1242.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2913 = _1242;
                                    _2913.z = 9.9999997473787516355514526367188e-06;
                                    _1242 = _2913;
                                }
                                float _1365 = abs(_1242.z);
                                _1241 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _1242.x) * 0.5) / _1365) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _1242.y) * 0.5) / _1365) + 0.5);
                                break;
                            }
                            bool _1312 = _981 == 1;
                            bool _1243;
                            if (_1312)
                            {
                                _1243 = true;
                            }
                            else
                            {
                                _1243 = _981 == 2;
                            }
                            if (_1243)
                            {
                                float _1244;
                                if (_1312)
                                {
                                    _1244 = acos(_1242.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _1244 = 1.0 - (_1242.z * 0.5);
                                }
                                float _1344 = acos(_1242.x);
                                float _1245;
                                if (_1242.y < 0.0)
                                {
                                    _1245 = 6.28318500518798828125 - _1344;
                                }
                                else
                                {
                                    _1245 = _1344;
                                }
                                _1241 = vec2(_1245 * 0.15915493667125701904296875, _1244);
                                break;
                            }
                            if (_1249)
                            {
                                _1241 = vec2((_1242.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1242.z * 0.25));
                                break;
                            }
                            _1241 = _920;
                            break;
                        } while(false);
                        _920 = _1241;
                    }
                }
            }
            _919 = _920;
            break;
        }
        if (_957)
        {
            _920 += _924;
        }
        if (_948)
        {
            vec2 _991 = _920 - SceneMaterial_1.gUvParams.data[0].xy;
            float _992 = _991.y;
            float _995 = _991.x;
            _920 = vec2(((_992 * _921) + (_922 * _995)) + SceneMaterial_1.gUvParams.data[0].x, ((_992 * _922) - (_921 * _995)) + SceneMaterial_1.gUvParams.data[0].y);
        }
        bool _1011 = (SceneMaterial_1.gUvMode.x & 4) != 0;
        if (_1011)
        {
            vec2 _1098;
            do
            {
                vec3 _1099 = inPos;
                bool _1106 = _981 == 3;
                if (_1106)
                {
                    _1099 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _1112 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _1117 = _1112.z;
                    _1099 = vec3(-_1112.x, -_1112.y, _1117);
                    if (abs(_1117) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2893 = _1099;
                        _2893.z = 9.9999997473787516355514526367188e-06;
                        _1099 = _2893;
                    }
                    else
                    {
                        if (_1099.z > 1.0)
                        {
                            vec3 _2891 = _1099;
                            _2891.z = 1.0;
                            _1099 = _2891;
                        }
                        else
                        {
                            if (_1099.z < (-1.0))
                            {
                                vec3 _2889 = _1099;
                                _2889.z = -1.0;
                                _1099 = _2889;
                            }
                        }
                    }
                    vec3 _1139 = _1099;
                    _1139.x = clamp(_1139.x, -1.0, 1.0);
                    _1099 = _1139;
                }
                if (_981 == 0)
                {
                    if (_1099.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2897 = _1099;
                        _2897.z = 9.9999997473787516355514526367188e-06;
                        _1099 = _2897;
                    }
                    float _1222 = abs(_1099.z);
                    _1098 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _1099.x) * 0.5) / _1222) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _1099.y) * 0.5) / _1222) + 0.5);
                    break;
                }
                bool _1169 = _981 == 1;
                bool _1100;
                if (_1169)
                {
                    _1100 = true;
                }
                else
                {
                    _1100 = _981 == 2;
                }
                if (_1100)
                {
                    float _1101;
                    if (_1169)
                    {
                        _1101 = acos(_1099.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _1101 = 1.0 - (_1099.z * 0.5);
                    }
                    float _1201 = acos(_1099.x);
                    float _1102;
                    if (_1099.y < 0.0)
                    {
                        _1102 = 6.28318500518798828125 - _1201;
                    }
                    else
                    {
                        _1102 = _1201;
                    }
                    _1098 = vec2(_1102 * 0.15915493667125701904296875, _1101);
                    break;
                }
                if (_1106)
                {
                    _1098 = vec2((_1099.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1099.z * 0.25));
                    break;
                }
                _1098 = _920;
                break;
            } while(false);
            _920 = _1098;
        }
        if (_975)
        {
            float _1023 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1030 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _925;
            if (_1011)
            {
                _925 = 0.00124999997206032276153564453125;
            }
            else
            {
                _925 = 0.00999999977648258209228515625;
            }
            vec2 _2899 = _920;
            _2899.y = _2899.y + (((_1030 * _922) - (_1023 * _921)) * _925);
            _2899.x = _2899.x + (((_1023 * _922) + (_1030 * _921)) * _925);
            _920 = _2899;
        }
        _919 = _920;
        break;
    } while(false);
    vec2 _1383;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _1383 = _919;
    }
    else
    {
        _1383 = vec2(0.0);
    }
    _2868 = _1383;
    vec2 _1395;
    do
    {
        vec2 _1396 = inUv1;
        if (SceneMaterial_1.gUvMode.y == 0)
        {
            _1395 = _1396;
            break;
        }
        bool _1422 = (SceneMaterial_1.gUvMode.y & 16) != 0;
        bool _1424 = (SceneMaterial_1.gUvMode.y & 2) != 0;
        float _1397;
        float _1398;
        if (_1424)
        {
            float _1428 = SceneMaterial_1.gUvMove.data[1].z * SceneFrame_1.gFrameTime.x;
            _1397 = sin(_1428);
            _1398 = cos(_1428);
        }
        else
        {
            _1397 = 0.0;
            _1398 = 1.0;
        }
        bool _1433 = (SceneMaterial_1.gUvMode.y & 1) != 0;
        bool _1399;
        if (_1433)
        {
            if (_1422)
            {
                _1399 = _1424;
            }
            else
            {
                _1399 = false;
            }
            _1399 = !_1399;
        }
        else
        {
            _1399 = false;
        }
        vec2 _1400;
        if (_1399)
        {
            vec2 _1446 = SceneMaterial_1.gUvMove.data[1].xy * SceneFrame_1.gFrameTime.x;
            _1400 = _1446 - trunc(_1446);
        }
        else
        {
            _1400 = vec2(0.0);
        }
        bool _1451 = (SceneMaterial_1.gUvMode.y & 8) != 0;
        if (_1451)
        {
            float _1453 = SceneFrame_1.gFrameTime.x * 4.5;
            _1397 = sin(_1453);
            _1398 = cos(_1453);
        }
        int _1457 = SceneMaterial_1.gUvMode.y >> 8;
        if (_1422)
        {
            if (_1433)
            {
                _1396 += _1400;
            }
            else
            {
                if (_1424)
                {
                    vec2 _1544 = _1396 - SceneMaterial_1.gUvParams.data[1].xy;
                    float _1545 = _1544.y;
                    float _1548 = _1544.x;
                    _1396 = vec2(((_1545 * _1397) + (_1398 * _1548)) + SceneMaterial_1.gUvParams.data[1].x, ((_1545 * _1398) - (_1397 * _1548)) + SceneMaterial_1.gUvParams.data[1].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.y & 4) != 0)
                    {
                        vec2 _1717;
                        do
                        {
                            vec3 _1718 = inPos;
                            bool _1725 = _1457 == 3;
                            if (_1725)
                            {
                                _1718 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _1731 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _1736 = _1731.z;
                                _1718 = vec3(-_1731.x, -_1731.y, _1736);
                                if (abs(_1736) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2935 = _1718;
                                    _2935.z = 0.001000000047497451305389404296875;
                                    _1718 = _2935;
                                }
                                else
                                {
                                    if (_1718.z > 1.0)
                                    {
                                        vec3 _2933 = _1718;
                                        _2933.z = 1.0;
                                        _1718 = _2933;
                                    }
                                    else
                                    {
                                        if (_1718.z < (-1.0))
                                        {
                                            vec3 _2931 = _1718;
                                            _2931.z = -1.0;
                                            _1718 = _2931;
                                        }
                                    }
                                }
                                vec3 _1758 = _1718;
                                _1758.x = clamp(_1758.x, -1.0, 1.0);
                                _1718 = _1758;
                            }
                            if (_1457 == 0)
                            {
                                if (_1718.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2939 = _1718;
                                    _2939.z = 9.9999997473787516355514526367188e-06;
                                    _1718 = _2939;
                                }
                                float _1841 = abs(_1718.z);
                                _1717 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _1718.x) * 0.5) / _1841) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _1718.y) * 0.5) / _1841) + 0.5);
                                break;
                            }
                            bool _1788 = _1457 == 1;
                            bool _1719;
                            if (_1788)
                            {
                                _1719 = true;
                            }
                            else
                            {
                                _1719 = _1457 == 2;
                            }
                            if (_1719)
                            {
                                float _1720;
                                if (_1788)
                                {
                                    _1720 = acos(_1718.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _1720 = 1.0 - (_1718.z * 0.5);
                                }
                                float _1820 = acos(_1718.x);
                                float _1721;
                                if (_1718.y < 0.0)
                                {
                                    _1721 = 6.28318500518798828125 - _1820;
                                }
                                else
                                {
                                    _1721 = _1820;
                                }
                                _1717 = vec2(_1721 * 0.15915493667125701904296875, _1720);
                                break;
                            }
                            if (_1725)
                            {
                                _1717 = vec2((_1718.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1718.z * 0.25));
                                break;
                            }
                            _1717 = _1396;
                            break;
                        } while(false);
                        _1396 = _1717;
                    }
                }
            }
            _1395 = _1396;
            break;
        }
        if (_1433)
        {
            _1396 += _1400;
        }
        if (_1424)
        {
            vec2 _1467 = _1396 - SceneMaterial_1.gUvParams.data[1].xy;
            float _1468 = _1467.y;
            float _1471 = _1467.x;
            _1396 = vec2(((_1468 * _1397) + (_1398 * _1471)) + SceneMaterial_1.gUvParams.data[1].x, ((_1468 * _1398) - (_1397 * _1471)) + SceneMaterial_1.gUvParams.data[1].y);
        }
        bool _1487 = (SceneMaterial_1.gUvMode.y & 4) != 0;
        if (_1487)
        {
            vec2 _1574;
            do
            {
                vec3 _1575 = inPos;
                bool _1582 = _1457 == 3;
                if (_1582)
                {
                    _1575 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _1588 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _1593 = _1588.z;
                    _1575 = vec3(-_1588.x, -_1588.y, _1593);
                    if (abs(_1593) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2919 = _1575;
                        _2919.z = 9.9999997473787516355514526367188e-06;
                        _1575 = _2919;
                    }
                    else
                    {
                        if (_1575.z > 1.0)
                        {
                            vec3 _2917 = _1575;
                            _2917.z = 1.0;
                            _1575 = _2917;
                        }
                        else
                        {
                            if (_1575.z < (-1.0))
                            {
                                vec3 _2915 = _1575;
                                _2915.z = -1.0;
                                _1575 = _2915;
                            }
                        }
                    }
                    vec3 _1615 = _1575;
                    _1615.x = clamp(_1615.x, -1.0, 1.0);
                    _1575 = _1615;
                }
                if (_1457 == 0)
                {
                    if (_1575.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2923 = _1575;
                        _2923.z = 9.9999997473787516355514526367188e-06;
                        _1575 = _2923;
                    }
                    float _1698 = abs(_1575.z);
                    _1574 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _1575.x) * 0.5) / _1698) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _1575.y) * 0.5) / _1698) + 0.5);
                    break;
                }
                bool _1645 = _1457 == 1;
                bool _1576;
                if (_1645)
                {
                    _1576 = true;
                }
                else
                {
                    _1576 = _1457 == 2;
                }
                if (_1576)
                {
                    float _1577;
                    if (_1645)
                    {
                        _1577 = acos(_1575.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _1577 = 1.0 - (_1575.z * 0.5);
                    }
                    float _1677 = acos(_1575.x);
                    float _1578;
                    if (_1575.y < 0.0)
                    {
                        _1578 = 6.28318500518798828125 - _1677;
                    }
                    else
                    {
                        _1578 = _1677;
                    }
                    _1574 = vec2(_1578 * 0.15915493667125701904296875, _1577);
                    break;
                }
                if (_1582)
                {
                    _1574 = vec2((_1575.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1575.z * 0.25));
                    break;
                }
                _1574 = _1396;
                break;
            } while(false);
            _1396 = _1574;
        }
        if (_1451)
        {
            float _1499 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1506 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1401;
            if (_1487)
            {
                _1401 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1401 = 0.00999999977648258209228515625;
            }
            vec2 _2925 = _1396;
            _2925.y = _2925.y + (((_1506 * _1398) - (_1499 * _1397)) * _1401);
            _2925.x = _2925.x + (((_1499 * _1398) + (_1506 * _1397)) * _1401);
            _1396 = _2925;
        }
        _1395 = _1396;
        break;
    } while(false);
    vec2 _1859;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _1859 = _1395;
    }
    else
    {
        _1859 = vec2(0.0);
    }
    _2869 = _1859;
    vec2 _1871;
    do
    {
        vec2 _1872 = inUv2;
        if (SceneMaterial_1.gUvMode.z == 0)
        {
            _1871 = _1872;
            break;
        }
        bool _1898 = (SceneMaterial_1.gUvMode.z & 16) != 0;
        bool _1900 = (SceneMaterial_1.gUvMode.z & 2) != 0;
        float _1873;
        float _1874;
        if (_1900)
        {
            float _1904 = SceneMaterial_1.gUvMove.data[2].z * SceneFrame_1.gFrameTime.x;
            _1873 = sin(_1904);
            _1874 = cos(_1904);
        }
        else
        {
            _1873 = 0.0;
            _1874 = 1.0;
        }
        bool _1909 = (SceneMaterial_1.gUvMode.z & 1) != 0;
        bool _1875;
        if (_1909)
        {
            if (_1898)
            {
                _1875 = _1900;
            }
            else
            {
                _1875 = false;
            }
            _1875 = !_1875;
        }
        else
        {
            _1875 = false;
        }
        vec2 _1876;
        if (_1875)
        {
            vec2 _1922 = SceneMaterial_1.gUvMove.data[2].xy * SceneFrame_1.gFrameTime.x;
            _1876 = _1922 - trunc(_1922);
        }
        else
        {
            _1876 = vec2(0.0);
        }
        bool _1927 = (SceneMaterial_1.gUvMode.z & 8) != 0;
        if (_1927)
        {
            float _1929 = SceneFrame_1.gFrameTime.x * 4.5;
            _1873 = sin(_1929);
            _1874 = cos(_1929);
        }
        int _1933 = SceneMaterial_1.gUvMode.z >> 8;
        if (_1898)
        {
            if (_1909)
            {
                _1872 += _1876;
            }
            else
            {
                if (_1900)
                {
                    vec2 _2020 = _1872 - SceneMaterial_1.gUvParams.data[2].xy;
                    float _2021 = _2020.y;
                    float _2024 = _2020.x;
                    _1872 = vec2(((_2021 * _1873) + (_1874 * _2024)) + SceneMaterial_1.gUvParams.data[2].x, ((_2021 * _1874) - (_1873 * _2024)) + SceneMaterial_1.gUvParams.data[2].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.z & 4) != 0)
                    {
                        vec2 _2193;
                        do
                        {
                            vec3 _2194 = inPos;
                            bool _2201 = _1933 == 3;
                            if (_2201)
                            {
                                _2194 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2207 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2212 = _2207.z;
                                _2194 = vec3(-_2207.x, -_2207.y, _2212);
                                if (abs(_2212) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2961 = _2194;
                                    _2961.z = 0.001000000047497451305389404296875;
                                    _2194 = _2961;
                                }
                                else
                                {
                                    if (_2194.z > 1.0)
                                    {
                                        vec3 _2959 = _2194;
                                        _2959.z = 1.0;
                                        _2194 = _2959;
                                    }
                                    else
                                    {
                                        if (_2194.z < (-1.0))
                                        {
                                            vec3 _2957 = _2194;
                                            _2957.z = -1.0;
                                            _2194 = _2957;
                                        }
                                    }
                                }
                                vec3 _2234 = _2194;
                                _2234.x = clamp(_2234.x, -1.0, 1.0);
                                _2194 = _2234;
                            }
                            if (_1933 == 0)
                            {
                                if (_2194.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2965 = _2194;
                                    _2965.z = 9.9999997473787516355514526367188e-06;
                                    _2194 = _2965;
                                }
                                float _2317 = abs(_2194.z);
                                _2193 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _2194.x) * 0.5) / _2317) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _2194.y) * 0.5) / _2317) + 0.5);
                                break;
                            }
                            bool _2264 = _1933 == 1;
                            bool _2195;
                            if (_2264)
                            {
                                _2195 = true;
                            }
                            else
                            {
                                _2195 = _1933 == 2;
                            }
                            if (_2195)
                            {
                                float _2196;
                                if (_2264)
                                {
                                    _2196 = acos(_2194.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2196 = 1.0 - (_2194.z * 0.5);
                                }
                                float _2296 = acos(_2194.x);
                                float _2197;
                                if (_2194.y < 0.0)
                                {
                                    _2197 = 6.28318500518798828125 - _2296;
                                }
                                else
                                {
                                    _2197 = _2296;
                                }
                                _2193 = vec2(_2197 * 0.15915493667125701904296875, _2196);
                                break;
                            }
                            if (_2201)
                            {
                                _2193 = vec2((_2194.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2194.z * 0.25));
                                break;
                            }
                            _2193 = _1872;
                            break;
                        } while(false);
                        _1872 = _2193;
                    }
                }
            }
            _1871 = _1872;
            break;
        }
        if (_1909)
        {
            _1872 += _1876;
        }
        if (_1900)
        {
            vec2 _1943 = _1872 - SceneMaterial_1.gUvParams.data[2].xy;
            float _1944 = _1943.y;
            float _1947 = _1943.x;
            _1872 = vec2(((_1944 * _1873) + (_1874 * _1947)) + SceneMaterial_1.gUvParams.data[2].x, ((_1944 * _1874) - (_1873 * _1947)) + SceneMaterial_1.gUvParams.data[2].y);
        }
        bool _1963 = (SceneMaterial_1.gUvMode.z & 4) != 0;
        if (_1963)
        {
            vec2 _2050;
            do
            {
                vec3 _2051 = inPos;
                bool _2058 = _1933 == 3;
                if (_2058)
                {
                    _2051 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2064 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2069 = _2064.z;
                    _2051 = vec3(-_2064.x, -_2064.y, _2069);
                    if (abs(_2069) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2945 = _2051;
                        _2945.z = 9.9999997473787516355514526367188e-06;
                        _2051 = _2945;
                    }
                    else
                    {
                        if (_2051.z > 1.0)
                        {
                            vec3 _2943 = _2051;
                            _2943.z = 1.0;
                            _2051 = _2943;
                        }
                        else
                        {
                            if (_2051.z < (-1.0))
                            {
                                vec3 _2941 = _2051;
                                _2941.z = -1.0;
                                _2051 = _2941;
                            }
                        }
                    }
                    vec3 _2091 = _2051;
                    _2091.x = clamp(_2091.x, -1.0, 1.0);
                    _2051 = _2091;
                }
                if (_1933 == 0)
                {
                    if (_2051.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2949 = _2051;
                        _2949.z = 9.9999997473787516355514526367188e-06;
                        _2051 = _2949;
                    }
                    float _2174 = abs(_2051.z);
                    _2050 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _2051.x) * 0.5) / _2174) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _2051.y) * 0.5) / _2174) + 0.5);
                    break;
                }
                bool _2121 = _1933 == 1;
                bool _2052;
                if (_2121)
                {
                    _2052 = true;
                }
                else
                {
                    _2052 = _1933 == 2;
                }
                if (_2052)
                {
                    float _2053;
                    if (_2121)
                    {
                        _2053 = acos(_2051.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2053 = 1.0 - (_2051.z * 0.5);
                    }
                    float _2153 = acos(_2051.x);
                    float _2054;
                    if (_2051.y < 0.0)
                    {
                        _2054 = 6.28318500518798828125 - _2153;
                    }
                    else
                    {
                        _2054 = _2153;
                    }
                    _2050 = vec2(_2054 * 0.15915493667125701904296875, _2053);
                    break;
                }
                if (_2058)
                {
                    _2050 = vec2((_2051.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2051.z * 0.25));
                    break;
                }
                _2050 = _1872;
                break;
            } while(false);
            _1872 = _2050;
        }
        if (_1927)
        {
            float _1975 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1982 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1877;
            if (_1963)
            {
                _1877 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1877 = 0.00999999977648258209228515625;
            }
            vec2 _2951 = _1872;
            _2951.y = _2951.y + (((_1982 * _1874) - (_1975 * _1873)) * _1877);
            _2951.x = _2951.x + (((_1975 * _1874) + (_1982 * _1873)) * _1877);
            _1872 = _2951;
        }
        _1871 = _1872;
        break;
    } while(false);
    vec2 _2335;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _2335 = _1871;
    }
    else
    {
        _2335 = vec2(0.0);
    }
    _2870 = _2335;
    vec2 _2347;
    do
    {
        vec2 _2348 = inUv3;
        if (SceneMaterial_1.gUvMode.w == 0)
        {
            _2347 = _2348;
            break;
        }
        bool _2374 = (SceneMaterial_1.gUvMode.w & 16) != 0;
        bool _2376 = (SceneMaterial_1.gUvMode.w & 2) != 0;
        float _2349;
        float _2350;
        if (_2376)
        {
            float _2380 = SceneMaterial_1.gUvMove.data[3].z * SceneFrame_1.gFrameTime.x;
            _2349 = sin(_2380);
            _2350 = cos(_2380);
        }
        else
        {
            _2349 = 0.0;
            _2350 = 1.0;
        }
        bool _2385 = (SceneMaterial_1.gUvMode.w & 1) != 0;
        bool _2351;
        if (_2385)
        {
            if (_2374)
            {
                _2351 = _2376;
            }
            else
            {
                _2351 = false;
            }
            _2351 = !_2351;
        }
        else
        {
            _2351 = false;
        }
        vec2 _2352;
        if (_2351)
        {
            vec2 _2398 = SceneMaterial_1.gUvMove.data[3].xy * SceneFrame_1.gFrameTime.x;
            _2352 = _2398 - trunc(_2398);
        }
        else
        {
            _2352 = vec2(0.0);
        }
        bool _2403 = (SceneMaterial_1.gUvMode.w & 8) != 0;
        if (_2403)
        {
            float _2405 = SceneFrame_1.gFrameTime.x * 4.5;
            _2349 = sin(_2405);
            _2350 = cos(_2405);
        }
        int _2409 = SceneMaterial_1.gUvMode.w >> 8;
        if (_2374)
        {
            if (_2385)
            {
                _2348 += _2352;
            }
            else
            {
                if (_2376)
                {
                    vec2 _2496 = _2348 - SceneMaterial_1.gUvParams.data[3].xy;
                    float _2497 = _2496.y;
                    float _2500 = _2496.x;
                    _2348 = vec2(((_2497 * _2349) + (_2350 * _2500)) + SceneMaterial_1.gUvParams.data[3].x, ((_2497 * _2350) - (_2349 * _2500)) + SceneMaterial_1.gUvParams.data[3].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.w & 4) != 0)
                    {
                        vec2 _2669;
                        do
                        {
                            vec3 _2670 = inPos;
                            bool _2677 = _2409 == 3;
                            if (_2677)
                            {
                                _2670 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2683 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2688 = _2683.z;
                                _2670 = vec3(-_2683.x, -_2683.y, _2688);
                                if (abs(_2688) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _2987 = _2670;
                                    _2987.z = 0.001000000047497451305389404296875;
                                    _2670 = _2987;
                                }
                                else
                                {
                                    if (_2670.z > 1.0)
                                    {
                                        vec3 _2985 = _2670;
                                        _2985.z = 1.0;
                                        _2670 = _2985;
                                    }
                                    else
                                    {
                                        if (_2670.z < (-1.0))
                                        {
                                            vec3 _2983 = _2670;
                                            _2983.z = -1.0;
                                            _2670 = _2983;
                                        }
                                    }
                                }
                                vec3 _2710 = _2670;
                                _2710.x = clamp(_2710.x, -1.0, 1.0);
                                _2670 = _2710;
                            }
                            if (_2409 == 0)
                            {
                                if (_2670.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _2991 = _2670;
                                    _2991.z = 9.9999997473787516355514526367188e-06;
                                    _2670 = _2991;
                                }
                                float _2793 = abs(_2670.z);
                                _2669 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _2670.x) * 0.5) / _2793) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _2670.y) * 0.5) / _2793) + 0.5);
                                break;
                            }
                            bool _2740 = _2409 == 1;
                            bool _2671;
                            if (_2740)
                            {
                                _2671 = true;
                            }
                            else
                            {
                                _2671 = _2409 == 2;
                            }
                            if (_2671)
                            {
                                float _2672;
                                if (_2740)
                                {
                                    _2672 = acos(_2670.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2672 = 1.0 - (_2670.z * 0.5);
                                }
                                float _2772 = acos(_2670.x);
                                float _2673;
                                if (_2670.y < 0.0)
                                {
                                    _2673 = 6.28318500518798828125 - _2772;
                                }
                                else
                                {
                                    _2673 = _2772;
                                }
                                _2669 = vec2(_2673 * 0.15915493667125701904296875, _2672);
                                break;
                            }
                            if (_2677)
                            {
                                _2669 = vec2((_2670.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2670.z * 0.25));
                                break;
                            }
                            _2669 = _2348;
                            break;
                        } while(false);
                        _2348 = _2669;
                    }
                }
            }
            _2347 = _2348;
            break;
        }
        if (_2385)
        {
            _2348 += _2352;
        }
        if (_2376)
        {
            vec2 _2419 = _2348 - SceneMaterial_1.gUvParams.data[3].xy;
            float _2420 = _2419.y;
            float _2423 = _2419.x;
            _2348 = vec2(((_2420 * _2349) + (_2350 * _2423)) + SceneMaterial_1.gUvParams.data[3].x, ((_2420 * _2350) - (_2349 * _2423)) + SceneMaterial_1.gUvParams.data[3].y);
        }
        bool _2439 = (SceneMaterial_1.gUvMode.w & 4) != 0;
        if (_2439)
        {
            vec2 _2526;
            do
            {
                vec3 _2527 = inPos;
                bool _2534 = _2409 == 3;
                if (_2534)
                {
                    _2527 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2540 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2545 = _2540.z;
                    _2527 = vec3(-_2540.x, -_2540.y, _2545);
                    if (abs(_2545) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2971 = _2527;
                        _2971.z = 9.9999997473787516355514526367188e-06;
                        _2527 = _2971;
                    }
                    else
                    {
                        if (_2527.z > 1.0)
                        {
                            vec3 _2969 = _2527;
                            _2969.z = 1.0;
                            _2527 = _2969;
                        }
                        else
                        {
                            if (_2527.z < (-1.0))
                            {
                                vec3 _2967 = _2527;
                                _2967.z = -1.0;
                                _2527 = _2967;
                            }
                        }
                    }
                    vec3 _2567 = _2527;
                    _2567.x = clamp(_2567.x, -1.0, 1.0);
                    _2527 = _2567;
                }
                if (_2409 == 0)
                {
                    if (_2527.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _2975 = _2527;
                        _2975.z = 9.9999997473787516355514526367188e-06;
                        _2527 = _2975;
                    }
                    float _2650 = abs(_2527.z);
                    _2526 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _2527.x) * 0.5) / _2650) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _2527.y) * 0.5) / _2650) + 0.5);
                    break;
                }
                bool _2597 = _2409 == 1;
                bool _2528;
                if (_2597)
                {
                    _2528 = true;
                }
                else
                {
                    _2528 = _2409 == 2;
                }
                if (_2528)
                {
                    float _2529;
                    if (_2597)
                    {
                        _2529 = acos(_2527.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2529 = 1.0 - (_2527.z * 0.5);
                    }
                    float _2629 = acos(_2527.x);
                    float _2530;
                    if (_2527.y < 0.0)
                    {
                        _2530 = 6.28318500518798828125 - _2629;
                    }
                    else
                    {
                        _2530 = _2629;
                    }
                    _2526 = vec2(_2530 * 0.15915493667125701904296875, _2529);
                    break;
                }
                if (_2534)
                {
                    _2526 = vec2((_2527.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2527.z * 0.25));
                    break;
                }
                _2526 = _2348;
                break;
            } while(false);
            _2348 = _2526;
        }
        if (_2403)
        {
            float _2451 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2458 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _2353;
            if (_2439)
            {
                _2353 = 0.00124999997206032276153564453125;
            }
            else
            {
                _2353 = 0.00999999977648258209228515625;
            }
            vec2 _2977 = _2348;
            _2977.y = _2977.y + (((_2458 * _2350) - (_2451 * _2349)) * _2353);
            _2977.x = _2977.x + (((_2451 * _2350) + (_2458 * _2349)) * _2353);
            _2348 = _2977;
        }
        _2347 = _2348;
        break;
    } while(false);
    vec2 _2811;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _2811 = _2347;
    }
    else
    {
        _2811 = vec2(0.0);
    }
    gl_Position = _2864;
    vDiffuse = _2865;
    vNormal = _2866;
    vView = _2867;
    vUv0 = _2868;
    vUv1 = _2869;
    vUv2 = _2870;
    vUv3 = _2811;
}

