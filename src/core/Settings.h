#pragma once
#include "core/common.h"

// Регистрация разделов и загрузка: выбор игрока - config/settings.json, параметры
// разработчика - config/dev/<раздел>.json. Значения раздела render сразу расходятся
// по глобалам подсистем
void LoadSettings();
// Запись config/settings.json
bool SaveSettings();
