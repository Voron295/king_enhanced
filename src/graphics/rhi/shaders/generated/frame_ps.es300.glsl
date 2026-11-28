#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Frame.slang (PSMain), не править
precision mediump float;
precision highp int;

uniform highp sampler2D frameTex;

in highp vec2 vUv;
layout(location = 0) out highp vec4 rhi_FragColor;

void main()
{
    rhi_FragColor = vec4(texture(frameTex, vUv).xyz, 1.0);
}

