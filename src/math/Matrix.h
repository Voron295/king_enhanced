#pragma once
#include "Vector3.h"
#include "core/common.h"

#include <cmath>

struct Plane;

class Matrix {
public:
    Vector3 right;
    Vector3 front;
    Vector3 up;
    Vector3 pos;

    // identity
    constexpr Matrix()
        : right {1.0f, 0.0f, 0.0f}, front {0.0f, 1.0f, 0.0f}, up {0.0f, 0.0f, 1.0f}, pos {0.0f, 0.0f, 0.0f} {}

    // from 4 row vectors
    constexpr Matrix(Vector3 right, Vector3 front, Vector3 up, Vector3 pos)
        : right {right}, front {front}, up {up}, pos {pos} {}

    // from 12 individual floats (row-major: right, front, up, pos)
    constexpr Matrix(
        float rx, float ry, float rz, float fx, float fy, float fz, float ux, float uy, float uz, float px, float py, float pz)
        : right {rx, ry, rz}, front {fx, fy, fz}, up {ux, uy, uz}, pos {px, py, pz} {}

    // Строка по номеру: 0 right, 1 front, 2 up, 3 pos
    Vector3& Row(uint32 index) {
        constexpr Vector3 Matrix::*kRows[] = {&Matrix::right, &Matrix::front, &Matrix::up, &Matrix::pos};
        return this->*kRows[index];
    }
    const Vector3& Row(uint32 index) const {
        return const_cast<Matrix*>(this)->Row(index);
    }

    // 0x5AB9C0 - (*this) * rhs для row-vector: v*(this*rhs) = (v*this)*rhs - сначала
    // применяется this, затем rhs. Возврат по значению: совпадение аргументов с
    // приёмником безопасно. Каждый элемент считается в double и роняется во float
    // один раз; группировка сложений у каждого элемента своя - поэтому девять
    // развёрнутых выражений.
    Matrix operator*(const Matrix& rhs) const {
        Matrix t;
        // right: (F+R)+U, (F+U)+R, (F+R)+U
        t.right.x = (float)(((double)rhs.front.x * right.y + (double)right.x * rhs.right.x) + (double)right.z * rhs.up.x);
        t.right.y = (float)(((double)rhs.front.y * right.y + (double)rhs.up.y * right.z) + (double)right.x * rhs.right.y);
        t.right.z = (float)(((double)rhs.front.z * right.y + (double)rhs.right.z * right.x) + (double)rhs.up.z * right.z);
        // front: (U+F)+R, (R+U)+F, (U+F)+R
        t.front.x = (float)(((double)front.z * rhs.up.x + (double)front.y * rhs.front.x) + (double)front.x * rhs.right.x);
        t.front.y = (float)(((double)front.x * rhs.right.y + (double)front.z * rhs.up.y) + (double)front.y * rhs.front.y);
        t.front.z = (float)(((double)front.z * rhs.up.z + (double)front.y * rhs.front.z) + (double)front.x * rhs.right.z);
        // up: (U+R)+F, (U+F)+R, (U+F)+R
        t.up.x = (float)(((double)up.z * rhs.up.x + (double)up.x * rhs.right.x) + (double)up.y * rhs.front.x);
        t.up.y = (float)(((double)up.z * rhs.up.y + (double)up.y * rhs.front.y) + (double)up.x * rhs.right.y);
        t.up.z = (float)(((double)up.z * rhs.up.z + (double)up.y * rhs.front.z) + (double)rhs.right.z * up.x);
        t.pos  = rhs.TransformPoint(pos);
        return t;
    }

    // 0x43F820 - row-vector трансформация точки полной матрицей (с трансляцией):
    // компонента = up-член + front-член + right-член + pos в double, во float
    // роняется один раз.
    Vector3 TransformPoint(const Vector3& p) const {
        Vector3 out;
        out.x = (float)((double)up.x * p.z + (double)front.x * p.y + (double)right.x * p.x + pos.x);
        out.y = (float)((double)up.y * p.z + (double)front.y * p.y + (double)right.y * p.x + pos.y);
        out.z = (float)((double)up.z * p.z + (double)front.z * p.y + (double)right.z * p.x + pos.z);
        return out;
    }

    // 0x4CB410 - row-vector трансформация направления (только поворот):
    // (up + front) + right в double, одно округление во float на компоненту.
    Vector3 TransformDir(const Vector3& v) const {
        Vector3 out;
        out.x = (float)((double)up.x * v.z + (double)front.x * v.y + (double)v.x * right.x);
        out.y = (float)((double)up.y * v.z + (double)front.y * v.y + (double)right.y * v.x);
        out.z = (float)((double)up.z * v.z + (double)front.z * v.y + (double)right.z * v.x);
        return out;
    }

    // 0x5AB8D0 - in-place трансформация точки полной матрицей. Порядок сложений
    // свой, не сливать с TransformPoint: y/z = (up+right)+front+pos,
    // x = (up+front)+right+pos; каждая компонента в double, одно округление.
    void OffsetPoint(Vector3& v) const {
        float y = (float)((double)up.y * v.z + (double)right.y * v.x + (double)front.y * v.y + pos.y);
        float z = (float)((double)up.z * v.z + (double)right.z * v.x + (double)front.z * v.y + pos.z);
        float x = (float)((double)up.x * v.z + (double)front.x * v.y + (double)right.x * v.x + pos.x);
        v.x     = x;
        v.y     = y;
        v.z     = z;
    }

    // 0x5AC400 - аффинная инверсия: инверсия поворотной 3x3 через adjugate/det +
    // инверсная трансляция -pos, повёрнутая инверсной матрицей. Используется для
    // матриц камеры и мира в рендере; остальной код зовёт GetInverse. Отличия от
    // GetInverse - в pos: pos.x/pos.y = (up + right) + front, pos.z берёт
    // неокруглённые double-частные. Разности кофакторов считаются в double (там
    // сокращение близких величин) и роняются во float один раз после деления на det.
    Matrix Inverse() const {
        Matrix out;
        const double cofA = (double)right.y * front.z - (double)front.y * right.z;
        const float cofB  = (float)((double)front.x * right.z - (double)right.x * front.z);
        const float cofC  = (float)((double)front.y * right.x - (double)right.y * front.x);
        const float det   = (float)(cofA * up.x + (double)cofC * up.z + (double)cofB * up.y);
        out.right.x       = (float)(((double)front.y * up.z - (double)up.y * front.z) / det);
        out.right.y       = (float)(((double)up.y * right.z - (double)up.z * right.y) / det);
        const double qRZ  = cofA / det;
        out.right.z       = (float)qRZ;
        out.front.x       = (float)(((double)up.x * front.z - (double)up.z * front.x) / det);
        out.front.y       = (float)(((double)up.z * right.x - (double)up.x * right.z) / det);
        const double qFZ  = (double)cofB / det;
        out.front.z       = (float)qFZ;
        out.up.x          = (float)(((double)up.y * front.x - (double)front.y * up.x) / det);
        out.up.y          = (float)(((double)up.x * right.y - (double)up.y * right.x) / det);
        const double qUZ  = (double)cofC / det;
        out.up.z          = (float)qUZ;
        const double negX = -(double)pos.x;
        const double negY = -(double)pos.y;
        const double negZ = -(double)pos.z;
        // pos.x/pos.y: (up + right) + front; pos.z: неокруглённые частные
        out.pos.x = (float)((negZ * out.up.x + negX * out.right.x) + negY * out.front.x);
        out.pos.y = (float)((negY * out.front.y + negX * out.right.y) + negZ * out.up.y);
        out.pos.z = (float)((qUZ * negZ + qFZ * negY) + qRZ * negX);
        return out;
    }

    // 0x5ABE10 - масштабная матрица: identity с диагональю (sx, sy, sz)
    static Matrix Scale(float sx, float sy, float sz) {
        Matrix t;
        t.right.x = sx;
        t.front.y = sy;
        t.up.z    = sz;
        return t;
    }

    // 0x5AC5C0 - транспонирование поворотной части 3x3, pos копируется без изменений
    Matrix Transposed() const {
        return Matrix(
            right.x, front.x, up.x, right.y, front.y, up.y, right.z, front.z, up.z, pos.x, pos.y, pos.z);
    }

    // 0x5AC260 - аффинная инверсия, которой пользуется весь код, кроме рендера.
    //   * cofA не роняется во float до деления, cofB/cofC роняются;
    //   * det = (cofA*up.x + cofC*up.z) + cofB*up.y, во float один раз;
    //   * каждая разность кофакторов считается в double и роняется во float
    //     только после деления на det;
    //   * pos берёт уже округлённые элементы поворотной части и складывает
    //     (up-член + front-член) + right-член.
    Matrix GetInverse() const {
        Matrix out;
        const double cofA = (double)right.y * front.z - (double)right.z * front.y;
        const float cofB  = (float)((double)front.x * right.z - (double)front.z * right.x);
        const float cofC  = (float)((double)right.x * front.y - (double)right.y * front.x);
        const float det   = (float)(cofA * up.x + (double)cofC * up.z + (double)cofB * up.y);
        out.right.x       = (float)(((double)up.z * front.y - (double)up.y * front.z) / det);
        out.right.y       = (float)(((double)up.y * right.z - (double)up.z * right.y) / det);
        out.right.z       = (float)(cofA / det);
        out.front.x       = (float)(((double)up.x * front.z - (double)up.z * front.x) / det);
        out.front.y       = (float)(((double)up.z * right.x - (double)up.x * right.z) / det);
        out.front.z       = (float)((double)cofB / det);
        out.up.x          = (float)(((double)up.y * front.x - (double)up.x * front.y) / det);
        out.up.y          = (float)(((double)up.x * right.y - (double)up.y * right.x) / det);
        out.up.z          = (float)((double)cofC / det);
        const double negX = -(double)pos.x;
        const double negY = -(double)pos.y;
        const double negZ = -(double)pos.z;
        // (up + front) + right; множители - округлённые float из out
        out.pos.x = (float)((negZ * out.up.x + negY * out.front.x) + negX * out.right.x);
        out.pos.y = (float)((negZ * out.up.y + negY * out.front.y) + negX * out.right.y);
        out.pos.z = (float)((negZ * out.up.z + negY * out.front.z) + negX * out.right.z);
        return out;
    }

    // 0x5ABB80 - in-place *this = *this * rhs. Порядок сложений строк свой:
    // x = (up+front)+right; y,z = (up+right)+front, а pos - через OffsetPoint.
    // Не сводить к *this = *this * rhs. Каждая компонента в double, одно округление.
    void MultiplyInPlace(const Matrix& rhs) {
        for (uint32 i = 0; i < 3; ++i) {
            Vector3& v = Row(i);
            float y    = (float)((double)rhs.up.y * v.z + (double)rhs.right.y * v.x + (double)rhs.front.y * v.y);
            float z    = (float)((double)rhs.up.z * v.z + (double)rhs.right.z * v.x + (double)rhs.front.z * v.y);
            float x    = (float)((double)rhs.up.x * v.z + (double)rhs.front.x * v.y + (double)v.x * rhs.right.x);
            v.x        = x;
            v.y        = y;
            v.z        = z;
        }
        rhs.OffsetPoint(pos);
    }

    // 0x5ABE60 - поворот вокруг X (неподвижна строка right). sin считается раньше
    // cos, каждый роняется во float один раз.
    static Matrix RotationX(float angle) {
        float s = (float)std::sin((double)angle);
        float c = (float)std::cos((double)angle);
        return Matrix(
            1.0f, 0.0f, 0.0f, 0.0f, c, s, 0.0f, -s, c, 0.0f, 0.0f, 0.0f);
    }

    // 0x5AC040 - поворот вокруг Z, он же рыскание (yaw): неподвижна строка up,
    // right = (cos,sin,0), front = (-sin,cos,0), up = (0,0,1).
    static Matrix RotationZ(float angle) {
        float s = (float)std::sin((double)angle);
        float c = (float)std::cos((double)angle);
        return Matrix(
            c, s, 0.0f, -s, c, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    }

    // 0x5ABF50 - поворот вокруг Y (неподвижна строка front); sin раньше cos.
    // Ось у всех трёх Rotation* определяется неподвижной строкой матрицы:
    // right = X, front = Y, up = Z
    static Matrix RotationY(float angle) {
        float s = (float)std::sin((double)angle);
        float c = (float)std::cos((double)angle);
        return Matrix(
            c, 0.0f, -s, 0.0f, 1.0f, 0.0f, s, 0.0f, c, 0.0f, 0.0f, 0.0f);
    }

    // 0x5ABBC0 - матрица трансляции
    static Matrix Translation(float x, float y, float z) {
        return Matrix(
            1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, x, y, z);
    }

    // 0x5DA8D0 - матрица позы из позиции и углов Эйлера:
    // RotationY(rz) * RotationX(-ry) * RotationZ(rx) * Translation(pos), цепочка
    // слева направо. Аргументы усекаются до float. Порядок тот же, что у
    // GameBase::GetViewMatrix
    static Matrix FromPosAndRot(double px, double py, double pz, double rx, double ry, double rz) {
        return RotationY((float)rz) * RotationX(-(float)ry) * RotationZ((float)rx) * Translation((float)px, (float)py, (float)pz);
    }

    // 0x4E35D7 - float-вариант FromPosAndRot, но тангаж не инвертирован:
    // RotationY(roll) * RotationX(pitch) * RotationZ(yaw) * Translation(pos).
    static Matrix FromPosAndAngles(const Vector3& pos, float yaw, float pitch, float roll) {
        return RotationY(roll) * RotationX(pitch) * RotationZ(yaw) * Translation(pos.x, pos.y, pos.z);
    }

    // 0x5DE8C0 - разложить матрицу на позицию [x,y,z] и углы Эйлера [rX,rY,rZ]
    // через эталонные оси gWorldFront/gWorldUp и ExtractYawPitch. Обратна к FromPosAndRot.
    void GetPosAndRot(double* x, double* y, double* z, double* rX, double* rY, double* rZ) const;
    // 0x4E3054 - float-обёртка: одно округление на компоненту.
    void GetPosAndRot(float* x, float* y, float* z, float* rX, float* rY, float* rZ) const;

    // 0x5ABC10 - матрица поворота на angle вокруг оси axis, проходящей через точку
    // (px,py,pz): Inverse(A) * RotationZ(angle) * A, где
    // A = RotationY(pitch)*RotationZ(yaw)*Translation(pos), (yaw,pitch) =
    // ExtractYawPitch(normalize(axis)). Первые два умножения A - operator*,
    // конъюгация - MultiplyInPlace (другой порядок сложений). Вырожденная ось -> identity.
    static Matrix RotationAboutAxis(float px, float py, float pz, Vector3 axis, float angle);

    // 0x5AB870 - in-place трансформация плоскости матрицей: нормаль
    // нормализуется/поворачивается, d пересчитывается
    void TransformPlane(Plane& plane) const;

    // 0x5AC130 - алгебраическое дополнение 3x3 по строкам right/front/up, в double
    double Cofactor3(int32 row, int32 col) const;
    // 0x5AC220 - определитель поворотной части по строке right; два первых
    // слагаемых роняются во float, последнее - нет
    double Determinant3() const;
};

constexpr Matrix kIdentityMatrix;

// Единичная матрица-константа; передаётся по адресу (PreRender, ctor двойников).
inline Matrix gIdentityMatrix {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f}; // 0x702610

// 0x5AB480 - сферические углы направления: pitch = acos(z) (z клампится в [-1,1]);
// yaw = acos(x/sin(pitch)), 0 у полюсов; yaw -> 2pi - yaw при y < 0. Вектор
// предварительно нормируется.
void ExtractYawPitch(Vector3 n, float* yaw, float* pitch);

// 0x4E3210 - строки поворотной части m, покомпонентно умноженные на s; pos = 0
Matrix ScaleMatrixRows(const Matrix& m, const Vector3& s);
// 0x4E3440 - строки поворотной части m, умноженные на скаляр; pos = 0
Matrix ScaleMatrixRows(const Matrix& m, float s);
// 0x4E3385 - построчная разность поворотных частей; pos = 0
Matrix SubtractMatrixRows(const Matrix& a, const Matrix& b);
