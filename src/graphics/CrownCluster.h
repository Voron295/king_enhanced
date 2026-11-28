#pragma once
#include "graphics/TreeVertex.h"
#include "math/Matrix.h"

// Кластер кроны: матрица билборда, размер и яркость.
struct CrownCluster {
    Matrix matrix;   // right/front/up/pos
    float size {};   // базовый полуразмер билборда
    float bright {}; // смещение яркости кластера

    // Матрица - identity
    CrownCluster() = default;
    // 0x5CBC20
    CrownCluster(const Matrix* mat, float size, float bright);

    // 0x5CBC70
    int EmitBillboard(TreeVertex* vbuf, int count, float scale, float refZ, float divisor, float threshold) const;
};
