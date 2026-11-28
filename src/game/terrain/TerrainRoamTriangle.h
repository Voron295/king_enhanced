#pragma once
#include "core/SortListNode.h"
#include "core/common.h"
#include "game/terrain/TerrainRoamFacet.h"

struct TerrainRoamEdge;

// Треугольник сетки, интрузивный элемент mTriList. Ключ сортировки -
// mFacet.mPriority, порядок убывающий
struct TerrainRoamTriangle : SortListNode {
    TerrainRoamFacet mFacet;            // дескриптор
    TerrainRoamTriangle* mBaseNeighbor; // сосед по гипотенузе
    TerrainRoamTriangle* mLeftNeighbor;
    TerrainRoamTriangle* mRightNeighbor;
    TerrainRoamEdge* mEdge; // 0 - не привязан

    TerrainRoamTriangle();
    virtual ~TerrainRoamTriangle() {}
};
