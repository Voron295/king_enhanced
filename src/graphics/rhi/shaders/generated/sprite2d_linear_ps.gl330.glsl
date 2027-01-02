#version 330
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSTexturedLinear), не править

uniform sampler2D spriteTex;

in vec2 vUv;
in vec4 vColor;
in vec4 vUvBounds;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    uvec2 _172 = uvec2(textureSize(spriteTex, 0));
    vec2 _164;
    vec2 _258 = _164;
    _258.x = float(_172.x);
    _258.y = float(_172.y);
    _164 = _258;
    vec2 _179 = vUv * _258;
    vec2 _182 = floor(_179 + vec2(0.5));
    vec2 _201 = fwidth(_179);
    vec4 _195 = texture(spriteTex, clamp((_182 + clamp((_179 - _182) / _201, vec2(-0.5), vec2(0.5))) / _258, vUvBounds.xy, vUvBounds.zw));
    vec4 _198 = _195 * vColor;
    vec3 _204 = _198.xyz;
    vec3 _214 = abs(_204);
    vec3 _216 = _214 * vec3(0.077399380505084991455078125);
    vec3 _221 = pow((_214 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _208;
    if (_214.x <= 0.040449999272823333740234375)
    {
        _208 = _216.x;
    }
    else
    {
        _208 = _221.x;
    }
    float _209;
    if (_214.y <= 0.040449999272823333740234375)
    {
        _209 = _216.y;
    }
    else
    {
        _209 = _221.y;
    }
    float _210;
    if (_214.z <= 0.040449999272823333740234375)
    {
        _210 = _216.z;
    }
    else
    {
        _210 = _221.z;
    }
    rhi_FragColor = vec4(vec3(ivec3(sign(_204))) * vec3(_208, _209, _210), _198.w);
}

