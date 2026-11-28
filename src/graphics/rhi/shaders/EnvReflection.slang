// Отражение окружения по кубу: направление в мире -> куб, доля отражения, уровень
// мипа по шероховатости, коррекция параллакса посредником. Общее для прохода отражений и
// просмотра G-буфера. Раскладка куба - как у D3D (+X, -X, +Y, -Y, +Z, -Z, Y вверх),
// мир игры - Z вверх, Y вперёд: оси Y и Z меняются местами. С ENV_DEPTH_CUBE -
// куб чтения в tex10 (rhi::kEnvCubeSlot) и коррекция по его глубине (в альфе
// уровня 0 - расстояние от точки съёмки до поверхности), дальний куб в tex14
// (rhi::kEnvFarCubeSlot)

// rhi::EnvProxyMode
static const int kEnvProxyBox    = 1;
static const int kEnvProxySphere = 2;
static const int kEnvProxyDepth  = 3;
// Коррекция бокса гаснет от этой доли полуразмера до края: точка вне бокса
// берёт выборку по самому лучу, а граница не видна
static const float kEnvProxyFadeStart = 0.35;
// Отражённый вверх луч, чья точка выхода из бокса видна из точки съёмки ниже
// горизонта, уходит к самому лучу на этой полосе высоты направления: на открытом
// месте стенка бокса - выдумка, и выборка под горизонтом дала бы асфальт вместо неба
static const float kEnvHorizonBand = 0.1;
// Точка у пола или потолка бокса сдвигается внутрь на столько, м
static const float kEnvProxyFloorGap = 0.01;
// Направление без компоненты вдоль оси
static const float kEnvTinyDirection = 0.00001;

float3 EnvCubeDirection(float3 world) {
    return float3(world.x, world.z, world.y);
}

// Степень Блинна -> шероховатость GGX
float EnvRoughness(float power) {
    return sqrt(2.0 / (max(power, 0.0) + 2.0));
}

// Уровни куба поровну делят корень шероховатости: уровень 0 - зеркало, последний -
// шероховатость 1
float EnvRoughnessMip(float roughness, float maxMip) {
    return sqrt(saturate(roughness)) * maxMip;
}

float EnvMipLevel(float power, float maxMip) {
    return EnvRoughnessMip(EnvRoughness(power), maxMip);
}

float EnvMipRoughness(float level, float maxMip) {
    float t = maxMip > 0.0 ? saturate(level / maxMip) : 0.0;
    return t * t;
}

// Направление в пространстве куба на точку st грани face (st от -1 до 1, y вверх)
float3 EnvFaceDirection(int face, float2 st) {
    float3 right   = float3(1.0, 0.0, 0.0);
    float3 up      = float3(0.0, 1.0, 0.0);
    float3 forward = float3(0.0, 0.0, 1.0);
    if (face == 0) {
        right   = float3(0.0, 0.0, -1.0);
        forward = float3(1.0, 0.0, 0.0);
    } else if (face == 1) {
        right   = float3(0.0, 0.0, 1.0);
        forward = float3(-1.0, 0.0, 0.0);
    } else if (face == 2) {
        up      = float3(0.0, 0.0, -1.0);
        forward = float3(0.0, 1.0, 0.0);
    } else if (face == 3) {
        up      = float3(0.0, 0.0, 1.0);
        forward = float3(0.0, -1.0, 0.0);
    } else if (face == 5) {
        right   = float3(-1.0, 0.0, 0.0);
        forward = float3(0.0, 0.0, -1.0);
    }
    return forward + right * st.x + up * st.y;
}

// Доля отражённого окружения по F0, косинусу угла взгляда и шероховатости GGX:
// аналитическое приближение свёртки Френеля и маскирования микрограней по лепестку
// (таблица split-sum). У шероховатой поверхности на скользящем угле доля намного
// меньше 1: часть лепестка уходит под поверхность и закрыта соседними микрогранями
static const float4 kEnvBrdfScale  = float4(-1.0, -0.0275, -0.572, 0.022);
static const float4 kEnvBrdfOffset = float4(1.0, 0.0425, 1.04, -0.04);
static const float kEnvBrdfGrazing = -9.28;
static const float kEnvBrdfBias    = 1.04;

float EnvBrdfWeight(float f0, float cosTheta, float roughness) {
    // Приближение задано по корню шероховатости GGX
    float4 r   = sqrt(saturate(roughness)) * kEnvBrdfScale + kEnvBrdfOffset;
    float a004 = min(r.x * r.x, exp2(kEnvBrdfGrazing * saturate(cosTheta))) * r.x + r.y;
    float2 ab  = float2(-kEnvBrdfBias, kEnvBrdfBias) * a004 + r.zw;
    return f0 * ab.x + ab.y;
}

// Лепесток отражения с вытягиванием stretch: x - шероховатость поперёк, y - вдоль
// плоскости луча и нормали; площадь лепестка та же, что у круглого
float2 ReflectLobe(float roughness, float stretch) {
    float root = sqrt(max(stretch, 1.0));
    return float2(roughness / root, roughness * root);
}

// Выход луча из сферы радиуса radius вокруг center: направление из center на точку
// выхода; точка вне сферы - сам луч
float3 EnvSphereDirection(float3 pos, float3 ray, float3 center, float radius) {
    float3 d = pos - center;
    float b  = dot(d, ray);
    float c  = dot(d, d) - radius * radius;
    if (c >= 0.0) {
        return ray;
    }
    float t = -b + sqrt(max(b * b - c, 0.0));
    return normalize(d + ray * t);
}

// Направление выборки куба для луча из точки pos в мире по направлению ray:
// точка выхода из посредника относительно точки съёмки probe
float3 EnvProxyDirection(float3 pos, float3 ray, float3 probe, float4 boxMin, float4 boxMax) {
    int mode = int(boxMin.w + 0.5);
    if (mode == kEnvProxyBox) {
        // Мокрая дорога лежит на полу бокса: гашение - только по горизонтали
        float3 center = (boxMin.xyz + boxMax.xyz) * 0.5;
        float3 extent = max((boxMax.xyz - boxMin.xyz) * 0.5, kEnvTinyDirection);
        float2 inside = abs(pos.xy - center.xy) / extent.xy;
        float weight  = 1.0 - smoothstep(kEnvProxyFadeStart, 1.0, max(inside.x, inside.y));
        if (weight <= 0.0) {
            return ray;
        }
        pos.z = clamp(pos.z, boxMin.z + kEnvProxyFloorGap, boxMax.z - kEnvProxyFloorGap);
        float3 safe = float3(abs(ray.x) > kEnvTinyDirection ? ray.x : kEnvTinyDirection, abs(ray.y) > kEnvTinyDirection ? ray.y : kEnvTinyDirection, abs(ray.z) > kEnvTinyDirection ? ray.z : kEnvTinyDirection);
        float3 exits = max((boxMax.xyz - pos) / safe, (boxMin.xyz - pos) / safe);
        float t     = min(exits.x, min(exits.y, exits.z));
        if (t <= 0.0) {
            return ray;
        }
        float3 corrected = normalize(pos + ray * t - probe);
        if (ray.z > 0.0) {
            weight *= saturate((corrected.z + kEnvHorizonBand) / kEnvHorizonBand);
        }
        return normalize(lerp(ray, corrected, weight));
    }
    if (mode == kEnvProxySphere) {
        return EnvSphereDirection(pos, ray, probe, boxMax.w);
    }
    return ray;
}

#ifdef ENV_DEPTH_CUBE
RHI_TEXTURE_CUBE(tex10, 10);
// Дальний куб (rhi::kEnvFarCubeSlot): тот же снимок без ближнего, дыры заполнены
// окружающей далью
RHI_TEXTURE_CUBE(tex14, 14);

// Коррекция по глубине куба: шаги по лучу t = d0 s / (1 - s) (d0 - расстояние
// точки от точки съёмки) до t = 19 d0 - ровно по углу из точки съёмки, дальше
// ошибка направления меньше 3 градусов. Сбой поиска уводит выборку в дальний куб,
// поэтому шаги частые
static const int kEnvDepthSteps   = 12;
static const int kEnvDepthRefine  = 5;
static const float kEnvDepthReach = 0.95;
// Переход за поверхность засчитывается, если после деления пополам точка луча от
// неё не дальше этого: м плюс расстояние от точки съёмки на столько ширин текселя
// куба (ступень глубины по текселю у наклонной поверхности) плюс остаток деления.
// Иначе луч прошёл за предметом, видимым из точки съёмки, а не через него
static const float kEnvDepthThickness       = 0.5;
static const float kEnvDepthThicknessTexels = 6.0;
// Корень зазора по сглаженной глубине - не дальше этой доли последнего отрезка от него
static const float kEnvDepthSecantReach = 1.0;
static const float kEnvDepthMinStart    = 0.5;

// Точка относительно точки съёмки: насколько она дальше видимой поверхности по
// своему направлению (меньше нуля - перед поверхностью)
float EnvDepthGap(float3 p) {
    return length(p) - RHI_SAMPLE_LEVEL(tex10, EnvCubeDirection(p), 0.0).a;
}

float EnvCubeSize() {
    uint width;
    uint height;
    tex10.GetDimensions(width, height);
    return float(width);
}

// Направление dir (пространство куба) на середину его текселя уровня 0 куба
// размера size: выборка там - сам тексель без смешивания с соседями
float3 EnvTexelCenter(float3 dir, float size) {
    float3 a       = abs(dir);
    float major    = max(a.x, max(a.y, a.z));
    float3 st      = dir / major;
    float3 snapped = (min(floor((st * 0.5 + 0.5) * size), size - 1.0) + 0.5) / size * 2.0 - 1.0;
    if (a.x >= major) {
        return float3(st.x, snapped.y, snapped.z);
    }
    if (a.y >= major) {
        return float3(snapped.x, st.y, snapped.z);
    }
    return float3(snapped.x, snapped.y, st.z);
}

// EnvDepthGap по глубине текселя. Сглаженная глубина между краем столба и далью за
// ним проходит все расстояния между ними: луч, прошедший за столбом на любом
// расстоянии, пересёк бы её у самого края, и столб отразился бы стеной до горизонта
float EnvDepthTexelGap(float3 p, float size) {
    return length(p) - RHI_SAMPLE_LEVEL(tex10, EnvTexelCenter(EnvCubeDirection(p), size), 0.0).a;
}

// Переход луча за поверхность, видимую из точки съёмки: crossing - точка перехода
// относительно точки съёмки. free - путь по лучу, на котором заведомо ничего нет
// (отражение по экрану прошло его перед всем видимым): переход ищется только дальше
bool EnvDepthCrossing(float3 pos, float3 ray, float3 probe, float free, out float3 crossing) {
    crossing      = ray;
    float size    = EnvCubeSize();
    float3 x      = pos - probe;
    float start   = max(length(x), kEnvDepthMinStart);
    float prevT   = 0.0;
    // Точка, сама закрытая от точки съёмки, переход засчитывает только после выхода
    // луча перед поверхность
    float prevGap = length(x) > kEnvDepthMinStart ? EnvDepthGap(x) : -1.0;
    if (free > 0.0) {
        prevT   = free;
        prevGap = EnvDepthTexelGap(x + ray * free, size);
    }
    for (int k = 1; k <= kEnvDepthSteps; k++) {
        float s = kEnvDepthReach * float(k) / float(kEnvDepthSteps);
        float t = start * s / (1.0 - s);
        if (t <= prevT) {
            continue;
        }
        float gap = EnvDepthTexelGap(x + ray * t, size);
        if (gap >= 0.0 && prevGap < 0.0) {
            float a  = prevT;
            float b  = t;
            float gb = gap;
            for (int r = 0; r < kEnvDepthRefine; r++) {
                float m  = (a + b) * 0.5;
                float gm = EnvDepthTexelGap(x + ray * m, size);
                if (gm >= 0.0) {
                    b  = m;
                    gb = gm;
                } else {
                    a = m;
                }
            }
            float3 back = x + ray * b;
            if (gb <= kEnvDepthThickness + length(back) * kEnvDepthThicknessTexels * 2.0 / size + (b - a)) {
                // Точка - корень линейного зазора по сглаженной глубине на концах
                // отрезка: деление по текселям ставит её ступенями
                float sa = EnvDepthGap(x + ray * a);
                float sb = EnvDepthGap(back);
                float h  = sb > sa ? max(a + (b - a) * clamp(-sa / (sb - sa), -kEnvDepthSecantReach, 1.0 + kEnvDepthSecantReach), 0.5 * b) : b;
                crossing = x + ray * h;
                return true;
            }
        }
        prevT   = t;
        prevGap = gap;
    }
    return false;
}

// Выборка куба: направление в мире и слой (дальний куб или куб чтения)
struct EnvPick {
    float3 dir;
    bool farLayer;
};

// Направление и слой выборки для луча из точки pos в мире по направлению ray.
// Отражение по экрану знает больше куба, снятого из другой точки: где его луч попал
// (hit - путь до попадания, м), куб берётся по направлению на ту же точку - тот же
// предмет там же; где промахнулся, на пути free по лучу ничего нет, и переход по
// глубине куба ищется только дальше. Ближнее в отражение берётся только найденным:
// попаданием или переходом. Промах берёт дальний куб (farProbe: точка его съёмки,
// w - радиус сферы-посредника, 0 - дальнего куба нет): в кубе чтения по самому лучу
// стоит ближний предмет, мимо которого луч прошёл, - вторая копия со сдвигом
// параллакса; в дальнем на его месте даль, которая за ним
EnvPick EnvParallaxPick(float3 pos, float3 ray, float3 probe, float4 boxMin, float4 boxMax, float4 farProbe, float hit, float free) {
    EnvPick pick;
    pick.dir      = ray;
    pick.farLayer = false;
    if (hit > 0.0) {
        float3 target = pos + ray * hit - probe;
        float len     = length(target);
        if (len > kEnvDepthMinStart) {
            pick.dir = target / len;
            return pick;
        }
    }
    if (int(boxMin.w + 0.5) != kEnvProxyDepth) {
        pick.dir = EnvProxyDirection(pos, ray, probe, boxMin, boxMax);
        return pick;
    }
    float3 crossing;
    if (EnvDepthCrossing(pos, ray, probe, free, crossing)) {
        pick.dir = normalize(crossing);
        return pick;
    }
    if (farProbe.w > 0.0) {
        pick.farLayer = true;
        pick.dir = EnvSphereDirection(pos, ray, farProbe.xyz, farProbe.w);
    }
    return pick;
}

// Выборка слоя по направлению dir в пространстве куба; через ?: HLSL читал бы оба куба
float4 EnvSampleLayer(float3 dir, float level, bool farLayer) {
    if (farLayer) {
        return RHI_SAMPLE_LEVEL(tex14, dir, level);
    }
    return RHI_SAMPLE_LEVEL(tex10, dir, level);
}

// Выборок вытянутого отражения куба; полуширина их равномерного разброса на
// отклонение лепестка, который они добавляют
static const int kEnvStretchTaps    = 4;
static const float kEnvStretchSpread = 1.79;
// Выборка под плоскостью поверхности закрыта ею самой (маскирование микрограней): вес
// растёт от плоскости до этого косинуса над ней, остальные выборки перенормируются -
// иначе нижняя часть вытянутого лепестка берёт землю под горизонтом точки съёмки
static const float kEnvHorizonSoftness = 0.05;

// Куб (дальний при farLayer) по направлению dir (пространство куба) лепестком
// ReflectLobe: уровень - по шероховатости поперёк, вдоль плоскости луча и нормали
// normal (у дороги - вертикаль экрана) kEnvStretchTaps выборок добирают лепесток до
// шероховатости вдоль
float3 EnvSampleStretched(float3 dir, float3 normal, float roughness, float stretch, float maxMip, bool farLayer) {
    float2 lobe = ReflectLobe(roughness, stretch);
    float level = EnvRoughnessMip(lobe.x, maxMip);
    float3 axis = normal - dir * dot(normal, dir);
    float len   = length(axis);
    if (stretch <= 1.0 || len < kEnvTinyDirection) {
        return EnvSampleLayer(dir, level, farLayer).rgb;
    }
    axis /= len;
    float spread = sqrt(max(lobe.y * lobe.y - lobe.x * lobe.x, 0.0)) * kEnvStretchSpread;
    float3 sum   = float3(0.0, 0.0, 0.0);
    float total  = 0.0;
    for (int t = 0; t < kEnvStretchTaps; t++) {
        float offset = ((float(t) + 0.5) / float(kEnvStretchTaps) * 2.0 - 1.0) * spread;
        float3 tap   = normalize(dir + axis * offset);
        float w      = saturate(dot(tap, normal) / kEnvHorizonSoftness);
        sum += EnvSampleLayer(tap, level, farLayer).rgb * w;
        total += w;
    }
    if (total <= 0.0) {
        return EnvSampleLayer(dir, level, farLayer).rgb;
    }
    return sum / total;
}

// Огни: светящийся шар радиуса w м с яркостью rgb (линейная) в мире, отражённый
// лепестком GGX той же шероховатости и вытягивания, что у куба. Лепесток - в
// плоскости смещений отражённого луча (тангенсы, оси поперёк и вдоль плоскости луча
// и нормали) с шириной b = 2a по осям; диск огня углового радиуса t, свёрнутый с
// ним, - тот же лепесток с шириной sqrt(b^2 + t^2): точны энергия и яркость в
// середине, а у почти зеркала это круглое пятно размером с огонь
struct EnvLightLobe {
    float3 ray;
    float3 normal;
    float3 across;
    float3 along;
    // Квадраты ширины лепестка поперёк и вдоль
    float2 width2;
};

// Ближе этого угол огня не растёт: проезжающая рядом фара иначе залила бы
// отражение целиком, м (EnvProbe kNearLightDistance)
static const float kEnvLightNearDistance = 5.0;
// Огонь в самой точке поверхности не берётся, м
static const float kEnvLightMinDistance = 0.01;
// Шероховатость не меньше этой: у зеркала лепесток вырождается
static const float kEnvLightMinRoughness = 0.002;
// Огонь почти поперёк луча и дальше не светит
static const float kEnvLightMinCos = 0.001;
// Вклад огня меньше этого (линейный) не считается, закрытие для него не читается
static const float kEnvLightMinRadiance = 0.0001;

EnvLightLobe MakeEnvLightLobe(float3 ray, float3 normal, float roughness, float stretch) {
    EnvLightLobe lobe;
    float2 width = ReflectLobe(max(roughness, kEnvLightMinRoughness), stretch) * 2.0;
    lobe.ray     = ray;
    lobe.normal  = normal;
    lobe.width2  = width * width;
    float3 along = normal - ray * dot(normal, ray);
    float len    = length(along);
    if (len < kEnvTinyDirection) {
        float3 helper = abs(ray.z) < 0.9 ? float3(0.0, 0.0, 1.0) : float3(1.0, 0.0, 0.0);
        along         = normalize(cross(cross(ray, helper), ray));
    } else {
        along /= len;
    }
    lobe.along  = along;
    lobe.across = cross(ray, along);
    return lobe;
}

// Отражение огня light (в мире, w - радиус, м) яркости color.rgb из точки pos.
// Огонь, закрытый из точки съёмки probe тем, что в кубе ближе него больше чем на
// color.w м, не светит
float3 EnvLightReflection(EnvLightLobe lobe, float3 pos, float3 probe, float4 light, float4 color) {
    float3 toLight = light.xyz - pos;
    float distance = length(toLight);
    if (distance < kEnvLightMinDistance) {
        return float3(0.0, 0.0, 0.0);
    }
    float3 l      = toLight / distance;
    float c       = dot(l, lobe.ray);
    float horizon = saturate(dot(l, lobe.normal) / kEnvHorizonSoftness);
    if (c < kEnvLightMinCos || horizon <= 0.0) {
        return float3(0.0, 0.0, 0.0);
    }
    float angle    = atan(light.w / max(distance, kEnvLightNearDistance));
    float angle2   = angle * angle;
    float2 width2  = lobe.width2 + angle2;
    float2 offset  = float2(dot(l, lobe.across), dot(l, lobe.along)) / c;
    float q        = 1.0 + offset.x * offset.x / width2.x + offset.y * offset.y / width2.y;
    // Плотность лепестка на телесный угол: плоскость тангенсов -> сфера, 1 / c^3
    float share    = angle2 * horizon / (sqrt(width2.x * width2.y) * q * q * c * c * c);
    float3 radiance = color.rgb * share;
    if (max(radiance.r, max(radiance.g, radiance.b)) < kEnvLightMinRadiance) {
        return float3(0.0, 0.0, 0.0);
    }
    float3 fromProbe = light.xyz - probe;
    float probeDistance = length(fromProbe);
    if (probeDistance > kEnvLightMinDistance) {
        float surface = RHI_SAMPLE_LEVEL(tex10, EnvCubeDirection(fromProbe / probeDistance), 0.0).a;
        radiance *= saturate((surface - probeDistance) / max(color.w, kEnvLightMinDistance) + 1.0);
    }
    return radiance;
}

#endif
