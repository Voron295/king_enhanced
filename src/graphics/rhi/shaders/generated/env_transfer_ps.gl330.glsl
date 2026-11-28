#version 330
// Сгенерировано tools/shaders/build_shaders.py из EnvProbe.slang (PSEnvTransfer), не править

layout(std140) uniform EnvFilter
{
    ivec4 gFilterFace;
    vec4 gFilterParams;
    vec4 gTransferDepth;
    vec4 gFarSplit;
} EnvFilter_1;

uniform sampler2D tex2;
uniform sampler2D tex0;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    vec4 sampled = texture(tex2, vUv);
    float _17 = sampled.x;
    float _151;
    do
    {
        if (_17 >= 1.0)
        {
            _151 = 10000.0;
            break;
        }
        vec2 _159 = (vUv * 2.0) - vec2(1.0);
        _151 = clamp((EnvFilter_1.gTransferDepth.y / (_17 - EnvFilter_1.gTransferDepth.x)) * sqrt(1.0 + dot(_159, _159)), 0.0, 10000.0);
        break;
    } while(false);
    vec4 sampled_1 = texture(tex0, vUv);
    vec3 _65 = sampled_1.xyz;
    vec3 _181 = abs(_65);
    vec3 _183 = _181 * vec3(0.077399380505084991455078125);
    vec3 _188 = pow((_181 + vec3(0.054999999701976776123046875)) * vec3(0.947867333889007568359375), vec3(2.400000095367431640625));
    float _175;
    if (_181.x <= 0.040449999272823333740234375)
    {
        _175 = _183.x;
    }
    else
    {
        _175 = _188.x;
    }
    float _176;
    if (_181.y <= 0.040449999272823333740234375)
    {
        _176 = _183.y;
    }
    else
    {
        _176 = _188.y;
    }
    float _177;
    if (_181.z <= 0.040449999272823333740234375)
    {
        _177 = _183.z;
    }
    else
    {
        _177 = _188.z;
    }
    rhi_FragColor = vec4(vec3(ivec3(sign(_65))) * vec3(_175, _176, _177), _151);
}

