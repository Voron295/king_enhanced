#include "game/core/BackgroundModuleLoad.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "game/core/ModuleLoadContext.h"
#include "game/core/SceneElement.h"
#include "game/vrstate/ModuleRegistry.h"
#include "platform/Platform.h"

#include <chrono>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

// 0x5E4360
BackgroundModuleLoad::BackgroundModuleLoad(SceneElement* owner) {
    mRequestKey        = 0;
    mOwner             = owner;
    mLoadContext       = nullptr;
    mPendingModuleName = nullptr;
    mRequestTime       = GameTimeMs();
    mThread            = std::thread(&BackgroundModuleLoad::ThreadMain, this);
}

// 0x5E43D0
BackgroundModuleLoad::~BackgroundModuleLoad() {
    if (mPendingModuleName && !mDone) {
        WaitStage1Done();
    }
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        mStopRequested = true;
    }
    mWake.notify_all();
    if (mThread.joinable()) {
        mThread.join();
    }
}

// 0x5E4310. Заявку поток видит и по таймауту, без пробуждения
void BackgroundModuleLoad::ThreadMain() {
    std::unique_lock<std::mutex> lock(mMutex);
    for (;;) {
        mWake.wait_for(lock, std::chrono::seconds(30), [this] { return mWakeRequested || mStopRequested; });
        mWakeRequested = false;
        if (mStopRequested) {
            return;
        }
        if (mPendingModuleName && !mDone) {
            char* const moduleName           = mPendingModuleName;
            ModuleLoadContext* const context = mLoadContext;
            lock.unlock();
            mOwner->LoadModuleStage(moduleName, 1, context); // слот 21
            lock.lock();
            mDone = true;
            mStageDone.notify_all();
        }
    }
}

void BackgroundModuleLoad::WaitStage1Done() {
    std::unique_lock<std::mutex> lock(mMutex);
    mStageDone.wait(lock, [this] { return mDone.load(); });
}

// 0x5E4420. Оба вызова к владельцу виртуальные (слоты 21 и 28)
void BackgroundModuleLoad::Finish() {
    mOwner->LoadModuleStage(mPendingModuleName, 2, mLoadContext);
    ModuleRegistry* registry = mOwner->GetModuleRegistry();
    if (registry) {
        registry->NotifyLoaded(mPendingModuleName);
    }
    const std::lock_guard<std::mutex> lock(mMutex);
    mPendingModuleName = nullptr;
    mDone              = false;
}

void BackgroundModuleLoad::CompletePending() {
    if (!mPendingModuleName) {
        return;
    }
    WaitStage1Done();
    Finish();
}

// 0x5E4460. Имя модуля лежит прямо в данных формы-маркера и хранится по
// указателю, без копии
void BackgroundModuleLoad::Request(int32 /*kind*/, int32* data) {
    char* const moduleName = reinterpret_cast<char*>(data);
    if (!moduleName) {
        return;
    }
    if (mDone) {
        Finish();
        platform::SetThreadPriority(mThread, platform::ThreadPriority::Normal);
        return;
    }
    if (mPendingModuleName) {
        const double deadline = mRequestTime + 6000.0;
        if (!(GameTimeMs() > deadline)) {
            return;
        }
        mRequestTime = GameTimeMs();
        if (!platform::SetThreadPriority(mThread, platform::ThreadPriority::AboveNormal)) {
            WriteDebugWarning("increase priority fail", static_cast<int>(platform::LastSystemError()));
        }
        return;
    }

    uint32 key   = 0;
    int32 length = 0;
    for (; moduleName[length]; ++length) {
        key = (key << 8) + static_cast<uint32>(static_cast<int32>(static_cast<int8>(moduleName[length])));
    }
    if (length > 2) {
        LogError("name of the module for pumping too long", moduleName);
    }
    if (mRequestKey == static_cast<int32>(key) || mOwner->FindGameModule(moduleName)) {
        return;
    }
    mRequestKey = static_cast<int32>(key);
    delete mLoadContext;
    mLoadContext = new ModuleLoadContext {};

    ModuleRegistry* registry = mOwner->GetModuleRegistry();
    if (registry) {
        registry->AddModule(moduleName);
    }
    mOwner->LoadModuleStage(moduleName, 0, mLoadContext);
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        mPendingModuleName = moduleName;
        mWakeRequested     = true;
    }
    mRequestTime = GameTimeMs();
    mWake.notify_one();
#ifdef KING_TEST_HARNESS
    // В прогоне stage 1 идёт до конца прямо здесь: иначе кадр, в котором модуль
    // войдёт в мир, зависит от скорости потока
    if (harness::IsActive()) {
        WaitStage1Done();
    }
#endif
}
