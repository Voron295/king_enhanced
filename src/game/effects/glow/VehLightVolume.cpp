#include "game/effects/glow/VehLightVolume.h"

#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <cmath>

Plane VehLightVolume::MakePlane(const Vector3& normal, const Vector3& point) {
    return {normal, static_cast<float>(-normal.DotD(point))};
}

void VehLightVolume::Build(Vehicle* owner, const Vector3* pos, Vector3 dir, int32 lightId, int32 kind) {
    mOwner   = owner;
    mKind    = kind;
    mLightId = lightId;

    // Прочие kind дают вырожденный объём; вызыватель даёт только 0..2
    Vector3 apex {};
    float spreadV = 0.0f;
    float spreadH = 0.0f;
    switch (kind) {
        case kLampHead:
            apex    = *pos - dir * 0.3f;
            mNear   = 0.05f;
            mFar    = 3.3f;
            spreadH = 0.236f;
            spreadV = 0.236f;
            break;
        case kLampStop:
        case kLampReverse:
            apex    = *pos - dir * 0.25f;
            mNear   = 0.05f;
            mFar    = 1.5f;
            spreadH = 0.8f;
            spreadV = 0.8f;
            break;
        default:
            break;
    }

    Vector3 side = gWorldUp.Cross(dir);
    // Короткая ось и NaN - gWorldRight
    if (side.Length() >= 0.005f) {
        side = side.Normalized();
    } else {
        side = gWorldRight;
    }
    const Vector3 normal = side.Cross(dir).Normalized();

    auto rotate = [](const Vector3& axis, float angle, const Vector3& v) {
        return Matrix::RotationAboutAxis(gZeroVector.x, gZeroVector.y, gZeroVector.z, axis, angle).TransformDir(v);
    };
    mPlanes[0] = MakePlane(rotate(side, spreadV, normal), apex);
    mPlanes[1] = MakePlane(rotate(-side, spreadV, -normal), apex);
    mPlanes[2] = MakePlane(rotate(-normal, spreadH, side), apex);
    mPlanes[3] = MakePlane(rotate(normal, spreadH, -side), apex);
    mPlanes[4] = MakePlane(-dir, *pos + dir * mNear);
    mPlanes[5] = MakePlane(dir, *pos + dir * mFar);
}

int32 VehLightVolume::ClipSegment(const Vector3* a, const Vector3* b, float* t) const {
    float exits[6];
    for (int32 i = 0; i < 6; ++i) {
        const double inA = -(mPlanes[i].normal.DotD(*a) + mPlanes[i].dist);
        const double inB = -(mPlanes[i].normal.DotD(*b) + mPlanes[i].dist);
        // a на грани и NaN - снаружи
        if (!(inA > 0.0)) {
            *t = 0.0f;
            return 0;
        }
        // NaN у b считается выходом
        if (!(inB >= 0.0)) {
            exits[i] = static_cast<float>(inA / (inA - inB));
        } else {
            exits[i] = 1.0f;
        }
    }
    *t = 2.0f;
    for (int32 i = 0; i < 6; ++i) {
        // NaN-доля побеждает
        if (!(exits[i] >= *t)) {
            *t = exits[i];
        }
    }
    return 1;
}

double VehLightVolume::DepthFactor(const Vector3* pos) const {
    const Plane& nearPlane = mPlanes[4];
    const double depth     = std::fabs(nearPlane.normal.DotD(*pos) + nearPlane.dist) / (static_cast<double>(mFar) - mNear);
    // NaN - ноль
    if (depth > 1.0f) {
        return 1.0f;
    }
    if (!(depth >= 0.0f)) {
        return 0.0f;
    }
    return depth;
}
