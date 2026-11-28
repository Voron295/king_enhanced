#include "graphics/ReflectionVertex.h"

namespace {

// Множитель одинарной точности, операция - в double
const float kHalf = 0.5f;

// Середина ребра по одной компоненте: сложение и умножение в double, до float округляется
// один раз. Плоское (a + b) * 0.5f округляло бы дважды
inline float MidPoint(float a, float b) {
    return static_cast<float>((static_cast<double>(a) + static_cast<double>(b)) * kHalf);
}

// Один канал: (a + b) * 0.5 с усечением к нулю и маской 16 бит (на 0..255 маска холостая)
inline uint32 BlendChannel(uint32 a, uint32 b) {
    return static_cast<uint32>(static_cast<int32>(static_cast<double>(a + b) * kHalf)) & 0xFFFF;
}

// Покомпонентное среднее двух упакованных цветов
inline uint32 BlendColor(uint32 c0, uint32 c1) {
    uint32 acc = BlendChannel((c0 >> 24) & 0xFF, (c1 >> 24) & 0xFF) << 8;
    acc        = (acc | BlendChannel((c0 >> 16) & 0xFF, (c1 >> 16) & 0xFF)) << 8;
    acc        = (acc | BlendChannel((c0 >> 8) & 0xFF, (c1 >> 8) & 0xFF)) << 8;
    return acc | BlendChannel(c0 & 0xFF, c1 & 0xFF);
}

// Середина ребра целиком: три координаты, цвет, четыре текстурных координаты
inline ReflectionVertex MidVertex(const ReflectionVertex* a, const ReflectionVertex* b) {
    ReflectionVertex mid;
    mid.pos.x = MidPoint(a->pos.x, b->pos.x);
    mid.pos.y = MidPoint(a->pos.y, b->pos.y);
    mid.pos.z = MidPoint(a->pos.z, b->pos.z);
    mid.color = BlendColor(a->color, b->color);
    mid.tu0   = MidPoint(a->tu0, b->tu0);
    mid.tv0   = MidPoint(a->tv0, b->tv0);
    mid.tu1   = MidPoint(a->tu1, b->tu1);
    mid.tv1   = MidPoint(a->tv1, b->tv1);
    return mid;
}

} // namespace

// 0x4C79B0. Раскладка выходных вершин (base + N):
//   +0 v0   +1 v1   +2 v2   +3 mid(v0,v1)   +4 mid(v1,v2)   +5 mid(v0,v2)
// Индексы кладутся со смещения 2 * base: четыре вызова с base 0/6/12/18 заполняют 48 индексов
// встык
void* SubdivideReflectionTriangle(ReflectionVertex* verts, uint32* vertexCount, uint16* indices, uint32* indexCount, const ReflectionVertex* v0, const ReflectionVertex* v1, const ReflectionVertex* v2, uint32 base) {
    const ReflectionVertex mid01 = MidVertex(v0, v1);
    const ReflectionVertex mid12 = MidVertex(v1, v2);
    const ReflectionVertex mid02 = MidVertex(v0, v2);

    verts[base]     = *v0;
    verts[base + 1] = *v1;
    verts[base + 2] = *v2;
    verts[base + 3] = mid01;
    verts[base + 4] = mid12;
    verts[base + 5] = mid02;

    // Четыре треугольника: угол-mid01-mid02, mid01-угол-mid12,
    // mid12-угол-mid02 и центральный mid02-mid01-mid12
    uint16* const idx = indices + 2 * base;
    idx[0]            = static_cast<uint16>(base);
    idx[1]            = static_cast<uint16>(base + 3);
    idx[2]            = static_cast<uint16>(base + 5);
    idx[3]            = static_cast<uint16>(base + 3);
    idx[4]            = static_cast<uint16>(base + 1);
    idx[5]            = static_cast<uint16>(base + 4);
    idx[6]            = static_cast<uint16>(base + 4);
    idx[7]            = static_cast<uint16>(base + 2);
    idx[8]            = static_cast<uint16>(base + 5);
    idx[9]            = static_cast<uint16>(base + 5);
    idx[10]           = static_cast<uint16>(base + 3);
    idx[11]           = static_cast<uint16>(base + 4);

    *vertexCount = 6;
    *indexCount  = 12;
    return indexCount;
}

// 0x4C7EF0
void* BuildReflectionTriangleMesh(ReflectionVertex* verts, uint32* vertexCount, uint16* indices, uint32* indexCount, const ReflectionVertex* v0, const ReflectionVertex* v1, const ReflectionVertex* v2, uint32 level) {
    if (level == 0) {
        verts[0]     = *v0;
        verts[1]     = *v1;
        verts[2]     = *v2;
        indices[0]   = 0;
        indices[1]   = 1;
        indices[2]   = 2;
        *indexCount  = 3;
        *vertexCount = 3;
        return indices;
    }

    if (level == 1) {
        return SubdivideReflectionTriangle(verts, vertexCount, indices, indexCount, v0, v1, v2, 0);
    }

    // Уровень 2 и выше даёт ровно два разбиения: первое строится во временный буфер, затем каждый
    // из четырёх его треугольников разбивается ещё раз уже в выходной.
    ReflectionVertex tmpVerts[6];
    uint16 tmpIndices[12];
    uint32 tmpIndexCount  = 0;
    uint32 tmpVertexCount = 0;

    SubdivideReflectionTriangle(tmpVerts, &tmpVertexCount, tmpIndices, &tmpIndexCount, v0, v1, v2, 0);

    // Счётчики всех четырёх вызовов уходят во временные tmpVertexCount/tmpIndexCount: каждый
    // вызов присваивает 6 и 12, итог - умножением на число подтреугольников в конце
    SubdivideReflectionTriangle(verts, &tmpVertexCount, indices, &tmpIndexCount, &tmpVerts[tmpIndices[0]], &tmpVerts[tmpIndices[1]], &tmpVerts[tmpIndices[2]], 0);
    SubdivideReflectionTriangle(verts, &tmpVertexCount, indices, &tmpIndexCount, &tmpVerts[tmpIndices[3]], &tmpVerts[tmpIndices[4]], &tmpVerts[tmpIndices[5]], 6);
    SubdivideReflectionTriangle(verts, &tmpVertexCount, indices, &tmpIndexCount, &tmpVerts[tmpIndices[6]], &tmpVerts[tmpIndices[7]], &tmpVerts[tmpIndices[8]], 12);
    SubdivideReflectionTriangle(verts, &tmpVertexCount, indices, &tmpIndexCount, &tmpVerts[tmpIndices[9]], &tmpVerts[tmpIndices[10]], &tmpVerts[tmpIndices[11]], 18);

    *indexCount  = 4 * tmpIndexCount;
    *vertexCount = 4 * tmpVertexCount;
    // Возврат - счётчик вершин последнего вызова (6); вызыватель его не читает
    return reinterpret_cast<void*>(static_cast<uintptr>(tmpVertexCount));
}
