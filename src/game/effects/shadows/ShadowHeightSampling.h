#pragma once
#include "core/common.h"
#include "math/Matrix.h"

class ColPoint;
struct Plane;

// Сэмплинг высоты под сетками теней и отражений; функции чистые

// Сентинел отрицательный, в отличие от kTraceNoGround у следов
const float kReflNoGround = -9999.900390625f;

// Уникальное "пространство" запроса: владелец и обратная матрица его ColPoint
struct ReflFanSpace {
    const ColPoint* mOwner {};
    Matrix mInvMatrix;
};

// 0x57C7C0 - найти треугольник веера, накрывающий (x, y), и взять высоту его плоскости.
// Возврат 0/1; при 1 высота лежит в *out
int ReflFanSampleHeight(float* out, float x, float y, const float* fanX, const float* fanY, const Plane* const* planes, const Matrix* const* matrices, uint32 count);

// 0x57C790 - высота бесконечной плоскости (ShapeData типа 5)
double ReflPlaneHeight(float x, float y, const Plane* plane);

// 0x57C840 - высота контактной плоскости ближайшего по XY ColPoint запроса
double ReflNearestColPointHeight(float x, float y, ColPoint* records, uint32 count);
