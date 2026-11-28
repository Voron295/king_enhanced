#pragma once
#include "core/common.h"

#include <list>

class PeriodicJob;

typedef std::list<PeriodicJob*> JobList;

// 0x68B9B8 - планировщик периодических job'ов
class JobScheduler {
public:
    uint8 mPending {1}; // "в этом тике job ещё не запускали" (ставит updateWorld)
    JobList mJobs;

    // 0x401970
    JobScheduler() = default;

    // 0x42DBC0 - выполнить один созревший job.
    void RunDueJob();

    // Вставить job в конец списка.
    void Add(PeriodicJob* job);

    // Снести все job'ы и очистить список - пролог регистрации в xAiStartWorld.
    void DeleteAllJobs();
};

inline JobScheduler gJobScheduler; // 0x68B9B8
