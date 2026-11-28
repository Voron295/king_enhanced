#include "game/items/Matrix4d.h"

#include "math/Matrix.h"

#include <cstring>

namespace {

// 0x50B690 - знак дополнения (-1)^k
double CofactorSign(int32 k) {
    return (k & 1) != 0 ? -1.0 : 1.0;
}

// Минор 4x4 без строки skipRow и столбца skipCol в строках right/front/up
// единичной матрицы; элементы роняются во float
Matrix Minor3(const Matrix4d& a, int32 skipRow, int32 skipCol) {
    Matrix out;
    Vector3* rows[3] = {&out.right, &out.front, &out.up};
    int32 dst        = 0;
    for (int32 r = 0; r < 4; ++r) {
        if (r == skipRow) {
            continue;
        }
        float* cells[3] = {&rows[dst]->x, &rows[dst]->y, &rows[dst]->z};
        int32 k         = 0;
        for (int32 c = 0; c < 4; ++c) {
            if (c == skipCol) {
                continue;
            }
            *cells[k] = static_cast<float>(a.mRows[r].v[c]);
            ++k;
        }
        ++dst;
    }
    return out;
}

} // namespace

// 0x50B6B0 - разложение по строке 0, определитель минора в double
double Matrix4d::Determinant() const {
    double acc = 0.0;
    for (int32 col = 0; col < 4; ++col) {
        const Matrix minor = Minor3(*this, 0, col);
        const double c0    = minor.Cofactor3(0, 0);
        const double c1    = minor.Cofactor3(0, 1);
        const double c2    = minor.Cofactor3(0, 2);
        const double det3  = (static_cast<double>(minor.right.z) * c2 + static_cast<double>(minor.right.y) * c1) +
                            static_cast<double>(minor.right.x) * c0;
        acc = CofactorSign(col) * mRows[0].v[col] * det3 + acc;
    }
    return acc;
}

// 0x50B990
double Matrix4d::Cofactor(int32 row, int32 col) const {
    return Minor3(*this, row, col).Determinant3() * CofactorSign(row + col);
}

// 0x50BA40 - дополнения берутся у транспонированной матрицы, определитель - у исходной
Matrix4d Matrix4dInverse(const Matrix4d& m) {
    Matrix4d t;
    Matrix4d out;
    t.Clear();
    out.Clear();
    for (int32 i = 0; i < 4; ++i) {
        for (int32 j = 0; j < 4; ++j) {
            t.mRows[j].v[i] = m.mRows[i].v[j];
        }
    }

    const double det = m.Determinant();
    if (!(det < 0.0) && !(det > 0.0)) { // ноль или NaN
        return out;
    }

    const double invDet = 1.0 / det;
    for (int32 i = 0; i < 4; ++i) {
        for (int32 j = 0; j < 4; ++j) {
            out.mRows[i].v[j] = t.Cofactor(i, j) * invDet;
        }
    }
    return out;
}

// 0x50B920 - out = m * v, m хранится по строкам; суммы в double слева направо.
void Matrix4dTransform(double* out, const Matrix4d* m, const double* v) {
    Row4d acc;
    acc.Zero();

    const double* src = &m->mRows[0].v[0];
    for (int32 j = 0; j < 4; ++j) {
        acc.v[j]   = 0.0;
        double sum = acc.v[j];
        for (int32 i = 0; i < 4; ++i) {
            sum = sum + (*src) * v[i];
            ++src;
        }
        acc.v[j] = sum;
    }

    std::memcpy(out, acc.v, 8 * sizeof(int32));
}
