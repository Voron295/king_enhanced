// Свет источника в точке вида: общая формула прохода освещения и отложенного
// прозрачного. Раскладка источника - rhi::DeferredLightConstants

struct DeferredLight {
    // xyz - позиция в пространстве вида, w - дальность (окно спада)
    float4 position;
    // rgb - цвет в линейном пространстве, w - тип (rhi::DeferredLightType)
    float4 color;
    // xyz - направление луча в пространстве вида, w - показатель спада конуса;
    // у луча фары - обёртка Ламберта
    float4 direction;
    // затухание a0, a1, a2; w - у луча фары начало света вдоль оси
    float4 attenuation;
    // косинусы половин внутреннего и внешнего углов конуса, z - 1 у лампы поддерева;
    // луч фары: высота среза над фарой и мягкость среза, м
    float4 spot;
    // луч фары: xyz - "вверх" поперёк оси, w - знак правой стороны
    float4 up;
    // луч фары: 1 / тангенс половины угла конуса, номер рисунка пятна, синус и косинус
    // наклона оси вниз от пола машины
    float4 beam;
    // номер вида тени + 1 (0 - без тени), сила тени, сдвиг точки по нормали на
    // метр расстояния до источника, начало света луча без тени
    float4 shadow;
};

static const int kLightSpot        = 2;
static const int kLightDirectional = 3;
static const int kLightBeam        = 4;
// Луч фары набирает силу за началом света s на участке sqrt(s * kBeamStartFadeScale)
static const float kBeamStartFadeScale = 0.5;
// rhi::kLightPatternCount
static const float kLightPatternCount = 2.0;
// Доля радиуса конуса, за которой свет гаснет к краю: с рисунком и без
static const float kPatternRim = 0.9;
static const float kPlainRim   = 0.5;

// Рисунки пятна фар подряд по u: сила света по направлениям, край вписанного круга -
// край конуса
RHI_TEXTURE2D(tex15, 15);

// Вид точки G-буфера - младшие два бита флагов в альфе цели нормали, выше - набор
// ламп (8 бит), бит 10 - мокрое (у мокрого сила блика в альфе альбедо - вес слоя
// отражения материала, в степени блика RT1.b при лужах - маска луж). Альфа - fp16,
// целые до 2048 в ней точны. Листва
// освещается с обёрткой Ламберта kFoliageWrap: нормали кроны - сфера вокруг её
// центра, обёртка даёт свет и её обратной стороне
static const int kGBufferLit       = 1;
static const int kGBufferSky       = 2;
static const int kGBufferFoliage   = 3;
static const int kGBufferKindMask  = 3;
static const int kGBufferSetShift  = 2;
static const int kGBufferSetMask   = 255;
static const int kGBufferWet       = 1024;
static const float kFoliageWrap    = 0.5;

// Кластеры прохода света, раскладка - rhi::kCluster*
static const int kClusterTilesX     = 16;
static const int kClusterTilesY     = 9;
static const int kClusterSlices     = 24;
static const int kClusterCountBits  = 12;
static const uint kClusterCountMask = 4095u;
static const uint kClusterMaxLights = 256u;
static const int kClusterIndexBits  = 9;

// Кластер точки: local - доля вьюпорта вида от левого верхнего угла, z - глубина
// вида, clusters - срезов на единицу log(z / y) и near первого среза. Результат -
// координаты в текстуре заголовков: x - тайл, y - срез
int2 ClusterCell(float2 local, float z, float4 clusters) {
    int tileX = clamp(int(local.x * float(kClusterTilesX)), 0, kClusterTilesX - 1);
    int tileY = clamp(int(local.y * float(kClusterTilesY)), 0, kClusterTilesY - 1);
    int slice = clamp(int(floor(log(max(z, 0.000001) / clusters.y) * clusters.x)), 0, kClusterSlices - 1);
    return int2(tileY * kClusterTilesX + tileX, slice);
}

// Нормаль G-буфера: октаэдр в [0, 1]
float3 DecodeOctahedron(float2 e) {
    e        = e * 2.0 - 1.0;
    float3 n = float3(e.x, e.y, 1.0 - abs(e.x) - abs(e.y));
    if (n.z < 0.0) {
        n.xy = (1.0 - abs(n.yx)) * float2(n.x >= 0.0 ? 1.0 : -1.0, n.y >= 0.0 ? 1.0 : -1.0);
    }
    return normalize(n);
}

// Нормаль луж: знаковый октаэдр с осью y вида. Нормаль дороги лежит у оси, где шаг
// fp16 меньше 1e-4 рад; при шаге 1e-3 рад отражение в луже прыгает на 1-2 пикселя от
// качания камеры на сотые доли градуса и плавного изменения нормали дороги
float3 DecodeUpOctahedron(float2 e) {
    float3 n = float3(e.x, e.y, 1.0 - abs(e.x) - abs(e.y));
    if (n.z < 0.0) {
        n.xy = (1.0 - abs(n.yx)) * float2(n.x >= 0.0 ? 1.0 : -1.0, n.y >= 0.0 ? 1.0 : -1.0);
    }
    return normalize(n.xzy);
}

// RT1.b у нормали знаковым октаэдром с осью y (лужи) - kGBufferUpNormal + маска луж
static const float kGBufferUpNormal      = 2.0;
static const float kGBufferUpNormalStart = 1.5;

float3 GBufferNormal(float4 g1) {
    return g1.z >= kGBufferUpNormalStart ? DecodeUpOctahedron(g1.xy) : DecodeOctahedron(g1.xy);
}

// Степень блика RT1.b - log2(степень) / 8; у воды с кубом окружения записана как
// -1 - значение: отражение краски воде не добавляется, своё у неё в слое
float GBufferPowerCode(float stored) {
    if (stored >= kGBufferUpNormalStart) {
        return stored - kGBufferUpNormal;
    }
    return stored < 0.0 ? -1.0 - stored : stored;
}

// Затухание D3D7, окно спада у дальности, конус D3D7 или рисунок луча фары,
// Ламберт, блик Блинна. Луч фары падает на землю почти по касательной: без
// обёртки Ламберта уклон земли от фары в несколько градусов гасит её целиком.
// visibility - доля прямого света, не закрытая тенью; surfaceWrap - обёртка
// Ламберта поверхности, у луча фары берётся большая из двух
void AccumulateLight(DeferredLight light, float3 pos, float3 normal, float3 toEye, float power, float visibility, float surfaceWrap, inout float3 diffuse, inout float3 specular) {
    int type = int(light.color.w);
    float3 toLight;
    float3 color   = light.color.rgb;
    float strength = 1.0;
    float wrap     = surfaceWrap;
    if (type == kLightDirectional) {
        toLight = -light.direction.xyz;
    } else {
        float3 delta = light.position.xyz - pos;
        float dist   = max(length(delta), 0.000001);
        if (dist >= light.position.w) {
            return;
        }
        toLight      = delta / dist;
        float ratio  = dist / light.position.w;
        float window = saturate(1.0 - ratio * ratio * ratio * ratio);
        strength     = window * window / max(light.attenuation.x + light.attenuation.y * dist + light.attenuation.z * dist * dist, 0.000001);
        if (type == kLightSpot) {
            float rho = dot(-toLight, light.direction.xyz);
            if (rho <= light.spot.y) {
                return;
            }
            if (rho < light.spot.x) {
                strength *= pow(max((rho - light.spot.y) / max(light.spot.x - light.spot.y, 0.000001), 0.0), light.direction.w);
            }
        } else if (type == kLightBeam) {
            float start = light.attenuation.w;
            float along = dot(-delta, light.direction.xyz);
            if (along <= start) {
                return;
            }
            wrap         = max(wrap, light.direction.w);
            float3 right = cross(light.direction.xyz, light.up.xyz) * light.up.w;
            float fade   = sqrt(start * kBeamStartFadeScale);
            float onset  = fade > 0.0 ? smoothstep(start, start + fade, along) : 1.0;
            // Высота над фарой по осям машины
            float height = dot(-delta, light.up.xyz) * light.beam.w - along * light.beam.z;
            if (height >= light.spot.x) {
                return;
            }
            float cut = smoothstep(0.0, light.spot.y, light.spot.x - height);
            // Точка рисунка: x вправо, y вниз, край конуса - 1
            float2 spot = float2(dot(-delta, right), dot(delta, light.up.xyz)) / along * light.beam.x;
            if (dot(spot, spot) >= 1.0) {
                return;
            }
            float rim = kPlainRim;
            if (light.beam.y >= 0.0) {
                float2 uv = float2((spot.x * 0.5 + 0.5 + light.beam.y) / kLightPatternCount, spot.y * 0.5 + 0.5);
                color *= RHI_SAMPLE_LEVEL(tex15, uv, 0.0).rgb;
                rim = kPatternRim;
            }
            color *= 1.0 - smoothstep(rim, 1.0, length(spot));
            strength *= onset * cut;
        }
    }
    strength *= visibility;
    float facing  = dot(normal, toLight);
    float lambert = (facing + wrap) / (1.0 + wrap);
    if (lambert <= 0.0) {
        return;
    }
    diffuse += color * lambert * strength;
    if (facing <= 0.0) {
        return;
    }
    float3 halfway = normalize(toLight + toEye);
    specular += color * pow(max(dot(normal, halfway), 0.0), power) * strength;
}

// Tone mapping Khronos PBR Neutral без сдвига чёрного. Цвет, у которого наибольший
// канал не выше start, не меняется; выше канал плавно подходит к 1 с сохранением
// оттенка, а избыток уводит цвет в белый со скоростью desaturation
float3 CompressHighlights(float3 color, float start, float desaturation) {
    float peak = max(color.r, max(color.g, color.b));
    if (peak <= start) {
        return color;
    }
    float range      = 1.0 - start;
    float compressed = 1.0 - range * range / max(peak - start + range, 0.000001);
    float white      = 1.0 - 1.0 / (desaturation * (peak - compressed) + 1.0);
    return lerp(color * (compressed / peak), float3(compressed, compressed, compressed), white);
}

// tonemap: x - экспозиция, y - начало сжатия, z - обесцвечивание
float3 ResolveLinear(float3 color, float4 tonemap) {
    return LinearToSrgb(CompressHighlights(max(color, 0.0) * tonemap.x, tonemap.y, tonemap.z));
}
