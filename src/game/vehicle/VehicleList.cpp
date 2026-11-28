#include "game/vehicle/VehicleList.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "game/ai/Player.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/economy/Service.h"
#include "game/road/Road.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/PassCar.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/TrafficSettings.h"
#include "game/vehicle/Truck.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"
#include "math/EngineAxes.h"
#include "net/InetMessage.h"
#include "ui/menu/MenuControls.h"

#include <cmath>

// 0x53F700 - есть ли машина в глобальном списке.
Vehicle* FindVehicleInList(Vehicle* veh) {
    ListItem* link = gVehicleListHead;
    if (!link) {
        return nullptr;
    }
    Vehicle* node = VehicleFromLink(link);
    if (!node) {
        return nullptr;
    }
    for (;;) {
        if (node == veh) {
            return node;
        }
        link = VehicleToLink(node)->mNext;
        if (!link) {
            return nullptr;
        }
        node = VehicleFromLink(link);
        if (!node) {
            return nullptr;
        }
    }
}

Vehicle* FindVehicleByTask(MovingBox* task) {
    return FindVehicleInList(static_cast<Vehicle*>(task));
}

Vehicle* VehicleFromContactItem(MovingItem* item) {
    if (item && item->mShapeKind == MovingItem::kShapeBox && static_cast<MovingBox*>(item)->mBoxKind == MovingBox::kBoxKindVehicle) {
        return static_cast<Vehicle*>(static_cast<MovingBox*>(item));
    }
    return nullptr;
}

// Близость к игроку. "Ближний режим" (бит 1 во флагах игрока) = детальная
// коллизия машины рядом с машиной камеры.

// 0x4CEFC0 - гейт выхода из ближнего режима (по дистанции до машины камеры).
int IsVehicleNearPlayer(Vehicle* veh) {
    const Matrix viewerPose = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix();
    const Matrix vehPose    = veh->GetTaskPosMatrix();
    Vector3 d;
    d.x         = viewerPose.pos.x - vehPose.pos.x;
    d.y         = viewerPose.pos.y - vehPose.pos.y;
    d.z         = viewerPose.pos.z - vehPose.pos.z;
    double dist = d.Length();
    if (dist > 300.0) {
        return 1;
    }
    if (dist < gTrafficSettings.LeaveDistance()) {
        return 0;
    }
    // Приведение вниз законно: единственный вызыватель - Vehicle::Run, а тот
    // приходит только из Truck/PassCar/Tractor; полуприцеп сюда не попадает.
    Car_V* carData = static_cast<Car_V*>(veh->mCarData);
    if (std::fabs(carData->mAiLateralOffset) <= 0.5 && (carData->mAiLaneFlags & Car_V::kAiLaneChangeCommitted) == 0) {
        return 1;
    }
    return 0;
}

// 0x4CEF20 - гейт входа в ближний режим
int IsVehicleVeryNearPlayer(Vehicle* veh) {
    const Matrix viewerPose = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix();
    const Matrix vehPose    = veh->GetTaskPosMatrix();
    Vector3 d;
    d.x = viewerPose.pos.x - vehPose.pos.x;
    d.y = viewerPose.pos.y - vehPose.pos.y;
    d.z = viewerPose.pos.z - vehPose.pos.z;
    return d.Length() < gTrafficSettings.EnterDistance();
}

// 0x4CF0A0 - выход из ближнего режима.
uint32 VehicleLeaveNearMode(Vehicle* veh, PlayerId playerId, uint32* flags) {
    veh->SetVehinMode(Vehicle::kVehinGeomCenter);
    MovingBox* task = veh->GetTask();
    task->ClearBoxFlag(MovingItem::kBoxAutoDetail);
    task->SetBoxCollisionDetail(MovingBox::kBoxDetailNone);
    veh->mInPose      = task->GetPosMatrix();
    const Matrix pose = task->GetPosMatrix();
    const Vector3& V  = veh->mSupportPoint;
    // Порядок пар слагаемых иной, чем в Vehicle_Run:
    // x - front,up,right; y/z - front,right,up; в конце + pos.
    float px           = pose.front.x * V.y + pose.up.x * V.z + V.x * pose.right.x + pose.pos.x;
    float py           = pose.front.y * V.y + pose.right.y * V.x + pose.up.y * V.z + pose.pos.y;
    float pz           = pose.front.z * V.y + pose.right.z * V.x + pose.up.z * V.z + pose.pos.z;
    veh->mInPose.pos.x = px;
    veh->mInPose.pos.y = py;
    veh->mInPose.pos.z = pz;
    uint32 newFlags    = *flags & ~AI_Player::kFlagVrDriven;
    *flags             = newFlags;
    if (playerId != gPlayersPool.end()) {
        return SetPlayerFlags(playerId, newFlags);
    }
    return newFlags;
}

// 0x4CF1C0 - вход в ближний режим; скорость/направление - через SetV/SetIW
// бокса.
int VehicleEnterNearMode(Vehicle* veh, PlayerId playerId, uint32* flags, int updatePlayerFlags) {
    MovingBox* task = veh->GetTask();
    task->GetPosMatrix(); // результаты обоих геттеров не используются
    task->GetBlock();
    double speed = veh->mDashSpeed;
    Vector3 dir  = gWorldFront;
    if (playerId != gPlayersPool.end()) {
        PlayerData pd;
        GetPlayerData(playerId, &pd);
        speed          = pd.mSpeed;
        PositionId pos = GetPlayerPositionId(playerId);
        dir            = GetRoadTangent(pos);
        if (updatePlayerFlags) {
            uint32 newFlags = *flags | AI_Player::kFlagVrDriven;
            *flags          = newFlags;
            SetPlayerFlags(playerId, newFlags);
        }
    }
    if (speed > 18.0) {
        speed = 18.0;
    }
    Vector3 norm = dir.Normalized();
    Vector3 vel;
    vel.x = (float)(speed * norm.x);
    vel.y = (float)(speed * norm.y);
    vel.z = (float)(speed * norm.z);
    task->SetV(&vel, nullptr);
    task->SetIW(&gZeroVector, nullptr);
    veh->SetVehinMode(Vehicle::kVehinCarV);
    return (int)task->SetBoxMode(MovingBox::kBoxDetailBox);
}

// 0x5426F0 - класс техники по индексу записи: (id >= count) ? 0 : 5.
int32 TechClassOfRecord(int32 techId) {
    if (techId < gTechClassFirst[kTechClassLorries]) {
        return kTechClassCars;
    }
    if (techId < gTechClassFirst[kTechClassTractors]) {
        return kTechClassLorries;
    }
    if (techId < gTechClassFirst[kTechClassSemiTrailers]) {
        return kTechClassTractors;
    }
    if (techId < gTechClassFirst[kTechClassTrailers]) {
        return kTechClassSemiTrailers;
    }
    if (techId < gTechClassFirst[kTechClassHelicopters]) {
        return kTechClassTrailers;
    }
    return (techId >= gTechClassFirst[6]) ? kTechClassCars : kTechClassHelicopters;
}

// 0x6962EC - id игрока, чью машину подсистема считает "своей": при совпадении
// VehiclePostConstructRegister назначает gPlayerVehicle. Имя - гипотеза:
// писателей два (сброс в gPlayersPool.end() и RacePlayerEventHandler), он же
// единственный читатель.
PlayerIdNode* gLocalPlayerId = gPlayersPool.end().node();

// 0x4CF3A0 - пост-регистрация машины: её зовут все конечные ctor'ы подтипов
// сразу за записью своих vptr. Зеркало - VehiclePreDestructUnregister.
void VehiclePostConstructRegister(Vehicle* veh, Car_V* cv, PlayerId playerId) {
    int32 isOwnVehicle = 1; // машина принадлежит активному игроку
    cv->mOwnerVehicle  = veh;

    // out-параметр флагов для Enter/LeaveNearMode.
    uint32 flags = 0;

    if (playerId != gPlayersPool.end()) {
        PlayerData pd;
        GetPlayerData(playerId, &pd);
        flags = GetPlayerFlags(playerId);
        if (pd.mRole == kRoleHuman) {
            SetPlayerFlags(playerId, flags | AI_Player::kFlagVrDriven);
        } else {
            isOwnVehicle        = 0;
            cv->mAiObeysTraffic = (pd.mRole == kRoleTraffic || pd.mRole == kRoleGhost) ? 1 : 0;
        }
    }

    cv->mCabState.mStartStallCmd = CarVCabState::kStartStallStart;

    if (isOwnVehicle) {
        veh->mWantedState             = Vehicle::kWantedNone;
        cv->mCabState.mIsPlayerDriven = 1;
        cv->mCabState.mConsumesFuel   = (gMenuControls->GetMultiplayerMode() == 0) ? 1 : 0;
        gPlayerVehicle                = veh;
        VehicleEnterNearMode(veh, playerId, &flags, 0);
    } else {
        cv->mCabState.mIsPlayerDriven = 0;
        cv->mCabState.mConsumesFuel   = 0;
        if (gPlayerRunGate != 0) {
            VehicleEnterNearMode(veh, playerId, &flags, 0);
            if (playerId.node() == gLocalPlayerId) {
                gPlayerVehicle = veh;
            }
        } else {
            VehicleLeaveNearMode(veh, playerId, &flags);
        }
    }

    cv->mGuiltTimestamp = GameTimeMs();
}

// 0x4CF540 - сохранить состояние машины в VR-реестр перед разрушением. Зовут
// ~Truck / ~PassCar / ~Tractor. Отличия от Trailer::StoreStateRecord: ветка
// "машина ничья" берёт текущую позу и имя блока как есть; ветка "машина игрока"
// не собирает запись заново, а читает её из реестра и правит тремя полями -
// позиция и комната остаются от прошлой записи. Реестры у двух обращений
// разные: GetById идёт в gTheGame, SetObjData - в игру, которой принадлежит
// задача.
void VehiclePreDestructUnregister(Vehicle* veh) {
    MovingBox* const task = veh->GetTask();

    // Без модуля сцены запись состояния не собирается вовсе.
    if (!veh->GetEmbeddedBlock()->mModule) {
        return;
    }

    VehicleWearSnapshot wear; // заполняется целиком
    veh->MakeWearSnapshot(&wear);

    if (veh->mPlayerId == gPlayersPool.end()) {
        // Слот 21 снимается первым, до позы и имени.
        const float totalWear = static_cast<float>(veh->GetTotalWear());
        const Matrix pose     = task->GetPosMatrix();
        const char* name      = task->GetBlock()->mName;

        const VehicleStateRecord rec(veh->mTechId + 1000 * veh->mCarClassSlot, veh->mVrSlot, name, &pose, veh->mPlayerId, &wear, totalWear, 0, 0);
        task->mGame->mModuleRegistry.SetObjData(task->mVrIndex,
            veh->GetEmbeddedBlock()->mModule->mModuleName,
            sizeof(rec),
            &rec);
        return;
    }

    VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(task->mVrIndex);
    if (!obj) {
        return;
    }
    SetPlayerLaneSlot(veh->mPlayerId, AI_Player::kLaneSlotNone);

    VehicleStateRecord rec = *static_cast<const VehicleStateRecord*>(obj->mPayload);

    rec.mWear      = wear;
    rec.mTotalWear = static_cast<float>(veh->GetTotalWear());
    rec.mPlayerId  = veh->mPlayerId;
    task->mGame->mModuleRegistry.SetObjData(task->mVrIndex, obj->mModule->mName, sizeof(rec), &rec);
}

// 0x4D0950 - фабрика конечного подтипа машины по классу техники.
Vehicle* CreateVehicleByTechClass(TheGame* game, Car_V* cv, PlayerId playerId) {
    // Запись игрока прошла фильтр mRole == kRoleHuman.
    int32 isTractorType1 = 0;

    if (playerId != gPlayersPool.end()) {
        PlayerData pd;
        GetPlayerData(playerId, &pd);
        if (pd.mRole == kRoleHuman) {
            isTractorType1 = 1;
            // neg/sbb/and 2 даёт только 0 либо 2.
            cv->mCabState.mHandbrakeFsm = static_cast<int16>(gSaveStatOpt0 != 0 ? CarVCabState::kHandbrakeOn : CarVCabState::kHandbrakeOff);
            if (gMenuControls->GetRecordPlayState() == kRecordOn) {
                InetMessage msg;
                int32 vrId = playerId->mVrId;
                // Тип блока - литерал kNetMsgPlayerVehicle, не gInetMsgIdBase.
                msg.AddDataBlock(kNetMsgPlayerVehicle, &vrId, 4);
                game->SendMsgToAllPlayers(&msg);
            }
        }
    }

    // Выбор подтипа по Car_V::mTechId, сравнения знаковые. Ветвей ровно три:
    // default - Truck (сюда попадают и LORRIES, и полуприцепы/прицепы/вертолёты,
    // если бы дошли до фабрики).
    Vehicle* veh;
    const int32 techId = cv->mTechId;
    if (techId >= gTechClassFirst[2] && techId < gTechClassFirst[3]) {
        veh = new Tractor(game, cv, playerId);
    } else if (techId >= gTechClassFirst[0] && techId < gTechClassFirst[1]) {
        veh = new PassCar(game, cv, playerId);
    } else {
        veh = new Truck(game, cv, playerId);
    }

    if (!veh) {
        LogError("Can not create _Vehicle");
    }

    if (isTractorType1) {
        veh->mHeadlightMode = gSaveStatOpt1;
    }
    ApplyPlayerUpgradesToVehicle(veh);
    veh->GetTask()->Activate(1);
    // Флаги встроенного блока |= SkipPointQuery.
    veh->GetEmbeddedBlock()->SetFlag(BlockFlag::SkipPointQuery);
    return veh;
}
