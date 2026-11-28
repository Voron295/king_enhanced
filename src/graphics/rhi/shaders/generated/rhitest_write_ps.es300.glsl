#version 300 es
// Сгенерировано tools/shaders/build_shaders.py из RhiTest.slang (PSWrite), не править
precision mediump float;
precision highp int;

in highp vec2 vUv;
layout(location = 0) out highp vec4 rhi_FragColor;
layout(location = 1) out highp vec4 rhi_FragColor1;
layout(location = 2) out highp vec4 rhi_FragColor2;
layout(location = 3) out highp vec4 rhi_FragColor3;

void main()
{
    rhi_FragColor = vec4(vUv, 0.20000000298023223876953125, 0.800000011920928955078125);
    rhi_FragColor1 = vec4(0.20000000298023223876953125, 0.4000000059604644775390625, 0.60000002384185791015625, 0.3333333432674407958984375);
    rhi_FragColor2 = vec4(1.5, 0.25, 2.0, 1.0);
    rhi_FragColor3 = vec4(-1.5, 0.125, 100.0, 0.5);
}

