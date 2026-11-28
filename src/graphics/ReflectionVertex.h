#pragma once
#include "core/common.h"
#include "math/Vector3.h"

// Вершина отражений фар на мокрой дороге: FVF D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2 =
// 0x242, 32 байта. Ниже - тесселятор, который строит из треугольника таких вершин сетку под
// наложение на рельеф; его буфера живут в ReflectionItem.
struct ReflectionVertex {
    Vector3 pos;     // 0x00
    uint32 color {}; // 0x0C - упакованный ARGB (D3DFVF_DIFFUSE)
    float tu0 {};    // 0x10
    float tv0 {};    // 0x14
    float tu1 {};    // 0x18
    float tv1 {};    // 0x1C

    // 0x4C9A90. Цвет приходит указателем на dword. Возврат this
    ReflectionVertex* Set(const Vector3& p, const uint32& c, float u0, float v0, float u1, float v1) {
        pos   = p;
        color = c;
        tu0   = u0;
        tv0   = v0;
        tu1   = u1;
        tv1   = v1;
        return this;
    }
};

// 0x4C79B0 - один шаг разбиения треугольника на четыре. Кладёт в verts[base .. base+5] три
// исходные вершины и три середины рёбер, в indices (со смещения 2 * base) - 12 индексов, и
// присваивает счётчикам 6 и 12. Возврат не используется.
void* SubdivideReflectionTriangle(ReflectionVertex* verts, uint32* vertexCount, uint16* indices, uint32* indexCount, const ReflectionVertex* v0, const ReflectionVertex* v1, const ReflectionVertex* v2, uint32 base);

// 0x4C7EF0 - тесселяция треугольника на level уровней:
//   level 0    - треугольник как есть (3 вершины, 3 индекса);
//   level 1    - одно разбиение (6 вершин, 12 индексов);
//   level >= 2 - ровно два уровня (24 вершины, 48 индексов).
// Возврат не используется.
void* BuildReflectionTriangleMesh(ReflectionVertex* verts, uint32* vertexCount, uint16* indices, uint32* indexCount, const ReflectionVertex* v0, const ReflectionVertex* v1, const ReflectionVertex* v2, uint32 level);
