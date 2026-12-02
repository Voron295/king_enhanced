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
    vec4 _3809;
    vec4 _3810;
    vec4 _3811;
    vec2 _3812;
    vec2 _3813;
    vec2 _3814;
    float _3816;
    do
    {
        vec2 _3845 = vec2(0.0);
        vec2 _3846 = vec2(0.0);
        vec2 _3847 = vec2(0.0);
        float _3849 = 1.0;
        vec4 _1240 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
        vec4 _1245 = _1240 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
        vec4 _3842 = vec4(_1245.x, _1245.y * rhi.flipY, (2.0 * _1245.z) - _1245.w, _1245.w);
        if ((SceneObject_1.gObjectFlags.w & 1) != 0)
        {
            _3849 = clamp((SceneEnvironment_1.gFogRange.y - abs(_1240.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        vec4 _3843;
        vec4 _3844;
        if (SceneMaterial_1.gMatFlags.x == 0)
        {
            _3843 = vec4(1.0);
            _3844 = vec4(0.0);
            if (SceneEnvironment_1.gCabDimming.x != 0.0)
            {
                vec4 _1274 = _3843;
                vec3 _1279 = _1274.xyz * (1.0 - SceneEnvironment_1.gCabDimming.x);
                vec4 _3919 = _1274;
                _3919.x = _1279.x;
                _3919.y = _1279.y;
                _3919.z = _1279.z;
                _3843 = _3919;
            }
            _3809 = _3842;
            _3810 = _3843;
            _3811 = _3844;
            _3812 = _3845;
            _3813 = _3846;
            _3814 = _3847;
            _3816 = _3849;
            break;
        }
        vec3 _1215;
        if (SceneObject_1.gObjectFlags.y != 0)
        {
            _1215 = ((vec4(inNormal, 0.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        }
        else
        {
            _1215 = vec3(0.0);
        }
        vec4 _1715;
        do
        {
            if (SceneMaterial_1.gMatSources.x == 1)
            {
                _1715 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.x == 2)
            {
                _1715 = vec4(0.0);
                break;
            }
            _1715 = SceneMaterial_1.gMatDiffuse;
            break;
        } while(false);
        vec4 _1728;
        do
        {
            if (SceneMaterial_1.gMatSources.y == 1)
            {
                _1728 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.y == 2)
            {
                _1728 = vec4(0.0);
                break;
            }
            _1728 = SceneMaterial_1.gMatAmbient;
            break;
        } while(false);
        vec4 _1741;
        do
        {
            if (SceneMaterial_1.gMatSources.z == 1)
            {
                _1741 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.z == 2)
            {
                _1741 = vec4(0.0);
                break;
            }
            _1741 = SceneMaterial_1.gMatEmissive;
            break;
        } while(false);
        vec4 _1754;
        do
        {
            if (SceneMaterial_1.gMatSources.w == 1)
            {
                _1754 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.w == 2)
            {
                _1754 = vec4(0.0);
                break;
            }
            _1754 = SceneMaterial_1.gMatSpecular;
            break;
        } while(false);
        int _1219 = 0;
        vec3 _1216 = SceneEnvironment_1.gAmbient.xyz;
        vec3 _1217 = vec3(0.0);
        vec3 _1218 = vec3(0.0);
        vec3 _1339 = _1240.xyz;
        float _1220;
        bool _1221;
        vec3 _1222;
        float _1223;
        for (;;)
        {
            if (!(_1219 < 8))
            {
                break;
            }
            if (_1219 >= SceneEnvironment_1.gLightCount.x)
            {
                break;
            }
            int _1358 = _1219;
            int _1364 = int(SceneEnvironment_1.gLights.data[_1358].attenuation.w);
            if (_1364 == 3)
            {
                _1222 = -normalize((vec4(SceneEnvironment_1.gLights.data[_1358].direction.xyz, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz);
                _1223 = 1.0;
            }
            else
            {
                vec3 _1374 = (vec4(SceneEnvironment_1.gLights.data[_1358].position.xyz, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz - _1339;
                float _1376 = max(length(_1374), 9.9999999747524270787835121154785e-07);
                vec3 _1378 = _1374 / vec3(_1376);
                if (_1376 > SceneEnvironment_1.gLights.data[_1358].position.w)
                {
                    _1220 = 0.0;
                }
                else
                {
                    _1220 = 1.0 / max((SceneEnvironment_1.gLights.data[_1358].attenuation.x + (SceneEnvironment_1.gLights.data[_1358].attenuation.y * _1376)) + ((SceneEnvironment_1.gLights.data[_1358].attenuation.z * _1376) * _1376), 9.9999999747524270787835121154785e-07);
                }
                if (_1364 == 2)
                {
                    float _1407 = dot(-_1378, normalize((vec4(SceneEnvironment_1.gLights.data[_1358].direction.xyz, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz));
                    if (_1407 <= SceneEnvironment_1.gLights.data[_1358].spot.y)
                    {
                        _1223 = 0.0;
                    }
                    else
                    {
                        if (_1407 < SceneEnvironment_1.gLights.data[_1358].spot.x)
                        {
                            _1223 = _1220 * pow(max((_1407 - SceneEnvironment_1.gLights.data[_1358].spot.y) / max(SceneEnvironment_1.gLights.data[_1358].spot.x - SceneEnvironment_1.gLights.data[_1358].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneEnvironment_1.gLights.data[_1358].direction.w);
                        }
                        else
                        {
                            _1223 = _1220;
                        }
                    }
                }
                else
                {
                    _1223 = _1220;
                }
                _1222 = _1378;
            }
            float _1444 = max(dot(_1215, _1222), 0.0);
            if (_54)
            {
                _1221 = _1444 > 0.0;
            }
            else
            {
                _1221 = false;
            }
            if (_1221)
            {
                _1218 += ((SceneEnvironment_1.gLights.data[_1358].specular.xyz * pow(max(dot(_1215, normalize(_1222 + vec3(0.0, 0.0, -1.0))), 0.0), max(SceneMaterial_1.gMatParams.x, 9.9999997473787516355514526367188e-05))) * _1223);
            }
            _1219++;
            _1216 += (SceneEnvironment_1.gLights.data[_1358].ambient.xyz * _1223);
            _1217 += ((SceneEnvironment_1.gLights.data[_1358].diffuse.xyz * _1444) * _1223);
            continue;
        }
        if (SceneEnvironment_1.gCabDimming.x == 0.0)
        {
            _1221 = SceneEnvironment_1.gCabDimming.y == 0.0;
        }
        else
        {
            _1221 = false;
        }
        if (_1221)
        {
            vec3 _1866 = clamp((_1741.xyz + (_1728.xyz * _1216)) + (_1715.xyz * _1217), vec3(0.0), vec3(1.0));
            vec4 _3930 = _3843;
            _3930.x = _1866.x;
            _3930.y = _1866.y;
            _3930.z = _1866.z;
            _3843 = _3930;
        }
        else
        {
            vec3 _1514 = min(clamp(((_1741.xyz + (_1728.xyz * _1216)) * (1.0 - SceneEnvironment_1.gCabDimming.x)) + (_1715.xyz * _1217), vec3(0.0), vec3(1.0)), vec3(1.0 - SceneEnvironment_1.gCabDimming.y));
            vec4 _3924 = _3843;
            _3924.x = _1514.x;
            _3924.y = _1514.y;
            _3924.z = _1514.z;
            _3843 = _3924;
        }
        vec4 _3936 = _3843;
        _3936.w = _1715.w;
        _3843 = _3936;
        if (fade >= 0)
        {
            _1221 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _1221 = false;
        }
        if (_1221)
        {
            float _1547 = (SceneMaterial_1.gMatParams.z * float(fade)) * 0.0039215688593685626983642578125;
            if (_1547 > 0.9900000095367431640625)
            {
                _1220 = 1.0;
            }
            else
            {
                _1220 = _1547;
            }
            vec4 _3938 = _3843;
            _3938.w = _1220;
            _3843 = _3938;
        }
        vec4 _1557 = vec4(clamp(_1754.xyz * _1218, vec3(0.0), vec3(1.0)), 0.0);
        _3844 = _1557;
        _3809 = _3842;
        _3810 = _3843;
        _3811 = _1557;
        _3812 = _3845;
        _3813 = _3846;
        _3814 = _3847;
        _3816 = _3849;
        break;
    } while(false);
    vec4 _3893 = _3809;
    vec4 _3894 = _3810;
    vec4 _3895 = _3811;
    vec2 _3896 = _3812;
    vec2 _3897 = _3813;
    vec2 _3898 = _3814;
    float _3900 = _3816;
    vec2 _1884;
    do
    {
        vec2 _1885 = inUv0;
        if (SceneMaterial_1.gUvMode.x == 0)
        {
            _1884 = _1885;
            break;
        }
        bool _1913 = (SceneMaterial_1.gUvMode.x & 16) != 0;
        bool _1915 = (SceneMaterial_1.gUvMode.x & 2) != 0;
        float _1886;
        float _1887;
        if (_1915)
        {
            float _1919 = SceneMaterial_1.gUvMove.data[0].z * SceneFrame_1.gFrameTime.x;
            _1886 = sin(_1919);
            _1887 = cos(_1919);
        }
        else
        {
            _1886 = 0.0;
            _1887 = 1.0;
        }
        bool _1924 = (SceneMaterial_1.gUvMode.x & 1) != 0;
        bool _1888;
        if (_1924)
        {
            if (_1913)
            {
                _1888 = _1915;
            }
            else
            {
                _1888 = false;
            }
            _1888 = !_1888;
        }
        else
        {
            _1888 = false;
        }
        vec2 _1889;
        if (_1888)
        {
            vec2 _1937 = SceneMaterial_1.gUvMove.data[0].xy * SceneFrame_1.gFrameTime.x;
            _1889 = _1937 - trunc(_1937);
        }
        else
        {
            _1889 = vec2(0.0);
        }
        bool _1942 = (SceneMaterial_1.gUvMode.x & 8) != 0;
        if (_1942)
        {
            float _1944 = SceneFrame_1.gFrameTime.x * 4.5;
            _1886 = sin(_1944);
            _1887 = cos(_1944);
        }
        int _1948 = SceneMaterial_1.gUvMode.x >> 8;
        if (_1913)
        {
            if (_1924)
            {
                _1885 += _1889;
            }
            else
            {
                if (_1915)
                {
                    vec2 _1961 = _1885 - SceneMaterial_1.gUvParams.data[0].xy;
                    float _1962 = _1961.y;
                    float _1965 = _1961.x;
                    _1885 = vec2(((_1962 * _1886) + (_1887 * _1965)) + SceneMaterial_1.gUvParams.data[0].x, ((_1962 * _1887) - (_1886 * _1965)) + SceneMaterial_1.gUvParams.data[0].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.x & 4) != 0)
                    {
                        vec2 _2063;
                        do
                        {
                            vec3 _2064 = inPos;
                            bool _2071 = _1948 == 3;
                            if (_2071)
                            {
                                _2064 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2077 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2082 = _2077.z;
                                _2064 = vec3(-_2077.x, -_2077.y, _2082);
                                if (abs(_2082) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _3944 = _2064;
                                    _3944.z = 0.001000000047497451305389404296875;
                                    _2064 = _3944;
                                }
                                else
                                {
                                    if (_2064.z > 1.0)
                                    {
                                        vec3 _3942 = _2064;
                                        _3942.z = 1.0;
                                        _2064 = _3942;
                                    }
                                    else
                                    {
                                        if (_2064.z < (-1.0))
                                        {
                                            vec3 _3940 = _2064;
                                            _3940.z = -1.0;
                                            _2064 = _3940;
                                        }
                                    }
                                }
                                vec3 _2104 = _2064;
                                _2104.x = clamp(_2104.x, -1.0, 1.0);
                                _2064 = _2104;
                            }
                            if (_1948 == 0)
                            {
                                if (_2064.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _3948 = _2064;
                                    _3948.z = 9.9999997473787516355514526367188e-06;
                                    _2064 = _3948;
                                }
                                float _2142 = abs(_2064.z);
                                _2063 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _2064.x) * 0.5) / _2142) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _2064.y) * 0.5) / _2142) + 0.5);
                                break;
                            }
                            bool _2159 = _1948 == 1;
                            bool _2065;
                            if (_2159)
                            {
                                _2065 = true;
                            }
                            else
                            {
                                _2065 = _1948 == 2;
                            }
                            if (_2065)
                            {
                                float _2066;
                                if (_2159)
                                {
                                    _2066 = acos(_2064.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2066 = 1.0 - (_2064.z * 0.5);
                                }
                                float _2179 = acos(_2064.x);
                                float _2067;
                                if (_2064.y < 0.0)
                                {
                                    _2067 = 6.28318500518798828125 - _2179;
                                }
                                else
                                {
                                    _2067 = _2179;
                                }
                                _2063 = vec2(_2067 * 0.15915493667125701904296875, _2066);
                                break;
                            }
                            if (_2071)
                            {
                                _2063 = vec2((_2064.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2064.z * 0.25));
                                break;
                            }
                            _2063 = _1885;
                            break;
                        } while(false);
                        _1885 = _2063;
                    }
                }
            }
            _1884 = _1885;
            break;
        }
        if (_1924)
        {
            _1885 += _1889;
        }
        if (_1915)
        {
            vec2 _1995 = _1885 - SceneMaterial_1.gUvParams.data[0].xy;
            float _1996 = _1995.y;
            float _1999 = _1995.x;
            _1885 = vec2(((_1996 * _1886) + (_1887 * _1999)) + SceneMaterial_1.gUvParams.data[0].x, ((_1996 * _1887) - (_1886 * _1999)) + SceneMaterial_1.gUvParams.data[0].y);
        }
        bool _2015 = (SceneMaterial_1.gUvMode.x & 4) != 0;
        if (_2015)
        {
            vec2 _2206;
            do
            {
                vec3 _2207 = inPos;
                bool _2214 = _1948 == 3;
                if (_2214)
                {
                    _2207 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2220 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2225 = _2220.z;
                    _2207 = vec3(-_2220.x, -_2220.y, _2225);
                    if (abs(_2225) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3954 = _2207;
                        _3954.z = 9.9999997473787516355514526367188e-06;
                        _2207 = _3954;
                    }
                    else
                    {
                        if (_2207.z > 1.0)
                        {
                            vec3 _3952 = _2207;
                            _3952.z = 1.0;
                            _2207 = _3952;
                        }
                        else
                        {
                            if (_2207.z < (-1.0))
                            {
                                vec3 _3950 = _2207;
                                _3950.z = -1.0;
                                _2207 = _3950;
                            }
                        }
                    }
                    vec3 _2247 = _2207;
                    _2247.x = clamp(_2247.x, -1.0, 1.0);
                    _2207 = _2247;
                }
                if (_1948 == 0)
                {
                    if (_2207.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3958 = _2207;
                        _3958.z = 9.9999997473787516355514526367188e-06;
                        _2207 = _3958;
                    }
                    float _2285 = abs(_2207.z);
                    _2206 = vec2((((SceneMaterial_1.gUvParams.data[0].z * _2207.x) * 0.5) / _2285) + 0.5, (((SceneMaterial_1.gUvParams.data[0].w * _2207.y) * 0.5) / _2285) + 0.5);
                    break;
                }
                bool _2302 = _1948 == 1;
                bool _2208;
                if (_2302)
                {
                    _2208 = true;
                }
                else
                {
                    _2208 = _1948 == 2;
                }
                if (_2208)
                {
                    float _2209;
                    if (_2302)
                    {
                        _2209 = acos(_2207.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2209 = 1.0 - (_2207.z * 0.5);
                    }
                    float _2322 = acos(_2207.x);
                    float _2210;
                    if (_2207.y < 0.0)
                    {
                        _2210 = 6.28318500518798828125 - _2322;
                    }
                    else
                    {
                        _2210 = _2322;
                    }
                    _2206 = vec2(_2210 * 0.15915493667125701904296875, _2209);
                    break;
                }
                if (_2214)
                {
                    _2206 = vec2((_2207.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2207.z * 0.25));
                    break;
                }
                _2206 = _1885;
                break;
            } while(false);
            _1885 = _2206;
        }
        if (_1942)
        {
            float _2027 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2034 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _1890;
            if (_2015)
            {
                _1890 = 0.00124999997206032276153564453125;
            }
            else
            {
                _1890 = 0.00999999977648258209228515625;
            }
            vec2 _3960 = _1885;
            _3960.y = _3960.y + (((_2034 * _1887) - (_2027 * _1886)) * _1890);
            _3960.x = _3960.x + (((_2027 * _1887) + (_2034 * _1886)) * _1890);
            _1885 = _3960;
        }
        _1884 = _1885;
        break;
    } while(false);
    vec2 _2348;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _2348 = _1884;
    }
    else
    {
        _2348 = vec2(0.0);
    }
    _3896 = _2348;
    vec2 _2360;
    do
    {
        vec2 _2361 = inUv1;
        if (SceneMaterial_1.gUvMode.y == 0)
        {
            _2360 = _2361;
            break;
        }
        bool _2389 = (SceneMaterial_1.gUvMode.y & 16) != 0;
        bool _2391 = (SceneMaterial_1.gUvMode.y & 2) != 0;
        float _2362;
        float _2363;
        if (_2391)
        {
            float _2395 = SceneMaterial_1.gUvMove.data[1].z * SceneFrame_1.gFrameTime.x;
            _2362 = sin(_2395);
            _2363 = cos(_2395);
        }
        else
        {
            _2362 = 0.0;
            _2363 = 1.0;
        }
        bool _2400 = (SceneMaterial_1.gUvMode.y & 1) != 0;
        bool _2364;
        if (_2400)
        {
            if (_2389)
            {
                _2364 = _2391;
            }
            else
            {
                _2364 = false;
            }
            _2364 = !_2364;
        }
        else
        {
            _2364 = false;
        }
        vec2 _2365;
        if (_2364)
        {
            vec2 _2413 = SceneMaterial_1.gUvMove.data[1].xy * SceneFrame_1.gFrameTime.x;
            _2365 = _2413 - trunc(_2413);
        }
        else
        {
            _2365 = vec2(0.0);
        }
        bool _2418 = (SceneMaterial_1.gUvMode.y & 8) != 0;
        if (_2418)
        {
            float _2420 = SceneFrame_1.gFrameTime.x * 4.5;
            _2362 = sin(_2420);
            _2363 = cos(_2420);
        }
        int _2424 = SceneMaterial_1.gUvMode.y >> 8;
        if (_2389)
        {
            if (_2400)
            {
                _2361 += _2365;
            }
            else
            {
                if (_2391)
                {
                    vec2 _2437 = _2361 - SceneMaterial_1.gUvParams.data[1].xy;
                    float _2438 = _2437.y;
                    float _2441 = _2437.x;
                    _2361 = vec2(((_2438 * _2362) + (_2363 * _2441)) + SceneMaterial_1.gUvParams.data[1].x, ((_2438 * _2363) - (_2362 * _2441)) + SceneMaterial_1.gUvParams.data[1].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.y & 4) != 0)
                    {
                        vec2 _2539;
                        do
                        {
                            vec3 _2540 = inPos;
                            bool _2547 = _2424 == 3;
                            if (_2547)
                            {
                                _2540 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _2553 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _2558 = _2553.z;
                                _2540 = vec3(-_2553.x, -_2553.y, _2558);
                                if (abs(_2558) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _3970 = _2540;
                                    _3970.z = 0.001000000047497451305389404296875;
                                    _2540 = _3970;
                                }
                                else
                                {
                                    if (_2540.z > 1.0)
                                    {
                                        vec3 _3968 = _2540;
                                        _3968.z = 1.0;
                                        _2540 = _3968;
                                    }
                                    else
                                    {
                                        if (_2540.z < (-1.0))
                                        {
                                            vec3 _3966 = _2540;
                                            _3966.z = -1.0;
                                            _2540 = _3966;
                                        }
                                    }
                                }
                                vec3 _2580 = _2540;
                                _2580.x = clamp(_2580.x, -1.0, 1.0);
                                _2540 = _2580;
                            }
                            if (_2424 == 0)
                            {
                                if (_2540.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _3974 = _2540;
                                    _3974.z = 9.9999997473787516355514526367188e-06;
                                    _2540 = _3974;
                                }
                                float _2618 = abs(_2540.z);
                                _2539 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _2540.x) * 0.5) / _2618) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _2540.y) * 0.5) / _2618) + 0.5);
                                break;
                            }
                            bool _2635 = _2424 == 1;
                            bool _2541;
                            if (_2635)
                            {
                                _2541 = true;
                            }
                            else
                            {
                                _2541 = _2424 == 2;
                            }
                            if (_2541)
                            {
                                float _2542;
                                if (_2635)
                                {
                                    _2542 = acos(_2540.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _2542 = 1.0 - (_2540.z * 0.5);
                                }
                                float _2655 = acos(_2540.x);
                                float _2543;
                                if (_2540.y < 0.0)
                                {
                                    _2543 = 6.28318500518798828125 - _2655;
                                }
                                else
                                {
                                    _2543 = _2655;
                                }
                                _2539 = vec2(_2543 * 0.15915493667125701904296875, _2542);
                                break;
                            }
                            if (_2547)
                            {
                                _2539 = vec2((_2540.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2540.z * 0.25));
                                break;
                            }
                            _2539 = _2361;
                            break;
                        } while(false);
                        _2361 = _2539;
                    }
                }
            }
            _2360 = _2361;
            break;
        }
        if (_2400)
        {
            _2361 += _2365;
        }
        if (_2391)
        {
            vec2 _2471 = _2361 - SceneMaterial_1.gUvParams.data[1].xy;
            float _2472 = _2471.y;
            float _2475 = _2471.x;
            _2361 = vec2(((_2472 * _2362) + (_2363 * _2475)) + SceneMaterial_1.gUvParams.data[1].x, ((_2472 * _2363) - (_2362 * _2475)) + SceneMaterial_1.gUvParams.data[1].y);
        }
        bool _2491 = (SceneMaterial_1.gUvMode.y & 4) != 0;
        if (_2491)
        {
            vec2 _2682;
            do
            {
                vec3 _2683 = inPos;
                bool _2690 = _2424 == 3;
                if (_2690)
                {
                    _2683 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _2696 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _2701 = _2696.z;
                    _2683 = vec3(-_2696.x, -_2696.y, _2701);
                    if (abs(_2701) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3980 = _2683;
                        _3980.z = 9.9999997473787516355514526367188e-06;
                        _2683 = _3980;
                    }
                    else
                    {
                        if (_2683.z > 1.0)
                        {
                            vec3 _3978 = _2683;
                            _3978.z = 1.0;
                            _2683 = _3978;
                        }
                        else
                        {
                            if (_2683.z < (-1.0))
                            {
                                vec3 _3976 = _2683;
                                _3976.z = -1.0;
                                _2683 = _3976;
                            }
                        }
                    }
                    vec3 _2723 = _2683;
                    _2723.x = clamp(_2723.x, -1.0, 1.0);
                    _2683 = _2723;
                }
                if (_2424 == 0)
                {
                    if (_2683.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _3984 = _2683;
                        _3984.z = 9.9999997473787516355514526367188e-06;
                        _2683 = _3984;
                    }
                    float _2761 = abs(_2683.z);
                    _2682 = vec2((((SceneMaterial_1.gUvParams.data[1].z * _2683.x) * 0.5) / _2761) + 0.5, (((SceneMaterial_1.gUvParams.data[1].w * _2683.y) * 0.5) / _2761) + 0.5);
                    break;
                }
                bool _2778 = _2424 == 1;
                bool _2684;
                if (_2778)
                {
                    _2684 = true;
                }
                else
                {
                    _2684 = _2424 == 2;
                }
                if (_2684)
                {
                    float _2685;
                    if (_2778)
                    {
                        _2685 = acos(_2683.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _2685 = 1.0 - (_2683.z * 0.5);
                    }
                    float _2798 = acos(_2683.x);
                    float _2686;
                    if (_2683.y < 0.0)
                    {
                        _2686 = 6.28318500518798828125 - _2798;
                    }
                    else
                    {
                        _2686 = _2798;
                    }
                    _2682 = vec2(_2686 * 0.15915493667125701904296875, _2685);
                    break;
                }
                if (_2690)
                {
                    _2682 = vec2((_2683.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_2683.z * 0.25));
                    break;
                }
                _2682 = _2361;
                break;
            } while(false);
            _2361 = _2682;
        }
        if (_2418)
        {
            float _2503 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2510 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _2366;
            if (_2491)
            {
                _2366 = 0.00124999997206032276153564453125;
            }
            else
            {
                _2366 = 0.00999999977648258209228515625;
            }
            vec2 _3986 = _2361;
            _3986.y = _3986.y + (((_2510 * _2363) - (_2503 * _2362)) * _2366);
            _3986.x = _3986.x + (((_2503 * _2363) + (_2510 * _2362)) * _2366);
            _2361 = _3986;
        }
        _2360 = _2361;
        break;
    } while(false);
    vec2 _2824;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _2824 = _2360;
    }
    else
    {
        _2824 = vec2(0.0);
    }
    _3897 = _2824;
    vec2 _2836;
    do
    {
        vec2 _2837 = inUv2;
        if (SceneMaterial_1.gUvMode.z == 0)
        {
            _2836 = _2837;
            break;
        }
        bool _2865 = (SceneMaterial_1.gUvMode.z & 16) != 0;
        bool _2867 = (SceneMaterial_1.gUvMode.z & 2) != 0;
        float _2838;
        float _2839;
        if (_2867)
        {
            float _2871 = SceneMaterial_1.gUvMove.data[2].z * SceneFrame_1.gFrameTime.x;
            _2838 = sin(_2871);
            _2839 = cos(_2871);
        }
        else
        {
            _2838 = 0.0;
            _2839 = 1.0;
        }
        bool _2876 = (SceneMaterial_1.gUvMode.z & 1) != 0;
        bool _2840;
        if (_2876)
        {
            if (_2865)
            {
                _2840 = _2867;
            }
            else
            {
                _2840 = false;
            }
            _2840 = !_2840;
        }
        else
        {
            _2840 = false;
        }
        vec2 _2841;
        if (_2840)
        {
            vec2 _2889 = SceneMaterial_1.gUvMove.data[2].xy * SceneFrame_1.gFrameTime.x;
            _2841 = _2889 - trunc(_2889);
        }
        else
        {
            _2841 = vec2(0.0);
        }
        bool _2894 = (SceneMaterial_1.gUvMode.z & 8) != 0;
        if (_2894)
        {
            float _2896 = SceneFrame_1.gFrameTime.x * 4.5;
            _2838 = sin(_2896);
            _2839 = cos(_2896);
        }
        int _2900 = SceneMaterial_1.gUvMode.z >> 8;
        if (_2865)
        {
            if (_2876)
            {
                _2837 += _2841;
            }
            else
            {
                if (_2867)
                {
                    vec2 _2913 = _2837 - SceneMaterial_1.gUvParams.data[2].xy;
                    float _2914 = _2913.y;
                    float _2917 = _2913.x;
                    _2837 = vec2(((_2914 * _2838) + (_2839 * _2917)) + SceneMaterial_1.gUvParams.data[2].x, ((_2914 * _2839) - (_2838 * _2917)) + SceneMaterial_1.gUvParams.data[2].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.z & 4) != 0)
                    {
                        vec2 _3015;
                        do
                        {
                            vec3 _3016 = inPos;
                            bool _3023 = _2900 == 3;
                            if (_3023)
                            {
                                _3016 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _3029 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _3034 = _3029.z;
                                _3016 = vec3(-_3029.x, -_3029.y, _3034);
                                if (abs(_3034) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _3996 = _3016;
                                    _3996.z = 0.001000000047497451305389404296875;
                                    _3016 = _3996;
                                }
                                else
                                {
                                    if (_3016.z > 1.0)
                                    {
                                        vec3 _3994 = _3016;
                                        _3994.z = 1.0;
                                        _3016 = _3994;
                                    }
                                    else
                                    {
                                        if (_3016.z < (-1.0))
                                        {
                                            vec3 _3992 = _3016;
                                            _3992.z = -1.0;
                                            _3016 = _3992;
                                        }
                                    }
                                }
                                vec3 _3056 = _3016;
                                _3056.x = clamp(_3056.x, -1.0, 1.0);
                                _3016 = _3056;
                            }
                            if (_2900 == 0)
                            {
                                if (_3016.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _4000 = _3016;
                                    _4000.z = 9.9999997473787516355514526367188e-06;
                                    _3016 = _4000;
                                }
                                float _3094 = abs(_3016.z);
                                _3015 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _3016.x) * 0.5) / _3094) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _3016.y) * 0.5) / _3094) + 0.5);
                                break;
                            }
                            bool _3111 = _2900 == 1;
                            bool _3017;
                            if (_3111)
                            {
                                _3017 = true;
                            }
                            else
                            {
                                _3017 = _2900 == 2;
                            }
                            if (_3017)
                            {
                                float _3018;
                                if (_3111)
                                {
                                    _3018 = acos(_3016.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _3018 = 1.0 - (_3016.z * 0.5);
                                }
                                float _3131 = acos(_3016.x);
                                float _3019;
                                if (_3016.y < 0.0)
                                {
                                    _3019 = 6.28318500518798828125 - _3131;
                                }
                                else
                                {
                                    _3019 = _3131;
                                }
                                _3015 = vec2(_3019 * 0.15915493667125701904296875, _3018);
                                break;
                            }
                            if (_3023)
                            {
                                _3015 = vec2((_3016.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3016.z * 0.25));
                                break;
                            }
                            _3015 = _2837;
                            break;
                        } while(false);
                        _2837 = _3015;
                    }
                }
            }
            _2836 = _2837;
            break;
        }
        if (_2876)
        {
            _2837 += _2841;
        }
        if (_2867)
        {
            vec2 _2947 = _2837 - SceneMaterial_1.gUvParams.data[2].xy;
            float _2948 = _2947.y;
            float _2951 = _2947.x;
            _2837 = vec2(((_2948 * _2838) + (_2839 * _2951)) + SceneMaterial_1.gUvParams.data[2].x, ((_2948 * _2839) - (_2838 * _2951)) + SceneMaterial_1.gUvParams.data[2].y);
        }
        bool _2967 = (SceneMaterial_1.gUvMode.z & 4) != 0;
        if (_2967)
        {
            vec2 _3158;
            do
            {
                vec3 _3159 = inPos;
                bool _3166 = _2900 == 3;
                if (_3166)
                {
                    _3159 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _3172 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _3177 = _3172.z;
                    _3159 = vec3(-_3172.x, -_3172.y, _3177);
                    if (abs(_3177) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4006 = _3159;
                        _4006.z = 9.9999997473787516355514526367188e-06;
                        _3159 = _4006;
                    }
                    else
                    {
                        if (_3159.z > 1.0)
                        {
                            vec3 _4004 = _3159;
                            _4004.z = 1.0;
                            _3159 = _4004;
                        }
                        else
                        {
                            if (_3159.z < (-1.0))
                            {
                                vec3 _4002 = _3159;
                                _4002.z = -1.0;
                                _3159 = _4002;
                            }
                        }
                    }
                    vec3 _3199 = _3159;
                    _3199.x = clamp(_3199.x, -1.0, 1.0);
                    _3159 = _3199;
                }
                if (_2900 == 0)
                {
                    if (_3159.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4010 = _3159;
                        _4010.z = 9.9999997473787516355514526367188e-06;
                        _3159 = _4010;
                    }
                    float _3237 = abs(_3159.z);
                    _3158 = vec2((((SceneMaterial_1.gUvParams.data[2].z * _3159.x) * 0.5) / _3237) + 0.5, (((SceneMaterial_1.gUvParams.data[2].w * _3159.y) * 0.5) / _3237) + 0.5);
                    break;
                }
                bool _3254 = _2900 == 1;
                bool _3160;
                if (_3254)
                {
                    _3160 = true;
                }
                else
                {
                    _3160 = _2900 == 2;
                }
                if (_3160)
                {
                    float _3161;
                    if (_3254)
                    {
                        _3161 = acos(_3159.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _3161 = 1.0 - (_3159.z * 0.5);
                    }
                    float _3274 = acos(_3159.x);
                    float _3162;
                    if (_3159.y < 0.0)
                    {
                        _3162 = 6.28318500518798828125 - _3274;
                    }
                    else
                    {
                        _3162 = _3274;
                    }
                    _3158 = vec2(_3162 * 0.15915493667125701904296875, _3161);
                    break;
                }
                if (_3166)
                {
                    _3158 = vec2((_3159.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3159.z * 0.25));
                    break;
                }
                _3158 = _2837;
                break;
            } while(false);
            _2837 = _3158;
        }
        if (_2894)
        {
            float _2979 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _2986 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _2842;
            if (_2967)
            {
                _2842 = 0.00124999997206032276153564453125;
            }
            else
            {
                _2842 = 0.00999999977648258209228515625;
            }
            vec2 _4012 = _2837;
            _4012.y = _4012.y + (((_2986 * _2839) - (_2979 * _2838)) * _2842);
            _4012.x = _4012.x + (((_2979 * _2839) + (_2986 * _2838)) * _2842);
            _2837 = _4012;
        }
        _2836 = _2837;
        break;
    } while(false);
    vec2 _3300;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _3300 = _2836;
    }
    else
    {
        _3300 = vec2(0.0);
    }
    _3898 = _3300;
    vec2 _3312;
    do
    {
        vec2 _3313 = inUv3;
        if (SceneMaterial_1.gUvMode.w == 0)
        {
            _3312 = _3313;
            break;
        }
        bool _3341 = (SceneMaterial_1.gUvMode.w & 16) != 0;
        bool _3343 = (SceneMaterial_1.gUvMode.w & 2) != 0;
        float _3314;
        float _3315;
        if (_3343)
        {
            float _3347 = SceneMaterial_1.gUvMove.data[3].z * SceneFrame_1.gFrameTime.x;
            _3314 = sin(_3347);
            _3315 = cos(_3347);
        }
        else
        {
            _3314 = 0.0;
            _3315 = 1.0;
        }
        bool _3352 = (SceneMaterial_1.gUvMode.w & 1) != 0;
        bool _3316;
        if (_3352)
        {
            if (_3341)
            {
                _3316 = _3343;
            }
            else
            {
                _3316 = false;
            }
            _3316 = !_3316;
        }
        else
        {
            _3316 = false;
        }
        vec2 _3317;
        if (_3316)
        {
            vec2 _3365 = SceneMaterial_1.gUvMove.data[3].xy * SceneFrame_1.gFrameTime.x;
            _3317 = _3365 - trunc(_3365);
        }
        else
        {
            _3317 = vec2(0.0);
        }
        bool _3370 = (SceneMaterial_1.gUvMode.w & 8) != 0;
        if (_3370)
        {
            float _3372 = SceneFrame_1.gFrameTime.x * 4.5;
            _3314 = sin(_3372);
            _3315 = cos(_3372);
        }
        int _3376 = SceneMaterial_1.gUvMode.w >> 8;
        if (_3341)
        {
            if (_3352)
            {
                _3313 += _3317;
            }
            else
            {
                if (_3343)
                {
                    vec2 _3389 = _3313 - SceneMaterial_1.gUvParams.data[3].xy;
                    float _3390 = _3389.y;
                    float _3393 = _3389.x;
                    _3313 = vec2(((_3390 * _3314) + (_3315 * _3393)) + SceneMaterial_1.gUvParams.data[3].x, ((_3390 * _3315) - (_3314 * _3393)) + SceneMaterial_1.gUvParams.data[3].y);
                }
                else
                {
                    if ((SceneMaterial_1.gUvMode.w & 4) != 0)
                    {
                        vec2 _3491;
                        do
                        {
                            vec3 _3492 = inPos;
                            bool _3499 = _3376 == 3;
                            if (_3499)
                            {
                                _3492 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                            }
                            else
                            {
                                vec3 _3505 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                                float _3510 = _3505.z;
                                _3492 = vec3(-_3505.x, -_3505.y, _3510);
                                if (abs(_3510) < 0.001000000047497451305389404296875)
                                {
                                    vec3 _4022 = _3492;
                                    _4022.z = 0.001000000047497451305389404296875;
                                    _3492 = _4022;
                                }
                                else
                                {
                                    if (_3492.z > 1.0)
                                    {
                                        vec3 _4020 = _3492;
                                        _4020.z = 1.0;
                                        _3492 = _4020;
                                    }
                                    else
                                    {
                                        if (_3492.z < (-1.0))
                                        {
                                            vec3 _4018 = _3492;
                                            _4018.z = -1.0;
                                            _3492 = _4018;
                                        }
                                    }
                                }
                                vec3 _3532 = _3492;
                                _3532.x = clamp(_3532.x, -1.0, 1.0);
                                _3492 = _3532;
                            }
                            if (_3376 == 0)
                            {
                                if (_3492.z < 9.9999997473787516355514526367188e-06)
                                {
                                    vec3 _4026 = _3492;
                                    _4026.z = 9.9999997473787516355514526367188e-06;
                                    _3492 = _4026;
                                }
                                float _3570 = abs(_3492.z);
                                _3491 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _3492.x) * 0.5) / _3570) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _3492.y) * 0.5) / _3570) + 0.5);
                                break;
                            }
                            bool _3587 = _3376 == 1;
                            bool _3493;
                            if (_3587)
                            {
                                _3493 = true;
                            }
                            else
                            {
                                _3493 = _3376 == 2;
                            }
                            if (_3493)
                            {
                                float _3494;
                                if (_3587)
                                {
                                    _3494 = acos(_3492.z) * 0.6366198062896728515625;
                                }
                                else
                                {
                                    _3494 = 1.0 - (_3492.z * 0.5);
                                }
                                float _3607 = acos(_3492.x);
                                float _3495;
                                if (_3492.y < 0.0)
                                {
                                    _3495 = 6.28318500518798828125 - _3607;
                                }
                                else
                                {
                                    _3495 = _3607;
                                }
                                _3491 = vec2(_3495 * 0.15915493667125701904296875, _3494);
                                break;
                            }
                            if (_3499)
                            {
                                _3491 = vec2((_3492.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3492.z * 0.25));
                                break;
                            }
                            _3491 = _3313;
                            break;
                        } while(false);
                        _3313 = _3491;
                    }
                }
            }
            _3312 = _3313;
            break;
        }
        if (_3352)
        {
            _3313 += _3317;
        }
        if (_3343)
        {
            vec2 _3423 = _3313 - SceneMaterial_1.gUvParams.data[3].xy;
            float _3424 = _3423.y;
            float _3427 = _3423.x;
            _3313 = vec2(((_3424 * _3314) + (_3315 * _3427)) + SceneMaterial_1.gUvParams.data[3].x, ((_3424 * _3315) - (_3314 * _3427)) + SceneMaterial_1.gUvParams.data[3].y);
        }
        bool _3443 = (SceneMaterial_1.gUvMode.w & 4) != 0;
        if (_3443)
        {
            vec2 _3634;
            do
            {
                vec3 _3635 = inPos;
                bool _3642 = _3376 == 3;
                if (_3642)
                {
                    _3635 = (((SceneObject_1.gEnvMatrix.data[0].xyz * inPos.x) + (SceneObject_1.gEnvMatrix.data[1].xyz * inPos.y)) + (SceneObject_1.gEnvMatrix.data[2].xyz * inPos.z)) + SceneObject_1.gEnvMatrix.data[3].xyz;
                }
                else
                {
                    vec3 _3648 = normalize(SceneObject_1.gEnvCamera.xyz - inPos);
                    float _3653 = _3648.z;
                    _3635 = vec3(-_3648.x, -_3648.y, _3653);
                    if (abs(_3653) < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4032 = _3635;
                        _4032.z = 9.9999997473787516355514526367188e-06;
                        _3635 = _4032;
                    }
                    else
                    {
                        if (_3635.z > 1.0)
                        {
                            vec3 _4030 = _3635;
                            _4030.z = 1.0;
                            _3635 = _4030;
                        }
                        else
                        {
                            if (_3635.z < (-1.0))
                            {
                                vec3 _4028 = _3635;
                                _4028.z = -1.0;
                                _3635 = _4028;
                            }
                        }
                    }
                    vec3 _3675 = _3635;
                    _3675.x = clamp(_3675.x, -1.0, 1.0);
                    _3635 = _3675;
                }
                if (_3376 == 0)
                {
                    if (_3635.z < 9.9999997473787516355514526367188e-06)
                    {
                        vec3 _4036 = _3635;
                        _4036.z = 9.9999997473787516355514526367188e-06;
                        _3635 = _4036;
                    }
                    float _3713 = abs(_3635.z);
                    _3634 = vec2((((SceneMaterial_1.gUvParams.data[3].z * _3635.x) * 0.5) / _3713) + 0.5, (((SceneMaterial_1.gUvParams.data[3].w * _3635.y) * 0.5) / _3713) + 0.5);
                    break;
                }
                bool _3730 = _3376 == 1;
                bool _3636;
                if (_3730)
                {
                    _3636 = true;
                }
                else
                {
                    _3636 = _3376 == 2;
                }
                if (_3636)
                {
                    float _3637;
                    if (_3730)
                    {
                        _3637 = acos(_3635.z) * 0.6366198062896728515625;
                    }
                    else
                    {
                        _3637 = 1.0 - (_3635.z * 0.5);
                    }
                    float _3750 = acos(_3635.x);
                    float _3638;
                    if (_3635.y < 0.0)
                    {
                        _3638 = 6.28318500518798828125 - _3750;
                    }
                    else
                    {
                        _3638 = _3750;
                    }
                    _3634 = vec2(_3638 * 0.15915493667125701904296875, _3637);
                    break;
                }
                if (_3642)
                {
                    _3634 = vec2((_3635.x * 0.14285714924335479736328125) + 0.5, 0.60000002384185791015625 - (_3635.z * 0.25));
                    break;
                }
                _3634 = _3313;
                break;
            } while(false);
            _3313 = _3634;
        }
        if (_3370)
        {
            float _3455 = sin(inPos.x * 2.51327419281005859375) + cos(inPos.y * 2.19911479949951171875);
            float _3462 = cos((inPos.y + inPos.x) * 0.942477762699127197265625) + sin((inPos.x - inPos.y) * 1.256637096405029296875);
            float _3318;
            if (_3443)
            {
                _3318 = 0.00124999997206032276153564453125;
            }
            else
            {
                _3318 = 0.00999999977648258209228515625;
            }
            vec2 _4038 = _3313;
            _4038.y = _4038.y + (((_3462 * _3315) - (_3455 * _3314)) * _3318);
            _4038.x = _4038.x + (((_3455 * _3315) + (_3462 * _3314)) * _3318);
            _3313 = _4038;
        }
        _3312 = _3313;
        break;
    } while(false);
    vec2 _3776;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _3776 = _3312;
    }
    else
    {
        _3776 = vec2(0.0);
    }
    gl_Position = _3893;
    vDiffuse = _3894;
    vSpecular = _3895;
    vUv0 = _3896;
    vUv1 = _3897;
    vUv2 = _3898;
    vUv3 = _3776;
    vFog = _3900;
    gl_PointSize = 1.0;
}

