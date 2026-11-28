#include "Matrix.h"

#include "EngineAxes.h"
#include "Plane.h"

#include <cmath>

// 0x5AB480. Пороги 0.001 у полюсов.
void ExtractYawPitch(Vector3 n, float* yaw, float* pitch) {
    n = n.Normalized();
    if (n.z > 1.0f) {
        n.z = 1.0f;
    }
    if (!(n.z >= -1.0f)) { // NaN тоже клампится
        n.z = -1.0f;
    }
    float p = (float)acos(n.z);
    *pitch  = p;
    if (p >= 0.001 && 3.1415926 - p >= 0.001) {
        float t = (float)(n.x / sin(p));
        if (t > 1.0f) {
            t = 1.0f;
        }
        if (!(t >= -1.0f)) { // NaN клампится в -1
            t = -1.0f;
        }
        *yaw = (float)acos(t);
    } else {
        *yaw = 0.0f;
    }
    if (!(n.y >= 0.0f)) { // NaN уходит в ветвь 2pi - yaw
        *yaw = (float)(6.2831852 - *yaw);
    }
}

// 0x5ABC10. Ось нормализуется дважды.
Matrix Matrix::RotationAboutAxis(float px, float py, float pz, Vector3 axis, float angle) {
    Matrix result;
    axis = axis.Normalized();
    if (!axis.ApproxEquals(Vector3 {})) {
        Vector3 n = axis.Normalized();
        float yaw, pitch;
        ExtractYawPitch(n, &yaw, &pitch);
        // A = RotationY(pitch) * RotationZ(yaw) * Translation(pos)
        Matrix a = (Matrix::RotationY(pitch) * Matrix::RotationZ(yaw)) * Matrix::Translation(px, py, pz);
        // Конъюгация Inverse(A) * RotationZ(angle) * A через MultiplyInPlace
        result = a.GetInverse();
        result.MultiplyInPlace(Matrix::RotationZ(angle));
        result.MultiplyInPlace(a);
    }
    return result;
}

void Matrix::GetPosAndRot(float* x, float* y, float* z, float* rX, float* rY, float* rZ) const {
    double dx = 0.0, dy = 0.0, dz = 0.0, drX = 0.0, drY = 0.0, drZ = 0.0;
    GetPosAndRot(&dx, &dy, &dz, &drX, &drY, &drZ);
    *x  = static_cast<float>(dx);
    *y  = static_cast<float>(dy);
    *z  = static_cast<float>(dz);
    *rX = static_cast<float>(drX);
    *rY = static_cast<float>(drY);
    *rZ = static_cast<float>(drZ);
}

// 0x5DE8C0. Порядок сложений по компонентам несимметричен и важен.
void Matrix::GetPosAndRot(double* x, double* y, double* z, double* rX, double* rY, double* rZ) const {
    *x = pos.x;
    *y = pos.y;
    *z = pos.z;

    // gWorldFront, повёрнутый матрицей (порядок up*z + front*y + right*x). Суммы
    // копятся в double и округляются до float один раз: при округлении на каждом
    // шаге на |sz| ~ 1 (машина на боку) sx/sz вылезают за +-1, и acos/asin дают NaN.
    Vector3 v17;
    v17.x = (float)((double)up.x * gWorldFront.z + (double)front.x * gWorldFront.y + (double)gWorldFront.x * right.x);
    v17.y = (float)((double)up.y * gWorldFront.z + (double)front.y * gWorldFront.y + (double)right.y * gWorldFront.x);
    v17.z = (float)((double)up.z * gWorldFront.z + (double)front.z * gWorldFront.y + (double)right.z * gWorldFront.x);

    float yaw, polar;
    ExtractYawPitch(v17, &yaw, &polar);
    *rY        = (double)polar - 1.5707963;
    double vrx = (double)yaw - 1.5707963;
    *rX        = vrx;

    // gWorldUp в том же порядке
    float v19 = (float)((double)up.x * gWorldUp.z + (double)front.x * gWorldUp.y + (double)gWorldUp.x * right.x);
    float v20 = (float)((double)up.y * gWorldUp.z + (double)front.y * gWorldUp.y + (double)right.y * gWorldUp.x);
    float v21 = (float)((double)up.z * gWorldUp.z + (double)front.z * gWorldUp.y + (double)right.z * gWorldUp.x);

    // Повернуть RotationZ(-rX), затем полная трансформация точкой
    Matrix a1 = Matrix::RotationZ((float)(-vrx));
    Vector3 p1;
    p1.x = (float)((double)v21 * a1.up.x + (double)v20 * a1.front.x + (double)v19 * a1.right.x + a1.pos.x);
    p1.y = (float)((double)v21 * a1.up.y + (double)v20 * a1.front.y + (double)v19 * a1.right.y + a1.pos.y);
    p1.z = (float)((double)v21 * a1.up.z + (double)v20 * a1.front.z + (double)v19 * a1.right.z + a1.pos.z);

    // Повернуть RotationX(rY), полная трансформация точкой -> сфера s
    Matrix m2 = Matrix::RotationX((float)*rY);
    float sx  = (float)((double)p1.z * m2.up.x + (double)p1.y * m2.front.x + (double)p1.x * m2.right.x + m2.pos.x);
    float sy  = (float)((double)p1.z * m2.up.y + (double)p1.y * m2.front.y + (double)p1.x * m2.right.y + m2.pos.y);
    float sz  = (float)((double)p1.z * m2.up.z + (double)p1.y * m2.front.z + (double)p1.x * m2.right.z + m2.pos.z);

    // NaN: sz = NaN уводит в acos-ветвь, sx = NaN даёт смену знака, sz = NaN в
    // asin-ветви даёт pi - rZ. (sx,sy,sz) ортонормальны лишь до ULP: у перевёрнутой
    // машины с креном ~pi sz выходит за -1, и без клампа acos дал бы NaN в rZ,
    // а с ним в right/up позы. NaN кламп пропускает как есть.
    if (!(sz >= 0.5)) {
        *rZ = acos(sz < -1.0f ? -1.0f : sz);
        if (!(sx >= 0.0f)) {
            *rZ = -*rZ;
        }
    } else {
        *rZ = asin(sx > 1.0f ? 1.0f : (sx < -1.0f ? -1.0f : sx));
        if (!(sz >= 0.0f)) {
            *rZ = 3.1415926 - *rZ;
        }
    }
}

// 0x5AB870 - in-place трансформация плоскости матрицей (this): нормаль
// нормализуется и поворачивается, d пересчитывается.
// - нормаль крутится в порядке x: up,front,right; y,z: up,right,front;
// - точка на плоскости (-normal*d) трансформируется полной матрицей
//   (up,front,right,pos), затем dot с новой нормалью (y,z,x). При длине
//   нормали < 1e-5 она не меняется.
void Matrix::TransformPlane(Plane& plane) const {
    Vector3 n   = plane.normal;
    double nlen = std::sqrt(n.x * (double)n.x + n.y * (double)n.y + n.z * (double)n.z);
    float d     = (float)(plane.dist / nlen);
    if (nlen >= 0.00001) {
        n.x = (float)(n.x / nlen);
        n.y = (float)(n.y / nlen);
        n.z = (float)(n.z / nlen);
    }

    // Точка на плоскости в исходном пространстве: -normal * d
    float px = -n.x * d;
    float py = -n.y * d;
    float pz = -n.z * d;

    // Поворот нормали: компонента в double, одно округление до float
    float ny = (float)((double)up.y * n.z + (double)right.y * n.x + (double)front.y * n.y);
    float nz = (float)((double)up.z * n.z + (double)right.z * n.x + (double)front.z * n.y);
    float nx = (float)((double)up.x * n.z + (double)front.x * n.y + (double)right.x * n.x);
    n.x      = nx;
    n.y      = ny;
    n.z      = nz;

    // Трансформация точки полной матрицей + dot с новой нормалью. Компоненты
    // точки остаются в double до dot, dot собирается как (Y*ny + Z*nz) + X*nx
    // и роняется один раз уже после смены знака
    double X   = (double)pz * up.x + (double)py * front.x + (double)px * right.x + pos.x;
    double Y   = (double)pz * up.y + (double)py * front.y + (double)px * right.y + pos.y;
    double Z   = (double)pz * up.z + (double)py * front.z + (double)px * right.z + pos.z;
    double dot = Y * n.y + Z * n.z + X * n.x;

    plane.normal = n;
    plane.dist   = (float)-dot;
}

Matrix ScaleMatrixRows(const Matrix& m, const Vector3& s) {
    Matrix r;
    r.right = m.right * s;
    r.front = m.front * s;
    r.up    = m.up * s;
    r.pos   = gZeroVector;
    return r;
}

Matrix ScaleMatrixRows(const Matrix& m, float s) {
    Matrix r;
    r.right = m.right * s;
    r.front = m.front * s;
    r.up    = m.up * s;
    r.pos   = gZeroVector;
    return r;
}

Matrix SubtractMatrixRows(const Matrix& a, const Matrix& b) {
    Matrix r;
    r.right = a.right - b.right;
    r.front = a.front - b.front;
    r.up    = a.up - b.up;
    r.pos   = gZeroVector;
    return r;
}

double Matrix::Cofactor3(int32 row, int32 col) const {
    switch (row * 3 + col) {
        case 0:
            return static_cast<double>(up.z) * front.y - static_cast<double>(up.y) * front.z;
        case 1:
            return static_cast<double>(up.x) * front.z - static_cast<double>(up.z) * front.x;
        case 2:
            return static_cast<double>(up.y) * front.x - static_cast<double>(up.x) * front.y;
        case 3:
            return -(static_cast<double>(up.z) * right.y - static_cast<double>(up.y) * right.z);
        case 4:
            return -(static_cast<double>(up.x) * right.z - static_cast<double>(up.z) * right.x);
        case 5:
            return -(static_cast<double>(up.y) * right.x - static_cast<double>(up.x) * right.y);
        case 6:
            return static_cast<double>(front.z) * right.y - static_cast<double>(front.y) * right.z;
        case 7:
            return static_cast<double>(front.x) * right.z - static_cast<double>(front.z) * right.x;
        case 8:
            return static_cast<double>(front.y) * right.x - static_cast<double>(front.x) * right.y;
    }
    return 0.0;
}

double Matrix::Determinant3() const {
    float acc = static_cast<float>(Cofactor3(0, 2) * right.z);
    acc       = static_cast<float>(Cofactor3(0, 1) * right.y + acc);
    return Cofactor3(0, 0) * right.x + acc;
}
