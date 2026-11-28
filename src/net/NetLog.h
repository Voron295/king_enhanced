#pragma once
#include "core/common.h"

// Журнал сетевой игры net_log_<номер процесса>.txt в рабочем каталоге;
// отключается ключом log=0 секции NET в файле настроек
void NetLog(const char* format, ...);
// Строка о пакете: направление, игрок и состав блоков; подряд идущие
// одинаковые строки сворачиваются в счётчик
void NetLogPacket(const char* direction, int32 player, const char* data, int32 size);
