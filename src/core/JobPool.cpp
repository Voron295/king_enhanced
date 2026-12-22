#include "core/JobPool.h"

#include <algorithm>
#include <utility>

JobPool gJobs;

namespace {

thread_local uint32 gJobDepth = 0;

void RunJob(const JobPool::Job& job) {
    ++gJobDepth;
    job();
    --gJobDepth;
}

} // namespace

void JobGroup::Wait() {
    if (!IsDone()) {
        gJobs.Wait(*this);
    }
}

bool JobPool::IsInJob() {
    return gJobDepth != 0;
}

void JobPool::Start(uint32 workers) {
    Stop();
    mQuit = false;
    mThreads.reserve(workers);
    for (uint32 i = 0; i < workers; ++i) {
        mThreads.emplace_back([this] { Work(); });
    }
}

void JobPool::Stop() {
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        mQuit = true;
    }
    mWorkReady.notify_all();
    for (std::thread& thread : mThreads) {
        thread.join();
    }
    mThreads.clear();
}

void JobPool::Run(JobGroup& group, Job job) {
    if (mThreads.empty()) {
        RunJob(job);
        return;
    }
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        group.mPending.fetch_add(1, std::memory_order_relaxed);
        mQueue.push_back({&group, std::move(job)});
    }
    mWorkReady.notify_one();
}

void JobPool::Work() {
    std::unique_lock<std::mutex> lock(mMutex);
    while (true) {
        mWorkReady.wait(lock, [this] { return mQuit || !mQueue.empty(); });
        if (mQueue.empty()) {
            return;
        }
        Item item = std::move(mQueue.front());
        mQueue.pop_front();
        Execute(lock, std::move(item));
    }
}

void JobPool::Wait(JobGroup& group) {
    std::unique_lock<std::mutex> lock(mMutex);
    while (!group.IsDone()) {
        const auto own = std::find_if(mQueue.begin(), mQueue.end(), [&group](const Item& item) { return item.mGroup == &group; });
        if (own == mQueue.end()) {
            mGroupDone.wait(lock);
            continue;
        }
        Item item = std::move(*own);
        mQueue.erase(own);
        Execute(lock, std::move(item));
    }
}

void JobPool::Execute(std::unique_lock<std::mutex>& lock, Item item) {
    lock.unlock();
    RunJob(item.mJob);
    // Захваченное заданием освобождается до того, как группа станет выполненной
    item.mJob = nullptr;
    lock.lock();
    if (item.mGroup->mPending.fetch_sub(1, std::memory_order_release) == 1) {
        mGroupDone.notify_all();
    }
}
