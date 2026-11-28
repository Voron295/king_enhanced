#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"  // PlayerId - псевдоним хендла игрока
#include "game/ai/VehicleId.h" // элемент mCars

#include <vector>

// Точка парковки.
struct ParkingPoint {
    // Биты mFlags. kFlagForSale/kFlagForHire ставит занявший точку, остальные - конфиг
    enum : int32 {
        kFlagForSale   = 0x1, // на точке техника на продажу
        kFlagForHire   = 0x2, // на точке водитель на найм
        kFlagShop      = 0x4, // точка выдачи купленной у дилера техники (нужно имя места)
        kFlagStolenLot = 0x8, // витрина краденой техники
        kFlagUsedLot   = 0x20 // витрина техники б/у
    };

    int32 mNodeId {-1};              // индекс узла в gNodes
    int32 mFlags {};                 // необязательное число записи
    PlayerId mPlayer;                // кто стоит на точке
                                     // (gPlayersPool.end() = пусто)
    std::vector<char> mLocationName; // имя места (необязательная строка)
    // Типы техники, выложенные на этой точке: индексы EVehicle::mIndex в
    // реестре gEVehicles. Наполняет FillParkingsWithVehicles - кладёт все
    // записи реестра с тем же mTechName, т.е. все цветовые варианты модели.
    std::vector<VehicleId> mCars;

    // 0x410FC0
    ParkingPoint();
};
