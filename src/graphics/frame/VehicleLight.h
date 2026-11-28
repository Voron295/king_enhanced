#pragma once
#include "core/common.h"
#include "math/Vector3.h"

// Источник машины для отложенного освещения: точка и оси в мире
struct VehicleLight {
    enum class Kind : uint8 {
        LowBeam,
        HighBeam,
        Stop,
        Reverse,
    };
    Kind mKind {};
    Vector3 mPosition {};
    // Ось луча; "вверх" и "вправо" машины задают ориентацию профиля фары
    Vector3 mDirection {};
    Vector3 mUp {};
    Vector3 mRight {};
    const char* mName {};
    // Номер точки огня в техданных (TechData::mHeadlight): у фар 0 - левая, 1 - правая
    uint8 mSlot {};
};
