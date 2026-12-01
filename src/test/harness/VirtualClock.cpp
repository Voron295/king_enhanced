#include "test/harness/VirtualClock.h"

#include <SDL3/SDL.h>
#include <cstdio>

namespace {

constexpr uint64 kStartNs    = 1000000000ull;
constexpr uint64 kMainCallNs = 1000ull;

} // namespace

void VirtualClock::SetFrame(uint32 frame) {
    mFrame.store(frame);
    mCallsThisFrame       = 0;
    mRenderCallsThisFrame = 0;
}

void VirtualClock::SetFrameRate(uint32 fps) {
    mFrameNs = fps ? kFrequency / fps : kDefaultFrameNs;
}

bool VirtualClock::LoadReplay(const std::string& path) {
    FILE* const file = fopen(path.c_str(), "r");
    if (!file) {
        return false;
    }
    mReplayStarts.assign(1, 0);
    double seconds = 0.0;
    while (fscanf(file, "%lf", &seconds) == 1) {
        mReplayStarts.push_back(mReplayStarts.back() + static_cast<uint64>(seconds * static_cast<double>(kFrequency)));
    }
    fclose(file);
    return mReplayStarts.size() > 1;
}

void VirtualClock::StartReplay(uint32 frame) {
    if (mReplayStarts.empty()) {
        return;
    }
    mReplaying   = true;
    mReplayFrame = frame;
    mReplayBase  = kStartNs + static_cast<uint64>(frame) * mFrameNs;
}

platform::ClockTrack VirtualClock::SetTrack(platform::ClockTrack track) {
    const platform::ClockTrack previous = mTrack;
    mTrack                              = track;
    return previous;
}

platform::ClockTrack VirtualClock::GetTrack() const {
    const uint64 main = mMainThread.load();
    return main == 0 || main == SDL_GetCurrentThreadID() ? mTrack : platform::ClockTrack::Logic;
}

void VirtualClock::SwitchToRealTime() {
    mRealBase  = Read();
    mRealStart = SDL_GetPerformanceCounter();
    mRealTime.store(true);
}

uint64 VirtualClock::Read() {
    if (mRealTime.load()) {
        const uint64 elapsed = SDL_GetPerformanceCounter() - mRealStart;
        const uint64 freq    = SDL_GetPerformanceFrequency();
        return mRealBase + elapsed / freq * kFrequency + elapsed % freq * kFrequency / freq;
    }
    uint64 base = kStartNs + static_cast<uint64>(mFrame.load()) * mFrameNs;
    if (mReplaying && mFrame.load() >= mReplayFrame) {
        const size_t index = mFrame.load() - mReplayFrame;
        const size_t last  = mReplayStarts.size() - 1;
        base               = mReplayBase + (index <= last ? mReplayStarts[index] : mReplayStarts[last] + (index - last) * mFrameNs);
    }
    const uint64 self = SDL_GetCurrentThreadID();
    uint64 expected   = 0;
    mMainThread.compare_exchange_strong(expected, self);
    if (mMainThread.load() != self) {
        ++mOtherCalls;
        return base;
    }
    if (mTrack == platform::ClockTrack::Render) {
        ++mRenderCallsThisFrame;
        return base + (mCallsThisFrame + mRenderCallsThisFrame) * kMainCallNs;
    }
    ++mCallsThisFrame;
    return base + mCallsThisFrame * kMainCallNs;
}
