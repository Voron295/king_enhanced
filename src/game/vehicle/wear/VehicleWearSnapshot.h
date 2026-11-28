#pragma once
#include "core/common.h"

// Доли износа Car_V в снимке: распад параметров и кривые апгрейдов
struct CarVWearState {
    float mDecayFractions[27]; // CarVBase::mMaterialDecayTable[i].mFraction
    float mMaterialTravel;     // CarVBase::mMaterialTravelAccum
    float mRotMomentumCurve;
    float mFuelCurve;
    float mMaterialCurve;
    float mBrakeDamageCurve;
    float mWheelSpinCurve;
    float mTorqueScaleCurve;
    float mDragThrottleCurve;
};

// Снимок износа машины - вход записи состояния VehicleStateRecord, уходит в
// сохранение целиком: раскладка и размер фиксированы
struct VehicleWearSnapshot {
    float mZoneWear[9];      // Vehicle::mWearRecords[i].mFraction
    float mUpgradeCurves[4]; // доли Vehicle::mResponseCurves[0..3]
    float mCargoValue;       // Vehicle::GetCargoReservedSnapshotValue
    CarVWearState mCarV;     // нули, если у машины нет Car_V

    // Снимок "новой машины": износ 0, доли кривых и груза 1.0f
    void Reset();
};
static_assert(sizeof(CarVWearState) == 35 * sizeof(float), "CarVWearState - формат сохранения");
static_assert(sizeof(VehicleWearSnapshot) == 0xC4, "VehicleWearSnapshot - формат сохранения");
