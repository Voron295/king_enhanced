#version 330
// Сгенерировано tools/shaders/build_shaders.py из Frame.slang (PSMain), не править

uniform sampler2D frameTex;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    rhi_FragColor = vec4(texture(frameTex, vUv).xyz, 1.0);
}

