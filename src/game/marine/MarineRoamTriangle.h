#pragma once
#include "core/SortListNode.h"
#include "core/common.h"
#include "game/marine/MarineRoamFacet.h"

struct MarineRoamEdge;

// Треугольник сетки, интрузивный элемент сортированного списка mTriList. Ключ
// сортировки - mFacet.mPriority
struct MarineRoamTriangle : SortListNode {
    MarineRoamFacet mFacet; // дескриптор
    MarineRoamTriangle* mBaseNeighbor;
    MarineRoamTriangle* mLeftNeighbor;
    MarineRoamTriangle* mRightNeighbor;
    MarineRoamEdge* mEdge; // ребро треугольника; 0 - не привязан, Finalize пропускает привязанные

    MarineRoamTriangle();
    // 0x606340
    virtual ~MarineRoamTriangle() = default;
};
