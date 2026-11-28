#version 330
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSCaptureHdr), не править

struct _Array_std140_vector_float_4_64
{
    vec4 data[64];
};

layout(std140) uniform Capture
{
    vec4 gCaptureParams;
    _Array_std140_vector_float_4_64 gCaptureWobble;
} Capture_1;

uniform sampler2D spriteTex;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    int col = int(gl_FragCoord.x);
    int row = int(gl_FragCoord.y);
    int tick = int(Capture_1.gCaptureParams.x);
    int _46 = tick + row;
    bool _7;
    if ((_46 - 2 * (_46 / 2)) != 0)
    {
        _7 = true;
    }
    else
    {
        int _52 = (col + tick) / 2;
        _7 = (_52 - 2 * (_52 / 2)) != 0;
    }
    if (_7)
    {
        discard;
    }
    int _265 = min(row, 255);
    int _275 = min(col, 255);
    int x = int(floor(vUv.x)) + (2 * int(Capture_1.gCaptureWobble.data[_265 >> 2][_265 & 3] + Capture_1.gCaptureWobble.data[_275 >> 2][_275 & 3]));
    int y = int(floor(vUv.y));
    vec3 color;
    if (all(lessThan(uvec2(uint(x), uint(y)), uvec2(uvec2(textureSize(spriteTex, 0))))))
    {
        color = texelFetch(spriteTex, ivec2(x, y), 0).xyz;
    }
    else
    {
        color = vec3(0.0);
    }
    vec3 _286 = max(color, vec3(0.0)) * Capture_1.gCaptureParams.y;
    vec3 _290;
    do
    {
        float _298 = max(_286.x, max(_286.y, _286.z));
        if (_298 <= 1.0)
        {
            _290 = _286;
            break;
        }
        _290 = mix(_286 / vec3(_298), vec3(1.0), vec3(1.0 - (1.0 / ((0.5 * (_298 - 1.0)) + 1.0))));
        break;
    } while(false);
    vec3 _351 = clamp(_290, vec3(0.0), vec3(1.0));
    vec3 _319 = _351 * 12.9200000762939453125;
    vec3 _323 = (pow(_351, vec3(0.4166666567325592041015625)) * 1.05499994754791259765625) - vec3(0.054999999701976776123046875);
    float _313;
    if (_351.x <= 0.003130800090730190277099609375)
    {
        _313 = _319.x;
    }
    else
    {
        _313 = _323.x;
    }
    float _314;
    if (_351.y <= 0.003130800090730190277099609375)
    {
        _314 = _319.y;
    }
    else
    {
        _314 = _323.y;
    }
    float _315;
    if (_351.z <= 0.003130800090730190277099609375)
    {
        _315 = _319.z;
    }
    else
    {
        _315 = _323.z;
    }
    rhi_FragColor = vec4(min(floor(vec3(_313, _314, _315) * 16.0) * vec3(0.066666670143604278564453125), vec3(1.0)), 1.0);
}

