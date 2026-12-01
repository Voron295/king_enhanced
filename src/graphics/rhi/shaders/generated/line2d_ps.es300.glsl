#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSLine), не править
precision mediump float;
precision highp int;

in highp vec2 vUv;
in highp vec4 vUvBounds;
in highp vec4 vColor;
layout(location = 0) out highp vec4 rhi_FragColor;

void main()
{
    rhi_FragColor = vec4(vColor.xyz, vColor.w * clamp(0.5 - ((length(vec2(max(abs(vUv.x) - vUvBounds.x, 0.0), vUv.y)) - vUvBounds.y) / (length(vec2(dFdx(vUv.y), dFdy(vUv.y))) * 0.64999997615814208984375)), 0.0, 1.0));
}

