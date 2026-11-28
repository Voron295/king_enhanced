#include "graphics/rhi/RenderThread.h"

#include "core/Log.h"
#include "graphics/rhi/CommandPlayer.h"
#include "graphics/rhi/Device.h"
#include "graphics/rhi/FrameCounters.h"
#include "platform/Platform.h"

#include <chrono>

namespace rhi {

namespace {

// Ожидание дольше этого попадает в журнал: поток рендера завис или заблокирован
constexpr auto kLongWait = std::chrono::seconds(5);

} // namespace

RenderThread::~RenderThread() {
    Stop();
}

void RenderThread::Start(CommandPlayer* player, Device* backend) {
    assert(!mThread.joinable());
    mPlayer     = player;
    mBackend    = backend;
    mQuit       = false;
    mHasContext = false;
    mThread     = std::thread([this] { Run(); });
}

void RenderThread::Stop() {
    if (!mThread.joinable()) {
        return;
    }
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        mQuit = true;
    }
    mWorkReady.notify_one();
    mThread.join();
}

void RenderThread::ReportReentry(const char* what) {
    if (!mReentryReported) {
        mReentryReported = true;
        DebugLog("Render thread: %s is called from the render thread itself, the work runs in place", what);
    }
}

void RenderThread::SubmitCommands(const uint8* begin, const uint8* end) {
    Submit(Item {begin, end, nullptr, nullptr});
}

void RenderThread::Submit(const Item& item) {
    bool wake = false;
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        mQueue.push_back(item);
        ++mSubmitted;
        wake = mRenderWaiting;
    }
    if (wake) {
        mWorkReady.notify_one();
    }
}

uint64 RenderThread::WaitFor(uint64 number, const char* what) {
    if (IsCurrentThread()) {
        ReportReentry(what);
        return 0;
    }
    std::unique_lock<std::mutex> lock(mMutex);
    if (mCompleted >= number) {
        return 0;
    }
    const uint64 start = gFrameTiming ? platform::PerfCounter() : 0;
    ++mSubmittersWaiting;
    if (!mWorkDone.wait_for(lock, kLongWait, [this, number] { return mCompleted >= number; })) {
        DebugLog("Render thread: waiting over 5 s for %s, work %llu (completed %llu, submitted %llu)", what, static_cast<unsigned long long>(number), static_cast<unsigned long long>(mCompleted), static_cast<unsigned long long>(mSubmitted));
        mWorkDone.wait(lock, [this, number] { return mCompleted >= number; });
    }
    --mSubmittersWaiting;
    return start != 0 ? platform::PerfCounter() - start : 0;
}

uint64 RenderThread::RunSync(Work work, void* context) {
    if (IsCurrentThread()) {
        ReportReentry("RunSync");
        work(context);
        return 0;
    }
    Submit(Item {nullptr, nullptr, work, context});
    return WaitFor(mSubmitted, "RunSync");
}

void RenderThread::Run() {
    platform::SetCurrentThreadName("Render");
    platform::SetCurrentThreadPriority(platform::ThreadPriority::High);
    mHasContext = mBackend->SetContextCurrent(true);
    std::vector<Item> items;
    while (true) {
        {
            std::unique_lock<std::mutex> lock(mMutex);
            if (mQueue.empty() && !mQuit) {
                const uint64 start = gFrameTiming ? platform::PerfCounter() : 0;
                mRenderWaiting     = true;
                mWorkReady.wait(lock, [this] { return !mQueue.empty() || mQuit; });
                mRenderWaiting = false;
                if (start != 0) {
                    gBackendCounters.mIdleTicks += platform::PerfCounter() - start;
                }
            }
            if (mQueue.empty()) {
                break;
            }
            items.swap(mQueue);
        }
        if (mHasContext) {
            mBackend->LockContext(true);
        }
        // Номер исполненного растёт по одной работе: отдающий ждёт конкретный участок
        for (const Item& item : items) {
            Execute(item);
            const std::lock_guard<std::mutex> lock(mMutex);
            ++mCompleted;
            if (mSubmittersWaiting != 0) {
                mWorkDone.notify_all();
            }
        }
        if (mHasContext) {
            mBackend->LockContext(false);
        }
        items.clear();
    }
    mBackend->SetContextCurrent(false);
}

void RenderThread::Execute(const Item& item) {
    if (!item.mWork) {
        mPlayer->Play(item.mBegin, item.mEnd);
        return;
    }
    const uint64 start = gFrameTiming ? platform::PerfCounter() : 0;
    item.mWork(item.mContext);
    if (start != 0) {
        gBackendCounters.mReplayTicks += platform::PerfCounter() - start;
    }
}

} // namespace rhi
