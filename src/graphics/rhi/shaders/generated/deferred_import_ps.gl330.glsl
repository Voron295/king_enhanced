#version 330
// Сгенерировано tools/shaders/build_shaders.py из DeferredLight.slang (PSImport), не править

uniform sampler2D tex0;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;
layout(location = 1) out vec4 rhi_FragColor1;
layout(location = 2) out vec4 rhi_FragColor2;
layout(location = 3) out vec4 rhi_FragColor3;

void main()
{
    vec4 _174 = vec4(0.0);
    vec4 _175 = vec4(0.5, 0.5, 0.0, 2.0);
    vec4 _176 = vec4(0.0, 0.0, 0.0, 1.0);
    vec4 sampled = texture(tex0, vUv);
    vec3 _42 = sampled.xyz;
    vec3 _137 = abs(_42);
    vec3 _139 = _137 * vec3(0.077399380505084991455078125);
    vec3 _144 = pow((_137 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _131;
    if (_137.x <= 0.040449999272823333740234375)
    {
        _131 = _139.x;
    }
    else
    {
        _131 = _144.x;
    }
    float _132;
    if (_137.y <= 0.040449999272823333740234375)
    {
        _132 = _139.y;
    }
    else
    {
        _132 = _144.y;
    }
    float _133;
    if (_137.z <= 0.040449999272823333740234375)
    {
        _133 = _139.z;
    }
    else
    {
        _133 = _144.z;
    }
    rhi_FragColor = _174;
    rhi_FragColor1 = _175;
    rhi_FragColor2 = _176;
    rhi_FragColor3 = vec4(vec3(ivec3(sign(_42))) * vec3(_131, _132, _133), 1.0);
}

