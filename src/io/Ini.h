#pragma once
#include "core/common.h"

// Чтение и запись ini-файлов с семантикой GetPrivateProfileString /
// WritePrivateProfileString: секции и ключи без учёта регистра, побеждает
// первое вхождение ключа, пробелы и парные кавычки вокруг значения снимаются.
// Файлы кэшируются и перечитываются при изменении на диске.

// Значение ключа в out (не больше size - 1 символов), при отсутствии - def без
// хвостовых пробелов. key == nullptr - список ключей секции через '\0' с
// завершающим "\0\0". Возврат - число скопированных символов без '\0'.
uint32 IniReadString(const char* section, const char* key, const char* def, char* out, uint32 size, const char* fileName);

// Целое значение ключа (разбор начала строки), при отсутствии ключа - def
int32 IniReadInt(const char* section, const char* key, int32 def, const char* fileName);

// Запись значения; value == nullptr удаляет ключ, key == nullptr - всю секцию.
// Файл сохраняется сразу; при отсутствии создаётся.
bool IniWriteString(const char* section, const char* key, const char* value, const char* fileName);

// Сброс кэша файла после записи в обход IniWriteString
void IniForgetFile(const char* fileName);
