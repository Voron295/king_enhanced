#version 330
// Сгенерировано tools/shaders/build_shaders.py из Frame.slang (PSSharp), не править

uniform sampler2D frameTex;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    uvec2 vecSize = uvec2(textureSize(frameTex, 0));
    vec2 size;
    vec2 _70 = size;
    _70.x = float(vecSize.x);
    _70.y = float(vecSize.y);
    size = _70;
    vec2 texel = vUv * _70;
    vec2 _37 = floor(texel + vec2(0.5));
    rhi_FragColor = vec4(texture(frameTex, (_37 + clamp((texel - _37) / fwidth(texel), vec2(-0.5), vec2(0.5))) / _70).xyz, 1.0);
}

