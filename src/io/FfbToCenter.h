#pragma once
#include "core/common.h"
#include "io/FfbEffect.h"

// cFFBEF_ToCenter - самоцентрирование руля (new 0x28).
class FfbToCenter : public FfbEffect {
public:
    // 0x5775C0 - пружина с коэффициентом coefficient
    explicit FfbToCenter(int32 coefficient);
    // 0x577730 - гейн и смещение x10000, гистерезис 5%.
    void SetCentering(float gain, float offset);

private:
    int32 mLastOffset {};
};

inline FfbToCenter* gFfbToCenter = nullptr; // 0x696D14
