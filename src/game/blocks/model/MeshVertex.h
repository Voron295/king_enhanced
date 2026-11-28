#pragma once
#include "core/common.h"
#include "math/Vector3.h"

struct MeshUV;

// Вершина меша
struct MeshVertex {
    Vector3 mPos {};
    float mU {};
    float mV {};
    // Доп. наборы UV (mExtraUVCount пар)
    MeshUV* mExtraUVs {};
    int32 mExtraUVCount {};

    MeshVertex()                             = default;
    MeshVertex(const MeshVertex&)            = delete;
    MeshVertex& operator=(const MeshVertex&) = delete;

    // 0x5A3D70 - освобождает доп. UV вершины. Невиртуальный: у вершины нет vptr
    ~MeshVertex();
};
