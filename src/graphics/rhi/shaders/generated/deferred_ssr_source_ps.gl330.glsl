#version 330
// Сгенерировано tools/shaders/build_shaders.py из DeferredReflect.slang (PSSsrSource), не править

struct _Array_std140_vector_float_4_4
{
    vec4 data[4];
};

struct _Array_std140_vector_float_4_3
{
    vec4 data[3];
};

struct SsrSource_std140
{
    _Array_std140_vector_float_4_3 worldToView;
    vec4 projection;
    vec4 viewport;
    vec4 target;
    vec4 params;
    vec4 fade;
};

layout(std140) uniform DeferredReflect
{
    vec4 gProjection;
    vec4 gDepthParams;
    vec4 gViewport;
    vec4 gTargetSize;
    _Array_std140_vector_float_4_4 gViewToWorld;
    vec4 gProbe;
    vec4 gBoxMin;
    vec4 gBoxMax;
    vec4 gFarProbe;
    vec4 gPaint;
    vec4 gWet;
    vec4 gPuddle;
    vec4 gStretch;
    SsrSource_std140 gSsr;
    vec4 gSsrBlur;
} DeferredReflect_1;

uniform sampler2D tex3;
uniform sampler2D tex0;

in vec2 vUv;
layout(location = 0) out vec4 rhi_FragColor;

void main()
{
    rhi_FragColor = vec4(texture(tex0, vUv).xyz, DeferredReflect_1.gDepthParams.y / (texture(tex3, vUv).x - DeferredReflect_1.gDepthParams.x));
}

