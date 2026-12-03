#include "platform/miniaudio/MaAudioVoice.h"

#include <algorithm>
#include <cstring>

namespace platform {

namespace {

// Пределы IDirectSoundBuffer::SetFrequency: вне них вызов отклоняется.
const uint32 kFrequencyMin = 100;
const uint32 kFrequencyMax = 100000;

} // namespace

MaAudioVoice::MaAudioVoice(std::shared_ptr<MaEngine> engine)
    : mEngine(std::move(engine)) {}

std::unique_ptr<MaAudioVoice> MaAudioVoice::Create(std::shared_ptr<MaEngine> engine, const PcmFormat& format, const void* pcm, uint32 bytes, bool reflected) {
    if (format.mBitsPerSample != 8 && format.mBitsPerSample != 16) {
        return nullptr;
    }
    if ((format.mChannels != 1 && format.mChannels != 2) || format.mSampleRate == 0) {
        return nullptr;
    }
    const uint32 sampleBytes = format.mBitsPerSample / 8u;
    const uint32 frames      = bytes / (format.mChannels * sampleBytes);
    if (frames == 0) {
        return nullptr;
    }

    std::unique_ptr<MaAudioVoice> voice(new MaAudioVoice(std::move(engine)));
    voice->mNativeRate = format.mSampleRate;
    // У источника не во float движок теряет последнюю неполную порцию чтения
    // (до 512 кадров хвоста клипа); float читается без потерь
    const size_t samples = static_cast<size_t>(frames) * format.mChannels;
    voice->mPcm.resize(samples);
    if (sampleBytes == 1) {
        const uint8* src = static_cast<const uint8*>(pcm);
        for (size_t i = 0; i < samples; ++i) {
            voice->mPcm[i] = (static_cast<int32>(src[i]) - 128) / 128.0f;
        }
    } else {
        const uint8* src = static_cast<const uint8*>(pcm);
        for (size_t i = 0; i < samples; ++i) {
            int16 sample;
            memcpy(&sample, src + i * 2, 2);
            voice->mPcm[i] = sample / 32768.0f;
        }
    }

    if (ma_audio_buffer_ref_init(ma_format_f32, format.mChannels, voice->mPcm.data(), frames, &voice->mSource) != MA_SUCCESS) {
        return nullptr;
    }
    // Частоту ссылка не принимает при создании, а звук читает её один раз
    voice->mSource.sampleRate = format.mSampleRate;

    const ma_uint32 flags = MA_SOUND_FLAG_NO_SPATIALIZATION;
    if (ma_sound_init_from_data_source(voice->mEngine->Get(), &voice->mSource, flags, nullptr, &voice->mSound) != MA_SUCCESS) {
        return nullptr;
    }
    voice->mSoundReady = true;
    ma_sound_set_pan_mode(&voice->mSound, ma_pan_mode_balance);
    if (reflected) {
        ma_node_attach_output_bus(&voice->mSound, 0, voice->mEngine->GetSpaceBus(), 0);
    }
    return voice;
}

MaAudioVoice::~MaAudioVoice() {
    if (mSoundReady) {
        ma_sound_uninit(&mSound);
    }
    ma_audio_buffer_ref_uninit(&mSource);
}

void MaAudioVoice::Play(bool loop) {
    ma_sound_set_looping(&mSound, loop ? MA_TRUE : MA_FALSE);
    ma_sound_start(&mSound);
}

void MaAudioVoice::Stop() {
    ma_sound_stop(&mSound);
}

// Доигравший звук движок останавливает на следующем периоде, а признак конца
// ставит сразу.
bool MaAudioVoice::IsPlaying() {
    return ma_sound_is_playing(&mSound) && !ma_sound_at_end(&mSound);
}

void MaAudioVoice::SetGains(float left, float right) {
    const int32 l = AmplitudeToCentibels(left);
    const int32 r = AmplitudeToCentibels(right);
    // Громкость выше 0 дБ DirectSound отклоняет, ниже -100 дБ не бывает
    const int32 volume = (std::clamp)((std::max)(l, r), kCentibelsMin, 0);
    const int32 pan    = (std::clamp)(r - l, kCentibelsMin, -kCentibelsMin);
    // Панорама DirectSound ослабляет только противоположный канал
    const float gainL = CentibelsToGain(volume - (std::max)(pan, 0));
    const float gainR = CentibelsToGain(volume - (std::max)(-pan, 0));

    const float loud = (std::max)(gainL, gainR);
    float balance    = 0.0f;
    if (loud > 0.0f) {
        balance = (gainR >= gainL) ? 1.0f - gainL / loud : gainR / loud - 1.0f;
    }
    ma_sound_set_volume(&mSound, loud);
    ma_sound_set_pan(&mSound, balance);
}

void MaAudioVoice::SetFrequency(uint32 hz) {
    if (hz != 0 && (hz < kFrequencyMin || hz > kFrequencyMax)) {
        return;
    }
    mFrequency        = hz;
    const float pitch = (hz == 0) ? 1.0f : static_cast<float>(static_cast<double>(hz) / mNativeRate);
    ma_sound_set_pitch(&mSound, pitch);
}

bool MaAudioVoice::GetFrequency(uint32* hz) {
    *hz = (mFrequency == 0) ? mNativeRate : mFrequency;
    return true;
}

} // namespace platform
