#include "graphics/rhi/FrameCounters.h"

#include <mutex>

namespace rhi {

namespace {

std::mutex sPublishedMutex;
BackendCounters sPublished;

} // namespace

void BackendCounters::Add(const BackendCounters& other) {
    mPipelineChanges += other.mPipelineChanges;
    mTextureBinds += other.mTextureBinds;
    mTargetSwitches += other.mTargetSwitches;
    mPasses += other.mPasses;
    mBufferMaps += other.mBufferMaps;
    mTextureUploads += other.mTextureUploads;
    mTextureUploadBytes += other.mTextureUploadBytes;
    mWaitTicks += other.mWaitTicks;
    mReplayTicks += other.mReplayTicks;
    mIdleTicks += other.mIdleTicks;
}

void PublishBackendCounters() {
    const std::lock_guard<std::mutex> lock(sPublishedMutex);
    sPublished.Add(gBackendCounters);
    gBackendCounters = {};
}

BackendCounters TakeBackendCounters() {
    const std::lock_guard<std::mutex> lock(sPublishedMutex);
    const BackendCounters result = sPublished;
    sPublished                   = {};
    return result;
}

} // namespace rhi
