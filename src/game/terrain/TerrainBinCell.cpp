#include "game/terrain/TerrainBinCell.h"

#include "game/terrain/TerrainRoamTriangle.h"

// 0x607ED0
TerrainBinCell::TerrainBinCell() {
    mParent   = nullptr;
    mChild1   = nullptr;
    mChild0   = nullptr;
    mTriangle = nullptr;
}

// 0x609FA0. Отцепляется от родителя и удаляет детей рекурсивно
TerrainBinCell::~TerrainBinCell() {
    TerrainBinCell* const parent = mParent;
    if (parent) {
        if (parent->mChild0 == this) {
            parent->mChild0 = nullptr;
        } else if (parent->mChild1 == this) {
            parent->mChild1 = nullptr;
        }
    }
    if (mChild0) {
        delete mChild0;
    }
    if (mChild1) {
        delete mChild1;
    }
}

// 0x6072C0 - привязать корневую ячейку к паре треугольников через двух детей-листьев
int TerrainBinCell::SetRoots(TerrainRoamTriangle* tri0, TerrainRoamTriangle* tri1) {
    mParent                = nullptr;
    mTriangle              = nullptr;
    mLodLevel              = 0;
    TerrainBinCell* child0 = nullptr;
    if (tri0) {
        child0             = new TerrainBinCell();
        child0->mParent    = this;
        child0->mTriangle  = tri0;
        child0->mLodLevel  = mLodLevel + 1;
        tri0->mFacet.mCell = child0;
    }
    TerrainBinCell* child1 = nullptr;
    if (tri1) {
        child1             = new TerrainBinCell();
        child1->mParent    = this;
        child1->mTriangle  = tri1;
        child1->mLodLevel  = mLodLevel + 1;
        tri1->mFacet.mCell = child1;
    }
    mChild1 = child1;
    mChild0 = child0;
    return 1;
}
