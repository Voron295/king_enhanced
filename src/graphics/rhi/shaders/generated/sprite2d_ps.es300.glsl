#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSTextured), не править
precision mediump float;
precision highp int;

uniform highp sampler2D spriteTex;

in highp vec2 vUv;
in highp vec4 vUvBounds;
in highp vec4 vColor;
layout(location = 0) out highp vec4 rhi_FragColor;

void main()
{
    uvec2 vecSize = uvec2(textureSize(spriteTex, 0));
    highp vec2 size;
    highp vec2 _76 = size;
    _76.x = float(vecSize.x);
    _76.y = float(vecSize.y);
    size = _76;
    highp vec2 texel = vUv * _76;
    highp vec2 _37 = floor(texel + vec2(0.5));
    rhi_FragColor = texture(spriteTex, clamp((_37 + clamp((texel - _37) / fwidth(texel), vec2(-0.5), vec2(0.5))) / _76, vUvBounds.xy, vUvBounds.zw)) * vColor;
}

