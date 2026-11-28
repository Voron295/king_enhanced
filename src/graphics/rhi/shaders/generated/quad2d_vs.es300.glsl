#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (VSMain), не править

struct RhiConstants_std140
{
    float flipY;
};

uniform RhiConstants_std140 rhi;

layout(location = 0) in vec2 inPos;
layout(location = 4) in vec2 inUv;
layout(location = 2) in vec4 inColor;
layout(location = 5) in vec4 inUvBounds;
out vec2 vUv;
out vec4 vColor;
out vec4 vUvBounds;

void main()
{
    gl_Position = vec4(inPos.x, inPos.y * rhi.flipY, -1.0, 1.0);
    vUv = inUv;
    vColor = inColor;
    vUvBounds = inUvBounds;
}

