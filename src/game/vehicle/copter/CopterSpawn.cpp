#include "game/vehicle/copter/CopterSpawn.h"

#include "core/GameHeap.h"
#include "core/Log.h"
#include "game/ai/AiNameIndex.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/items/TrashFactory.h" // TrashBoxLoadTB / TrashBoxUnloadTB
#include "game/ovl/OvlBase.h"
#include "game/road/Road.h"
#include "game/tasks/Task.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/copter/VehicleCopterData.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/NamedResourceStorage.h"
#include "math/EngineAxes.h"
#include "ui/menu/MenuControls.h"

#include <cstdio>
#include <cstring>

// 0x5687C0 - завести одну вертолётную запись реестра.
void AddHelicopter(TheGame* game, const char* roomName, const char* moduleName, float x, float y, float z, float memRadius, int32 index, int32 netFlag, int32 netId) {
    if (!gUseHelicopters) {
        return;
    }

    const int32 id = index + 300000;

    char roomBuf[100];
    if (strcmp(roomName, gPoolFreeListsText) == 0) {
        // Имя не задано - берётся из дорожных параметров точки.
        PositionId pid = GetPositionIdFromVecF(Vector3 {x, y, z});

        LocalRoadParameters rp;
        GetRoadParameters(pid, &rp);

        strcpy(roomBuf, rp.mRoomName);
        roomName = roomBuf;
    }

    ModuleRegistry& reg = game->mModuleRegistry;
    reg.CreateById(id, const_cast<char*>(moduleName));

    const Matrix pose = Matrix::Translation(x, y, z);

    // Класс HELICOPTERS берётся, только если он непуст; в поставке он пуст, и
    // запись заводится с techId 0.
    int32 techId = 0;
    if (gTechClassFirst[5] < gTechDataCount) {
        techId = gTechClassFirst[5];
    }

    CopterStateRecord rec;

    for (uint32 i = 0; i < 4; ++i) {
        rec.mPose.Row(i).x = 0.0f;
        rec.mPose.Row(i).y = 0.0f;
        rec.mPose.Row(i).z = 0.0f;
    }

    rec.mTechId          = techId;
    rec.mTargetOwnerId   = 0;
    rec.mVelocity        = gZeroVector;
    rec.mAngularVelocity = gZeroVector;
    rec.mBehaviourState  = VehicleCopterData::kCopterReturn;
    rec.mPose            = pose;
    rec.mNetControlled   = netFlag;
    rec.mStreamRadius    = memRadius;
    rec.mNetId           = netId;

    // Последний байт обоих буферов не пишется: имя от 31 символа остаётся без
    // завершающего нуля.
    strncpy(rec.mBlockName, roomName, 0x1F);
    strncpy(rec.mBlockName2, "k50", 0x1F);

    reg.SetObjData(id, const_cast<char*>(moduleName), 0xA0, &rec);

    // Результат GetById не проверяется на ноль.
    VrStateObj* const objRec = reg.GetById(id);
    if (gK50CarClassRes) {
        objRec->mMemSize = gK50CarClassRes->GetCpuSize();
    } else {
        WriteLogError("add_helicopter():copterCluster==NULL");
    }
}

// 0x568AA0 - шесть точек вертолёта и пара звуковых ресурсов.
void InitHelicopters(TheGame* game) {
    gHelicopterCount = 0;
    if (!gUseHelicopters) {
        return;
    }

    gHelicopterCount = 1;
    AddHelicopter(game, gPoolFreeListsText, "db", 2650.0f, -2400.0f, 550.0f, 600.0f, 0, 0, 0);
    AddHelicopter(game, "room_al_082", "al", -2205.0f, -1983.0f, 65.0f, 600.0f, gHelicopterCount++, 0, 0);
    AddHelicopter(game, "room_aq_008", "aq", -3400.0f, -3800.0f, 20.0f, 600.0f, gHelicopterCount++, 0, 0);
    AddHelicopter(game, "room_at_004", "at", -4107.0f, -393.0f, 40.0f, 600.0f, gHelicopterCount++, 0, 0);
    AddHelicopter(game, gPoolFreeListsText, "am", -600.0f, -2850.0f, 100.0f, 600.0f, gHelicopterCount++, 0, 0);
    AddHelicopter(game, gPoolFreeListsText, "bb", -3800.0f, 4000.0f, 20.0f, 600.0f, gHelicopterCount++, 0, 0);

    gShootSound     = NamedResourceStorage::GetByName("shootSound");
    gHitGroundSound = NamedResourceStorage::GetByName("hitgrndSound");
    if (!gShootSound || !gHitGroundSound) {
        // Сообщение формируется в буфер и никуда не выводится.
        char message[200];
        sprintf(message,
            "initHelicopters() did not find sounds: \"shootSound\"=%x, "
            "\"hitgrndSound\"=%x",
            static_cast<uint32>(reinterpret_cast<uintptr_t>(gShootSound)),
            static_cast<uint32>(reinterpret_cast<uintptr_t>(gHitGroundSound)));
    }
}

// 0x545170 - колбэк загрузки экземпляра (звено цепочки mLoadCb). NaN длины
// скорости проходит в нормальную ветку.
int Copter_load(VrStateObj* obj, int flags) {
    // Прежнее звено цепочки (CreateVehicle) получает запись первым и, если она
    // его, забирает себе.
    if (gCopterPrevLoadCb) {
        const int taken = gCopterPrevLoadCb(obj, flags);
        if (taken) {
            return taken;
        }
    }

    const int32 id   = obj->mId;
    const int32 slot = id % 1000;
    if (id / 100000 != 3 || (id % 100000) / 1000 != 0) {
        return 0;
    }

    // Бит 0 = "строить объект"; без него запись просто помечается обработанной.
    if (!(flags & 1)) {
        return 1;
    }

    const CopterStateRecord rec = *static_cast<const CopterStateRecord*>(obj->mPayload);

    BlockBase* const room = BlockContainer::FindBlockByName(nullptr, rec.mBlockName);

    if (!room || rec.mVelocity.Length() > 1000.0f || rec.mAngularVelocity.Length() > 100.0f) {
        // WriteLogError завершает игру, код ниже недостижим.
        char roomMsg[100];
        sprintf(roomMsg, "\nroom_name=\"%s\" room=%0X", rec.mBlockName, static_cast<uint32>(reinterpret_cast<uintptr_t>(room)));

        char velMsg[100];
        sprintf(velMsg, "\nV=[%f %f %f] (?>1000)  W=[%f %f %f] (?>100)", rec.mVelocity.x, rec.mVelocity.y, rec.mVelocity.z, rec.mAngularVelocity.x, rec.mAngularVelocity.y, rec.mAngularVelocity.z);

        char message[500];
        sprintf(message, "_Copter_load():%s%s", roomMsg, velMsg);
        WriteLogError(message);
    }

    gCreatingVehicleVrId = id;

    VehicleCopterData* copter = nullptr; // в сетевой ветке остаётся нулём
    Vehicle* veh              = nullptr;

    if (rec.mNetControlled == 0) {
        // Локальная ветка: лётный объект и машина под него.
        copter = new VehicleCopterData(room, &rec.mPose, rec.mStreamRadius);

        if (copter->mInitFailed) {
            delete copter;
            return 1;
        }

        veh = new Vehicle(gViewProvider, copter, static_cast<BlockContainer*>(gK50Node), rec.mTechId, 0);
    } else {
        // Сетевая ветка: машина по узлу техники без лётного объекта; обе позы -
        // одна и та же матрица.
        veh = new Vehicle(gViewProvider, rec.mTechId, room, &rec.mPose, &rec.mPose, rec.mNetId, 0, gK50Node);
    }

    if (veh) {
        veh->mCopterSlot = slot;
        veh->mVrIndex    = id;
        veh->GetTask()->Activate(1);

        if (rec.mNetControlled == 0) {
            copter->ResetFlightState();
            copter->SetVelocity(&rec.mVelocity);
            copter->SetAngularVelocity(&rec.mAngularVelocity);
            copter->mPilot.Reset();
            copter->TrySetBehaviourState(rec.mBehaviourState, rec.mTargetOwnerId);
        }

        obj->mSpawned = veh;
    }
    return 1;
}

// 0x545500 - колбэк выгрузки экземпляра.
int Copter_unload(VrStateObj* obj, int flags) {
    if (gCopterPrevUnloadCb) {
        const int taken = gCopterPrevUnloadCb(obj, flags);
        if (taken) {
            return taken;
        }
    }

    const int32 id = obj->mId;
    if (id / 100000 != 3 || (id % 100000) / 1000 != 0) {
        return 0;
    }

    Vehicle* const veh = static_cast<Vehicle*>(obj->mSpawned);
    if (!veh) {
        WriteLogError("_Copter_unload():num<0||num>=maxCopterNum");
        return 0;
    }

    delete veh;
    return 1;
}

// 0x4E06E0 - встроить вертолётное звено в цепочку колбэков реестра.
void InitCopterCallbacks(TheGame* game) {
    gHelicopterCount = 0;

    ModuleRegistry& reg = game->mModuleRegistry;

    gCopterPrevLoadCb   = reg.mLoadCb;
    reg.mLoadCb         = Copter_load;
    gCopterPrevUnloadCb = reg.mUnloadCb;
    reg.mUnloadCb       = Copter_unload;

    if (!gMenuControls->GetMultiplayerMode() && gMenuControls->GetRecordPlayState() <= kRecordOn) {
        InitHelicopters(game);
    }

    // Колбэки перечитываются: InitHelicopters мог их сменить.
    gTrashBoxPrevLoadCb   = reg.mLoadCb;
    reg.mLoadCb           = TrashBoxLoadTB;
    gTrashBoxPrevUnloadCb = reg.mUnloadCb;
    reg.mUnloadCb         = TrashBoxUnloadTB;
}
