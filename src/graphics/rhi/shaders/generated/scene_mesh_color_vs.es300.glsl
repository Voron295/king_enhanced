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
    vec4 _449 = inDiffuse.zyxw;
    vec4 _450 = vec4(0.0);
    vec2 _451 = vec2(0.0);
    vec2 _452 = vec2(0.0);
    vec2 _453 = vec2(0.0);
    float _455 = 1.0;
    vec4 _275 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
    vec4 _280 = _275 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
    vec4 _448 = vec4(_280.x, _280.y * rhi.flipY, (2.0 * _280.z) - _280.w, _280.w);
    if ((SceneObject_1.gObjectFlags.w & 1) != 0)
    {
        _455 = clamp((SceneEnvironment_1.gFogRange.y - abs(_275.z)) / (SceneEnvironment_1.gFogRange.y - SceneEnvironment_1.gFogRange.x), 0.0, 1.0);
    }
    vec4 _490 = _448;
    vec4 _491 = _449;
    vec4 _492 = _450;
    vec2 _493 = _451;
    vec2 _494 = _452;
    vec2 _495 = _453;
    float _497 = _455;
    vec2 _404;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _404 = inUv0;
    }
    else
    {
        _404 = vec2(0.0);
    }
    _493 = _404;
    vec2 _415;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _415 = inUv1;
    }
    else
    {
        _415 = vec2(0.0);
    }
    _494 = _415;
    vec2 _426;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _426 = inUv2;
    }
    else
    {
        _426 = vec2(0.0);
    }
    _495 = _426;
    vec2 _437;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _437 = inUv3;
    }
    else
    {
        _437 = vec2(0.0);
    }
    gl_Position = _490;
    vDiffuse = _491;
    vSpecular = _492;
    vUv0 = _493;
    vUv1 = _494;
    vUv2 = _495;
    vUv3 = _437;
    vFog = _497;
    gl_PointSize = 1.0;
}

