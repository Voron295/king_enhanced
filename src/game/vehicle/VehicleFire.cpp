#include "game/vehicle/VehicleFire.h"

#include "audio/Sound.h"
#include "core/GameClock.h"
#include "game/ai/Player.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/economy/Service.h"
#include "game/economy/VehicleOrders.h"
#include "game/effects/AEffects.h"
#include "game/effects/blasts/TaskBlow.h"
#include "game/effects/blasts/TaskBlowProcessTank.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleFlameLamp.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/wear/VehicleRepair.h"
#include "math/EngineAxes.h"
#include "ui/Locale.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/ingame/InGameMenu.h"

#include <cmath>

VehicleFire::VehicleFire()  = default;
VehicleFire::~VehicleFire() = default;

// 0x549840 - привязка подобъекта к машине-владельцу.
void VehicleFire::Reset(Vehicle* owner) {
    mBurstLevel = 0;
    mOwner      = owner;
    mNetState   = nullptr;
    if (owner) {
        mNetState                   = &owner->mNetVehIn;
        owner->mNetVehIn.mFireState = NetVehIn::kFireNone;
    }
    mFlame.reset();
}

void VehicleFire::Update() {
    float elapsed = 0.0f;
    if (IsBurning()) {
        elapsed = static_cast<float>(GetGameTickCount() - mIgniteTime);
        if (GetFireState() == NetVehIn::kFireFlame && mFlame) {
            const MovingBox* const box = mOwner->GetTask();
            const Vector3 bodyFlame    = box->mBodyMatrixInv.TransformPoint(gTechData[mOwner->mTechId].mFlamePlace);
            mFlame->Update(mOwner->GetTaskPosMatrix().TransformPoint(bodyFlame), -1.0f);
        }
        // NaN-время не выжигает
        if (elapsed > gVehicleFireDuration) {
            SetFireState(NetVehIn::kFireBurntOut);
            mBurnoutTime = static_cast<float>(GetGameTickCount());
            mFlame.reset();
        }
    } else {
        mBurstLevel = 0;
    }
    if (GetFireState() == NetVehIn::kFireExtinguished) {
        elapsed = static_cast<float>(GetGameTickCount() - mExtinguishTime);
        // NaN-время не сбрасывает
        if (elapsed > 5.0f) {
            SetFireState(NetVehIn::kFireNone);
        }
    }
    if (IsBurning()) {
        elapsed = static_cast<float>(GetGameTickCount() - mIgniteTime);
    }
    if (GetFireState() == NetVehIn::kFireExtinguished) {
        elapsed = static_cast<float>(GetGameTickCount() - mExtinguishTime);
    }
    if (GetFireState() == NetVehIn::kFireBurntOut) {
        elapsed = static_cast<float>(GetGameTickCount() - mBurnoutTime);
    }
    SetFireElapsed(elapsed);
}

void VehicleFire::Ignite() {
    if (GetFireState() != NetVehIn::kFireNone) {
        return;
    }
    SetFireState(NetVehIn::kFireSmoulder);
    mIgniteTime = static_cast<float>(GetGameTickCount());
    if (gTechData[mOwner->mTechId].mTrailerType == kTrailerTypeTank) {
        CreateTankBlowTask(mOwner, VehicleTankBlowCallback);
    }
}

void VehicleFire::IgniteWithFlame() {
    if (GetFireState() != NetVehIn::kFireNone) {
        return;
    }
    if (gTechData[mOwner->mTechId].mTrailerType == kTrailerTypeTank) {
        CreateTankBlowTask(mOwner, VehicleTankBlowCallback);
    }
    SetFireState(NetVehIn::kFireFlame);
    mIgniteTime = static_cast<float>(GetGameTickCount());

    const Vector3 bodyFlame = mOwner->GetTask()->mBodyMatrixInv.TransformPoint(gTechData[mOwner->mTechId].mFlamePlace);
    const Vector3 pos       = mOwner->GetTaskPosMatrix().TransformPoint(bodyFlame);
    const double brightness = std::sqrt((double)mOwner->GetTask()->mBoxMass * 1.0e-4f);
    float intensity         = static_cast<float>(brightness);
    if (brightness > 1.0f) {
        intensity = 1.0f;
    }
    mFlame = std::make_unique<VehicleFlameLamp>(pos, intensity);
}

void VehicleFire::Extinguish() {
    if (!IsBurning()) {
        return;
    }
    SetFireState(NetVehIn::kFireExtinguished);
    mExtinguishTime = static_cast<float>(GetGameTickCount());
    gThatSortNode->GetSubBlockAt(0);
    mFlame.reset();
}

double VehicleFire::GetSmokeParams(float* spread, float* heat) const {
    const float t = GetFireElapsed();
    switch (GetFireState()) {
        case NetVehIn::kFireSmoulder:
            *spread = static_cast<float>(t * 0.6 / (t + 5.0f) + 0.2);
            *heat   = static_cast<float>(t * 0.4 / (t + 20.0f) + 0.6);
            return *spread;
        case NetVehIn::kFireFlame:
            *spread = static_cast<float>(t * 0.8 / (t + 5.0f) + 0.2);
            *heat   = static_cast<float>(t * 0.4 / (t + 20.0f) + 0.6);
            return *spread;
        case NetVehIn::kFireExtinguished:
            *heat   = 0.0f;
            *spread = 1.0f;
            return std::exp(t * t * -1.0f);
        case NetVehIn::kFireBurntOut:
            *spread = 1.0f;
            *heat   = 1.0f;
            return std::exp(t * -0.33333334f);
        default:
            *spread = 0.0f;
            *heat   = 0.0f;
            return 0.0f;
    }
}

void VehicleFire::FlameBurst(int32 level) {
    if (mBurstLevel >= level) {
        return;
    }
    mBurstLevel             = level;
    const Vector3 bodyFlame = mOwner->GetTask()->mBodyMatrixInv.TransformPoint(gTechData[mOwner->mTechId].mFlamePlace);
    Vector3 pos             = mOwner->GetTaskPosMatrix().TransformPoint(bodyFlame);
    InitTaskBlow(&pos, 1);
    if (gMenuControls->GetRecordPlayState() <= kRecordOn && gMenuControls->GetMultiplayerMode() == 0) {
        mOwner->RestoreAllWearBody(-0.4f);
    }
}

void Vehicle::ExtinguishFire(int32 byRepair) {
    if (!mFire.IsBurning()) {
        return;
    }
    if (!byRepair) {
        // Огнетушитель - апгрейд с зарядами в кривой mResponseCurves[Vehicle::kCurveExtinguisher].
        ResponseCurve& extinguisher = mResponseCurves[Vehicle::kCurveExtinguisher];
        // Пустой (и NaN) огнетушитель не тушит
        if (!extinguisher.mIndex || !(extinguisher.Interp() > 0.0f)) {
            return;
        }
        extinguisher.BlendFractionDown(1.0f);
        if (!(extinguisher.Interp() > 0.0f)) {
            ShowSomeMessageToPlayer(GetLocaleString(kStrFireSystem));
        }
    }
    mFire.Extinguish();
    if (gViewerInstance->mAttachedVehicle == this) {
        UpdateSoundWithMenuVolume(gShieldSound, 1.0f);
    }
}

void UpdateVehicleFire(Vehicle* veh) {
    MovingBox* const box = veh->GetTask();
    VehicleFire& fire    = veh->mFire;
    fire.Update();
    if (fire.IsBurning()) {
        const float rate = static_cast<float>(gViewProvider->mGlobalRate / gVehicleFireDuration);
        if (CarVBase* const car = veh->mCarData) {
            car->mRotMomentumCurve.SetFractionClamped(static_cast<float>(car->mRotMomentumCurve.GetFraction() - rate));
            car->mFuelCurve.SetFractionClamped(static_cast<float>(car->mFuelCurve.GetFraction() - rate * 0.2));
        }
        // NaN-время не тушит
        if (gViewProvider->mTimePassed - fire.mIgniteTime > 5.0) {
            veh->ExtinguishFire(0);
            VehCoeff systems[19];
            for (VehCoeff& system : systems) {
                system.mId    = 0;
                system.mCoeff = 1.0;
            }
            if (veh->mPlayerId != gPlayersPool.end()) {
                GetVehicleSystemsState(veh->mPlayerId, systems);
                VehCoeff& damaged = systems[kSystemFireProtection];
                // NaN выключает систему
                if (!(damaged.mCoeff > 0.0) || !((damaged.mCoeff -= 0.25) > 0.0)) {
                    damaged.mId = 0;
                }
                SetVehicleSystemsState(veh->mPlayerId, systems);
            }
        }
        return;
    }

    Vehicle* igniter = nullptr;
    for (int32 i = 0; i < 6; ++i) {
        MovingItem* const item = box->mNeighbours[i];
        if (!item) {
            break;
        }
        Vehicle* const other = VehicleFromContactItem(item);
        // NaN-дистанция обход не обрывает
        if (box->mNeighbourDistSq[i] > 1000.0f) {
            break;
        }
        if (other && other->mFire.IsBurning()) {
            const Vector3 otherFlame = other->GetTaskPosMatrix().TransformPoint(gTechData[other->mTechId].mFlamePlace);
            const Vector3 flame      = box->mPosMatrixA.TransformPoint(gTechData[veh->mTechId].mFlamePlace);
            // NaN поджигает
            if (!((flame - otherFlame).LengthSq() >= 10.0f)) {
                igniter = other;
            }
        }
    }
    if (!igniter) {
        veh->mFireExposureStart = static_cast<float>(GetGameTickCount());
        return;
    }
    // NaN-время не поджигает
    if (GetGameTickCount() - veh->mFireExposureStart > 5.0f) {
        fire.Ignite();
    }
}

void VehicleTankBlowCallback(const Vector3* localPoint, int32 mode, Vehicle* vehicle) {
    if (vehicle->mFire.GetFireState() != NetVehIn::kFireFlame && vehicle->mFire.GetFireState() != NetVehIn::kFireSmoulder) {
        return;
    }
    if (mode == 0) {
        MovingBox* const box    = vehicle->GetTask();
        const Vector3 bodyPoint = box->mBodyMatrixInv.TransformPoint(*localPoint);
        const Vector3 down      = gWorldUp * -1.0f;
        Vector3 velocity        = box->mVelocity + down;
        Vector3 force           = down * box->mBoxMass;
        Vector3 momentum        = box->mAngularMomentum + box->GetPosMatrix().TransformDir(bodyPoint.Cross(force));
        box->SetWMP(&momentum, nullptr);
        box->SetV(&velocity, nullptr);
        Vector3 hit = box->GetPosMatrix().TransformPoint(bodyPoint);
        force *= 25.0f;
        box->ApplyImpulse(&hit, &force);
    } else if (mode == 1) {
        vehicle->mFire.Extinguish();
    }
}
