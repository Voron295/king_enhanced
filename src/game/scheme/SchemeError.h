#pragma once
#include "core/common.h"
#include "game/scheme/SchemeValue.h"

#include <stdio.h> // FILE* (лог сообщений)

// Система сообщений Scheme-VM с таблицей текстов: у каждого сообщения есть номер
// (индекс в таблице) и уровень severity, от которого зависят буква в префиксе и
// фатальность. Scheme_Assert* - "сообщить N-е сообщение с 0/1/2 подстановками":
//   1. сообщение подавлено (gSchemeMessageSuppressed[code] != 0) -> выйти, вернув флаг;
//   2. собрать текст, запомнить код и severity;
//   3. если открыт лог - fprintf туда; если задан приёмник - отдать ему копию;
//   4. severity != 0 && severity <= 1 -> exit(-1). Поэтому severity 1 фатально,
//      а 0x300 (диагностика ридера) только печатается.
// Возврат - значение severity (или флаг подавления); вызыватели его игнорируют.

// Приёмник сообщений и лог-файл ставит загрузчик мира (TheGame_LoadResourcesFromPath).
// Оба могут быть нулевыми.
typedef void (*SchemeMessageSink)(int32 code, int32 severity, const char* text);

inline SchemeMessageSink gSchemeMessageSink = nullptr; // 0x69226C
inline FILE* gSchemeLogFile                 = stderr;  // 0x670B04

// 0x4A56F0 - собрать текст сообщения в общий буфер и вернуть его.
// Формат: "**** <буква> [<код 3 знака>]" + текст из таблицы.
const char* Scheme_FormatMessage(int32 code, int32 severity);

// 0x4A5650 / 0x4A5790 / 0x4A5850 - сообщить (0 / 1 / 2 подстановки).
int32 Scheme_AssertNonNull(int32 code, int32 severity);
int32 Scheme_AssertTypeExpected(int32 code, int32 severity, const char* arg);
int32 Scheme_AssertType(int32 code, int32 severity, const char* arg1, const char* arg2);
