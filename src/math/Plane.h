#pragma once
#include "Vector3.h"

// Плоскость: нормаль (nx,ny,nz) + расстояние d; точка внутри при
// dot(p, normal) + dist >= 0. Раскладка совпадает с Vector4/BoundSphere
// (Vector3 + float = 16 байт).
struct Plane {
    Vector3 normal {};
    float dist {};

    // 0x5AC650 - плоскость по трём точкам: нормаль = крест e1 = p3-p1 и e2 = p2-p1,
    // нормализуется; при длине < 1e-4 или NaN -> (0, -1, 0).
    // dist = -dot(normal, p1) = ((-n.y*p1.y) + (-n.z*p1.z)) + (-n.x*p1.x) в double
    // с одним округлением. e2.x и e2.y округляются во float, остальные
    // компоненты рёбер остаются в double.
    void SetFromPoints(const Vector3& p1, const Vector3& p2, const Vector3& p3) {
        double e1x = p3.x - (double)p1.x, e1y = p3.y - (double)p1.y, e1z = p3.z - (double)p1.z;
        float e2x  = (float)(p2.x - (double)p1.x);
        float e2y  = (float)(p2.y - (double)p1.y);
        double e2z = p2.z - (double)p1.z;
        Vector3 n {
            (float)(e1z * e2y - e1y * e2z),
            (float)(e2z * e1x - e1z * e2x),
            (float)(e1y * e2x - e2y * e1x)};
        if (n.Length() >= 1.0e-4) {
            n = n.Normalized();
        } else {
            n = {0.0f, -1.0f, 0.0f};
        }
        normal = n;
        dist   = (float)((-(double)n.y * p1.y + -(double)n.z * p1.z) + -(double)n.x * p1.x);
    }

    // Знаковое расстояние: > 0 - с той стороны, куда смотрит нормаль.
    float SignedDistance(const Vector3& p) const { return normal.Dot(p) + dist; }
    Plane Flipped() const { return {-normal, -dist}; }

    // 0x5AC7A0 - пересечение луча (a -> b) с плоскостью; точка в out.
    // Возврат: 0 - параллельно; 1 - точка в пределах отрезка [a,b]; 2 - вне bbox отрезка.
    int RaySegBounds(Vector3& out, const Vector3& a, const Vector3& b) const;
};
