#pragma once
#include "core/common.h"

struct TerrainRoamTriangle;

// Ячейка bintree - лист или узел дерева дробления. Лист держит mTriangle, внутренняя -
// двоих детей. mLodLevel - глубина ячейки, равна mLodLevel треугольника-нагрузки
struct TerrainBinCell {
    TerrainBinCell* mChild0;
    TerrainBinCell* mChild1;
    TerrainBinCell* mParent;
    TerrainRoamTriangle* mTriangle; // нагрузка листа (0 у внутренней)
    uint32 mLodLevel {};

    TerrainBinCell();
    // 0x609FA0. Отцепляется от родителя и удаляет детей рекурсивно
    ~TerrainBinCell();
    // 0x6072C0 - привязать корневую ячейку к паре треугольников через двух детей-листьев
    int SetRoots(TerrainRoamTriangle* tri0, TerrainRoamTriangle* tri1);
};
