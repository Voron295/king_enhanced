#pragma once
#include "core/common.h"
#include "platform/Platform.h"

#include <atomic>

// Часы в наносекундах: кадр сдвигает их на 1/30 с. Каждый вызов из главного
// потока добавляет 1 мкс, чтобы циклы ожидания по часам заканчивались; другие
// потоки видят время начала кадра. Вызовы дорожки рендера считаются отдельно:
// логика их не видит, рендер видит время логики плюс свои вызовы
// SetFrameRate меняет шаг кадра на 1/fps
class VirtualClock {
public:
    static constexpr uint64 kFrequency      = 1000000000ull;
    static constexpr uint64 kDefaultFrameNs = 33333333ull;

    void SetFrame(uint32 frame);
    void SetFrameRate(uint32 fps);
    uint64 Read();
    platform::ClockTrack SetTrack(platform::ClockTrack track);
    platform::ClockTrack GetTrack() const;
    // Дальше часы идут по настоящему времени от текущего показания
    void SwitchToRealTime();
    // Вызовы из других потоков с прошлого кадра
    uint32 TakeOtherThreadCalls() { return mOtherCalls.exchange(0); }

private:
    std::atomic<uint32> mFrame {};
    uint64 mFrameNs {kDefaultFrameNs};
    std::atomic<uint64> mMainThread {};
    std::atomic<uint32> mOtherCalls {};
    uint64 mCallsThisFrame {};
    uint64 mRenderCallsThisFrame {};
    platform::ClockTrack mTrack {platform::ClockTrack::Logic};
    uint64 mRealBase {};
    uint64 mRealStart {};
    std::atomic<bool> mRealTime {};
};
