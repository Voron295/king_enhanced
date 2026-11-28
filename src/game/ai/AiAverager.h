#pragma once
#include "core/common.h"

// Скользящее экспоненциальное среднее.
struct AiAverager {
    double mWeightNew {1.0}; // +0x00
    double mWeightOld {};    // +0x08
    double mValue {};        // +0x10

    // 0x488440
    AiAverager() = default;

    // 0x488460
    void Reset() { mValue = 0.0; }

    // 0x488400 - окно усреднения; при n <= 0 веса по умолчанию.
    void SetWindow(int32 n) {
        if (n <= 0) {
            mWeightNew = 1.0;
            mWeightOld = 0.0;
            return;
        }
        const double w = 1.0 / static_cast<double>(n);
        mWeightNew     = w;
        mWeightOld     = 1.0 - w;
    }

    // 0x488490
    void SetValue(double v) { mValue = v; }

    // 0x488470 - шаг экспоненциального среднего.
    void AddSample(double x) {
        mValue = mWeightOld * mValue + x * mWeightNew;
    }
};
VALIDATE_SIZE(AiAverager, 0x18);
