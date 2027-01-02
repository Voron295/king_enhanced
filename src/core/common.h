#pragma once
#include "core/IntTypes.h"

#include <assert.h>
#include <cassert>
#include <map>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <string>

template <typename T>
int sgn(T val) {
    return (T(0) < val) - (val < T(0));
}

// Сырой dword как float (blob-данные); memcpy сворачивается в регистровый move бит-в-бит
inline float FloatFromBits(int32 bits) {
    float f;
    memcpy(&f, &bits, sizeof(f));
    return f;
}

inline int32 BitsFromFloat(float f) {
    int32 bits;
    memcpy(&bits, &f, sizeof(bits));
    return bits;
}

#define ARRAY_SIZE(array) (sizeof(array) / sizeof(array[0]))
#define BIT(index)        (1u << (index))

// --------

#define VALIDATE_SIZE(struc, size) \
    static_assert(sizeof(struc) == size, "Invalid structure size of " #struc)

inline uint32 ByteSwap32(uint32 value) {
    return (value >> 24) | ((value >> 8) & 0x0000FF00u) | ((value << 8) & 0x00FF0000u) | (value << 24);
}

void LogToFile(const char* msg);
void LogToFileF(const char* format, ...);
void CrashLog(const char* msg);
void CrashLogF(const char* format, ...);
