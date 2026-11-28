#include "game/terrain/TerrainRoamFacet.h"

#include "game/terrain/TerrainBinCell.h"

// 0x6089C0
TerrainRoamFacet::TerrainRoamFacet() {
    mNode0       = nullptr;
    mNode1       = nullptr;
    mNode2       = nullptr;
    mPriority    = 0.0f;
    mError       = 0.0f;
    mLodLevel    = 0;
    mCell        = nullptr;
    mCentroidX   = 0.0f;
    mCentroidY   = 0.0f;
    mErrorRadius = 0.0f;
}

// 0x61C190. Центроид и вес не считает - их считает CreateEdge
void TerrainRoamFacet::Setup(uint16* n0, uint16* n1, uint16* n2, TerrainBinCell* cell) {
    mNode0 = n0;
    mNode1 = n1;
    mNode2 = n2;
    mCell  = cell;
    if (cell) {
        mLodLevel = cell->mLodLevel;
    }
}
