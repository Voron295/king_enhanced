#include "game/vehicle/wear/VehicleRepair.h"

#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleFire.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/carv/ResponseCurve.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/wear/VehicleWearRecord.h"

// Курсорные операции над ResponseCurve для слотов износа; возврат всегда 0.
int32 CurveSetCursor(ResponseCurve* curve, float value) {
    curve->SetFractionClamped(value);
    return 0;
}

int32 CurveDecayCursor(ResponseCurve* curve, float value) {
    curve->BlendFractionDown(value);
    return 0;
}

int32 CurveDecayCursorFromOne(ResponseCurve* curve, float value) {
    curve->SetFractionFromOne(value);
    return 0;
}

// 0x555EC0 - ремонт всех 27 записей распада Car_V одним бюджетом. Возврат 1, пока бюджет > 0.
int32 Vehicle::RepairAllDecayRecords(float* budget) {
    // Кламп только при упорядоченном budget > 1.
    if (*budget > 1.0f) {
        *budget = 1.0f;
    }
    if (mCarData == nullptr) {
        return 0;
    }
    const float* const wb = mWearWeights.mGroupB;
    mCarData->RepairDecayRecord(CarVBase::kDecayEngine, budget, wb[CarVBase::kDecayEngine]);
    mCarData->RepairDecayRecord(CarVBase::kDecayDriveMode, budget, wb[CarVBase::kDecayDriveMode]);
    for (int32 k = 0; k < gTechData[mTechId].mNumWheels; ++k) {
        mCarData->RepairDecayRecord(CarVBase::kDecayWheels + k, budget, wb[CarVBase::kDecayWheels + k]);
        mCarData->RepairDecayRecord(CarVBase::kDecayDrivetrain + k, budget, wb[CarVBase::kDecayDrivetrain + k]);
        mCarData->RepairDecayRecord(CarVBase::kDecayDrive + k, budget, wb[CarVBase::kDecayDrive + k]);
    }
    mCarData->RepairDecayRecord(CarVBase::kDecaySteering, budget, wb[CarVBase::kDecaySteering]);
    return (*budget > 0.0f) ? 1 : 0;
}

// 0x5554E0 - тело слота 20 "полное ТО"; аргумент служит бюджетом для всех хелперов. fraction
// > 1 клампится; в частичную ветку уходят только отрицательный и NaN. Возврат 0 при нулевом
// бюджете и при NaN.
int32 Vehicle::RestoreAllWearBody(float fraction) {
    if (fraction > 1.0f) {
        fraction = 1.0f;
    } else if (!(fraction >= 0.0f)) {
        // Порядок двух ремонтов меняется по чётности счётчика прогонов задачи.
        if ((GetTask()->mRunCount & 1) != 0) {
            RepairAllDecayRecords(&fraction);
            RestoreWearAllZones(fraction); // через vtable
        } else {
            RestoreWearAllZones(fraction);
            RepairAllDecayRecords(&fraction);
        }
        return (fraction < 0.0f || fraction > 0.0f) ? 1 : 0;
    }

    const int32 fireState = mFire.GetFireState();
    if (fireState == NetVehIn::kFireSmoulder || fireState == NetVehIn::kFireFlame) {
        ExtinguishFire(1);
    }
    Vehicle::GetTotalWear(); // результат не используется

    const float* const wa = mWearWeights.mGroupA;
    const float* const wb = mWearWeights.mGroupB;
    if (mCarData != nullptr) {
        mCarData->RepairDecayRecord(CarVBase::kDecayEngine, &fraction, wb[CarVBase::kDecayEngine]);
        const int32 mode = mCarData->mMaterialDecayTable[CarVBase::kDecayEngine].mValue;
        if (mode == 0 || mode == 1) {
            mCarData->mRotMomentumCurve.SetFractionFromOne(0.0f);
        } else if (mode == 2) {
            mCarData->mRotMomentumCurve.BlendFractionDown(-0.6f);
        }
        mCarData->RepairDecayRecord(CarVBase::kDecayDriveMode, &fraction, wb[CarVBase::kDecayDriveMode]);
    }
    GetTask()->mWearRecords[kWearZoneFrontCenter].Repair(&fraction, wa[kWearZoneFrontCenter]);

    int32 k = 0;
    if (mCarData != nullptr && gTechData[mTechId].mNumWheels > 0) {
        // До зон кузова успевают не больше двух колёс, остальные чинятся после записей 0, 3, 2.
        for (; k < 2 && k < gTechData[mTechId].mNumWheels; ++k) {
            mCarData->RepairDecayRecord(CarVBase::kDecayWheels + k, &fraction, wb[CarVBase::kDecayWheels + k]);
            mCarData->RepairDecayRecord(CarVBase::kDecayDrivetrain + k, &fraction, wb[CarVBase::kDecayDrivetrain + k]);
            mCarData->RepairDecayRecord(CarVBase::kDecayDrive + k, &fraction, wb[CarVBase::kDecayDrive + k]);
        }
    }
    GetTask()->mWearRecords[kWearZoneMain].Repair(&fraction, wa[kWearZoneMain]);
    GetTask()->mWearRecords[kWearZoneFrontLeft].Repair(&fraction, wa[kWearZoneFrontLeft]);
    GetTask()->mWearRecords[kWearZoneFrontRight].Repair(&fraction, wa[kWearZoneFrontRight]);
    if (mCarData != nullptr) {
        for (; k < gTechData[mTechId].mNumWheels; ++k) {
            mCarData->RepairDecayRecord(CarVBase::kDecayWheels + k, &fraction, wb[CarVBase::kDecayWheels + k]);
            mCarData->RepairDecayRecord(CarVBase::kDecayDrivetrain + k, &fraction, wb[CarVBase::kDecayDrivetrain + k]);
            mCarData->RepairDecayRecord(CarVBase::kDecayDrive + k, &fraction, wb[CarVBase::kDecayDrive + k]);
        }
    }
    for (int32 i = 8; i >= 4; --i) {
        GetTask()->mWearRecords[i].Repair(&fraction, wa[i]);
    }
    // mCarData здесь не проверяется.
    mCarData->RepairDecayRecord(CarVBase::kDecaySteering, &fraction, wb[CarVBase::kDecaySteering]);
    return (fraction < 0.0f || fraction > 0.0f) ? 1 : 0;
}
