#pragma once
#include "core/common.h"
#include "io/FfbEffect.h"

// cFFBEF_bounce - толчок от удара (new 0xC).
class FfbBounce : public FfbEffect {
public:
    // 0x577C70 - GUID_Square, амплитуда и гейн force, 0.1 с
    explicit FfbBounce(int32 force);
    // 0x577DE0 - Stop, периодический эффект с огибающей и разовый Start; ошибки
    // SetParameters пишутся в лог.
    void Play(float force, float duration);
};

inline FfbBounce* gFfbBounce = nullptr; // 0x696D24
