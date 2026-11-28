#pragma once
#include "core/common.h"

// Формат вершины (FVF 0x142 = D3DFVF_XYZ|DIFFUSE|TEX1, страйд 0x18).
struct TreeVertex {
    float x, y, z;  // 0x00
    uint32 diffuse; // 0x0C  D3DCOLOR
    float u, v;     // 0x10
};
