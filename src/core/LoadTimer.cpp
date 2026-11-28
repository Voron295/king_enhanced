#include "core/LoadTimer.h"

#include "platform/Platform.h"

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

#include <cstdio>
#include <string>
#include <vector>

LoadCounters gLoadCounters = {};

namespace {

struct PhaseEntry {
    const char* mName;
    int32 mDepth;
    int64 mTicks;
};

const char kLogFileName[] = "load_times.log";

std::vector<PhaseEntry> sEntries;
std::string sHeader;
int32 sDepth        = 0;
uint32 sSession     = 0;
bool sSessionOpen   = false;
int64 sSessionStart = 0;

int64 QueryFrequency() {
    const int64 frequency = static_cast<int64>(platform::PerfFrequency());
    return frequency > 0 ? frequency : 1;
}

} // namespace

int64 LoadTimer::Now() {
    return static_cast<int64>(platform::PerfCounter());
}

double LoadTimer::ToMs(int64 ticks) {
    static const int64 frequency = QueryFrequency();
    return static_cast<double>(ticks) * 1000.0 / static_cast<double>(frequency);
}

LoadTimer::LoadTimer(const char* name)
    : mSession(sSession) {
    if (!sSessionOpen) {
        return;
    }
    mIndex = static_cast<int32>(sEntries.size());
    sEntries.push_back(PhaseEntry {name, sDepth, -1});
    ++sDepth;
    mStart = Now();
}

LoadTimer::~LoadTimer() {
    Stop();
}

void LoadTimer::Stop() {
    if (mIndex < 0) {
        return;
    }
    const int64 end    = Now();
    const size_t index = static_cast<size_t>(mIndex);
    mIndex             = -1;
    // Сессия могла закрыться и открыться заново, пока шла фаза
    if (!sSessionOpen || mSession != sSession) {
        return;
    }
    sEntries[index].mTicks = end - mStart;
    --sDepth;
}

void LoadTimer::BeginSession(const char* kind) {
    if (sSessionOpen) {
        EndSession();
    }
    const platform::LocalTime time = platform::GetLocalTime();
    char header[160];
    snprintf(header, sizeof(header), "=== %04u-%02u-%02u %02u:%02u:%02u %s ===", time.year, time.month, time.day, time.hour, time.minute, time.second, kind);
    sHeader = header;
    sEntries.clear();
    sDepth = 0;
    ++sSession;
    sSessionOpen  = true;
    gLoadCounters = LoadCounters {};
    sSessionStart = Now();
}

bool LoadTimer::IsSessionOpen() {
    return sSessionOpen;
}

void LoadTimer::EndSession() {
    if (!sSessionOpen) {
        return;
    }
    const int64 total = Now() - sSessionStart;
    sSessionOpen      = false;
    ++sSession;

#ifdef KING_TEST_HARNESS
    FILE* const file = fopen(harness::MapOutputFile(kLogFileName).c_str(), "a");
#else
    FILE* const file = fopen(kLogFileName, "a");
#endif
    if (!file) {
        return;
    }
    fprintf(file, "%s\n", sHeader.c_str());
    for (const PhaseEntry& entry : sEntries) {
        const int32 indent = entry.mDepth * 2;
        if (entry.mTicks < 0) {
            fprintf(file, "%*s%s (unfinished)\n", indent, "", entry.mName);
        } else {
            fprintf(file, "%*s%s %.1f\n", indent, "", entry.mName, ToMs(entry.mTicks));
        }
    }
    const LoadCounters& c = gLoadCounters;
    fprintf(file, "total (with waits between phases) %.1f\n", ToMs(total));
    fprintf(file, "SearchRouteDijkstra: full %d, from tables %d, same node %d, %.1f ms\n", c.mRouteSearches, c.mRouteCacheHits, c.mRouteTrivial, ToMs(c.mRouteTicks));
    fprintf(file, "GetPositionIdFromV: %d\n", c.mPositionIdFromV);
    fprintf(file, "DrawLoadingBar: %d calls, %d flips, %.1f ms in flips\n\n", c.mLoadingBarCalls, c.mLoadingBarFlips, ToMs(c.mFlipTicks));
    fclose(file);
    sEntries.clear();
}
