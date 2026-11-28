#pragma once
#include "core/common.h"
#include "math/dVector3.h"

// Матрица 4x3 double: три строки базиса и строка трансляции. Раскладка совпадает
// с четвёркой AI_Player::mVrRight..mCabPos, из которой её копирует зачёт места
// в соревновании.
struct dMatrix {
    dVector3 rows[4];

    // 0x4287C0 - масштабированная единица: v ложится на диагональ, строка
    // трансляции обнуляется. Возврат - this.
    dMatrix* SetScaledIdentity(double v);

    // 0x4881E0 - произведение в смысле row-vector: out = a * b, то есть
    // сперва применяется a, затем b.
    static dMatrix* Mul(dMatrix* out, const dMatrix* a, const dMatrix* b);
};
