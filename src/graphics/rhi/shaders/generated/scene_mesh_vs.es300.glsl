#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Scene3D.slang (VSMesh SCENE_DISCARD=0), не править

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
    vec4 _1352;
    vec4 _1353;
    vec4 _1354;
    vec2 _1355;
    vec2 _1356;
    vec2 _1357;
    float _1359;
    do
    {
        vec2 _1388 = vec2(0.0);
        vec2 _1389 = vec2(0.0);
        vec2 _1390 = vec2(0.0);
        float _1392 = 1.0;
        vec4 _704 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
        vec4 _709 = _704 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
        vec4 _1385 = vec4(_709.x, _709.y * rhi.flipY, (2.0 * _709.z) - _709.w, _709.w);
        if ((SceneObject_1.gObjectFlags.w & 1) != 0)
        {
            _1392 = clamp((SceneEnvironment_1.gFogRange.y - abs(_704.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        vec4 _1386;
        if (SceneMaterial_1.gMatFlags.x == 0)
        {
            _1386 = vec4(1.0);
            _1352 = _1385;
            _1353 = vec4(1.0);
            _1354 = vec4(0.0);
            _1355 = _1388;
            _1356 = _1389;
            _1357 = _1390;
            _1359 = _1392;
            break;
        }
        vec3 _679;
        if (SceneObject_1.gObjectFlags.y != 0)
        {
            _679 = ((vec4(inNormal, 0.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        }
        else
        {
            _679 = vec3(0.0);
        }
        vec4 _1125;
        do
        {
            if (SceneMaterial_1.gMatSources.x == 1)
            {
                _1125 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.x == 2)
            {
                _1125 = vec4(0.0);
                break;
            }
            _1125 = SceneMaterial_1.gMatDiffuse;
            break;
        } while(false);
        vec4 _1138;
        do
        {
            if (SceneMaterial_1.gMatSources.y == 1)
            {
                _1138 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.y == 2)
            {
                _1138 = vec4(0.0);
                break;
            }
            _1138 = SceneMaterial_1.gMatAmbient;
            break;
        } while(false);
        vec4 _1151;
        do
        {
            if (SceneMaterial_1.gMatSources.z == 1)
            {
                _1151 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.z == 2)
            {
                _1151 = vec4(0.0);
                break;
            }
            _1151 = SceneMaterial_1.gMatEmissive;
            break;
        } while(false);
        vec4 _1164;
        do
        {
            if (SceneMaterial_1.gMatSources.w == 1)
            {
                _1164 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.w == 2)
            {
                _1164 = vec4(0.0);
                break;
            }
            _1164 = SceneMaterial_1.gMatSpecular;
            break;
        } while(false);
        int _683 = 0;
        vec3 _680 = SceneEnvironment_1.gAmbient.xyz;
        vec3 _681 = vec3(0.0);
        vec3 _682 = vec3(0.0);
        vec3 _788 = _704.xyz;
        float _684;
        bool _685;
        vec3 _686;
        float _687;
        for (;;)
        {
            if (!(_683 < 8))
            {
                break;
            }
            if (_683 >= SceneEnvironment_1.gLightCount.x)
            {
                break;
            }
            int _803 = _683;
            int _809 = int(SceneEnvironment_1.gLights.data[_803].attenuation.w);
            if (_809 == 3)
            {
                _686 = -normalize((vec4(SceneEnvironment_1.gLights.data[_803].direction.xyz, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz);
                _687 = 1.0;
            }
            else
            {
                vec3 _819 = (vec4(SceneEnvironment_1.gLights.data[_803].position.xyz, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz - _788;
                float _821 = max(length(_819), 9.9999999747524270787835121154785e-07);
                vec3 _823 = _819 / vec3(_821);
                if (_821 > SceneEnvironment_1.gLights.data[_803].position.w)
                {
                    _684 = 0.0;
                }
                else
                {
                    _684 = 1.0 / max((SceneEnvironment_1.gLights.data[_803].attenuation.x + (SceneEnvironment_1.gLights.data[_803].attenuation.y * _821)) + ((SceneEnvironment_1.gLights.data[_803].attenuation.z * _821) * _821), 9.9999999747524270787835121154785e-07);
                }
                if (_809 == 2)
                {
                    float _852 = dot(-_823, normalize((vec4(SceneEnvironment_1.gLights.data[_803].direction.xyz, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz));
                    if (_852 <= SceneEnvironment_1.gLights.data[_803].spot.y)
                    {
                        _687 = 0.0;
                    }
                    else
                    {
                        if (_852 < SceneEnvironment_1.gLights.data[_803].spot.x)
                        {
                            _687 = _684 * pow(max((_852 - SceneEnvironment_1.gLights.data[_803].spot.y) / max(SceneEnvironment_1.gLights.data[_803].spot.x - SceneEnvironment_1.gLights.data[_803].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneEnvironment_1.gLights.data[_803].direction.w);
                        }
                        else
                        {
                            _687 = _684;
                        }
                    }
                }
                else
                {
                    _687 = _684;
                }
                _686 = _823;
            }
            float _889 = max(dot(_679, _686), 0.0);
            if (_54)
            {
                _685 = _889 > 0.0;
            }
            else
            {
                _685 = false;
            }
            if (_685)
            {
                _682 += ((SceneEnvironment_1.gLights.data[_803].specular.xyz * pow(max(dot(_679, normalize(_686 + vec3(0.0, 0.0, -1.0))), 0.0), max(SceneMaterial_1.gMatParams.x, 9.9999997473787516355514526367188e-05))) * _687);
            }
            _683++;
            _680 += (SceneEnvironment_1.gLights.data[_803].ambient.xyz * _687);
            _681 += ((SceneEnvironment_1.gLights.data[_803].diffuse.xyz * _889) * _687);
            continue;
        }
        vec3 _1273 = clamp((_1151.xyz + (_1138.xyz * _680)) + (_1125.xyz * _681), vec3(0.0), vec3(1.0));
        vec4 _1461 = _1386;
        _1461.x = _1273.x;
        _1461.y = _1273.y;
        _1461.z = _1273.z;
        _1461.w = _1125.w;
        _1386 = _1461;
        if (fade >= 0)
        {
            _685 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _685 = false;
        }
        if (_685)
        {
            float _957 = (SceneMaterial_1.gMatParams.z * float(fade)) * 0.0039215688593685626983642578125;
            if (_957 > 0.9900000095367431640625)
            {
                _684 = 1.0;
            }
            else
            {
                _684 = _957;
            }
            vec4 _1469 = _1386;
            _1469.w = _684;
            _1386 = _1469;
        }
        _1352 = _1385;
        _1353 = _1386;
        _1354 = vec4(clamp(_1164.xyz * _682, vec3(0.0), vec3(1.0)), 0.0);
        _1355 = _1388;
        _1356 = _1389;
        _1357 = _1390;
        _1359 = _1392;
        break;
    } while(false);
    vec4 _1436 = _1352;
    vec4 _1437 = _1353;
    vec4 _1438 = _1354;
    vec2 _1439 = _1355;
    vec2 _1440 = _1356;
    vec2 _1441 = _1357;
    float _1443 = _1359;
    vec2 _1286;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _1286 = inUv0;
    }
    else
    {
        _1286 = vec2(0.0);
    }
    _1439 = _1286;
    vec2 _1297;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _1297 = inUv1;
    }
    else
    {
        _1297 = vec2(0.0);
    }
    _1440 = _1297;
    vec2 _1308;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _1308 = inUv2;
    }
    else
    {
        _1308 = vec2(0.0);
    }
    _1441 = _1308;
    vec2 _1319;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _1319 = inUv3;
    }
    else
    {
        _1319 = vec2(0.0);
    }
    gl_Position = _1436;
    vDiffuse = _1437;
    vSpecular = _1438;
    vUv0 = _1439;
    vUv1 = _1440;
    vUv2 = _1441;
    vUv3 = _1319;
    vFog = _1443;
    gl_PointSize = 1.0;
}

