#pragma once
#include "core/common.h"

#include <algorithm>
#include <vector>

// AiRec08 - элемент AI_Player::mLicenceExpiries: момент истечения лицензии
// (игровое время). В сохранении - ровно 8 сырых байт.
struct AiRec08 {
    double mExpiryTime;

    // 0x471D60
    void ReadInetData(char** data);
};

static_assert(sizeof(AiRec08) == 8, "AiRec08: 8 байт в сохранении");

// Отметки по убыванию: ближайшее истечение - в хвосте.
inline void SortLicenceExpiriesDescending(std::vector<AiRec08>& expiries) {
    std::stable_sort(expiries.begin(), expiries.end(), [](const AiRec08& a, const AiRec08& b) {
        return a.mExpiryTime > b.mExpiryTime;
    });
}
