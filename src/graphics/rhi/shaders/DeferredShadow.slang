// Тени источников из атласа карт глубины и каскады направленного источника
// (солнце или луна) из массива карт глубины: проход освещения и отложенное
// прозрачное. Константы видов - rhi::ShadowConstants в слоте
// rhi::kShadowConstantSlot, атлас - rhi::kShadowAtlasSlot, каскады -
// rhi::kShadowCascadeSlot. Нужен DeferredLighting.slang

// rhi::kShadowMaxViews, rhi::kShadowMaxCascades, rhi::kShadowCascadeView; раскладка - rhi::ShadowConstants
static const int kShadowMaxViews    = 16;
static const int kShadowMaxCascades = 4;
static const int kShadowCascadeView = 16;

// Фильтр края тени - ShadowFilter
static const int kFilterSingle = 0;
static const int kFilterGrid4  = 1;
static const int kFilterGrid9  = 2;
static const int kFilterPcf3   = 3;
static const int kFilterPcf5   = 4;
static const int kFilterPcf7   = 5;
static const int kFilterDisk   = 6;
// ShadowSettings::kMaxDiskSamples
static const int kDiskMaxSamples = 32;

cbuffer DeferredShadows : register(b6) {
    // Строки матриц видов: точка вида главной камеры -> uv атласа и глубина, делить на w
    float4 gShadowMatrix[kShadowMaxViews * 4];
    // Ячейка вида в uv атласа: левый верх, правый низ
    float4 gShadowRect[kShadowMaxViews];
    // x - размер текселя атласа в uv, y - фильтр, z - разнос сетки или радиус диска в текселях
    float4 gShadowParams;
    // Строки матриц каскадов: точка вида главной камеры -> uv слоя и глубина (орто)
    float4 gCascadeMatrix[kShadowMaxCascades * 4];
    // Дальние границы каскадов: по глубине вида или радиусы сфер
    float4 gCascadeSplit;
    // Тексель каскада в мире
    float4 gCascadeTexel;
    // x - каскадов, y - доля каскада под смешивание со следующим, z - размер текселя в uv,
    // w - 1: каскад выбирается по расстоянию до центра его сферы
    float4 gCascadeParams;
    // x - фильтр, y - разнос сетки или радиус диска в текселях, z - 1: каскады цветом,
    // w - ближняя граница первого каскада
    float4 gCascadePcf;
    // Центры сфер каскадов в виде главной камеры
    float4 gCascadeCenter[kShadowMaxCascades];
    // x - выборок диска, y - 1: сдвиг по нормали растёт с ядром, z - 1: ядро дальних
    // каскадов в метрах равно ядру первого (PCF - меньшим размером ядра, сетки и
    // диск - разносом выборок)
    float4 gShadowFilter;
};

// Атлас карт теней (глубина), сэмплер сравнения с линейным фильтром: каждая
// выборка - аппаратные 2x2
RHI_TEXTURE2D_SHADOW(tex8, 8);
// Каскады - слои массива, тот же сэмплер
RHI_TEXTURE2D_ARRAY_SHADOW(tex9, 9);

// Выборки одной карты: ячейка атласа (layer < 0) или слой каскадов. uv зажимается
// рамкой bounds (центры крайних текселей ячейки) - билинейная четвёрка не заходит в
// соседнюю ячейку
struct ShadowTaps {
    float4 bounds;
    float layer;
    float depth;

    float Tap(float2 uv) {
        float2 c = clamp(uv, bounds.xy, bounds.zw);
        if (layer < 0.0) {
            return RHI_SAMPLE_CMP(tex8, c, depth);
        }
        return RHI_SAMPLE_CMP(tex9, float3(c, layer), depth);
    }
};

// Охват фильтра от точки в текселях, без билинейной четвёрки
float FilterReach(int mode, float radius) {
    if (mode == kFilterGrid4) {
        return radius * 0.5;
    }
    if (mode == kFilterGrid9 || mode == kFilterDisk) {
        return radius;
    }
    if (mode >= kFilterPcf3 && mode <= kFilterPcf7) {
        return float(mode - kFilterPcf3) + 1.5;
    }
    return 0.0;
}

// Множитель сдвига по нормали: крайние выборки широкого ядра на наклонной к
// источнику грани сравниваются с глубиной соседних точек поверхности
float NormalBiasScale(float reach) {
    return gShadowFilter.y > 0.5 ? max(1.0, reach) : 1.0;
}

// Треугольное ядро size x size текселей на билинейных сравнениях (Castaño, "Shadow
// Mapping Summary"): по оси 2, 3 или 4 выборки; w - веса, o - сдвиги от начала в
// текселях, s - доля текселя точки
void PcfAxis(int size, float s, out float4 w, out float4 o) {
    if (size == 3) {
        w = float4(3.0 - 2.0 * s, 1.0 + 2.0 * s, 0.0, 0.0);
        o = float4((2.0 - s) / w.x - 1.0, s / w.y + 1.0, 0.0, 0.0);
    } else if (size == 5) {
        w = float4(4.0 - 3.0 * s, 7.0, 1.0 + 3.0 * s, 0.0);
        o = float4((3.0 - 2.0 * s) / w.x - 2.0, (3.0 + s) / w.y, s / w.z + 2.0, 0.0);
    } else {
        w = float4(5.0 * s - 6.0, 11.0 * s - 28.0, -(11.0 * s + 17.0), -(5.0 * s + 1.0));
        o = float4((4.0 * s - 5.0) / w.x - 3.0, (4.0 * s - 16.0) / w.y - 1.0, -(7.0 * s + 5.0) / w.z + 1.0, -s / w.w + 3.0);
    }
}

float FilterPcf(ShadowTaps taps, float2 uv, float texel, int size) {
    float2 t      = uv / texel;
    float2 base   = floor(t + 0.5);
    float2 s      = t + 0.5 - base;
    float2 origin = (base - 0.5) * texel;
    float4 wu;
    float4 ou;
    float4 wv;
    float4 ov;
    PcfAxis(size, s.x, wu, ou);
    PcfAxis(size, s.y, wv, ov);
    int count = size / 2 + 1;
    float sum = 0.0;
    for (int y = 0; y < 4; y++) {
        if (y >= count) {
            break;
        }
        for (int x = 0; x < 4; x++) {
            if (x >= count) {
                break;
            }
            sum += wu[x] * wv[y] * taps.Tap(origin + float2(ou[x], ov[y]) * texel);
        }
    }
    float4 one = float4(1.0, 1.0, 1.0, 1.0);
    return sum / (dot(wu, one) * dot(wv, one));
}

// Шум по пикселю (interleaved gradient noise, Jimenez): соседние пиксели получают
// далёкие значения, ступенька края превращается в мелкое зерно
float InterleavedGradientNoise(float2 pixel) {
    return frac(52.9829189 * frac(dot(floor(pixel), float2(0.06711056, 0.00583715))));
}

// Спираль Фогеля в круге радиуса radius (uv), повёрнутая на угол шума пикселя
float FilterDisk(ShadowTaps taps, float2 uv, float radius, int count, float2 pixel) {
    float turn = 6.2831853 * InterleavedGradientNoise(pixel);
    float sum  = 0.0;
    for (int i = 0; i < kDiskMaxSamples; i++) {
        if (i >= count) {
            break;
        }
        float r     = sqrt((float(i) + 0.5) / float(count));
        float angle = float(i) * 2.3999632 + turn;
        sum += taps.Tap(uv + float2(cos(angle), sin(angle)) * (r * radius));
    }
    return sum / float(count);
}

// Доля света по карте: texel - размер текселя фильтра в uv (у сеток и диска дальних
// каскадов при выравнивании ядра - меньше текселя карты), radius - разнос сетки или
// радиус диска в текселях фильтра
float FilterShadow(ShadowTaps taps, float2 uv, float texel, int mode, float radius, float2 pixel) {
    if (mode == kFilterGrid4) {
        float h   = radius * texel * 0.5;
        float lit = taps.Tap(uv + float2(-h, -h)) + taps.Tap(uv + float2(h, -h)) + taps.Tap(uv + float2(-h, h)) + taps.Tap(uv + float2(h, h));
        return lit * 0.25;
    }
    if (mode == kFilterGrid9) {
        float lit = 0.0;
        for (int y = -1; y <= 1; y++) {
            for (int x = -1; x <= 1; x++) {
                lit += taps.Tap(uv + float2(float(x), float(y)) * (radius * texel));
            }
        }
        return lit * (1.0 / 9.0);
    }
    if (mode >= kFilterPcf3 && mode <= kFilterPcf7) {
        return FilterPcf(taps, uv, texel, 3 + 2 * (mode - kFilterPcf3));
    }
    if (mode == kFilterDisk) {
        int count = clamp(int(gShadowFilter.x + 0.5), 1, kDiskMaxSamples);
        return FilterDisk(taps, uv, radius * texel, count, pixel);
    }
    return taps.Tap(uv);
}

float3 CascadeCoord(int cascade, float3 p) {
    int row = cascade * 4;
    return p.x * gCascadeMatrix[row].xyz + p.y * gCascadeMatrix[row + 1].xyz + p.z * gCascadeMatrix[row + 2].xyz + gCascadeMatrix[row + 3].xyz;
}

// Ядро каскада в текселях его карты: при выравнивании - в метрах первого каскада
float CascadeKernelScale(int cascade) {
    if (gShadowFilter.z < 0.5 || gCascadeTexel[cascade] <= 0.0) {
        return 1.0;
    }
    return min(1.0, gCascadeTexel[0] / gCascadeTexel[cascade]);
}

// PCF при выравнивании ядра: нечётный размер не больше size * scale, не меньше 3.
// Ядро строится на настоящем текселе карты - иначе сетка ядра расходится с
// аппаратной билинейной выборкой и ядро перестаёт быть треугольным
int ScaledPcfMode(int mode, float scale) {
    float size   = float(3 + 2 * (mode - kFilterPcf3)) * scale;
    int steps    = clamp(int(floor((size - 1.0) * 0.5 + 0.5)), 1, mode - kFilterPcf3 + 1);
    return kFilterPcf3 + steps - 1;
}

// Выборка карты, подготовленная к фильтру; lit >= 0 - доля света без выборок
struct ShadowLookup {
    ShadowTaps taps;
    float2 uv;
    float texel;
    int mode;
    float radius;
    float lit;
};

float LookupLit(ShadowLookup lookup, float2 pixel) {
    if (lookup.lit >= 0.0) {
        return lookup.lit;
    }
    return FilterShadow(lookup.taps, lookup.uv, lookup.texel, lookup.mode, lookup.radius, pixel);
}

// Выборка каскада; false - точка вне его карты (карта нарисована в прошлом кадре с
// другой камерой или сдвинута по нормали за край)
bool CascadeLookup(int cascade, float3 pos, float3 normal, float offset, out ShadowLookup lookup) {
    int mode    = int(gCascadePcf.x + 0.5);
    float scale = CascadeKernelScale(cascade);
    if (mode >= kFilterPcf3 && mode <= kFilterPcf7) {
        mode  = ScaledPcfMode(mode, scale);
        scale = 1.0;
    }
    float reach    = FilterReach(mode, gCascadePcf.y) * scale;
    float3 s       = CascadeCoord(cascade, pos + normal * (offset * NormalBiasScale(reach) * gCascadeTexel[cascade]));
    float texel    = gCascadeParams.z;
    float margin   = (reach + 1.0) * texel;
    float edge     = texel * 0.5;
    lookup.taps    = {float4(edge, edge, 1.0 - edge, 1.0 - edge), float(cascade), s.z};
    lookup.uv      = s.xy;
    lookup.texel   = texel * scale;
    lookup.mode    = mode;
    lookup.radius  = gCascadePcf.y;
    lookup.lit     = s.z >= 1.0 ? 1.0 : -1.0;
    return !(s.x < margin || s.y < margin || s.x > 1.0 - margin || s.y > 1.0 - margin);
}

// Мера точки для выбора каскада: расстояние до центра его сферы или глубина вида.
// У каждого каскада свой центр - карта, нарисованная в прошлом кадре, сравнивается
// с той сферой, по которой нарисована
float CascadeMeasure(int cascade, float3 pos) {
    return gCascadeParams.w > 0.5 ? length(pos - gCascadeCenter[cascade].xyz) : pos.z;
}

// Каскад точки - первый, в чью дальность и в чью карту она попадает; у дальней
// границы каскада - смешивание со следующим (blend), за последним тень гаснет.
// Выбор - без выборок карт: фильтр в развёрнутом цикле по каскадам раздувает
// шейдер в разы, драйвер GL 32-битного процесса не может его собрать
bool CascadeLookups(DeferredLight light, float3 pos, float3 normal, out ShadowLookup first, out ShadowLookup second, out float blend) {
    int count = int(gCascadeParams.x + 0.5);
    blend     = 0.0;
    for (int c = 0; c < kShadowMaxCascades; c++) {
        if (c >= count) {
            break;
        }
        float split   = gCascadeSplit[c];
        float measure = CascadeMeasure(c, pos);
        if (measure > split || !CascadeLookup(c, pos, normal, light.shadow.z, first)) {
            continue;
        }
        second      = first;
        float start = c > 0 ? gCascadeSplit[c - 1] : gCascadePcf.w;
        float band  = (split - start) * gCascadeParams.y;
        blend       = band > 0.0 ? saturate((measure - (split - band)) / band) : 0.0;
        if (blend > 0.0) {
            if (c + 1 >= count) {
                second.lit = 1.0;
            } else if (!CascadeLookup(c + 1, pos, normal, light.shadow.z, second)) {
                // Следующий каскад не накрывает точку: остаётся текущий
                blend = 0.0;
            }
        }
        return true;
    }
    return false;
}

// Доля света источника в точке вида, не закрытая тенью; pixel - позиция пикселя
// (шум поворота диска). Точка сдвигается по нормали на долю текселя карты на её
// расстоянии от источника: луч фары падает на дорогу под малым углом, и одного
// наклонного смещения карты не хватает
float ShadowVisibility(DeferredLight light, float3 pos, float3 normal, float2 pixel) {
    int view = int(light.shadow.x + 0.5) - 1;
    if (light.shadow.y <= 0.0) {
        return 1.0;
    }
    ShadowLookup first;
    ShadowLookup second;
    float blend = 0.0;
    if (view == kShadowCascadeView) {
        if (!CascadeLookups(light, pos, normal, first, second, blend)) {
            return 1.0;
        }
    } else {
        if (view < 0 || view >= kShadowMaxViews) {
            return 1.0;
        }
        int mode    = int(gShadowParams.y + 0.5);
        float reach = FilterReach(mode, gShadowParams.z);
        float3 p    = pos + normal * (light.shadow.z * NormalBiasScale(reach) * length(light.position.xyz - pos));
        int row     = view * 4;
        float4 c    = p.x * gShadowMatrix[row] + p.y * gShadowMatrix[row + 1] + p.z * gShadowMatrix[row + 2] + gShadowMatrix[row + 3];
        if (c.w <= 0.0) {
            return 1.0;
        }
        float3 s    = c.xyz / c.w;
        float4 rect = gShadowRect[view];
        if (s.z >= 1.0 || s.x < rect.x || s.y < rect.y || s.x > rect.z || s.y > rect.w) {
            return 1.0;
        }
        float texel   = gShadowParams.x;
        float edge    = texel * 0.5;
        first.taps    = {float4(rect.xy + edge, rect.zw - edge), -1.0, s.z};
        first.uv      = s.xy;
        first.texel   = texel;
        first.mode    = mode;
        first.radius  = gShadowParams.z;
        first.lit     = -1.0;
        second        = first;
    }
    float lit = LookupLit(first, pixel);
    if (blend > 0.0) {
        lit = lerp(lit, LookupLit(second, pixel), blend);
    }
    return lerp(1.0, lit, light.shadow.y);
}

// Отладка: прямой свет направленного источника окрашен по номеру каскада точки
// (красный, зелёный, синий, жёлтый; вне каскадов - без окраски)
float3 CascadeDebugTint(DeferredLight light, float3 pos) {
    if (gCascadePcf.z < 0.5 || int(light.shadow.x + 0.5) - 1 != kShadowCascadeView) {
        return float3(1.0, 1.0, 1.0);
    }
    const float3 colors[kShadowMaxCascades] = {float3(1.0, 0.35, 0.35), float3(0.35, 1.0, 0.35), float3(0.35, 0.5, 1.0), float3(1.0, 1.0, 0.3)};
    int count                                = int(gCascadeParams.x + 0.5);
    for (int c = 0; c < kShadowMaxCascades; c++) {
        if (c >= count) {
            break;
        }
        if (CascadeMeasure(c, pos) <= gCascadeSplit[c]) {
            return colors[c];
        }
    }
    return float3(1.0, 1.0, 1.0);
}
