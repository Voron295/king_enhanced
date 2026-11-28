// Отражающая поверхность пикселя G-буфера: общее для прохода отражений и просмотра
// G-буфера (включается после DeferredLighting.slang и EnvReflection.slang).
// Краска (блик без мокрого) - сила блика на Френель лака с F0 paint.x; шероховатость
// лака своя (paint.z), блеск материала, по которому идёт блик ламп, на неё не
// влияет. Мокрое (бит kGBufferWet) - вес слоя отражения материала на Френель мокрого
// асфальта с F0 wet.y. При лужах в RT1.b мокрого - маска луж: к середине лужи
// шероховатость падает до почти зеркала, вес растёт до puddle.w, вытягивание по
// вертикали экрана пропадает. Вода с кубом окружения (степень в RT1.b меньше нуля)
// отражения не получает: своё у неё в слое. Константы paint, wet, puddle, stretch -
// как у rhi::DeferredReflectConstants

struct ReflectSurface {
    // Вес отражения до Френеля; 0 - отражения нет
    float strength;
    float f0;
    // Шероховатость GGX: уровень куба и размытие SSR
    float roughness;
    // Вытягивание отражения по вертикали экрана, 1 - без
    float stretch;
    // Отражение по экрану поверх куба
    bool screen;
    // Лак: отражённая доля света до краски под ним не доходит, свет краски ослабляется на вес отражения
    bool coat;
};

ReflectSurface DecodeReflectSurface(float4 g0, float4 g1, int encoded, float4 paint, float4 wet, float4 puddle, float4 stretch) {
    ReflectSurface r;
    r.strength  = 0.0;
    r.f0        = 0.0;
    r.roughness = 1.0;
    r.stretch   = 1.0;
    r.screen    = false;
    r.coat      = false;
    if ((encoded & kGBufferKindMask) != kGBufferLit) {
        return r;
    }
    if ((encoded & kGBufferWet) != 0) {
        if (wet.z <= 0.0) {
            return r;
        }
        bool puddles = puddle.x > 0.5;
        float mask   = puddles ? saturate(GBufferPowerCode(g1.z)) : 0.0;
        r.strength   = lerp(saturate(g0.a * wet.x), puddle.w, mask) * wet.w;
        r.f0         = wet.y;
        r.roughness  = puddles ? lerp(puddle.y, puddle.z, mask) : EnvRoughness(wet.z);
        r.stretch    = lerp(stretch.x, 1.0, mask);
        r.screen     = true;
    } else if (paint.x > 0.0 && g1.z >= 0.0) {
        r.strength  = g0.a;
        r.f0        = paint.x;
        r.roughness = paint.z;
        r.screen    = paint.y > 0.5;
        r.coat      = true;
    }
    return r;
}
