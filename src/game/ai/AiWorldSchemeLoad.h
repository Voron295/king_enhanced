#pragma once
#include "core/common.h"

// Загрузка файлов мира ENV/mod_*.sch. Записи верхнего уровня: town, parking,
// service, obstacle, people, ambush (у каждой свой разборщик) и nodeevent.

// 0x4142A0 - все файлы каталога уровня по маске "mod_*.sch" в отсортированном
// порядке.
void LoadAiWorldSchemeFiles();

// 0x413570 - разбор одного файла мира.
void LoadAiWorldSchemeFile(const char* path);
