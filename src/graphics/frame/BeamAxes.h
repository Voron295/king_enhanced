#pragma once
#include "math/Vector3.h"

struct VehicleLight;

// Оси луча фары в мире: ось, наклонённая вниз на tilt (радианы), "вверх" поперёк
// неё и "вправо" со стороной машины; side - знак правой стороны
// относительно cross(mAxis, mUp)
struct BeamAxes {
    Vector3 mAxis {};
    Vector3 mUp {};
    Vector3 mRight {};
    float mSide {};

    static BeamAxes From(const VehicleLight& light, float tilt);
};
