#pragma once
#include "core/common.h"

#include <cstdio>

// Параметры примитива: флаги + blob из int-значений.
struct ShapeParams {
    int32 mFlags {};
    int32 mParam {};
    int32 mValueCount {};
    // Сырые DWORD-значения; для ShapeData::mType == 7 mValues[0] - ширина дороги (float),
    // для mType == 0 - данные видимого меша
    int32* mValues {};

    int ReadFromFile(FILE* f); // 0x5F9240
};
