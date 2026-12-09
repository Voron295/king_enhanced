#include "game/tasks/TaskTvCamera.h"

#include "core/GameClock.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/tech/TechData.h"
#include "game/world/CollisionQuery.h"
#include "game/world/RoomRoad.h"
#include "graphics/MirrorObj.h"
#include "math/EngineAxes.h"

#include <cmath>

// Точки трассы для kTvCameraSpot: где срабатывает, поза камеры и имя её комнаты.
// Код их только читает, писателей у счётчика нет.
static Matrix gTvSpotPoses[6]           = {}; // 0x6F66D8
static Vector3 gTvSpotPositions[6]      = {}; // 0x6F67F8
static const char* gTvSpotRoomNames[36] = {}; // 0x6F6840
static int32 gTvSpotCount               = 0;  // 0x6F6A68

TaskTvCamera::TaskTvCamera()
    : Task("tvcamera", TaskPhase::kCamera) {}

TaskTvCamera::~TaskTvCamera() {
    gMirrorObj.ForgetTaskTvCamera(this);
}

BlockRoom* TaskTvCamera::VehicleRoot() const {
    BlockAnmObj* const block = gMirrorObj.GetVehicle()->GetTask();
    return static_cast<BlockRoom*>(block->GetRoot());
}

void TaskTvCamera::Attach(BlockRoom* room, const Matrix* pose) {
    if (gMirrorObj.GetVehicle()) {
        BlockAnmObj* const block = gMirrorObj.GetVehicle()->GetTask();
        block->mSpace->GetMatrix(mVehicleMatrix);
    }
    mOrbitAngle      = 0.0f;
    mCurrentRoom     = room;
    mElapsed         = 0.0f;
    mStartTime       = static_cast<float>(GetGameTickCount());
    mSwitchRequested = 0;
    mCameraMatrix    = *pose;
    mPose            = *pose;
}

void TaskTvCamera::Restart() {
    mOrbitAngle = 0.0f;
    if (!IsActive()) {
        Start();
    }
}

void TaskTvCamera::PlaceAboveVehicle() {
    const Vector3 lift = gWorldUp * 4.0f;
    mPose              = Matrix::Translation(lift.x, lift.y, lift.z) * mVehicleMatrix;
    mOffset            = mPose;
}

void TaskTvCamera::SelectPreset(int32 id) {
    if (!gMirrorObj.GetVehicle()) {
        return;
    }
    mCameraId             = id;
    BlockRoom* const root = VehicleRoot();
    mVehicleMatrix        = gMirrorObj.GetVehicle()->GetTask()->GetMatrix();
    switch (mCameraId) {
        case kTvCameraFixed: {
            const Vector3 p = gWorldFront * 0.1f + gWorldRight * 1.9f + gWorldUp;
            mOffset         = Matrix::Translation(p.x, p.y, p.z);
            mPose           = mOffset * mVehicleMatrix;
            break;
        }
        case kTvCameraFollow: {
            const Vector3 corner = GetMirrorCameraPosForVehicle(gMirrorObj.GetVehicle(), -1);
            mOffset              = Matrix::Translation(static_cast<float>(corner.x + 0.9), static_cast<float>(corner.y + 1.0), corner.z);
            mFollowOffset        = Matrix::Translation(static_cast<float>(corner.x - 0.9), static_cast<float>(corner.y - 2.0), static_cast<float>(corner.z + 2.0));
            mPose                = mFollowOffset * mVehicleMatrix;
            break;
        }
        case kTvCameraOrbit:
            mCameraMatrix = OrbitPose();
            mPose         = mCameraMatrix;
            break;
        case kTvCameraRoadBehind:
        case kTvCameraRoadAhead:
            PlaceAboveVehicle();
            break;
        case kTvCameraSpot: {
            const Vector3 p = gWorldFront * 20.0f + gWorldUp * -0.8f;
            mOffset         = Matrix::RotationX(0.39269906f) * Matrix::RotationZ(3.1415925f) * Matrix::Translation(p.x, p.y, p.z) * mVehicleMatrix;
            mPose           = mOffset;
            break;
        }
        default:
            break;
    }
    Vector3 pos           = mPose.pos;
    BlockRoom* const room = ClipCameraSegment(kColQueryGeometry, gMirrorObj.GetVehicle() ? gMirrorObj.GetVehicle()->GetTask() : nullptr, root, mVehicleMatrix.pos, &pos);
    mPose.pos             = pos;
    Attach(room, &mPose);
}

void TaskTvCamera::SetPose(int32 id, Matrix pose) {
    if (!gMirrorObj.GetVehicle()) {
        return;
    }
    mCameraId             = id;
    BlockRoom* const root = VehicleRoot();
    mVehicleMatrix        = gMirrorObj.GetVehicle()->GetTask()->GetMatrix();
    switch (mCameraId) {
        case kTvCameraFixed:
            mOffset = pose;
            mPose   = mOffset * mVehicleMatrix;
            break;
        case kTvCameraFollow: {
            mOffset              = pose;
            const Vector3 corner = GetMirrorCameraPosForVehicle(gMirrorObj.GetVehicle(), -1);
            mFollowOffset        = Matrix::Translation(static_cast<float>(corner.x - 0.9), static_cast<float>(corner.y - 2.0), static_cast<float>(corner.z + 2.0));
            mPose                = mFollowOffset * mVehicleMatrix;
            break;
        }
        case kTvCameraOrbit:
            mCameraMatrix = OrbitPose();
            mPose         = mCameraMatrix;
            break;
        case kTvCameraRoadBehind:
        case kTvCameraRoadAhead:
            PlaceAboveVehicle();
            break;
        case kTvCameraSpot:
            mOffset = pose;
            mPose   = pose;
            break;
        default:
            break;
    }
    Vector3 pos           = mPose.pos;
    BlockRoom* const room = ClipCameraSegment(kColQueryGeometry, gMirrorObj.GetVehicle() ? gMirrorObj.GetVehicle()->GetTask() : nullptr, root, mVehicleMatrix.pos, &pos);
    mPose.pos             = pos;
    Attach(room, &mPose);
}

void TaskTvCamera::UpdatePresetSwitch() {
    const int32 cameraMode = gMirrorObj.GetCameraMode();
    if (cameraMode == 0) {
        return;
    }
    if (mCameraId != kTvCameraSpot && cameraMode == 1) {
        for (int32 i = 0; i < gTvSpotCount; ++i) {
            // NaN-дистанция тоже срабатывает
            if (!((mVehicleMatrix.pos - gTvSpotPositions[i]).Length() >= 20.0f)) {
                mCameraId = kTvCameraSpot;
                mOffset   = gTvSpotPoses[i];
                mPose     = gTvSpotPoses[i];
                Attach(static_cast<BlockRoom*>(BlockContainer::FindBlockByName(nullptr, gTvSpotRoomNames[i])), &mPose);
                return;
            }
        }
    }
    if (mSwitchRequested == 0) {
        return;
    }
    mSwitchRequested = 0;
    switch (mCameraId) {
        case kTvCameraFixed:
            SelectPreset(kTvCameraOrbit);
            break;
        case kTvCameraFollow:
            SelectPreset(kTvCameraRoadAhead);
            break;
        case kTvCameraOrbit:
        case kTvCameraSpot:
            SelectPreset(kTvCameraFollow);
            break;
        case kTvCameraRoadBehind:
            SelectPreset(kTvCameraFixed);
            break;
        case kTvCameraRoadAhead:
            SelectPreset(kTvCameraRoadBehind);
            break;
        default:
            break;
    }
}

Matrix TaskTvCamera::FollowPose() {
    Vector3 step = mFollowOffset.pos - mOffset.pos;
    step.x       = static_cast<float>(step.x * 0.92);
    step.y       = static_cast<float>(step.y * 0.97);
    step.z       = static_cast<float>(step.z * 0.97);
    // NaN-длина тоже считается прибытием
    if (!(step.Length() >= 0.1) && gMirrorObj.GetCameraMode() == 1) {
        mSwitchRequested = 1;
    }
    mFollowOffset = Matrix::Translation(step.x, step.y, step.z) * mOffset;
    return mFollowOffset * mVehicleMatrix;
}

Matrix TaskTvCamera::OrbitPose() {
    const double swing = std::sin((GetGameTickCount() - mStartTime) * 0.05f);
    const float speed  = static_cast<float>(std::fabs(swing) * swing * 0.31415926);
    mOrbitAngle        = static_cast<float>(WrapAnglePi(static_cast<float>(GetClampedFrameDt() * speed + mOrbitAngle)));
    return Matrix::RotationX(static_cast<float>(-std::atan2(0.3333333333333334, 1.0))) * Matrix::Translation(0.0f, -10.0f, 3.3333333f) * Matrix::RotationZ(mOrbitAngle) * Matrix::Translation(mVehicleMatrix.pos.x, mVehicleMatrix.pos.y, mVehicleMatrix.pos.z);
}

Matrix TaskTvCamera::RoadPose() {
    RoadList* const roads = mCurrentRoom->GetRoads();
    if (!roads) {
        if (gMirrorObj.GetMode() != 2) {
            mSwitchRequested = 1;
        }
        return mPose;
    }
    double dist;
    int32 segment;
    RoomRoad* const road = roads->FindNearestRoad(mVehicleMatrix, dist, segment, nullptr, 0xFFFF, nullptr);
    if (!road) {
        mSwitchRequested = 1;
        return mPose;
    }
    if (segment < 0) {
        segment = -1 - segment;
    }
    Vector3 tangent;
    Vector3 dir = *road->GetDirection(tangent, mVehicleMatrix, segment);
    dir.z       = 0.0f;
    dir.Normalize();

    mOffset = mVehicleMatrix;
    if (mCameraId == kTvCameraRoadBehind) {
        const Vector3 back = dir * -10.0f;
        mOffset.MultiplyInPlace(Matrix::Translation(back.x, back.y, back.z));
    }
    if (mCameraId == kTvCameraRoadAhead) {
        const Vector3 ahead = dir * 8.0f;
        mOffset.MultiplyInPlace(Matrix::Translation(ahead.x, ahead.y, ahead.z));
    }

    ColPoint probe;
    probe.mMatrix       = gIdentityMatrix;
    const Vector3 reach = gWorldUp * 20.0f;
    probe.mHitOwner     = nullptr;
    probe.mRadius       = 0.0f;
    probe.mSegStart     = mOffset.pos + reach;
    probe.mSegEnd       = mOffset.pos - reach;
    if ((mCurrentRoom->ProcessColPoint(kColQueryGeometry, probe) & kColHit) != 0) {
        mOffset.pos.z = probe.mHitPoint.z + (mCameraId == kTvCameraRoadBehind ? 6.0f : 2.0f);
    } else {
        mOffset.pos.z = mPose.pos.z;
    }
    return mOffset;
}

Matrix TaskTvCamera::AimAtVehicle(const Matrix& from) const {
    const Vector3 local = from.GetInverse().TransformPoint(mVehicleMatrix.pos);
    float yaw;
    float pitch;
    ExtractYawPitch(local, &yaw, &pitch);
    const float tilt = static_cast<float>(pitch - 1.5707963);
    const float turn = static_cast<float>(yaw - 1.5707963);
    return Matrix::RotationX(-tilt) * Matrix::RotationZ(turn) * from;
}

void TaskTvCamera::OnCamera() {
    if (!gMirrorObj.GetVehicle()) {
        return;
    }
    mVehicleMatrix         = gMirrorObj.GetVehicle()->GetTask()->GetMatrix();
    const MirrorView& view = gMirrorObj.GetView();
    if (view.side != MirrorSide::None) {
        mCameraId = kTvCameraFixed;
        mOffset   = GetMirrorCameraOffset(view.cameraPos);
    }
    if (mCameraId != kTvCameraSpot) {
        mCurrentRoom = VehicleRoot();
    }
    UpdatePresetSwitch();
    mElapsed = static_cast<float>(mElapsed + gMirrorObj.GetTheGame()->mGlobalRate);

    // NaN-время заготовку не переключает
    Matrix pose;
    switch (mCameraId) {
        case kTvCameraSpot:
            pose = AimAtVehicle(mOffset);
            if (mElapsed > 10.0f && gMirrorObj.GetCameraMode() == 1) {
                mSwitchRequested = 1;
            }
            break;
        case kTvCameraOrbit:
            pose = OrbitPose();
            if (mElapsed > 15.0f && gMirrorObj.GetCameraMode() == 1) {
                mSwitchRequested = 1;
            }
            break;
        case kTvCameraFixed:
            pose = mOffset * mVehicleMatrix;
            if (mElapsed > 7.0f && gMirrorObj.GetCameraMode() == 1) {
                mSwitchRequested = 1;
            }
            break;
        case kTvCameraFollow:
            pose = FollowPose();
            break;
        case kTvCameraRoadBehind:
        case kTvCameraRoadAhead:
            pose = RoadPose();
            if (mElapsed > 10.0f && gMirrorObj.GetCameraMode() == 1) {
                mSwitchRequested = 1;
            }
            break;
        default:
            break;
    }

    MovingBox* const owner = gMirrorObj.GetVehicle() ? gMirrorObj.GetVehicle()->GetTask() : nullptr;
    if (mCameraId == kTvCameraOrbit || mCameraId == kTvCameraRoadBehind || mCameraId == kTvCameraRoadAhead || mCameraId == kTvCameraFollow) {
        const Vector3 corner = GetMirrorCameraPosForVehicle(gMirrorObj.GetVehicle(), 1);
        Vector3 target       = mVehicleMatrix.pos + corner;
        mCurrentRoom         = FindUnobstructedCameraPos(owner, mCurrentRoom, &mVehicleMatrix, &target, &pose.pos, nullptr);
    } else if (mCameraId == kTvCameraFixed) {
        mCurrentRoom = ClipCameraSegment(kColQueryGeometry, owner, mCurrentRoom, mVehicleMatrix.pos, &pose.pos);
    }

    if (mCameraId == kTvCameraOrbit || mCameraId == kTvCameraRoadBehind || mCameraId == kTvCameraRoadAhead) {
        mCameraMatrix = AimAtVehicle(pose);
    } else {
        mCameraMatrix = pose;
    }
    mPose = mCameraMatrix;
    gMirrorObj.SetRoomBlock(mCurrentRoom, &mCameraMatrix);
}

Matrix GetMirrorCameraOffset(const Vector3& pos) {
    return Matrix::RotationZ(3.14159274f) * Matrix::Translation(pos.x, pos.y, pos.z);
}

Vector3 GetMirrorCameraPosForVehicle(Vehicle* veh, int32 side) {
    const TechData& tech = gTechData[veh->mTechId];
    return side == -1 ? tech.mTvCameraRightCorner : tech.mTvCameraPos[side];
}

BlockRoom* ClipCameraSegment(int32 flags, MovingBox* owner, BlockRoom* room, Vector3 from, Vector3* to) {
    ColPoint probe;
    if (!room) {
        return nullptr;
    }
    probe.mMatrix      = gIdentityMatrix;
    probe.mSegStart    = from;
    probe.mSegEnd      = *to;
    probe.mHitOwner    = nullptr;
    probe.mRadius      = 0.3f;
    probe.mRoomBlock   = room;
    probe.mQueryObject = owner;
    for (int32 attempt = 0;; ++attempt) {
        if ((room->ProcessColPoint(flags | kColQuerySweep, probe) & kColHit) == 0) {
            *to = probe.mSegEnd;
            return probe.mRoomBlock;
        }
        if (attempt == 9) {
            *to = probe.mSegStart;
            return room;
        }
        const Vector3 push = probe.mMatrix.GetInverse().TransformPoint(probe.mHitNormal * probe.mRadius);
        probe.mRoomBlock   = room;
        probe.mSegEnd      = probe.mHitPoint + push * 1.01f;
    }
}

namespace {

// 0x67E18C - сторона облёта препятствия (1 - угол растёт), помнится между вызовами.
int32 gCamOrbitSide     = 1;
int32 gCamOrbitSidePrev = 1;

// 0x5990B0 - коллизия отрезка камеры: соседи владельца (кроме ignore), объекты и дороги
// комнаты, сама комната; при переходе в другую комнату - её объекты и дороги. Владелец
// на null не проверяется.
int32 TraceCameraCollision(BlockRoom* room, ColPoint& probe, MovingBox* owner, MovingBox* ignore) {
    for (int32 i = 0; i < 6; ++i) {
        MovingItem* const neighbour = owner->mNeighbours[i];
        if (!neighbour) {
            break;
        }
        if (neighbour != ignore) {
            const int32 hit = static_cast<BlockAnmObj*>(neighbour)->ProcessColPoint(kColQueryGeometry | kColQuerySweep, probe);
            if (hit != 0) {
                return hit;
            }
        }
    }
    if (BlockBase* const objects = FindObjCollisionBlock(room)) {
        const int32 hit = objects->ProcessColPoint(kColQueryGeometry | kColQuerySweep, probe);
        if (hit != 0) {
            return hit;
        }
    }
    if (BlockBase* const roads = FindRoadCollisionBlock(room)) {
        const int32 hit = roads->ProcessColPoint(kColQueryGeometry | kColQuerySweep, probe);
        if (hit != 0) {
            return hit;
        }
    }
    const int32 roomHit = room->ProcessColPoint(0, probe);
    if ((roomHit & kColHitRoom) == 0) {
        return roomHit;
    }
    if (BlockBase* const objects = FindObjCollisionBlock(probe.mRoomBlock)) {
        const int32 hit = objects->ProcessColPoint(kColQueryGeometry | kColQuerySweep, probe);
        if (hit != 0) {
            return roomHit | hit;
        }
    }
    if (BlockBase* const roads = FindRoadCollisionBlock(probe.mRoomBlock)) {
        const int32 hit = roads->ProcessColPoint(kColQueryGeometry | kColQuerySweep, probe);
        if (hit != 0) {
            return roomHit | hit;
        }
    }
    return roomHit;
}

// Точка попадания, вытолкнутая из стены на радиус пробы (в мир переводится вся
// сумма)
Vector3 PushOutOfWall(const ColPoint& probe) {
    return probe.mMatrix.GetInverse().TransformPoint(probe.mHitPoint + probe.mHitNormal * probe.mRadius * 1.01f);
}

// До 10 попыток довести отрезок пробы до свободной точки; mMatrix между
// попытками не сбрасывается
BlockRoom* SweepToFreePoint(BlockRoom* room, ColPoint& probe, MovingBox* owner, MovingBox* ignore, Vector3* out) {
    for (int32 attempt = 0;; ++attempt) {
        if ((TraceCameraCollision(room, probe, owner, ignore) & kColHit) == 0) {
            *out = probe.mSegEnd;
            return probe.mRoomBlock;
        }
        if (attempt == 9) {
            *out = probe.mSegStart;
            return room;
        }
        probe.mSegEnd    = PushOutOfWall(probe);
        probe.mRoomBlock = room;
    }
}

} // namespace

BlockRoom* FindUnobstructedCameraPos(MovingBox* owner, BlockRoom* room, Matrix* vehicleMatrix, Vector3* target, Vector3* out, MovingBox* ignore) {
    ColPoint probe;
    probe.mMatrix    = gIdentityMatrix;
    probe.mSegStart  = vehicleMatrix->pos;
    probe.mSegEnd    = *target;
    probe.mHitOwner  = nullptr;
    probe.mRadius    = 0.3f;
    probe.mRoomBlock = room;
    // Отрезок машина - target; ignore здесь ещё не исключается
    for (int32 attempt = 0;; ++attempt) {
        if ((TraceCameraCollision(room, probe, owner, ignore) & kColHit) == 0) {
            break;
        }
        if (attempt == 9) {
            probe.mSegEnd    = probe.mSegStart;
            probe.mRoomBlock = room;
            break;
        }
        probe.mSegEnd    = PushOutOfWall(probe);
        probe.mRoomBlock = room;
    }

    if (ignore) {
        probe.mQueryObject = ignore;
    }
    probe.mSegStart            = probe.mSegEnd;
    BlockRoom* const startRoom = probe.mRoomBlock;

    // Желаемая точка камеры в осях машины: облёт по кругу радиуса dist на её высоте
    const Vector3 local = vehicleMatrix->GetInverse().TransformDir(*out - *target);
    const double dist   = Vector3 {local.x, local.y, 0.0f}.Length();
    const Vector3 dir   = Vector3 {-local.x, -local.y, -0.0f}.Normalized();
    double cosAngle     = static_cast<double>(dir.z) * gWorldFront.z + static_cast<double>(dir.y) * gWorldFront.y + static_cast<double>(dir.x) * gWorldFront.x;
    // NaN уходит в -1
    if (cosAngle > 1.0) {
        cosAngle = 1.0;
    } else if (!(cosAngle >= -1.0)) {
        cosAngle = -1.0;
    }
    double startYaw = std::acos(cosAngle);
    if (!(local.x >= 0.0f)) {
        startYaw = -startYaw;
    }
    double pitch        = 0.0;
    double yaw          = startYaw;
    const Vector3 orbit = {0.0f, static_cast<float>(-dist), local.z};

    Vector3 candidates[10];
    Vector3 lastHitEnd;
    for (int32 step = 0; step < 10; ++step) {
        probe.mMatrix        = gIdentityMatrix;
        const Vector3 tilted = Matrix::RotationX(static_cast<float>(pitch)).TransformPoint(orbit);
        const Vector3 turned = Matrix::RotationZ(static_cast<float>(yaw)).TransformPoint(tilted);
        probe.mSegEnd        = probe.mSegStart + vehicleMatrix->TransformDir(turned);
        if ((TraceCameraCollision(startRoom, probe, owner, ignore) & kColHit) == 0) {
            if (step == 0) {
                *out = probe.mSegEnd;
                return probe.mRoomBlock;
            }
            BlockRoom* const freeRoom = probe.mRoomBlock;
            probe.mSegStart           = probe.mSegEnd;
            probe.mSegEnd             = lastHitEnd;
            return SweepToFreePoint(freeRoom, probe, owner, ignore, out);
        }
        lastHitEnd           = probe.mSegEnd;
        const Matrix toWorld = probe.mMatrix.GetInverse();
        candidates[step]     = toWorld.TransformPoint(probe.mHitPoint);
        if (step == 9) {
            // Самый дальний от машины кандидат; NaN не выигрывает
            int32 best        = 0;
            double bestLength = (probe.mSegStart - candidates[0]).Length();
            for (int32 i = 1; i < 10; ++i) {
                const double length = (probe.mSegStart - candidates[i]).Length();
                if (length > bestLength) {
                    bestLength = length;
                    best       = i;
                }
            }
            probe.mRoomBlock = startRoom;
            probe.mSegEnd    = candidates[best];
            return SweepToFreePoint(startRoom, probe, owner, ignore, out);
        }

        const Vector3 normal = toWorld.TransformDir(probe.mHitNormal);
        // Сторона облёта - по стартовому углу, а не по текущему. У осей (0, +-pi/2, +-pi) и при NaN -
        // прошлый выбор
        int32 side;
        if (!(std::fabs(startYaw) >= 0.031415926) || !(std::fabs(startYaw - 1.5707963) >= 0.031415926) || !(std::fabs(startYaw - 3.1415926) >= 0.031415926) || !(std::fabs(startYaw + 3.1415926) >= 0.031415926) || !(std::fabs(startYaw + 1.5707963) >= 0.031415926)) {
            side = gCamOrbitSide;
        } else {
            side = (startYaw < 0.0 && startYaw > -1.5707963) || (startYaw > 1.5707963 && startYaw < 3.1415926);
        }
        gCamOrbitSidePrev = side;
        gCamOrbitSide     = side;
        // Пол и потолок - наклон, стена - поворот; NaN - вниз
        if (normal.z > 0.75) {
            pitch -= 0.078539815;
        } else if (!(normal.z >= -0.75)) {
            pitch += 0.078539815;
        } else {
            yaw = side ? yaw + 0.15707963 : yaw - 0.15707963;
        }
        if (yaw > 3.1415926) {
            yaw -= 6.2831852;
        }
        if (!(yaw >= -3.1415926)) {
            yaw += 6.2831852;
        }
        probe.mRoomBlock = startRoom;
    }
    return nullptr;
}
