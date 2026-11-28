#pragma once
#include "core/common.h"
#include "io/FfbEffect.h"

// cFFBEF_Constant - постоянная сила (увод руля и повреждение рулевого, new 0xC).
class FfbConstant : public FfbEffect {
public:
    // 0x577A40 - GUID_ConstantForce, сила и гейн force
    explicit FfbConstant(int32 force);
    // 0x577BB0 - сила x10000, гистерезис 2%.
    void SetForce(float force);
};

inline FfbConstant* gFfbDriftage    = nullptr; // 0x696D1C
inline FfbConstant* gFfbSteerDamage = nullptr; // 0x696D20
