#include "game/vehicle/copter/VehicleCopterData.h"

#include "core/GameClock.h"
#include "core/KingRand.h"
#include "core/Log.h"
#include "game/ai/AiNameIndex.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/road/Road.h"
#include "game/road/RoadGlobals.h"
#include "game/road/WayRegistry.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Pursuit.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/Trailer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/CollisionQuery.h"
#include "math/EngineAxes.h"
#include "math/SolveQuadratic.h"
#include "math/dVector3.h"

#include <cmath>
#include <cstdio>

// 0x561640. mStreamRadius пишется после Init0: тот через Reset ставит туда 300.0f.
VehicleCopterData::VehicleCopterData(BlockBase* room, const Matrix* pose, float streamRadius) {
    Init0(room, pose);

    mStreamRadius = streamRadius;
}

// 0x5614C0 - сброс объекта в исходное состояние.
void VehicleCopterData::Reset() {
    mInitFailed = 0;
    mRoom       = nullptr;
    mPose       = gIdentityMatrix;
    mPoseInv    = gIdentityMatrix;

    mBehaviourState = kCopterHover;
    mResumeState    = 0;
    mTarget         = nullptr;
    mTargetTrailer  = nullptr;
    mHomePos        = gZeroVector;

    mStreamRadius = 300.0f;

    mVisibility       = 0;
    mPursuitPhase     = kPursuitPhaseNone;
    mPursuitPhaseTime = 0.0f;
    mTargetStopTime   = 0.0f;

    ResetFlightState();
}

// 0x561580 - сброс лётного состояния.
void VehicleCopterData::ResetFlightState() {
    mVelocity        = gZeroVector;
    mAngularVelocity = gZeroVector;

    mPitchCmd        = 0.0f;
    mPitch           = 0.0f;
    mAvoidTurnSign   = 0;
    mBlinkTime       = 0.0f;
    mBlinkOn         = 0;
    mFiring          = 0;
    mLeftGunTime     = 0.0f;
    mRightGunTime    = 0.0f;
    mMuzzleFlash     = 0;
    mYawWanderRate   = 0.0f;
    mYawWanderPhase  = 0.0f;
    mLiftWanderRate  = 0.0f;
    mLiftWanderPhase = 0.0f;

    mDecayAngular  = 0.99f;
    mDecayPitch    = 0.99f;
    mDecayVertical = 0.99f;
    mDecayForward  = 0.99f;
    mDecayLateral  = 0.99f;
}

// 0x561790 - привязка вертолёта к комнате и дороге. Если и глобальный
// фолбэк-поиск не нашёл дорогу, после WriteLogError берётся gRoads[-1].
void VehicleCopterData::Init0(BlockBase* room, const Matrix* pose) {
    Reset();

    mRoom    = room;
    mHomePos = pose->pos;

    mRoomId = GetRoomIdByName(room->mName);

    mPose    = *pose;
    mPoseInv = mPose.GetInverse();

    mBehaviourState = kCopterStartup;
    mOnRoute        = 0;

    const RoomId roomId = GetRoomIdByName(mRoom->mName);
    if (roomId == RoomId()) {
        WriteLogError("_Helicopter::init0 \nroomId==RoomId()");
    }

    PositionId pid = GetPositionIdInRoomF(roomId, mPose.pos);
    if (pid.mRoadId == -1) {
        char str[500];
        std::sprintf(str,
            "_Helicopter::init0 \npid._road==RoadId() \nfor roomName=%s and "
            "Pos=%f %f %f\n(at this time its roomId!=RoomId()",
            mRoom->mName,
            mPose.pos.x,
            mPose.pos.y,
            mPose.pos.z);

        // Фолбэк: глобальный поиск по всем дорогам.
        pid = GetPositionIdFromVecF(mPose.pos);
        if (pid.mRoadId == -1) {
            WriteLogError(str);
        }
        WriteDebugWarning(str, 0);

        LocalRoadParameters rp;
        GetRoadParameters(pid, &rp);

        if (!BlockContainer::FindBlockByName(nullptr, rp.mRoomName)) {
            mInitFailed = 1;
            return;
        }
    }

    const dRoad* const road = gRoads[pid.mRoadId];
    mWay.Init(static_cast<int16>(road->mStartNode->mId),
        static_cast<int16>(road->mEndNode->mId));
}

// 0x561CA0
void VehicleCopterData::SetPose(void* room, const Matrix* pose) {
    mPose    = *pose;
    mPoseInv = mPose.GetInverse();
    mRoom    = static_cast<BlockBase*>(room);
}

// 0x561AE0
void VehicleCopterData::BindKeys(BlockBase* model) {
    BlockContainer* const container = static_cast<BlockContainer*>(model);
    mSearchLightKey                 = FindNodeByName(container, "SearchLightKey", nullptr);
    mBlinkLightKey                  = FindNodeByName(container, "BlinkLightKey", nullptr);
    mStaticLightKey                 = FindNodeByName(container, "StaticLightKey", nullptr);
    mGunLeftKey                     = FindNodeByName(container, "GunLeftKey", nullptr);
    mGunRightKey                    = FindNodeByName(container, "GunRightKey", nullptr);
}

// 0x561D00
void VehicleCopterData::SetVelocity(const Vector3* v) {
    mVelocity = *v;
}

// 0x561CE0
void VehicleCopterData::SetAngularVelocity(const Vector3* w) {
    mAngularVelocity = *w;
}

void VehicleCopterData::TrySetBehaviourState(int32 state, int32 targetId) {
    Vehicle* const target = targetId == 0 ? FindWantedTarget() : FindTargetByOwner(targetId);
    if (target || state == kCopterReturn) {
        SetBehaviourState(state);
    }
}

void VehicleCopterData::SetBehaviourState(int32 state) {
    const int32 old = mBehaviourState;
    if ((old >= kCopterHover && old <= kCopterChase) || old == kCopterAttack || old == kCopterReturn) {
        mPilot.mHasGoal = 0;
    }
    const bool oldTimed = old == kCopterChase || old == kCopterAttack;
    const bool newTimed = state == kCopterChase || state == kCopterAttack;
    if (!oldTimed || newTimed) {
        mResumeState = 0;
    }
    mBehaviourState = state;
    if (newTimed) {
        mLastSeenTime = static_cast<float>(GetGameTickCount());
        mAttackPass   = 0;
    }
}

// Кандидат с квадратом дистанции в (1, 100000). Машины с mWantedState перебивают лучшую без
// розыска и без условия цели. Цель ближе 500 при заданном условии, а без условия
// всегда, подтверждается лучом: он должен упереться в саму машину или её прицеп.
Vehicle* VehicleCopterData::FindTarget(int32 anyWanted, int32 ownerId) {
    Vehicle* best    = nullptr;
    float bestDistSq = 100000.0f;
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const veh = VehicleFromLink(link);
        const float distSq = static_cast<float>((veh->GetTaskPosMatrix().pos - mPose.pos).LengthSq());
        const bool matches = anyWanted != 0 ? veh->GetTask()->mIsViewerAttached != 0
                                            : veh->mVrSlot == ownerId || ownerId == 0;
        // NaN проходит первое сравнение и отсекается вторым.
        const bool closer = !(distSq >= bestDistSq) && distSq > 1.0f;
        bool take         = matches && closer;
        if (!take && veh->mWantedState != Vehicle::kWantedNone) {
            take = best == nullptr || best->mWantedState == Vehicle::kWantedNone || closer;
        }
        if (take) {
            bestDistSq = distSq;
            best       = veh;
        }
    }
    if (!best) {
        return nullptr;
    }
    if ((anyWanted != 0 || ownerId != 0) && !(bestDistSq < 250000.0f)) {
        return best;
    }

    ColPoint q;
    const Vector3 targetPos = best->GetTaskPosMatrix().pos;
    const int32 hit         = ProbeSweptSegment(mRoom, mPilot.mVehicleTask, 0.0f, &mPose.pos, &targetPos, &q);
    Vehicle* trailer        = nullptr;
    if (best->GetTowRole() == Vehicle::kTowTractor) {
        trailer = static_cast<Tractor*>(best)->mTrailer;
    }
    if ((hit & kColHit) == 0 || q.mHitOwner == nullptr) {
        return nullptr;
    }
    MovingBox* const hitTask = static_cast<MovingBox*>(q.mHitOwner);
    if (FindVehicleByTask(hitTask) == best) {
        return best;
    }
    if (trailer != nullptr && FindVehicleByTask(hitTask) == trailer) {
        return best;
    }
    return nullptr;
}

// 0x565F90 - полицейская стадия цели; null и мафиозные 21..29 дают 0.
static int32 PoliceStage(Vehicle* veh) {
    if (!veh) {
        return 0;
    }
    const int32 stage = veh->mWantedState;
    if (stage > 20 && stage < 30) {
        return 0;
    }
    return stage;
}

// 0x436720 - имя комнаты по id, nullptr у пустого имени. Границы id не
// проверяются.
static const char* GetRoomNameById(int32 id) {
    const dRoom* const room = GetRoom(id);
    return room->mName.empty() ? nullptr : room->mName.data();
}

// 0x4366D0 - координаты узла дорожной сети.
static Vector3 GetNodePos(int32 nodeId) {
    return gNodes[nodeId]->mPos.ToVector3();
}

// 0x568740
void VehicleCopterData::Run() {
    if (mInitFailed != 0) {
        return;
    }
    mTarget = FindVehicleInList(mTarget);
    // Без цели mTargetTrailer остаётся прежним.
    if (mTarget) {
        if (mTarget->GetTowRole() == Vehicle::kTowTractor) {
            mTargetTrailer = static_cast<Tractor*>(mTarget)->mTrailer;
        } else {
            mTargetTrailer = nullptr;
        }
    }
    UpdatePursuit();
    Think();
    KeepNearRoad();
    CollisionProtection();
    UpdatePose();
    UpdateGuns();
}

namespace {
// Им же заполняется масштаб команды тангажа.
constexpr float kPiDiv16 = 0.19634954631328583f;
constexpr float kPiDiv8  = 0.39269909262657166f;
// 5 градусов
constexpr float kPitchTrim   = 0.0872664600610733f;
constexpr float kMaxRoll     = 0.5235987901687622f;
constexpr float kLiftAccel   = 10.0f;
constexpr float kPitchThrust = 30.0f;

// Кламп только упорядоченного превышения.
void ClampLength(Vector3& v, float maxLen) {
    const double len = v.Length();
    if (len > maxLen) {
        const Vector3 dir {static_cast<float>(v.x / len), static_cast<float>(v.y / len), static_cast<float>(v.z / len)};
        v = dir * maxLen;
    }
}
} // namespace

// 0x561D50
double VehicleCopterData::PitchStep(float dt, float pitch, const Vector3& forward, float& thrust) const {
    // NaN уходит в -pi/8
    float clamped = pitch > kPiDiv8 ? kPiDiv8 : pitch;
    if (!(clamped >= -kPiDiv8)) {
        clamped = -kPiDiv8;
    }
    thrust = static_cast<float>(std::sin(static_cast<double>(clamped)) * kPitchThrust);

    const double advanced = pitch + static_cast<double>(dt) * mPitchCmd;
    const float along     = mVelocity.Dot(forward);

    // NaN-скорость считается "назад", NaN-команда - "не вперёд".
    // Против хода - полная сила, по ходу она падает с 5 до 30 м/с.
    const bool backward       = !(along >= 0.0f);
    const bool commandForward = mPitchCmd > 0.0f;
    double authority          = 1.0;
    if (backward != commandForward) {
        const double speed = std::fabs(along);
        if (!(speed >= 5.0)) {
            authority = 1.0;
        } else if (!(speed >= 30.0)) {
            authority = 1.0 - (speed - 5.0) * 0.04;
        } else {
            authority = 0.0;
        }
    }

    const float limit = static_cast<float>((kPiDiv8 - kPiDiv16) * authority + kPiDiv16);
    const double next = (advanced + authority * mPitchCmd * dt * 3.0f) * mDecayPitch;
    const float nextF = static_cast<float>(next);
    // Сравнение до округления до float
    if (next > limit) {
        return limit;
    }
    // Сравнение после округления: NaN -> -limit
    if (!(nextF >= -limit)) {
        return -limit;
    }
    return nextF;
}

// 0x562BB0
double VehicleCopterData::StopDistance(const Vector3* forward) {
    const float along = mPoseInv.TransformDir(mVelocity).y;
    // назад или NaN
    const float sign          = !(along >= 0.0f) ? -1.0f : 1.0f;
    float speed               = std::fabs(along);
    float pitch               = mPitch;
    float time                = 0.0f;
    float dist                = 1.0f;
    float thrust              = 123456.0f;
    const float savedPitchCmd = mPitchCmd;
    const float dt            = static_cast<float>(GetClampedFrameDt() * 3.0f);
    mPitchCmd                 = -(kPiDiv16 * sign);

    // шаг только при упорядоченной скорости > 0.1
    for (int32 step = 0; step < 1000 && speed > 0.1; ++step) {
        pitch = static_cast<float>(PitchStep(dt, pitch, *forward, thrust));
        dist  = static_cast<float>((static_cast<double>(dt) * speed + dist) + static_cast<double>(dt) * dt * thrust * 0.5);
        speed = static_cast<float>((static_cast<double>(dt) * thrust * sign + speed) * mDecayForward);
        time += dt;
    }

    // за 1000 шагов скорость не погасла
    if (speed > 0.1) {
        char head[200];
        char motion[200];
        char pose[200];
        char msg[500];
        std::snprintf(head,
            sizeof(head),
            "copter::run: app. stop dist \ntangM=%f tang=%f faV=%f forward=%f ky=%f kt=%f",
            mPitch,
            pitch,
            mPitchCmd,
            sign,
            mDecayForward,
            mDecayPitch);
        std::snprintf(motion,
            sizeof(motion),
            "\nV=%f %f %f, _Y0=%f %f %f, \nVy=%f v=%f, ia=%f s=%f dt=%f Dt=%f",
            mVelocity.x,
            mVelocity.y,
            mVelocity.z,
            forward->x,
            forward->y,
            forward->z,
            along,
            speed,
            thrust,
            dist,
            dt,
            time);
        std::snprintf(pose, sizeof(pose), "\nM.v[3]=%f %f %f", mPose.pos.x, mPose.pos.y, mPose.pos.z);
        std::snprintf(msg, sizeof(msg), "%s%s%s", head, motion, pose);
        WriteLogError(msg);
    }
    mPitchCmd = savedPitchCmd;
    return dist;
}

// 0x563420
int32 VehicleCopterData::CrossPlaneCircle(const Vector3* planePoint, const Vector3* planeNormal, const Vector3* pos, const Vector3* dir, float speed, const Vector3* turnAxis, float yawRate, Vector3* outPoint, float* outArc, Vector3* outDir) {
    // лог только при упорядоченном превышении
    if (std::fabs(turnAxis->x) > 1.0e-4 || std::fabs(turnAxis->y) > 1.0e-4) {
        WriteLogError("get_cross_plane_circle(): Nw is Not Equal to Z");
    }
    // NaN - поворота нет
    if (!(std::fabs(yawRate) >= 1.0e-4)) {
        return 0;
    }
    const double radius  = std::fabs(static_cast<double>(speed) / yawRate);
    const Vector3 axis   = *turnAxis * (yawRate > 0.0f ? 1.0f : -1.0f);
    const Vector3 center = (dVector3(axis.Cross(*dir)) * radius).ToVector3() + *pos;
    return GetCrossPlaneCircle(planePoint, planeNormal, &center, &axis, pos, outPoint, outArc, outDir);
}

// 0x562E40. Всё считается относительно pos; квадратное уравнение
// решается по той горизонтальной координате, у которой нормаль плоскости меньше.
int32 VehicleCopterData::GetCrossPlaneCircle(const Vector3* planePoint, const Vector3* planeNormal, const Vector3* center, const Vector3* axis, const Vector3* pos, Vector3* outPoint, float* outArc, Vector3* outDir) {
    const Vector3& normal  = *planeNormal;
    const double radiusD   = (*pos - *center).Length();
    const float radius     = static_cast<float>(radiusD);
    const float invRadius  = static_cast<float>(1.0 / radiusD);
    const dVector3 toPlane = dVector3(*planePoint) - dVector3(*pos);
    const Vector3 toCenter = *center - *pos;
    // центр дальше радиуса от плоскости - пересечения нет
    if (std::fabs(dVector3(normal).Dot(dVector3(toCenter) - toPlane)) > radius) {
        return 0;
    }
    const double planeDist = dVector3(normal).Dot(toPlane);

    // u выражается через уравнение плоскости, v - корень квадратного уравнения.
    float u1   = 0.0f;
    float u2   = 0.0f;
    float v1   = 0.0f;
    float v2   = 0.0f;
    auto solve = [&](float nu, float nv, float cu, float cv) {
        const float t = static_cast<float>(planeDist / nu - cu);
        const float a = static_cast<float>(static_cast<double>(nv) * nv / (static_cast<double>(nu) * nu) + 1.0);
        const float b = static_cast<float>((static_cast<double>(t) * nv / nu + cv) * -2.0);
        const float c =
            static_cast<float>((static_cast<double>(cv) * cv + static_cast<double>(t) * t) - static_cast<double>(radius) * radius);
        const int32 roots = SolveQuadratic(a, b, c, &v1, &v2);
        if (roots != 0) {
            const double base = static_cast<double>(cu) + t;
            u1                = static_cast<float>(base - static_cast<double>(v1) * nv / nu);
            u2                = static_cast<float>(base - static_cast<double>(v2) * nv / nu);
        }
        return roots;
    };
    Vector3 first;
    Vector3 second;
    int32 roots;
    // |n.y| < |n.x| или NaN - корни по y
    if (!(std::fabs(normal.y) >= std::fabs(normal.x))) {
        roots = solve(normal.x, normal.y, toCenter.x, toCenter.y);
        if (roots == 0) {
            return 0;
        }
        first  = {u1, v1, 0.0f};
        second = {u2, v2, 0.0f};
    } else {
        roots = solve(normal.y, normal.x, toCenter.y, toCenter.x);
        if (roots == 0) {
            return 0;
        }
        first  = {v1, u1, 0.0f};
        second = {v2, u2, 0.0f};
    }

    const Vector3 firstArm {first.x - toCenter.x, first.y - toCenter.y, -toCenter.z};
    // отрицательная проекция или NaN - первая точка
    *outPoint = !(dVector3(axis->Cross(firstArm)).Dot(dVector3(normal)) >= 0.0) ? first : second;

    const Vector3 fromCenter = -toCenter;
    const Vector3 arm        = *outPoint - toCenter;
    Vector3 sweep            = fromCenter.Cross(arm);
    const float armLen       = static_cast<float>(arm.Length());
    const double fromLen     = fromCenter.Length();
    if (std::fabs(static_cast<double>(armLen) - radius) * invRadius > 0.01 ||
        std::fabs(fromLen - radius) * invRadius > 0.01) {
        char str[500];
        std::sprintf(str, "get_cross_plane_circle(): lenDc(%f) || lenR(%f) != radius(%f)", fromLen, armLen, radius);
        WriteLogError(str);
    }
    sweep *= invRadius * invRadius;
    // Аргумент asin без клампа: при |arg| > 1 результат NaN.
    *outArc   = static_cast<float>(std::fabs(std::asin(sweep.DotD(*axis))) * radius);
    *outDir   = axis->Cross(arm * invRadius);
    *outPoint = *pos + *outPoint;
    return roots;
}

// 0x561EC0
void VehicleCopterData::UpdatePose() {
    const float dt = static_cast<float>(GetClampedFrameDt());

    Vector3 forward = mPose.TransformDir(gWorldFront);
    forward.z       = 0.0f;
    forward.Normalize();
    const Vector3 up   = mPose.TransformDir(gWorldUp);
    const Vector3 side = forward.Cross(gWorldUp);

    CopterPilot& pilot = mPilot;
    mPitchCmd          = kPiDiv16 * pilot.mSpeed;

    double px, py, pz, yaw, pitch, roll;
    mPose.GetPosAndRot(&px, &py, &pz, &yaw, &pitch, &roll);
    pitch += kPitchTrim;
    const Vector3 oldPos {static_cast<float>(px), static_cast<float>(py), static_cast<float>(pz)};
    const float lift = kLiftAccel * pilot.mLift;
    float thrust;
    pitch = PitchStep(dt, static_cast<float>(pitch), forward, thrust);

    // Верхняя граница - до округления; NaN -> -max
    const double yawRate = kHalfPi * pilot.mTurn * dt + mAngularVelocity.z;
    mAngularVelocity.z   = static_cast<float>(yawRate);
    if (yawRate > kMaxYawRate) {
        mAngularVelocity.z = kMaxYawRate;
    } else if (!(mAngularVelocity.z >= -kMaxYawRate)) {
        mAngularVelocity.z = -kMaxYawRate;
    }

    if (pilot.mContactLatch != 0) {
        // защёлка снимается только при упорядоченном |pitch| < pi/40
        if (kPiDiv8 * 0.2 > std::fabs(pitch)) {
            pilot.mContactLatch = 0;
        } else {
            const double along = mVelocity.DotD(forward);
            // NaN - "не вперёд"
            if ((mPitchCmd > 0.0f) != (along > 0.0f)) {
                if (std::fabs(along) > 2.0) {
                    thrust = 0.0f;
                } else {
                    thrust = static_cast<float>(thrust * 0.05);
                }
            }
        }
    }

    Vector3 accel = forward * thrust + up * lift;
    ClampLength(accel, 10.0f);
    Vector3 velocity = mVelocity + accel * dt;
    ClampLength(velocity, 100.0f);
    // Смещение по скорости ДО обновления.
    const Vector3 newPos = (mVelocity * dt + accel * dt * dt * 0.5f) + oldPos;

    // Снос: угол между горизонтальной скоростью и курсом доворачивает скорость к курсу.
    const Vector3 heading    = gWorldUp.Cross(velocity).Cross(gWorldUp).Normalized();
    const Vector3 cross      = heading.Cross(forward);
    const Vector3 forwardVel = (dVector3(forward) * velocity.DotD(forward)).ToVector3();
    // Знак asin положителен только при упорядоченном движении вперёд. Аргумент
    // без клампа: при |arg| > 1 результат NaN.
    double drift = std::asin(static_cast<double>(cross.z));
    if (!(heading.DotD(forward) > 0.0)) {
        drift = -drift;
    }
    const float driftF = static_cast<float>(drift);

    const double forwardSpeedD = forwardVel.Length();
    const float forwardSpeed   = static_cast<float>(forwardSpeedD);
    const double driftGain     = forwardSpeedD > 10.0 ? 1.0 : forwardSpeed * 0.1;
    velocity                   = Matrix::RotationZ(static_cast<float>(driftGain * driftF)).TransformDir(velocity);

    Vector3 alongVel     = forward * velocity.Dot(forward);
    const float rollGain = static_cast<float>(forwardSpeed > 30.0 ? 1.0 : forwardSpeed * 0.033333);
    Vector3 sideVel      = side * velocity.Dot(side);
    Vector3 vertVel {0.0f, 0.0f, velocity.z};
    sideVel *= mDecayLateral;
    alongVel *= mDecayForward;
    vertVel.z *= mDecayVertical;
    mVelocity = (sideVel + alongVel) + vertVel;

    mAngularVelocity.x = mDecayAngular * mAngularVelocity.x;
    mAngularVelocity.y = mDecayAngular * mAngularVelocity.y;
    if (pilot.mTurnDir == 0) {
        mAngularVelocity.z = mDecayAngular * mAngularVelocity.z;
    }

    // NaN-крен -> +pi/6
    const float rollMin = -kMaxRoll;
    if (rollMin > roll) {
        roll = rollMin;
    }
    if (!(kMaxRoll >= roll)) {
        roll = kMaxRoll;
    }
    // Крен в повороте принимается внутри диапазона либо при сходимости к нему; NaN - нет.
    const double rolled = roll - rollGain * pilot.mTurn * 0.06;
    if ((rolled < kMaxRoll && rolled > rollMin) || (rolled > kMaxRoll && rolled < roll) ||
        (rolled < rollMin && rolled > roll)) {
        roll = rolled;
    }
    roll = static_cast<double>(mDecayAngular) * mDecayAngular * roll;

    mPitch = static_cast<float>(pitch);
    pitch -= kPitchTrim;

    const Vector3 axis {mAngularVelocity.x, mAngularVelocity.y, 0.0f};
    const float angle = static_cast<float>((axis * dt).Length());
    const Matrix spin = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, axis, angle);
    const Matrix tilt = Matrix::FromPosAndRot(0.0, 0.0, 0.0, yaw, pitch, roll);
    const Matrix turn = Matrix::RotationZ(dt * mAngularVelocity.z);
    Matrix pose       = (spin * tilt) * turn;
    pose.pos          = newPos;

    if (BlockRoom* const room = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(mRoom), &oldPos, &newPos)) {
        mRoom = room;
    }
    mPose    = pose;
    mPoseInv = mPose.GetInverse();
}

Vector3 VehicleCopterData::FlatForward() const {
    const Vector3 forward = mPose.TransformDir(gWorldFront);
    return gWorldUp.Cross(forward).Cross(gWorldUp).Normalized();
}

// 0x566900
void VehicleCopterData::Think() {
    mOnRoute = 0;
    if (mTarget) {
        mTarget = FindVehicleInList(mTarget);
        if (mTarget && mTarget->GetTowRole() == Vehicle::kTowTractor) {
            mTargetTrailer = static_cast<Tractor*>(mTarget)->mTrailer;
        } else {
            mTargetTrailer = nullptr;
        }
    }
    if (!mTarget && (mBehaviourState == kCopterChase || mBehaviourState == kCopterApproach || mBehaviourState == kCopterArrest)) {
        SetBehaviourState(kCopterHover);
    }

    CopterPilot& pilot  = mPilot;
    pilot.mLiftEnabled  = 1;
    pilot.mSpeedEnabled = 1;
    pilot.mTurnEnabled  = 1;
    pilot.mLiftDir      = 0;
    pilot.mSpeedDir     = 0;
    pilot.mTurnDir      = 0;
    pilot.mLift         = 0.0f;
    pilot.mSpeed        = 0.0f;
    pilot.mTurn         = 0.0f;

    switch (mBehaviourState) {
        case kCopterStartup:
        case 2:
            pilot.UpdateControls();
            if (pilot.mLiftDir > 0 || pilot.mCruiseHeight > 20) {
                const double grow   = GetClampedFrameDt() * pilot.mLiftDir;
                pilot.mCruiseHeight = static_cast<int32>((grow / (GetClampedFrameDt() + 1.0) + 1.0) * pilot.mCruiseHeight);
            }
            pilot.mLiftDir = 0;
            pilot.mLift    = 0.0f;
            break;
        case kCopterHover:
            HoverAndWatch();
            AcquireWantedTarget();
            break;
        case kCopterToRoad:
            if (FollowRoute() != 0) {
                SetBehaviourState(kCopterHover);
            }
            AcquireWantedTarget();
            break;
        case kCopterReturn:
            if (FollowRoute() != 0) {
                HoverAndWatch();
            }
            AcquireWantedTarget();
            break;
        case kCopterApproach:
            if (mTarget) {
                pilot.mHasGoal = 1;
                pilot.mGoal    = mTarget->GetTaskPosMatrix().pos;
            }
            break;
        case kCopterChase:
        case kCopterArrest:
        case kCopterAttack: {
            Vector3 toHome = mHomePos - mPose.pos;
            toHome.z       = 0.0f;
            // за поводком или NaN - бросить цель
            if (!(static_cast<double>(mStreamRadius) * mStreamRadius >= toHome.LengthSq())) {
                mTarget        = nullptr;
                mTargetTrailer = nullptr;
                SetBehaviourState(kCopterReturn);
                break;
            }
            const float forwardSpeed = mPoseInv.TransformDir(mVelocity).y;
            const Vector3 targetVel  = mTarget->GetTask()->mVelocity;
            const float targetSpeed  = static_cast<float>(targetVel.Length());
            pilot.mHasGoal           = 1;

            float leadAhead = 30.0f;
            if (mBehaviourState == kCopterAttack) {
                const double speed = targetVel.Length();
                leadAhead          = static_cast<float>((speed + 0.5) * 15.0 / (speed + 3.0f));
            }
            const Matrix targetPose = mTarget->GetTaskPosMatrix();
            const Vector3 lead      = gWorldFront * leadAhead;
            const Vector3 leadPoint = targetPose.TransformPoint(lead);
            pilot.mGoal             = targetPose.TransformPoint(lead * 1.5f) + targetVel * 0.5f;

            Vector3 toLead       = leadPoint - mPose.pos;
            toLead.z             = 0.0f;
            const float leadDist = static_cast<float>(toLead.Length());

            const int32 visibility = CheckTargetVisible();
            if (visibility != kVisibilitySeen) {
                mResumeState = mBehaviourState;
                if (visibility == kVisibilityNoTarget) {
                    mResumeState = 0;
                    SetBehaviourState(kCopterToRoad);
                } else if (visibility == kVisibilityLostLong) {
                    SetBehaviourState(kCopterToRoad);
                } else if (visibility == kVisibilityLost) {
                    SetBehaviourState(kCopterHover);
                }
                break;
            }

            pilot.mSpeedEnabled = 0;
            if (mBehaviourState == kCopterAttack) {
                // NaN берёт порог
                const double speedFloor = !(targetSpeed >= 1.0) ? 1.0 : targetSpeed;
                const float closing     = static_cast<float>(std::fabs(forwardSpeed) / speedFloor * 0.6);
                const float approach    = static_cast<float>((targetSpeed + 0.1) / (targetSpeed + 5.0));
                const double distFloor  = !(leadDist >= 1.0) ? 1.0 : leadDist;
                const float distTerm    = static_cast<float>(25.0 / distFloor);

                const Vector3 local  = mPoseInv.TransformPoint(targetPose.pos);
                const double sideAbs = std::fabs(local.x);
                // цель в конусе огня (NaN - тоже)
                if (!(sideAbs >= local.y * 0.5)) {
                    mFiring = 1;
                }
                if (sideAbs > local.y * 0.707) {
                    mFiring = 0;
                }

                if (mAttackPass == 0) {
                    pilot.mSpeedDir = 1;
                    pilot.mSpeed =
                        static_cast<float>(1.0 / (static_cast<double>(distTerm) + closing + 0.3) * approach * approach);
                    if (!(leadDist > 10.0f)) {
                        break;
                    }
                    mAttackPass = 1;
                } else if (mAttackPass != 1) {
                    break;
                }
                pilot.mGoal     = targetVel + targetPose.pos;
                pilot.mSpeedDir = 1;
                pilot.mSpeed    = static_cast<float>(static_cast<double>(approach) * approach * approach * 0.15);
                if (!(leadDist > leadAhead)) {
                    mAttackPass = 0;
                }
                break;
            }

            // Ближе 15 м газ против продольной скорости.
            const bool isClose = !(leadDist >= 15.0);
            if (isClose) {
                const double gain  = mBehaviourState == kCopterChase ? -0.1 : -2.0f;
                const double brake = forwardSpeed * gain / (std::fabs(forwardSpeed) + 10.0);
                pilot.mSpeed       = static_cast<float>(brake);
                pilot.mSpeedDir    = !(brake >= 0.0) ? -1 : 1;
                break;
            }
            const double distFloor = !(leadDist >= 1.0) ? 1.0 : leadDist;
            pilot.mSpeedDir        = 1;
            if (mBehaviourState == kCopterChase) {
                const double speedFloor = !(targetSpeed >= 0.1) ? 0.1 : targetSpeed;
                const double closing    = std::fabs(forwardSpeed) / speedFloor * 0.6;
                pilot.mSpeed            = static_cast<float>(0.6 / (25.0 / distFloor + closing + 0.3));
            } else {
                pilot.mSpeed = static_cast<float>(0.1 / (15.0 / distFloor + 0.3));
            }
            break;
        }
        default:
            break;
    }

    if (mResumeState == kCopterAttack || mResumeState == kCopterChase) {
        if (mBehaviourState == kCopterToRoad || mBehaviourState == kCopterHover) {
            if (CheckTargetVisible() == kVisibilitySeen) {
                SetBehaviourState(mResumeState);
            }
        } else {
            mResumeState = 0;
        }
    }
}

// 0x566550
int32 VehicleCopterData::FollowRoute() {
    mOnRoute             = 1;
    Vector3 toHome       = mHomePos - mPose.pos;
    toHome.z             = 0.0f;
    const float homeDist = static_cast<float>(toHome.Length());

    const Vector3 flatForward = FlatForward();
    const double stopDist     = StopDistance(&flatForward);
    if (stopDist + 5.0f > homeDist) {
        return 1;
    }

    CopterPilot& pilot       = mPilot;
    pilot.mLiftEnabled       = 1;
    pilot.mLiftDir           = 0;
    pilot.mTurnEnabled       = 1;
    pilot.mSpeedEnabled      = 0;
    const float forwardSpeed = mPoseInv.TransformDir(mVelocity).y;
    pilot.mSpeedDir          = 1;
    pilot.mHasGoal           = 1;
    pilot.mSpeed             = static_cast<float>(2.0 / (std::fabs(forwardSpeed) + 3.0) * (homeDist + 10.0) / (homeDist + 100.0));

    const int16 nextNode = mWay.PeekNextNodeId();
    pilot.mGoal          = nextNode != -1 ? GetNodePos(nextNode) : mHomePos;
    // ближе 20 м или NaN - узел пройден
    if (!((pilot.mGoal - mPose.pos).Length() >= 20.0f)) {
        mWay.PopNode();
    }
    return 0;
}

// 0x566850
void VehicleCopterData::HoverAndWatch() {
    CopterPilot& pilot       = mPilot;
    pilot.mSpeedEnabled      = 0;
    const float forwardSpeed = mPoseInv.TransformDir(mVelocity).y;
    const double brake       = -forwardSpeed / (std::fabs(forwardSpeed) + 10.0);
    pilot.mSpeed             = static_cast<float>(brake);
    pilot.mSpeedDir          = !(brake >= 0.0) ? -1 : 1;
    if (Vehicle* const nearest = FindNearestTarget()) {
        pilot.mHasGoal = 1;
        pilot.mGoal    = nearest->GetTaskPosMatrix().pos;
    }
}

// 0x5664E0
void VehicleCopterData::AcquireWantedTarget() {
    if (mTarget || mBehaviourState == kCopterChase || mBehaviourState == kCopterApproach || mBehaviourState == kCopterAttack) {
        return;
    }
    Vehicle* const wanted = FindWantedTarget();
    if (!wanted || wanted->mWantedState == Vehicle::kWantedNone) {
        return;
    }
    // mTarget здесь всегда null - вторая половина условия не срабатывает.
    if (mPursuitPhase != kPursuitPhaseNone && mTarget) {
        return;
    }
    mPursuitPhase  = kPursuitPhaseAcquire;
    mTarget        = wanted;
    mTargetTrailer = nullptr;
}

// 0x568020
void VehicleCopterData::UpdatePursuit() {
    if (!mTarget || PoliceStage(mTarget) == 0) {
        mPursuitPhase = kPursuitPhaseNone;
        if (mBehaviourState == kCopterAttack || mBehaviourState == kCopterChase || mBehaviourState == kCopterArrest) {
            SetBehaviourState(kCopterReturn);
        }
        return;
    }

    // 1 - погоня, 2 - атака, 3 - арест, -1 - бросить цель
    int32 action = 0;
    if (CheckTargetVisible() != kVisibilitySeen) {
        mPursuitPhase = kPursuitPhaseNone;
    } else {
        if (mPursuitPhase == kPursuitPhaseNone) {
            mPursuitPhase = kPursuitPhaseAcquire;
        }
        if (mPursuitPhase == kPursuitPhaseAcquire) {
            mPursuitPhaseTime = static_cast<float>(GetGameTickCount());
        }
        const int32 subStage = mTarget->mWantedState % 10;
        switch (subStage) {
            case 0:
                mPursuitPhase = kPursuitPhaseNone;
                break;
            case 1:
                if (mPursuitPhase > kPursuitPhaseOrderStop && mPursuitPhase != kPursuitPhaseArrest) {
                    mPursuitPhase = kPursuitPhaseAcquire;
                }
                break;
            case 2:
                if (mPursuitPhase > kPursuitPhaseWarn && mPursuitPhase != kPursuitPhaseArrest) {
                    mPursuitPhase = kPursuitPhaseAcquire;
                }
                if (mPursuitPhase == kPursuitPhaseOrderStop) {
                    if (mTarget->mWantedState < 10) {
                        mPursuitPhaseTime = static_cast<float>(GetGameTickCount());
                    }
                    mPursuitPhase = kPursuitPhaseWarn;
                }
                break;
            case 3:
                if (mPursuitPhase > kPursuitPhaseEscalate && mPursuitPhase != kPursuitPhaseArrest) {
                    mPursuitPhase = kPursuitPhaseWarn;
                }
                if (mPursuitPhase < kPursuitPhaseEscalate && mPursuitPhase > kPursuitPhaseAcquire) {
                    mPursuitPhaseTime = static_cast<float>(GetGameTickCount());
                    mPursuitPhase     = kPursuitPhaseEscalate;
                }
                break;
            case 4:
                if (mPursuitPhase < kPursuitPhaseAttack && mPursuitPhase > kPursuitPhaseAcquire) {
                    mPursuitPhase = kPursuitPhaseAttack;
                }
                break;
            default:
                break;
        }

        switch (mPursuitPhase) {
            case kPursuitPhaseAcquire:
                if (CheckTargetVisible() == kVisibilitySeen) {
                    mPursuitPhase = kPursuitPhaseOrderStop;
                }
                break;
            case kPursuitPhaseOrderStop:
                action = 1;
                // ближе 50 м или NaN
                if (!((mTarget->GetTaskPosMatrix().pos - mPose.pos).Length() >= 50.0f) && subStage < 2) {
                    if (mTarget == gViewerInstance->mAttachedVehicle) {
                        PursuitEvent(kPursuitPoliceStop);
                    }
                    ++mTarget->mWantedState;
                }
                break;
            case kPursuitPhaseWarn:
                action = 1;
                if (GetGameTickCount() - mPursuitPhaseTime > 10.0f && mTarget->mWantedState < 10) {
                    if (mTarget == gViewerInstance->mAttachedVehicle) {
                        PursuitEvent(kPursuitPoliceWarnShoot);
                    }
                    ++mTarget->mWantedState;
                }
                break;
            case kPursuitPhaseEscalate:
                if (GetGameTickCount() - mPursuitPhaseTime > 20.0f) {
                    ++mTarget->mWantedState;
                }
                break;
            case kPursuitPhaseAttack:
                action = 2;
                break;
            case kPursuitPhaseArrest:
                action = 3;
                break;
            default:
                break;
        }
    }

    if (mTarget->mWantedState < 30 && mPursuitPhase > kPursuitPhaseOrderStop) {
        // цель медленнее 0.3 или NaN
        if (!(mTarget->GetTask()->mVelocity.Length() >= 0.3) && CheckTargetVisible() == kVisibilitySeen) {
            const Matrix viewerInv = gViewerInstance->mAttachedVehicle->GetTask()->GetPoseInverse();
            const Vector3 rel      = viewerInv.TransformPoint(mPose.pos);
            const double ownSpeed  = mVelocity.Length();
            bool arrest;
            if (rel.y > std::fabs(rel.x) && rel.y > 20.0f && !(ownSpeed >= 3.0f)) {
                arrest = true;
            } else if (!(rel.Length() >= 15.0f)) {
                arrest = true;
            } else {
                arrest = gViewProvider->mTimePassed - mTargetStopTime > 1.0;
            }
            if (arrest) {
                mPursuitPhase = kPursuitPhaseNone;
                if (mTarget == gViewerInstance->mAttachedVehicle) {
                    PursuitEvent(kPursuitArrest);
                }
                action                = -1;
                mTarget->mWantedState = Vehicle::kWantedNone;
                mTarget               = nullptr;
                mTargetTrailer        = nullptr;
                mTargetStopTime       = 0.0f;
            } else {
                mPursuitPhase = kPursuitPhaseArrest;
                action        = 3;
            }
        } else {
            switch (mTarget->mWantedState % 10) {
                case 2:
                    mPursuitPhase = kPursuitPhaseWarn;
                    break;
                case 3:
                    mPursuitPhase = kPursuitPhaseEscalate;
                    break;
                case 4:
                    mPursuitPhase = kPursuitPhaseAttack;
                    break;
                default:
                    break;
            }
            mTargetStopTime = static_cast<float>(gViewProvider->mTimePassed);
        }
    }

    if (mTarget) {
        const int32 stage = mTarget->mWantedState;
        // Невиртуальный вызов, мимо слота 21.
        if (stage > 30 && stage < 40 && mTarget->Vehicle::GetTotalWear() > 0.99) {
            mTarget->mWantedState = Vehicle::kWantedNone;
            mTarget               = nullptr;
            mTargetTrailer        = nullptr;
            action                = -1;
        }
    }

    switch (action) {
        case 3:
            if (mBehaviourState != kCopterArrest) {
                StartArrest(mTarget);
            }
            break;
        case 2:
            if (mBehaviourState != kCopterAttack) {
                StartAttack(mTarget);
            }
            break;
        case 1:
            if (mBehaviourState != kCopterChase) {
                StartChase(mTarget);
            }
            break;
        case -1:
            if (mBehaviourState == kCopterChase || mBehaviourState == kCopterAttack || mBehaviourState == kCopterArrest) {
                SetBehaviourState(kCopterReturn);
            }
            break;
        default:
            break;
    }
}

// 0x566350
int32 VehicleCopterData::CheckTargetVisible() {
    if (!mTarget) {
        mVisibility = kVisibilityNoTarget;
        return kVisibilityNoTarget;
    }
    const double sinceSeen = GetGameTickCount() - mLastSeenTime;
    // Сравнение до округления до float
    if (!(sinceSeen > 1.0)) {
        return mVisibility;
    }
    const float sinceSeenF = static_cast<float>(sinceSeen);

    ColPoint col;
    const Vector3 targetPos = mTarget->GetTaskPosMatrix().pos;
    const int32 hit         = ProbeSweptSegment(mRoom, mPilot.mVehicleTask, 0.0f, &mPose.pos, &targetPos, &col);
    bool seen               = false;
    if ((hit & kColHit) != 0 && col.mHitOwner != nullptr) {
        MovingBox* const hitTask = static_cast<MovingBox*>(col.mHitOwner);
        seen                     = FindVehicleByTask(hitTask) == mTarget || FindVehicleByTask(hitTask) == mTargetTrailer;
    }
    if (!seen) {
        const float targetSpeed = static_cast<float>(mTarget->GetTask()->mVelocity.Length());
        const double ownSpeed   = mVelocity.Length();
        if (sinceSeenF > 60.0f) {
            mVisibility = kVisibilityLostLong;
            return kVisibilityLostLong;
        }
        // порог меньше прошедшего времени или NaN - потеряна
        if (!((ownSpeed + targetSpeed) * 0.2 + 25.0 >= sinceSeenF)) {
            mVisibility = kVisibilityLost;
            return kVisibilityLost;
        }
        // Невидимая цель в пределах порога тоже сбрасывает таймер, поэтому 1 и 2
        // достижимы только при скачке времени.
    }
    mLastSeenTime = static_cast<float>(GetGameTickCount());
    mVisibility   = kVisibilitySeen;
    return kVisibilitySeen;
}

// 0x5661E0
void VehicleCopterData::StartChase(Vehicle* target) {
    if (target) {
        mTarget        = target;
        mTargetTrailer = nullptr;
        SetBehaviourState(kCopterChase);
        mLastSeenTime = static_cast<float>(GetGameTickCount());
    }
}

// 0x566220
void VehicleCopterData::StartAttack(Vehicle* target) {
    if (target) {
        mTarget        = target;
        mTargetTrailer = nullptr;
        SetBehaviourState(kCopterAttack);
    }
}

// 0x566250
void VehicleCopterData::StartArrest(Vehicle* target) {
    if (target) {
        mTarget        = target;
        mTargetTrailer = nullptr;
        SetBehaviourState(kCopterArrest);
    }
}

// 0x567D50
void VehicleCopterData::KeepNearRoad() {
    if (mOnRoute == 0) {
        mWay.PushPos(mRoom->mName, &mPose.pos);
    }
    const RoomId room = GetRoomIdByName(mRoom->mName);
    if (room == RoomId()) {
        if (mBehaviourState != kCopterToRoad) {
            SetBehaviourState(kCopterToRoad);
        }
        return;
    }
    const PositionId pid = GetPositionIdInRoomF(room, mPose.pos);
    if (pid.mRoadId == -1) {
        SetBehaviourState(kCopterToRoad);
        return;
    }
    // Результат не читается.
    LocalRoadParameters roadParams;
    GetRoadParameters(pid, &roadParams);
    const Vector3 road = GetCoordinatesByPosId(pid);

    // дальше 200 м от дороги
    if ((dVector3(road) - dVector3(mPose.pos)).LengthSq() > 40000.0f) {
        const Vector3 lifted = gWorldUp * 10.0f + road;
        const Matrix pose    = Matrix::Translation(lifted.x, lifted.y, lifted.z);
        SetPose(mRoom, &pose);
        SetVelocity(&gZeroVector);
        SetAngularVelocity(&gZeroVector);
        return;
    }
    // ближе ~548 м от дома или NaN
    if (!((dVector3(mHomePos) - dVector3(mPose.pos)).LengthSq() >= 300000.0f)) {
        return;
    }
    BlockBase* const homeRoom = BlockContainer::FindBlockByName(nullptr, GetRoomNameById(mRoomId));
    if (homeRoom) {
        const Matrix pose = Matrix::Translation(mHomePos.x, mHomePos.y, mHomePos.z);
        SetPose(homeRoom, &pose);
        SetVelocity(&gZeroVector);
        SetAngularVelocity(&gZeroVector);
    }
}

// 0x568610
void VehicleCopterData::UpdateGuns() {
    if (mFiring != 0) {
        Fire();
    }
    float sinceShot = static_cast<float>(GetGameTickCount() - mLeftGunTime);
    // правый стрелял позже или NaN
    if (!(mLeftGunTime >= mRightGunTime)) {
        sinceShot = static_cast<float>(GetGameTickCount() - mRightGunTime);
    }
    // NaN во всех сравнениях считается "меньше".
    if (!(sinceShot >= 1.0f)) {
        if (!(sinceShot >= 0.1) || mMuzzleFlash == 0) {
            mMuzzleFlash = 1;
        } else if (!(sinceShot >= 0.2) || mMuzzleFlash == 1) {
            mMuzzleFlash = 2;
        } else if (!(sinceShot >= 0.3) || mMuzzleFlash == 2) {
            mMuzzleFlash = 3;
        } else {
            mMuzzleFlash = 0;
        }
    } else {
        mMuzzleFlash = 0;
    }
    if (!(mLeftGunTime >= mRightGunTime)) {
        BlockRef::SetActiveList(mGunRightKey, mMuzzleFlash);
        BlockRef::SetActiveList(mGunLeftKey, 0);
    } else {
        BlockRef::SetActiveList(mGunRightKey, 0);
        BlockRef::SetActiveList(mGunLeftKey, mMuzzleFlash);
    }
}

// 0x567B40
void VehicleCopterData::Fire() {
    mFiring = 1;
    // кулдаун не вышел или NaN
    if (!(GetGameTickCount() - mLeftGunTime >= 0.14)) {
        return;
    }
    if (!(GetGameTickCount() - mRightGunTime >= 0.14)) {
        return;
    }
    if (!mTarget) {
        mLeftGunTime  = static_cast<float>(GetGameTickCount());
        mRightGunTime = static_cast<float>(GetGameTickCount());
        mFiring       = 0;
        return;
    }
    Vector3 local = mPoseInv.TransformPoint(mTarget->GetTaskPosMatrix().pos);
    // Одно KingRand на выстрел и только по x: пули всегда уходят вбок на
    // 0.2..0.3 x.
    local.x              = static_cast<float>((KingRand() * 1.5259254737998596e-05 + 1.0) * local.x * 0.2);
    const Vector3 offset = local.Normalized() * (2.0f * std::fabs(local.y));
    const Vector3 from   = mPose.pos;
    const Vector3 to     = mPose.TransformPoint(offset);
    FireBullet(mRoom, &from, &to, mPilot.mVehicleTask, 2.0f);
    // при равенстве и NaN стреляет левый ствол
    if (mLeftGunTime > mRightGunTime) {
        mRightGunTime = static_cast<float>(GetGameTickCount());
    } else {
        mLeftGunTime = static_cast<float>(GetGameTickCount());
    }
    mFiring = 0;
}

// 0x561BC0
void VehicleCopterData::UpdateLights() {
    const int32 hour  = static_cast<int32>(gTaskWeather->mDayTime);
    const int32 night = hour > 21 || hour < 6 ? 1 : 0;
    SetCaseSwitch(mStaticLightKey, night);
    SetCaseSwitch(mBlinkLightKey, mBlinkOn != 0 ? 1 : 0);
    const double sinceBlink = GetGameTickCount() - mBlinkTime;
    if (sinceBlink > 0.2) {
        mBlinkOn = 0;
    }
    if (sinceBlink > 1.5) {
        if (mBlinkOn == 0) {
            mBlinkTime = static_cast<float>(GetGameTickCount());
        }
        mBlinkOn = 1;
    }
    SetCaseSwitch(mSearchLightKey, night);
}
