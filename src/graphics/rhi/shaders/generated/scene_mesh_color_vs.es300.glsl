#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Scene3D.slang (VSMeshColor SCENE_DISCARD=0), не править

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
    vec4 _488 = inDiffuse.zyxw;
    if (SceneEnvironment_1.gCabDimming.x != 0.0)
    {
        vec4 _287 = _488;
        vec3 _292 = _287.xyz * (1.0 - SceneEnvironment_1.gCabDimming.x);
        vec4 _555 = _287;
        _555.x = _292.x;
        _555.y = _292.y;
        _555.z = _292.z;
        _488 = _555;
    }
    vec4 _489 = vec4(0.0);
    vec2 _490 = vec2(0.0);
    vec2 _491 = vec2(0.0);
    vec2 _492 = vec2(0.0);
    float _494 = 1.0;
    vec4 _314 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
    vec4 _319 = _314 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
    vec4 _487 = vec4(_319.x, _319.y * rhi.flipY, (2.0 * _319.z) - _319.w, _319.w);
    if ((SceneObject_1.gObjectFlags.w & 1) != 0)
    {
        _494 = clamp((SceneEnvironment_1.gFogRange.y - abs(_314.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
    }
    vec4 _529 = _487;
    vec4 _530 = _488;
    vec4 _531 = _489;
    vec2 _532 = _490;
    vec2 _533 = _491;
    vec2 _534 = _492;
    float _536 = _494;
    vec2 _443;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _443 = inUv0;
    }
    else
    {
        _443 = vec2(0.0);
    }
    _532 = _443;
    vec2 _454;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _454 = inUv1;
    }
    else
    {
        _454 = vec2(0.0);
    }
    _533 = _454;
    vec2 _465;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _465 = inUv2;
    }
    else
    {
        _465 = vec2(0.0);
    }
    _534 = _465;
    vec2 _476;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _476 = inUv3;
    }
    else
    {
        _476 = vec2(0.0);
    }
    gl_Position = _529;
    vDiffuse = _530;
    vSpecular = _531;
    vUv0 = _532;
    vUv1 = _533;
    vUv2 = _534;
    vUv3 = _476;
    vFog = _536;
    gl_PointSize = 1.0;
}

