// Отражение по экрану (SSR). Источник - копия цели света после прохода света и
// тумана (tex11, rhi::kSsrSourceSlot): rgb - освещённый кадр в линейном, a -
// глубина вида; мипы копии - размытие цвета резкого пути. Луч идёт в пространстве
// вида копии: равными шагами по экрану с перспективной глубиной, с зерном по
// пикселю и добавочной выборкой там, где луч уходит за глубину прошлой; найденное
// пересечение уточняется делением отрезка пополам и секущей. Уверенность
// гаснет у краёв вьюпорта, на лучах к камере, к концу дальности и у шероховатых.
// Размытие шероховатых целиком (с уверенностью) - ScreenReflectionBlur.slang.
// Раскладка - rhi::SsrConstants

struct SsrSource {
    // Мир -> вид копии: координата вида c = dot(float4(мир, 1), worldToView[c])
    float4 worldToView[3];
    // _11, _22, _31, _32 проекции вида копии
    float4 projection;
    // Вьюпорт вида копии в пикселях цели: x, y, 1 / ширина, 1 / высота
    float4 viewport;
    // Ширина и высота копии, наибольший уровень мипа, w: 1 - копия есть
    float4 target;
    // Шагов, толщина (м), дальность луча (м), порог шероховатости GGX
    float4 params;
    // Доля края вьюпорта под угасание, множитель размытия, z: 1 - только SSR (отладка)
    float4 fade;
};

RHI_TEXTURE2D(tex11, 11);

// ReflectionSettings::kMaxSsrSteps
static const int kSsrMaxSteps = 64;
static const int kSsrRefineSteps = 5;
// Луч не подходит к камере ближе, м
static const float kSsrNearZ = 0.05;
// Первые пиксели луча - сама поверхность
static const float kSsrMinPixels = 1.5;
// Лучи к камере гаснут до этой доли направления на камеру
static const float kSsrCameraFade = 0.35;
// Последняя доля дальности луча - угасание
static const float kSsrDistanceFade = 0.25;
// Полное SSR - у шероховатости до этой доли порога
static const float kSsrRoughStart = 0.6;
// Сдвиг начала луча по нормали: постоянный и на метр глубины, м
static const float kSsrBiasBase  = 0.02;
static const float kSsrBiasPerZ  = 0.002;
// Выборок вытянутого по вертикали экрана отражения
static const int kSsrStretchTaps = 4;
// Добавочная выборка - там, где луч за глубиной прошлой: на долю этой глубины и м
static const float kSsrProbeShare = 0.005;
static const float kSsrProbeBase  = 0.02;
// Пересечение по сглаженной глубине ищется и за последним отрезком деления, не
// дальше стольких его длин
static const float kSsrSecantReach = 1.0;
// Глубина копии согласна с глубиной попадания до м и доли глубины (плюс тексель
// уровня мипа), гаснет к удвоенному допуску
static const float kSsrSourceDepthBase  = 0.25;
static const float kSsrSourceDepthShare = 0.05;
// Больше наибольшего уровня мипа копии (DeferredRenderer::kSsrMipLevels)
static const int kSsrSourceMaxLevels  = 8;
static const float kSsrSourceRestMin  = 0.001;

float3 SsrWorldToView(float3 world, SsrSource s) {
    float4 p = float4(world, 1.0);
    return float3(dot(p, s.worldToView[0]), dot(p, s.worldToView[1]), dot(p, s.worldToView[2]));
}

float3 SsrWorldToViewDirection(float3 dir, SsrSource s) {
    return float3(dot(dir, s.worldToView[0].xyz), dot(dir, s.worldToView[1].xyz), dot(dir, s.worldToView[2].xyz));
}

float3 SsrOriginBias(float3 pos, float3 normal) {
    return pos + normal * (kSsrBiasBase + kSsrBiasPerZ * abs(pos.z));
}

// Точка вида -> пиксель цели копии, z - 1 / глубина
float3 SsrProject(float3 p, SsrSource s) {
    float2 ndc = float2(p.x * s.projection.x / p.z + s.projection.z, p.y * s.projection.y / p.z + s.projection.w);
    float2 px  = (float2(ndc.x, -ndc.y) * 0.5 + 0.5) / s.viewport.zw + s.viewport.xy;
    return float3(px, 1.0 / p.z);
}

// Зерно шагов по пикселю (interleaved gradient noise): без него на гладком видны
// ступени шагов
float SsrJitter(float2 pixel) {
    return frac(52.9829189 * frac(dot(floor(pixel), float2(0.06711056, 0.00583715))));
}

// Глубина вида в пикселе цели копии. С SSR_DEPTH_BUFFER - из буфера глубины того же
// кадра (SsrBufferDepth подключающего шейдера): в альфе RGBA16F копии на 50-100 м
// шаг 3-6 см, и точка попадания при медленном движении камеры перескакивает
float SsrSceneDepth(float2 px) {
#ifdef SSR_DEPTH_BUFFER
    return SsrBufferDepth(px);
#else
    return RHI_FETCH(tex11, px.x, px.y).a;
#endif
}

// Глубина между центрами пикселей - билинейно по четырём соседям: у ступенчатой по
// пикселям глубины точка пересечения прыгает с пикселя на пиксель
float SsrSceneDepthSmooth(float2 px) {
    float2 base = floor(px - 0.5);
    float2 f    = px - 0.5 - base;
    float2 c    = base + 0.5;
    float top    = lerp(SsrSceneDepth(c), SsrSceneDepth(c + float2(1.0, 0.0)), f.x);
    float bottom = lerp(SsrSceneDepth(c + float2(0.0, 1.0)), SsrSceneDepth(c + float2(1.0, 1.0)), f.x);
    return lerp(top, bottom, f.y);
}

// Наибольшая доля отрезка h0 -> h0 + d внутри [lo, hi]
float SsrClipSegment(float2 h0, float2 d, float2 lo, float2 hi) {
    float t = 1.0;
    if (d.x > 0.0) {
        t = min(t, (hi.x - h0.x) / d.x);
    } else if (d.x < 0.0) {
        t = min(t, (lo.x - h0.x) / d.x);
    }
    if (d.y > 0.0) {
        t = min(t, (hi.y - h0.y) / d.y);
    } else if (d.y < 0.0) {
        t = min(t, (lo.y - h0.y) / d.y);
    }
    return max(t, 0.0);
}

// Попадание луча: пиксель цели копии, глубина вида, путь по лучу (м), уверенность
// (0 - промах). free - путь по лучу (м), на котором луч заведомо перед всем видимым:
// у промаха там ничего нет, и куб не должен находить там предметов
struct SsrHit {
    float2 px;
    float z;
    float travel;
    float confidence;
    float free;
};

// Путь по лучу origin -> end длины len до доли t отрезка на экране (h0z, h1z - 1 /
// глубина концов): глубина вдоль отрезка в виде линейна
float SsrTravel(float3 origin, float3 end, float h0z, float h1z, float t, float len) {
    float z = 1.0 / lerp(h0z, h1z, t);
    return (abs(end.z - origin.z) > 0.0001 ? saturate((z - origin.z) / (end.z - origin.z)) : t) * len;
}

// Марш луча из точки origin по направлению dir (вид копии, dir единичный)
SsrHit SsrMarch(float3 origin, float3 dir, float roughness, float jitter, SsrSource s) {
    SsrHit miss;
    miss.px         = float2(0.0, 0.0);
    miss.z          = 0.0;
    miss.travel     = 0.0;
    miss.confidence = 0.0;
    miss.free       = 0.0;
    if (s.target.w <= 0.0 || roughness >= s.params.w || origin.z <= kSsrNearZ) {
        return miss;
    }
    float maxDistance = s.params.z;
    float len         = maxDistance;
    if (dir.z < 0.0) {
        len = min(len, (origin.z - kSsrNearZ) / -dir.z);
    }
    if (len <= 0.0) {
        return miss;
    }
    float3 end  = origin + dir * len;
    float3 h0   = SsrProject(origin, s);
    float3 h1   = SsrProject(end, s);
    float2 lo   = s.viewport.xy;
    float2 hi   = s.viewport.xy + 1.0 / s.viewport.zw - 1.0;
    float2 d    = h1.xy - h0.xy;
    float span  = length(d);
    float tMax  = SsrClipSegment(h0.xy, d, lo, hi);
    if (span * tMax < kSsrMinPixels) {
        return miss;
    }
    // Кандидат - переход луча с ближней стороны поверхности на дальнюю. После
    // уточнения луч у настоящей поверхности уходит за неё не дальше остатка шага, а у
    // края предмета, за которым луч прошёл, остаётся разрыв глубины - марш идёт дальше.
    // Если луч за шаг уходит за глубину прошлой выборки, перед шагом - ещё выборка там,
    // где он чуть за ней: иначе конец тонкого предмета (верх столба, край крыши) между
    // шагами теряется, край отражения рвётся по зерну и при движении камеры скачет
    int steps       = clamp(int(s.params.x), 1, kSsrMaxSteps);
    float prevT     = 0.0;
    float prevZ     = origin.z;
    float prevScene = -1.0;
    bool front      = true;
    bool probed     = false;
    float hitT      = -1.0;
    // Луч пока ни разу не был за видимой поверхностью: до freeT перед ней
    bool clear      = true;
    float freeT     = 0.0;
    int k           = 0;
    for (int i = 0; i < kSsrMaxSteps * 2; i++) {
        if (k >= steps) {
            break;
        }
        float t      = (float(k) + 1.0 - jitter) / float(steps) * tMax;
        float rayZ   = 1.0 / lerp(h0.z, h1.z, t);
        float target = prevScene * (1.0 + kSsrProbeShare) + kSsrProbeBase;
        bool probe   = front && !probed && prevScene > 0.0 && prevZ < target && target < rayZ;
        if (probe) {
            float probeT = (1.0 / target - h0.z) / (h1.z - h0.z);
            probe        = probeT > prevT && probeT < t;
            if (probe) {
                t    = probeT;
                rayZ = target;
            }
        }
        probed = probe;
        if (!probe) {
            k++;
        }
        if (t * span >= kSsrMinPixels) {
            float scene = SsrSceneDepth(lerp(h0.xy, h1.xy, t));
            float gap   = rayZ - scene;
            if (gap > 0.0 && front && gap < s.params.y + abs(rayZ - prevZ)) {
                float a = prevT;
                float b = t;
                for (int r = 0; r < kSsrRefineSteps; r++) {
                    float m  = (a + b) * 0.5;
                    float mz = 1.0 / lerp(h0.z, h1.z, m);
                    if (mz > SsrSceneDepth(lerp(h0.xy, h1.xy, m))) {
                        b = m;
                    } else {
                        a = m;
                    }
                }
                float az   = 1.0 / lerp(h0.z, h1.z, a);
                float bz   = 1.0 / lerp(h0.z, h1.z, b);
                float rest = abs(bz - az);
                if (bz - SsrSceneDepth(lerp(h0.xy, h1.xy, b)) <= s.params.y + rest) {
                    // Пересечение - корень линейного зазора по сглаженной глубине на
                    // концах последнего отрезка: без этого попадание квантуется долей
                    // шага деления и при движении камеры скачет. Корень может лежать
                    // и рядом с отрезком: деление шло по глубине пикселей
                    float ga = az - SsrSceneDepthSmooth(lerp(h0.xy, h1.xy, a));
                    float gb = bz - SsrSceneDepthSmooth(lerp(h0.xy, h1.xy, b));
                    hitT     = gb > ga ? max(a + (b - a) * clamp(-ga / (gb - ga), -kSsrSecantReach, 1.0 + kSsrSecantReach), 0.0) : b;
                    break;
                }
            }
            front     = gap <= 0.0;
            prevScene = scene;
            clear     = clear && front;
        }
        if (clear) {
            freeT = t;
        }
        prevT = t;
        prevZ = rayZ;
    }
    if (hitT < 0.0) {
        miss.free = SsrTravel(origin, end, h0.z, h1.z, freeT, len);
        return miss;
    }
    SsrHit hit;
    hit.px          = lerp(h0.xy, h1.xy, hitT);
    hit.z           = 1.0 / lerp(h0.z, h1.z, hitT);
    hit.travel      = SsrTravel(origin, end, h0.z, h1.z, hitT, len);
    hit.free        = hit.travel;
    float2 edge     = min(hit.px - lo, hi - hit.px) * s.viewport.zw;
    float edgeFade  = s.fade.x > 0.0 ? saturate(min(edge.x, edge.y) / s.fade.x) : 1.0;
    float camFade   = saturate((dir.z + kSsrCameraFade) / kSsrCameraFade);
    float farFade   = saturate((1.0 - hit.travel / maxDistance) / kSsrDistanceFade);
    float roughFade = 1.0 - smoothstep(s.params.w * kSsrRoughStart, s.params.w, roughness);
    hit.confidence  = edgeFade * camFade * farFade * roughFade;
    return hit;
}

// Пикселей цели копии на метр на глубине вида z
float SsrPixelsPerMeter(float z, SsrSource s) {
    return s.projection.y * 0.5 / (s.viewport.w * max(z, kSsrNearZ));
}

// Насколько глубина копии a (на уровне мипа - средняя по его текселю) согласна с
// глубиной попадания z: 1 - та же поверхность, 0 - в выборку вошло то, что за
// предметом или перед ним. texel - тексель уровня в метрах на глубине z: наклонная
// поверхность меняет глубину в его пределах. NaN и бесконечность неба - несогласие
float SsrDepthAgreement(float a, float z, float texel) {
    float tolerance = kSsrSourceDepthBase + kSsrSourceDepthShare * z + texel;
    float dev       = abs(a - z);
    return dev < 2.0 * tolerance ? saturate(2.0 - dev / tolerance) : 0.0;
}

// Цвет копии в пикселе px с уровня мипа lod без фона за краем предмета на глубине z:
// мип усредняет предмет с небом или дальним фоном за ним и даёт светлую кайму у
// силуэта отражения. Доля уровня, чья средняя глубина не согласна с z, уходит
// уровню на единицу мельче; на уровне 0 - четыре соседних пикселя с весом по глубине
float3 SsrSourceColor(float2 px, float lod, float z, SsrSource s) {
    float metersPerPixel = 1.0 / SsrPixelsPerMeter(z, s);
    float2 uv            = px / s.target.xy;
    float3 color         = float3(0.0, 0.0, 0.0);
    float rest           = 1.0;
    float level          = lod;
    for (int i = 0; i < kSsrSourceMaxLevels; i++) {
        if (level <= 0.0) {
            break;
        }
        float4 c = RHI_SAMPLE_LEVEL(tex11, uv, level);
        float w  = SsrDepthAgreement(c.a, z, exp2(level) * metersPerPixel) * rest;
        color += c.rgb * w;
        rest -= w;
        if (rest <= kSsrSourceRestMin) {
            return color;
        }
        level -= 1.0;
    }
    float4 c = RHI_SAMPLE_LEVEL(tex11, uv, 0.0);
    float w  = SsrDepthAgreement(c.a, z, metersPerPixel);
    if (w < 1.0) {
        float2 base    = floor(px - 0.5);
        float2 f       = px - 0.5 - base;
        float3 matched = float3(0.0, 0.0, 0.0);
        float total    = 0.0;
        for (int k = 0; k < 4; k++) {
            float2 o     = float2(float(k & 1), float(k >> 1));
            float2 q     = base + o + 0.5;
            float4 t     = RHI_FETCH(tex11, q.x, q.y);
            float2 b     = lerp(1.0 - f, f, o);
            float weight = b.x * b.y * SsrDepthAgreement(t.a, z, metersPerPixel);
            matched += t.rgb * weight;
            total += weight;
        }
        if (total > kSsrSourceRestMin) {
            c.rgb = lerp(matched / total, c.rgb, w);
        }
    }
    return color + c.rgb * rest;
}

// Цвет попадания hit (rgb) и уверенность (a, 0 - промах) из мипа копии по следу
// лепестка на попадании; маска попадания резкая. stretch > 1 - след вытянут во
// столько раз по вертикали экрана (влажный асфальт): kSsrStretchTaps выборок вдоль
// вертикали с зерном по пикселю, уровень мипа - по ширине следа, но не мельче шага
// выборок (иначе предмет повторяется копиями)
float4 SsrHitColor(SsrHit hit, float roughness, float stretch, float jitter, SsrSource s) {
    if (hit.confidence <= 0.0) {
        return float4(0.0, 0.0, 0.0, 0.0);
    }
    // След лепестка на попадании, пиксели: шероховатость - тангенс его полуугла
    float footprint = roughness * s.fade.y * hit.travel * SsrPixelsPerMeter(hit.z, s);
    float3 color    = float3(0.0, 0.0, 0.0);
    if (stretch > 1.0) {
        float lo    = s.viewport.y;
        float hi    = s.viewport.y + 1.0 / s.viewport.w - 1.0;
        float reach = footprint * stretch;
        float lod   = clamp(log2(max(max(footprint, 2.0 * reach / float(kSsrStretchTaps)), 1.0)), 0.0, s.target.z);
        for (int t = 0; t < kSsrStretchTaps; t++) {
            float y = hit.px.y + ((float(t) + jitter) / float(kSsrStretchTaps) * 2.0 - 1.0) * reach;
            color += SsrSourceColor(float2(hit.px.x, clamp(y, lo, hi)), lod, hit.z, s);
        }
        color /= float(kSsrStretchTaps);
    } else {
        float lod = clamp(log2(max(footprint, 1.0)), 0.0, s.target.z);
        color     = SsrSourceColor(hit.px, lod, hit.z, s);
    }
    return float4(color, hit.confidence);
}

// Луч из точки origin по направлению dir (вид копии, dir единичный): цвет и
// уверенность попадания (SsrHitColor)
float4 SsrTraceStretched(float3 origin, float3 dir, float roughness, float stretch, float jitter, SsrSource s) {
    return SsrHitColor(SsrMarch(origin, dir, roughness, jitter, s), roughness, stretch, jitter, s);
}

float4 SsrTrace(float3 origin, float3 dir, float roughness, float jitter, SsrSource s) {
    return SsrTraceStretched(origin, dir, roughness, 1.0, jitter, s);
}

// Куб там, где SSR не попал или не уверен; при отладке "только SSR" - без куба
float3 SsrBlend(float3 env, float4 ssr, SsrSource s) {
    if (s.fade.z > 0.5) {
        return ssr.rgb * ssr.a;
    }
    return lerp(env, ssr.rgb, ssr.a);
}

// То же для SSR с цветом, умноженным на уверенность (размытое)
float3 SsrBlendPremultiplied(float3 env, float4 ssr, SsrSource s) {
    if (s.fade.z > 0.5) {
        return ssr.rgb;
    }
    return env * (1.0 - ssr.a) + ssr.rgb;
}
