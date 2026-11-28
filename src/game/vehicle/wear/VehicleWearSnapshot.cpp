#include "game/vehicle/wear/VehicleWearSnapshot.h"

#include "game/vehicle/carv/CarVBase.h"

// 0x546970
void VehicleWearSnapshot::Reset() {
    for (float& zone : mZoneWear) {
        zone = 0.0f;
    }
    for (float& curve : mUpgradeCurves) {
        curve = 1.0f;
    }
    mCargoValue = 1.0f;
    CarVBase::ResetStateSnapshot(&mCarV);
}
