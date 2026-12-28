#version 330
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSLineLinear), не править

in vec2 vUv;
in vec4 vColor;
in vec4 vUvBounds;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    float _182 = dFdx(vUv.y);
    float _185 = dFdy(vUv.y);
    vec4 _179 = vec4(vColor.xyz, vColor.w * clamp(0.5 - ((length(vec2(max(abs(vUv.x) - vUvBounds.x, 0.0), vUv.y)) - vUvBounds.y) / (length(vec2(_182, _185)) * 0.64999997615814208984375)), 0.0, 1.0));
    vec3 _188 = _179.xyz;
    vec3 _198 = abs(_188);
    vec3 _200 = _198 * vec3(0.077399380505084991455078125);
    vec3 _205 = pow((_198 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _192;
    if (_198.x <= 0.040449999272823333740234375)
    {
        _192 = _200.x;
    }
    else
    {
        _192 = _205.x;
    }
    float _193;
    if (_198.y <= 0.040449999272823333740234375)
    {
        _193 = _200.y;
    }
    else
    {
        _193 = _205.y;
    }
    float _194;
    if (_198.z <= 0.040449999272823333740234375)
    {
        _194 = _200.z;
    }
    else
    {
        _194 = _205.z;
    }
    rhi_FragColor = vec4(vec3(ivec3(sign(_188))) * vec3(_192, _193, _194), _179.w);
}

