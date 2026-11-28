#version 330
// Сгенерировано tools/shaders/build_shaders.py из SceneDeferred.slang (VSGMeshColor), не править
invariant gl_Position;

struct _MatrixStorage_float4x4_ColMajorstd140
{
    vec4 data[4];
};

struct _Array_std140_vector_float_4_4
{
    vec4 data[4];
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

struct RhiConstants_std140
{
    float flipY;
};

uniform RhiConstants_std140 rhi;

layout(location = 5) in vec2 inUv1;
layout(location = 2) in vec4 inDiffuse;
layout(location = 0) in vec3 inPos;
layout(location = 4) in vec2 inUv0;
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
    vec3 normal;
    if ((SceneObject_1.gObjectFlags.x & 16) != 0)
    {
        vec2 _346 = (inUv1 * 2.0) - vec2(1.0);
        float _347 = _346.x;
        float _352 = (1.0 - abs(_347)) - abs(_346.y);
        vec3 _339 = vec3(_347, _346.y, _352);
        if (_352 < 0.0)
        {
            float _340;
            if (_339.x >= 0.0)
            {
                _340 = 1.0;
            }
            else
            {
                _340 = -1.0;
            }
            float _341;
            if (_339.y >= 0.0)
            {
                _341 = 1.0;
            }
            else
            {
                _341 = -1.0;
            }
            vec2 _376 = (vec2(1.0) - abs(_339.yx)) * vec2(_340, _341);
            vec3 _694 = _339;
            _694.x = _376.x;
            _694.y = _376.y;
            _339 = _694;
        }
        normal = normalize(_339);
    }
    else
    {
        normal = vec3(0.0);
    }
    vec4 _399 = (vec4(inPos, 1.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w));
    vec4 _404 = _399 * mat4(vec4(SceneView_1.gProj.data[0].x, SceneView_1.gProj.data[1].x, SceneView_1.gProj.data[2].x, SceneView_1.gProj.data[3].x), vec4(SceneView_1.gProj.data[0].y, SceneView_1.gProj.data[1].y, SceneView_1.gProj.data[2].y, SceneView_1.gProj.data[3].y), vec4(SceneView_1.gProj.data[0].z, SceneView_1.gProj.data[1].z, SceneView_1.gProj.data[2].z, SceneView_1.gProj.data[3].z), vec4(SceneView_1.gProj.data[0].w, SceneView_1.gProj.data[1].w, SceneView_1.gProj.data[2].w, SceneView_1.gProj.data[3].w));
    vec4 _626 = vec4(_404.x, _404.y * rhi.flipY, (2.0 * _404.z) - _404.w, _404.w);
    vec4 _628 = vec4(((vec4(normal, 0.0) * mat4(vec4(SceneObject_1.gWorld.data[0].x, SceneObject_1.gWorld.data[1].x, SceneObject_1.gWorld.data[2].x, SceneObject_1.gWorld.data[3].x), vec4(SceneObject_1.gWorld.data[0].y, SceneObject_1.gWorld.data[1].y, SceneObject_1.gWorld.data[2].y, SceneObject_1.gWorld.data[3].y), vec4(SceneObject_1.gWorld.data[0].z, SceneObject_1.gWorld.data[1].z, SceneObject_1.gWorld.data[2].z, SceneObject_1.gWorld.data[3].z), vec4(SceneObject_1.gWorld.data[0].w, SceneObject_1.gWorld.data[1].w, SceneObject_1.gWorld.data[2].w, SceneObject_1.gWorld.data[3].w))) * mat4(vec4(SceneView_1.gView.data[0].x, SceneView_1.gView.data[1].x, SceneView_1.gView.data[2].x, SceneView_1.gView.data[3].x), vec4(SceneView_1.gView.data[0].y, SceneView_1.gView.data[1].y, SceneView_1.gView.data[2].y, SceneView_1.gView.data[3].y), vec4(SceneView_1.gView.data[0].z, SceneView_1.gView.data[1].z, SceneView_1.gView.data[2].z, SceneView_1.gView.data[3].z), vec4(SceneView_1.gView.data[0].w, SceneView_1.gView.data[1].w, SceneView_1.gView.data[2].w, SceneView_1.gView.data[3].w))).xyz, 0.0);
    float _388;
    if ((SceneObject_1.gObjectFlags.w & 1) != 0)
    {
        _388 = 1.0;
    }
    else
    {
        _388 = 0.0;
    }
    vec4 _668 = _626;
    vec4 _669 = inDiffuse.zyxw;
    vec4 _670 = _628;
    vec4 _671 = vec4(_399.xyz, _388);
    vec2 _672 = vec2(0.0);
    vec2 _673 = vec2(0.0);
    vec2 _674 = vec2(0.0);
    vec2 _582;
    if (0 < SceneObject_1.gObjectFlags.z)
    {
        _582 = inUv0;
    }
    else
    {
        _582 = vec2(0.0);
    }
    _672 = _582;
    vec2 _593;
    if (1 < SceneObject_1.gObjectFlags.z)
    {
        _593 = inUv1;
    }
    else
    {
        _593 = vec2(0.0);
    }
    _673 = _593;
    vec2 _604;
    if (2 < SceneObject_1.gObjectFlags.z)
    {
        _604 = inUv2;
    }
    else
    {
        _604 = vec2(0.0);
    }
    _674 = _604;
    vec2 _615;
    if (3 < SceneObject_1.gObjectFlags.z)
    {
        _615 = inUv3;
    }
    else
    {
        _615 = vec2(0.0);
    }
    gl_Position = _668;
    vDiffuse = _669;
    vNormal = _670;
    vView = _671;
    vUv0 = _672;
    vUv1 = _673;
    vUv2 = _674;
    vUv3 = _615;
}

