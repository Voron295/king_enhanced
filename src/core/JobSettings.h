#pragma once
#include "core/config/Section.h"

// Параллельные задания: файл config/dev/jobs.json
struct JobSettings : config::Section<JobSettings> {
    CONFIG_FIELD(uint32, workers, 3, {.max = 16, .label = "Рабочих потоков", .tooltip = "Потоков для параллельных заданий, но не больше числа ядер без двух (главный поток и поток рендера). 0 - всё в главном потоке. Действует после перезапуска"})

    // Число потоков на этой машине
    uint32 WorkerCount() const;
};

inline JobSettings gJobSettings;
