// Вывод кадра: Frame, FrameSharp. Полноэкранный треугольник по номеру вершины
#include "Common.slang"

struct VSOut {
    float4 pos : SV_Position;
    float2 uv : TEXCOORD0;
};

[shader("vertex")]
VSOut VSMain(uint id : SV_VertexID) {
    VSOut o;
    float2 uv = float2((id << 1) & 2, id & 2);
    o.uv      = uv;
    o.pos     = RhiPosition(float4(uv * float2(2.0, -2.0) + float2(-1.0, 1.0), 0.0, 1.0));
    return o;
}

RHI_TEXTURE2D(frameTex, 0);

[shader("fragment")]
float4 PSMain(VSOut i) : SV_Target {
    return float4(RHI_SAMPLE(frameTex, i.uv).rgb, 1.0);
}

[shader("fragment")]
float4 PSSharp(VSOut i) : SV_Target {
    // Сглаживается только полоска шириной в пиксель экрана на границе текселей
    float2 size;
    frameTex.GetDimensions(size.x, size.y);
    float2 texel = i.uv * size;
    float2 seam  = floor(texel + 0.5);
    float2 uv    = (seam + clamp((texel - seam) / fwidth(texel), -0.5, 0.5)) / size;
    return float4(RHI_SAMPLE(frameTex, uv).rgb, 1.0);
}
