#version 330
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSColoredLinear), не править

in vec4 vColor;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    vec3 _109 = abs(vColor.xyz);
    vec3 _111 = _109 * vec3(0.077399380505084991455078125);
    vec3 _116 = pow((_109 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _103;
    if (_109.x <= 0.040449999272823333740234375)
    {
        _103 = _111.x;
    }
    else
    {
        _103 = _116.x;
    }
    float _104;
    if (_109.y <= 0.040449999272823333740234375)
    {
        _104 = _111.y;
    }
    else
    {
        _104 = _116.y;
    }
    float _105;
    if (_109.z <= 0.040449999272823333740234375)
    {
        _105 = _111.z;
    }
    else
    {
        _105 = _116.z;
    }
    rhi_FragColor = vec4(vec3(ivec3(sign(vColor.xyz))) * vec3(_103, _104, _105), vColor.w);
}

