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
    vec4 _1475;
    vec4 _1476;
    vec4 _1477;
    vec2 _1478;
    vec2 _1479;
    vec2 _1480;
    float _1482;
    do
    {
        vec2 _1511 = vec2(0.0);
        vec2 _1512 = vec2(0.0);
        vec2 _1513 = vec2(0.0);
        float _1515 = 1.0;
        vec4 _770 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
        vec4 _775 = _770 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
        vec4 _1508 = vec4(_775.x, _775.y * rhi.flipY, (2.0 * _775.z) - _775.w, _775.w);
        if ((SceneObject_1.gObjectFlags.w & 1) != 0)
        {
            _1515 = clamp((SceneEnvironment_1.gFogRange.y - abs(_770.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        vec4 _1509;
        vec4 _1510;
        if (SceneMaterial_1.gMatFlags.x == 0)
        {
            _1509 = vec4(1.0);
            _1510 = vec4(0.0);
            if (SceneEnvironment_1.gCabDimming.x != 0.0)
            {
                vec4 _804 = _1509;
                vec3 _809 = _804.xyz * (1.0 - SceneEnvironment_1.gCabDimming.x);
                vec4 _1585 = _804;
                _1585.x = _809.x;
                _1585.y = _809.y;
                _1585.z = _809.z;
                _1509 = _1585;
            }
            _1475 = _1508;
            _1476 = _1509;
            _1477 = _1510;
            _1478 = _1511;
            _1479 = _1512;
            _1480 = _1513;
            _1482 = _1515;
            break;
        }
        vec3 _745;
        if (SceneObject_1.gObjectFlags.y != 0)
        {
            _745 = ((vec4(inNormal, 0.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        }
        else
        {
            _745 = vec3(0.0);
        }
        vec4 _1245;
        do
        {
            if (SceneMaterial_1.gMatSources.x == 1)
            {
                _1245 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.x == 2)
            {
                _1245 = vec4(0.0);
                break;
            }
            _1245 = SceneMaterial_1.gMatDiffuse;
            break;
        } while(false);
        vec4 _1258;
        do
        {
            if (SceneMaterial_1.gMatSources.y == 1)
            {
                _1258 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.y == 2)
            {
                _1258 = vec4(0.0);
                break;
            }
            _1258 = SceneMaterial_1.gMatAmbient;
            break;
        } while(false);
        vec4 _1271;
        do
        {
            if (SceneMaterial_1.gMatSources.z == 1)
            {
                _1271 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.z == 2)
            {
                _1271 = vec4(0.0);
                break;
            }
            _1271 = SceneMaterial_1.gMatEmissive;
            break;
        } while(false);
        vec4 _1284;
        do
        {
            if (SceneMaterial_1.gMatSources.w == 1)
            {
                _1284 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.w == 2)
            {
                _1284 = vec4(0.0);
                break;
            }
            _1284 = SceneMaterial_1.gMatSpecular;
            break;
        } while(false);
        int _749 = 0;
        vec3 _746 = SceneEnvironment_1.gAmbient.xyz;
        vec3 _747 = vec3(0.0);
        vec3 _748 = vec3(0.0);
        vec3 _869 = _770.xyz;
        float _750;
        bool _751;
        vec3 _752;
        float _753;
        for (;;)
        {
            if (!(_749 < 8))
            {
                break;
            }
            if (_749 >= SceneEnvironment_1.gLightCount.x)
            {
                break;
            }
            int _888 = _749;
            int _894 = int(SceneEnvironment_1.gLights.data[_888].attenuation.w);
            if (_894 == 3)
            {
                _752 = -normalize((vec4(SceneEnvironment_1.gLights.data[_888].direction.xyz, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz);
                _753 = 1.0;
            }
            else
            {
                vec3 _904 = (vec4(SceneEnvironment_1.gLights.data[_888].position.xyz, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz - _869;
                float _906 = max(length(_904), 9.9999999747524270787835121154785e-07);
                vec3 _908 = _904 / vec3(_906);
                if (_906 > SceneEnvironment_1.gLights.data[_888].position.w)
                {
                    _750 = 0.0;
                }
                else
                {
                    _750 = 1.0 / max((SceneEnvironment_1.gLights.data[_888].attenuation.x + (SceneEnvironment_1.gLights.data[_888].attenuation.y * _906)) + ((SceneEnvironment_1.gLights.data[_888].attenuation.z * _906) * _906), 9.9999999747524270787835121154785e-07);
                }
                if (_894 == 2)
                {
                    float _937 = dot(-_908, normalize((vec4(SceneEnvironment_1.gLights.data[_888].direction.xyz, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz));
                    if (_937 <= SceneEnvironment_1.gLights.data[_888].spot.y)
                    {
                        _753 = 0.0;
                    }
                    else
                    {
                        if (_937 < SceneEnvironment_1.gLights.data[_888].spot.x)
                        {
                            _753 = _750 * pow(max((_937 - SceneEnvironment_1.gLights.data[_888].spot.y) / max(SceneEnvironment_1.gLights.data[_888].spot.x - SceneEnvironment_1.gLights.data[_888].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneEnvironment_1.gLights.data[_888].direction.w);
                        }
                        else
                        {
                            _753 = _750;
                        }
                    }
                }
                else
                {
                    _753 = _750;
                }
                _752 = _908;
            }
            float _974 = max(dot(_745, _752), 0.0);
            if (_54)
            {
                _751 = _974 > 0.0;
            }
            else
            {
                _751 = false;
            }
            if (_751)
            {
                _748 += ((SceneEnvironment_1.gLights.data[_888].specular.xyz * pow(max(dot(_745, normalize(_752 + vec3(0.0, 0.0, -1.0))), 0.0), max(SceneMaterial_1.gMatParams.x, 9.9999997473787516355514526367188e-05))) * _753);
            }
            _749++;
            _746 += (SceneEnvironment_1.gLights.data[_888].ambient.xyz * _753);
            _747 += ((SceneEnvironment_1.gLights.data[_888].diffuse.xyz * _974) * _753);
            continue;
        }
        if (SceneEnvironment_1.gCabDimming.x == 0.0)
        {
            _751 = SceneEnvironment_1.gCabDimming.y == 0.0;
        }
        else
        {
            _751 = false;
        }
        if (_751)
        {
            vec3 _1396 = clamp((_1271.xyz + (_1258.xyz * _746)) + (_1245.xyz * _747), vec3(0.0), vec3(1.0));
            vec4 _1596 = _1509;
            _1596.x = _1396.x;
            _1596.y = _1396.y;
            _1596.z = _1396.z;
            _1509 = _1596;
        }
        else
        {
            vec3 _1044 = min(clamp(((_1271.xyz + (_1258.xyz * _746)) * (1.0 - SceneEnvironment_1.gCabDimming.x)) + (_1245.xyz * _747), vec3(0.0), vec3(1.0)), vec3(1.0 - SceneEnvironment_1.gCabDimming.y));
            vec4 _1590 = _1509;
            _1590.x = _1044.x;
            _1590.y = _1044.y;
            _1590.z = _1044.z;
            _1509 = _1590;
        }
        vec4 _1602 = _1509;
        _1602.w = _1245.w;
        _1509 = _1602;
        if (fade >= 0)
        {
            _751 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _751 = false;
        }
        if (_751)
        {
            float _1077 = (SceneMaterial_1.gMatParams.z * float(fade)) * 0.0039215688593685626983642578125;
            if (_1077 > 0.9900000095367431640625)
            {
                _750 = 1.0;
            }
            else
            {
                _750 = _1077;
            }
            vec4 _1604 = _1509;
            _1604.w = _750;
            _1509 = _1604;
        }
        vec4 _1087 = vec4(clamp(_1284.xyz * _748, vec3(0.0), vec3(1.0)), 0.0);
        _1510 = _1087;
        _1475 = _1508;
        _1476 = _1509;
        _1477 = _1087;
        _1478 = _1511;
        _1479 = _1512;
        _1480 = _1513;
        _1482 = _1515;
        break;
    } while(false);
    vec4 _1559 = _1475;
    vec4 _1560 = _1476;
    vec4 _1561 = _1477;
    vec2 _1562 = _1478;
    vec2 _1563 = _1479;
    vec2 _1564 = _1480;
    float _1566 = _1482;
    vec2 _1409;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _1409 = inUv0;
    }
    else
    {
        _1409 = vec2(0.0);
    }
    _1562 = _1409;
    vec2 _1420;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _1420 = inUv1;
    }
    else
    {
        _1420 = vec2(0.0);
    }
    _1563 = _1420;
    vec2 _1431;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _1431 = inUv2;
    }
    else
    {
        _1431 = vec2(0.0);
    }
    _1564 = _1431;
    vec2 _1442;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _1442 = inUv3;
    }
    else
    {
        _1442 = vec2(0.0);
    }
    gl_Position = _1559;
    vDiffuse = _1560;
    vSpecular = _1561;
    vUv0 = _1562;
    vUv1 = _1563;
    vUv2 = _1564;
    vUv3 = _1442;
    vFog = _1566;
    gl_PointSize = 1.0;
}

