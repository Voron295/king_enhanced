#include "math/dMatrix.h"

// 0x4287C0
dMatrix* dMatrix::SetScaledIdentity(double v) {
    rows[0].x = v;
    rows[1].y = v;
    rows[2].z = v;

    rows[0].y = 0.0;
    rows[0].z = 0.0;
    rows[1].x = 0.0;
    rows[1].z = 0.0;
    rows[2].x = 0.0;
    rows[2].y = 0.0;
    rows[3].x = 0.0;
    rows[3].y = 0.0;
    rows[3].z = 0.0;
    return this;
}

// 0x4881E0. Результат собирается в своём буфере и копируется в out последним
// действием, поэтому совпадение out с a или b безопасно.
dMatrix* dMatrix::Mul(dMatrix* out, const dMatrix* a, const dMatrix* b) {
    dMatrix tmp;

    // Группировка слагаемых важна: сперва a.z*b[2] + a.x*b[0], потом a.y*b[1]
    for (int32 r = 0; r < 4; ++r) {
        const dVector3& ar = a->rows[r];
        tmp.rows[r].x      = (ar.z * b->rows[2].x + ar.x * b->rows[0].x) + ar.y * b->rows[1].x;
        tmp.rows[r].y      = (ar.z * b->rows[2].y + ar.x * b->rows[0].y) + ar.y * b->rows[1].y;
        tmp.rows[r].z      = (ar.z * b->rows[2].z + ar.x * b->rows[0].z) + ar.y * b->rows[1].z;
    }

    // Трансляция b добавляется только к строке 3, уже после всего цикла
    tmp.rows[3].x = tmp.rows[3].x + b->rows[3].x;
    tmp.rows[3].y = tmp.rows[3].y + b->rows[3].y;
    tmp.rows[3].z = tmp.rows[3].z + b->rows[3].z;

    *out = tmp;
    return out;
}
