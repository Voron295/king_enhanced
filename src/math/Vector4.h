#pragma once
#include "Vector3.h"

// Сырой 4-компонентный вектор. Для геометрической семантики есть Plane
// (нормаль + d) и BoundSphere (центр + радиус) с той же 16-байтной раскладкой.
// Vector4 остаётся для неоднозначных полей, которые в разных режимах трактуются
// по-разному (например BlockLodFade::mLodOrigin - и точка+радиус, и плоскость).
class Vector4 {
public:
    float x {}, y {}, z {}, w {};

    // Первые три компоненты как Vector3 (Vector4 начинается с xyz)
    Vector3& xyz() { return *reinterpret_cast<Vector3*>(this); }
    const Vector3& xyz() const { return *reinterpret_cast<const Vector3*>(this); }
};
