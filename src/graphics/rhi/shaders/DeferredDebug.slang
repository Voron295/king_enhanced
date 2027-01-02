// Просмотр G-буфера отложенного освещения поверх кадра сцены: сетка плиток, в
// каждой - один буфер целиком в читаемом виде. Раскладка констант -
// rhi::DeferredDebugConstants, номера буферов - rhi::GBufferView
#include "Common.slang"
#include "DeferredLighting.slang"
#define ENV_DEPTH_CUBE 1
#include "EnvReflection.slang"
#include "ScreenReflection.slang"
#include "ReflectSurface.slang"

struct VSOut {
    float4 pos : SV_Position;
    float2 uv : TEXCOORD0;
};

cbuffer DeferredDebug : register(b0) {
    // Угол сетки x, y и сторона плитки в долях цели
    float4 gGrid;
    // x - столбцов, y - плиток
    int4 gGridSize;
    // _33, _43 проекции, z - дальняя граница
    float4 gDepth;
    // Вьюпорт вида последнего прохода света в пикселях цели: x, y, 1 / ширина, 1 / высота
    float4 gViewport;
    // Срезов кластеров на единицу log(z / y), near первого среза, ширина и высота цели
    float4 gClusters;
    // x - буфер плитки
    int4 gTiles[21];
    // Атлас теней: x - есть, y - видов в кадре, z - текселей по стороне; w - слоёв каскадов
    float4 gShadow;
    // Ячейки видов в uv атласа и их ближняя и дальняя плоскости
    float4 gShadowRect[16];
    float4 gShadowRange[16];
    // _11, _22, _31, _32 проекции вида последнего прохода света
    float4 gProjection;
    // Куб окружения: x - есть, y - уровень мипа плиток куба и шара, z - наибольший
    // уровень, w - дальний куб есть
    float4 gEnv;
    // Строки 0..2 - направление вида в мир, 3 - камера в мире
    float4 gViewToWorld[4];
    // Как у прохода отражений
    float4 gPaint;
    float4 gWet;
    float4 gPuddle;
    float4 gStretch;
    SsrSource gSsr;
    float4 gSsrBlur;
    // Как у прохода приведения
    float4 gTonemap;
};

RHI_TEXTURE2D(tex0, 0);
RHI_TEXTURE2D(tex1, 1);
RHI_TEXTURE2D(tex2, 2);
RHI_TEXTURE2D_FLOAT(tex3, 3);
RHI_TEXTURE2D(tex4, 4);
// Заголовки кластеров: число источников - в младших rhi::kClusterCountBits битах
RHI_DATA2D_UINT(tex5, 5);
RHI_TEXTURE2D_FLOAT(tex6, 6);
RHI_TEXTURE2D_ARRAY(tex7, 7);

#include "ScreenReflectionBlur.slang"

float3 Gray(float v) {
    return float3(v, v, v);
}

// Соседние номера различаются оттенком (шаг по золотому сечению) и яркостью
float3 IndexColor(int n) {
    float hue  = frac(float(n) * 0.618034);
    float3 rgb = saturate(abs(frac(hue + float3(0.0, 2.0 / 3.0, 1.0 / 3.0)) * 6.0 - 3.0) - 1.0);
    return rgb * ((n & 1) != 0 ? 1.0 : 0.6);
}

// Число источников кластера пикселя: 0 чёрный, дальше от синего через зелёный к
// красному (32 и больше), предел кластера - фиолетовый
float3 ClusterColor(float2 uv, bool sky) {
    if (sky) {
        return Gray(0.0);
    }
    const float scale = 32.0;
    float z           = gDepth.y / (RHI_SAMPLE(tex3, uv) - gDepth.x);
    int2 cell         = ClusterCell((uv * gClusters.zw - gViewport.xy) * gViewport.zw, z, gClusters);
    uint count        = RHI_FETCH(tex5, cell.x, cell.y) & kClusterCountMask;
    if (count == 0u) {
        return Gray(0.0);
    }
    if (count >= kClusterMaxLights) {
        return float3(1.0, 0.0, 1.0);
    }
    float t = saturate(float(count) / scale);
    return t < 0.5 ? lerp(float3(0.0, 0.2, 1.0), float3(0.0, 1.0, 0.2), t * 2.0) : lerp(float3(0.0, 1.0, 0.2), float3(1.0, 0.0, 0.0), t * 2.0 - 1.0);
}

// Атлас теней квадратом посередине плитки, сетка ячеек 4 x 4. В ячейке вида -
// корень доли расстояния от ближней до дальней плоскости (у камеры источника
// чёрный), пусто - тёмно-красный; вне видов кадра глубина приглушена синим
float3 ShadowAtlasColor(float2 uv) {
    if (gShadow.x <= 0.0) {
        return Gray(0.1);
    }
    float aspect = gClusters.z / max(gClusters.w, 1.0);
    float2 p     = uv;
    if (aspect > 1.0) {
        p.x = (uv.x - 0.5) * aspect + 0.5;
    } else {
        p.y = (uv.y - 0.5) / aspect + 0.5;
    }
    if (p.x < 0.0 || p.y < 0.0 || p.x > 1.0 || p.y > 1.0) {
        return Gray(0.0);
    }
    float2 cell = frac(p * 4.0);
    float border = 6.0 / max(gGrid.z * min(gClusters.z, gClusters.w), 1.0);
    if (cell.x < border || cell.y < border) {
        return float3(0.5, 0.5, 0.5);
    }
    float d = RHI_SAMPLE(tex6, p);
    for (int v = 0; v < 16; v++) {
        if (v >= int(gShadow.y)) {
            break;
        }
        float4 rect = gShadowRect[v];
        if (p.x >= rect.x && p.y >= rect.y && p.x <= rect.z && p.y <= rect.w) {
            if (d >= 1.0) {
                return float3(0.35, 0.0, 0.0);
            }
            float n = gShadowRange[v].x;
            float f = gShadowRange[v].y;
            float z = n * f / (f - d * (f - n));
            return Gray(sqrt(saturate((z - n) / max(f - n, 0.0001))));
        }
    }
    return float3(0.0, 0.0, 0.25) + Gray(d < 1.0 ? 0.2 : 0.0);
}

// Квадрат посередине плитки: uv в нём или < 0 снаружи
float2 TileSquare(float2 uv) {
    float aspect = gClusters.z / max(gClusters.w, 1.0);
    float2 p     = uv;
    if (aspect > 1.0) {
        p.x = (uv.x - 0.5) * aspect + 0.5;
    } else {
        p.y = (uv.y - 0.5) / aspect + 0.5;
    }
    if (p.x < 0.0 || p.y < 0.0 || p.x > 1.0 || p.y > 1.0) {
        return float2(-1.0, -1.0);
    }
    return p;
}

// Слои каскадов сеткой 2 x 2 в квадрате посередине плитки: глубина орто-вида от
// источника (чёрный - ближе к источнику), пусто - тёмно-красный, слоя нет - серый
float3 ShadowCascadesColor(float2 uv) {
    int layers = int(gShadow.w + 0.5);
    float2 p   = TileSquare(uv);
    if (layers <= 0 || p.x < 0.0) {
        return Gray(layers <= 0 ? 0.1 : 0.0);
    }
    float2 grid  = p * 2.0;
    int layer    = int(floor(grid.y)) * 2 + int(floor(grid.x));
    float2 cell  = frac(grid);
    float border = 4.0 / max(gGrid.z * min(gClusters.z, gClusters.w), 1.0);
    if (cell.x < border || cell.y < border) {
        return float3(0.5, 0.5, 0.5);
    }
    if (layer >= layers) {
        return Gray(0.15);
    }
    float d = RHI_SAMPLE(tex7, float3(cell, float(layer))).r;
    return d >= 1.0 ? float3(0.35, 0.0, 0.0) : Gray(sqrt(saturate(d)));
}

float3 EnvColor(float3 cubeDirection, float mip, bool farLayer) {
    return ResolveLinear(EnvSampleLayer(cubeDirection, mip, farLayer).rgb, gTonemap);
}

// Развёртка-крест в квадрате плитки, грани куба (дальнего при farLayer): в среднем
// ряду -X, +Z (мир вперёд), +X, -Z, над +Z грань +Y (мир вверх), под ней -Y
float3 EnvCrossColor(float2 uv, bool farLayer) {
    float2 p     = TileSquare(uv);
    bool present = gEnv.x > 0.0 && (!farLayer || gEnv.w > 0.0);
    if (!present || p.x < 0.0) {
        return Gray(!present ? 0.1 : 0.0);
    }
    float2 grid = float2(p.x * 4.0, p.y * 4.0 - 0.5);
    int column  = int(floor(grid.x));
    int row     = int(floor(grid.y));
    int face    = -1;
    if (row == 1) {
        face = column == 0 ? 1 : (column == 1 ? 4 : (column == 2 ? 0 : 5));
    } else if (column == 1 && row == 0) {
        face = 2;
    } else if (column == 1 && row == 2) {
        face = 3;
    }
    if (face < 0 || grid.y < 0.0) {
        return Gray(0.05);
    }
    float2 cell = frac(grid);
    float2 st   = float2(cell.x * 2.0 - 1.0, 1.0 - cell.y * 2.0);
    return EnvColor(EnvFaceDirection(face, st), gEnv.y, farLayer);
}

// Зеркальный шар перед камерой: нормаль сферы в виде, отражённый луч взгляда в
// мир; уровень мипа - тот же, что у креста
float3 MirrorBallColor(float2 uv) {
    float2 p = TileSquare(uv);
    if (gEnv.x <= 0.0 || p.x < 0.0) {
        return Gray(gEnv.x <= 0.0 ? 0.1 : 0.0);
    }
    float2 disk = float2(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0);
    float rr    = dot(disk, disk);
    if (rr > 1.0) {
        return Gray(0.15);
    }
    float3 normal = float3(disk, -sqrt(1.0 - rr));
    float3 ray    = reflect(float3(0.0, 0.0, 1.0), normal);
    float3 world  = ray.x * gViewToWorld[0].xyz + ray.y * gViewToWorld[1].xyz + ray.z * gViewToWorld[2].xyz;
    return EnvColor(EnvCubeDirection(normalize(world)), gEnv.y, false);
}

// Точка вида пикселя по глубине и проекции вида последнего прохода света
float3 DebugViewPosition(float2 uv) {
    float z    = gDepth.y / (RHI_SAMPLE(tex3, uv) - gDepth.x);
    float2 ndc = (uv * gClusters.zw - gViewport.xy) * gViewport.zw * 2.0 - 1.0;
    return float3((ndc.x - gProjection.z) * z / gProjection.x, (-ndc.y - gProjection.w) * z / gProjection.y, z);
}

// Вес отражения пикселя (без тумана): мокрое - синим, краска - оранжевым
float3 ReflectionWeightColor(float2 uv, float4 g0, float4 g1, int encoded) {
    ReflectSurface surface = DecodeReflectSurface(g0, g1, encoded, gPaint, gWet, gPuddle, gStretch);
    if (surface.strength <= 0.0) {
        return Gray(0.0);
    }
    float weight = surface.strength * EnvBrdfWeight(surface.f0, dot(GBufferNormal(g1), normalize(-DebugViewPosition(uv))), surface.roughness);
    float v      = sqrt(saturate(weight));
    return (encoded & kGBufferWet) != 0 ? float3(0.2, 0.6, 1.0) * v : float3(1.0, 0.6, 0.2) * v;
}

// Уверенность отражения по экрану у пикселей с отражением: промах - тёмно-красный,
// от низкой уверенности к полной - от оранжевого к зелёному; копии нет - серый
float3 ScreenReflectionColor(float2 uv, float4 g0, float4 g1, int encoded) {
    ReflectSurface surface = DecodeReflectSurface(g0, g1, encoded, gPaint, gWet, gPuddle, gStretch);
    if (surface.strength <= 0.0 || !surface.screen) {
        return Gray(0.0);
    }
    if (gSsr.target.w <= 0.0) {
        return Gray(0.3);
    }
    float3 pos     = DebugViewPosition(uv);
    float3 normal  = GBufferNormal(g1);
    float3 viewRay = reflect(-normalize(-pos), normal);
    float4 ssr     = SsrTrace(SsrOriginBias(pos, normal), viewRay, surface.roughness, SsrJitter(uv * gClusters.zw), gSsr);
    if (ssr.a <= 0.0) {
        return float3(0.3, 0.0, 0.0);
    }
    return lerp(float3(1.0, 0.45, 0.0), float3(0.1, 1.0, 0.2), ssr.a);
}

// Отражение по экрану, которое берёт проход отражений (у шероховатого - размытое),
// поверх тёмно-красного промаха по уверенности; копии нет - серый
float3 ScreenReflectionBlurColor(float2 uv, float4 g0, float4 g1, int encoded) {
    ReflectSurface surface = DecodeReflectSurface(g0, g1, encoded, gPaint, gWet, gPuddle, gStretch);
    if (surface.strength <= 0.0 || !surface.screen) {
        return Gray(0.0);
    }
    if (gSsr.target.w <= 0.0) {
        return Gray(0.3);
    }
    float2 px      = uv * gClusters.zw;
    float3 pos     = DebugViewPosition(uv);
    float3 normal  = GBufferNormal(g1);
    float jitter   = SsrJitter(px);
    float share    = SsrBlurShare(surface.roughness, gSsrBlur);
    float4 ssr     = float4(0.0, 0.0, 0.0, 0.0);
    if (share < 1.0) {
        float4 sharp = SsrTraceStretched(SsrOriginBias(pos, normal), reflect(-normalize(-pos), normal), surface.roughness, surface.stretch, jitter, gSsr);
        ssr          = float4(sharp.rgb * sharp.a, sharp.a) * (1.0 - share);
    }
    if (share > 0.0) {
        ssr += SsrGather(floor(px) + 0.5, pos, normal, (encoded & kGBufferWet) != 0, surface.roughness, surface.stretch, jitter, gSsrBlur, gSsr) * share;
    }
    return float3(0.3, 0.0, 0.0) * (1.0 - ssr.a) + ResolveLinear(ssr.rgb, gTonemap);
}

// Маска луж у мокрого: от асфальта (тёмный) к середине лужи (голубой); луж нет -
// серый, прочее - чёрный
float3 PuddleMaskColor(float4 g1, int encoded) {
    if ((encoded & kGBufferKindMask) != kGBufferLit || (encoded & kGBufferWet) == 0) {
        return Gray(0.0);
    }
    if (gPuddle.x <= 0.5) {
        return Gray(0.3);
    }
    return lerp(float3(0.12, 0.1, 0.08), float3(0.2, 0.75, 1.0), saturate(GBufferPowerCode(g1.z)));
}

// Результат - цвет кадра (в гамме)
float3 ViewColor(int view, float2 uv) {
    float4 g0   = RHI_SAMPLE(tex0, uv);
    float4 g1   = RHI_SAMPLE(tex1, uv);
    int encoded = int(g1.a + 0.5);
    int kind    = encoded & kGBufferKindMask;
    bool lit    = (kind & kGBufferLit) != 0;
    bool sky    = kind == kGBufferSky;
    if (view == 0) {
        return LinearToSrgb(g0.rgb);
    }
    if (view == 1) {
        return Gray(g0.a);
    }
    if (view == 2) {
        return sky ? Gray(0.0) : GBufferNormal(g1) * 0.5 + 0.5;
    }
    if (view == 3) {
        return sky ? Gray(0.0) : Gray(GBufferPowerCode(g1.z));
    }
    if (view == 4) {
        if (sky) {
            return float3(0.25, 0.5, 1.0);
        }
        if (!lit) {
            return Gray(0.5);
        }
        if (kind == kGBufferFoliage) {
            return float3(0.1, 0.6, 0.55);
        }
        if ((encoded & kGBufferWet) != 0) {
            return float3(0.2, 0.4, 1.0);
        }
        return g0.a > 0.0 ? float3(1.0, 0.85, 0.1) : float3(0.2, 0.8, 0.2);
    }
    if (view == 5) {
        return RHI_SAMPLE(tex2, uv).rgb;
    }
    if (view == 6) {
        return Gray(RHI_SAMPLE(tex2, uv).a);
    }
    if (view == 7) {
        // Корень доли дальности: линейная доля оставляет ближние метры чёрными
        float z = gDepth.y / (RHI_SAMPLE(tex3, uv) - gDepth.x);
        return Gray(sqrt(saturate(z / gDepth.z)));
    }
    if (view == 8) {
        if (!lit) {
            return Gray(0.0);
        }
        int set = (encoded >> kGBufferSetShift) & kGBufferSetMask;
        return set == 0 ? Gray(0.3) : IndexColor(set);
    }
    if (view == 11) {
        return ClusterColor(uv, sky);
    }
    if (view == 12) {
        return ShadowAtlasColor(uv);
    }
    if (view == 13) {
        return ShadowCascadesColor(uv);
    }
    if (view == 14) {
        return EnvCrossColor(uv, false);
    }
    if (view == 15) {
        return MirrorBallColor(uv);
    }
    if (view == 16) {
        return ReflectionWeightColor(uv, g0, g1, encoded);
    }
    if (view == 17) {
        return ScreenReflectionColor(uv, g0, g1, encoded);
    }
    if (view == 18) {
        return PuddleMaskColor(g1, encoded);
    }
    if (view == 19) {
        return ScreenReflectionBlurColor(uv, g0, g1, encoded);
    }
    if (view == 20) {
        return EnvCrossColor(uv, true);
    }
    if (view == 9) {
        return ResolveLinear(RHI_SAMPLE(tex4, uv).rgb, gTonemap);
    }
    float3 light = max(RHI_SAMPLE(tex4, uv).rgb, 0.0) * gTonemap.x;
    float peak = max(light.r, max(light.g, light.b));
    if (peak <= 1.0) {
        return Gray(0.4 * dot(LinearToSrgb(light), float3(0.2126, 0.7152, 0.0722)));
    }
    if (peak <= 2.0) {
        return float3(1.0, 1.0, 0.0);
    }
    if (peak <= 4.0) {
        return float3(1.0, 0.5, 0.0);
    }
    return peak <= 8.0 ? float3(1.0, 0.0, 0.0) : float3(1.0, 0.0, 1.0);
}

[shader("fragment")]
float4 PSDebugView(VSOut i) : SV_Target {
    float2 cell = (i.uv - gGrid.xy) / gGrid.z;
    int column  = int(floor(cell.x));
    int row     = int(floor(cell.y));
    int index   = row * gGridSize.x + column;
    if (cell.x < 0.0 || cell.y < 0.0 || column >= gGridSize.x || index >= gGridSize.y) {
        return float4(0.0, 0.0, 0.0, 1.0);
    }
    float2 uv = cell - float2(float(column), float(row));
    return float4(ViewColor(gTiles[index].x, uv), 1.0);
}
