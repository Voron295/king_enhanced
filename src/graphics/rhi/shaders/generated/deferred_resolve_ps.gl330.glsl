#version 330
// Сгенерировано tools/shaders/build_shaders.py из DeferredLight.slang (PSResolve), не править

struct _Array_std140_vector_int_4_2
{
    ivec4 data[2];
};

layout(std140) uniform DeferredLighting
{
    vec4 gProjection;
    vec4 gDepthParams;
    vec4 gViewport;
    vec4 gTargetSize;
    vec4 gTonemap;
    ivec4 gLightCount;
    vec4 gClusters;
    _Array_std140_vector_int_4_2 gDirectional;
    vec4 gWet;
} DeferredLighting_1;

uniform sampler2D tex0;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    vec4 sampled = texture(tex0, vUv);
    vec3 _161 = max(sampled.xyz, vec3(0.0)) * DeferredLighting_1.gTonemap.x;
    vec3 _165;
    do
    {
        float _173 = max(_161.x, max(_161.y, _161.z));
        if (_173 <= 1.0)
        {
            _165 = _161;
            break;
        }
        _165 = mix(_161 / vec3(_173), vec3(1.0), vec3(1.0 - (1.0 / ((0.5 * (_173 - 1.0)) + 1.0))));
        break;
    } while(false);
    vec3 _226 = clamp(_165, vec3(0.0), vec3(1.0));
    vec3 _194 = _226 * 12.9200000762939453125;
    vec3 _198 = (pow(_226, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
    float _188;
    if (_226.x <= 0.003130800090730190277099609375)
    {
        _188 = _194.x;
    }
    else
    {
        _188 = _198.x;
    }
    float _189;
    if (_226.y <= 0.003130800090730190277099609375)
    {
        _189 = _194.y;
    }
    else
    {
        _189 = _198.y;
    }
    float _190;
    if (_226.z <= 0.003130800090730190277099609375)
    {
        _190 = _194.z;
    }
    else
    {
        _190 = _198.z;
    }
    rhi_FragColor = vec4(vec3(_188, _189, _190), 1.0);
}

