#pragma once
#include "core/Log.h"
#include "core/common.h"
#include "platform/ForceFeedback.h"

#include <cstdio>

// Модуль разности без защиты от переполнения на INT_MIN
inline int32 AbsDiff(int32 a, int32 b) {
    const uint32 d = static_cast<uint32>(a) - static_cast<uint32>(b);
    return static_cast<int32>(static_cast<int32>(d) < 0 ? 0u - d : d);
}

inline int32 AbsValue(int32 a) {
    return AbsDiff(a, 0);
}

// Общая часть описания всех эффектов
inline platform::FfbEffectDesc MakeEffectDesc(platform::FfbEffectType type, uint32 durationUs, uint32 gain) {
    platform::FfbEffectDesc desc {};
    desc.mType       = type;
    desc.mDurationUs = durationUs;
    desc.mGain       = gain;
    return desc;
}

inline void LogCreateEffectFailure(const char* format, int32 hr) {
    char text[256];
    std::sprintf(text, format, hr);
    WriteLogLine(text);
}
