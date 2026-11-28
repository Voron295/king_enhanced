#pragma once
#include "core/SortListNode.h"
#include "core/common.h"
#include "game/marine/MarineRoamFacet.h"

struct MarineBinCell;

// Ребро сетки - элемент списка mEdgeList, описывает два смежных треугольника через
// фасеты A и B. Узел списка лежит по элементу +0x00 (у треугольников - по +0x04),
// ключ mKey, порядок возрастающий. База SortListNode замыкает узел в кольцо-одиночку,
// поэтому InsertEdge в пустой hot узел не самолинкует
struct MarineRoamEdge : SortListNode {
    MarineBinCell* mCellA {}; // ячейка первого треугольника
    MarineBinCell* mCellB {}; // ячейка второго; 0 - второго нет, в EdgeWeight уходят нули
    MarineRoamFacet mFacetA;
    MarineRoamFacet mFacetB;
    float mKey {};           // ключ сортировки, MarineSurface::EdgeWeight
    MarineRoamFacet mFacetC; // ctor зануляет, читателей нет

    // Список рёбер однороден: сосед тоже ребро
    MarineRoamEdge* next() { return static_cast<MarineRoamEdge*>(mNext); }
    MarineRoamEdge* prev() { return static_cast<MarineRoamEdge*>(mPrev); }

    // 0x606070
    MarineRoamEdge();
    // 0x6060E0 - привязать ребро к паре bintree-ячеек: проверить обе, нормализовать
    // порядок детей и заполнить mFacetA/mFacetB. 1 - успех, 0 - отказ
    int Setup(MarineBinCell* cellA, MarineBinCell* cellB);
};
