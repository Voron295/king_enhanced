#include "graphics/TreeLampGrid.h"

#include "math/Vector3.h"

// 0 вне радиуса, иначе (r^2 - distXY^2) / (0.25*r^2) с клампом сверху в 1.
double TreeLamp::Intensity(const Vector3* pos) const {
    double r2    = (double)radius * radius;
    double dx    = (double)x - pos->x;
    double dy    = (double)y - pos->y;
    double dist2 = dx * dx + dy * dy;
    if (r2 < dist2) {
        return 0.0;
    }
    double t = (r2 - dist2) / (0.25f * r2);
    if (t > 1.0) {
        return 1.0;
    }
    return t;
}

// sum += 0.3 * вклад (float-аккумулятор), кламп в 1.
double TreeLampGrid::SumLight(const Vector3* pos) const {
    float acc = 0.0f;
    if (!mCount) {
        return acc;
    }
    for (uint32 i = 0; i < mCount; ++i) {
        acc = (float)(0.30000001f * mLamps[i].Intensity(pos) + acc);
    }
    if (acc > 1.0f) {
        return 1.0f;
    }
    return acc;
}
