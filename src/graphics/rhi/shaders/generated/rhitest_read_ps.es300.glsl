#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из RhiTest.slang (PSRead), не править
precision mediump float;
precision highp int;

uniform highp sampler2D tex0;
uniform highp sampler2DShadow tex1;
uniform highp sampler2DArrayShadow tex2;
uniform highp samplerCube tex3;
uniform highp sampler2DArray tex4;
uniform highp sampler2D tex5;
uniform highp sampler2D tex6;
uniform highp sampler2D tex7;
uniform highp samplerCube tex8;

layout(location = 0) out highp vec4 rhi_FragColor;

void main()
{
    highp vec4 values[16];
    values[0] = vec4(texture(tex0, vec2(0.5)).x, 0.0, 0.0, 1.0);
    values[1] = vec4(texture(tex1, vec3(vec2(0.5), 0.20000000298023223876953125)), 0.0, 0.0, 1.0);
    values[2] = vec4(texture(tex1, vec3(vec2(0.5), 0.300000011920928955078125)), 0.0, 0.0, 1.0);
    values[3] = vec4(texture(tex2, vec4(vec3(0.5, 0.5, 1.0), 0.699999988079071044921875)), 0.0, 0.0, 1.0);
    values[4] = vec4(texture(tex2, vec4(vec3(0.5, 0.5, 1.0), 0.800000011920928955078125)), 0.0, 0.0, 1.0);
    values[5] = vec4(texture(tex2, vec4(vec3(0.5, 0.5, 0.0), 0.449999988079071044921875)), 0.0, 0.0, 1.0);
    values[6] = texture(tex3, vec3(1.0, 0.75, 0.75));
    values[7] = texture(tex3, vec3(0.0, -1.0, 0.0));
    values[8] = texture(tex3, vec3(0.0, 0.0, 1.0));
    values[9] = texture(tex4, vec3(0.5, 0.5, 2.0));
    values[10] = texture(tex4, vec3(0.5, 0.5, 1.0));
    values[11] = texture(tex5, vec2(0.5));
    values[12] = texture(tex6, vec2(0.5));
    values[13] = texture(tex7, vec2(0.5));
    values[14] = textureLod(tex8, vec3(0.0, 0.0, 1.0), 1.0);
    values[15] = textureLod(tex8, vec3(-1.0, 0.0, 0.0), 2.0);
    rhi_FragColor = values[min(int(gl_FragCoord.x), 15)];
}

