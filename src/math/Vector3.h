#pragma once
#include <cmath>

class Matrix;

class Vector3 {
public:
    float x {};
    float y {};
    float z {};

    // 0x5AB450 - длина: (x*x + y*y) + z*z в double, без округления во float.
    double Length() const {
        return std::sqrt(x * (double)x + y * (double)y + z * (double)z);
    }

    // Квадрат длины с той же группировкой, что у Length
    double LengthSq() const {
        return x * (double)x + y * (double)y + z * (double)z;
    }

    // 0x5AB380. Длина округляется во float, деление float/float. Порог - ровно
    // 1e-5 в double (не 1e-5f); при длине меньше порога и при NaN - нулевой вектор.
    Vector3 Normalized() const {
        float len = (float)Length();
        if ((double)len >= 1.0e-5) {
            return {x / len, y / len, z / len};
        }
        return {};
    }

    // 0x5AB400 - нормализация на месте. Длина не округляется во float, частные
    // округляются. При len < 1e-5 или NaN вектор остаётся как есть.
    void Normalize() {
        double len = Length();
        if (len >= 1.0e-5) {
            x = (float)(x / len);
            y = (float)(y / len);
            z = (float)(z / len);
        }
    }

    float Dot(const Vector3& o) const {
        return x * o.x + y * o.y + z * o.z;
    }

    // Скалярное произведение в double, без округления до float
    double DotD(const Vector3& o) const {
        return (double)x * o.x + (double)y * o.y + (double)z * o.z;
    }

    // 0x4BDF60 - out = a x b. Оба произведения и разность каждой компоненты
    // в double с одним округлением: здесь сокращение близких величин.
    Vector3 Cross(const Vector3& o) const {
        return {(float)((double)y * o.z - (double)z * o.y),
            (float)((double)z * o.x - (double)x * o.z),
            (float)((double)x * o.y - (double)y * o.x)};
    }

    // 0x5AB620 - равны ли векторы с точностью 1e-5: разности округляются во float,
    // длина в double. NaN-длина даёт true.
    bool ApproxEquals(const Vector3& o) const {
        return !(std::fabs((*this - o).Length()) >= 1.0e-5);
    }

    // Операторы ниже не мутируют операнды. Где оригинал портил левый операнд
    // (+, -, * на скаляр, / на скаляр) и он читается после вызова, сайты пишут
    // +=, -=, *=, /=.
    Vector3 operator+(const Vector3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vector3 operator-(const Vector3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vector3 operator-() const { return {-x, -y, -z}; }
    Vector3 operator*(float s) const { return {x * s, y * s, z * s}; }
    // 0x4E3194 - покомпонентное умножение (Hadamard)
    Vector3 operator*(const Vector3& o) const { return {x * o.x, y * o.y, z * o.z}; }
    // Покомпонентное деление на скаляр, ноль не проверяется
    Vector3 operator/(float s) const { return {x / s, y / s, z / s}; }
    // 0x4E31D2 - покомпонентное деление вектор-на-вектор, ноль не проверяется
    Vector3 operator/(const Vector3& o) const { return {x / o.x, y / o.y, z / o.z}; }

    // 0x5AB690 / 0x5AB6D0
    Vector3& operator+=(const Vector3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    Vector3& operator-=(const Vector3& o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
    // 0x5AB5A0
    Vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    // 0x5AB5E0 - ноль не проверяется
    Vector3& operator/=(float s) {
        x /= s;
        y /= s;
        z /= s;
        return *this;
    }

    // 0x5AB930 - поворот строками матрицы без трансляции, на месте:
    // x = (up + front) + right, y и z = (up + right) + front; каждая компонента в
    // double с одним округлением.
    void MultiplyOnMatrix(const Matrix& m);
};

inline Vector3 operator*(float s, const Vector3& v) {
    return {v.x * s, v.y * s, v.z * s};
}
