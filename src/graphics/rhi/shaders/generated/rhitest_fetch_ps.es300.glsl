#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из RhiTestFetch.slang (PSFetch), не править
precision mediump float;
precision highp int;

layout(std140) uniform RhiTestSlots
{
    highp vec4 gSlotValue;
} RhiTestSlots_1;

uniform highp sampler2D tex0;
uniform highp usampler2D tex1;
uniform highp usampler2D tex2;
uniform highp sampler2D tex9;
uniform highp sampler2DShadow tex10;

layout(location = 0) out highp vec4 rhi_FragColor;

void main()
{
    highp vec4 sampled = texelFetch(tex0, ivec2(2, 1), 0);
    highp vec4 values[7];
    values[0] = vec4(sampled.x - 100000.0, sampled.y, sampled.z * 1000.0, sampled.w);
    uvec4 sampled_1 = texelFetch(tex1, ivec2(1, 2), 0);
    uint _47 = sampled_1.x;
    values[1] = vec4(float(_47 & 255u), float((_47 >> uint(8)) & 255u), float((_47 >> uint(16)) & 255u), float(_47 >> uint(24)));
    uvec4 sampled_2 = texelFetch(tex2, ivec2(3, 0), 0);
    uint _71 = sampled_2.x;
    uvec4 sampled_3 = texelFetch(tex2, ivec2(0, 1), 0);
    uint _76 = sampled_3.x;
    values[2] = vec4(float(_71 & 255u), float(_71 >> uint(8)), float(_76 & 255u), float(_76 >> uint(8)));
    values[3] = texelFetch(tex0, ivec2(0), 0);
    values[4] = texelFetch(tex9, ivec2(0), 0);
    values[5] = RhiTestSlots_1.gSlotValue;
    values[6] = vec4(texture(tex10, vec3(vec2(0.5, 0.125), 0.5)), 0.0, 0.0, 1.0);
    rhi_FragColor = values[min(int(gl_FragCoord.x), 6)];
}

