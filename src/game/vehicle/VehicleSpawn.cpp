#include "game/vehicle/VehicleSpawn.h"

#include "core/Log.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/items/VrItems.h"
#include "game/road/Road.h"
#include "game/tasks/Task.h"
#include "game/vehicle/Trailer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/VehX.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"
#include "ui/menu/MenuControls.h"

#include <cstdio>
#include <cstring>
#include <new>

// Двойной поиск "узел KEY внутри анимобъекта ANMOBJ", которым все четыре ветки
// предметов достают свой ключевой блок.
static BlockBase* FindKeyBlock(const char* anmObjName, const char* keyName) {
    BlockBase* const anmObj = BlockContainer::FindBlockByName(nullptr, anmObjName);
    return BlockContainer::FindBlockByName(static_cast<BlockContainer*>(anmObj), keyName);
}

// Уточнить комнату машины по дороге, на которой стоит её водитель: комната из
// дорожных параметров -> отрезок от базиса дороги вверх на gWorldUp -> отрезок
// от этой точки до позиции из записи. Возврат nullptr означает "не уточнили".
static BlockRoom* ResolveRoomByDriverRoad(VehicleStateRecord* desc) {
    PositionId pos = GetPlayerPositionId(desc->mPlayerId);

    LocalRoadParameters rp;
    GetRoadParameters(pos, &rp);

    BlockBase* const roadRoom = BlockContainer::FindBlockByName(nullptr, rp.mRoomName);

    Matrix road = GetOrientationMatrixAtPos(pos);
    Vector3 top {gWorldUp.x + road.pos.x, gWorldUp.y + road.pos.y, gWorldUp.z + road.pos.z};

    Matrix road2 = GetOrientationMatrixAtPos(pos);

    BlockRoom* room = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(roadRoom),
        &road2.pos,
        &top);
    return ResolveRoomForBoxSegment(static_cast<BlockContainer*>(room), &top, &desc->mPose.pos);
}

// Класс записи 100 - тягач или грузовик.

// Машина без физики (VehX). Vehicle::SetState не зовётся: без Car_V он
// выходит с кодом 0x0E.
static int SpawnVehicleWithoutPhysics(VrStateObj* obj, VehicleStateRecord* desc) {
    BlockBase* const room = BlockContainer::FindBlockByName(nullptr, desc->mRoomName);

    const int32 techId = desc->mTechAndClass % 1000;
    Matrix massPose    = gVehicleNodes[techId].mCenterMassMatrix * desc->mPose;
    Matrix rawPose     = desc->mPose;
    VehX* const veh    = new VehX(gTheGame, techId, room, &rawPose, &massPose, desc->mNetId, 0, nullptr);
    veh->mVrIndex      = obj->mId;
    veh->SetVrSlot(obj->mId % 1000);
    veh->SetCarClassSlot(desc->mTechAndClass / 1000);
    veh->GetTask()->Activate(1);

    // Машина игрока запоминается только в режиме проигрывания реплея.
    if (gMenuControls->GetRecordPlayState() > kRecordOn && desc->mSpawnKind) {
        gPlayerVehicle = veh;
    }

    obj->mSpawned = veh;
    ++gLiveVehicleCount;
    return 1;
}

// Полная машина: Car_V и конечный подтип.
static int SpawnVehicleWithPhysics(VrStateObj* obj, VehicleStateRecord* desc) {
    BlockBase* room = BlockContainer::FindBlockByName(nullptr, desc->mRoomName);

    // Комнату уточняем только у машины с водителем, и только если водитель -
    // не главный игрок.
    if (desc->mPlayerId != gPlayersPool.end()) {
        PlayerData pd;
        GetPlayerData(desc->mPlayerId, &pd);
        if (pd.mRole != kRoleHuman) {
            BlockRoom* const resolved = ResolveRoomByDriverRoad(desc);
            if (resolved) {
                room = resolved;
            }
        }
    }

    if (!room) {
        char message[0xC0];
        sprintf(message, "room=%s, mod=%s(%d), x=%f,y=%f", desc->mRoomName, obj->mModule->mName, obj->mModule->mLoadState, desc->mPose.pos.x, desc->mPose.pos.y);
        LogError("Create Vehicle ", message);
    }

    Car_V* const cv = new Car_V(desc->mTechAndClass % 1000, room, desc->mPose);
    cv->mAiState    = Car_V::kAiStateDrive;

    gCreatingVehicleVrId = obj->mId;
    Vehicle* const veh   = CreateVehicleByTechClass(gTheGame, cv, desc->mPlayerId);

    if (desc->mPlayerId != gPlayersPool.end() && desc->mPlayerId->mVrId != obj->mId) {
        LogError("vrId!=o->num");
    }

    veh->SetCarClassSlot(desc->mTechAndClass / 1000);
    veh->SetState(&desc->mWear);
    veh->SetVrSlot(obj->mId % 1000);

    obj->mSpawned = veh;
    ++gLiveVehicleCount;
    return 1;
}

static int SpawnVehicleRecord(VrStateObj* obj, int flags) {
    VehicleStateRecord* const desc = static_cast<VehicleStateRecord*>(obj->mPayload);

    // Запись пришла без бита "строить": машину не создаём, только помечаем её
    // водителя флагом 0x10.
    if (!(flags & 1)) {
        if (desc->mPlayerId != gPlayersPool.end()) {
            SetPlayerFlags(desc->mPlayerId, GetPlayerFlags(desc->mPlayerId) | 0x10);
        }
        return 1;
    }

    // mSpawnKind == 2 - основной путь обычной игры: addanmobj кладёт двойку при
    // RecordPlayState <= 1. Полную машину получают только записи, снятые
    // деструктором машины.
    if (gMenuControls->GetRecordPlayState() > kRecordOn || desc->mSpawnKind == 2) {
        return SpawnVehicleWithoutPhysics(obj, desc);
    }
    return SpawnVehicleWithPhysics(obj, desc);
}

// Класс записи 101 - полуприцеп.

// Реплей: тот же VehX, что у класса 100, но без машины игрока и без
// счётчика живых машин.
static void SpawnSemiTrailerWithoutPhysics(VrStateObj* obj, VehicleStateRecord* desc) {
    BlockBase* const room = BlockContainer::FindBlockByName(nullptr, desc->mRoomName);

    const int32 techId = desc->mTechAndClass % 1000;
    Matrix massPose    = gVehicleNodes[techId].mCenterMassMatrix * desc->mPose;
    Matrix rawPose     = desc->mPose;
    VehX* const veh    = new VehX(gTheGame, techId, room, &rawPose, &massPose, desc->mNetId, 0, nullptr);
    veh->mVrIndex      = obj->mId;
    veh->SetVrSlot(obj->mId % 1000);
    veh->SetCarClassSlot(desc->mTechAndClass / 1000);
    veh->GetTask()->Activate(1);

    obj->mSpawned = veh;
}

// Обычная игра: урезанный Car_V (только база) и Trailer.
static void SpawnSemiTrailerWithPhysics(VrStateObj* obj, VehicleStateRecord* desc) {
    const int32 techId    = desc->mTechAndClass % 1000;
    BlockBase* const room = BlockContainer::FindBlockByName(nullptr, desc->mRoomName);
    CarVBase* const cv    = new CarVBase(room, desc->mPose, techId);

    gCreatingVehicleVrId = obj->mId;

    Vehicle* const veh = new Trailer(gTheGame, cv, gPlayersPool.end());
    veh->SetCarClassSlot(desc->mTechAndClass / 1000);
    veh->SetState(&desc->mWear);
    veh->SetVrSlot(obj->mId % 1000);

    obj->mSpawned = veh;
}

static int SpawnSemiTrailerRecord(VrStateObj* obj, int flags) {
    VehicleStateRecord* const desc = static_cast<VehicleStateRecord*>(obj->mPayload);

    if (!(flags & 1)) {
        return 0;
    }
    if (gMenuControls->GetRecordPlayState() > kRecordOn) {
        SpawnSemiTrailerWithoutPhysics(obj, desc);
    } else {
        SpawnSemiTrailerWithPhysics(obj, desc);
    }
    // Полуприцеп отдаёт 0 даже при успехе, хотя тягач в том же случае отдаёт 1.
    return 0;
}

// Классы записей 1..4 - предметы.

// Класс 1 - мина.
static int SpawnMineRecord(VrStateObj* obj) {
    ItemSpawnRecord* const desc = static_cast<ItemSpawnRecord*>(obj->mPayload);

    BlockBase* const anmObj    = BlockContainer::FindBlockByName(nullptr, desc->mKeyName);
    BlockBase* const container = BlockContainer::FindBlockByName(nullptr, desc->mBlockName);
    ItemMine* const item       = new ItemMine(gMenuControls->GetTheGame(), container, anmObj);

    item->mRecordId = desc->mId;
    item->mState    = desc->mState;
    strcpy(item->mKeyName, desc->mKeyName);
    item->mKeyBlock          = FindKeyBlock("AnmObj0001", "MineKey");
    item->mIsOutsidePlayback = desc->mIsOutsidePlayback;

    // Общий хвост мины и шипов - БЕЗ Task::Activate.
    item->mVrIndex = obj->mId;
    obj->mSpawned  = item;
    return 1;
}

// Класс 2 - шипы. Тела переопределений те же, что у мины; отличаются только
// таблицы и имена узлов.
static int SpawnPinRecord(VrStateObj* obj) {
    ItemSpawnRecord* const desc = static_cast<ItemSpawnRecord*>(obj->mPayload);

    BlockBase* const anmObj    = BlockContainer::FindBlockByName(nullptr, desc->mKeyName);
    BlockBase* const container = BlockContainer::FindBlockByName(nullptr, desc->mBlockName);
    ItemPin* const item        = new ItemPin(gMenuControls->GetTheGame(), container, anmObj);

    item->mRecordId = desc->mId;
    item->mState    = desc->mState;
    strcpy(item->mKeyName, desc->mKeyName);
    item->mKeyBlock          = FindKeyBlock("AnmObj0002", "PinKey");
    item->mIsOutsidePlayback = desc->mIsOutsidePlayback;

    item->mVrIndex = obj->mId;
    obj->mSpawned  = item;
    return 1;
}

// Класс 3 - радар. Дескриптор у него свой, сдвинутый на dword вниз.
static int SpawnRadarRecord(VrStateObj* obj) {
    RadarSpawnRecord* const desc = static_cast<RadarSpawnRecord*>(obj->mPayload);

    BlockBase* const anmObj    = BlockContainer::FindBlockByName(nullptr, desc->mKeyName);
    BlockBase* const container = BlockContainer::FindBlockByName(nullptr, desc->mBlockName);
    ItemRadar* const item      = new ItemRadar(gMenuControls->GetTheGame(), container, anmObj);

    item->mRecordId = desc->mId;
    item->mState    = ItemRadar::kRadarIdle;
    strcpy(item->mKeyName, desc->mKeyName);
    item->mKeyBlock = FindKeyBlock("AnmObj0003", "RadarKey");

    // Общий хвост радара и канистры - С Task::Activate, в отличие от мины и шипов.
    item->Activate(1);
    item->mVrIndex = obj->mId;
    obj->mSpawned  = item;
    return 1;
}

// Класс 4 - канистра. Единственный предмет размером 0x1A8 и с четырьмя
// ключевыми узлами.
static int SpawnBenzoRecord(VrStateObj* obj) {
    ItemSpawnRecord* const desc = static_cast<ItemSpawnRecord*>(obj->mPayload);

    BlockBase* const anmObj    = BlockContainer::FindBlockByName(nullptr, desc->mKeyName);
    BlockBase* const container = BlockContainer::FindBlockByName(nullptr, desc->mBlockName);
    ItemBenzo* const item      = new ItemBenzo(gMenuControls->GetTheGame(), container, anmObj);

    item->mRecordId  = desc->mId;
    item->mBlownMask = desc->mState;
    strcpy(item->mKeyName, desc->mKeyName);
    item->mKeyBlock  = FindKeyBlock("AnmObj0004", "BenzoKey");
    item->mKey0Block = FindKeyBlock("AnmObj0004", "Benzo0Key");
    item->mKey1Block = FindKeyBlock("AnmObj0004", "Benzo1Key");
    item->mKey2Block = FindKeyBlock("AnmObj0004", "Benzo2Key");

    item->Activate(1);
    item->mVrIndex = obj->mId;
    obj->mSpawned  = item;
    return 1;
}

// 0x572880
int CreateVehicle(VrStateObj* obj, int flags) {
    // Цепочка колбэков: прежний mLoadCb получает запись первым и, если она его,
    // забирает её себе.
    if (gPrevModuleLoadCb && gPrevModuleLoadCb(obj, flags)) {
        return 1;
    }

    switch (obj->mId / 1000) {
        case 100:
            return SpawnVehicleRecord(obj, flags);
        case 101:
            return SpawnSemiTrailerRecord(obj, flags);
        case 1:
            return SpawnMineRecord(obj);
        case 2:
            return SpawnPinRecord(obj);
        case 3:
            return SpawnRadarRecord(obj);
        case 4:
            return SpawnBenzoRecord(obj);
        default:
            return 0;
    }
}
