#pragma once
#include "core/common.h"

// Матрица 4x4 из double (0x80 байт) и её строка из четырёх double (0x20) -
// локальный солвер item-item коллизии. Определитель и дополнения считаются
// через миноры 3x3 (Matrix), элементы которых роняются во float.

struct Row4d {
    double v[4];

    // 0x50B4F0
    void Zero() {
        v[0] = 0.0;
        v[1] = 0.0;
        v[2] = 0.0;
        v[3] = 0.0;
    }

    // 0x50B510
    void Set(double a, double b, double c, double d) {
        v[0] = a;
        v[1] = b;
        v[2] = c;
        v[3] = d;
    }

    // 0x50B550
    void Assign(const Row4d* src) {
        v[0] = src->v[0];
        v[1] = src->v[1];
        v[2] = src->v[2];
        v[3] = src->v[3];
    }
};

// Четыре строки подряд: 0x00 / 0x20 / 0x40 / 0x60, размер 0x80.
struct Matrix4d {
    Row4d mRows[4];

    // 0x50B600 - зануляет строки, затем копирует; возвращает this.
    Matrix4d* Init(const Row4d* r0, const Row4d* r1, const Row4d* r2, const Row4d* r3) {
        for (int32 i = 0; i < 4; ++i) {
            mRows[i].Zero();
        }
        mRows[0].Assign(r0);
        mRows[1].Assign(r1);
        mRows[2].Assign(r2);
        mRows[3].Assign(r3);
        return this;
    }

    // 0x50B580 - нулевая матрица
    void Clear() {
        for (int32 i = 0; i < 4; ++i) {
            mRows[i].Zero();
        }
    }

    // 0x50B6B0 - определитель разложением по строке 0
    double Determinant() const;
    // 0x50B990 - алгебраическое дополнение элемента (row, col)
    double Cofactor(int32 row, int32 col) const;
};

// 0x50B920 - out = m * v, где m - 4x4 double по строкам, v - четыре double.
void Matrix4dTransform(double* out, const Matrix4d* m, const double* v);

// 0x50BA40 - обратная матрица через присоединённую; при определителе 0 (или NaN) -
// нулевая матрица.
Matrix4d Matrix4dInverse(const Matrix4d& m);
