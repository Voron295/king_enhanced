#pragma once
#include "core/SortListNode.h"
#include "core/common.h"
#include "game/terrain/TerrainRoamFacet.h"

struct TerrainBinCell;

// Ребро связывает пару соседних bintree-ячеек и живёт в mEdgeList (merge-очередь:
// FirstEdge - минимум mKey). Фасеты A/B описывают слитые треугольники обеих ячеек
// (winding асимметричен), C не заполняется
struct TerrainRoamEdge : SortListNode {
    TerrainBinCell* mCellA {}; // всегда есть
    TerrainBinCell* mCellB {}; // 0 - ребро границы меша (одна ячейка)
    TerrainRoamFacet mFacetA;
    TerrainRoamFacet mFacetB;
    float mKey {};            // вес ребра: max(weightA, weightB), при одной ячейке - max(weightA, 0)
    TerrainRoamFacet mFacetC; // не заполняется
    TerrainRoamEdge() = default;
};
