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
    vec4 _1556;
    vec4 _1557;
    vec4 _1558;
    vec2 _1559;
    vec2 _1560;
    vec2 _1561;
    float _1563;
    do
    {
        vec2 _1592 = vec2(0.0);
        vec2 _1593 = vec2(0.0);
        vec2 _1594 = vec2(0.0);
        float _1596 = 1.0;
        vec4 _839 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
        vec4 _844 = _839 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
        vec4 _1589 = vec4(_844.x, _844.y * rhi.flipY, (2.0 * _844.z) - _844.w, _844.w);
        if ((SceneObject_1.gObjectFlags.w & 1) != 0)
        {
            _1596 = clamp((SceneEnvironment_1.gFogRange.y - abs(_839.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
        }
        vec4 _1590;
        vec4 _1591;
        if (SceneMaterial_1.gMatFlags.x == 0)
        {
            _1590 = vec4(1.0);
            _1591 = vec4(0.0);
            if (SceneEnvironment_1.gCabDimming.x != 0.0)
            {
                vec4 _873 = _1590;
                vec3 _878 = _873.xyz * (1.0 - SceneEnvironment_1.gCabDimming.x);
                vec4 _1666 = _873;
                _1666.x = _878.x;
                _1666.y = _878.y;
                _1666.z = _878.z;
                _1590 = _1666;
            }
            _1556 = _1589;
            _1557 = _1590;
            _1558 = _1591;
            _1559 = _1592;
            _1560 = _1593;
            _1561 = _1594;
            _1563 = _1596;
            break;
        }
        vec3 _813;
        if (SceneObject_1.gObjectFlags.y != 0)
        {
            _813 = ((vec4(inNormal, 0.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
        }
        else
        {
            _813 = vec3(0.0);
        }
        vec4 _1354;
        do
        {
            if (SceneMaterial_1.gMatSources.x == 1)
            {
                _1354 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.x == 2)
            {
                _1354 = vec4(0.0);
                break;
            }
            _1354 = SceneMaterial_1.gMatDiffuse;
            break;
        } while(false);
        vec4 _1367;
        do
        {
            if (SceneMaterial_1.gMatSources.y == 1)
            {
                _1367 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.y == 2)
            {
                _1367 = vec4(0.0);
                break;
            }
            _1367 = SceneMaterial_1.gMatAmbient;
            break;
        } while(false);
        vec4 _1380;
        do
        {
            if (SceneMaterial_1.gMatSources.z == 1)
            {
                _1380 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.z == 2)
            {
                _1380 = vec4(0.0);
                break;
            }
            _1380 = SceneMaterial_1.gMatEmissive;
            break;
        } while(false);
        vec4 _1393;
        do
        {
            if (SceneMaterial_1.gMatSources.w == 1)
            {
                _1393 = vec4(1.0);
                break;
            }
            if (SceneMaterial_1.gMatSources.w == 2)
            {
                _1393 = vec4(0.0);
                break;
            }
            _1393 = SceneMaterial_1.gMatSpecular;
            break;
        } while(false);
        int _817 = 0;
        vec3 _814 = SceneEnvironment_1.gAmbient.xyz;
        vec3 _815 = vec3(0.0);
        vec3 _816 = vec3(0.0);
        vec3 _941 = _839.xyz;
        vec3 _818;
        float _819;
        bool _820;
        vec3 _821;
        float _822;
        for (;;)
        {
            if (!(_817 < 8))
            {
                break;
            }
            if (_817 >= SceneEnvironment_1.gLightCount.x)
            {
                break;
            }
            int _957 = _817;
            int _963 = int(SceneEnvironment_1.gLights.data[_957].attenuation.w);
            bool _966 = SceneEnvironment_1.gLights.data[_957].spot.z != 0.0;
            if (_966)
            {
                _818 = SceneEnvironment_1.gLights.data[_957].direction.xyz;
            }
            else
            {
                _818 = (vec4(SceneEnvironment_1.gLights.data[_957].direction.xyz, 0.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
            }
            if (_963 == 3)
            {
                _821 = -normalize(_818);
                _822 = 1.0;
            }
            else
            {
                if (_966)
                {
                    _821 = SceneEnvironment_1.gLights.data[_957].position.xyz;
                }
                else
                {
                    _821 = (vec4(SceneEnvironment_1.gLights.data[_957].position.xyz, 1.0) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz;
                }
                vec3 _994 = _821 - _941;
                float _996 = max(length(_994), 9.9999999747524270787835121154785e-07);
                vec3 _998 = _994 / vec3(_996);
                if (_996 > SceneEnvironment_1.gLights.data[_957].position.w)
                {
                    _819 = 0.0;
                }
                else
                {
                    _819 = 1.0 / max((SceneEnvironment_1.gLights.data[_957].attenuation.x + (SceneEnvironment_1.gLights.data[_957].attenuation.y * _996)) + ((SceneEnvironment_1.gLights.data[_957].attenuation.z * _996) * _996), 9.9999999747524270787835121154785e-07);
                }
                if (_963 == 2)
                {
                    float _1022 = dot(-_998, normalize(_818));
                    if (_1022 <= SceneEnvironment_1.gLights.data[_957].spot.y)
                    {
                        _822 = 0.0;
                    }
                    else
                    {
                        if (_1022 < SceneEnvironment_1.gLights.data[_957].spot.x)
                        {
                            _822 = _819 * pow(max((_1022 - SceneEnvironment_1.gLights.data[_957].spot.y) / max(SceneEnvironment_1.gLights.data[_957].spot.x - SceneEnvironment_1.gLights.data[_957].spot.y, 9.9999999747524270787835121154785e-07), 0.0), SceneEnvironment_1.gLights.data[_957].direction.w);
                        }
                        else
                        {
                            _822 = _819;
                        }
                    }
                }
                else
                {
                    _822 = _819;
                }
                _821 = _998;
            }
            float _1053 = max(dot(_813, _821), 0.0);
            if (_54)
            {
                _820 = _1053 > 0.0;
            }
            else
            {
                _820 = false;
            }
            if (_820)
            {
                _816 += ((SceneEnvironment_1.gLights.data[_957].specular.xyz * pow(max(dot(_813, normalize(_821 + vec3(0.0, 0.0, -1.0))), 0.0), max(SceneMaterial_1.gMatParams.x, 9.9999997473787516355514526367188e-05))) * _822);
            }
            _817++;
            _814 += (SceneEnvironment_1.gLights.data[_957].ambient.xyz * _822);
            _815 += ((SceneEnvironment_1.gLights.data[_957].diffuse.xyz * _1053) * _822);
            continue;
        }
        if (SceneEnvironment_1.gCabDimming.x == 0.0)
        {
            _820 = SceneEnvironment_1.gCabDimming.y == 0.0;
        }
        else
        {
            _820 = false;
        }
        if (_820)
        {
            vec3 _1477 = clamp((_1380.xyz + (_1367.xyz * _814)) + (_1354.xyz * _815), vec3(0.0), vec3(1.0));
            vec4 _1677 = _1590;
            _1677.x = _1477.x;
            _1677.y = _1477.y;
            _1677.z = _1477.z;
            _1590 = _1677;
        }
        else
        {
            vec3 _1123 = min(clamp(((_1380.xyz + (_1367.xyz * _814)) * (1.0 - SceneEnvironment_1.gCabDimming.x)) + (_1354.xyz * _815), vec3(0.0), vec3(1.0)), vec3(1.0 - SceneEnvironment_1.gCabDimming.y));
            vec4 _1671 = _1590;
            _1671.x = _1123.x;
            _1671.y = _1123.y;
            _1671.z = _1123.z;
            _1590 = _1671;
        }
        vec4 _1683 = _1590;
        _1683.w = _1354.w;
        _1590 = _1683;
        if (fade >= 0)
        {
            _820 = SceneMaterial_1.gMatSources.x == 0;
        }
        else
        {
            _820 = false;
        }
        if (_820)
        {
            float _1156 = (SceneMaterial_1.gMatParams.z * float(fade)) * 0.0039215688593685626983642578125;
            if (_1156 > 0.9900000095367431640625)
            {
                _819 = 1.0;
            }
            else
            {
                _819 = _1156;
            }
            vec4 _1685 = _1590;
            _1685.w = _819;
            _1590 = _1685;
        }
        vec3 _1480 = clamp(_1393.xyz * _816, vec3(0.0), vec3(1.0));
        if (SceneEnvironment_1.gCabDimming.z != 0.0)
        {
            _820 = true;
        }
        else
        {
            _820 = SceneEnvironment_1.gCabDimming.x != 0.0;
        }
        if (_820)
        {
            _820 = true;
        }
        else
        {
            _820 = SceneEnvironment_1.gCabDimming.y != 0.0;
        }
        if (_820)
        {
            _818 = min(_1480, max((vec3(1.0) - vec3(SceneEnvironment_1.gCabDimming.y)) - _1590.xyz, vec3(0.0)));
        }
        else
        {
            _818 = _1480;
        }
        vec4 _1196 = vec4(_818, 0.0);
        _1591 = _1196;
        _1556 = _1589;
        _1557 = _1590;
        _1558 = _1196;
        _1559 = _1592;
        _1560 = _1593;
        _1561 = _1594;
        _1563 = _1596;
        break;
    } while(false);
    vec4 _1640 = _1556;
    vec4 _1641 = _1557;
    vec4 _1642 = _1558;
    vec2 _1643 = _1559;
    vec2 _1644 = _1560;
    vec2 _1645 = _1561;
    float _1647 = _1563;
    vec2 _1490;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _1490 = inUv0;
    }
    else
    {
        _1490 = vec2(0.0);
    }
    _1643 = _1490;
    vec2 _1501;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _1501 = inUv1;
    }
    else
    {
        _1501 = vec2(0.0);
    }
    _1644 = _1501;
    vec2 _1512;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _1512 = inUv2;
    }
    else
    {
        _1512 = vec2(0.0);
    }
    _1645 = _1512;
    vec2 _1523;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _1523 = inUv3;
    }
    else
    {
        _1523 = vec2(0.0);
    }
    gl_Position = _1640;
    vDiffuse = _1641;
    vSpecular = _1642;
    vUv0 = _1643;
    vUv1 = _1644;
    vUv2 = _1645;
    vUv3 = _1523;
    vFog = _1647;
    gl_PointSize = 1.0;
}

