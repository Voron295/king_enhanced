#pragma once
#include "core/config/Section.h"

// Сетевая игра, параметры разработчика: файл config/dev/net.json
struct NetDevSettings : config::Section<NetDevSettings> {
    CONFIG_FIELD(uint32, sendRate, 30, {.max = 1000, .label = "Рассылок в секунду", .tooltip = "Рассылок состояния мира в секунду; 0 - каждый кадр"})
    CONFIG_FIELD(bool, log, true, {.label = "Журнал сети", .tooltip = "Файл net_log_<номер процесса>.txt в каталоге данных"})
};

inline NetDevSettings gNetDevSettings;
