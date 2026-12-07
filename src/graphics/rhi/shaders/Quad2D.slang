// Программы 2D: Sprite2D, Color2D, Line2D
#include "Common.slang"

struct VSIn {
    [[vk::location(0)]] float2 pos : POSITION;
    [[vk::location(4)]] float2 uv : TEXCOORD0;
    [[vk::location(2)]] float4 color : COLOR0;
    [[vk::location(5)]] float4 uvBounds : TEXCOORD1;
};

struct VSOut {
    float4 pos : SV_Position;
    float2 uv : TEXCOORD0;
    float4 color : COLOR0;
    float4 uvBounds : TEXCOORD1;
};

[shader("vertex")]
VSOut VSMain(VSIn i) {
    VSOut o;
    o.pos      = RhiPosition(float4(i.pos, 0.0, 1.0));
    o.uv       = i.uv;
    o.color    = i.color;
    o.uvBounds = i.uvBounds;
    return o;
}

RHI_TEXTURE2D(spriteTex, 0);

[shader("fragment")]
float4 PSTextured(VSOut i) : SV_Target {
    // Увеличенный тексель остаётся одноцветным; сглаживается только полоска
    // шириной в пиксель экрана на границе соседних текселей
    float2 size;
    spriteTex.GetDimensions(size.x, size.y);
    float2 texel = i.uv * size;
    float2 seam  = floor(texel + 0.5);
    float2 uv    = (seam + clamp((texel - seam) / fwidth(texel), -0.5, 0.5)) / size;
    // У края вырезанного куска соседние пиксели текстуры не захватываются
    uv = clamp(uv, i.uvBounds.xy, i.uvBounds.zw);
    return RHI_SAMPLE(spriteTex, uv) * i.color;
}

[shader("fragment")]
float4 PSColored(VSOut i) : SV_Target {
    return i.color;
}

// Ширина сглаженного края отрезка в пикселях цели: меньше - чётче и ступенчатее
static const float kLineEdge = 0.65;

// Отрезок с круглыми концами: uv - точка вдоль и поперёк от его середины,
// uvBounds - половина длины и радиус, всё в пикселях кадра
[shader("fragment")]
float4 PSLine(VSOut i) : SV_Target {
    float2 beyond = float2(max(abs(i.uv.x) - i.uvBounds.x, 0.0), i.uv.y);
    float dist    = length(beyond) - i.uvBounds.y;
    // Цель бывает мельче кадра, её пиксель тогда больше пикселя кадра
    float edge    = length(float2(ddx(i.uv.y), ddy(i.uv.y))) * kLineEdge;
    float cover   = saturate(0.5 - dist / edge);
    return float4(i.color.rgb, i.color.a * cover);
}
