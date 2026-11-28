#include "game/marine/MarineBinCell.h"

#include "game/marine/MarineRoamTriangle.h"

// Порядок присваиваний не совпадает с порядком объявления полей
MarineBinCell::MarineBinCell() {
    mParent   = nullptr;
    mChild1   = nullptr;
    mChild0   = nullptr;
    mTriangle = nullptr;
}

// 0x606940. Отцепляется от родителя и удаляет детей рекурсивно
MarineBinCell::~MarineBinCell() {
    if (mParent) {
        if (mParent->mChild0 == this) {
            mParent->mChild0 = nullptr;
        } else if (mParent->mChild1 == this) {
            mParent->mChild1 = nullptr;
        }
    }
    delete mChild0;
    delete mChild1;
}

// 0x6057B0 - привязать корневую ячейку бинтри к паре треугольников своей ячейки сетки.
// Корень нагрузки не несёт: на каждый ненулевой треугольник заводится дочерняя
// ячейка-лист; связь взаимная (child->mTriangle = tri, tri->mFacet.mCell = child)
int MarineBinCell::SetRoots(MarineRoamTriangle* tri0, MarineRoamTriangle* tri1) {
    mLodLevel = 0;
    mTriangle = nullptr;
    mParent   = nullptr;

    MarineBinCell* child0 = nullptr;
    if (tri0) {
        child0             = new MarineBinCell;
        child0->mParent    = this;
        child0->mTriangle  = tri0;
        child0->mLodLevel  = mLodLevel + 1; // корень 0, лист 1
        tri0->mFacet.mCell = child0;
    }
    MarineBinCell* child1 = nullptr;
    if (tri1) {
        child1             = new MarineBinCell;
        child1->mParent    = this;
        child1->mTriangle  = tri1;
        child1->mLodLevel  = mLodLevel + 1;
        tri1->mFacet.mCell = child1;
    }
    mChild1 = child1;
    mChild0 = child0;
    return 1;
}
