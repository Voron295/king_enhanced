#pragma once

#include "core/IntTypes.h"
#include "platform/AudioDevice.h"
#include "platform/AudioStream.h"
#include "platform/miniaudio/MaEngine.h"

#include <memory>

namespace platform {

// Кольцо ma_pcm_rb как источник ma_sound: Push пишет из потока игры, движок
// читает из своего; при пустом кольце источник отдаёт тишину и не кончается.
class MaAudioStream : public AudioStream {
public:
    static std::unique_ptr<MaAudioStream> Create(std::shared_ptr<MaEngine> engine, const PcmFormat& format, uint32 queueBytes);
    ~MaAudioStream() override;

    void Play() override;
    void Stop() override;
    uint32 Push(const void* pcm, uint32 bytes) override;
    uint32 QueuedBytes() override;

private:
    MaAudioStream(std::shared_ptr<MaEngine> engine, uint32 frameBytes);

    std::shared_ptr<MaEngine> mEngine;
    const uint32 mFrameBytes;
    ma_pcm_rb mRing {};
    ma_sound mSound {};
    bool mRingReady  = false;
    bool mSoundReady = false;
};

} // namespace platform
