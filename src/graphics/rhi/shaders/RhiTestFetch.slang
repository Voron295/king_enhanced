// Самотест RHI: чтение по текселю из текстур RGBA32F, R32UI и R16UI, старшие
// слоты текстур и констант, сравнение с линейным фильтром. Ожидаемые значения -
// RhiSelfTest.cpp
#include "Common.slang"

struct VSOut {
    float4 pos : SV_Position;
    float2 uv : TEXCOORD0;
};

RHI_DATA2D(tex0, 0);
RHI_DATA2D_UINT(tex1, 1);
RHI_DATA2D_UINT(tex2, 2);
// rhi::kRhiTestTextureSlot, kRhiTestShadowSlot, kRhiTestConstantSlot
RHI_DATA2D(tex9, 9);
RHI_TEXTURE2D_SHADOW(tex10, 10);

cbuffer RhiTestSlots : register(b7) {
    float4 gSlotValue;
};

// Пиксель x строки - проверка номер x. Целые идут байтами, чтобы точно лечь в
// цель RGBA16F; float сверяется после вычитания слагаемого, которого не
// выдержала бы половинная точность
[shader("fragment")]
float4 PSFetch(VSOut i) : SV_Target {
    float4 values[7];
    float4 wide = RHI_FETCH(tex0, 2, 1);
    values[0]   = float4(wide.x - 100000.0, wide.y, wide.z * 1000.0, wide.w);
    uint word   = RHI_FETCH(tex1, 1, 2);
    values[1]   = float4(float(word & 255u), float((word >> 8) & 255u), float((word >> 16) & 255u), float(word >> 24));
    uint low    = RHI_FETCH(tex2, 3, 0);
    uint high   = RHI_FETCH(tex2, 0, 1);
    values[2]   = float4(float(low & 255u), float(low >> 8), float(high & 255u), float(high >> 8));
    values[3]   = RHI_FETCH(tex0, 0, 0);
    values[4]   = RHI_FETCH(tex9, 0, 0);
    values[5]   = gSlotValue;
    // Граница текселей 1 и 2 строки 0 глубины 4 x 4: половина выборок проходит
    values[6] = float4(RHI_SAMPLE_CMP(tex10, float2(0.5, 0.125), 0.5), 0.0, 0.0, 1.0);
    return values[min(int(i.pos.x), 6)];
}
