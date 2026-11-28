#include "game/marine/MarineRoamEdge.h"

#include "game/marine/MarineBinCell.h"
#include "game/marine/MarineRoamTriangle.h"

// 0x606070
MarineRoamEdge::MarineRoamEdge() = default;

// 0x6060E0. mKey из mPriority фасетов всегда 0 (Facet::Setup mPriority не пишет),
// и CreateEdge затем перезаписывает mKey результатом EdgeWeight
int MarineRoamEdge::Setup(MarineBinCell* cellA, MarineBinCell* cellB) {
    // Ячейка годится, только если у неё есть родитель, оба ребёнка и у обоих - нагрузка.
    if (!cellA->mParent || !cellA->mChild0 || !cellA->mChild1 || !cellA->mChild1->mTriangle || !cellA->mChild0->mTriangle) {
        return 0;
    }
    mCellA = cellA;
    // Ребёнок 0 обязан быть "левым" соседом ребёнка 1, иначе дети ячейки меняются местами
    if (cellA->mChild0->mTriangle->mLeftNeighbor != cellA->mChild1->mTriangle) {
        MarineBinCell* const c0 = cellA->mChild0;
        MarineBinCell* const c1 = cellA->mChild1;
        cellA->mChild0          = c1;
        mCellA->mChild1         = c0;
    }
    {
        MarineRoamTriangle* const t0 = mCellA->mChild0->mTriangle;
        MarineRoamTriangle* const t1 = mCellA->mChild1->mTriangle;
        // Порядок аргументов у A и B разный: winding асимметричен
        mFacetA.Setup(t0->mFacet.mNode2, t0->mFacet.mNode0, t1->mFacet.mNode0, mCellA);
    }
    mKey   = mFacetA.mPriority;
    mCellB = nullptr;
    if (!cellB) {
        return 1;
    }
    if (!cellB->mParent || !cellB->mChild0 || !cellB->mChild1 || !cellB->mChild0->mTriangle || !cellB->mChild1->mTriangle) {
        return 0;
    }
    mCellB = cellB;
    if (cellB->mChild0->mTriangle->mLeftNeighbor != cellB->mChild1->mTriangle) {
        MarineBinCell* const c0 = cellB->mChild0;
        MarineBinCell* const c1 = cellB->mChild1;
        cellB->mChild0          = c1;
        mCellB->mChild1         = c0;
    }
    {
        MarineRoamTriangle* const t0 = mCellB->mChild0->mTriangle;
        MarineRoamTriangle* const t1 = mCellB->mChild1->mTriangle;
        mFacetB.Setup(t1->mFacet.mNode0, t1->mFacet.mNode2, t0->mFacet.mNode2, mCellB);
    }
    // NaN в mFacetB.mPriority оставляет mKey прежним
    if (mFacetB.mPriority >= mKey) {
        mKey = mFacetB.mPriority;
    }
    return 1;
}
