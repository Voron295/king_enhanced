#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSTextured), не править
precision mediump float;
precision highp int;

uniform highp sampler2D spriteTex;

in highp vec2 vUv;
in highp vec4 vColor;
in highp vec4 vUvBounds;
layout(location = 0) out highp vec4 rhi_FragColor;

void main()
{
    uvec2 _93 = uvec2(textureSize(spriteTex, 0));
    highp vec2 _85;
    highp vec2 _123 = _85;
    _123.x = float(_93.x);
    _123.y = float(_93.y);
    _85 = _123;
    highp vec2 _100 = vUv * _123;
    highp vec2 _103 = floor(_100 + vec2(0.5));
    rhi_FragColor = texture(spriteTex, clamp((_103 + clamp((_100 - _103) / fwidth(_100), vec2(-0.5), vec2(0.5))) / _123, vUvBounds.xy, vUvBounds.zw)) * vColor;
}

