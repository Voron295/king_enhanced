#pragma once

#include "core/common.h"                // int32
#include "game/ai/EVehicle.h"           // VehicleId - тип mId (позиция в gEVehicles)
#include "game/economy/DeliveryOrder.h" // полный тип для std::vector<DeliveryOrder>
#include "game/economy/VehCoeff.h"

#include <vector>

// Блок заказов одной техники игрока: таблица коэффициентов mCoeffs (19 элем),
// активные заказы mOrders (пуст на спавне) и флаги. Владельцы -
// AI_Player.mTractorOrders (primary) / mTrailerOrders (secondary).
struct VehicleOrders {
    // Биты mFlags
    enum : int32 {
        kFlagDiscounted = 0x1, // уценённая (б/у) техника, часть скидки не выкуплена
        kFlagStolen     = 0x2  // краденая техника
    };

    int32 mVrId {-1}; // VR-модуль владельца (игрока или презента)
    // Позиция в реестре gEVehicles; VehicleId() = нет техники.
    VehicleId mId;
    std::vector<VehCoeff> mCoeffs;      // 19 элементов
    std::vector<DeliveryOrder> mOrders; // пуст на спавне
    int32 mFlags {};

    explicit VehicleOrders(VehicleId id);

    // 0x472450 - блок техники в потоке состояния (под-блоки "PVEH" / "SVEH"
    // сейва и "VHCL" презента). mId уходит в поток дважды подряд: потеря одной
    // записи сдвигает весь блок на 4 байта.
    void WriteInetData(std::vector<char>* out);

    // 0x4725A0 - зеркальный ридер блока техники; mId читается дважды подряд.
    void ReadInetData(char** data);
};
