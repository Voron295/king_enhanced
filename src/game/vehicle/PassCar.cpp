#include "game/vehicle/PassCar.h"

#include "core/GameClock.h"
#include "core/KingRand.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/core/GameBase.h"
#include "game/economy/Ambush.h"
#include "game/economy/Service.h"
#include "game/items/ItemNode.h"
#include "game/items/MovingBox.h"
#include "game/road/Road.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/CarShowOverlay.h"
#include "game/vehicle/Pursuit.h"
#include "game/vehicle/VehicleFrame.h"
#include "game/vehicle/VehicleGuilt.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/VehicleRunTrace.h"
#include "game/vehicle/carv/Car_V.h"
#include "math/Matrix.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/MenuHost.h"

#include <type_traits>

// 0x4D11F0 - конечный конструктор легковушки
PassCar::PassCar(TheGame* game, Car_V* cv, PlayerId playerId)
    : Vehicle(game, cv, playerId, 0) {
    Vehicle::SetupMassData();

    // Два первых блока ищутся в mModel встроенного блочного подобъекта, третий - от нулевого корня
    BlockContainer* const model = static_cast<BlockContainer*>(mModel);
    mCopLightKey                = BlockContainer::FindBlockByName(model, "CopLightKey");
    mCopSirenKey                = BlockContainer::FindBlockByName(static_cast<BlockContainer*>(mModel),
        "CopSirenKey");
    mRedSpace                   = BlockContainer::FindBlockByName(nullptr, "clRedSpace");

    PlayerData playerData;
    GetPlayerData(playerId, &playerData);
    mRole = playerData.mRole;

    VehiclePostConstructRegister(this, cv, playerId);
}

// 0x4D13A0 - деструктор: та же дерегистрация, что у Truck
PassCar::~PassCar() {
    VehiclePreDestructUnregister(this);
}

// Переопределённые виртуалы PassCar: Task 5/10 и блочные 12/14

namespace {

// Выстрел по машине игрока со случайным разбросом по рысканию
void FireAtPlayer(PassCar* car, Car_V* pcv, const Matrix& pvPose, double spreadStep) {
    MovingBox* const task = car->GetTask();

    const Vector3 myPos = task->GetPosMatrix().pos;
    Vector3 dir         = (pvPose.pos - myPos).Normalized();

    const Vector3 origin = task->GetPosMatrix().pos;
    const int32 spread   = KingRand() % 100 - 50;
    dir.MultiplyOnMatrix(Matrix::RotationZ((float)(spread * spreadStep)));
    pcv->mPursuitEventTime = GameTimeMs();

    const Vector3 target = origin + dir * 300.0f;

    FireBullet(task->GetBlock(), &origin, &target, task, 0.1f);
}

// Направление дороги под машиной относительно машины игрока -> Car_V::mAiAgainstRoad
void UpdateRoadHeadingFlag(Car_V* cv, const Matrix& pvPose, PlayerId player, const Vector3& rel, double dist) {
    const Matrix pvInv = pvPose.GetInverse();
    const Vector3 t    = GetRoadTangent(GetPlayerPositionId(player));

    const Vector3 localTangent = pvInv.TransformDir(t);

    // Сравнение с 30.0 делается до скалярного произведения: при rel.y > 0 и dist <= 30 (или NaN) ответ инвертируется
    const bool invert  = rel.y > 0.0f && !(dist > 30.0);
    const int32 along  = (localTangent.Dot(rel) > 0.0f) ? 1 : 0;
    cv->mAiAgainstRoad = invert ? 1 - along : along;
}

// Общий хвост веток погони
void UpdateManeuverFlags(Car_V* cv, const Car_V* pcv, const Vector3& rel, double dist) {
    if (!(dist >= 40.0) && (!(pcv->mCurrentPlanarSpeed >= 1.0f) || (rel.y > 0.0f && dist > 20.0))) {
        cv->mAiStopFlags = (cv->mAiStopFlags | Car_V::kAiStopNearTarget) & ~Car_V::kAiStopIdle;
        return;
    }
    cv->mAiStopFlags &= ~Car_V::kAiStopIdle;
}

} // namespace

static_assert(std::is_same<decltype(Vehicle::mRadarSignal), float>::value,
    "Vehicle::mRadarSignal - float (`fstp dword [veh+51D8h]` @0x4D15CA)");

// 0x4D1410
void PassCar::OnPhysics() {
    Car_V* const cv = static_cast<Car_V*>(mCarData);
    uint32 flags    = 0;
    if (Vehicle_Run(this, &flags) == 0) {
        Suspend();
        return;
    }

    // Машина камеры разыменовывается без проверки
    Vehicle* const pv    = gViewerInstance->mAttachedVehicle;
    Car_V* const pcv     = static_cast<Car_V*>(pv->mCarData);
    int32* const stage   = &pv->mWantedState;
    pcv->mAiObeysTraffic = (mRole == kRolePolice || mRole == kRoleMafia) ? 0 : 1;

    const Matrix pvPose = pv->GetTask()->GetPosMatrix();
    const Matrix myPose = GetTask()->GetPosMatrix();
    const Vector3 rel   = pvPose.GetInverse().TransformPoint(myPose.pos);
    const double dist   = rel.Length();
    cv->mAiStopFlags &= ~Car_V::kAiStopNearTarget;

    auto policeWitnessNear = [this]() {
        const Vector3 pos = GetTask()->GetPosMatrix().pos;
        return IsPoliceWitnessNear(pos.x, pos.y, pos.z) != 0;
    };

    if (!(GetConditionFactor() > 0.3)) {
        mPursuitActive     = 0;
        cv->mAiAgainstRoad = 0;
        cv->mAiStopFlags |= Car_V::kAiStopIdle;
    } else {
        // --- штраф за превышение ---
        if (mRole == kRolePolice && (GetPlayerFlags(mPlayerId) & AI_Player::kFlagInAmbush) != 0) {
            const double limit = querySpeedLimit(mPlayerId);
            if (!(dist >= 100.0)) {
                // Сигнал антирадара растёт по мере приближения полиции
                pv->mRadarSignal = (float)(1.0 - dist * 0.01);
            }

            VehCoeff systems[19];
            for (int32 i = 0; i < 19; ++i) {
                systems[i].mId    = 0;
                systems[i].mCoeff = 1.0;
            }
            GetVehicleSystemsState(GetCurrentPlayerId(), systems);

            const double kKmhToMs = 0.2777777777777778;
            if (systems[kSystemStealthBodyPaint].mId == 0 && !(dist >= 50.0) && !(limit * kKmhToMs >= pcv->mCurrentPlanarSpeed) && *stage < 30) {
                int32 fine              = 1;
                const double limitShown = limit - 5.0;
                if (!((limitShown + 40.0) * kKmhToMs >= pcv->mCurrentPlanarSpeed)) {
                    fine = 3;
                } else if (!((limitShown + 20.0) * kKmhToMs >= pcv->mCurrentPlanarSpeed)) {
                    fine = 2;
                }
                gTicketSpeedLimit = (int32)limitShown;
                gTicketSpeed      = (int32)(pcv->mCurrentPlanarSpeed * 3.6);

                const int32 s = *stage;
                if (s == 0 || s >= 20) {
                    *stage = 1;
                } else if (s > 10) {
                    *stage = s - 10;
                }
                GetCurrentPlayerId()->mGuilt.mSpeedingFine = fine * 250.0;
            }
        }

        if (mRole == kRolePolice && *stage > 0 && *stage < 20 && !(dist >= 100.0)) {
            // --- погоня полиции ---
            mPursuitTime   = GetTask()->mGame->mGlobalRate + mPursuitTime;
            mPursuitActive = 1;

            if (*stage % 10 == 1) {
                PursuitEvent(kPursuitPoliceStop);
                pcv->mPursuitEventTime = GameTimeMs();
                ++*stage;
            }
            if (*stage % 10 == 2) {
                const double deadline = pcv->mPursuitEventTime + 30000.0;
                if (GameTimeMs() > deadline && pcv->mCurrentPlanarSpeed > 1.0f) {
                    pcv->mPursuitEventTime = GameTimeMs();
                    if (*stage < 10) {
                        PursuitEvent(kPursuitPoliceWarnShoot);
                        ++*stage;
                    } else {
                        PursuitEvent(kPursuitPoliceStop);
                    }
                }
            }
            if (*stage % 10 == 3) {
                const double deadline = pcv->mPursuitEventTime + 20000.0;
                if (GameTimeMs() > deadline && pcv->mCurrentPlanarSpeed > 1.0f) {
                    ++*stage;
                    pcv->mPursuitEventTime = GameTimeMs();
                }
            }
            if (*stage % 10 == 4 && pcv->mCurrentPlanarSpeed > 1.0f) {
                const double deadline = pcv->mPursuitEventTime + 150.0;
                if (GameTimeMs() > deadline) {
                    FireAtPlayer(this, pcv, pvPose, 0.001);
                }
            }
            if (!(dist >= 40.0) && !(cv->mCurrentPlanarSpeed >= 1.0f) && !(pcv->mCurrentPlanarSpeed >= 1.0f)) {
                PursuitEvent(kPursuitArrest);
                *stage = 0;
            }

            // Игрок впереди ближе 30 м - засада отпускает его.
            if ((GetPlayerFlags(mPlayerId) & AI_Player::kFlagInAmbush) != 0) {
                const Matrix myInv  = GetTask()->GetPosMatrix().GetInverse();
                const Vector3 local = myInv.TransformPoint(pvPose.pos);
                if (local.y > 0.0f && !(local.Length() >= 30.0)) {
                    releaseAmbushPlayer(mPlayerId);
                }
            }

            UpdateRoadHeadingFlag(cv, pvPose, mPlayerId, rel, dist);
            UpdateManeuverFlags(cv, pcv, rel, dist);
        } else if (mRole == kRoleMafia && !(dist >= 100.0) && *stage >= 20 && *stage < 30 && !policeWitnessNear()) {
            // --- погоня мафии ---
            // Режим 1 недостижим: mMafiaDebt > 100 влечёт mMafiaDebt > 0.
            int32 mode = 0;
            if (GetCurrentPlayerId()->mGuilt.mMafiaDebt.mAmount > 100.0) {
                mode = 1;
            }
            const AI_Player& me = *GetCurrentPlayerId();
            if (me.mGuilt.mMafiaDebt.mAmount > 0.0 || me.mGuilt.mHasMafiaCargo != 0) {
                mode = 2;
            }

            if (mode == 1) {
                const double deadline = pcv->mPursuitEventTime + 150.0;
                if (GameTimeMs() > deadline) {
                    FireAtPlayer(this, pcv, pvPose, 0.0031415926);
                }
            } else if (mode == 2) {
                if (*stage % 10 == 1) {
                    PursuitEvent(kPursuitMafiaTalk);
                    pcv->mPursuitEventTime = GameTimeMs();
                    ++*stage;
                }
                if (*stage % 10 == 2) {
                    const double deadline = pcv->mPursuitEventTime + 20000.0;
                    if (GameTimeMs() > deadline && pcv->mCurrentPlanarSpeed > 1.0f) {
                        pcv->mPursuitEventTime = GameTimeMs();
                        ++*stage;
                    }
                }
                if (*stage % 10 == 3 && pcv->mCurrentPlanarSpeed > 1.0f) {
                    const double deadline = pcv->mPursuitEventTime + 150.0;
                    if (GameTimeMs() > deadline) {
                        FireAtPlayer(this, pcv, pvPose, 0.0031415926);
                    }
                }
                if (!(dist >= 40.0) && !(cv->mCurrentPlanarSpeed >= 1.0f) && !(pcv->mCurrentPlanarSpeed >= 1.0f)) {
                    PursuitEvent(kPursuitMafiaAttack);
                    *stage = 0;
                }
            }

            // Игрок впереди ближе 30 м - засада отпускает его.
            if ((GetPlayerFlags(mPlayerId) & AI_Player::kFlagInAmbush) != 0) {
                const Matrix myInv  = GetTask()->GetPosMatrix().GetInverse();
                const Vector3 local = myInv.TransformPoint(pvPose.pos);
                if (local.y > 0.0f && !(local.Length() >= 30.0)) {
                    releaseAmbushPlayer(mPlayerId);
                }
            }

            if (mode != 0) {
                UpdateRoadHeadingFlag(cv, pvPose, mPlayerId, rel, dist);
                UpdateManeuverFlags(cv, pcv, rel, dist);
            } else {
                cv->mAiStopFlags &= ~Car_V::kAiStopIdle;
            }
        } else {
            cv->mAiAgainstRoad = 0;
            mPursuitActive     = 0;
            cv->mAiStopFlags &= ~Car_V::kAiStopIdle;
        }
    }

    RunTrace("_Vehicle::run car\n");
    Vehicle::OnPhysics();
    RunTrace("_Vehicle::run end\n");
    VehicleUpdateGuiltAndPosition(this, &flags);
}

// 0x4D0F70 - слот 10, общее тело Truck/PassCar/Tractor. В сетевом "tball", в реплее и у водителя с mRole == 1
// привязка идёт штатным ItemNode::AttachToContainer (реестр модулей), иначе блок машины вписывается
// в блок-приёмник a1 (BlockBase::PushBlock). Вызов базы квалифицирован, иначе вернулся бы сюда.
// На последней ветке a1 разыменовывается без проверки на null
void PassCar::AttachToContainer(void* a1, const char* moduleName) {
    if (gMenuControls->GetMultiplayerMode() != 0 && gMenuHost->GetRaceType() == MenuHost::kRaceTBall) {
        ItemNode::AttachToContainer(a1, moduleName);
        return;
    }

    PlayerData playerData;
    GetPlayerData(mPlayerId, &playerData);

    if (gMenuControls->GetRecordPlayState() > kRecordOn || playerData.mRole == kRoleHuman) {
        ItemNode::AttachToContainer(a1, moduleName);
        return;
    }

    static_cast<BlockBase*>(a1)->PushBlock(static_cast<BlockAnmObj*>(this));
}

// 0x4D11C0 - слот 12, общее тело Truck/PassCar/Tractor
int PassCar::Render(int renderFlags, Renderer* renderer) {
    DrawCarShowOverlay(this, renderer);
    return Vehicle::Render(renderFlags, renderer);
}
// 0x4D25A0 - слот 14: у полиции mIsSirenOn = mPursuitActive, затем Vehicle::PreRender. Вызов базы квалифицирован,
// иначе вернулся бы сюда
int PassCar::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (mRole == kRolePolice) {
        mIsSirenOn = mPursuitActive;
    }
    return Vehicle::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer);
}
