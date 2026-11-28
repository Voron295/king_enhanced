#pragma once
#include "core/common.h"

// Имена элементов составного файла: UTF-16 внутри, CP1251 снаружи.
// Таблицы фиксированные, без системной кодовой страницы.

std::u16string CfbNameFromAnsi(const char* name);

// Символы вне CP1251 заменяются на '?'
std::string CfbNameToAnsi(const std::u16string& name);

// Порядок братьев в дереве каталога: сначала короче, затем по заглавным
// кодовым единицам.
int32 CfbCompareNames(const std::u16string& a, const std::u16string& b);

inline bool CfbNamesEqual(const std::u16string& a, const std::u16string& b) {
    return CfbCompareNames(a, b) == 0;
}

// Непустое, не длиннее 31 символа, без '/', '\\', ':', '!'
bool CfbIsValidName(const std::u16string& name);
