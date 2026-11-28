#version 330
// Сгенерировано tools/shaders/build_shaders.py из EnvProbe.slang (PSEnvFarFill), не править

layout(std140) uniform EnvFilter
{
    ivec4 gFilterFace;
    vec4 gFilterParams;
    vec4 gTransferDepth;
    vec4 gFarSplit;
} EnvFilter_1;

uniform samplerCube tex1;
uniform samplerCube tex3;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    vec3 _246;
    vec3 _247;
    vec3 _248;
    if (EnvFilter_1.gFilterFace.x == 0)
    {
        _246 = vec3(1.0, 0.0, 0.0);
        _247 = vec3(0.0, 0.0, -1.0);
        _248 = vec3(0.0, 1.0, 0.0);
    }
    else
    {
        if (EnvFilter_1.gFilterFace.x == 1)
        {
            _246 = vec3(-1.0, 0.0, 0.0);
            _247 = vec3(0.0, 0.0, 1.0);
            _248 = vec3(0.0, 1.0, 0.0);
        }
        else
        {
            if (EnvFilter_1.gFilterFace.x == 2)
            {
                _246 = vec3(0.0, 1.0, 0.0);
                _247 = vec3(1.0, 0.0, 0.0);
                _248 = vec3(0.0, 0.0, -1.0);
            }
            else
            {
                if (EnvFilter_1.gFilterFace.x == 3)
                {
                    _246 = vec3(0.0, -1.0, 0.0);
                    _247 = vec3(1.0, 0.0, 0.0);
                    _248 = vec3(0.0, 0.0, 1.0);
                }
                else
                {
                    if (EnvFilter_1.gFilterFace.x == 5)
                    {
                        _246 = vec3(0.0, 0.0, -1.0);
                        _247 = vec3(-1.0, 0.0, 0.0);
                    }
                    else
                    {
                        _246 = vec3(0.0, 0.0, 1.0);
                        _247 = vec3(1.0, 0.0, 0.0);
                    }
                    _248 = vec3(0.0, 1.0, 0.0);
                }
            }
        }
    }
    vec3 _245 = normalize((_246 + (_247 * ((vUv.x * 2.0) - 1.0))) + (_248 * (1.0 - (vUv.y * 2.0))));
    int level = 1;
    vec4 sum = textureLod(tex1, _245, 0.0);
    bool _14;
    for (;;)
    {
        if (!(level <= 10))
        {
            break;
        }
        if (float(level) > EnvFilter_1.gFilterParams.w)
        {
            _14 = true;
        }
        else
        {
            _14 = sum.w >= 1.0;
        }
        if (_14)
        {
            break;
        }
        vec4 sampled = textureLod(tex1, _245, float(level));
        float _187 = sampled.w;
        if (_187 > 0.001000000047497451305389404296875)
        {
            sum += (vec4(sampled.xyz / vec3(_187), 1.0) * ((1.0 - sum.w) * clamp(_187 * 4.0, 0.0, 1.0)));
        }
        level++;
        continue;
    }
    rhi_FragColor = vec4(sum.xyz + (textureLod(tex3, _245, 0.0).xyz * clamp(1.0 - sum.w, 0.0, 1.0)), 1.0);
}

