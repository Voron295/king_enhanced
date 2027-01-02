#include "core/JobSettings.h"

#include <algorithm>
#include <thread>

uint32 JobSettings::WorkerCount() const {
    constexpr uint32 kBusyThreads = 2;
    const uint32 cores            = std::thread::hardware_concurrency();
    return std::min(workers, cores > kBusyThreads ? cores - kBusyThreads : 0u);
}
