#version 330
// Сгенерировано tools/shaders/build_shaders.py из EnvProbe.slang (PSEnvFarSplit), не править

layout(std140) uniform EnvFilter
{
    ivec4 gFilterFace;
    vec4 gFilterParams;
    vec4 gTransferDepth;
    vec4 gFarSplit;
} EnvFilter_1;

uniform samplerCube tex1;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    vec3 _166;
    vec3 _167;
    vec3 _168;
    if (EnvFilter_1.gFilterFace.x == 0)
    {
        _166 = vec3(1.0, 0.0, 0.0);
        _167 = vec3(0.0, 0.0, -1.0);
        _168 = vec3(0.0, 1.0, 0.0);
    }
    else
    {
        if (EnvFilter_1.gFilterFace.x == 1)
        {
            _166 = vec3(-1.0, 0.0, 0.0);
            _167 = vec3(0.0, 0.0, 1.0);
            _168 = vec3(0.0, 1.0, 0.0);
        }
        else
        {
            if (EnvFilter_1.gFilterFace.x == 2)
            {
                _166 = vec3(0.0, 1.0, 0.0);
                _167 = vec3(1.0, 0.0, 0.0);
                _168 = vec3(0.0, 0.0, -1.0);
            }
            else
            {
                if (EnvFilter_1.gFilterFace.x == 3)
                {
                    _166 = vec3(0.0, -1.0, 0.0);
                    _167 = vec3(1.0, 0.0, 0.0);
                    _168 = vec3(0.0, 0.0, 1.0);
                }
                else
                {
                    if (EnvFilter_1.gFilterFace.x == 5)
                    {
                        _166 = vec3(0.0, 0.0, -1.0);
                        _167 = vec3(-1.0, 0.0, 0.0);
                    }
                    else
                    {
                        _166 = vec3(0.0, 0.0, 1.0);
                        _167 = vec3(1.0, 0.0, 0.0);
                    }
                    _168 = vec3(0.0, 1.0, 0.0);
                }
            }
        }
    }
    vec4 sampled = textureLod(tex1, normalize((_166 + (_167 * ((vUv.x * 2.0) - 1.0))) + (_168 * (1.0 - (vUv.y * 2.0)))), 0.0);
    float _144 = clamp(1.0 - ((EnvFilter_1.gFarSplit.x - sampled.w) * EnvFilter_1.gFarSplit.y), 0.0, 1.0);
    rhi_FragColor = vec4(sampled.xyz * _144, _144);
}

