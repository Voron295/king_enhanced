#include "game/vehicle/wear/VehicleWearWeights.h"

#include "game/vehicle/wear/VehicleWearSnapshot.h"

#include <cmath>

void VehicleWearWeights::Setup(int32 wheelCount) {
    mGroupA[0] = 0.0f;
    mGroupA[1] = 2.0f;
    mGroupA[2] = 1.5f;
    mGroupA[3] = 1.5f;
    mGroupA[4] = 1.0f;
    mGroupA[5] = 1.0f;
    mGroupA[6] = 1.0f;
    mGroupA[7] = 1.0f;
    mGroupA[8] = 1.0f;
    mGroupB[0] = 5.0f;
    mGroupB[1] = 4.0f;

    // Три параллельных ряда по колёсам: 3 + w (повреждение колеса), 11 + w (обнуляется всегда),
    // 19 + w (привод). ctor Vehicle зовёт с wheelCount = 8, ветка else не исполняется
    for (int32 w = 0; w < 8; ++w) {
        mGroupB[11 + w] = 0.0f;
        if (w < wheelCount) {
            mGroupB[3 + w]  = 2.0f;
            mGroupB[19 + w] = 1.0f;
        } else {
            mGroupB[3 + w]  = 0.0f;
            mGroupB[19 + w] = 0.0f;
        }
    }
    mGroupB[2] = 7.0f;

    // Обе суммы копятся в double и округляются до float один раз: на них делится вся таблица
    double sumA = 0.0;
    for (int32 i = 0; i < 9; ++i) {
        sumA += mGroupA[i];
    }
    double sumB = 0.0;
    for (int32 i = 0; i < 27; ++i) {
        sumB += mGroupB[i];
    }
    mTotal = (float)(sumB + sumA);

    for (int32 i = 0; i < 9; ++i) {
        mGroupA[i] = (float)((double)mGroupA[i] / (double)mTotal);
    }
    for (int32 i = 0; i < 27; ++i) {
        mGroupB[i] = (float)((double)mGroupB[i] / (double)mTotal);
    }
}

// 0x5424E0 - сумма копится в double и до float не округляется
double VehicleWearWeights::WeightedSum(const VehicleWearSnapshot* snapshot) const {
    double sum = 0.0;
    for (int32 i = 0; i < 9; ++i) {
        sum = std::fabs((double)snapshot->mZoneWear[i]) * mGroupA[i] + sum;
    }
    for (int32 i = 0; i < 27; ++i) {
        sum = std::fabs((double)snapshot->mCarV.mDecayFractions[i]) * mGroupB[i] + sum;
    }
    return sum;
}
