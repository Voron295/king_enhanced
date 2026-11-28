#include "platform/steam/Steam.h"

#include "core/Log.h"
#include "platform/Platform.h"

#include <cstring>
#include <string>
#include <vector>

namespace steam {
namespace {

#if defined(_WIN64)
constexpr const char* kLibraryName = "steam_api64.dll";
#elif defined(_WIN32)
constexpr const char* kLibraryName = "steam_api.dll";
#elif defined(__APPLE__)
constexpr const char* kLibraryName = "libsteam_api.dylib";
#else
constexpr const char* kLibraryName = "libsteam_api.so";
#endif

// Flat API steam_api: функции C с соглашением cdecl, интерфейс - непрозрачный указатель
struct ISteamUserStats;

// ESteamAPIInitResult; errMsg - буфер SteamErrMsg на 1024 символа
using InitFlatFn       = int32 (*)(char* errMsg);
using InitSafeFn       = bool (*)();
using VoidFn           = void (*)();
using UserStatsFn      = ISteamUserStats* (*)();
using GetStatFn        = bool (*)(ISteamUserStats*, const char*, int32*);
using SetStatFn        = bool (*)(ISteamUserStats*, const char*, int32);
using GetAchievementFn = bool (*)(ISteamUserStats*, const char*, bool*);
using SetAchievementFn = bool (*)(ISteamUserStats*, const char*);
using StoreStatsFn     = bool (*)(ISteamUserStats*);

constexpr int32 kInitOk      = 0;
constexpr uint32 kErrMsgSize = 1024;
// Столько кадров операция ждёт статистику пользователя, потом выполняется как есть
constexpr uint32 kMaxWaitFrames = 600;
constexpr size_t kMaxPending    = 256;

enum class OpKind : uint8 {
    Unlock,
    Add,
    Raise,
};

struct PendingOp {
    OpKind mKind;
    const char* mName;
    int32 mValue;
    const StatThreshold* mThresholds;
    uint32 mThresholdCount;
    uint32 mWaitFrames;
};

enum class OpResult : uint8 {
    Done,
    Wait,
};

struct SteamState {
    void* mLibrary {};
    VoidFn mShutdown {};
    VoidFn mRunCallbacks {};
    ISteamUserStats* mStats {};
    GetStatFn mGetStat {};
    SetStatFn mSetStat {};
    GetAchievementFn mGetAchievement {};
    SetAchievementFn mSetAchievement {};
    StoreStatsFn mStoreStats {};
    std::vector<PendingOp> mPending;
    bool mStatsDirty {};
};

SteamState gSteam;

template <typename T>
T FindSymbol(const char* name) {
    return reinterpret_cast<T>(platform::FindLibrarySymbol(gSteam.mLibrary, name));
}

std::string LibraryPath() {
    std::string path       = platform::ExecutablePath();
    const size_t separator = path.find_last_of("/\\");
    path                   = separator == std::string::npos ? std::string() : path.substr(0, separator + 1);
    return path + kLibraryName;
}

void ReleaseLibrary() {
    platform::FreeDynamicLibrary(gSteam.mLibrary);
    gSteam = SteamState();
}

void SetAchievementNow(const char* id) {
    if (gSteam.mSetAchievement(gSteam.mStats, id)) {
        gSteam.mStatsDirty = true;
        DebugLog("Steam: открыто достижение %s", id);
    } else {
        DebugLogOnce("Steam: достижение %s не принято (не заведено в Steamworks?)", id);
    }
}

// Статистика ещё не получена - GetAchievement и GetStat возвращают false
OpResult TryUnlock(PendingOp& op) {
    bool achieved = false;
    if (gSteam.mGetAchievement(gSteam.mStats, op.mName, &achieved)) {
        if (!achieved) {
            SetAchievementNow(op.mName);
        }
        return OpResult::Done;
    }
    if (++op.mWaitFrames < kMaxWaitFrames) {
        return OpResult::Wait;
    }
    SetAchievementNow(op.mName);
    return OpResult::Done;
}

OpResult TryStat(PendingOp& op) {
    int32 current = 0;
    if (!gSteam.mGetStat(gSteam.mStats, op.mName, &current)) {
        if (++op.mWaitFrames < kMaxWaitFrames) {
            return OpResult::Wait;
        }
        DebugLogOnce("Steam: статистика %s недоступна (не заведена в Steamworks?)", op.mName);
        return OpResult::Done;
    }
    const int32 value = op.mKind == OpKind::Add ? current + op.mValue : op.mValue;
    if (value != current && (op.mKind == OpKind::Add || value > current)) {
        if (gSteam.mSetStat(gSteam.mStats, op.mName, value)) {
            gSteam.mStatsDirty = true;
        }
    }
    for (uint32 i = 0; i < op.mThresholdCount; ++i) {
        if (value >= op.mThresholds[i].mValue) {
            PendingOp unlock {OpKind::Unlock, op.mThresholds[i].mAchievement, 0, nullptr, 0, kMaxWaitFrames};
            TryUnlock(unlock);
        }
    }
    return OpResult::Done;
}

void ProcessPending() {
    size_t done = 0;
    for (; done < gSteam.mPending.size(); ++done) {
        PendingOp& op         = gSteam.mPending[done];
        const OpResult result = op.mKind == OpKind::Unlock ? TryUnlock(op) : TryStat(op);
        if (result == OpResult::Wait) {
            break;
        }
    }
    gSteam.mPending.erase(gSteam.mPending.begin(), gSteam.mPending.begin() + static_cast<std::ptrdiff_t>(done));
    if (gSteam.mStatsDirty) {
        gSteam.mStoreStats(gSteam.mStats);
        gSteam.mStatsDirty = false;
    }
}

void Enqueue(const PendingOp& op) {
    if (!gSteam.mStats) {
        return;
    }
    if (gSteam.mPending.size() >= kMaxPending) {
        DebugLogOnce("Steam: очередь операций статистики переполнена");
        return;
    }
    gSteam.mPending.push_back(op);
}

bool CallInit() {
    if (const auto initFlat = FindSymbol<InitFlatFn>("SteamAPI_InitFlat")) {
        char errMsg[kErrMsgSize] = {};
        const int32 result       = initFlat(errMsg);
        if (result != kInitOk) {
            DebugLog("Steam: SteamAPI_InitFlat вернул %d (%s)", result, errMsg);
            return false;
        }
        return true;
    }
    const auto initSafe = FindSymbol<InitSafeFn>("SteamAPI_InitSafe");
    const auto init     = initSafe ? initSafe : FindSymbol<InitSafeFn>("SteamAPI_Init");
    if (!init) {
        DebugLog("Steam: в %s нет функции инициализации", kLibraryName);
        return false;
    }
    if (!init()) {
        DebugLog("Steam: SteamAPI_Init вернул false (клиент Steam не запущен или нет steam_appid.txt)");
        return false;
    }
    return true;
}

} // namespace

bool Init() {
#ifdef KING_TEST_HARNESS
    return false;
#else
    const std::string path = LibraryPath();
    gSteam.mLibrary        = platform::LoadDynamicLibrary(path.c_str());
    if (!gSteam.mLibrary) {
        DebugLog("Steam: %s не найдена, игра без Steam", kLibraryName);
        return false;
    }

    gSteam.mShutdown           = FindSymbol<VoidFn>("SteamAPI_Shutdown");
    gSteam.mRunCallbacks       = FindSymbol<VoidFn>("SteamAPI_RunCallbacks");
    const auto userStats       = FindSymbol<UserStatsFn>("SteamAPI_SteamUserStats_v013");
    gSteam.mGetStat            = FindSymbol<GetStatFn>("SteamAPI_ISteamUserStats_GetStatInt32");
    gSteam.mSetStat            = FindSymbol<SetStatFn>("SteamAPI_ISteamUserStats_SetStatInt32");
    gSteam.mGetAchievement     = FindSymbol<GetAchievementFn>("SteamAPI_ISteamUserStats_GetAchievement");
    gSteam.mSetAchievement     = FindSymbol<SetAchievementFn>("SteamAPI_ISteamUserStats_SetAchievement");
    gSteam.mStoreStats         = FindSymbol<StoreStatsFn>("SteamAPI_ISteamUserStats_StoreStats");
    const bool hasAllFunctions = gSteam.mShutdown && gSteam.mRunCallbacks && userStats && gSteam.mGetStat && gSteam.mSetStat && gSteam.mGetAchievement &&
                                 gSteam.mSetAchievement && gSteam.mStoreStats;
    if (!hasAllFunctions) {
        DebugLog("Steam: в %s нет нужных функций flat API (нужен SDK 1.61 или новее)", kLibraryName);
        ReleaseLibrary();
        return false;
    }
    if (!CallInit()) {
        ReleaseLibrary();
        return false;
    }
    gSteam.mStats = userStats();
    if (!gSteam.mStats) {
        DebugLog("Steam: ISteamUserStats недоступен, достижения отключены");
        gSteam.mShutdown();
        ReleaseLibrary();
        return false;
    }
    DebugLog("Steam: подключён (%s)", kLibraryName);
    return true;
#endif
}

void Shutdown() {
    if (!gSteam.mStats) {
        return;
    }
    ProcessPending();
    gSteam.mShutdown();
    ReleaseLibrary();
}

void RunFrame() {
    if (!gSteam.mStats) {
        return;
    }
    gSteam.mRunCallbacks();
    ProcessPending();
}

bool IsActive() {
    return gSteam.mStats != nullptr;
}

void UnlockAchievement(const char* id) {
    Enqueue({OpKind::Unlock, id, 0, nullptr, 0, 0});
}

void AddToStat(const char* name, int32 delta, const StatThreshold* thresholds, uint32 thresholdCount) {
    Enqueue({OpKind::Add, name, delta, thresholds, thresholdCount, 0});
}

void RaiseStat(const char* name, int32 value) {
    Enqueue({OpKind::Raise, name, value, nullptr, 0, 0});
}

} // namespace steam
