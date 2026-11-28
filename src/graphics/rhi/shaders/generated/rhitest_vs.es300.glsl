#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из RhiTest.slang (VSTest), не править

struct RhiConstants_std140
{
    float flipY;
};

uniform RhiConstants_std140 rhi;

out vec2 vUv;

void main()
{
    uint _10 = uint(gl_VertexID);
    vec2 _87 = vec2(float((_10 << uint(1)) & 2u), float(_10 & 2u));
    vec2 _91 = (_87 * vec2(2.0, -2.0)) + vec2(-1.0, 1.0);
    gl_Position = vec4(_91.x, _91.y * rhi.flipY, -0.5, 1.0);
    vUv = _87;
}

