#include "graphics/CrownCluster.h"

#include "graphics/TreeCrownColor.h"

// Компонента цвета [0,1] -> байт (кламп и усечение).
static uint32 PackCrownChannel(float x) {
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > 1.0f) {
        x = 1.0f;
    }
    return (uint32)(int)(x * 255.0f);
}

// Точка билборда в плоскости up/right кластера; порядок сложений:
// up * cUp + front * 0 + right * cRight + pos.
static Vector3 TransformCrownVertex(const Matrix& m, float cUp, float cRight) {
    return Vector3 {
        cUp * m.up.x + cRight * m.right.x + m.pos.x,
        cUp * m.up.y + cRight * m.right.y + m.pos.y,
        cUp * m.up.z + cRight * m.right.z + m.pos.z,
    };
}

// D3DCOLOR вершины кроны: яркость по высоте вершины (нормированный Z с фейд-кривой),
// далее RGB = crownColor * ramp + cluster.bright, кламп, упаковка ARGB (alpha=FF).
static uint32 CrownVertexColor(const CrownCluster* c, float vz, float refZ, float divisor, float threshold) {
    float t = (vz - refZ) / divisor;
    if (t <= 1.0f) {
        if (t < 0.0f) {
            t = 0.0f;
        }
    } else {
        t = 1.0f;
    }
    float ramp;
    if (t >= threshold) {
        ramp = (t - threshold) * 0.30000001f / (1.0f - threshold) + 0.69999999f;
    } else {
        ramp = t * 0.34999999f / threshold + 0.34999999f;
    }
    uint32 r = PackCrownChannel(gCrownColorR * ramp + c->bright);
    uint32 g = PackCrownChannel(gCrownColorG * ramp + c->bright);
    uint32 b = PackCrownChannel(gCrownColorB * ramp + c->bright);
    return 0xFF000000u | (r << 16) | (g << 8) | b;
}

// 0x5CBC70 - один кластер-биллборд: ромб из 4 вершин в осях up/right матрицы кластера
// (верх на full * up, боковые на half * (up +/- right), низ = pos) в vbuf[4 * count]; цвет -
// фейд по высоте. Возвращает count + 1; за границей буфера или лимита - 0, что сбрасывает
// накопление.
int CrownCluster::EmitBillboard(TreeVertex* vbuf, int count, float scale, float refZ, float divisor, float threshold) const {
    if (4 * count >= 0x18C || !vbuf || count >= 0x64) {
        return 0;
    }
    // scale (доля LOD) -> [0,1]
    if (scale <= 1.0f) {
        if (scale < 0.0f) {
            scale = 0.0f;
        }
    } else {
        scale = 1.0f;
    }
    const Matrix& m = matrix;
    float full      = size * scale;                    // смещение верхней вершины вдоль up
    float half      = size * 0.5f * scale;             // боковые/половинные смещения

    Vector3 p0 = TransformCrownVertex(m, 0.0f, 0.0f);  // низ (= pos)
    Vector3 p1 = TransformCrownVertex(m, half, -half); // лево
    Vector3 p2 = TransformCrownVertex(m, full, 0.0f);  // верх
    Vector3 p3 = TransformCrownVertex(m, half, half);  // право

    TreeVertex* v = &vbuf[4 * count];
    v[0]          = {p0.x, p0.y, p0.z, CrownVertexColor(this, p0.z, refZ, divisor, threshold), 1.0f, 0.0f};
    v[1]          = {p1.x, p1.y, p1.z, CrownVertexColor(this, p1.z, refZ, divisor, threshold), 0.0f, 0.0f};
    v[2]          = {p2.x, p2.y, p2.z, CrownVertexColor(this, p2.z, refZ, divisor, threshold), 0.0f, 1.0f};
    v[3]          = {p3.x, p3.y, p3.z, CrownVertexColor(this, p3.z, refZ, divisor, threshold), 1.0f, 1.0f};
    return count + 1;
}

CrownCluster::CrownCluster(const Matrix* mat, float size, float bright) {
    matrix       = *mat;
    this->size   = size;
    this->bright = bright;
}
