#pragma once
#include "core/common.h"

#include <vector>

// Модуль дорожной сети.
class WayModule {
public:
    std::vector<char> mName; // имя модуля (строка с NUL)
    int mId {};
    double mLength;          // загрузчик += TotalLength
                             // каждого сегмента модуля

    // 0x480970 - имя + mLength = 0.0.
    WayModule(const char* name);
};
