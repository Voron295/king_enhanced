#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из Quad2D.slang (PSCapture), не править
precision mediump float;
precision highp int;

struct _Array_std140_vector_float_4_64
{
    highp vec4 data[64];
};

layout(std140) uniform Capture
{
    highp vec4 gCaptureParams;
    _Array_std140_vector_float_4_64 gCaptureWobble;
} Capture_1;

uniform highp sampler2D spriteTex;

in highp vec2 vUv;
layout(location = 0) out highp vec4 rhi_FragColor;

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
    int _152 = min(row, 255);
    int _162 = min(col, 255);
    int x = int(floor(vUv.x)) + (2 * int(Capture_1.gCaptureWobble.data[_152 >> 2][_152 & 3] + Capture_1.gCaptureWobble.data[_162 >> 2][_162 & 3]));
    int y = int(floor(vUv.y));
    highp vec3 color;
    if (all(lessThan(uvec2(uint(x), uint(y)), uvec2(uvec2(textureSize(spriteTex, 0))))))
    {
        color = texelFetch(spriteTex, ivec2(x, y), 0).xyz;
    }
    else
    {
        color = vec3(0.0);
    }
    rhi_FragColor = vec4(min(floor(color * 16.0) * vec3(0.066666670143604278564453125), vec3(1.0)), 1.0);
}

