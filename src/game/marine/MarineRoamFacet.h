#pragma once
#include "core/common.h"

struct MarineBinCell;
struct MarineRoamNode;

// Дескриптор треугольника (facet): член MarineRoamTriangle и трёх фасетов
// MarineRoamEdge. Его адрес - последний аргумент MarineSurface::TriWeight/EdgeWeight
struct MarineRoamFacet {
    MarineRoamNode* mNode0 {}; // вершина 0
    MarineRoamNode* mNode1 {}; // вершина 1
    MarineRoamNode* mNode2 {}; // вершина 2
    float mPriority {};        // экранная ошибка (TriWeight/EdgeWeight)
    MarineBinCell* mCell {};   // свой узел ROAM-бинтри; mCell->mTriangle == владелец
    // Глубина дробления, равна mCell->mLodLevel. Читатели: EmitTriangle (<= 7 near,
    // > 7 far), TriWeight (>= GetMaxLodDepth - вес 0), карвинг (>= 10 - хватит дробить)
    uint32 mLodLevel {};

    MarineRoamFacet();
    // 0x6060C0
    virtual ~MarineRoamFacet() = default;
    // 0x61C140 - проставить тройку узлов и ячейку; возвращает 1. mPriority не пишет
    int Setup(MarineRoamNode* n0, MarineRoamNode* n1, MarineRoamNode* n2, MarineBinCell* cell);
};
