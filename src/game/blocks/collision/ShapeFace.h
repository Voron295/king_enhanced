#pragma once
#include "core/common.h"
#include "math/Plane.h"
#include "math/Vector3.h"

#include <cstdio>

// Одна выпуклая грань (элемент payload'а ShapeData::mType 6)
struct ShapeFace {
    uint16 mPointCount {};
    Vector3* mPoints {};
    // Центроид = среднее точек
    Vector3 mCentroid {};
    // Максимальное расстояние от центроида до точек, double
    double mMaxRadius {};
    // Плоскость по первым трем точкам: нормаль + d
    Plane mPlane {};

    ShapeFace()                            = default;
    ShapeFace(const ShapeFace&)            = delete;
    ShapeFace& operator=(const ShapeFace&) = delete;

    int ReadFromFile(FILE* f); // 0x5E6940
    // 0x5F4AB0 - освобождает только mPoints. Невиртуальный: у грани нет vptr
    ~ShapeFace();
};
