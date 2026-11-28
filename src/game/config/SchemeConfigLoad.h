#pragma once
#include "core/common.h"
#include "game/scheme/SchemeValue.h"

// Общий пролог .sch-загрузчиков конфигов: открыть файл каталога уровня как input-порт
// и прочитать одно выражение (весь файл - один список).

// Открыть <fileName> каталога уровня как input-порт Scheme (тег 11). aimsLine - номер строки
// в сообщении "Cannot open" (severity 100 - фатально, игра завершается).
SchemeValue SchemeConfig_OpenFile(const char* fileName, int aimsLine);

// То же без фатального "Cannot open": возвращает признак "порт открыт". Нужно для
// необязательного etrashboxes.sch.
bool SchemeConfig_OpenFileOptional(SchemeValue& port, const char* fileName);

// Прочитать одно выражение из порта.
SchemeValue SchemeConfig_ReadDatum(SchemeValue& port);
