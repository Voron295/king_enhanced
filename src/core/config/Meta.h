#pragma once
#include "core/common.h"

#include <limits>
#include <span>

namespace config {

// Вид поля в автоматической панели; Auto - по типу: флажок, ползунок при
// заданном диапазоне, иначе поле ввода; перечисление - выпадающий список
enum class Ui : uint8 {
    Auto,
    Slider,
    // Ползунок с логарифмической шкалой
    Log,
    Drag,
    Input,
    Combo,
    Radio,
    // Три числа - цвет
    Color,
    // Только в файле, в панели не рисуется
    Hidden,
};

// Описание поля настроек: допустимый диапазон (значение вне него при загрузке -
// умолчание и строка в журнал), подписи панели, имена значений перечисления в
// файле (по порядку значений) и вид в панели
struct Meta {
    double min          = -std::numeric_limits<double>::infinity();
    double max          = std::numeric_limits<double>::infinity();
    const char* label   = nullptr;
    const char* tooltip = nullptr;
    std::span<const char* const> names {};
    Ui ui = Ui::Auto;
    // printf-формат числа в панели
    const char* format = nullptr;
    // Края ползунка, когда рабочий диапазон уже допустимого
    double sliderMin = std::numeric_limits<double>::quiet_NaN();
    double sliderMax = std::numeric_limits<double>::quiet_NaN();
    // Ширина элемента панели в высотах шрифта
    float width = 16.0f;
};

inline Meta MakeMeta() {
    return {};
}

inline Meta MakeMeta(Meta meta) {
    return meta;
}

} // namespace config
