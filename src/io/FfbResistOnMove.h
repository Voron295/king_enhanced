#pragma once
#include "core/common.h"
#include "io/FfbEffect.h"

// cFFBEF_ResistOnMove - сопротивление руля на ходу (new 0xC).
class FfbResistOnMove : public FfbEffect {
public:
    // 0x577830 - GUID_Damper, коэффициенты 5000, мёртвая зона 500
    FfbResistOnMove();
    // 0x5779A0 - гейн x10000, гистерезис 5%.
    void SetGain(float gain);
};

inline FfbResistOnMove* gFfbResistOnMove = nullptr; // 0x696D18
