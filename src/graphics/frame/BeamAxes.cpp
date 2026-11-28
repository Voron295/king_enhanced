#include "graphics/frame/BeamAxes.h"

#include "graphics/frame/VehicleLight.h"

#include <cmath>

BeamAxes BeamAxes::From(const VehicleLight& light, float tilt) {
    BeamAxes axes;
    const Vector3 axis  = light.mDirection.Normalized();
    const Vector3 level = (light.mUp - axis * light.mUp.Dot(axis)).Normalized();
    axes.mAxis          = axis * cosf(tilt) - level * sinf(tilt);
    axes.mUp            = level * cosf(tilt) + axis * sinf(tilt);
    axes.mSide          = axes.mAxis.Cross(axes.mUp).Dot(light.mRight) < 0.0f ? -1.0f : 1.0f;
    axes.mRight         = axes.mAxis.Cross(axes.mUp) * axes.mSide;
    return axes;
}
