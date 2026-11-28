#pragma once
#include "core/common.h"
#include "game/vehicle/NetVehIn.h"

#include <memory>

class Vector3;
class Vehicle;
struct VehicleFlameLamp;

// Пожар машины, подобъект Vehicle. Состояние живёт в NetVehIn и синхронизируется по сети:
// kFireNone - нет, kFireSmoulder и kFireFlame - горит (kFireFlame - с лампой пламени),
// kFireBurntOut - сгорела, kFireExtinguished - потушена.
struct VehicleFire {
    int mBurstLevel {};                       // +0x00 - уровень последней вспышки FlameBurst; Update гасит, пока машина не горит
    float mIgniteTime {};                     // +0x04 - GetGameTickCount() на возгорании
    float mExtinguishTime {};                 // +0x08 - на тушении
    float mBurnoutTime {};                    // +0x0C - на выгорании
    std::unique_ptr<VehicleFlameLamp> mFlame; // +0x10 - лампа пламени состояния 2
    NetVehIn* mNetState {};                   // +0x14 - сетевой снимок машины-владельца, либо 0
    Vehicle* mOwner {};                       // +0x18

    // 0x549820
    VehicleFire();
    ~VehicleFire();
    // 0x549840 - привязка к машине (nullptr - отвязать).
    void Reset(Vehicle* owner);

    // 0x549B80 - состояние пожара NetVehIn::mFireState. У отвязанного блока (mNetState == 0) звать
    // нельзя.
    int32 GetFireState() const { return mNetState->mFireState; }
    int32 IsBurning() const { return mNetState->mFireState == NetVehIn::kFireSmoulder || mNetState->mFireState == NetVehIn::kFireFlame; }

    // 0x549B90 - такт пожара: позиция пламени, выгорание через gVehicleFireDuration, сброс
    // "потушена" через 5 c, время в состоянии.
    void Update();
    // 0x549890 - поджечь (из состояния 0); у цистерны (trailer_type 3) - задача взрыва
    // TaskBlowProcessTank.
    void Ignite();
    // 0x5498F0 - поджечь с пламенем (из состояния 0 в состояние 2): у цистерны - задача взрыва,
    // затем лампа пламени в точке flame_place с яркостью по массе машины.
    void IgniteWithFlame();
    // 0x549B20 - потушить горящую машину.
    void Extinguish();
    // 0x549F80 - дым пожара по времени в состоянии: возврат - частота, *spread - разброс, *heat -
    // плотность.
    double GetSmokeParams(float* spread, float* heat) const;
    // 0x549DF0 - вспышка пламени уровня level (только выше прошлой): TaskBlow в точке flame_place
    // и, вне реплея и сети, урон RestoreAllWear(-0.4).
    void FlameBurst(int32 level);

private:
    void SetFireState(int32 state) { mNetState->mFireState = state; }
    void SetFireElapsed(float t) { mNetState->mFireElapsed = t; }
    float GetFireElapsed() const { return mNetState->mFireElapsed; }
};

// Пожар машины за кадр: такт горения, огонь от горящих соседей, расход кривых и
// повреждение системы 12 после 5 c горения.
void UpdateVehicleFire(Vehicle* veh);

// 0x549510 - callback взрыва цистерны (пока она горит): mode 0 - толчок вниз в точке
// localPoint (оси цистерны), mode 1 - потушить.
void VehicleTankBlowCallback(const Vector3* localPoint, int32 mode, Vehicle* vehicle);
