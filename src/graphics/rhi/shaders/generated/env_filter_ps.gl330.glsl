#version 330
// Сгенерировано tools/shaders/build_shaders.py из EnvProbe.slang (PSEnvFilter), не править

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
    do
    {
        vec3 _313;
        vec3 _314;
        vec3 _315;
        if (EnvFilter_1.gFilterFace.x == 0)
        {
            _313 = vec3(1.0, 0.0, 0.0);
            _314 = vec3(0.0, 0.0, -1.0);
            _315 = vec3(0.0, 1.0, 0.0);
        }
        else
        {
            if (EnvFilter_1.gFilterFace.x == 1)
            {
                _313 = vec3(-1.0, 0.0, 0.0);
                _314 = vec3(0.0, 0.0, 1.0);
                _315 = vec3(0.0, 1.0, 0.0);
            }
            else
            {
                if (EnvFilter_1.gFilterFace.x == 2)
                {
                    _313 = vec3(0.0, 1.0, 0.0);
                    _314 = vec3(1.0, 0.0, 0.0);
                    _315 = vec3(0.0, 0.0, -1.0);
                }
                else
                {
                    if (EnvFilter_1.gFilterFace.x == 3)
                    {
                        _313 = vec3(0.0, -1.0, 0.0);
                        _314 = vec3(1.0, 0.0, 0.0);
                        _315 = vec3(0.0, 0.0, 1.0);
                    }
                    else
                    {
                        if (EnvFilter_1.gFilterFace.x == 5)
                        {
                            _313 = vec3(0.0, 0.0, -1.0);
                            _314 = vec3(-1.0, 0.0, 0.0);
                        }
                        else
                        {
                            _313 = vec3(0.0, 0.0, 1.0);
                            _314 = vec3(1.0, 0.0, 0.0);
                        }
                        _315 = vec3(0.0, 1.0, 0.0);
                    }
                }
            }
        }
        vec3 _148 = normalize((_313 + (_314 * ((vUv.x * 2.0) - 1.0))) + (_315 * (1.0 - (vUv.y * 2.0))));
        if (EnvFilter_1.gFilterFace.y <= 0)
        {
            rhi_FragColor = textureLod(tex1, _148, EnvFilter_1.gFilterParams.x);
            break;
        }
        float _158 = max(EnvFilter_1.gFilterParams.y, 0.001000000047497451305389404296875);
        float _160 = _158 * _158;
        vec3 helper;
        if (abs(_148.y) < 0.999000012874603271484375)
        {
            helper = vec3(0.0, 1.0, 0.0);
        }
        else
        {
            helper = vec3(1.0, 0.0, 0.0);
        }
        vec3 _174 = normalize(cross(helper, _148));
        vec3 _175 = cross(_148, _174);
        int k = 0;
        vec3 sum = vec3(0.0);
        float weight = 0.0;
        float _180 = float(EnvFilter_1.gFilterFace.y);
        float _181 = _160 - 1.0;
        for (;;)
        {
            if (!(k < 128))
            {
                break;
            }
            if (k >= EnvFilter_1.gFilterFace.y)
            {
                break;
            }
            float _194 = (float(k) + 0.5) / _180;
            float phi = 6.283185482025146484375 * fract(float(k) * 0.61803400516510009765625);
            float _206 = sqrt((1.0 - _194) / (1.0 + (_181 * _194)));
            float _210 = sqrt(clamp(1.0 - (_206 * _206), 0.0, 1.0));
            vec3 _220 = normalize(((_174 * (_210 * cos(phi))) + (_175 * (_210 * sin(phi)))) + (_148 * _206));
            vec3 light = (_220 * (2.0 * dot(_148, _220))) - _148;
            float _225 = dot(_148, light);
            if (_225 > 0.0)
            {
                float _228 = clamp(_206, 0.0, 1.0);
                float d = ((_228 * _228) * _181) + 1.0;
                sum += (textureLod(tex1, light, clamp((0.5 * log2((1.0 / (_180 * max((_160 / ((3.1415927410125732421875 * d) * d)) * 0.25, 9.9999999747524270787835121154785e-07))) / EnvFilter_1.gFilterParams.z)) + 1.0, 0.0, EnvFilter_1.gFilterParams.w)).xyz * _225);
                weight += _225;
            }
            k++;
            continue;
        }
        if (weight > 0.0)
        {
            helper = sum / vec3(weight);
        }
        else
        {
            helper = textureLod(tex1, _148, EnvFilter_1.gFilterParams.x).xyz;
        }
        rhi_FragColor = vec4(helper, 1.0);
        break;
    } while(false);
}

