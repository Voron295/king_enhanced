#pragma once
#include "core/common.h"
#include "io/FfbEffect.h"

// cFFBEF_offRoad - периодическая вибрация на бездорожье (new 0x10).
class FfbOffRoad : public FfbEffect {
public:
    // 0x577350 - GUID_Sine, амплитуда 2000, период 1 с
    FfbOffRoad();
    // 0x5774C0 - амплитуда и смещение x5000, период 1e6/frequency мкс; перезаливка при
    // смене периода больше чем на 10%.
    void SetVibration(float magnitude, float offset, float frequency);

private:
    int32 mLastPeriod {}; // 0x0C
};

inline FfbOffRoad* gFfbOffRoad = nullptr; // 0x696D10
