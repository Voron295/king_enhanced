// Самотест RHI: цели нескольких форматов, глубина для выборки, куб, массив,
// сравнение с глубиной, виды sRGB. Ожидаемые значения - RhiSelfTest.cpp
#include "Common.slang"

struct VSOut {
    float4 pos : SV_Position;
    float2 uv : TEXCOORD0;
};

// Полноэкранный треугольник по номеру вершины; uv - от верхнего левого угла цели
VSOut FullScreen(uint id, float z) {
    VSOut o;
    float2 uv = float2((id << 1) & 2, id & 2);
    o.uv      = uv;
    o.pos     = RhiPosition(float4(uv * float2(2.0, -2.0) + float2(-1.0, 1.0), z, 1.0));
    return o;
}

[shader("vertex")]
VSOut VSTest(uint id : SV_VertexID) {
    return FullScreen(id, 0.25);
}

// За дальней плоскостью: виден только без отсечения по глубине
[shader("vertex")]
VSOut VSFar(uint id : SV_VertexID) {
    return FullScreen(id, 1.5);
}

struct WriteOut {
    float4 c0 : SV_Target0;
    float4 c1 : SV_Target1;
    float4 c2 : SV_Target2;
    float4 c3 : SV_Target3;
};

// Значения точно представимы в форматах целей самотеста
[shader("fragment")]
WriteOut PSWrite(VSOut i) {
    WriteOut o;
    o.c0 = float4(i.uv, 0.2, 0.8);
    o.c1 = float4(0.2, 0.4, 0.6, 1.0 / 3.0);
    o.c2 = float4(1.5, 0.25, 2.0, 1.0);
    o.c3 = float4(-1.5, 0.125, 100.0, 0.5);
    return o;
}

RHI_TEXTURE2D_FLOAT(tex0, 0);
RHI_TEXTURE2D_SHADOW(tex1, 1);
RHI_TEXTURE2D_ARRAY_SHADOW(tex2, 2);
RHI_TEXTURE_CUBE(tex3, 3);
RHI_TEXTURE2D_ARRAY(tex4, 4);
RHI_TEXTURE2D(tex5, 5);
RHI_TEXTURE2D(tex6, 6);
RHI_TEXTURE2D(tex7, 7);
// Куб RGBA16F с мипами: выборка из уровня
RHI_TEXTURE_CUBE(tex8, 8);

// Пиксель x строки - проверка номер x. Все выборки - в общем потоке управления
[shader("fragment")]
float4 PSRead(VSOut i) : SV_Target {
    const float2 center = float2(0.5, 0.5);
    float4 values[16];
    values[0]  = float4(RHI_SAMPLE(tex0, center), 0.0, 0.0, 1.0);
    values[1]  = float4(RHI_SAMPLE_CMP(tex1, center, 0.2), 0.0, 0.0, 1.0);
    values[2]  = float4(RHI_SAMPLE_CMP(tex1, center, 0.3), 0.0, 0.0, 1.0);
    values[3]  = float4(RHI_SAMPLE_CMP(tex2, float3(center, 1.0), 0.7), 0.0, 0.0, 1.0);
    values[4]  = float4(RHI_SAMPLE_CMP(tex2, float3(center, 1.0), 0.8), 0.0, 0.0, 1.0);
    values[5]  = float4(RHI_SAMPLE_CMP(tex2, float3(center, 0.0), 0.45), 0.0, 0.0, 1.0);
    values[6]  = RHI_SAMPLE(tex3, float3(1.0, 0.75, 0.75));
    values[7]  = RHI_SAMPLE(tex3, float3(0.0, -1.0, 0.0));
    values[8]  = RHI_SAMPLE(tex3, float3(0.0, 0.0, 1.0));
    values[9]  = RHI_SAMPLE(tex4, float3(center, 2.0));
    values[10] = RHI_SAMPLE(tex4, float3(center, 1.0));
    values[11] = RHI_SAMPLE(tex5, center);
    values[12] = RHI_SAMPLE(tex6, center);
    values[13] = RHI_SAMPLE(tex7, center);
    values[14] = RHI_SAMPLE_LEVEL(tex8, float3(0.0, 0.0, 1.0), 1.0);
    values[15] = RHI_SAMPLE_LEVEL(tex8, float3(-1.0, 0.0, 0.0), 2.0);
    return values[min(int(i.pos.x), 15)];
}
