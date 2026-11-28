#pragma once
#include "core/common.h"

// Filter - сглаживание значения взвешенным скользящим окном: count пар (метка времени mTimes[i], значение
// mValues[i]). Свежее значение кладётся через AddVal, сглаженное - взвешенной суммой по ядру
// mWeightKernel(dt/mTimeWindow). Используется как обычный член (Viewer - 5 фильтров камеры, CabChan - 4).
// Буферы выделяет Init, освобождает деструктор
struct Filter {
    using Callback = double (*)(float);

    float mTimeWindow {};       // окно усреднения (сек)
    float mInvTimeWindow {};    // 1/mTimeWindow
    float* mTimes {};           // буфер меток времени (mCount float)
    float* mValues {};          // буфер значений (mCount float)
    float mBaseValue {};        // базовое значение (бленд с mValues при mWeightKernel2)
    Callback mWeightKernel {};  // вес по нормированному сдвигу времени
    Callback mWeightKernel2 {}; // второе ядро (бленд mBaseValue<->значение)
    int mCount {};              // число ячеек = (int)(mTimeWindow/0.03)

    Filter()                         = default;
    Filter(const Filter&)            = delete;
    Filter& operator=(const Filter&) = delete;
    ~Filter(); // 0x4EAD2E - освободить буферы.

    // 0x4EABF8 - выделить 2 буфера и Reset
    void Init(Callback kernel, float window, Callback kernel2, float baseValue);
    // 0x4EACB3 - залить оба буфера значениями (t в mTimes, v в mValues).
    int SetDefaultValues(float t, float v);
    // 0x4EACFF - сброс: t = игровое_время - 1e10, v = 0.
    void Reset();
    // 0x4EB038 - взвешенная оценка: среднее mValues[i] с весами mWeightKernel по
    // нормированному возрасту в окне (-1, 0.001]; при mWeightKernel2 - бленд с mBaseValue.
    double Calculate();
    // 0x4EAD6E - записать значение с меткой текущего времени: обновить точную ячейку, переиспользовать
    // устаревшую или занять самую старую
    void AddVal(float value, const char* tag);
};

// Весовые ядра фильтра; все дают 0 вне окна (-1, 0.001]. Внутри окна:
double FilterKernelRamp(float a);     // 0x4EAAE1: a + 1 (линейный подъём)
double FilterKernelParabola(float a); // 0x4EAB17: 1 - a*a
double FilterKernelSqrt(float a);     // 0x4EAB50: 1 - sqrt(|a|)
double FilterKernelCosine(float a);   // 0x4EABA2: (cos(a*pi) + 1) * 0.5
