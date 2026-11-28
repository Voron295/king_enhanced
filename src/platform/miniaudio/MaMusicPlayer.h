#pragma once

#include "platform/MusicPlayer.h"
#include "platform/miniaudio/MaEngine.h"
#include "third_party/miniaudio/miniaudio.h"

#include <memory>

namespace platform {

// Потоковый ma_sound (mp3/wav/flac встроенными декодерами miniaudio) на
// собственном движке: музыка не зависит от устройства эффектов и его
// мастер-громкости, но стихает вместе с ним при потере фокуса окна. MIDI не
// поддерживается: Open отказывает.
class MaMusicPlayer : public MusicPlayer {
public:
    MaMusicPlayer();
    ~MaMusicPlayer() override;

    bool Open(const char* path) override;
    bool Play() override;
    bool Stop() override;
    State GetState() override;
    bool SetVolume(double amplitude) override;

private:
    void Close();

    std::shared_ptr<MaEngine> mEngine;
    ma_sound mSound {};
    bool mSoundReady = false;
    float mVolume    = 1.0f;
    State mState     = State::None;
};

} // namespace platform
