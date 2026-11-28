#include "platform/miniaudio/MaAudioStream.h"

#include <cstring>

namespace platform {

MaAudioStream::MaAudioStream(std::shared_ptr<MaEngine> engine, uint32 frameBytes)
    : mEngine(std::move(engine)), mFrameBytes(frameBytes) {}

std::unique_ptr<MaAudioStream> MaAudioStream::Create(std::shared_ptr<MaEngine> engine, const PcmFormat& format, uint32 queueBytes) {
    ma_format sampleFormat;
    if (format.mBitsPerSample == 8) {
        sampleFormat = ma_format_u8;
    } else if (format.mBitsPerSample == 16) {
        sampleFormat = ma_format_s16;
    } else {
        return nullptr;
    }
    if ((format.mChannels != 1 && format.mChannels != 2) || format.mSampleRate == 0) {
        return nullptr;
    }
    const uint32 frameBytes = format.mChannels * (format.mBitsPerSample / 8u);
    const uint32 frames     = queueBytes / frameBytes;
    if (frames == 0) {
        return nullptr;
    }

    std::unique_ptr<MaAudioStream> stream(new MaAudioStream(std::move(engine), frameBytes));
    if (ma_pcm_rb_init(sampleFormat, format.mChannels, frames, nullptr, nullptr, &stream->mRing) != MA_SUCCESS) {
        return nullptr;
    }
    stream->mRingReady = true;
    ma_pcm_rb_set_sample_rate(&stream->mRing, format.mSampleRate);

    const ma_uint32 flags = MA_SOUND_FLAG_NO_SPATIALIZATION;
    if (ma_sound_init_from_data_source(stream->mEngine->Get(), &stream->mRing, flags, nullptr, &stream->mSound) != MA_SUCCESS) {
        return nullptr;
    }
    stream->mSoundReady = true;
    return stream;
}

MaAudioStream::~MaAudioStream() {
    if (mSoundReady) {
        ma_sound_uninit(&mSound);
    }
    if (mRingReady) {
        ma_pcm_rb_uninit(&mRing);
    }
}

void MaAudioStream::Play() {
    ma_sound_start(&mSound);
}

void MaAudioStream::Stop() {
    ma_sound_stop(&mSound);
}

uint32 MaAudioStream::Push(const void* pcm, uint32 bytes) {
    const uint8* src = static_cast<const uint8*>(pcm);
    uint32 left      = bytes / mFrameBytes;
    uint32 accepted  = 0;
    // Кольцо отдаёт непрерывный участок: при переходе через край - два захода
    while (left > 0) {
        ma_uint32 frames = left;
        void* dst        = nullptr;
        if (ma_pcm_rb_acquire_write(&mRing, &frames, &dst) != MA_SUCCESS || frames == 0) {
            break;
        }
        memcpy(dst, src + accepted * mFrameBytes, static_cast<size_t>(frames) * mFrameBytes);
        ma_pcm_rb_commit_write(&mRing, frames);
        accepted += frames;
        left -= frames;
    }
    return accepted * mFrameBytes;
}

// Без кадров, уже забранных движком в текущий период (порядка 10 мс).
uint32 MaAudioStream::QueuedBytes() {
    return ma_pcm_rb_available_read(&mRing) * mFrameBytes;
}

} // namespace platform
