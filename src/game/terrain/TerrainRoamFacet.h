#pragma once
#include "core/common.h"

struct TerrainBinCell;

// Дескриптор треугольника (facet): член Triangle и трёх фасетов Edge. Хранит
// заранее посчитанные MakeTriangle/CreateEdge ошибку, центроид и радиус
struct TerrainRoamFacet {
    uint16* mNode0; // index-ptr вершины 0 (узел = mNodeArray[*mNode0])
    uint16* mNode1;
    uint16* mNode2;
    float mPriority;       // экранный вес ROAM, ключ mTriList; у рёберных фасетов всегда 0
    float mError;          // высотная ошибка базового ребра; пишет только MakeTriangle
    uint32 mLodLevel;      // глубина дробления
    TerrainBinCell* mCell; // своя bintree-ячейка
    float mCentroidX;      // центроид, мировые X/Y
    float mCentroidY;
    float mErrorRadius;    // макс. расстояние центроид - вершина

    // 0x6089C0
    TerrainRoamFacet();
    virtual ~TerrainRoamFacet() {}

    // 0x61C190. Центроид и вес не считает - их считает CreateEdge
    void Setup(uint16* n0, uint16* n1, uint16* n2, TerrainBinCell* cell);
};
