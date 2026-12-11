#include "graphics/PolyClipper.h"

// 0x5AEAA0 - классификация вершины относительно плоскости frustum: 1 внутри, 0 снаружи.
// near: y >= 1; лево: x >= -y; верх: z <= y; низ: z >= -y; право: x <= y; иначе внутри
static int ClassifyVertexVsFrustumPlane(const Vector3& v, int planeCode) {
    switch (planeCode) {
        case kClipNear:
            return v.y >= 1.0f ? 1 : 0;
        case kClipLeft:
            return -v.y <= v.x ? 1 : 0;
        case kClipTop:
            return v.z <= v.y ? 1 : 0;
        case kClipBottom:
            return -v.y <= v.z ? 1 : 0;
        case kClipRight:
            return v.x <= v.y ? 1 : 0;
        default:
            return 1;
    }
}

// 0x5AED30 - интерполяция новой вершины в mVertices[mVertexCount] по
// параметру t между вершинами a и b. Индекс новой вершины пишется в *outIdx
void PolyClipper::EmitClippedVertex(int32* outIdx, int a, int b, double t) {
    *outIdx                 = mVertexCount;
    const Vector3& va       = mVertices[a];
    const Vector3& vb       = mVertices[b];
    mVertices[mVertexCount] = va + (vb - va) * (float)t;
    ++mVertexCount;
}

// 0x5AEB50 - эмиттер пересечения ребра (cur -> prev) с фрустум-плоскостью:
// вычисляет параметр t из кода плоскости (без клампа), затем интерполирует
// через EmitClippedVertex. cur - база интерполяции
int PolyClipper::EmitClippedVertexFrustum(int32* outIdx, int curIdx, int prevIdx, int planeCode) {
    const Vector3& cur  = mVertices[curIdx];
    const Vector3& prev = mVertices[prevIdx];
    float dx            = prev.x - cur.x;
    float dy            = prev.y - cur.y;
    float dz            = prev.z - cur.z;
    double t;
    switch (planeCode) {
        case kClipNear:
            t = (1.0 - cur.y) / dy;
            break;
        case kClipLeft:
            t = -((cur.y + cur.x) / (dy + dx));
            break;
        case kClipTop:
            t = -((cur.y - cur.z) / (dy - dz));
            break;
        case kClipBottom:
            t = -((cur.z + cur.y) / (dz + dy));
            break;
        case kClipRight:
            t = -((cur.y - cur.x) / (dy - dx));
            break;
        default:
            t = cur.y;
            break;
    }
    EmitClippedVertex(outIdx, curIdx, prevIdx, t);
    return mVertexCount;
}

// 0x5AEE60 - Sutherland-Hodgman клип полигона одной фрустум-плоскостью.
// Классифицирует каждую вершину, при смене стороны на ребре эмитит пересечение
// (EmitClippedVertexFrustum), вершины внутри копирует. Индексы in -> out,
// возврат числа выходных вершин. Замыкающее ребро last -> first обрабатывается
// после цикла
int PolyClipper::ClipPolyByFrustumPlane(int count, int32* out, int32* in, int planeCode) {
    if (!count) {
        return 0;
    }
    int32* p       = in;
    int classFirst = ClassifyVertexVsFrustumPlane(mVertices[in[0]], planeCode);
    int classPrev  = classFirst;
    int firstIdx   = in[0];
    int prevIdx    = 0;
    int outCount   = 0;
    int classCur   = classFirst;
    for (int n = count; n > 0; --n) {
        int curIdx = *p;
        classCur   = ClassifyVertexVsFrustumPlane(mVertices[curIdx], planeCode);
        if (classCur != classPrev) {
            EmitClippedVertexFrustum(out, curIdx, prevIdx, planeCode);
            ++out;
            ++outCount;
        }
        if (classCur) {
            *out++ = curIdx;
            ++outCount;
        }
        prevIdx   = curIdx;
        classPrev = classCur;
        ++p;
    }
    if (classFirst != classCur) {
        EmitClippedVertexFrustum(out, firstIdx, prevIdx, planeCode);
        ++outCount;
    }
    return outCount;
}
