#pragma once
#include "core/common.h"
#include "game/blocks/model/MeshPrimitiveData.h"
#include "game/blocks/model/MeshVertex.h"
#include "graphics/GraphicsPalette.h"
#include "math/Vector3.h"

#include <cstdio>

class Material;

// Пара дополнительных текстурных координат
struct MeshUV {
    float u {};
    float v {};
};

// Упаковка D3DCOLOR из float-компонент [0..1] без клампа и маскирования байтов, усечением к нулю:
// A<<24 | R<<16 | G<<8 | B
inline uint32 PackD3DColor(float a, float r, float g, float b) {
    uint32 A = (uint32)(int32)(a * 255.0f);
    uint32 R = (uint32)(int32)(r * 255.0f);
    uint32 G = (uint32)(int32)(g * 255.0f);
    uint32 B = (uint32)(int32)(b * 255.0f);
    return ((((A << 8) | R) << 8 | G) << 8) | B;
}

// Режим нормалей меша: младший байт packed-формата вершин, старшие биты -
// число доп. UV-наборов
enum : int32 {
    kMeshNoNormals      = 0,
    kMeshVertexColors   = 1, // цвет вершины на месте нормали
    kMeshNormals        = 2,
    kMeshIntensity      = 3, // одна яркость на вершину
    kMeshNormalModeMask = 0xFF,
    kMeshUVCountShift   = 8,
};

// Читает массив вершин и нормали/интенсивности по packed-формату; общий код BlockModel6/BlockModel7
void ReadMeshVertices(FILE* f, int32 formatFlag, int32& outCount, MeshVertex*& outVertices, Vector3*& outNormals);

class Material;

// Состояние обхода модуля при запекании данных отрисовки. Model6/7 оставляют
// здесь свои вершины, дочерний ModelElement с kElementIndexed их дочитывает
struct RenderBuildContext {
    int32 mMode             = 0;       // режим формата последнего меша
    int32 mVertexCount      = 0;
    Vector3* mVertexColors  = nullptr; // нормали меша, перезаписанные цветом либо яркостью
    Material* mMaterials    = nullptr;
    const RGB* mBasePalette = nullptr; // палитра базового модуля
};

// Запекатель HW render-данных меша Model6/Model7. prim - кэш примитива блока; pMode - &mFormatFlag (in/out:
// kMeshNormals при HW-освещении повышается до kMeshIntensity); ctx - состояние для дочернего ModelElement;
// verts/vertexNormals - массивы блока (vertexNormals запекается на месте: kMeshVertexColors - в цвет,
// kMeshNormals - в интенсивность)
void BuildMeshRenderData(MeshPrimitiveData* prim, int32* pMode, RenderBuildContext* ctx, int32 vertCount, MeshVertex* verts, Vector3* vertexNormals);
