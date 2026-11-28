#pragma once
#include "core/common.h"

int GetPrivateProfileInt2(const char* lpAppName, const char* lpKeyName, int a3, int* a4, const char* lpFileName);

// 0x603B40 - как IniWriteString, но пишет целочисленное значение
void WritePrivateProfileInt(const char* section, const char* key, int value, const char* fileName);

// 0x603B80 - вещественная настройка ini: ключа нет (осталось умолчание "N") либо
// значение начинается с 'N' -> в out уходит defValue. atof пишется в out без
// промежуточного float.
void GetPrivateProfileFloat(const char* section, const char* key, double defValue, double* out, const char* fileName);
