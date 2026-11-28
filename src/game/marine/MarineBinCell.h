#pragma once
#include "core/common.h"

struct MarineRoamTriangle;

// Узел бинарного дерева ROAM. Корни хранятся в MarineRoam::mCellArray[i], по одному
// на ячейку сетки (36 шт). Дети узла - сами ячейки, нагрузка - треугольник в mTriangle
struct MarineBinCell {
    MarineBinCell* mChild0;
    MarineBinCell* mChild1;
    MarineBinCell* mParent;
    // Треугольник-нагрузка (mTriangle->mCell == this); у внутренних узлов 0
    MarineRoamTriangle* mTriangle;
    // Глубина дробления: родительский mLodLevel + 1, ограничена GetMaxLodDepth
    uint32 mLodLevel {};

    MarineBinCell();

    // 0x606940. Отцепляется от родителя и удаляет детей рекурсивно
    ~MarineBinCell();

    // 0x6057B0 - привязать корень бинтри ячейки сетки к паре её треугольников: на
    // каждый заводится дочерняя ячейка-лист; сам корень нагрузки не несёт
    int SetRoots(MarineRoamTriangle* tri0, MarineRoamTriangle* tri1);
};
