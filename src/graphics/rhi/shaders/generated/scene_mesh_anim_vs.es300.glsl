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
    vec4 _3686;
    vec4 _3687;
    vec4 _3688;
    vec2 _3689;
    vec2 _3690;
    vec2 _3691;
    float _3693;
    do
    {
        vec2 _3722 = vec2(0.0);
        vec2 _3723 = vec2(0.0);
        vec2 _3724 = vec2(0.0);
        float _3726 = 1.0;
        vec4 _1174 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
        vec4 _1179 = _1174 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
        vec4 _3719 = vec4(_1179.x, _1179.y * rhi.flipY, (2.0 * _1179.z) - _1179.w, _1179.w);
        if ((SceneObject_1.gObjectFlags.w & 1) != 0)
        {
            _3726 = clamp((SceneEnvironment_1.gFogRange.y - abs(_1174.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        vec4 _3720;
        if (SceneMaterial_1.gMatFlags.x == 0)
        {
            _3720 = vec4(1.0);
            _3686 = _3719;
            _3687 = vec4(1.0);
            _3688 = vec4(0.0);
            _3689 = _3722;
            _3690 = _3723;
            _3691 = _3724;
            _3693 = _3726;
            break;
        }
        vec3 _1149;
        if (SceneObject_1.gObjectFlags.y != 0)
        {
            _1149 = ((vec4(inNormal, 0.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        }
        else
        {
            _1149 = vec3(0.0);
        }
        vec4 _1595;
        do
        {
            if (SceneMaterial_1.gMatSources.x == 1)
            {
                _1595 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.x == 2)
            {
                _1595 = vec4(0.0);
                break;
            }
            _1595 = SceneMaterial_1.gMatDiffuse;
            break;
        } while(false);
        vec4 _1608;
        do
        {
            if (SceneMaterial_1.gMatSources.y == 1)
            {
                _1608 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.y == 2)
            {
                _1608 = vec4(0.0);
                break;
            }
            _1608 = SceneMaterial_1.gMatAmbient;
            break;
        } while(false);
        vec4 _1621;
        do
        {
            if (SceneMaterial_1.gMatSources.z == 1)
            {
                _1621 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.z == 2)
            {
                _1621 = vec4(0.0);
                break;
            }
            _1621 = SceneMaterial_1.gMatEmissive;
            break;
        } while(false);
        vec4 _1634;
        do
        {
            if (SceneMaterial_1.gMatSources.w == 1)
            {
                _1634 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.w == 2)
            {
                _1634 = vec4(0.0);
                break;
            }
            _1634 = SceneMaterial_1.gMatSpecular;
            break;
        } while(false);
        int _1153 = 0;
        vec3 _1150 = SceneEnvironment_1.gAmbient.xyz;
        vec3 _1151 = vec3(0.0);
        vec3 _1152 = vec3(0.0);
        vec3 _1258 = _1174.xyz;
        float _1154;
        bool _1155;
        vec3 _1156;
        float _1157;
        for (;;)
        {
            if (!(_1153 < 8))
            {
                break;
            }
            if (_1153 >= SceneEnvironment_1.gLightCount.x)
            {
                break;
            }
            int _1273 = _1153;
            int _1279 = int(SceneEnvironment_1.gLights.data[_1273].attenuation.w);
            if (_1279 == 3)
            {
                _1156 = -normalize((vec4(SceneEnvironment_1.gLights.data[_1273].direction.xyz, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz);
                _1157 = 1.0;
            }
            else
            {
                vec3 _1289 = (vec4(SceneEnvironment_1.gLights.data[_1273].position.xyz, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz - _1258;
                float _1291 = max(length(_1289), 9.9999999747524270787835121154785e-07);
                vec3 _1293 = _1289 / vec3(_1291);
                if (_1291 > SceneEnvironment_1.gLights.data[_1273].position.w)
                {
                    _1154 = 0.0;
                }
                else
                {
                    _1154 = 1.0 / max((SceneEnvironment_1.gLights.data[_1273].attenuation.x + (SceneEnvironment_1.gLights.data[_1273].attenuation.y * _1291)) + ((SceneEnvironment_1.gLights.data[_1273].attenuation.z * _1291) * _1291), 9.9999999747524270787835121154785e-07);
                }
                if (_1279 == 2)
                {
                    float _1322 = dot(-_1293, normalize((vec4(SceneEnvironment_1.gLights.data[_1273].direction.xyz, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz));
                    if (_1322 <= SceneEnvironment_1.gLights.data[_1273].spot.y)
                    {
                        _1157 = 0.0;
                    }
                    else
                    {
                        if (_1322 < SceneEnvironment_1.gLights.data[_1273].spot.x)
                        {
                            _1157 = _1154 * pow(max((_1322 - SceneEnvironment_1.gLights.data[_1273].spot.y) / max(SceneEnvironment_1.gLights.data[_1273].spot.x - SceneEnvironment_1.gLights.data[_1273].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneEnvironment_1.gLights.data[_1273].direction.w);
                        }
                        else
                        {
                            _1157 = _1154;
                        }
                    }
                }
                else
                {
                    _1157 = _1154;
                }
                _1156 = _1293;
            }
            float _1359 = max(dot(_1149, _1156), 0.0);
            if (_54)
            {
                _1155 = _1359 > 0.0;
            }
            else
            {
                _1155 = false;
            }
            if (_1155)
            {
                _1152 += ((SceneEnvironment_1.gLights.data[_1273].specular.xyz * pow(max(dot(_1149, normalize(_1156 + vec3(0.0, 0.0, -1.0))), 0.0), max(SceneMaterial_1.gMatParams.x, 9.9999997473787516355514526367188e-05))) * _1157);
            }
            _1153++;
            _1150 += (SceneEnvironment_1.gLights.data[_1273].ambient.xyz * _1157);
            _1151 += ((SceneEnvironment_1.gLights.data[_1273].diffuse.xyz * _1359) * _1157);
            continue;
        }
        vec3 _1743 = clamp((_1621.xyz + (_1608.xyz * _1150)) + (_1595.xyz * _1151), vec3(0.0), vec3(1.0));
        vec4 _3795 = _3720;
        _3795.x = _1743.x;
        _3795.y = _1743.y;
        _3795.z = _1743.z;
        _3795.w = _1595.w;
        _3720 = _3795;
        if (fade >= 0)
        {
            _1155 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _1155 = false;
        }
        if (_1155)
        {
            float _1427 = (SceneMaterial_1.gMatParams.z * float(fade)) * 0.0039215688593685626983642578125;
            if (_1427 > 0.9900000095367431640625)
            {
                _1154 = 1.0;
            }
            else
            {
                _1154 = _1427;
            }
            vec4 _3803 = _3720;
            _3803.w = _1154;
            _3720 = _3803;
        }
        _3686 = _3719;
        _3687 = _3720;
        _3688 = vec4(clamp(_1634.xyz * _1152, vec3(0.0), vec3(1.0)), 0.0);
        _3689 = _3722;
        _3690 = _3723;
        _3691 = _3724;
        _3693 = _3726;
        break;
    } while(false);
    vec4 _3770 = _3686;
    vec4 _3771 = _3687;
    vec4 _3772 = _3688;
    vec2 _3773 = _3689;
    vec2 _3774 = _3690;
    vec2 _3775 = _3691;
    float _3777 = _3693;
    vec2 _1761;
    do
    {
        vec2 _1762 = inUv0;
        if (SceneMaterial_1.gUvMode.x == 0)
        {
            _1761 = _1762;
            break;
        }
        bool _1790 = (SceneMaterial_1.gUvMode.x & 16) != 0;
        bool _1792 = (SceneMaterial_1.gUvMode.x & 2) != 0;
        float _1763;
        float _1764;
        if (_1792)
        {
            float _1796 = SceneMaterial_1.gUvMove.data[0].z * SceneFrame_1.gFrameTime.x;
            _1763 = sin(_1796);
            _1764 = cos(_1796);
        }
        else
        {
            _1763 = 0.0;
            _1764 = 1.0;
        }
        bool _1801 = (SceneMaterial_1.gUvMode.x & 1) != 0;
        bool _1765;
        if (_1801)
        {
            if (_1790)
            {
                _1765 = _1792;
            }
            else
            {
                _1765 = false;
            }
            _1765 = !_1765;
        }
        else
        {
            _1765 = false;
        }
        vec2 _1766;
        if (_1765)
        {
            vec2 _1814 = SceneMaterial_1.gUvMove.data[0].xy * SceneFrame_1.gFrameTime.x;
            _1766 = _1814 - trunc(_1814);
        }
        else
        {
            _1766 = vec2(0.0);
        }
        bool _1819 = (SceneMaterial_1.gUvMode.x & 8) != 0;
        if (_1819)
        {
            float _1821 = SceneFrame_1.gFrameTime.x * 4.5;
            _1763 = sin(_1821);
            _1764 = cos(_1821);
        }
        int _1825 = SceneMaterial_1.gUvMode.x >> 8;
        if (_1790)
        {
            if (_1801)
            {
                _1762 += _1766;
            }
            else
            {
                if (_1792)
                {
                    vec2 _1838 = _1762 - SceneMaterial_1.gUvParams.data[0].xy;
                    float _1839 = _1838.y;
                    float _1842 = _1838.x;
                    _1762 = vec2(((_1839 * _1763) + (_1764 * _1842)) + SceneMaterial_1.gUvParams.data[0].x, ((_1839 * _1764) - (_1763 * _1842)) + SceneMaterial_1.gUvParams.data[0].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.x & 4) != 0)
                    {
                        vec2 _1940;
                        do
                        {
                            vec3 _1941 = inPos;
                            bool _1948 = _1825 == 3;
                            if (_1948)
                            {
                                _1941 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _1954 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _1959 = _1954.z;
                                _1941 = vec3(-_1954.x, -_1954.y, _1959);
                                if (abs(_1959) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _3809 = _1941;
                                    _3809.z = 0.001000000047497451305389404296875;
                                    _1941 = _3809;
                                }
                                else
                                {
                                    if (_1941.z > 1.0)
                                    {
                                        vec3 _3807 = _1941;
                                        _3807.z = 1.0;
                                        _1941 = _3807;
                                    }
                                    else
                                    {
                                        if (_1941.z < (-1.0))
                                        {
                                            vec3 _3805 = _1941;
                                            _3805.z = -1.0;
                                            _1941 = _3805;
                                        }
                                    }
                                }
                                vec3 _1981 = _1941;
                                _1981.x = clamp(_1981.x, -1.0, 1.0);
                                _1941 = _1981;
                            }
                            if (_1825 == 0)
                            {
                                if (_1941.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _3813 = _1941;
                                    _3813.z = 9.9999997473787516355514526367188e-06;
                                    _1941 = _3813;
                                }
                                float _2019 = abs(_1941.z);
                                _1940 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _1941.x) * 0.5) / _2019) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _1941.y) * 0.5) / _2019) + 0.5);
                                break;
                            }
                            bool _2036 = _1825 == 1;
                            bool _1942;
                            if (_2036)
                            {
                                _1942 = true;
                            }
                            else
                            {
                                _1942 = _1825 == 2;
                            }
                            if (_1942)
                            {
                                float _1943;
                                if (_2036)
                                {
                                    _1943 = acos(_1941.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _1943 = 1.0 - (_1941.z * 0.5);
                                }
                                float _2056 = acos(_1941.x);
                                float _1944;
                                if (_1941.y < 0.0)
                                {
                                    _1944 = 6.28318500518798828125 - _2056;
                                }
                                else
                                {
                                    _1944 = _2056;
                                }
                                _1940 = vec2(_1944 * 0.15915493667125701904296875, _1943);
                                break;
                            }
                            if (_1948)
                            {
                                _1940 = vec2((_1941.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_1941.z * 0.25));
                                break;
                            }
                            _1940 = _1762;
                            break;
                        } while(false);
                        _1762 = _1940;
                    }
                }
            }
            _1761 = _1762;
            break;
        }
        if (_1801)
        {
            _1762 += _1766;
        }
        if (_1792)
        {
            vec2 _1872 = _1762 - SceneMaterial_1.gUvParams.data[0].xy;
            float _1873 = _1872.y;
            float _1876 = _1872.x;
            _1762 = vec2(((_1873 * _1763) + (_1764 * _1876)) + SceneMaterial_1.gUvParams.data[0].x, ((_1873 * _1764) - (_1763 * _1876)) + SceneMaterial_1.gUvParams.data[0].y);
        }
        bool _1892 = (SceneMaterial_1.gUvMode.x & 4) != 0;
        if (_1892)
        {
            vec2 _2083;
            do
            {
                vec3 _2084 = inPos;
                bool _2091 = _1825 == 3;
                if (_2091)
                {
                    _2084 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2097 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2102 = _2097.z;
                    _2084 = vec3(-_2097.x, -_2097.y, _2102);
                    if (abs(_2102) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3819 = _2084;
                        _3819.z = 9.9999997473787516355514526367188e-06;
                        _2084 = _3819;
                    }
                    else
                    {
                        if (_2084.z > 1.0)
                        {
                            vec3 _3817 = _2084;
                            _3817.z = 1.0;
                            _2084 = _3817;
                        }
                        else
                        {
                            if (_2084.z < (-1.0))
                            {
                                vec3 _3815 = _2084;
                                _3815.z = -1.0;
                                _2084 = _3815;
                            }
                        }
                    }
                    vec3 _2124 = _2084;
                    _2124.x = clamp(_2124.x, -1.0, 1.0);
                    _2084 = _2124;
                }
                if (_1825 == 0)
                {
                    if (_2084.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3823 = _2084;
                        _3823.z = 9.9999997473787516355514526367188e-06;
                        _2084 = _3823;
                    }
                    float _2162 = abs(_2084.z);
                    _2083 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _2084.x) * 0.5) / _2162) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _2084.y) * 0.5) / _2162) + 0.5);
                    break;
                }
                bool _2179 = _1825 == 1;
                bool _2085;
                if (_2179)
                {
                    _2085 = true;
                }
                else
                {
                    _2085 = _1825 == 2;
                }
                if (_2085)
                {
                    float _2086;
                    if (_2179)
                    {
                        _2086 = acos(_2084.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2086 = 1.0 - (_2084.z * 0.5);
                    }
                    float _2199 = acos(_2084.x);
                    float _2087;
                    if (_2084.y < 0.0)
                    {
                        _2087 = 6.28318500518798828125 - _2199;
                    }
                    else
                    {
                        _2087 = _2199;
                    }
                    _2083 = vec2(_2087 * 0.15915493667125701904296875, _2086);
                    break;
                }
                if (_2091)
                {
                    _2083 = vec2((_2084.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2084.z * 0.25));
                    break;
                }
                _2083 = _1762;
                break;
            } while(false);
            _1762 = _2083;
        }
        if (_1819)
        {
            float _1904 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _1911 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1767;
            if (_1892)
            {
                _1767 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1767 = 0.00999999977648258209228515625;
            }
            vec2 _3825 = _1762;
            _3825.y = _3825.y + (((_1911 * _1764) - (_1904 * _1763)) * _1767);
            _3825.x = _3825.x + (((_1904 * _1764) + (_1911 * _1763)) * _1767);
            _1762 = _3825;
        }
        _1761 = _1762;
        break;
    } while(false);
    vec2 _2225;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _2225 = _1761;
    }
    else
    {
        _2225 = vec2(0.0);
    }
    _3773 = _2225;
    vec2 _2237;
    do
    {
        vec2 _2238 = inUv1;
        if (SceneMaterial_1.gUvMode.y == 0)
        {
            _2237 = _2238;
            break;
        }
        bool _2266 = (SceneMaterial_1.gUvMode.y & 16) != 0;
        bool _2268 = (SceneMaterial_1.gUvMode.y & 2) != 0;
        float _2239;
        float _2240;
        if (_2268)
        {
            float _2272 = SceneMaterial_1.gUvMove.data[1].z * SceneFrame_1.gFrameTime.x;
            _2239 = sin(_2272);
            _2240 = cos(_2272);
        }
        else
        {
            _2239 = 0.0;
            _2240 = 1.0;
        }
        bool _2277 = (SceneMaterial_1.gUvMode.y & 1) != 0;
        bool _2241;
        if (_2277)
        {
            if (_2266)
            {
                _2241 = _2268;
            }
            else
            {
                _2241 = false;
            }
            _2241 = !_2241;
        }
        else
        {
            _2241 = false;
        }
        vec2 _2242;
        if (_2241)
        {
            vec2 _2290 = SceneMaterial_1.gUvMove.data[1].xy * SceneFrame_1.gFrameTime.x;
            _2242 = _2290 - trunc(_2290);
        }
        else
        {
            _2242 = vec2(0.0);
        }
        bool _2295 = (SceneMaterial_1.gUvMode.y & 8) != 0;
        if (_2295)
        {
            float _2297 = SceneFrame_1.gFrameTime.x * 4.5;
            _2239 = sin(_2297);
            _2240 = cos(_2297);
        }
        int _2301 = SceneMaterial_1.gUvMode.y >> 8;
        if (_2266)
        {
            if (_2277)
            {
                _2238 += _2242;
            }
            else
            {
                if (_2268)
                {
                    vec2 _2314 = _2238 - SceneMaterial_1.gUvParams.data[1].xy;
                    float _2315 = _2314.y;
                    float _2318 = _2314.x;
                    _2238 = vec2(((_2315 * _2239) + (_2240 * _2318)) + SceneMaterial_1.gUvParams.data[1].x, ((_2315 * _2240) - (_2239 * _2318)) + SceneMaterial_1.gUvParams.data[1].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.y & 4) != 0)
                    {
                        vec2 _2416;
                        do
                        {
                            vec3 _2417 = inPos;
                            bool _2424 = _2301 == 3;
                            if (_2424)
                            {
                                _2417 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2430 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2435 = _2430.z;
                                _2417 = vec3(-_2430.x, -_2430.y, _2435);
                                if (abs(_2435) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _3835 = _2417;
                                    _3835.z = 0.001000000047497451305389404296875;
                                    _2417 = _3835;
                                }
                                else
                                {
                                    if (_2417.z > 1.0)
                                    {
                                        vec3 _3833 = _2417;
                                        _3833.z = 1.0;
                                        _2417 = _3833;
                                    }
                                    else
                                    {
                                        if (_2417.z < (-1.0))
                                        {
                                            vec3 _3831 = _2417;
                                            _3831.z = -1.0;
                                            _2417 = _3831;
                                        }
                                    }
                                }
                                vec3 _2457 = _2417;
                                _2457.x = clamp(_2457.x, -1.0, 1.0);
                                _2417 = _2457;
                            }
                            if (_2301 == 0)
                            {
                                if (_2417.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _3839 = _2417;
                                    _3839.z = 9.9999997473787516355514526367188e-06;
                                    _2417 = _3839;
                                }
                                float _2495 = abs(_2417.z);
                                _2416 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _2417.x) * 0.5) / _2495) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _2417.y) * 0.5) / _2495) + 0.5);
                                break;
                            }
                            bool _2512 = _2301 == 1;
                            bool _2418;
                            if (_2512)
                            {
                                _2418 = true;
                            }
                            else
                            {
                                _2418 = _2301 == 2;
                            }
                            if (_2418)
                            {
                                float _2419;
                                if (_2512)
                                {
                                    _2419 = acos(_2417.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2419 = 1.0 - (_2417.z * 0.5);
                                }
                                float _2532 = acos(_2417.x);
                                float _2420;
                                if (_2417.y < 0.0)
                                {
                                    _2420 = 6.28318500518798828125 - _2532;
                                }
                                else
                                {
                                    _2420 = _2532;
                                }
                                _2416 = vec2(_2420 * 0.15915493667125701904296875, _2419);
                                break;
                            }
                            if (_2424)
                            {
                                _2416 = vec2((_2417.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2417.z * 0.25));
                                break;
                            }
                            _2416 = _2238;
                            break;
                        } while(false);
                        _2238 = _2416;
                    }
                }
            }
            _2237 = _2238;
            break;
        }
        if (_2277)
        {
            _2238 += _2242;
        }
        if (_2268)
        {
            vec2 _2348 = _2238 - SceneMaterial_1.gUvParams.data[1].xy;
            float _2349 = _2348.y;
            float _2352 = _2348.x;
            _2238 = vec2(((_2349 * _2239) + (_2240 * _2352)) + SceneMaterial_1.gUvParams.data[1].x, ((_2349 * _2240) - (_2239 * _2352)) + SceneMaterial_1.gUvParams.data[1].y);
        }
        bool _2368 = (SceneMaterial_1.gUvMode.y & 4) != 0;
        if (_2368)
        {
            vec2 _2559;
            do
            {
                vec3 _2560 = inPos;
                bool _2567 = _2301 == 3;
                if (_2567)
                {
                    _2560 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2573 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2578 = _2573.z;
                    _2560 = vec3(-_2573.x, -_2573.y, _2578);
                    if (abs(_2578) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3845 = _2560;
                        _3845.z = 9.9999997473787516355514526367188e-06;
                        _2560 = _3845;
                    }
                    else
                    {
                        if (_2560.z > 1.0)
                        {
                            vec3 _3843 = _2560;
                            _3843.z = 1.0;
                            _2560 = _3843;
                        }
                        else
                        {
                            if (_2560.z < (-1.0))
                            {
                                vec3 _3841 = _2560;
                                _3841.z = -1.0;
                                _2560 = _3841;
                            }
                        }
                    }
                    vec3 _2600 = _2560;
                    _2600.x = clamp(_2600.x, -1.0, 1.0);
                    _2560 = _2600;
                }
                if (_2301 == 0)
                {
                    if (_2560.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3849 = _2560;
                        _3849.z = 9.9999997473787516355514526367188e-06;
                        _2560 = _3849;
                    }
                    float _2638 = abs(_2560.z);
                    _2559 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _2560.x) * 0.5) / _2638) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _2560.y) * 0.5) / _2638) + 0.5);
                    break;
                }
                bool _2655 = _2301 == 1;
                bool _2561;
                if (_2655)
                {
                    _2561 = true;
                }
                else
                {
                    _2561 = _2301 == 2;
                }
                if (_2561)
                {
                    float _2562;
                    if (_2655)
                    {
                        _2562 = acos(_2560.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2562 = 1.0 - (_2560.z * 0.5);
                    }
                    float _2675 = acos(_2560.x);
                    float _2563;
                    if (_2560.y < 0.0)
                    {
                        _2563 = 6.28318500518798828125 - _2675;
                    }
                    else
                    {
                        _2563 = _2675;
                    }
                    _2559 = vec2(_2563 * 0.15915493667125701904296875, _2562);
                    break;
                }
                if (_2567)
                {
                    _2559 = vec2((_2560.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2560.z * 0.25));
                    break;
                }
                _2559 = _2238;
                break;
            } while(false);
            _2238 = _2559;
        }
        if (_2295)
        {
            float _2380 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2387 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _2243;
            if (_2368)
            {
                _2243 = 0.00124999997206032276153564453125;
            }
            else
            {
                _2243 = 0.00999999977648258209228515625;
            }
            vec2 _3851 = _2238;
            _3851.y = _3851.y + (((_2387 * _2240) - (_2380 * _2239)) * _2243);
            _3851.x = _3851.x + (((_2380 * _2240) + (_2387 * _2239)) * _2243);
            _2238 = _3851;
        }
        _2237 = _2238;
        break;
    } while(false);
    vec2 _2701;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _2701 = _2237;
    }
    else
    {
        _2701 = vec2(0.0);
    }
    _3774 = _2701;
    vec2 _2713;
    do
    {
        vec2 _2714 = inUv2;
        if (SceneMaterial_1.gUvMode.z == 0)
        {
            _2713 = _2714;
            break;
        }
        bool _2742 = (SceneMaterial_1.gUvMode.z & 16) != 0;
        bool _2744 = (SceneMaterial_1.gUvMode.z & 2) != 0;
        float _2715;
        float _2716;
        if (_2744)
        {
            float _2748 = SceneMaterial_1.gUvMove.data[2].z * SceneFrame_1.gFrameTime.x;
            _2715 = sin(_2748);
            _2716 = cos(_2748);
        }
        else
        {
            _2715 = 0.0;
            _2716 = 1.0;
        }
        bool _2753 = (SceneMaterial_1.gUvMode.z & 1) != 0;
        bool _2717;
        if (_2753)
        {
            if (_2742)
            {
                _2717 = _2744;
            }
            else
            {
                _2717 = false;
            }
            _2717 = !_2717;
        }
        else
        {
            _2717 = false;
        }
        vec2 _2718;
        if (_2717)
        {
            vec2 _2766 = SceneMaterial_1.gUvMove.data[2].xy * SceneFrame_1.gFrameTime.x;
            _2718 = _2766 - trunc(_2766);
        }
        else
        {
            _2718 = vec2(0.0);
        }
        bool _2771 = (SceneMaterial_1.gUvMode.z & 8) != 0;
        if (_2771)
        {
            float _2773 = SceneFrame_1.gFrameTime.x * 4.5;
            _2715 = sin(_2773);
            _2716 = cos(_2773);
        }
        int _2777 = SceneMaterial_1.gUvMode.z >> 8;
        if (_2742)
        {
            if (_2753)
            {
                _2714 += _2718;
            }
            else
            {
                if (_2744)
                {
                    vec2 _2790 = _2714 - SceneMaterial_1.gUvParams.data[2].xy;
                    float _2791 = _2790.y;
                    float _2794 = _2790.x;
                    _2714 = vec2(((_2791 * _2715) + (_2716 * _2794)) + SceneMaterial_1.gUvParams.data[2].x, ((_2791 * _2716) - (_2715 * _2794)) + SceneMaterial_1.gUvParams.data[2].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.z & 4) != 0)
                    {
                        vec2 _2892;
                        do
                        {
                            vec3 _2893 = inPos;
                            bool _2900 = _2777 == 3;
                            if (_2900)
                            {
                                _2893 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2906 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2911 = _2906.z;
                                _2893 = vec3(-_2906.x, -_2906.y, _2911);
                                if (abs(_2911) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _3861 = _2893;
                                    _3861.z = 0.001000000047497451305389404296875;
                                    _2893 = _3861;
                                }
                                else
                                {
                                    if (_2893.z > 1.0)
                                    {
                                        vec3 _3859 = _2893;
                                        _3859.z = 1.0;
                                        _2893 = _3859;
                                    }
                                    else
                                    {
                                        if (_2893.z < (-1.0))
                                        {
                                            vec3 _3857 = _2893;
                                            _3857.z = -1.0;
                                            _2893 = _3857;
                                        }
                                    }
                                }
                                vec3 _2933 = _2893;
                                _2933.x = clamp(_2933.x, -1.0, 1.0);
                                _2893 = _2933;
                            }
                            if (_2777 == 0)
                            {
                                if (_2893.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _3865 = _2893;
                                    _3865.z = 9.9999997473787516355514526367188e-06;
                                    _2893 = _3865;
                                }
                                float _2971 = abs(_2893.z);
                                _2892 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _2893.x) * 0.5) / _2971) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _2893.y) * 0.5) / _2971) + 0.5);
                                break;
                            }
                            bool _2988 = _2777 == 1;
                            bool _2894;
                            if (_2988)
                            {
                                _2894 = true;
                            }
                            else
                            {
                                _2894 = _2777 == 2;
                            }
                            if (_2894)
                            {
                                float _2895;
                                if (_2988)
                                {
                                    _2895 = acos(_2893.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2895 = 1.0 - (_2893.z * 0.5);
                                }
                                float _3008 = acos(_2893.x);
                                float _2896;
                                if (_2893.y < 0.0)
                                {
                                    _2896 = 6.28318500518798828125 - _3008;
                                }
                                else
                                {
                                    _2896 = _3008;
                                }
                                _2892 = vec2(_2896 * 0.15915493667125701904296875, _2895);
                                break;
                            }
                            if (_2900)
                            {
                                _2892 = vec2((_2893.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2893.z * 0.25));
                                break;
                            }
                            _2892 = _2714;
                            break;
                        } while(false);
                        _2714 = _2892;
                    }
                }
            }
            _2713 = _2714;
            break;
        }
        if (_2753)
        {
            _2714 += _2718;
        }
        if (_2744)
        {
            vec2 _2824 = _2714 - SceneMaterial_1.gUvParams.data[2].xy;
            float _2825 = _2824.y;
            float _2828 = _2824.x;
            _2714 = vec2(((_2825 * _2715) + (_2716 * _2828)) + SceneMaterial_1.gUvParams.data[2].x, ((_2825 * _2716) - (_2715 * _2828)) + SceneMaterial_1.gUvParams.data[2].y);
        }
        bool _2844 = (SceneMaterial_1.gUvMode.z & 4) != 0;
        if (_2844)
        {
            vec2 _3035;
            do
            {
                vec3 _3036 = inPos;
                bool _3043 = _2777 == 3;
                if (_3043)
                {
                    _3036 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _3049 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _3054 = _3049.z;
                    _3036 = vec3(-_3049.x, -_3049.y, _3054);
                    if (abs(_3054) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3871 = _3036;
                        _3871.z = 9.9999997473787516355514526367188e-06;
                        _3036 = _3871;
                    }
                    else
                    {
                        if (_3036.z > 1.0)
                        {
                            vec3 _3869 = _3036;
                            _3869.z = 1.0;
                            _3036 = _3869;
                        }
                        else
                        {
                            if (_3036.z < (-1.0))
                            {
                                vec3 _3867 = _3036;
                                _3867.z = -1.0;
                                _3036 = _3867;
                            }
                        }
                    }
                    vec3 _3076 = _3036;
                    _3076.x = clamp(_3076.x, -1.0, 1.0);
                    _3036 = _3076;
                }
                if (_2777 == 0)
                {
                    if (_3036.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3875 = _3036;
                        _3875.z = 9.9999997473787516355514526367188e-06;
                        _3036 = _3875;
                    }
                    float _3114 = abs(_3036.z);
                    _3035 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _3036.x) * 0.5) / _3114) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _3036.y) * 0.5) / _3114) + 0.5);
                    break;
                }
                bool _3131 = _2777 == 1;
                bool _3037;
                if (_3131)
                {
                    _3037 = true;
                }
                else
                {
                    _3037 = _2777 == 2;
                }
                if (_3037)
                {
                    float _3038;
                    if (_3131)
                    {
                        _3038 = acos(_3036.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _3038 = 1.0 - (_3036.z * 0.5);
                    }
                    float _3151 = acos(_3036.x);
                    float _3039;
                    if (_3036.y < 0.0)
                    {
                        _3039 = 6.28318500518798828125 - _3151;
                    }
                    else
                    {
                        _3039 = _3151;
                    }
                    _3035 = vec2(_3039 * 0.15915493667125701904296875, _3038);
                    break;
                }
                if (_3043)
                {
                    _3035 = vec2((_3036.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3036.z * 0.25));
                    break;
                }
                _3035 = _2714;
                break;
            } while(false);
            _2714 = _3035;
        }
        if (_2771)
        {
            float _2856 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2863 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _2719;
            if (_2844)
            {
                _2719 = 0.00124999997206032276153564453125;
            }
            else
            {
                _2719 = 0.00999999977648258209228515625;
            }
            vec2 _3877 = _2714;
            _3877.y = _3877.y + (((_2863 * _2716) - (_2856 * _2715)) * _2719);
            _3877.x = _3877.x + (((_2856 * _2716) + (_2863 * _2715)) * _2719);
            _2714 = _3877;
        }
        _2713 = _2714;
        break;
    } while(false);
    vec2 _3177;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _3177 = _2713;
    }
    else
    {
        _3177 = vec2(0.0);
    }
    _3775 = _3177;
    vec2 _3189;
    do
    {
        vec2 _3190 = inUv3;
        if (SceneMaterial_1.gUvMode.w == 0)
        {
            _3189 = _3190;
            break;
        }
        bool _3218 = (SceneMaterial_1.gUvMode.w & 16) != 0;
        bool _3220 = (SceneMaterial_1.gUvMode.w & 2) != 0;
        float _3191;
        float _3192;
        if (_3220)
        {
            float _3224 = SceneMaterial_1.gUvMove.data[3].z * SceneFrame_1.gFrameTime.x;
            _3191 = sin(_3224);
            _3192 = cos(_3224);
        }
        else
        {
            _3191 = 0.0;
            _3192 = 1.0;
        }
        bool _3229 = (SceneMaterial_1.gUvMode.w & 1) != 0;
        bool _3193;
        if (_3229)
        {
            if (_3218)
            {
                _3193 = _3220;
            }
            else
            {
                _3193 = false;
            }
            _3193 = !_3193;
        }
        else
        {
            _3193 = false;
        }
        vec2 _3194;
        if (_3193)
        {
            vec2 _3242 = SceneMaterial_1.gUvMove.data[3].xy * SceneFrame_1.gFrameTime.x;
            _3194 = _3242 - trunc(_3242);
        }
        else
        {
            _3194 = vec2(0.0);
        }
        bool _3247 = (SceneMaterial_1.gUvMode.w & 8) != 0;
        if (_3247)
        {
            float _3249 = SceneFrame_1.gFrameTime.x * 4.5;
            _3191 = sin(_3249);
            _3192 = cos(_3249);
        }
        int _3253 = SceneMaterial_1.gUvMode.w >> 8;
        if (_3218)
        {
            if (_3229)
            {
                _3190 += _3194;
            }
            else
            {
                if (_3220)
                {
                    vec2 _3266 = _3190 - SceneMaterial_1.gUvParams.data[3].xy;
                    float _3267 = _3266.y;
                    float _3270 = _3266.x;
                    _3190 = vec2(((_3267 * _3191) + (_3192 * _3270)) + SceneMaterial_1.gUvParams.data[3].x, ((_3267 * _3192) - (_3191 * _3270)) + SceneMaterial_1.gUvParams.data[3].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.w & 4) != 0)
                    {
                        vec2 _3368;
                        do
                        {
                            vec3 _3369 = inPos;
                            bool _3376 = _3253 == 3;
                            if (_3376)
                            {
                                _3369 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _3382 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _3387 = _3382.z;
                                _3369 = vec3(-_3382.x, -_3382.y, _3387);
                                if (abs(_3387) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _3887 = _3369;
                                    _3887.z = 0.001000000047497451305389404296875;
                                    _3369 = _3887;
                                }
                                else
                                {
                                    if (_3369.z > 1.0)
                                    {
                                        vec3 _3885 = _3369;
                                        _3885.z = 1.0;
                                        _3369 = _3885;
                                    }
                                    else
                                    {
                                        if (_3369.z < (-1.0))
                                        {
                                            vec3 _3883 = _3369;
                                            _3883.z = -1.0;
                                            _3369 = _3883;
                                        }
                                    }
                                }
                                vec3 _3409 = _3369;
                                _3409.x = clamp(_3409.x, -1.0, 1.0);
                                _3369 = _3409;
                            }
                            if (_3253 == 0)
                            {
                                if (_3369.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _3891 = _3369;
                                    _3891.z = 9.9999997473787516355514526367188e-06;
                                    _3369 = _3891;
                                }
                                float _3447 = abs(_3369.z);
                                _3368 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _3369.x) * 0.5) / _3447) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _3369.y) * 0.5) / _3447) + 0.5);
                                break;
                            }
                            bool _3464 = _3253 == 1;
                            bool _3370;
                            if (_3464)
                            {
                                _3370 = true;
                            }
                            else
                            {
                                _3370 = _3253 == 2;
                            }
                            if (_3370)
                            {
                                float _3371;
                                if (_3464)
                                {
                                    _3371 = acos(_3369.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _3371 = 1.0 - (_3369.z * 0.5);
                                }
                                float _3484 = acos(_3369.x);
                                float _3372;
                                if (_3369.y < 0.0)
                                {
                                    _3372 = 6.28318500518798828125 - _3484;
                                }
                                else
                                {
                                    _3372 = _3484;
                                }
                                _3368 = vec2(_3372 * 0.15915493667125701904296875, _3371);
                                break;
                            }
                            if (_3376)
                            {
                                _3368 = vec2((_3369.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3369.z * 0.25));
                                break;
                            }
                            _3368 = _3190;
                            break;
                        } while(false);
                        _3190 = _3368;
                    }
                }
            }
            _3189 = _3190;
            break;
        }
        if (_3229)
        {
            _3190 += _3194;
        }
        if (_3220)
        {
            vec2 _3300 = _3190 - SceneMaterial_1.gUvParams.data[3].xy;
            float _3301 = _3300.y;
            float _3304 = _3300.x;
            _3190 = vec2(((_3301 * _3191) + (_3192 * _3304)) + SceneMaterial_1.gUvParams.data[3].x, ((_3301 * _3192) - (_3191 * _3304)) + SceneMaterial_1.gUvParams.data[3].y);
        }
        bool _3320 = (SceneMaterial_1.gUvMode.w & 4) != 0;
        if (_3320)
        {
            vec2 _3511;
            do
            {
                vec3 _3512 = inPos;
                bool _3519 = _3253 == 3;
                if (_3519)
                {
                    _3512 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _3525 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _3530 = _3525.z;
                    _3512 = vec3(-_3525.x, -_3525.y, _3530);
                    if (abs(_3530) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3897 = _3512;
                        _3897.z = 9.9999997473787516355514526367188e-06;
                        _3512 = _3897;
                    }
                    else
                    {
                        if (_3512.z > 1.0)
                        {
                            vec3 _3895 = _3512;
                            _3895.z = 1.0;
                            _3512 = _3895;
                        }
                        else
                        {
                            if (_3512.z < (-1.0))
                            {
                                vec3 _3893 = _3512;
                                _3893.z = -1.0;
                                _3512 = _3893;
                            }
                        }
                    }
                    vec3 _3552 = _3512;
                    _3552.x = clamp(_3552.x, -1.0, 1.0);
                    _3512 = _3552;
                }
                if (_3253 == 0)
                {
                    if (_3512.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3901 = _3512;
                        _3901.z = 9.9999997473787516355514526367188e-06;
                        _3512 = _3901;
                    }
                    float _3590 = abs(_3512.z);
                    _3511 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _3512.x) * 0.5) / _3590) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _3512.y) * 0.5) / _3590) + 0.5);
                    break;
                }
                bool _3607 = _3253 == 1;
                bool _3513;
                if (_3607)
                {
                    _3513 = true;
                }
                else
                {
                    _3513 = _3253 == 2;
                }
                if (_3513)
                {
                    float _3514;
                    if (_3607)
                    {
                        _3514 = acos(_3512.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _3514 = 1.0 - (_3512.z * 0.5);
                    }
                    float _3627 = acos(_3512.x);
                    float _3515;
                    if (_3512.y < 0.0)
                    {
                        _3515 = 6.28318500518798828125 - _3627;
                    }
                    else
                    {
                        _3515 = _3627;
                    }
                    _3511 = vec2(_3515 * 0.15915493667125701904296875, _3514);
                    break;
                }
                if (_3519)
                {
                    _3511 = vec2((_3512.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3512.z * 0.25));
                    break;
                }
                _3511 = _3190;
                break;
            } while(false);
            _3190 = _3511;
        }
        if (_3247)
        {
            float _3332 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _3339 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _3195;
            if (_3320)
            {
                _3195 = 0.00124999997206032276153564453125;
            }
            else
            {
                _3195 = 0.00999999977648258209228515625;
            }
            vec2 _3903 = _3190;
            _3903.y = _3903.y + (((_3339 * _3192) - (_3332 * _3191)) * _3195);
            _3903.x = _3903.x + (((_3332 * _3192) + (_3339 * _3191)) * _3195);
            _3190 = _3903;
        }
        _3189 = _3190;
        break;
    } while(false);
    vec2 _3653;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _3653 = _3189;
    }
    else
    {
        _3653 = vec2(0.0);
    }
    gl_Position = _3770;
    vDiffuse = _3771;
    vSpecular = _3772;
    vUv0 = _3773;
    vUv1 = _3774;
    vUv2 = _3775;
    vUv3 = _3653;
    vFog = _3777;
    gl_PointSize = 1.0;
}

