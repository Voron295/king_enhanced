#pragma once
#include "core/common.h"
#include "game/blocks/model/MeshData.h"
#include "math/Plane.h"
#include "math/Vector3.h"

#include <cstdio>

class Material;

// Грань модели: индексы вершин родительского меш-контейнера, UV, интенсивности/нормали и кэш примитива
struct Face {
    // Биты mFormat; kLit в файле инвертирован
    enum : int16 {
        kLit            = 0x1,  // вершинные нормали вместо интенсивностей при kRenderIntensity
        kHasUV          = 0x2,  // UV в грани, доп. слои в kTexLayers
        kCullCCW        = 0x4,
        kVertexShading  = 0x10, // интенсивности или нормали на вершину
        kShadingInFile  = 0x20, // они в файле, иначе запекаются по направлению
        kStrip          = 0x80, // TRIANGLESTRIP, иначе TRIANGLEFAN
        kTexLayersShift = 8,
        kTexLayersMask  = 0xFF,
    };
    int16 mFormat {};
    // Порядковый номер (глобальный счетчик граней)
    int16 mGlobalId {};
    int32 mVertsCount {};
    int16 mTexLayers {};
    uint32* mIndices {};
    // UV по вершинам, на вершину mTexLayers слоёв подряд; нулевой слой - основной
    float* mTexU {};
    float* mTexV {};
    // Запеченная/прочитанная интенсивность на вершину (без kLit или без kRenderIntensity)
    float* mIntensities {};
    // Вершинные нормали (kLit при kRenderIntensity)
    Vector3* mNormals {};
    // Интенсивность всей грани, если у неё нет интенсивностей на вершину
    float mFaceIntensity {1.0f};
    // Нормаль грани (по первым трем вершинам)
    Plane mNormal;
    int32 mMaterialId {};
    // >= 0 - детальный путь, пока RenderView::mDetailPercent < значения;
    // < 0 - порог по дальности (100 - detail) * значение / -100
    int16 mDetailThreshold {};
    MeshPrimitiveData mPrimData;

    Face()                       = default;
    Face(const Face&)            = delete;
    Face& operator=(const Face&) = delete;

    // vertices - вершины родителя, normals - нормали родителя (для граней
    // без собственных нормалей в файле)
    int ReadFromFile(FILE* f, MeshVertex* vertices, Vector3* normals); // 0x5E5850
    // Запекает 32-байтные HW-вершины грани (SW -> mProcessedA с нормалью,
    // HW -> mProcessedB с diffuse-цветом) + строит strided-data. verts -
    // вершины родителя, materials/basePalette - из модуля
    void BuildRenderData(MeshVertex* verts, Material* materials, const RGB* basePalette); // 0x5E5E50
    // 0x5E5740 - освобождает все массивы грани
    ~Face();
};
