#pragma once
#include "core/SortList.h"
#include "core/common.h"

struct TerrainRoamEdge;
struct TerrainRoamTriangle;

// Сортированные списки треугольников и рёбер террейна. Треугольники: ключ
// mFacet.mPriority, по убыванию, порог перестройки 500, слияние - SortList::MergeHot.
// Рёбра: ключ mKey, по возрастанию, порог 200, слияние - MergeHotEdges
struct TerrainSortList : SortList {
    void InsertTri(TerrainRoamTriangle* tri);                   // 0x613300
    void ReinsertTri(TerrainRoamTriangle* tri, float priority); // 0x6132D0
    TerrainRoamTriangle* FirstTri();                            // 0x613480
    void InsertEdge(TerrainRoamEdge* edge);                     // 0x6135D0
    void ReinsertEdge(TerrainRoamEdge* edge, float key);        // 0x6135A0
    TerrainRoamEdge* FirstEdge();                               // 0x613740
    void MergeHotEdges();                                       // 0x6134C0

private:
    void BumpChurn();      // >= 500 вставок -> SortList::MergeHot
    void BumpChurnEdges(); // >= 200 вставок -> MergeHotEdges
};
