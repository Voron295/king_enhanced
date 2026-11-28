#pragma once
#include "Vector3.h"

#include <cmath>

// Bounding-сфера (центр + радиус): видимость/culling/LOD блоков. Раскладка совпадает
// с Vector4/Plane (Vector3 + float = 16 байт).
class BoundSphere {
public:
    Vector3 center {};
    float radius {};

    // 0x5E5500 - наивное объединение по двум крайним точкам вдоль линии центров.
    // Вложенность сфер не обрабатывается: если other целиком внутри this, результат
    // сжимается и смещается; при совпадающих центрах радиусы теряются.
    // z крайних точек и длина радиуса считаются в double, x/y - во float.
    void MergeBoundingSphere(const BoundSphere& other) {
        // d = Normalized(center - other.center)
        Vector3 d {center.x - other.center.x, center.y - other.center.y, center.z - other.center.z};
        d = d.Normalized();

        // Крайняя точка this со стороны от other и крайняя точка other с обратной
        const float p1x  = center.x + d.x * radius;
        const float p1y  = center.y + d.y * radius;
        const double p1z = (double)d.z * radius + center.z;
        const float p2x  = other.center.x - d.x * other.radius;
        const float p2y  = other.center.y - d.y * other.radius;
        const double p2z = other.center.z - (double)d.z * other.radius;

        const float sx = p2x + p1x;
        const float sy = p1y + p2y;
        const float sz = (float)(p1z + p2z);

        center.x = sx * 0.5f;
        center.y = sy * 0.5f;
        center.z = sz * 0.5f;

        // Разность крайних точек: z - разность в double
        const Vector3 diff {p1x - p2x, p1y - p2y, (float)(p1z - p2z)};
        radius = (float)(diff.Length() * 0.5);
    }
};
