#pragma once
#include <cstdio>
#include <cstring>
#include <string>
#include <type_traits>
#include <vector>

// Строковые утилиты

// 0x50BC80 - обрезает ведущие и замыкающие пробелы на месте, возвращает начало
// строки (или nullptr, если строка пустая/из одних пробелов)
char* RemoveDoubleSpacesFromString(char* str);

// Копия строки в массив: длинная строка обрезается, нуль в конце есть всегда
template <size_t N>
inline void CopyString(char (&dst)[N], const char* src) {
    snprintf(dst, N, "%s", src ? src : "");
}

// Имя файла без расширения (до первой точки)
inline std::string StripExtension(const std::string& fileName) {
    return fileName.substr(0, fileName.find('.'));
}

// Спецификаторы формата printf совпадают с типами аргументов по порядку. kinds - строка
// из 'd' (целое до int, в том числе для %c), 'f' (double) и 's' (строка); спецификаторов
// может быть меньше, чем аргументов, но не больше
bool FormatMatchesArgs(const char* format, const char* kinds);

template <class T>
constexpr char FormatArgKind() {
    using U = std::decay_t<T>;
    if constexpr (std::is_integral_v<U> && sizeof(U) <= sizeof(int)) {
        return 'd';
    } else if constexpr (std::is_floating_point_v<U>) {
        return 'f';
    } else {
        static_assert(std::is_same_v<U, const char*> || std::is_same_v<U, char*>, "unsupported format argument");
        return 's';
    }
}

// snprintf по формату из данных игры (mess.txt, ms.sch): формат, который не сходится
// с переданными аргументами, выводится как текст без подстановки
template <size_t N, class... Args>
int FormatDataText(char (&out)[N], const char* format, Args... args) {
    static constexpr char kKinds[] = {FormatArgKind<Args>()..., '\0'};
    if (!format) {
        out[0] = '\0';
        return 0;
    }
    if (!FormatMatchesArgs(format, kKinds)) {
        return snprintf(out, N, "%s", format);
    }
    return snprintf(out, N, format, args...);
}

// Строка с завершающим нулём в std::vector<char>; nullptr даёт пустой вектор
inline void AssignCString(std::vector<char>& out, const char* text) {
    out.clear();
    if (text) {
        out.insert(out.end(), text, text + strlen(text) + 1);
    }
}
