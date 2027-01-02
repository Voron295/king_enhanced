// Эмуляция фиксированного конвейера (Scene3D): свет, туман, четыре стадии текстур.
// Пиксельная стадия D3D11 (PSMain) читает состояние стадий из констант; в GL
// (PSVariant) оно приходит константами специализации, и вариант собирается под
// состояние стадий (SceneShaderKey)
#include "Common.slang"

struct Light {
    float4 diffuse;
    float4 specular;
    float4 ambient;
    float4 position;
    float4 direction;
    float4 attenuation;
    float4 spot;
};

// Блоки по частоте смены; раскладка - rhi::Scene*Constants
cbuffer SceneView : register(b0) {
    RHI_MATRIX gView;
    RHI_MATRIX gProj;
};

cbuffer SceneEnvironment : register(b1) {
    float4 gAmbient;
    float4 gFogColor;
    float4 gFogRange;
    int4 gLightCount;
    Light gLights[8];
};

cbuffer SceneMaterial : register(b2) {
    float4 gTextureFactor;
    float4 gAlphaRef;
    int4 gStageOp[4];
    int4 gStageArg[4];
    float4 gStageBump[4];
    float4 gMatDiffuse;
    float4 gMatAmbient;
    float4 gMatSpecular;
    float4 gMatEmissive;
    float4 gMatParams;
    int4 gMatSources;
    int4 gMatFlags;
    int4 gUvMode;
    float4 gUvMove[4];
    float4 gUvParams[4];
};

cbuffer SceneObject : register(b3) {
    RHI_MATRIX gWorld;
    int4 gObjectFlags;
    float4 gEnvMatrix[4];
    float4 gEnvCamera;
};

cbuffer SceneFrame : register(b4) {
    float4 gFrameTime;
    float4 gFrameBackdrop; // xy - 1 / размер копии сцены под стеклом
    float4 gFrameRefract;  // сдвиг и размытие в долях высоты кадра, затемнение края
};

struct VSOut {
    float4 pos : SV_Position;
    float4 diffuse : COLOR0;
    float4 specular : COLOR1;
    float2 uv0 : TEXCOORD0;
    float2 uv1 : TEXCOORD1;
    float2 uv2 : TEXCOORD2;
    float2 uv3 : TEXCOORD3;
    float fog : TEXCOORD4;
};

float4 MaterialColor(int source, float4 material, float4 color1, float4 color2) {
    if (source == 1) {
        return color1;
    }
    if (source == 2) {
        return color2;
    }
    return material;
}

// Вершина мира: позиция, туман, при включённом освещении - свет. Координаты текстур
// ставит вызывающий. fade >= 0 - прозрачность объекта 0..255: альфа материала
// (1 - прозрачность материала, gMatParams.z), умноженная на неё, выше 0.99 - 1
VSOut WorldVertex(float3 pos, float3 normalIn, float4 diffuseIn, float4 specularIn, bool fog, bool specularEnable, int fade) {
    VSOut o;
    o.uv0 = float2(0.0, 0.0);
    o.uv1 = float2(0.0, 0.0);
    o.uv2 = float2(0.0, 0.0);
    o.uv3 = float2(0.0, 0.0);
    o.fog = 1.0;

    float4 viewPos = MulRow(MulRow(float4(pos, 1.0), gWorld), gView);
    o.pos          = RhiPosition(MulRow(viewPos, gProj));
    if (fog) {
        o.fog = saturate((gFogRange.y - abs(viewPos.z)) / (gFogRange.y - gFogRange.x));
    }
    if (gMatFlags.x == 0) {
        o.diffuse  = diffuseIn;
        o.specular = specularIn;
        return o;
    }

    float3 normal = float3(0.0, 0.0, 0.0);
    if (gObjectFlags.y != 0) {
        normal = MulRow(MulRow(float4(normalIn, 0.0), gWorld), gView).xyz;
    }
    float4 matDiffuse  = MaterialColor(gMatSources.x, gMatDiffuse, diffuseIn, specularIn);
    float4 matAmbient  = MaterialColor(gMatSources.y, gMatAmbient, diffuseIn, specularIn);
    float4 matEmissive = MaterialColor(gMatSources.z, gMatEmissive, diffuseIn, specularIn);
    float4 matSpecular = MaterialColor(gMatSources.w, gMatSpecular, diffuseIn, specularIn);

    float3 ambient  = gAmbient.rgb;
    float3 diffuse  = float3(0.0, 0.0, 0.0);
    float3 specular = float3(0.0, 0.0, 0.0);
    for (int k = 0; k < 8; k++) {
        if (k >= gLightCount.x) {
            break;
        }
        Light light = gLights[k];
        int type    = (int)light.attenuation.w;
        float3 toLight;
        float strength = 1.0;
        if (type == 3) {
            toLight = -normalize(MulRow(float4(light.direction.xyz, 0.0), gView).xyz);
        } else {
            float3 delta = MulRow(float4(light.position.xyz, 1.0), gView).xyz - viewPos.xyz;
            float dist   = max(length(delta), 0.000001);
            toLight      = delta / dist;
            strength     = dist > light.position.w ? 0.0 : 1.0 / max(light.attenuation.x + light.attenuation.y * dist + light.attenuation.z * dist * dist, 0.000001);
            if (type == 2) {
                float3 axis = normalize(MulRow(float4(light.direction.xyz, 0.0), gView).xyz);
                float rho   = dot(-toLight, axis);
                if (rho <= light.spot.y) {
                    strength = 0.0;
                } else if (rho < light.spot.x) {
                    strength *= pow(max((rho - light.spot.y) / max(light.spot.x - light.spot.y, 0.000001), 0.0), light.direction.w);
                }
            }
        }
        float lambert = max(dot(normal, toLight), 0.0);
        ambient += light.ambient.rgb * strength;
        diffuse += light.diffuse.rgb * lambert * strength;
        if (specularEnable && lambert > 0.0) {
            float3 halfway = normalize(toLight + float3(0.0, 0.0, -1.0));
            specular += light.specular.rgb * pow(max(dot(normal, halfway), 0.0), max(gMatParams.x, 0.0001)) * strength;
        }
    }
    o.diffuse.rgb = saturate(matEmissive.rgb + matAmbient.rgb * ambient + matDiffuse.rgb * diffuse);
    o.diffuse.a   = matDiffuse.a;
    if (fade >= 0 && gMatSources.x == 0) {
        float alpha = gMatParams.z * float(fade) * 0.0039215689;
        o.diffuse.a = alpha > 0.99 ? 1.0 : alpha;
    }
    o.specular    = float4(saturate(matSpecular.rgb * specular), 0.0);
    return o;
}

// Вершины без света (ProgramId::Scene3DColor): цвет вершины идёт в цвет как есть.
// Свет неосвещённого материала без нормалей даёт тот же цвет: источники
// рассеянного и собственного цвета - вершина, фоновый цвет материала нулевой
struct VSColorIn {
    [[vk::location(0)]] float3 pos : POSITION;
    [[vk::location(2)]] float4 diffuse : COLOR0;
    [[vk::location(4)]] float2 uv0 : TEXCOORD0;
};

// Вершина без света: позиция и туман, цвет вершины как есть
VSOut ColorVertex(float3 pos, float4 diffuse, bool fog) {
    VSOut o;
#if RHI_GL
    o.diffuse = diffuse.bgra;
#else
    o.diffuse = diffuse;
#endif
    o.specular     = float4(0.0, 0.0, 0.0, 0.0);
    o.uv0          = float2(0.0, 0.0);
    o.uv1          = float2(0.0, 0.0);
    o.uv2          = float2(0.0, 0.0);
    o.uv3          = float2(0.0, 0.0);
    o.fog          = 1.0;
    float4 viewPos = MulRow(MulRow(float4(pos, 1.0), gWorld), gView);
    o.pos          = RhiPosition(MulRow(viewPos, gProj));
    if (fog) {
        o.fog = saturate((gFogRange.y - abs(viewPos.z)) / (gFogRange.y - gFogRange.x));
    }
    return o;
}

[shader("vertex")]
VSOut VSColor(VSColorIn i
#if RHI_GL
              ,
              out float pointSize : SV_PointSize
#endif
) {
#if RHI_GL
    pointSize = 1.0;
#endif
    VSOut o = ColorVertex(i.pos, i.diffuse, gMatParams.y != 0.0);
    o.uv0   = i.uv0;
    return o;
}

// Статические меши моделей и эффекты с нормалями или двумя наборами UV
// (ProgramId::Scene3DMesh*, Scene3DMeshColor*). Наборов координат в буфере 1, 2
// или 4: недостающие наборы раскладка отдаёт байтами имеющихся. Видимых наборов
// gObjectFlags.z, остальные нулевые - как у вершин без этих наборов.
// gObjectFlags.w: биты 0 и 1 - туман области и блик, бит 2 - прозрачность объекта
// в битах 8..15: постоянный блок материала их не держит
struct VSMeshIn {
    [[vk::location(0)]] float3 pos : POSITION;
    [[vk::location(1)]] float3 normal : NORMAL;
    [[vk::location(4)]] float2 uv0 : TEXCOORD0;
    [[vk::location(5)]] float2 uv1 : TEXCOORD1;
    [[vk::location(6)]] float2 uv2 : TEXCOORD2;
    [[vk::location(7)]] float2 uv3 : TEXCOORD3;
};

struct VSMeshColorIn {
    [[vk::location(0)]] float3 pos : POSITION;
    [[vk::location(2)]] float4 diffuse : COLOR0;
    [[vk::location(4)]] float2 uv0 : TEXCOORD0;
    [[vk::location(5)]] float2 uv1 : TEXCOORD1;
    [[vk::location(6)]] float2 uv2 : TEXCOORD2;
    [[vk::location(7)]] float2 uv3 : TEXCOORD3;
};

float2 VisibleUv(float2 uv, int index) {
    return index < gObjectFlags.z ? uv : float2(0.0, 0.0);
}

// Развёртка окружения по позиции вершины в пространстве объекта (тип 3) или по
// отражению направления на камеру относительно вертикали; minZ - порог глубины
// отражения (мешам 0.00001, граням 0.001)
float2 EnvironmentUv(float2 uv, float3 pos, int type, float4 params, float minZ, float minZValue) {
    float3 p = pos;
    if (type == 3) {
        p = pos.x * gEnvMatrix[0].xyz + pos.y * gEnvMatrix[1].xyz + pos.z * gEnvMatrix[2].xyz + gEnvMatrix[3].xyz;
    } else {
        float3 n = normalize(gEnvCamera.xyz - pos);
        p        = float3(-n.x, -n.y, n.z);
        if (abs(p.z) < minZ) {
            p.z = minZValue;
        } else if (p.z > 1.0) {
            p.z = 1.0;
        } else if (p.z < -1.0) {
            p.z = -1.0;
        }
        p.x = clamp(p.x, -1.0, 1.0);
    }
    if (type == 0) {
        if (p.z < 0.00001) {
            p.z = 0.0000099999997;
        }
        float depth = abs(p.z);
        return float2(params.z * p.x * 0.5 / depth + 0.5, params.w * p.y * 0.5 / depth + 0.5);
    }
    if (type == 1 || type == 2) {
        float v = type == 1 ? acos(p.z) * 0.63661978 : 1.0 - p.z * 0.5;
        float t = acos(p.x);
        if (p.y < 0.0) {
            t = 6.2831852 - t;
        }
        return float2(t * 0.15915494, v);
    }
    if (type == 3) {
        return float2(p.x * 0.14285715 + 0.5, 0.6 - p.z * 0.25);
    }
    return uv;
}

// Анимация набора координат index (UvAnimation): сдвиг дробной частью, поворот
// вокруг точки, развёртка окружения, волна по позиции вершины. Вариант граней -
// одно из трёх: сдвиг (без поворота), иначе поворот, иначе развёртка
float2 AnimateUv(float2 uv, int index, float3 pos) {
    int mode = gUvMode[index];
    if (mode == 0) {
        return uv;
    }
    float4 move   = gUvMove[index];
    float4 params = gUvParams[index];
    float t       = gFrameTime.x;
    bool face     = (mode & 16) != 0;
    float rotSin  = 0.0;
    float rotCos  = 1.0;
    float2 shift  = float2(0.0, 0.0);
    if ((mode & 2) != 0) {
        rotSin = sin(move.z * t);
        rotCos = cos(move.z * t);
    }
    if ((mode & 1) != 0 && !(face && (mode & 2) != 0)) {
        float2 s = move.xy * t;
        shift    = s - trunc(s);
    }
    if ((mode & 8) != 0) {
        rotSin = sin(t * 4.5);
        rotCos = cos(t * 4.5);
    }
    int envType = mode >> 8;
    if (face) {
        if ((mode & 1) != 0) {
            uv += shift;
        } else if ((mode & 2) != 0) {
            float2 d = uv - params.xy;
            uv       = float2(d.y * rotSin + rotCos * d.x + params.x, d.y * rotCos - rotSin * d.x + params.y);
        } else if ((mode & 4) != 0) {
            uv = EnvironmentUv(uv, pos, envType, params, 0.001, 0.001);
        }
        return uv;
    }
    if ((mode & 1) != 0) {
        uv += shift;
    }
    if ((mode & 2) != 0) {
        float2 d = uv - params.xy;
        uv       = float2(d.y * rotSin + rotCos * d.x + params.x, d.y * rotCos - rotSin * d.x + params.y);
    }
    if ((mode & 4) != 0) {
        uv = EnvironmentUv(uv, pos, envType, params, 0.00001, 0.0000099999997);
    }
    if ((mode & 8) != 0) {
        float a = sin(pos.x * 2.51327408) + cos(pos.y * 2.19911482);
        float b = cos((pos.y + pos.x) * 0.94247778) + sin((pos.x - pos.y) * 1.25663704);
        float k = (mode & 4) != 0 ? 0.00125 : 0.01;
        uv.y += (b * rotCos - a * rotSin) * k;
        uv.x += (a * rotCos + b * rotSin) * k;
    }
    return uv;
}

void SetMeshUvs(inout VSOut o, float3 pos, float2 uv0, float2 uv1, float2 uv2, float2 uv3) {
    o.uv0 = VisibleUv(AnimateUv(uv0, 0, pos), 0);
    o.uv1 = VisibleUv(AnimateUv(uv1, 1, pos), 1);
    o.uv2 = VisibleUv(AnimateUv(uv2, 2, pos), 2);
    o.uv3 = VisibleUv(AnimateUv(uv3, 3, pos), 3);
}

void SetVisibleUvs(inout VSOut o, float2 uv0, float2 uv1, float2 uv2, float2 uv3) {
    o.uv0 = VisibleUv(uv0, 0);
    o.uv1 = VisibleUv(uv1, 1);
    o.uv2 = VisibleUv(uv2, 2);
    o.uv3 = VisibleUv(uv3, 3);
}

// Освещённый меш: цвета вершины нет (белый), блика вершины нет. Вариант без
// анимации UV блок uvMode не читает
[shader("vertex")]
VSOut VSMesh(VSMeshIn i
#if RHI_GL
             ,
             out float pointSize : SV_PointSize
#endif
) {
#if RHI_GL
    pointSize = 1.0;
#endif
    int fade       = (gObjectFlags.w & 4) != 0 ? (gObjectFlags.w >> 8) & 255 : -1;
    VSOut o        = WorldVertex(i.pos, i.normal, float4(1.0, 1.0, 1.0, 1.0), float4(0.0, 0.0, 0.0, 0.0), (gObjectFlags.w & 1) != 0, (gObjectFlags.w & 2) != 0, fade);
    SetVisibleUvs(o, i.uv0, i.uv1, i.uv2, i.uv3);
    return o;
}

[shader("vertex")]
VSOut VSMeshAnimated(VSMeshIn i
#if RHI_GL
                     ,
                     out float pointSize : SV_PointSize
#endif
) {
#if RHI_GL
    pointSize = 1.0;
#endif
    int fade       = (gObjectFlags.w & 4) != 0 ? (gObjectFlags.w >> 8) & 255 : -1;
    VSOut o        = WorldVertex(i.pos, i.normal, float4(1.0, 1.0, 1.0, 1.0), float4(0.0, 0.0, 0.0, 0.0), (gObjectFlags.w & 1) != 0, (gObjectFlags.w & 2) != 0, fade);
    SetMeshUvs(o, i.pos, i.uv0, i.uv1, i.uv2, i.uv3);
    return o;
}

[shader("vertex")]
VSOut VSMeshColor(VSMeshColorIn i
#if RHI_GL
                  ,
                  out float pointSize : SV_PointSize
#endif
) {
#if RHI_GL
    pointSize = 1.0;
#endif
    VSOut o = ColorVertex(i.pos, i.diffuse, (gObjectFlags.w & 1) != 0);
    SetVisibleUvs(o, i.uv0, i.uv1, i.uv2, i.uv3);
    return o;
}

[shader("vertex")]
VSOut VSMeshColorAnimated(VSMeshColorIn i
#if RHI_GL
                          ,
                          out float pointSize : SV_PointSize
#endif
) {
#if RHI_GL
    pointSize = 1.0;
#endif
    VSOut o = ColorVertex(i.pos, i.diffuse, (gObjectFlags.w & 1) != 0);
    SetMeshUvs(o, i.pos, i.uv0, i.uv1, i.uv2, i.uv3);
    return o;
}

// Сплошная геометрия карт теней (ProgramId::Scene3DDepth): только глубина, из блоков
// читаются матрицы вида и объекта
struct VSDepthIn {
    [[vk::location(0)]] float3 pos : POSITION;
};

[shader("vertex")]
float4 VSDepth(VSDepthIn i
#if RHI_GL
               ,
               out float pointSize : SV_PointSize
#endif
) : SV_Position {
#if RHI_GL
    pointSize = 1.0;
#endif
    return RhiPosition(MulRow(MulRow(MulRow(float4(i.pos, 1.0), gWorld), gView), gProj));
}

[shader("fragment")]
void PSDepth() {
}

RHI_TEXTURE2D(tex0, 0);
RHI_TEXTURE2D(tex1, 1);
RHI_TEXTURE2D(tex2, 2);
RHI_TEXTURE2D(tex3, 3);

// Коды аргументов: 0 - цвет вершины, 1 - результат прошлой стадии, 2 - текстура,
// 3 - фактор; модификаторы в старших битах не читаются. Операции - коды старого API,
// прочие оставляют результат прошлой стадии
float4 SelectArg(int arg, float4 current, float4 texel, float4 diffuse, float4 factor) {
    int source = arg & 15;
    float4 result;
    if (source == 0) {
        result = diffuse;
    } else if (source == 2) {
        result = texel;
    } else if (source == 3) {
        result = factor;
    } else {
        result = current;
    }
    return result;
}

float4 Combine(int op, float4 a1, float4 a2, float4 current, float4 texel, float4 factor) {
    float4 result;
    if (op == 2) {
        result = a1;
    } else if (op == 3) {
        result = a2;
    } else if (op == 4) {
        result = a1 * a2;
    } else if (op == 5) {
        result = a1 * a2 * 2.0;
    } else if (op == 7) {
        result = a1 + a2;
    } else if (op == 13) {
        result = lerp(a2, a1, texel.a);
    } else if (op == 14) {
        result = lerp(a2, a1, factor.a);
    } else if (op == 16) {
        result = lerp(a2, a1, current.a);
    } else {
        result = current;
    }
    return result;
}

float4 Stage(int colorOp, int colorArg1, int colorArg2, int alphaOp, int alphaArg1, int alphaArg2, float4 current, float4 texel, float4 diffuse, float4 factor) {
    float4 color = Combine(colorOp, SelectArg(colorArg1, current, texel, diffuse, factor), SelectArg(colorArg2, current, texel, diffuse, factor), current, texel, factor);
    float4 alpha = Combine(alphaOp, SelectArg(alphaArg1, current, texel, diffuse, factor), SelectArg(alphaArg2, current, texel, diffuse, factor), current, texel, factor);
    return float4(color.rgb, alpha.a);
}

float2 SelectUv(VSOut i, int index) {
    float2 uv;
    if (index == 1) {
        uv = i.uv1;
    } else if (index == 2) {
        uv = i.uv2;
    } else if (index == 3) {
        uv = i.uv3;
    } else {
        uv = i.uv0;
    }
    return uv;
}

// Сдвиг координат следующей стадии по карте смещений этой стадии
float2 BumpOffset(float4 m, float4 texel) {
    float2 d = (texel.rg * 255.0 - 128.0) / 128.0;
    return float2(m.x * d.x + m.z * d.y, m.y * d.x + m.w * d.y);
}

// Матрица смещения стадии: готовая или поворот от времени (амплитуда x, частота y)
float4 BumpMatrix(int index) {
    float4 m = gStageBump[index];
    if (((gMatFlags.w >> index) & 1) != 0) {
        float angle = m.y * gFrameTime.x;
        float c     = cos(angle) * m.x;
        float s     = sin(angle) * m.x;
        m           = float4(c, s, -s, c);
    }
    return m;
}

// Наклон альфы капель стадии 0 в осях экрана. В красном и зелёном каналах её
// текстуры - перепад альфы на тексель по u и v: байт 128 + 8 * (разность соседей
// в шестнадцатых). Оси текстуры переведены в оси экрана по производным развёртки
float2 DropSlope(float2 uv, float2 uvDx, float2 uvDy) {
    uint width, height;
    tex0.GetDimensions(width, height);
    float2 size = float2(width, height);
    float2 grad = (RHI_SAMPLE_LEVEL(tex0, uv, 0.0).rg * 255.0 - 128.0) / 240.0;
    float2 jx   = uvDx * size;
    float2 jy   = uvDy * size;
    float scale = max(max(length(jx), length(jy)), 0.000001);
    return float2(dot(grad, jx), dot(grad, jy)) / scale;
}

// Стадия 1 стекла кабины - копия сцены под пикселем: капля работает линзой,
// выборка сдвигается к её середине, размывается, край капли темнее
float4 BackdropTexel(float2 pixel, float2 slope) {
    float2 aspect = float2(gFrameBackdrop.x / gFrameBackdrop.y, 1.0);
    float2 uv     = pixel * gFrameBackdrop.xy + slope * gFrameRefract.x * aspect;
    float2 blur   = gFrameRefract.y * aspect;
    float3 color  = RHI_SAMPLE_LEVEL(tex1, uv + blur, 0.0).rgb;
    color += RHI_SAMPLE_LEVEL(tex1, uv - blur, 0.0).rgb;
    color += RHI_SAMPLE_LEVEL(tex1, uv + float2(blur.x, -blur.y), 0.0).rgb;
    color += RHI_SAMPLE_LEVEL(tex1, uv + float2(-blur.x, blur.y), 0.0).rgb;
    color *= 0.25 * (1.0 - gFrameRefract.z * saturate(2.0 * length(slope)));
    return float4(color, 1.0);
}

// --- D3D11: стадии из констант

float4 StageFromConstants(int index, float4 current, float4 texel, float4 diffuse) {
    int4 op  = gStageOp[index];
    int4 arg = gStageArg[index];
    if (arg.w == 2 && texel.a < 0.5) {
        discard;
    }
    return Stage(op.x, op.y, op.z, op.w, arg.x, arg.y, current, texel, diffuse, gTextureFactor);
}

float2 BumpOffsetFromConstants(int index, float4 texel) {
    if (gStageOp[index].x != 22 || gStageArg[index].w == 0) {
        return float2(0.0, 0.0);
    }
    return BumpOffset(BumpMatrix(index), texel);
}

[shader("fragment")]
float4 PSMain(VSOut i) : SV_Target {
    float4 diffuse = i.diffuse;
    float4 current = diffuse;
    float4 white   = float4(1.0, 1.0, 1.0, 1.0);
    float2 uv0     = SelectUv(i, gStageArg[0].z);
    float2 uv0Dx   = ddx(uv0);
    float2 uv0Dy   = ddy(uv0);
    float4 t0      = RHI_SAMPLE(tex0, uv0);
    float4 t1      = RHI_SAMPLE(tex1, SelectUv(i, gStageArg[1].z) + BumpOffsetFromConstants(0, t0));
    // Пиксель без капли прозрачен, копия сцены ему не нужна
    if ((gMatFlags.w & 256) != 0 && t0.a > 0.0) {
        t1 = BackdropTexel(i.pos.xy, DropSlope(uv0, uv0Dx, uv0Dy));
    }
    float4 t2      = RHI_SAMPLE(tex2, SelectUv(i, gStageArg[2].z) + BumpOffsetFromConstants(1, t1));
    float4 t3      = RHI_SAMPLE(tex3, SelectUv(i, gStageArg[3].z) + BumpOffsetFromConstants(2, t2));
    if (gStageArg[0].w == 0) {
        t0 = white;
    }
    if (gStageArg[1].w == 0) {
        t1 = white;
    }
    if (gStageArg[2].w == 0) {
        t2 = white;
    }
    if (gStageArg[3].w == 0) {
        t3 = white;
    }
    if (gStageOp[0].x > 1) {
        current = StageFromConstants(0, current, t0, diffuse);
        if (gStageOp[1].x > 1) {
            current = StageFromConstants(1, current, t1, diffuse);
            if (gStageOp[2].x > 1) {
                current = StageFromConstants(2, current, t2, diffuse);
                if (gStageOp[3].x > 1) {
                    current = StageFromConstants(3, current, t3, diffuse);
                }
            }
        }
    }
    if (gMatFlags.z != 0 && current.a <= gAlphaRef.x) {
        discard;
    }
    current.rgb = saturate(current.rgb + i.specular.rgb);
    current.rgb = lerp(gFogColor.rgb, current.rgb, i.fog);
    return current;
}

// --- GL: вариант под состояние стадий

#if RHI_GL
// Номера констант совпадают с порядком значений ключа варианта в C++: STAGES,
// ALPHA_TEST, FOG, SPECULAR, поля стадий 0..3, затем BACKDROP. TEX: 0 - нет текстуры,
// 1 - есть, 2 - с цветовым ключом. BACKDROP - стадия 1 читает копию сцены под стеклом
[vk::constant_id(0)] const int STAGES = 0;
[vk::constant_id(1)] const int ALPHA_TEST = 0;
[vk::constant_id(2)] const int FOG = 0;
[vk::constant_id(3)] const int SPECULAR = 0;
[vk::constant_id(4)] const int S0_COLOR_OP = 0;
[vk::constant_id(5)] const int S0_COLOR_ARG1 = 0;
[vk::constant_id(6)] const int S0_COLOR_ARG2 = 0;
[vk::constant_id(7)] const int S0_ALPHA_OP = 0;
[vk::constant_id(8)] const int S0_ALPHA_ARG1 = 0;
[vk::constant_id(9)] const int S0_ALPHA_ARG2 = 0;
[vk::constant_id(10)] const int S0_UV = 0;
[vk::constant_id(11)] const int S0_TEX = 0;
[vk::constant_id(12)] const int S1_COLOR_OP = 0;
[vk::constant_id(13)] const int S1_COLOR_ARG1 = 0;
[vk::constant_id(14)] const int S1_COLOR_ARG2 = 0;
[vk::constant_id(15)] const int S1_ALPHA_OP = 0;
[vk::constant_id(16)] const int S1_ALPHA_ARG1 = 0;
[vk::constant_id(17)] const int S1_ALPHA_ARG2 = 0;
[vk::constant_id(18)] const int S1_UV = 0;
[vk::constant_id(19)] const int S1_TEX = 0;
[vk::constant_id(20)] const int S2_COLOR_OP = 0;
[vk::constant_id(21)] const int S2_COLOR_ARG1 = 0;
[vk::constant_id(22)] const int S2_COLOR_ARG2 = 0;
[vk::constant_id(23)] const int S2_ALPHA_OP = 0;
[vk::constant_id(24)] const int S2_ALPHA_ARG1 = 0;
[vk::constant_id(25)] const int S2_ALPHA_ARG2 = 0;
[vk::constant_id(26)] const int S2_UV = 0;
[vk::constant_id(27)] const int S2_TEX = 0;
[vk::constant_id(28)] const int S3_COLOR_OP = 0;
[vk::constant_id(29)] const int S3_COLOR_ARG1 = 0;
[vk::constant_id(30)] const int S3_COLOR_ARG2 = 0;
[vk::constant_id(31)] const int S3_ALPHA_OP = 0;
[vk::constant_id(32)] const int S3_ALPHA_ARG1 = 0;
[vk::constant_id(33)] const int S3_ALPHA_ARG2 = 0;
[vk::constant_id(34)] const int S3_UV = 0;
[vk::constant_id(35)] const int S3_TEX = 0;
[vk::constant_id(36)] const int BACKDROP = 0;

// Цвета в GLSL ES считаются в половинной точности (tex0..tex3 - mediump), координаты
// текстур остаются полными: у повторяющихся текстур они бывают большими. Карта
// смещений читается полностью (texNFull): ошибка половинной точности сдвигает
// координаты следующей стадии на соседний тексель
Sampler2D tex0Full;
Sampler2D tex1Full;
Sampler2D tex2Full;

[shader("fragment")]
float4 PSVariant(VSOut i) : SV_Target {
    // Все выборки до первого discard: после него производные для выбора мип-уровня
    // в соседних пикселях не определены
    // Условия только на константах специализации - вложенными if: "&&" Slang
    // разворачивает в общую переменную, и компилятор драйвера не сворачивает ветви.
    // discard есть только в сборке SCENE_DISCARD (цветовой ключ или альфа-тест):
    // компилятор Mali выключает ранний тест глубины по одному присутствию discard
    // в тексте, даже в ветви, которая не исполняется
    float4 white = float4(1.0, 1.0, 1.0, 1.0);
    float4 t0    = white;
    float4 full0 = white;
    if (STAGES > 0) {
        if (S0_TEX != 0) {
            float2 uv = SelectUv(i, S0_UV);
            if (S0_COLOR_OP == 22) {
                full0 = tex0Full.Sample(uv);
                t0    = Relaxed(full0);
            } else {
                t0 = tex0.Sample(uv);
            }
        }
    }
    float4 t1    = white;
    float4 full1 = white;
    if (STAGES > 1) {
        if (S1_TEX != 0) {
            float2 uv = SelectUv(i, S1_UV);
            if (S0_COLOR_OP == 22) {
                if (S0_TEX != 0) {
                    uv += BumpOffset(BumpMatrix(0), full0);
                }
            }
            if (BACKDROP != 0) {
                float2 uv0   = SelectUv(i, S0_UV);
                float2 uv0Dx = ddx(uv0);
                float2 uv0Dy = ddy(uv0);
                if (t0.a > 0.0) {
                    t1 = BackdropTexel(i.pos.xy, DropSlope(uv0, uv0Dx, uv0Dy));
                }
            } else if (S1_COLOR_OP == 22) {
                full1 = tex1Full.Sample(uv);
                t1    = Relaxed(full1);
            } else {
                t1 = tex1.Sample(uv);
            }
        }
    }
    float4 t2    = white;
    float4 full2 = white;
    if (STAGES > 2) {
        if (S2_TEX != 0) {
            float2 uv = SelectUv(i, S2_UV);
            if (S1_COLOR_OP == 22) {
                if (S1_TEX != 0) {
                    uv += BumpOffset(BumpMatrix(1), full1);
                }
            }
            if (S2_COLOR_OP == 22) {
                full2 = tex2Full.Sample(uv);
                t2    = Relaxed(full2);
            } else {
                t2 = tex2.Sample(uv);
            }
        }
    }
    float4 t3 = white;
    if (STAGES > 3) {
        if (S3_TEX != 0) {
            float2 uv = SelectUv(i, S3_UV);
            if (S2_COLOR_OP == 22) {
                if (S2_TEX != 0) {
                    uv += BumpOffset(BumpMatrix(2), full2);
                }
            }
            t3 = tex3.Sample(uv);
        }
    }

#if SCENE_DISCARD
    if (STAGES > 0) {
        if (S0_TEX == 2) {
            if (t0.a < 0.5) {
                discard;
            }
        }
    }
    if (STAGES > 1) {
        if (S1_TEX == 2) {
            if (t1.a < 0.5) {
                discard;
            }
        }
    }
    if (STAGES > 2) {
        if (S2_TEX == 2) {
            if (t2.a < 0.5) {
                discard;
            }
        }
    }
    if (STAGES > 3) {
        if (S3_TEX == 2) {
            if (t3.a < 0.5) {
                discard;
            }
        }
    }
#endif

    float4 diffuse = i.diffuse;
    float4 current = diffuse;
    float4 factor  = Relaxed(gTextureFactor);
    if (STAGES > 0) {
        current = Stage(S0_COLOR_OP, S0_COLOR_ARG1, S0_COLOR_ARG2, S0_ALPHA_OP, S0_ALPHA_ARG1, S0_ALPHA_ARG2, current, t0, diffuse, factor);
    }
    if (STAGES > 1) {
        current = Stage(S1_COLOR_OP, S1_COLOR_ARG1, S1_COLOR_ARG2, S1_ALPHA_OP, S1_ALPHA_ARG1, S1_ALPHA_ARG2, current, t1, diffuse, factor);
    }
    if (STAGES > 2) {
        current = Stage(S2_COLOR_OP, S2_COLOR_ARG1, S2_COLOR_ARG2, S2_ALPHA_OP, S2_ALPHA_ARG1, S2_ALPHA_ARG2, current, t2, diffuse, factor);
    }
    if (STAGES > 3) {
        current = Stage(S3_COLOR_OP, S3_COLOR_ARG1, S3_COLOR_ARG2, S3_ALPHA_OP, S3_ALPHA_ARG1, S3_ALPHA_ARG2, current, t3, diffuse, factor);
    }

#if SCENE_DISCARD
    if (ALPHA_TEST != 0) {
        if (current.a <= gAlphaRef.x) {
            discard;
        }
    }
#endif
    if (SPECULAR != 0) {
        current.rgb = saturate(current.rgb + i.specular.rgb);
    } else {
        current.rgb = saturate(current.rgb);
    }
    if (FOG != 0) {
        float3 fogColor = Relaxed(gFogColor.rgb);
        current.rgb     = lerp(fogColor, current.rgb, i.fog);
    }
    return current;
}
#endif
