#pragma once
#include "core/common.h"
#include "math/Vector3.h"

// Плоскости пирамиды вида: биты маски IsPointVisible и коды отсечения
enum : int32 {
    kClipNear        = 0x1,
    kClipLeft        = 0x2,
    kClipTop         = 0x4,
    kClipBottom      = 0x8,
    kClipRight       = 0x10,
    kClipFar         = 0x20, // многоугольники по ней не отсекаются
    kClipFrustumMask = kClipNear | kClipLeft | kClipTop | kClipBottom | kClipRight,
    kClipInside      = 0x40, // IsPointVisible: сфера целиком внутри
};

// Отсечение многоугольника плоскостями пирамиды вида (Sutherland-Hodgman) в пространстве
// полной матрицы: глубина - ось Y, плоскость near - y = 1
struct PolyClipper {
    static constexpr int32 kMaxVertices = 22;

    // 0x5AEE60 - отсечение одной плоскостью (код kClip*); индексы in -> out, возврат - число
    // выходных вершин
    int ClipPolyByFrustumPlane(int count, int32* out, int32* in, int planeCode);
    // 0x5AED30 - новая вершина в mVertices[mVertexCount] по параметру t между a и b
    void EmitClippedVertex(int32* outIdx, int a, int b, double t);
    // 0x5AEB50 - пересечение ребра с плоскостью: t из кода плоскости (без клампа), затем
    // EmitClippedVertex
    int EmitClippedVertexFrustum(int32* outIdx, int curIdx, int prevIdx, int planeCode);

    // Вход и вершины, порождённые отсечением
    Vector3 mVertices[kMaxVertices];
    // Списки индексов вершин по очереди: вход одной плоскости - выход предыдущей
    int32 mIndices[2][kMaxVertices] {};
    int32 mVertexCount {};
};
