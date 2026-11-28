#pragma once
#include <array>
#include <cstddef>

// Наборы уровней качества раздела настроек с полями low, medium, high, ultra - по
// порядку уровней Quality
template <class Settings>
auto QualityPresets(Settings& s) {
    return std::array {&s.low, &s.medium, &s.high, &s.ultra};
}

// Набор уровня; уровень вне перечня - набор high
template <class Settings, class Quality>
auto& QualityPreset(Settings& s, Quality quality) {
    static_assert(static_cast<size_t>(Quality::Count) == 4, "у нового уровня качества - своё поле набора");
    const size_t index = static_cast<size_t>(quality);
    return *QualityPresets(s)[index < static_cast<size_t>(Quality::Count) ? index : static_cast<size_t>(Quality::High)];
}
