#pragma once

// Версия King of the Road: Enhanced. Файл подключает и ресурсный скрипт (king.rc),
// поэтому вне RC_INVOKED - только то, что понимает компилятор ресурсов

#define KING_VERSION_MAJOR 0
#define KING_VERSION_MINOR 1
#define KING_VERSION_PATCH 0
// Те же числа строкой: компилятор ресурсов не склеивает строки из макросов
#define KING_VERSION_STRING "0.1.0"

#define KING_PRODUCT_NAME "King of the Road: Enhanced"

#ifndef RC_INVOKED
#include "core/common.h"

#include <string_view>

inline constexpr const char kGameVersion[] = KING_VERSION_STRING;
inline constexpr const char kProductName[] = KING_PRODUCT_NAME;

// Версия сетевого протокола: растёт при любой смене формата сетевых пакетов и
// сообщений игры. Хост не принимает игрока с другой версией
inline constexpr uint32 kNetProtocolVersion = 1;

namespace version_detail {

constexpr bool MatchesNumbers(std::string_view text, const int (&numbers)[3]) {
    size_t pos = 0;
    for (int i = 0; i < 3; ++i) {
        if (i > 0) {
            if (pos >= text.size() || text[pos] != '.') {
                return false;
            }
            ++pos;
        }
        int value  = 0;
        size_t len = 0;
        while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') {
            value = value * 10 + (text[pos] - '0');
            ++pos;
            ++len;
        }
        if (len == 0 || value != numbers[i]) {
            return false;
        }
    }
    return pos == text.size();
}

} // namespace version_detail

static_assert(version_detail::MatchesNumbers(KING_VERSION_STRING, {KING_VERSION_MAJOR, KING_VERSION_MINOR, KING_VERSION_PATCH}),
    "KING_VERSION_STRING не совпадает с числами версии");
#endif
