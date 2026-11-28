#include "game/economy/JobScheduler.h"

#include "game/ai/Player.h" // StateDumpFile / StateDumpMark
#include "game/economy/PeriodicJob.h"

void JobScheduler::Add(PeriodicJob* job) {
    mJobs.push_back(job);
}

// Пролог регистрации в xAiStartWorld: снести все job'ы и очистить список
void JobScheduler::DeleteAllJobs() {
    for (PeriodicJob* job : mJobs) {
        delete job;
    }
    mJobs.clear();
}

// Ровно один созревший job за тик.
void JobScheduler::RunDueJob() {
    if (!mPending) {
        return;
    }
    JobList::iterator it = mJobs.begin();
    if (it == mJobs.end()) {
        return;
    }

    // Линейный поиск первого созревшего: GetAiGameTime() > mNextTime, NaN
    // оставляет job неготовым.
    PeriodicJob* job;
    for (;;) {
        job = *it;
        if (GetAiGameTime() > job->mNextTime) {
            break;
        }
        ++it;
        if (it == mJobs.end()) {
            return;
        }
    }

    mJobs.erase(it);

    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(job->mName);
    job->Run();
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(job->mName);

    job->mNextTime = job->mPeriod + job->mNextTime;
    // Анти-догон: проспали больше 8 периодов (загрузка сейва, долгая пауза) -
    // не наверстываем, а пересинхронизируемся. NaN тоже уходит в ресинхрон.
    const double limit = job->mPeriod * 8.0 + job->mNextTime;
    if (!(limit >= GetAiGameTime())) {
        job->mNextTime = GetAiGameTime() + job->mPeriod;
    }

    mPending = 0;   // один job за тик
    if ((job->mFlags & PeriodicJob::kFlagOneShot) != 0) {
        delete job; // одноразовый
    } else {
        Add(job);
    }
}
