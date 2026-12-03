#include "game/vehicle/Vehicle.h"

#include "core/GameClock.h"
#include "game/ai/Player.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/TheGame.h"
#include "game/effects/particles/TaskParticleSystem.h"
#include "game/effects/particles/WheelSprayParticle.h"
#include "game/vehicle/ClodSettings.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/copter/VehicleCopterData.h"
#include "game/vehicle/tech/TechData.h"
#include "math/EngineAxes.h"
#include "math/dVector3.h"

#include <cmath>

// Тело Vehicle::make_new_Pos

namespace {

bool IsSolidSurface(const ShapeParams* params) {
    return params != nullptr && params->mFlags == 1;
}

} // namespace

// 0x54A310 (слот 14)
int Vehicle::MakeNewPos() {
    MovingBox* const task = GetTask();

    mNetVehIn.mFlags &= ~NetVehIn::kFlagGearShift;
    const float dt = (float)GetClampedFrameDt();
    for (int32 i = 0; i < 4; ++i) {
        mNetVehIn.mSupportOnSolid[i] = 0;
    }
    Matrix pose = task->mPrevPosMatrix;
    task->mBoxFlags |= MovingItem::kBoxRestHandling;
    task->SetOnWheelSuspension(false);

    switch (mVehinMode) {
        case kVehinNothing:
            NewPosFreeFlight(dt, pose);
            break;
        case kVehinCopter:
            NewPosCopter(pose);
            break;
        case kVehinCarV:
        case kVehinCarVLinkExpl: {
            if (mCarData == nullptr) {
                task->MovingItem::MakeNewPos();
                task->TrySetPointWalkMode(MovingBox::kWalkRayCorners);
                return 0;
            }
            mDashSkidIntensity       = 0.0f;
            mNetVehIn.mSkidIntensity = 0.0f;
            mDashSkidPitch           = 0.0f;
            mNetVehIn.mSkidPitch     = 0.0f;
            int32 walkMode;
            if (mCarData->mSaddleOverload != 0 && mCarData->TryReleaseSaddleOverload() == 0) {
                walkMode = NewPosSaddle(dt, pose);
            } else {
                walkMode = NewPosCarV(dt, pose);
                task->SetOnWheelSuspension(true);
                SnapshotCarVHud();
                UpdateSkidIntensity();
            }
            task->TrySetPointWalkMode(walkMode);
            break;
        }
        case kVehinGeomCenter:
            NewPosFarTraffic(pose);
            break;
        case kVehinOther:
            NewPosReplay(pose);
            break;
        default:
            break;
    }

    NewPosCommit(dt, pose);
    UpdateWheelSplashes();
    UpdateWheelVisuals();
    return 0;
}

// R(w, |w|*dt) * mPrevPosMatrix * Translation(v*dt)
Matrix Vehicle::IntegrateBoxPose(float dt) {
    MovingBox* const task = GetTask();
    const Vector3 step    = task->mVelocity * dt;
    const Matrix shift    = Matrix::Translation(step.x, step.y, step.z);
    const Vector3& w      = task->mAngularVelocity;
    const Matrix spin     = Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, w, (float)(w.Length() * dt));
    return (spin * task->mPrevPosMatrix) * shift;
}

void Vehicle::UpdateSpeedSnapshot(const Vector3& velocity) {
    const float speed = (float)velocity.Length();
    mDashSpeed        = speed;
    mNetVehIn.mSpeed  = speed;
}

// L = pose * (w * I)
void Vehicle::UpdateAngularMomentum(const Matrix& pose) {
    MovingBox* const task  = GetTask();
    task->mAngularMomentum = pose.TransformDir(task->mAngularVelocity * task->mInertia);
}

// Режим 0, свободный полёт без физики Car_V
void Vehicle::NewPosFreeFlight(float dt, Matrix& pose) {
    MovingBox* const task = GetTask();
    task->mVelocity += task->mGravity * dt;
    task->TrySetPointWalkMode(MovingBox::kWalkColPoints);
    pose            = IntegrateBoxPose(dt);
    mInPhysicsFresh = 0;
    UpdateSpeedSnapshot(task->mVelocity);
}

// Режим 5, вертолёт
void Vehicle::NewPosCopter(Matrix& pose) {
    VehicleCopterData* const copter = static_cast<VehicleCopterData*>(mCopter);
    if (copter == nullptr) {
        return;
    }
    copter->Run();
    mPoseRoot = copter->mRoom;
    mInPose   = copter->mPose;
    Check_V_len(&mInPose.pos, "in.main#1", 15000.0f);
    pose               = mInPose;
    mInVelocity        = copter->mVelocity;
    mInAngularVelocity = copter->mAngularVelocity;

    MovingBox* const task  = GetTask();
    task->mVelocity        = mInVelocity;
    task->mAngularVelocity = mInAngularVelocity;
    UpdateAngularMomentum(pose);
}

// Режим 2, дальний трафик
void Vehicle::NewPosFarTraffic(Matrix& pose) {
    double halfSum = 0.0f;
    for (int32 i = 0; i < mNumWheelSlots; ++i) {
        halfSum += mSuspTravelMax[i] * 0.5f;
    }
    for (int32 i = 0; i < mNumWheelSlots; ++i) {
        mInSuspTravel[i] = (float)(halfSum / mNumWheelSlots);
    }
    Check_V_len(&mInPose.pos, "in.main#4", 15000.0f);
    pose     = mInPose;
    pose.pos = mInPose.TransformPoint(-mSupportPoint);
    Check_V_len(&mInVelocity, "_Vehicle::make_new_Pos #1", 150.0f);

    MovingBox* const task  = GetTask();
    task->mVelocity        = mInVelocity;
    task->mAngularVelocity = mInAngularVelocity;
    UpdateAngularMomentum(pose);
    task->TrySetPointWalkMode(MovingBox::kWalkRayCorners);
    mInPhysicsFresh = 0;
    UpdateSpeedSnapshot(task->mVelocity);
}

// Режим 3
void Vehicle::NewPosReplay(Matrix& pose) {
    Check_V_len(&mInPose.pos, "in.main#5", 15000.0f);
    pose = mInPose;
    GetTask()->TrySetPointWalkMode(MovingBox::kWalkRayCorners);
    mInPhysicsFresh = 0;
    UpdateSpeedSnapshot(GetTask()->mVelocity);
}

// Перегруз седла не снят; возврат - аргумент TrySetPointWalkMode
int32 Vehicle::NewPosSaddle(float dt, Matrix& pose) {
    MovingBox* const task = GetTask();
    if (mVehinMode == kVehinCarV) {
        task->MakeNewBoxPos(0.0f);
        if (task->mHadContact != 0) {
            LimitSaddlePitch();
        }
        pose            = IntegrateBoxPose(dt);
        mInPhysicsFresh = 0;
        mCarData->SetVelocity(&task->mVelocity);
        mCarData->SetWorldAngularVelocity(&task->mAngularMomentum);
        UpdateSpeedSnapshot(task->mVelocity);
    } else {
        // Режим 4
        Check_V_len(&mInPose.pos, "in.main#2", 15000.0f);
        pose = mInPose;
        Vector3 solverVelocity;
        UpdateSpeedSnapshot(*mCarData->GetSolverLinVelocity(&solverVelocity));
    }
    mDashRpm             = mCarData->mCurrentEngineRpmRaw;
    mNetVehIn.mEngineRpm = mCarData->mCurrentEngineRpmRaw;
    mDashTachRpm         = mCarData->mCurrentEngineRpm;
    mIsShiftingGear      = 0;
    return 0;
}

// Ограничитель тангажа по нормали опоры
void Vehicle::LimitSaddlePitch() {
    MovingBox* const task = GetTask();
    const Vector3 front   = task->mPosMatrixA.TransformDir(gWorldFront);
    // NaN - мимо
    if (!(std::fabs(front.DotD(task->mLastContact.mHitNormal)) > 0.866)) {
        return;
    }
    // Избыток берётся по |front.z|, а не по |dot|
    const double excess = std::fabs(front.z) - 0.866;
    Vector3 correction  = (dVector3(gWorldRight) * excess).ToVector3() * 2.0f;
    // NaN - без разворота
    if (front.z > 0.0f) {
        correction = -correction;
    }
    task->mAngularVelocity = task->mPosMatrixInv.TransformDir(task->mAngularMomentum) / task->mInertia;
    task->mAngularVelocity += correction;
    task->mAngularMomentum = task->mPosMatrixA.TransformDir(task->mAngularVelocity * task->mInertia);
}

// Car_V ведёт машину; возврат - аргумент TrySetPointWalkMode
int32 Vehicle::NewPosCarV(float dt, Matrix& pose) {
    MovingBox* const task = GetTask();
    task->mBoxFlags &= ~MovingItem::kBoxRestHandling;
    mCarData->mCabState.mAbsTractionLimit  = mResponseCurves[Vehicle::kCurveAbs].mIndex;
    mCarData->mCabState.mAbsSteerAssist    = mResponseCurves[Vehicle::kCurveAbs].mIndex;
    mCarData->mCabState.mAbsFitted         = mResponseCurves[Vehicle::kCurveAbs].mIndex != 0 ? 1 : 0;
    mCarData->mCabState.mEffectDecayActive = (GetPlayerFlags(mPlayerId) & AI_Player::kFlagDiscountedTractor) != 0 ? 1 : 0;

    if (mIsUncoupled != 0) {
        if (mCarData->mCabState.mIsPlayerDriven == 0) {
            if (mCarData->mMineHitId != 0 && mCarData->mVehinState == CarVBase::kVehinStateSimple) {
                const Vector3 velocity = mCarData->mMineImpulse / dt;
                const Vector3 point    = task->mPosMatrixInv.TransformPoint(mCarData->mMineHitPos);
                mCarData->mCabState.AddExtForce(point, velocity, gZeroVector);
            }
            UpdateVehinStateByNeighbour();
        }
        mCarData->Run();
    }

    MakeVehIn(mCarData);
    task->mVelocity        = mInVelocity;
    task->mAngularVelocity = mInAngularVelocity;
    task->mGravity         = mGravity;
    Check_V_len(&mInPose.pos, "in.main#3", 15000.0f);
    pose = mInPose;
    UpdateAngularMomentum(pose);
    // NaN - копия повторяется
    if (!((mInPose.pos - task->mPosMatrixA.pos).Length() >= 0.1)) {
        pose = mInPose;
    }
    if (!(mInVelocity.z >= -1.0f)) {
        task->mVelocity = mInVelocity;
    }
    for (int32 i = 0; i < mNumWheels; ++i) {
        const WheelContact& wheel = mCarData->mCurrentWheels[i];
        if (wheel.mHasContact != 0) {
            task->mGroundProbeNormal = wheel.mContactNormal;
            task->mGroundProbePoint  = wheel.mContactPoint;
        }
    }
    return ComputeWalkMode(pose, dt);
}

// 1 разрешает обход точками (TrySetPointWalkMode)
int32 Vehicle::ComputeWalkMode(const Matrix& pose, float dt) {
    MovingBox* const task = GetTask();
    if (task->mHadContact != 0) {
        return 0;
    }
    // NaN -> 0
    if (!(GetGameTickCount() - task->mLastContactTime >= 1.0f)) {
        return 0;
    }
    // NaN -> 0
    if (!(pose.up.z >= 0.6)) {
        return 0;
    }
    MovingItem* const nb = task->mNeighbours[0];
    if (nb == nullptr) {
        return 1;
    }
    const Vector3 dv = task->mVelocity - nb->mBoxVelocity;
    const Vector3 dp = task->mPosMatrixA.pos - nb->mBoxPosMatrix.pos;
    double radius    = (double)nb->mBoxRadius + task->mCollisionRadius;
    // При сближении (и NaN) радиус растёт на путь за кадр
    if (!(dv.DotD(dp) >= 0.0)) {
        radius += dv.Length() * dt;
    }
    // NaN -> 1
    return radius * radius * 1.5 > task->mNeighbourDistSq[0] ? 0 : 1;
}

// Снимок Car_V для HUD и сетевого пакета
void Vehicle::SnapshotCarVHud() {
    const float lateralSpeed      = mCarData->mCurrentForwardSpeed;
    mDashSpeed                    = lateralSpeed;
    mNetVehIn.mSpeed              = lateralSpeed;
    mDashRpm                      = mCarData->mCurrentEngineRpmRaw;
    mNetVehIn.mEngineRpm          = mCarData->mCurrentEngineRpmRaw;
    mDashTachRpm                  = mCarData->mCurrentEngineRpm;
    mDashRedlineRpm               = mCarData->mCurrentRedlineRpm;
    const float travel            = (float)mCarData->mCurrentMaterialTravel;
    mDashOdometer                 = travel;
    mNetVehIn.mOdometer           = travel;
    mDashGear                     = mCarData->mCurrentGearIndex;
    mNetVehIn.mGearIndex          = (uint8)mCarData->mCurrentGearIndex;
    mDashThrottle                 = mCarData->mCurrentThrottle;
    mNetVehIn.mThrottle           = mCarData->mCurrentThrottle;
    const float fuel              = (float)mCarData->mFuelCurve.GetFraction();
    mDashFuel                     = fuel;
    mNetVehIn.mFuelFraction       = fuel;
    const float wear              = (float)Vehicle::GetTotalWear(); // прямой вызов
    mDashTotalWear                = wear;
    mNetVehIn.mTotalWear          = wear;
    mTirePunctureEvent            = mCarData->mTirePunctureEvent;
    mNetVehIn.mTirePunctureEvent  = mCarData->mTirePunctureEvent;
    mBreakdownEvent               = mCarData->mBreakdownEvent;
    mNetVehIn.mBreakdownEvent     = mCarData->mBreakdownEvent;
    mDashEngineState              = mCarData->mCurrentEngineState;
    mDashSnapshotValid            = true;
    mNetVehIn.mEngineState        = mCarData->mCurrentEngineState;
    mIsAutoGearbox                = mCarData->mIsAutoGearbox;
    mNetVehIn.mIsAutoGearbox      = mCarData->mIsAutoGearbox;
    mDashGearboxDamageLevel       = mCarData->mCurrentGearboxDamageLevel;
    mNetVehIn.mGearboxDamageLevel = mCarData->mCurrentGearboxDamageLevel;
    mIsParkingBrakeOn             = mCarData->mIsHandbrakeOn;
    mNetVehIn.mIsParkingBrakeOn   = mCarData->mIsHandbrakeOn;
    mIsShiftingGear               = mCarData->mCurrentShiftDir;
    if (mIsShiftingGear != 0) {
        mNetVehIn.mFlags |= NetVehIn::kFlagGearShift;
    }
}

// Интенсивность визга шин (mDashSkidIntensity) и её тембр (mDashSkidPitch)
void Vehicle::UpdateSkidIntensity() {
    CarVBase* const car  = mCarData;
    int32 contactSlip[8] = {};
    int32 wheelSlip[8]   = {};
    int32 anyContactSlip = 0;
    int32 anyWheelSlip   = 0;
    const int32 count    = gTechData[car->mTechId].mNumWheels;
    for (int32 i = 0; i < count; ++i) {
        const WheelContact& wheel = car->mCurrentWheels[i];
        const bool solid          = wheel.mHasContact != 0 && IsSolidSurface(wheel.mStoredHit.mHitShapeParams);
        contactSlip[i]            = (car->mCurrentWheelAtLimit[i] == 0 && car->mCurrentWheelContactFlag[i] != 0 && solid) ? 1 : 0;
        wheelSlip[i]              = (car->mCurrentWheelAtLimit[i] == 0 && car->mCurrentWheelSlipFlag[i] != 0 && solid) ? 1 : 0;
        anyContactSlip            = (anyContactSlip != 0 || contactSlip[i] != 0) ? 1 : 0;
        anyWheelSlip              = (anyWheelSlip != 0 || wheelSlip[i] != 0) ? 1 : 0;
    }
    // Проход при > 0.5, NaN - мимо
    if (!((anyContactSlip != 0 && car->mCurrentPlanarSpeed > 0.5) || anyWheelSlip != 0)) {
        return;
    }

    float slipCoef[8];
    double slipSum = 0.0f;
    for (int32 i = 0; i < count; ++i) {
        const float angle = std::fabs(car->mCurrentWheelSlipAngle[i]);
        // <= и NaN - линейно
        slipCoef[i] = angle > 0.349f ? 1.0f : angle * 2.8653295f;
        slipSum += (double)contactSlip[i] * slipCoef[i] * 0.3;
    }
    const float base   = (float)slipSum;
    const double pairs = (((double)(contactSlip[1] * contactSlip[0]) * 0.06 + contactSlip[3] * 0.2) + contactSlip[2] * 0.3) * 3.0;
    const double total = ((SkidSpeedFactor(car->mCurrentForwardSpeed) * base + pairs) + (wheelSlip[3] + wheelSlip[2] + wheelSlip[1] + wheelSlip[0]) * 0.15) + base;
    const float level  = (float)total;

    const int32 count2 = gTechData[car->mTechId].mNumWheels;
    if (count2 <= 0) {
        return;
    }
    int32 slipSumWheel   = 0;
    int32 surfaceBalance = 0;
    for (int32 i = 0; i < count2; ++i) {
        if (contactSlip[i] != 0) {
            const int32 surface = car->mCurrentWheels[i].mStoredHit.mHitShapeParams->mParam;
            if (surface == 1 || surface == 5) {
                contactSlip[i] = 1;
            } else if (surface == 2 || surface == 6) {
                contactSlip[i] = -1;
            } else {
                contactSlip[i] = 0;
            }
        }
        slipSumWheel += wheelSlip[i];
        surfaceBalance += contactSlip[i];
    }
    if (surfaceBalance == 0 && slipSumWheel == 0) {
        return;
    }
    const float tone = surfaceBalance < 0 ? 0.7f : 1.0f;
    double intensity = level * 0.3;
    // NaN без клампа
    if (intensity > 1.0f) {
        intensity = 1.0f;
    }
    mDashSkidIntensity       = (float)intensity;
    mNetVehIn.mSkidIntensity = (float)intensity;
    mDashSkidPitch           = tone;
    mNetVehIn.mSkidPitch     = tone;
}

// Фиксация шага, дельта и углы, копия бокса, комья
void Vehicle::NewPosCommit(float dt, const Matrix& pose) {
    MovingBox* const task = GetTask();
    if (mInPhysicsFresh != 0 && mCarData != nullptr) {
        task->mPrevBlock        = mCarData->mRoomHint;
        task->mPrevPosMatrix    = mCarData->mPrevMatrix;
        task->mPrevPosMatrixInv = mCarData->mPrevInvMatrix;
        Check_V_len(&mInVelocity, "_Vehicle::make_new_Pos #2", 150.0f);
        task->mVelocity        = mInVelocity;
        task->mStepTranslation = task->mVelocity * dt;
        for (int32 i = 0; i < mNumWheels; ++i) {
            const int32 impulseLog = mCarData->mWheelImpulseLog[i];
            if (impulseLog == 0) {
                continue;
            }
            Vector3 point   = mInPose.TransformPoint(mCarData->mWheelBasePosSnapshot[i]);
            Vector3 impulse = mInPose.TransformDir(gWorldUp) * (float)impulseLog;
            ApplyImpulse(&point, &impulse); // слот 41
        }
    } else if (task->mHadContact != 0) {
        if (mVehinMode != kVehinCopter && mVehinMode != kVehinCarV) {
            task->mVelocity = mInVelocity;
        }
        Check_V_len(&task->mVelocity, "_Vehicle::make_new_Pos #3", 100.0f);
        task->mStepTranslation = task->mVelocity * dt;
    } else {
        task->mStepTranslation = pose.pos - task->mPrevPosMatrix.pos;
        if (mVehinMode != kVehinGeomCenter && mVehinMode != kVehinCopter && Check_V(&task->mVelocity, 150.0f) != 0) {
            LimitMotionState();
        }
    }

    // Углы шага в field_C58 = (rY, rZ, rX)
    Matrix step = pose * task->mPrevPosMatrixInv;
    step.pos    = gZeroVector;
    float px    = 0.0f;
    float py    = 0.0f;
    float pz    = 0.0f;
    step.GetPosAndRot(&px, &py, &pz, &task->mStepRotation.z, &task->mStepRotation.x, &task->mStepRotation.y);
    task->mStepRotation.x = -task->mStepRotation.x;
    const double absRz    = std::fabs(task->mStepRotation.y);
    // NaN - мёртвая зона
    if (!(absRz >= 0.01)) {
        task->mStepRotation.y = (float)((absRz + 0.001) * task->mStepRotation.y * 100.0);
    }

    task->mBoxVelocity        = task->mVelocity;
    task->mBoxAngularVelocity = task->mAngularVelocity;
    task->mBoxAngularMomentum = task->mAngularMomentum;
    if (mCarData != nullptr && mVehinMode == kVehinCarV && mCarData->mSaddleOverload == 0 && (mFeatureFlags & kFeatureWheelClods) != 0 && gHudFlagBit9 != 0) {
        EmitWheelClods();
    }
}

// Комья грязи из-под буксующих колёс на поверхностях 2/6
void Vehicle::EmitWheelClods() {
    MovingBox* const task = GetTask();
    for (int32 i = 0; i < mNumWheels; ++i) {
        const WheelContact& wheel   = mCarData->mCurrentWheels[i];
        const ShapeParams* const sp = wheel.mStoredHit.mHitShapeParams;
        if (mInWheelSlip[i] == 0 || mVehinMode != kVehinCarV || !IsSolidSurface(sp) || (sp->mParam != 2 && sp->mParam != 6)) {
            mClodSurface[i] = -1;
            continue;
        }
        Matrix frame = task->mPosMatrixA;
        frame.pos    = wheel.mContactPoint;
        if (gTechData[mTechId].mSteeringWheels[i] != 0) {
            frame = Matrix::RotationZ(mCarData->mCurrentSteerAngle) * frame;
        }
        const int32 surface = sp->mParam;
        if (mClodSurface[i] != surface && mClodSurface[i] != -1) {
            mClodSurface[i] = -1;
        }
        if (mClodSurface[i] == -1) {
            mClodStartTime[i] = (float)GetGameTickCount();
            mClodSurface[i]   = surface;
        }
        const double elapsed = GetGameTickCount() - mClodStartTime[i];
        // <= и NaN - корень
        const double ramp = elapsed > 0.8f ? 1.0f : std::sqrt(elapsed * 1.25f);
        const float speed = (float)(ramp + ramp + 0.2);
        if (mInWheelSlip[i] != -1) {
            frame = Matrix::RotationZ(3.1415927f) * frame;
        }
        // Каждая струя занимает узел пула задач; частота ограничена на колесо
        const double now = GetGameTickCount();
        if (now - mClodLastTime[i] < 1.0 / gClodSettings.maxPerSecond && now >= mClodLastTime[i]) {
            continue;
        }
        mClodLastTime[i]  = now;
        const Vector3 dir = frame.TransformDir(gWorldFront) + gWorldUp * 0.3f;
        TaskParticleSystem::Create(frame.pos, dir, speed, mClodSurface[i] != 2 ? 1 : 0);
    }
}

// Плеск и мокрые брызги колёс в детальной физике
void Vehicle::UpdateWheelSplashes() {
    CarVBase* const car = mCarData;
    if (car == nullptr || car->mVehinState != CarVBase::kVehinStateSolver || car->mSaddleOverload != 0) {
        return;
    }
    const Vector3 right = car->mCurrentMatrix.TransformDir(gWorldRight);
    for (int32 i = 0; i < mNumWheels; ++i) {
        const WheelContact& wheel = car->mCurrentWheels[i];
        if (wheel.mHasContact == 0 || car->mCurrentWheelAtLimit[i] != 0) {
            continue;
        }
        Vector3 normal = gWorldUp;
        // Скорость точки колеса: v + R * (w x r)
        const Vector3 wheelVelocity = car->mCurrentMatrix.TransformDir(car->mCurrentRotationVelocity.Cross(car->mCurrentWheelBasePos[i])) + car->mCurrentVelocity;
        const float speed           = (float)wheelVelocity.Length();
        // NaN - вычитание
        if (!(car->mCurrentWheelBasePos[i].x >= 0.0f)) {
            normal -= right;
        } else {
            normal += right;
        }
        normal.Normalize();
        if (wheel.mHasContact == 0) {
            continue;
        }
        int32 flags                 = GetTask()->mIsViewerAttached != 0 ? 2 : 0;
        const ShapeParams* const sp = car->mWheelProbeCache[i].mHitShapeParams;
        if (IsSolidSurface(sp) && (sp->mParam == 4 || sp->mParam == 7 || sp->mParam == 9)) {
            flags |= 1;
        }
        UpdateWheelSplashSound(wheel.mContactPoint, normal, speed, flags);
        EmitWheelSpray(wheel.mContactPoint, GetTask()->mVelocity, normal, flags, car->mWheelNormalForceCoeff);
    }
}

// Руль и колёса для сети и рендера
void Vehicle::UpdateWheelVisuals() {
    const double steerByte = (double)mInSteerAngle / gSteerLimit * 127.0f;
    mNetVehIn.mSteerByte   = (int8)(steerByte > 127.0 ? 127 : steerByte < -127.0 ? -127
                                                                                 : (int32)steerByte);
    mDashSteer             = (float)((double)mInSteerAngle / gSteerLimit);

    for (int32 i = 0; i < mNumWheelSlots; ++i) {
        const double travel          = (double)mInSuspTravel[i] / mSuspTravelMax[i] * 255.0f;
        mNetVehIn.mSuspTravelByte[i] = (uint8)(travel > 255.0 ? 255 : travel < 0.0 ? 0
                                                                                   : (int32)travel);
        if (i < mNumWheels) {
            mNetVehIn.mWheelSpinAngle[i] = mInWheelSpinAngle[i];
        } else if (i - 2 >= 0 && i - 2 < mNumWheels) {
            mNetVehIn.mWheelSpinAngle[i] = (float)(mInWheelSpinAngle[i - 2] + 0.9424777960769379);
        } else if (i - 4 >= 0 && i - 4 < mNumWheels) {
            mNetVehIn.mWheelSpinAngle[i] = (float)(mInWheelSpinAngle[i - 4] - 0.9424777960769379);
        } else {
            mNetVehIn.mWheelSpinAngle[i] = 0.0f;
        }
    }

    for (int32 i = 0; i < mNumWheelSlots; ++i) {
        Matrix& wheel = mWheelMatrices[i];
        wheel         = Matrix::RotationX(mNetVehIn.mWheelSpinAngle[i]);
        if (gTechData[mTechId].mSteeringWheels[i] != 0) {
            const float steer = (float)((double)mNetVehIn.mSteerByte * gSteerLimit * 0.007874015748031496);
            wheel             = wheel * Matrix::RotationZ(steer);
        }
        wheel.pos   = gVehicleNodes[mTechId].mWheelMatrix[i].pos;
        wheel.pos.z = (float)((double)wheel.pos.z - (double)mNetVehIn.mSuspTravelByte[i] * mSuspTravelMax[i] * 0.00392156862745098);
    }
}
