// Различия целей. RHI_GL задаёт tools/shaders/build_shaders.py: 1 - SPIR-V, из
// которого получаются GLSL 330 и GLSL ES 300, 0 - HLSL для D3D11

#if RHI_GL
// В GL нет привязки по номеру: текстура программы - комбинированный сэмплер,
// DeviceGL находит его по имени
#define RHI_TEXTURE2D(name, slot) Sampler2D name
#define RHI_SAMPLE(name, uv) name.Sample(uv)
#else
#define RHI_TEXTURE2D(name, slot) Texture2D name : register(t##slot); SamplerState name##Sampler : register(s##slot)
#define RHI_SAMPLE(name, uv) name.Sample(name##Sampler, uv)
#endif

// Глубина как текстура (float), массивы, кубы и сравнение с глубиной (тени). В GL
// у Slang 2024.13 нет готовых типов сэмплеров сравнения
#if RHI_GL
typealias RhiSampler2DShadow      = __TextureImpl<float, __Shape2D, 0, 0, 0, 0, 1, 1, 0>;
typealias RhiSampler2DArrayShadow = __TextureImpl<float, __Shape2D, 1, 0, 0, 0, 1, 1, 0>;
#define RHI_TEXTURE2D_FLOAT(name, slot) Sampler2D<float> name
#define RHI_TEXTURE2D_ARRAY(name, slot) Sampler2DArray name
#define RHI_TEXTURE_CUBE(name, slot) SamplerCube name
#define RHI_TEXTURE2D_SHADOW(name, slot) RhiSampler2DShadow name
#define RHI_TEXTURE2D_ARRAY_SHADOW(name, slot) RhiSampler2DArrayShadow name
#define RHI_SAMPLE_CMP(name, uv, ref) name.SampleCmp(uv, ref)
#define RHI_SAMPLE_LEVEL(name, uv, lod) name.SampleLevel(uv, lod)
#else
#define RHI_TEXTURE2D_FLOAT(name, slot) Texture2D<float> name : register(t##slot); SamplerState name##Sampler : register(s##slot)
#define RHI_TEXTURE2D_ARRAY(name, slot) Texture2DArray name : register(t##slot); SamplerState name##Sampler : register(s##slot)
#define RHI_TEXTURE_CUBE(name, slot) TextureCube name : register(t##slot); SamplerState name##Sampler : register(s##slot)
#define RHI_TEXTURE2D_SHADOW(name, slot) Texture2D<float> name : register(t##slot); SamplerComparisonState name##Sampler : register(s##slot)
#define RHI_TEXTURE2D_ARRAY_SHADOW(name, slot) Texture2DArray<float> name : register(t##slot); SamplerComparisonState name##Sampler : register(s##slot)
#define RHI_SAMPLE_CMP(name, uv, ref) name.SampleCmpLevelZero(name##Sampler, uv, ref)
#define RHI_SAMPLE_LEVEL(name, uv, lod) name.SampleLevel(name##Sampler, uv, lod)
#endif

// Данные по текселю без сэмплера (форматы RGBA32F, R32UI, R16UI): RHI_FETCH(name, x, y).
// В GL - texelFetch; сэмплер на том же блоке не должен требовать мипов
#if RHI_GL
#define RHI_DATA2D(name, slot) Sampler2D<float4> name
#define RHI_DATA2D_UINT(name, slot) Sampler2D<uint> name
#else
#define RHI_DATA2D(name, slot) Texture2D<float4> name : register(t##slot)
#define RHI_DATA2D_UINT(name, slot) Texture2D<uint> name : register(t##slot)
#endif
#define RHI_FETCH(name, x, y) name.Load(int3(int(x), int(y), 0))

#if RHI_GL
struct RhiConstants {
    // -1 в текстуру, 1 в окно: в GL строки текстуры идут снизу
    float flipY;
};
// Обычная uniform-переменная "rhi.flipY", ставит DeviceGL
[[vk::push_constant]] ConstantBuffer<RhiConstants> rhi;
#endif

// Матрица в константах лежит по строкам, вектор умножается слева: RHI_MATRIX в
// объявлении, MulRow(v, m) в коде. В GL матрица читается по столбцам и умножается
// справа - тогда spirv-cross выдаёт v * M по той же матрице. Произведение M * v
// драйвер складывает в другом порядке, и результат расходится в последнем бите
#if RHI_GL
#define RHI_MATRIX column_major float4x4
float4 MulRow(float4 v, float4x4 m) {
    return mul(m, v);
}
#else
#define RHI_MATRIX row_major float4x4
float4 MulRow(float4 v, float4x4 m) {
    return mul(v, m);
}
#endif

// Позиция в клипе D3D -> выход вершинной стадии. В GL переворот y и глубина [0, w] -> [-w, w]
float4 RhiPosition(float4 p) {
#if RHI_GL
    return float4(p.x, p.y * rhi.flipY, 2.0 * p.z - p.w, p.w);
#else
    return p;
#endif
}

// Цвет данных (в гамме) в линейный: выше 1 - та же кривая, меньше нуля -
// зеркально (отрицательный свет D3D7 затемняет)
float3 SrgbToLinear(float3 c) {
    float3 a    = abs(c);
    float3 low  = a / 12.92;
    float3 high = pow((a + 0.055) / 1.055, 2.4);
    return sign(c) * float3(a.r <= 0.04045 ? low.r : high.r, a.g <= 0.04045 ? low.g : high.g, a.b <= 0.04045 ? low.b : high.b);
}

float3 LinearToSrgb(float3 c) {
    c           = saturate(c);
    float3 low  = c * 12.92;
    float3 high = 1.055 * pow(c, 1.0 / 2.4) - 0.055;
    return float3(c.r <= 0.0031308 ? low.r : high.r, c.g <= 0.0031308 ? low.g : high.g, c.b <= 0.0031308 ? low.b : high.b);
}

// Половинная точность в GLSL ES: значение помечается RelaxedPrecision, и spirv-cross
// объявляет его без highp. Входы стадии и сэмплеры помечает по имени скрипт генерации
#if RHI_GL
float3 Relaxed(float3 v) {
    return spirv_asm {
        %r:$$float3 = OpCopyObject $v;
        OpDecorate %r RelaxedPrecision;
        result:$$float3 = OpCopyObject %r;
    };
}
float4 Relaxed(float4 v) {
    return spirv_asm {
        %r:$$float4 = OpCopyObject $v;
        OpDecorate %r RelaxedPrecision;
        result:$$float4 = OpCopyObject %r;
    };
}
#endif
