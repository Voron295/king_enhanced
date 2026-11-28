#version 330
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSColored), не править

in vec4 vColor;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    rhi_FragColor = vColor;
}

