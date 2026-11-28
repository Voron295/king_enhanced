#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSColored), не править
precision mediump float;
precision highp int;

in highp vec4 vColor;
layout(location = 0) out highp vec4 rhi_FragColor;

void main()
{
    rhi_FragColor = vColor;
}

