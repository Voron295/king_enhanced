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
    vec3 _174 = max(sampled.xyz, vec3(0.0)) * DeferredLighting_1.gTonemap.x;
    vec3 _180;
    do
    {
        float _188 = max(_174.x, max(_174.y, _174.z));
        if (_188 <= DeferredLighting_1.gTonemap.y)
        {
            _180 = _174;
            break;
        }
        float _191 = 1.0 - DeferredLighting_1.gTonemap.y;
        float _197 = 1.0 - ((_191 * _191) / max((_188 - DeferredLighting_1.gTonemap.y) + _191, 9.9999999747524270787835121154785e-07));
        _180 = mix(_174 * (_197 / _188), vec3(_197), vec3(1.0 - (1.0 / ((DeferredLighting_1.gTonemap.z * (_188 - _197)) + 1.0))));
        break;
    } while(false);
    vec3 _249 = clamp(_180, vec3(0.0), vec3(1.0));
    vec3 _217 = _249 * 12.9200000762939453125;
    vec3 _221 = (pow(_249, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
    float _211;
    if (_249.x <= 0.003130800090730190277099609375)
    {
        _211 = _217.x;
    }
    else
    {
        _211 = _221.x;
    }
    float _212;
    if (_249.y <= 0.003130800090730190277099609375)
    {
        _212 = _217.y;
    }
    else
    {
        _212 = _221.y;
    }
    float _213;
    if (_249.z <= 0.003130800090730190277099609375)
    {
        _213 = _217.z;
    }
    else
    {
        _213 = _221.z;
    }
    rhi_FragColor = vec4(vec3(_211, _212, _213), 1.0);
}

