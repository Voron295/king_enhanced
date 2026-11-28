#pragma once
#include "core/common.h"

#include <vector>

// Индекс системы техники в таблице VehCoeff[19] - порядок записей RESTABLE.SCH
enum VehicleSystem : int32 {
    kSystemForcedEngine         = 0,
    kSystemOilAdditive          = 1,
    kSystemAbs                  = 2,
    kSystemAdjustableSuspension = 3,
    kSystemBrakes               = 4,
    kSystemEngineBrake          = 5,
    kSystemReinforcedChassis    = 6,
    kSystemBulletproofGlass     = 7,
    kSystemNavigator            = 8,
    kSystemTires                = 9, // mId - вариант kTires*
    kSystemCargoScanner         = 10,
    kSystemHorn                 = 11,
    kSystemFireProtection       = 12,
    kSystemExtraTank            = 13,
    kSystemFuel                 = 14,
    kSystemAntiRadar            = 15,
    kSystemStealthBodyPaint     = 16,
    kSystemHeadlightProtection  = 17,
    kSystemAirFilterSnorkel     = 18
};

// Значения VehCoeff::mId системы kSystemTires
enum : int32 {
    kTiresRegular = 0,
    kTiresHighway = 1,
    kTiresOffRoad = 2
};

// Элемент VehicleOrders.mCoeffs: {индекс, коэффициент}. double = 1.0 по
// умолчанию; при спавне вся таблица = дефолты.
struct VehCoeff {
    int32 mId;
    double mCoeff; // default 1.0

    // 0x471CA0 - в поток уходят 12 байт: mId(4) и mCoeff(8).
    void WriteInetData(std::vector<char>* out);

    // 0x471D00 - зеркальный ридер: mId(4) + mCoeff(8).
    void ReadInetData(char** data);
};
