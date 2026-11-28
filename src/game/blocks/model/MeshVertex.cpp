#include "game/blocks/model/MeshVertex.h"

#include "game/blocks/model/MeshData.h"

// 0x5A3D70 - освобождает доп. UV вершины
MeshVertex::~MeshVertex() {
    delete[] mExtraUVs;
}
