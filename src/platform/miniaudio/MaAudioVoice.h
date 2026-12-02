#pragma once

#include "core/IntTypes.h"
#include "platform/AudioDevice.h"
#include "platform/AudioVoice.h"
#include "platform/miniaudio/MaEngine.h"

#include <memory>
#include <vector>

namespace platform {

// Клип на ma_sound поверх собственной копии PCM в float. Усиления каналов
// идут через шкалу DirectSound (громкость = большее, панорама = разность в
// сотых долях дБ) и раскладываются в громкость звука и баланс
// ma_pan_mode_balance: баланс ослабляет только один канал, что даёт ровно два
// независимых усиления.
class MaAudioVoice : public AudioVoice {
public:
    // nullptr - формат не PCM 8/16 бит моно/стерео или пустой клип. reflected - выход в
    // шину отражений движка
    static std::unique_ptr<MaAudioVoice> Create(std::shared_ptr<MaEngine> engine, const PcmFormat& format, const void* pcm, uint32 bytes, bool reflected);
    ~MaAudioVoice() override;

    void Play(bool loop) override;
    void Stop() override;
    bool IsPlaying() override;
    void SetGains(float left, float right) override;
    void SetFrequency(uint32 hz) override;
    bool GetFrequency(uint32* hz) override;

private:
    explicit MaAudioVoice(std::shared_ptr<MaEngine> engine);

    // Движок разрушается последним: звук отцепляется от него в деструкторе.
    std::shared_ptr<MaEngine> mEngine;
    std::vector<float> mPcm;
    ma_audio_buffer_ref mSource {};
    ma_sound mSound {};
    bool mSoundReady   = false;
    uint32 mNativeRate = 0;
    uint32 mFrequency  = 0; // 0 - родная
};

} // namespace platform
