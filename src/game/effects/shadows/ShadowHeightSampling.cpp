#include "game/effects/shadows/ShadowHeightSampling.h"

#include "game/blocks/collision/ColPoint.h"
#include "math/Plane.h"

#include <cfloat>
#include <cmath>

namespace {

// 2^-23 - порог |n.z| почти вертикальной плоскости
const double kPlaneNzEps = 1.1920928955078125e-07;
// 2^-23 - допуск знака площади в тесте треугольника
const float kFanAreaEps = 1.1920928955078125e-07f;

// 0x57C750 - высота плоскости в точке (x, y); |n.z| <= eps и NaN дают kReflNoGround
double ReflHeightOnPlane(float x, float y, Plane plane) {
    if (!(std::fabs(plane.normal.z) > kPlaneNzEps)) {
        return kReflNoGround;
    }
    return -(((double)plane.normal.x * x + (double)plane.normal.y * y + plane.dist) /
             plane.normal.z);
}

// 0x57C6D0 - высота плоскости грани, переведённой матрицей её пространства
double ReflTransformedPlaneHeight(float x, float y, const Plane* plane, const Matrix* matrix) {
    Plane transformed = *plane;
    matrix->TransformPlane(transformed);
    return ReflHeightOnPlane(x, y, transformed);
}

// 0x57C580 - лежит ли (x, y) в треугольнике веера. Три знака площади, каждый округляется
// до float: area0 - из double-разностей, area1 - из разностей, уже округлённых до float,
// area2 - z креста (P - V2) x (V0 - V2). Отказ только при упорядоченном > eps
int ReflPointInFanTriangle(float x, float y, const float* tx, const float* ty) {
    const float area0 = (float)(((double)ty[1] - ty[0]) * ((double)x - tx[0]) -
                                ((double)y - ty[0]) * ((double)tx[1] - tx[0]));

    const float p1x   = (float)((double)x - tx[1]);
    const float p1y   = (float)((double)y - ty[1]);
    const float e12x  = (float)((double)tx[2] - tx[1]);
    const float e12y  = (float)((double)ty[2] - ty[1]);
    const float area1 = (float)((double)p1x * e12y - (double)p1y * e12x);

    const float e02x  = (float)((double)tx[0] - tx[2]);
    const float e02y  = (float)((double)ty[0] - ty[2]);
    const float p2x   = (float)((double)x - tx[2]);
    const float p2y   = (float)((double)y - ty[2]);
    const float area2 = (float)((double)p2x * e02y - (double)p2y * e02x);

    if (area0 > kFanAreaEps) {
        return 0;
    }
    if (area1 > kFanAreaEps) {
        return 0;
    }
    if (area2 > kFanAreaEps) {
        return 0;
    }
    return 1;
}

} // namespace

// 0x57C7C0 - найти треугольник веера, накрывающий (x, y), и взять высоту его плоскости.
// Возврат 0/1; при 1 высота лежит в *out
int ReflFanSampleHeight(float* out, float x, float y, const float* fanX, const float* fanY, const Plane* const* planes, const Matrix* const* matrices, uint32 count) {
    for (uint32 i = 0; i < count; ++i) {
        if (ReflPointInFanTriangle(x, y, fanX + 3 * i, fanY + 3 * i)) {
            *out = (float)ReflTransformedPlaneHeight(x, y, planes[i], matrices[i]);
            return 1;
        }
    }
    return 0;
}

// 0x57C790 - высота бесконечной плоскости (ShapeData типа 5). y в формулу не входит:
// -((x*n.x + d + n.y) / n.z) прибавляет саму n.y вместо n.y*y
double ReflPlaneHeight(float x, float /*y*/, const Plane* plane) {
    if (!(std::fabs(plane->normal.z) > kPlaneNzEps)) {
        return kReflNoGround;
    }
    return -(((double)x * plane->normal.x + plane->dist + plane->normal.y) / plane->normal.z);
}

// 0x57C840 - фолбэк: высота контактной плоскости ближайшего по XY ColPoint.
// При count == 0 читается records[0]
double ReflNearestColPointHeight(float x, float y, ColPoint* records, uint32 count) {
    uint32 nearest = 0;
    float best     = FLT_MAX;
    for (uint32 i = 0; i < count; ++i) {
        const double dx   = (double)x - records[i].mHitPoint.x;
        const double dy   = (double)y - records[i].mHitPoint.y;
        const double dist = std::sqrt(dx * dx + dy * dy);
        // Замена и при dist < best, и при NaN
        if (!(dist >= best)) {
            best    = (float)dist;
            nearest = i;
        }
    }

    const ColPoint& rec = records[nearest];
    Plane plane;
    plane.normal = rec.mHitNormal;
    plane.dist   = (float)-rec.mHitNormal.DotD(rec.mHitPoint);
    return ReflHeightOnPlane(x, y, plane);
}
