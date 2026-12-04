#include "game/vehicle/VehicleFrame.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/economy/Service.h"
#include "game/effects/AEffects.h"
#include "game/effects/WeldingSparkles.h"
#include "game/road/Road.h"
#include "game/tasks/TaskTrfLights.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/PassCar.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleFire.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleGuilt.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/copter/VehicleCopterData.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/wear/VehicleWearRecord.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/CollisionQuery.h"
#include "math/EngineAxes.h"
#include "math/dVector3.h"
#include "net/InetMessage.h"
#include "net/NetSession.h"

#include <cmath>
#include <cstdio>
#include <cstring>

// 0x4CFD50 - маршрут игрока (mHops) не пуст; Run пишет варнинг при пустом (потеря траектории)
int PlayerTrajectorySlotsDiffer(PlayerId playerId) {
    return !playerId->mHops.empty();
}

// 0x4CE450 - callback VisitShapesAtPoint из Vehicle_Run: 0xCC0 - зона сноса, 0x10 -
// снос ниже высоты mValues[0] (на 1 ниже при установленной системе 18), 29 -
// стоп-линия светофора: в слот 0 mParamSlots кладётся {29, mPassAllowed, 1,
// {расстояние со знаком до плоскости mValues[0..3]}}, прежний узел слота 0 уезжает в слот 1
static int VehicleShapeCallback(ShapeParams* params, void* arg) {
    Vehicle* const veh = static_cast<Vehicle*>(arg);
    if (params->mFlags == 0xCC0) {
        MarkPlayerForRemoval(veh->mPlayerId);
    } else if (params->mFlags == 0x10) {
        float limit = FloatFromBits(params->mValues[0]);
        VehCoeff systems[19];
        for (int32 i = 0; i < 19; ++i) {
            systems[i].mId    = 0;
            systems[i].mCoeff = 1.0;
        }
        GetVehicleSystemsState(GetCurrentPlayerId(), systems);
        if (systems[kSystemAirFilterSnorkel].mId != 0) {
            limit -= 1.0f;
        }
        // NaN тоже сносит
        if (!(veh->GetTaskPosMatrix().pos.z >= limit)) {
            MarkPlayerForRemoval(veh->mPlayerId);
        }
    } else if (params->mFlags == 29) {
        if (!gTaskTrafficLights) {
            return 0;
        }
        PlayerData pd;
        GetPlayerData(veh->mPlayerId, &pd);
        // Тип 5 - полицейская легковушка: в погоне светофор не действует
        if (pd.mRole == kRolePolice && static_cast<PassCar*>(veh)->mPursuitActive != 0) {
            return 0;
        }

        const int32 code  = params->mParam;
        int32 passAllowed = (code % 10 != 0) ? (gTaskTrafficLights->mLightsState ^ 1) : gTaskTrafficLights->mLightsState;
        switch (code / 10) {
            case 1:
            case 3:
                passAllowed ^= 1;
                break;
            case 4:
                passAllowed = 1;
                break;
        }

        int32* const data = new int32[1];
        float dist        = 100.0f;
        if (params->mValues) {
            const int32* plane = params->mValues;
            const Vector3 n {FloatFromBits(plane[0]), FloatFromBits(plane[1]), FloatFromBits(plane[2])};
            const Matrix pose = veh->GetTaskPosMatrix();
            dist              = pose.pos.Dot(n) + FloatFromBits(plane[3]);
            // NaN уводит в отрицательную ветку
            const Vector3 dir = pose.TransformDir(gWorldFront);
            if (!(dist >= 0.0f) || !(dir.Dot(n) > 0.0f)) {
                dist = -std::fabs(dist);
            } else {
                dist = std::fabs(dist);
            }
        }
        std::memcpy(&data[0], &dist, sizeof(dist));

        const VehicleParamNode node = {params->mFlags, passAllowed, 1, data};
        veh->mParamSlots.Set(veh->mParamSlots.Get(0), 1);
        veh->mParamSlots.Set(&node, 0);
        delete[] data;
    }
    return 0;
}

// 0x4CF760 - per-frame логика машины, не прикреплённой к камере
int Vehicle_Run(Vehicle* veh, uint32* flags) {
    const PlayerId playerId = veh->mPlayerId;

    // Синхронизация флагов игрока
    if (playerId != gPlayersPool.end()) {
        *flags = GetPlayerFlags(playerId);
    }
    // Машину, прикреплённую к камере, ведёт Viewer - сразу выход
    if (gViewerInstance->mAttachedVehicle == veh) {
        return 1;
    }

    // Потеря траектории - только для машин с игроком и без флага 4
    if (playerId != gPlayersPool.end() && (*flags & AI_Player::kFlagHeld) == 0 && !PlayerTrajectorySlotsDiffer(playerId)) {
        WriteDebugWarning("car/truck lost trajectory", gTheGame->mTaskManager.mTickCount);
    }

    // День/ночь по времени суток задачи погоды: ночь - > 22 или < 6, если у игрока
    // не взведён флаг 4
    double dayTime = gTaskWeather->mDayTime;
    int night      = Vehicle::kHeadlightsOff;
    if (dayTime > 22.0 || dayTime < 6.0) {
        if ((GetPlayerFlags(playerId) & AI_Player::kFlagHeld) == 0) {
            night = Vehicle::kHeadlightsLow;
        }
    }
    veh->mHeadlightMode = night;

    // Поза машины и проекция локального офсета mSupportPoint; результат блока
    // дальше не читается
    Matrix poseTmp = veh->GetTaskPosMatrix();
    Matrix poseM   = poseTmp;
    poseM.pos += poseM.TransformDir(veh->mSupportPoint);

    // Близость к игроку: вход и выход из ближнего режима (детальной коллизии)
    if (*flags & AI_Player::kFlagVrDriven) {
        if (IsVehicleNearPlayer(veh)) {
            VehicleLeaveNearMode(veh, playerId, flags);
        }
    } else if (IsVehicleVeryNearPlayer(veh)) {
        VehicleEnterNearMode(veh, playerId, flags, 1);
    }

    // Вызывающие - OnPhysics у Truck/PassCar/Tractor: прицепа здесь быть не может
    Car_V* carData           = static_cast<Car_V*>(veh->mCarData);
    carData->mAiObeysTraffic = ((*flags & AI_Player::kFlagCompetitor) == 0);

    // Теневая матрица вдоль дороги - только без флага 1 (не рядом с игроком)
    if ((*flags & AI_Player::kFlagVrDriven) == 0) {
        PositionId pos = GetPlayerPositionId(playerId);

        LocalRoadParameters rp;
        GetRoadParameters(pos, &rp);

        // Индекс вдоль дороги; попутно пишет carData->mShadowStep
        int roadIdx = carData->CalcShadowStep(rp.mRoadWidth * 0.5);

        // Матрица ориентации дороги по позиции
        Matrix roadM = GetOrientationSmoothed(playerId, pos);
        Matrix inv   = roadM.GetInverse();

        // x-строка обратной матрицы на прошлую позицию машины (mInPose.pos)
        double prevX = inv.TransformPoint(veh->mInPose.pos).x;

        // decay = 0.2^(10 * rate); 0.2 - float 0.2f, расширенный до double
        double decay = std::exp2(std::log(0.20000000298023224) * gTheGame->mGlobalRate * 10.0 * 1.4426950408889634);
        // S = дорожная часть * (1 - decay) + прошлая координата * decay
        double roadPart    = ((double)roadIdx + 0.5) * carData->mShadowStep;
        double s           = roadPart * (1.0 - decay) + prevX * decay;
        const Vector3 sPos = (dVector3(gWorldRight) * s).ToVector3();

        veh->mInPose = Matrix::Translation(sPos.x, sPos.y, sPos.z) * roadM;

        veh->mInVelocity        = GetRoadTangent(pos).Normalized() * 18.0f;
        veh->mInAngularVelocity = gZeroVector;

        SetPlayerLaneSlot(playerId, roadIdx);
    }

    // Регистрация позиции машины в дереве блоков комнаты
    {
        const Matrix poseTmp2 = veh->GetTaskPosMatrix();
        Vector3 taskPos       = poseTmp2.pos;
        BlockBase* root       = veh->GetEmbeddedBlock()->GetRoot();
        VisitShapesAtPoint(root, taskPos.x, taskPos.y, taskPos.z, VehicleShapeCallback, veh);
    }

    // field_40B0: -1.0 либо положительный float-параметр узла-объекта 5570
    // (type-tag 0x1D) при пустом втором слоте пары; узел после чтения удаляется
    carData->mAiStopDistance = -1.0;
    if (!veh->mParamSlots.Get(1)) {
        VehicleParamNode* node = veh->mParamSlots.Get(0);
        if (node && node->mTypeTag == 29) {
            float value = FloatFromBits(node->mData[0]);
            if (value > 0.0 && node->mPassAllowed == 0) {
                carData->mAiStopDistance = value;
            }
            veh->mParamSlots.Set(nullptr, 0);
        }
    }

    // Хвост без флага 1: PlayerId+0x3D0/3D8 = признак и значение field_40B0.
    if ((*flags & AI_Player::kFlagVrDriven) == 0) {
        double d = carData->mAiStopDistance;
        int nonPositive;
        if (d > 0.0) {
            nonPositive = 0;
        } else {
            nonPositive = 1; // включая NaN
        }
        SetPlayerStopDistance(playerId, nonPositive, d);
    }
    return 1;
}

// Угол колеса в сетевом пакете грубый (10 бит на четверть оборота) и стоит на
// месте, пока станция-владелец не считает колёса; на экране колёса крутит
// скорость самой машины
void Vehicle::SpinSlaveWheels() {
    MovingBox* const box = GetTask();
    const float radius   = gTechData[mTechId].mWheelRadius;
    if (!(radius > 0.01f)) {
        return;
    }
    const double forwardSpeed = box->mVelocity.Dot(box->mPosMatrixA.front);
    mSlaveWheelSpin           = static_cast<float>(WrapAnglePi(static_cast<float>(mSlaveWheelSpin - forwardSpeed * GetClampedFrameDt() / radius)));
    for (int32 i = 0; i < mNetVehIn.mWheelCount && i < 8; ++i) {
        // Сдвоенные колёса повёрнуты относительно основных, как у отправителя
        float angle = mSlaveWheelSpin;
        if (i >= mNumWheels) {
            angle += i - 2 < mNumWheels ? 0.9424778f : -0.9424778f;
        }
        mNetVehIn.mWheelSpinAngle[i] = angle;
    }
}

void Vehicle::RunFromNetState() {
    MovingBox* const box = GetTask();
    box->mStepPhase      = MovingItem::kStepRunning;
    NetVehIn& net        = mNetVehIn;
    net.Get();
    if (gNetSession.mIsOn) {
        SpinSlaveWheels();
    }
    box->SetViewerAttachedFlag(net.mFlags & NetVehIn::kFlagFullPacket);
    mDashThrottle           = net.mThrottle;
    mTirePunctureEvent      = net.mTirePunctureEvent;
    mIsAutoGearbox          = net.mIsAutoGearbox;
    mIsParkingBrakeOn       = net.mIsParkingBrakeOn;
    mDashSteer              = static_cast<float>(static_cast<double>(net.mSteerByte) / gSteerLimit * 0.007874015748031496);
    mDashSpeed              = net.mSpeed;
    mDashFuel               = net.mFuelFraction;
    mDashRpm                = net.mEngineRpm;
    mDashTachRpm            = net.mEngineRpm;
    mBreakdownEvent         = net.mBreakdownEvent;
    mDashOdometer           = net.mOdometer;
    mDashTotalWear          = net.mTotalWear;
    mDashEngineState        = net.mEngineState;
    mDashGear               = net.mGearIndex;
    mDashGearboxDamageLevel = net.mGearboxDamageLevel;
    mDashSkidIntensity      = net.mSkidIntensity;
    mDashSkidPitch          = net.mSkidPitch;
    const uint32 flags      = static_cast<uint32>(net.mFlags);
    mIsShiftingGear         = flags & NetVehIn::kFlagGearShift;
    mIsMarkerLightsOn       = (flags & NetVehIn::kFlagNight) != 0 ? 1 : 0;
    mHeadlightMode          = ((flags & NetVehIn::kFlagHighBeam) != 0 ? kHeadlightsHigh : kHeadlightsOff) + ((flags & NetVehIn::kFlagLowBeam) != 0 ? kHeadlightsLow : kHeadlightsOff);
    mIsBraking              = (flags & NetVehIn::kFlagBrakeLight) != 0 ? 1 : 0;
    mIsReverseLightOn       = (flags & NetVehIn::kFlagReverseLight) != 0 ? 1 : 0;
    mHasTrailerCoupled      = (flags & NetVehIn::kFlagHasTrailerCoupled) != 0 ? 1 : 0;
    EmitParticles();
    box->SlaveRun();
    box->mStepPhase = MovingItem::kStepIdle;
}

namespace {

// 0x54D7C0 - callback зон VisitShapesAtPoint: параметры зоны в слот 18 машины
int VehicleShapeZoneCallback(ShapeParams* params, void* arg) {
    return static_cast<Vehicle*>(arg)->OnShapeZone(params);
}

// Отрезок между седловыми точками from -> to свободен: sweep'ы радиусами бокса
// mBoxHalfLenB и mBoxHalfBase ничего не задели.
int32 IsSaddleSegmentClear(Vehicle* veh, const Vector3& from, const Vector3& to, ColPoint& probe) {
    MovingBox* const box = veh->GetTask();
    const Vector3 start  = box->mPosMatrixA.TransformPoint(from);
    const Vector3 end    = box->mPosMatrixA.TransformPoint(to);
    BlockBase* room      = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(box->mBlockA), &box->mPosMatrixA.pos, &end);
    if (!room) {
        room = box->mBlockA;
    }
    return !(ProbeSphereSweep(box, room, &start, &end, &probe, box->mBoxHalfLenB) & kColHit) && !(ProbeSphereSweep(box, room, &start, &end, &probe, box->mBoxHalfBase) & kColHit);
}

} // namespace

int32 Vehicle::UpdateEnvStatusFlags(int32* outFlags) {
    MovingBox* const box = GetTask();
    if ((gVehicleEnvFlags & kVehicleEnvProcessing) == 0) {
        // Для полуприцепа, которого ведёт тягач, это пробуждение чужой задачи
        box->Resume();
        return 0;
    }
    if (box->mIsGuest != 0) {
        RunFromNetState();
        return 0;
    }
    box->mStepPhase = MovingItem::kStepRunning;
    box->SavePrevState();
    box->CheckBoxModes();
    *outFlags               = 0;
    mIsOnRoad               = 1;
    box->mForceColPointWalk = 0;
    mInLateralLimitZone     = 0;
    mInNoSharpZone          = 0;
    if (mCarData) {
        mCarData->mCabState.mPuddleCount = 0;
    }
    const Vector3& pos = box->mPosMatrixA.pos;
    VisitShapesAtPoint(box->mBlockA, pos.x, pos.y, pos.z, VehicleShapeZoneCallback, this);
    if (mInLateralLimitZone) {
        *outFlags |= MovingItem::kStepLateralLimit;
    }
    if (((gVehicleEnvFlags & kVehicleEnvForceBall) && box->mBoxCollisionDetail == MovingBox::kBoxDetailBox) || mCopter) {
        box->mBoxCollisionDetail = MovingBox::kBoxDetailBall;
    }
    if (mFeatureFlags & kFeatureFire) {
        UpdateVehicleFire(this);
    }
    box->MakeNewPos();

    if (box->mBoxCollisionDetail == MovingBox::kBoxDetailBall) {
        // Какая седловая точка ведущая - по знаку продольной скорости
        const float forwardSpeed = box->mPosMatrixInv.TransformDir(box->mVelocity).y;
        ColPoint probe;
        // NaN - стоит на месте
        const int32 moving    = std::fabs(forwardSpeed) > 0.01 ? 1 : 0;
        const int32 direction = moving * (forwardSpeed > 0.0f ? 1 : -1);
        if (mLeadSaddleSign == kLeadSaddleFront && direction == -1 && IsSaddleSegmentClear(this, mSaddlePoints[0], mSaddlePoints[1], probe)) {
            mLeadSaddleSign        = kLeadSaddleRear;
            box->mSaddlePointLocal = mSaddlePoints[1];
        }
        if (mLeadSaddleSign == kLeadSaddleRear && direction == 1 && IsSaddleSegmentClear(this, mSaddlePoints[1], mSaddlePoints[0], probe)) {
            mLeadSaddleSign        = kLeadSaddleFront;
            box->mSaddlePointLocal = mSaddlePoints[0];
        }
        if (mInNoSharpZone) {
            *outFlags |= MovingItem::kStepNoSharp;
        }
    } else {
        // Луч основания не нужен, если скорость угла в плоскости XY уводит его от бокса
        const Vector3 localVelocity = box->mPosMatrixInv.TransformDir(box->mVelocity);
        for (int32 i = 0; i < 4; ++i) {
            const Vector3& corner = box->mObstacleRayCorners[i];
            const Vector3 spin    = box->mAngularVelocity.Cross(corner);
            const float pointX    = spin.x + localVelocity.x;
            const float pointY    = spin.y + localVelocity.y;
            int32& flag           = box->mRayCornerFlags[i];
            flag                  = 1;
            if (pointX >= 0.0f) {
                if (pointY >= 0.0f && !(corner.x > 0.0f) && !(corner.y > 0.0f)) {
                    flag = 0;
                }
                if (!(pointY > 0.0f) && !(corner.x > 0.0f) && corner.y >= 0.0f) {
                    flag = 0;
                }
            }
            if (!(pointX > 0.0f)) {
                if (pointY >= 0.0f && corner.x >= 0.0f && !(corner.y > 0.0f)) {
                    flag = 0;
                }
                if (!(pointY > 0.0f) && corner.x >= 0.0f && corner.y >= 0.0f) {
                    flag = 0;
                }
            }
        }
    }

    *outFlags |= (mCarData && !mCarData->mSaddleOverload) ? MovingItem::kStepNoRoughHit : 0;

    if (mIsOnRoad && mPlayerId != gPlayersPool.end()) {
        BlockBase* roadRoom = nullptr;
        PositionId roadPos;
        FindRoadRoomBlock(box->mBlockA->mName, &box->mPosMatrixA.pos, &roadRoom, &roadPos, 0);
        if (!roadRoom) {
            mIsOnRoad = 0;
        } else {
            roadPos = GetRightDirectionPlayer(mPlayerId, roadPos);
            LocalRoadParameters rp;
            GetRoadParameters(roadPos, &rp);
            box->mRoadHalfWidth  = static_cast<float>(rp.mRoadWidth * 0.5);
            box->mRoadPoint      = GetCoordinatesByPosId(roadPos);
            box->mRoadDir        = GetRoadTangent(roadPos).Normalized();
            box->mIsRoadTwoWay   = IsOneWayRoad(roadPos) ? 0 : 1;
            box->mRoadSideNormal = box->mRoadDir.Cross(gWorldUp);
        }
    }
    if (!(gVehicleEnvFlags & kVehicleEnvIgnoreRoad) && mIsOnRoad) {
        *outFlags |= MovingItem::kStepOnRoad;
    }
    box->mHadContact = box->mContactFlags;
    box->mContactFlags &= ~(MovingItem::kContactHit | MovingItem::kContactAnchor);
    if (mCopter) {
        *outFlags |= MovingItem::kStepCopter;
    }
    return 1;
}

// 0x5461F0 - разослать уровни повреждения 17 зон и общий износ (пакет 11, 29 байт);
// общий износ попутно кладётся в NetVehIn::mTotalWear
void Vehicle::SendDamageState() {
#pragma pack(push, 1)
    struct DamagePacket {
        int32 mNetId;
        int32 mKind;
        uint8 mLevels[17];
        float mTotalWear;
    } packet;
#pragma pack(pop)
    packet.mNetId = GetTask()->mNetMessageId;
    packet.mKind  = kItemMsgVehicleWear;
    for (int32 i = 0; i < 17; ++i) {
        packet.mLevels[i] = static_cast<uint8>(mDamageLevels[i]);
    }
    const float totalWear = static_cast<float>(Vehicle::GetTotalWear());
    mNetVehIn.mTotalWear  = totalWear;
    packet.mTotalWear     = totalWear;
    InetMessage msg;
    msg.AddDataBlock(gInetMsgIdBase, &packet, static_cast<int32>(sizeof(packet)));
    gViewProvider->SendMsgToAllPlayers(&msg);
}

// 0x546310 - разослать 11 событий удара (пакет 7): флаг, точка, сила.
// Только у машины, чьё состояние считается локально.
void Vehicle::SendImpactEvents() {
    MovingBox* const box = GetTask();
    if (!box->mIsViewerAttached || box->mIsGuest) {
        return;
    }
#pragma pack(push, 1)
    struct ImpactRecord {
        uint8 mActive;
        Vector3 mPoint;
        float mStrength;
    };
    struct ImpactPacket {
        int32 mNetId;
        int32 mKind;
        ImpactRecord mEvents[11];
    } packet;
#pragma pack(pop)
    // Кольцо живёт один кадр, а рассылка идёт реже: событие ждёт своего шага,
    // из нескольких событий одного слота уходит сильнейшее
    for (int32 i = 0; i < kImpactSlotCount; ++i) {
        const bool stronger = mImpactEventActive[i] && (!mPendingImpactActive[i] || mImpactEventStrengths[i] >= mPendingImpactStrength[i]);
        if (stronger || !mPendingImpactActive[i]) {
            mPendingImpactPoint[i]    = mImpactEventPoints[i];
            mPendingImpactStrength[i] = mImpactEventStrengths[i];
        }
        if (mImpactEventActive[i]) {
            mPendingImpactActive[i] = 1;
        }
    }
    if (!gViewProvider->IsNetSendDue()) {
        return;
    }
    packet.mNetId = box->mNetMessageId;
    packet.mKind  = kItemMsgVehicleImpacts;
    for (int32 i = 0; i < kImpactSlotCount; ++i) {
        packet.mEvents[i].mActive   = mPendingImpactActive[i];
        packet.mEvents[i].mPoint    = mPendingImpactPoint[i];
        packet.mEvents[i].mStrength = mPendingImpactStrength[i];
        mPendingImpactActive[i]     = 0;
    }
    InetMessage msg;
    msg.AddDataBlock(gInetMsgIdBase, &packet, static_cast<int32>(sizeof(packet)));
    gViewProvider->SendMsgToAllPlayers(&msg);
}

// 0x555370 - уровень повреждения зоны 0 по зонам 1..3; изменение уровней зон или
// хвоста mDamageLevels рассылается, и пакет уходит дважды
void Vehicle::UpdateDamageLevel() {
    if (!(mFeatureFlags & kFeatureWear)) {
        return;
    }
    VehicleWearRecord* const records = GetTask()->mWearRecords;
    const int32 zone2                = records[kWearZoneFrontRight].mValue;
    const int32 zone3                = records[kWearZoneFrontLeft].mValue;
    int32 level;
    if (zone2 >= 2 && zone3 >= 2) {
        level = 4;
    } else if (zone2 >= 1 && zone3 >= 1) {
        level = 3;
    } else if (zone2 >= 1 && records[kWearZoneMain].mValue < 3) {
        level = 2;
    } else if (zone3 >= 1 && records[kWearZoneMain].mValue < 3) {
        level = 1;
    } else {
        level = records[kWearZoneFrontCenter].mValue > 0 ? 3 : 0;
    }
    records[kWearZoneMain].SetLevel(level);

    for (int32 i = 0; i < 9; ++i) {
        if (mDamageLevels[i] != GetTask()->mWearRecords[i].mValue) {
            mIsDamageStateDirty = 1;
            break;
        }
    }
    for (int32 i = 0; i < 8; ++i) {
        if (mDamageLevels[9 + i] != mDamageLevels[17 + i]) {
            mIsDamageStateDirty = 1;
            break;
        }
    }
    if (mIsDamageStateDirty) {
        SendDamageState();
    }
    for (int32 i = 0; i < 9; ++i) {
        mDamageLevels[i] = GetTask()->mWearRecords[i].mValue;
    }
    for (int32 i = 0; i < 8; ++i) {
        mDamageLevels[9 + i] = mDamageLevels[17 + i];
    }
    if (mIsDamageStateDirty) {
        mIsDamageStateDirty = 0;
        SendDamageState();
    }
}

// 0x54CB20 - проба "hit_flags_object" отрезком от прошлой седловой точки
// к текущей (плюс шаг по курсу движения): попадание в флажок K_HFLAG_NNN включает
// его, а K_FLAG_NNN поворачивается по стороне удара.
void Vehicle::UpdateHitFlags() {
    BlockBase* const root = mHitFlagsRoot;
    if (!root) {
        return;
    }
    MovingBox* const box = GetTask();
    ColPoint probe;
    probe.mMatrix       = kIdentityMatrix;
    probe.mSegStart     = box->mPrevPosMatrix.TransformPoint(box->mSaddlePointLocal);
    const Vector3 front = box->mPosMatrixA.TransformDir(gWorldFront);
    probe.mSegEnd += box->mPosMatrixA.TransformPoint(box->mSaddlePointLocal);
    const Vector3 moved = box->mPosMatrixA.pos - box->mPrevPosMatrix.pos;
    // NaN - шаг назад
    if (moved.Dot(front) > 0.0f) {
        probe.mSegEnd += front;
    } else {
        probe.mSegEnd -= front;
    }
    probe.mRadius         = box->mBoxHalfLenB;
    probe.mHitOwner       = nullptr;
    probe.mHitShapeParams = nullptr;
    const int result      = root->ProcessColPoint(kColQueryInProxy | kColQuerySweep | kColQueryGeometry, probe);
    TransformHitToQuerySpace(probe);
    const ShapeParams* const flag = probe.mHitShapeParams;
    if (!(result & kColHit) || !flag || (mVehinMode == kVehinCarV && flag->mFlags != 0x4D)) {
        return;
    }
    char hitName[32];
    char flagName[32];
    sprintf(hitName, "K_HFLAG_%03d", flag->mParam);
    sprintf(flagName, "K_FLAG_%03d", probe.mHitShapeParams->mParam);
    BlockBase* const hitBlock  = BlockContainer::FindBlockByName(nullptr, hitName);
    BlockBase* const flagBlock = BlockContainer::FindBlockByName(nullptr, flagName);
    if (!hitBlock) {
        return;
    }
    SetCaseSwitch(hitBlock, 1);
    if (!flagBlock) {
        return;
    }
    const Vector3 side = -probe.mHitNormal;
    // NaN не поворачивает
    if (side.DotD(gWorldFront) > 0.707) {
        SetCaseSwitch(flagBlock, 1);
    } else if (side.DotD(gWorldRight) > 0.707) {
        SetCaseSwitch(flagBlock, 2);
    } else if (side.DotD(-gWorldFront) > 0.707) {
        SetCaseSwitch(flagBlock, 3);
    } else if (side.DotD(-gWorldRight) > 0.707) {
        SetCaseSwitch(flagBlock, 4);
    }
}

namespace {

// Записать событие slot кольца ударов
void SetImpactEvent(Vehicle* veh, int32 slot, const Vector3& point, float strength) {
    veh->mImpactEventStrengths[slot] = strength;
    veh->mImpactEventPoints[slot]    = point;
    veh->mImpactEventActive[slot]    = 1;
}

} // namespace

// 0x54D040 - события кольца ударов за кадр детальной машины: удар
// (спереди, сбоку, сзади, скольжение), нагрузка колёс, удар о знак или столб.
void Vehicle::CollectImpactEvents() {
    CarVBase* const car = mCarData;
    if (!car || car->mCurrentIsPlayerDriven != 1) {
        return;
    }
    MovingBox* const box = GetTask();
    int32 changed        = 0;
    if (box->mContactFlags) {
        changed                    = 1;
        const Vector3 prevAngular  = box->mPrevPosMatrixInv.TransformDir(box->mPrevAngularMomentum) / box->mInertia;
        const Vector3 velocityJump = box->mVelocity - box->mPrevVelocity;
        const Vector3 spinJump     = box->mAngularVelocity - prevAngular;
        const float jump           = static_cast<float>(velocityJump.Length());
        const float impact         = static_cast<float>((spinJump.Length() * 5.0f + jump) * 0.1f);
        double strength;
        if (MovingItem::ValidateRegistryPtr(static_cast<MovingItem*>(box->mLastContact.mHitOwner))) {
            strength = impact;
            // NaN тоже смягчается
            if (!(strength >= 1.0f)) {
                strength = std::sqrt(std::sqrt(strength + strength));
            }
        } else {
            strength = impact - 0.01;
        }
        // Слабый удар и NaN кадр не пишут
        if (!(strength >= 0.05)) {
            return;
        }
        const Vector3 point = box->mPosMatrixInv.TransformPoint(box->mLastContact.mHitPoint);
        const Vector3 pointVelocity =
            box->mPosMatrixA.TransformDir(box->mAngularVelocity.Cross(point) + box->mVelocity);
        if (strength > 1.0) {
            strength = 1.0f;
        }
        // Скольжение вдоль опоры
        if (box->mSpeed * 0.2 > std::fabs(box->mLastContact.mHitNormal.Dot(pointVelocity))) {
            mImpactEventActive[kImpactScrape]    = 1;
            mImpactEventStrengths[kImpactScrape] = 1.0f;
            mImpactEventPoints[kImpactScrape]    = box->mLastContact.mHitPoint;
        }
        const float across = std::fabs(point.x);
        if (point.y > across && !(jump >= 5.0f)) {
            SetImpactEvent(this, kImpactFront, box->mLastContact.mHitPoint, static_cast<float>(strength));
        } else if (-across > point.y) {
            SetImpactEvent(this, kImpactRear, box->mLastContact.mHitPoint, static_cast<float>(strength));
        } else {
            SetImpactEvent(this, kImpactSide, box->mLastContact.mHitPoint, static_cast<float>(strength));
        }
    }

    if (car && !car->mSaddleOverload) {
        changed            = 1;
        int32 loaded       = 0;
        double load        = 0.0f;
        const double scale = box->mMass * 10.0f;
        for (int32 i = 0; i < mNumWheels; ++i) {
            const int32 impulse = car->mWheelImpulseLog[i];
            if (impulse > 0) {
                loaded = 1;
            }
            load += impulse / scale;
        }
        if (loaded) {
            if (load > 1.0f) {
                load = 1.0f;
            }
            SetImpactEvent(this, kImpactSuspension, box->mPosMatrixA.pos, static_cast<float>(load));
        }
    }

    const int32 anchor = box->mAnchorHitType;
    if (anchor == MovingItem::kAnchorSign || anchor == MovingItem::kAnchorTrafficLight || anchor == MovingItem::kAnchorRadar || anchor == MovingItem::kAnchorLamp) {
        const int32 slot = (anchor == MovingItem::kAnchorRadar || anchor == MovingItem::kAnchorLamp) ? kImpactIronPillar : kImpactSign;
        SetImpactEvent(this, slot, box->mLastContact.mHitPoint, box->mAnchorDamage > 1.0f ? 1.0f : box->mAnchorDamage);
        SendImpactEvents();
    } else if (changed) {
        SendImpactEvents();
    }
}

// 0x554600 - откат позы и скоростей на прошлый кадр
void Vehicle::ReturnToLastPose() {
    MovingBox* const box = GetTask();
    box->MovingItem::SetPoseSafe(box->mPrevBlock, &box->mPrevPosMatrix);
    box->MovingItem::SetV(&box->mPrevVelocity, "_Vehicle::returnToLast");
    box->MovingItem::SetWMP(&box->mPrevAngularMomentum, nullptr);
    if (VehicleCopterData* const copter = static_cast<VehicleCopterData*>(mCopter)) {
        copter->SetPose(box->mPrevBlock, &box->mPrevPosMatrix);
    }
    if (CarVBase* const car = mCarData) {
        if (mVehinMode == kVehinCarV) {
            car->ApplyPoseNoWeights(box->mPrevBlock, &box->mPrevPosMatrix);
            car->SetVelocity(&box->mPrevVelocity);
            car->SetWorldAngularVelocity(&box->mPrevAngularMomentum);
        }
    }
}

namespace {

// Вспышки мигалки одного цвета: три лампы lamps с фазами phases. Видны, пока
// камера не в боковом секторе 60..120 градусов; красные на стороне камеры шире.
void EmitSirenColor(const Matrix& body, const Matrix& bodyInv, const Vector3 (&lamps)[3], BlockBase* model, const float (&phases)[3], const float (&weights)[3], float cos60, float cos120, float invSpan, bool red) {
    const Vector3 toCamera = (gViewerInstance->mCameraWorldMatrix.pos - body.TransformPoint(lamps[1])).Normalized();
    const Vector3 local    = bodyInv.TransformDir(toCamera);
    const double angle     = -std::atan2(local.x, local.y);
    const double absAngle  = std::fabs(angle);
    // NaN-угол рисуется
    const bool frontal = !(absAngle >= 1.0471975803375244);
    if (!frontal && !(absAngle > 2.094395160675049)) {
        return;
    }
    const float side     = static_cast<float>(std::fabs(std::sin(angle)));
    const double falloff = (frontal ? std::cos(angle) - cos60 : cos120 - std::cos(angle)) * invSpan;
    // NaN - назад
    const double shift       = local.y > 0.0f ? 0.2 : -0.2;
    const Vector3 frontShift = (dVector3(gWorldFront) * shift).ToVector3();
    const double spreadScale = red ? (side + 1.0f) * 0.6f : side * 0.6f;
    const Vector3 spread     = (dVector3(local) * spreadScale).ToVector3();

    Matrix glowMatrices[3];
    for (int32 i = 0; i < 3; ++i) {
        const double swing       = std::sin(phases[i]) * 0.03;
        const Vector3 swingShift = (dVector3(gWorldRight) * swing).ToVector3();
        const Vector3 pos        = (red ? lamps[i] - swingShift : lamps[i] + swingShift) + frontShift + spread;
        const Vector3 scale      = gUnitVector * static_cast<float>(falloff * weights[i]);
        glowMatrices[i]          = Matrix::Scale(scale.x, scale.y, scale.z) * Matrix::Translation(pos.x, pos.y, pos.z) * body;
    }
    for (int32 i = 0; i < 3; ++i) {
        BlockAnmObj* const glow = new BlockAnmObj("winkerGlow", model);
        BlockSpace* const space = new BlockSpace();
        glow->mSpace            = space;
        space->MultiplyMatrix(&glowMatrices[i], BlockSpace::kMatrixSet);
        gThatSortNode->AddBlock(0, glow);
    }
}

// Вращающаяся мигалка полиции: три фазы через 120 градусов, по спрайту
// "winkerGlow" на лампу, заново каждый кадр в сортировщик glow.
void EmitSirenGlows(Vehicle* veh) {
    veh->mIsSirenGlowOn    = 1;
    const double t         = GetGameTickCount() + veh->mSirenPhaseOffset;
    const double frac      = t - static_cast<int32>(t);
    const float phase      = static_cast<float>((frac + frac) * 3.141592653589793);
    veh->mSirenPhase       = phase;
    veh->mSirenPhaseSigned = phase;
    const float cos60      = static_cast<float>(std::cos(1.0471975803375244));
    const float cos120     = static_cast<float>(std::cos(2.094395160675049));
    const float invSpan    = static_cast<float>(1.0f / (1.0f - cos60));
    const float phases[3]  = {static_cast<float>(phase - 2.0943952f), phase, static_cast<float>(phase + 2.0943952f)};
    const double cosA      = std::cos(phases[0]);
    const float cosB       = static_cast<float>(std::cos(phases[1]));
    const float cosC       = static_cast<float>(std::cos(phases[2]));
    if (phase > 3.141592653589793) {
        veh->mSirenPhaseSigned = static_cast<float>(phase - 6.283185307179586);
    }
    const float weights[3] = {static_cast<float>(cosA * cosA), cosB * cosB, cosC * cosC};

    MovingBox* const box      = veh->GetTask();
    const Matrix body         = box->mBodyMatrixInv * box->mPosMatrixA;
    const Matrix bodyInv      = body.GetInverse();
    const VehicleNodes& nodes = gVehicleNodes[veh->mTechId];
    EmitSirenColor(body, bodyInv, nodes.mCgRedPos, gCopGlowRed, phases, weights, cos60, cos120, invSpan, true);
    EmitSirenColor(body, bodyInv, nodes.mCgBluePos, gCopGlowBlue, phases, weights, cos60, cos120, invSpan, false);
}

// Качка кабины: крен и тангаж по ускорениям кузова, сглаженные по времени.
void UpdateCabRock(Vehicle* veh) {
    MovingBox* const box      = veh->GetTask();
    const float dt            = static_cast<float>(GetClampedFrameDt());
    const Vector3 localAccel  = box->mPosMatrixInv.TransformDir((box->mVelocity - box->mPrevVelocity) / dt);
    const Vector3 prevAngular = box->mPosMatrixInv.TransformDir(box->mPrevAngularMomentum) / box->mInertia;
    const float spinX         = (box->mAngularVelocity.x - prevAngular.x) / dt;
    const float spinY         = (box->mAngularVelocity.y - prevAngular.y) / dt;
    const double blend        = std::pow(static_cast<double>(gCabRockDamping), dt * 10.0f);
    float roll                = static_cast<float>(localAccel.y * gCabRollAccelGain - spinX * gCabRollSpinGain);
    double pitch              = spinY * gCabPitchSpinGain - localAccel.x * gCabPitchAccelGain;
    if (roll > gCabRollLimit) {
        roll = gCabRollLimit;
    }
    if (!(roll >= -gCabRollLimit)) {
        roll = -gCabRollLimit;
    }
    if (pitch > gCabPitchLimit) {
        pitch = gCabPitchLimit;
    }
    if (!(pitch >= -gCabPitchLimit)) {
        pitch = -gCabPitchLimit;
    }
    veh->mScrapeSparkPending = 0;
    veh->mCabRoll            = static_cast<float>((1.0f - blend) * roll + blend * veh->mCabRoll);
    veh->mCabPitch           = static_cast<float>((1.0f - blend) * pitch + blend * veh->mCabPitch);
    veh->mScrapeSparkPoint   = gZeroVector;
}

// Тряска колёс на брусчатке и гравии (параметр формы 6/10/11) в NetVehIn::mWheelShake.
void UpdateWheelShake(Vehicle* veh) {
    CarVBase* const car = veh->mCarData;
    if (!car || veh->mVehinMode != Vehicle::kVehinCarV || car->mSaddleOverload) {
        return;
    }
    const double speed = std::fabs(car->mCurrentPlanarSpeed);
    // NaN не трясёт
    if (!(speed > 1.0)) {
        return;
    }
    float amount = 1.0f;
    // NaN считается медленным
    if (!(speed >= 15.0)) {
        amount = static_cast<float>(std::fabs(speed - std::fabs(car->mCurrentForwardSpeed) * 0.7) * 0.06666666666666667);
    }
    double shake     = std::sqrt(amount) * 0.4;
    const float mass = veh->GetTask()->mMass;
    // Лёгкая машина (и NaN) трясётся слабее
    if (!(mass >= 10000.0f)) {
        shake = std::sqrt(mass * 0.0001) * shake;
    }
    for (int32 i = 0; i < veh->mNumWheels; ++i) {
        const WheelContact& wheel = car->mCurrentWheels[i];
        if (!wheel.mHasContact || car->mCurrentWheelAtLimit[i] || !wheel.mStoredHit.mHitShapeParams || !wheel.mStoredHit.mHitShapeData) {
            continue;
        }
        const int32 surface = wheel.mStoredHit.mHitShapeParams->mParam;
        if ((surface == 6 || surface == 10 || surface == 11) && shake > 0.1) {
            veh->mNetVehIn.mWheelShake[i] = static_cast<float>(shake);
        }
    }
}

void UpdateNetLightFlags(Vehicle* veh) {
    int32& flags = veh->mNetVehIn.mFlags;
    if (veh->mHeadlightMode == Vehicle::kHeadlightsLow) {
        flags = (flags & ~NetVehIn::kFlagHighBeam) | NetVehIn::kFlagLowBeam;
    } else if (veh->mHeadlightMode == Vehicle::kHeadlightsHigh) {
        flags = (flags & ~NetVehIn::kFlagLowBeam) | NetVehIn::kFlagHighBeam;
    } else {
        flags &= ~(NetVehIn::kFlagLowBeam | NetVehIn::kFlagHighBeam);
    }
    flags = veh->mIsMarkerLightsOn ? flags | NetVehIn::kFlagNight : flags & ~NetVehIn::kFlagNight;
    flags = veh->mIsReverseLightOn ? flags | NetVehIn::kFlagReverseLight : flags & ~NetVehIn::kFlagReverseLight;
    flags = veh->mIsBraking ? flags | NetVehIn::kFlagBrakeLight : flags & ~NetVehIn::kFlagBrakeLight;
    flags = veh->GetTask()->mIsViewerAttached ? flags | NetVehIn::kFlagFullPacket : flags & ~NetVehIn::kFlagFullPacket;
    flags = veh->mIsEngineUnderLoad ? flags | NetVehIn::kFlagEngineUnderLoad : flags & ~NetVehIn::kFlagEngineUnderLoad;
    flags &= ~NetVehIn::kFlagUnused18;
}

} // namespace

void Vehicle::UpdateLightsAndState() {
    MovingBox* const box     = GetTask();
    box->mHadContact         = (box->mHadContact || box->mContactFlags) ? 1 : 0;
    box->mSyncedContactFlags = box->mContactFlags;
    if (box->mContactFlags) {
        if (VehicleCopterData* const copter = static_cast<VehicleCopterData*>(mCopter)) {
            copter->mPilot.mContactLatch = 1;
        }
    }
    UpdateDamageLevel();

    if (mScrapeSparkPending && !gDword6EF220) {
        // Искры от удара в точке mScrapeSparkPoint (по касательной к опоре).
        Vector3 hitPoint        = mScrapeSparkPoint;
        const Vector3 local     = box->mPosMatrixInv.TransformPoint(hitPoint);
        Vector3 hitVelocity     = box->mAngularVelocity.Cross(local) + box->mVelocity;
        const Vector3 direction = hitVelocity.Normalized();
        const Vector3& normal   = box->mLastContact.mHitNormal;
        // NaN сыплет искры
        if (box->mContactFlags && !box->mLastContact.mHitOwner && !(std::fabs(normal.Dot(direction)) >= 0.6) && !(std::fabs(normal.z) >= 0.5)) {
            EmitSparks(&hitPoint, &hitVelocity, 1);
        }
    }
    UpdateCabRock(this);

    mNetVehIn.mCollisionDetail = static_cast<uint8>(box->mBoxCollisionDetail);
    UpdateNetLightFlags(this);
    if (mFeatureFlags & kFeatureHitFlags) {
        UpdateHitFlags();
    }
    CollectImpactEvents();
    const int32 hour  = static_cast<int32>(gTaskWeather->mDayTime);
    mIsMarkerLightsOn = (hour > 22 || hour < 5) ? 1 : 0;
    box->MovingItem::OnPhysics();
    if (gVehicleEnvFlags & kVehicleEnvReturnToLastPose) {
        ReturnToLastPose();
    }
    for (float& shake : mNetVehIn.mWheelShake) {
        shake = 0.0f;
    }
    UpdateWheelShake(this);
    EmitParticles();

    // NaN-состояние мигалку гасит
    if (mIsSirenOn && gVehicleNodes[mTechId].mCopSirenKey && gCopGlowRed && gCopGlowBlue && GetConditionFactor() > 0.4) {
        EmitSirenGlows(this);
    } else {
        mIsSirenGlowOn = 0;
    }
    ClassifyCollision();
    // NaN взводит
    if (!(mHardHitRecoveryDelay + mHardHitTime >= gViewProvider->mTimePassed)) {
        mHasNoRecentHardHit = 1;
    }
    mNetVehIn.Put();
    box->mStepPhase = MovingItem::kStepIdle;
}

// 0x54EEB0. Возврат слота 20 вызывающий не читает
void Vehicle::ResetRingsAndStep(int32 envFlags) {
    for (int32 i = 0; i < kImpactSlotCount; ++i) {
        mImpactEventActive[i]    = 0;
        mImpactEventPoints[i]    = gWorldFront;
        mImpactEventStrengths[i] = 0;
    }
    // dt усекается во float, в слот 20 уходят его биты
    const float dt = static_cast<float>(GetClampedFrameDt());
    int32 dtBits;
    std::memcpy(&dtBits, &dt, sizeof(dtBits));
    GetTask()->RunStep(dtBits, envFlags);
}

// 0x5569D0
void Vehicle::UpdateEnvAndLights() {
    int32 envFlags = 0;
    if (UpdateEnvStatusFlags(&envFlags) != 0) {
        ResetRingsAndStep(envFlags);
        UpdateLightsAndState();
    }
}
