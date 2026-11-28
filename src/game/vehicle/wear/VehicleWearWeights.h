#pragma once
#include "core/common.h"

struct VehicleWearSnapshot;

// Веса износа Vehicle, нормированные к сумме 1: группа A - 9 зон износа
// Vehicle, группа B - 27 записей Car_V::mMaterialDecayTable.
struct VehicleWearWeights {
    float mGroupA[9] {};  // +0x00
    float mGroupB[27] {}; // +0x24
    float mTotal {};      // +0x90 - сумма до нормировки

    // 0x5423F0
    VehicleWearWeights() { Setup(8); }

    // 0x542400 - расставить веса и нормировать. wheelCount - число живых колёс.
    void Setup(int32 wheelCount);

    // 0x5424E0 - взвешенная сумма |доля| по снимку: 9 зон и 27 записей распада Car_V.
    double WeightedSum(const VehicleWearSnapshot* snapshot) const;
};
