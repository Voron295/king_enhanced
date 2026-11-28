#pragma once
#include "core/config/Section.h"

// Сетевая игра, параметры разработчика: файл config/dev/net.json
struct NetDevSettings : config::Section<NetDevSettings> {
    // Рассылок состояния мира в секунду; 0 - каждый кадр
    CONFIG_FIELD(uint32, sendRate, 30, {.max = 1000})
    // Журнал net_log_<номер процесса>.txt
    CONFIG_FIELD(bool, log, true)
};

inline NetDevSettings gNetDevSettings;
