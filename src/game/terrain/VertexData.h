#pragma once
#include "core/common.h"
#include "math/Vector3.h"

// Интерполированная вершина террейн-меша: по одной на grid-узел в
// mesh->mVertexDataArray и две снапшот-копии в VertexRec для геоморфинга.
// worldX/Y = grid * scale + offset, worldZ - высота из .raw-тайла, нормаль из тайла
struct VertexData {
    Vector3 mPos;    // мировая позиция, z - высота хайтмапа
    Vector3 mNormal; // из тайла
    float mU1x;      // (grid - origin) * 0.125
    float mU1y;
    float mU2x;      // (grid - origin) * 0.33333334
    float mU2y;
};
