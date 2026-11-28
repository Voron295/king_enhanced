#include "PeriodicJob.h"

double gAiTimeCache = 0.0;

double GetAiGameTime() {
    return gAiTimeCache;
}

PeriodicJob::PeriodicJob(void (*fn)(), double period, const char* name) {
    mFlags    = 0;
    mNextTime = GetAiGameTime();
    mPeriod   = period;
    mName     = name;
    mFn       = fn;
}

void PeriodicJob::Run() {
    mFn();
}
