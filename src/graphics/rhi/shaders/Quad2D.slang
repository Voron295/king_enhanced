// Программы 2D: Sprite2D, Color2D, Line2D. Варианты Linear рисуют в цель света:
// цвет, заданный в гамме, пишется линейным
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

float4 SpriteColor(VSOut i) {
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

float4 LinearColor(float4 color) {
    return float4(SrgbToLinear(color.rgb), color.a);
}

[shader("fragment")]
float4 PSTextured(VSOut i) : SV_Target {
    return SpriteColor(i);
}

[shader("fragment")]
float4 PSTexturedLinear(VSOut i) : SV_Target {
    return LinearColor(SpriteColor(i));
}

// Цвет, умноженный на альфу: в линейный переводится исходный
[shader("fragment")]
float4 PSPremultipliedLinear(VSOut i) : SV_Target {
    float4 color = SpriteColor(i);
    float alpha  = max(color.a, 0.0001);
    return float4(SrgbToLinear(saturate(color.rgb / alpha)) * color.a, color.a);
}

[shader("fragment")]
float4 PSColored(VSOut i) : SV_Target {
    return i.color;
}

[shader("fragment")]
float4 PSColoredLinear(VSOut i) : SV_Target {
    return LinearColor(i.color);
}

// Ширина сглаженного края отрезка в пикселях цели: меньше - чётче и ступенчатее
static const float kLineEdge = 0.65;

// Отрезок с круглыми концами: uv - точка вдоль и поперёк от его середины,
// uvBounds - половина длины и радиус, всё в пикселях кадра
float4 LineColor(VSOut i) {
    float2 beyond = float2(max(abs(i.uv.x) - i.uvBounds.x, 0.0), i.uv.y);
    float dist    = length(beyond) - i.uvBounds.y;
    // Цель бывает мельче кадра, её пиксель тогда больше пикселя кадра
    float edge    = length(float2(ddx(i.uv.y), ddy(i.uv.y))) * kLineEdge;
    float cover   = saturate(0.5 - dist / edge);
    return float4(i.color.rgb, i.color.a * cover);
}

[shader("fragment")]
float4 PSLine(VSOut i) : SV_Target {
    return LineColor(i);
}

[shader("fragment")]
float4 PSLineLinear(VSOut i) : SV_Target {
    return LinearColor(LineColor(i));
}
