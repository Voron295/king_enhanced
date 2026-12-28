#pragma once
#include "core/common.h"
#include "math/Vector3.h"

#include <bit>
#include <cstdio>

// Параметры примитива: флаги + blob из int-значений.
struct ShapeParams {
    int32 mFlags {};
    int32 mParam {};
    int32 mValueCount {};
    // Сырые DWORD-значения; для ShapeData::mType == 7 mValues[0] - ширина дороги (float),
    // для mType == 0 - данные видимого меша
    int32* mValues {};

    float GetFloat(int32 index) const { return std::bit_cast<float>(mValues[index]); }
    // Три float подряд с номера index
    Vector3 GetVector(int32 index) const { return {GetFloat(index), GetFloat(index + 1), GetFloat(index + 2)}; }

    int ReadFromFile(FILE* f); // 0x5F9240
};
