#pragma once
#include "core/IntTypes.h"

#include <cstddef>

// Сравнение без учёта регистра по правилам _stricmp в локали "C": в нижний регистр
// сворачиваются только A-Z, байты >= 0x80 (кириллица CP1251) сравниваются по значению
// без сворачивания. Знак результата задаёт порядок сортировок, от которого зависят
// сохранения, поэтому от локали он не зависит.

inline int32 AsciiToLower(int32 c) {
    return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c;
}

inline int32 CompareNoCase(const char* lhs, const char* rhs) {
    const uint8* l = reinterpret_cast<const uint8*>(lhs);
    const uint8* r = reinterpret_cast<const uint8*>(rhs);
    int32 lv       = 0;
    int32 result   = 0;
    do {
        lv             = AsciiToLower(*l++);
        const int32 rv = AsciiToLower(*r++);
        result         = lv - rv;
    } while (result == 0 && lv != 0);
    return result;
}

inline int32 CompareNoCaseN(const char* lhs, const char* rhs, size_t count) {
    if (count == 0) {
        return 0;
    }
    const uint8* l = reinterpret_cast<const uint8*>(lhs);
    const uint8* r = reinterpret_cast<const uint8*>(rhs);
    int32 lv       = 0;
    int32 result   = 0;
    do {
        lv             = AsciiToLower(*l++);
        const int32 rv = AsciiToLower(*r++);
        result         = lv - rv;
    } while (result == 0 && lv != 0 && --count != 0);
    return result;
}
