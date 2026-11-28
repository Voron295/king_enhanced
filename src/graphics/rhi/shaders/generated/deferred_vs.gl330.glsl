#version 330
// Сгенерировано tools/shaders/build_shaders.py из DeferredLight.slang (VSFullscreen), не править

struct RhiConstants_std140
{
    float flipY;
};

uniform RhiConstants_std140 rhi;

out vec2 vUv;

void main()
{
    uint _16 = uint(gl_VertexID);
    vec2 uv = vec2(float((_16 << uint(1)) & 2u), float(_16 & 2u));
    vec2 _35 = (uv * vec2(2.0, -2.0)) + vec2(-1.0, 1.0);
    gl_Position = vec4(_35.x, _35.y * rhi.flipY, -1.0, 1.0);
    vUv = uv;
}

