#include "core/common.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

// Заливка памяти из operator new: неинициализированные поля читаются в каждом
// прогоне одинаково. KING_HARNESS_HEAPFILL=<байт> - все выделения;
// KING_HARNESS_HEAPFILL_RANGE=<от>-<до>:<байт> - выделения с размером из
// диапазона (поиск размера, чьё неинициализированное содержимое меняет кадры)
namespace {

struct FillRule {
    int32 mByte      = -1;
    size_t mFrom     = 0;
    size_t mTo       = 0;
    int32 mRangeByte = -1;
};

const FillRule& Rule() {
    static const FillRule sRule = [] {
        FillRule rule;
        if (const char* const value = getenv("KING_HARNESS_HEAPFILL")) {
            rule.mByte = atoi(value);
        }
        if (const char* const range = getenv("KING_HARNESS_HEAPFILL_RANGE")) {
            unsigned long long from = 0;
            unsigned long long to   = 0;
            int byte                = 0xFF;
            if (sscanf(range, "%llu-%llu:%d", &from, &to, &byte) >= 2) {
                rule.mFrom      = static_cast<size_t>(from);
                rule.mTo        = static_cast<size_t>(to);
                rule.mRangeByte = byte;
            }
        }
        return rule;
    }();
    return sRule;
}

void* Allocate(size_t size) {
    void* const p = malloc(size ? size : 1);
    if (!p) {
        throw std::bad_alloc();
    }
    const FillRule& rule = Rule();
    if (rule.mRangeByte >= 0 && size >= rule.mFrom && size <= rule.mTo) {
        memset(p, rule.mRangeByte, size);
    } else if (rule.mByte >= 0) {
        memset(p, rule.mByte, size);
    }
    return p;
}

} // namespace

void* operator new(size_t size) {
    return Allocate(size);
}

void* operator new[](size_t size) {
    return Allocate(size);
}

void operator delete(void* p) noexcept {
    free(p);
}

void operator delete[](void* p) noexcept {
    free(p);
}

void operator delete(void* p, size_t) noexcept {
    free(p);
}

void operator delete[](void* p, size_t) noexcept {
    free(p);
}
