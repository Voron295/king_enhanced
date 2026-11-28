#pragma once
#include "math/Vector3.h"

#include <cmath>

// Тройка double из бинарных раскладок. Конструкторы и методы не меняют раскладку:
// тип тривиально копируем, конструктор по умолчанию поля не трогает.
// Порядок слагаемых в длине и скалярном произведении - (x + y) + z.
struct dVector3 {
    double x;
    double y;
    double z;

    dVector3() = default;
    constexpr dVector3(double x_, double y_, double z_)
        : x(x_), y(y_), z(z_) {}
    // Расширение float -> double точное
    explicit constexpr dVector3(const Vector3& v)
        : x(v.x), y(v.y), z(v.z) {}

    double Dot(const dVector3& o) const { return (x * o.x + y * o.y) + z * o.z; }
    double LengthSq() const { return Dot(*this); }
    double Length() const { return std::sqrt(LengthSq()); }

    dVector3 operator-(const dVector3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    dVector3 operator*(double s) const { return {x * s, y * s, z * s}; }

    // Каждая компонента округляется во float отдельно
    Vector3 ToVector3() const { return {static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)}; }
};

// Расстояние между точками
inline double Distance(const dVector3& a, const dVector3& b) {
    return (a - b).Length();
}
