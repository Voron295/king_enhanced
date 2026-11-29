#pragma once
#include "core/common.h"
#include "game/core/PoseInterpolation.h"
#include "graphics/ReflectionVertex.h"

class ColPoint;

namespace scene3d {
struct MaterialDesc;
}

// Элемент стека отражений. Ёмкости 65/64 с запасом: тесселятор кладёт максимум 24 вершины
// и 48 индексов (level 2)
class ReflectionItem {
public:
    ReflectionVertex mVerts[65];
    uint16 mIndices[64] {};
    uint32 mIndexCount {};
    uint32 mVertexCount {};
    // Пространство кузова, по чьей позе построен блик: на отрисовке блик едет с ним
    PoseInterpolation::Anchor mAnchor;

    // 0x4C82C0
    ReflectionItem() = default;

    virtual ~ReflectionItem() = default;

    // 0x4C82F0 - строит сетку отражения: (1) уникальные пространства из ColPoint (ключ - пара
    // mHitShapeData/mHitFaceId) с обратной матрицей каждого; (2) тесселяция треугольника;
    // (3) грани типа 6 в плоский веер XY-треугольников; (4) высота каждой вершины по вееру,
    // терраину или плоскости. 0 - отражение построить не удалось
    virtual int Build(ColPoint* records, uint32 recordCount, const ReflectionVertex* tri, uint32 level);

    // 0x4C8740 - неосвещённая сетка с двумя наборами UV без отсечения граней
    virtual void Draw(const scene3d::MaterialDesc& material);
};
