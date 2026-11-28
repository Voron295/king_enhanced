#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"
#include "game/vehicle/wear/VehicleWearSnapshot.h"
#include "math/Matrix.h"

#include <stddef.h>

// Запись состояния машины 0x12C - она же дескриптор экземпляра анимобъекта (VrStateObj::mPayload классов 100/101).
// Её отдают в ModuleRegistry::SetObjData дерегистрация и деструкторы Trailer/VehX, а читает CreateVehicle,
// когда воссоздаёт машину по записи реестра. +0xF4 - float
struct VehicleStateRecord {
    int32 mTechAndClass;          // 0x000 mTechId + 1000 * mCarClassSlot
    int32 mVrSlot;                // 0x004 <- Vehicle::mVrSlot; при загрузке не восстанавливается
    int32 mNetId;                 // 0x008 - проезжает MovingBox и MovingItem насквозь
                                  // и ложится в NetItem::mNetId; все писатели кладут 0
    int32 mSpawnKind;             // 0x00C 2 - строить машину БЕЗ Car_V (VehX),
                                  //       0 - полную; != 0 у машины игрока
    char mRoomName[0x20] {};      // 0x010 имя комнаты (strncpy на 0x20)
    VehicleWearSnapshot mWear {}; // 0x030 снимок износа (вход Vehicle::SetState)
    float mTotalWear;             // 0x0F4 суммарный износ (слот 21)
    Matrix mPose;                 // 0x0F8 поза машины
    PlayerId mPlayerId;           // 0x128 владелец (gPlayersPool.end() - ничей)

    // В сохранении запись занимает ровно столько: поля до владельца и четыре
    // байта на его месте. Владелец в файл не попадает
    static constexpr int32 kSavedSize      = 0x12C;
    static constexpr int32 kSavedFieldSize = 0x128;
    // Классы объектов реестра, чей дескриптор - эта запись: машина и полуприцеп
    static bool IsRecordOfObject(int32 objectId) { return objectId / 1000 == 100 || objectId / 1000 == 101; }

    // 0x4CD7B0 - запись целиком (все 0x12C байт). Порядок аргументов не совпадает с порядком полей: mNetId и mSpawnKind
    // идут двумя последними. wear == nullptr - снимок "новой машины" (VehicleWearSnapshot::Reset)
    VehicleStateRecord(int32 techAndClass, int32 vrSlot, const char* roomName, const Matrix* pose, PlayerId playerId, const VehicleWearSnapshot* wear, float totalWear, int32 netId, int32 spawnKind);
};

static_assert(offsetof(VehicleStateRecord, mRoomName) == 0x010, "VehicleStateRecord::mRoomName");
static_assert(offsetof(VehicleStateRecord, mWear) == 0x030, "VehicleStateRecord::mWear");
static_assert(offsetof(VehicleStateRecord, mTotalWear) == 0x0F4, "VehicleStateRecord::mTotalWear");
static_assert(offsetof(VehicleStateRecord, mPose) == 0x0F8, "VehicleStateRecord::mPose");
static_assert(offsetof(VehicleStateRecord, mPlayerId) == 0x128, "VehicleStateRecord::mPlayerId");
