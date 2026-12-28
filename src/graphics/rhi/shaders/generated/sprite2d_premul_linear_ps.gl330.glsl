#version 330
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSPremultipliedLinear), не править

uniform sampler2D spriteTex;

in vec2 vUv;
in vec4 vColor;
in vec4 vUvBounds;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    uvec2 _181 = uvec2(textureSize(spriteTex, 0));
    vec2 _173;
    vec2 _264 = _173;
    _264.x = float(_181.x);
    _264.y = float(_181.y);
    _173 = _264;
    vec2 _188 = vUv * _264;
    vec2 _191 = floor(_188 + vec2(0.5));
    vec2 _210 = fwidth(_188);
    vec4 _204 = texture(spriteTex, clamp((_191 + clamp((_188 - _191) / _210, vec2(-0.5), vec2(0.5))) / _264, vUvBounds.xy, vUvBounds.zw));
    vec4 _207 = _204 * vColor;
    float _81 = _207.w;
    vec3 _214 = clamp(_207.xyz / vec3(max(_81, 9.9999997473787516355514526367188e-05)), vec3(0.0), vec3(1.0));
    vec3 _220 = abs(_214);
    vec3 _222 = _220 * vec3(0.077399380505084991455078125);
    vec3 _227 = pow((_220 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _215;
    if (_220.x <= 0.040449999272823333740234375)
    {
        _215 = _222.x;
    }
    else
    {
        _215 = _227.x;
    }
    float _216;
    if (_220.y <= 0.040449999272823333740234375)
    {
        _216 = _222.y;
    }
    else
    {
        _216 = _227.y;
    }
    float _217;
    if (_220.z <= 0.040449999272823333740234375)
    {
        _217 = _222.z;
    }
    else
    {
        _217 = _227.z;
    }
    rhi_FragColor = vec4((vec3(ivec3(sign(_214))) * vec3(_215, _216, _217)) * _81, _81);
}

