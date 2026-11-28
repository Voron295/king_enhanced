#pragma once
#include "core/common.h"

// Хендл типа техники - позиция в реестре gEVehicles; -1 - "техники нет".
struct VehicleId {
    int mId;

    VehicleId() { mId = -1; }
    explicit VehicleId(int id) { mId = id; }

    operator int() const { return mId; }
};
