#include "platform/miniaudio/MaMusicPlayer.h"

#include "io/FilePath.h"
#include "platform/miniaudio/MaEngine.h"

namespace platform {

std::unique_ptr<MusicPlayer> MusicPlayer::Create() {
    return std::make_unique<MaMusicPlayer>();
}

MaMusicPlayer::MaMusicPlayer()
    : mEngine(MaEngine::Create()) {}

MaMusicPlayer::~MaMusicPlayer() {
    Close();
}

void MaMusicPlayer::Close() {
    if (mSoundReady) {
        ma_sound_uninit(&mSound);
    }
    mSoundReady = false;
    mState      = State::None;
}

// Неизвестный формат (в том числе .mid) - отказ, как у неудачного открытия
// файла: состояние None, игра выбирает следующий трек.
bool MaMusicPlayer::Open(const char* path) {
    Close();
    if (!mEngine) {
        return false;
    }
    // Путь каталога музыки берётся из ini как есть: с '\' и в чужом регистре
    const std::string resolved = FilePath::ResolvePath(path);
    const ma_uint32 flags      = MA_SOUND_FLAG_STREAM | MA_SOUND_FLAG_NO_SPATIALIZATION | MA_SOUND_FLAG_NO_PITCH;
    if (ma_sound_init_from_file(mEngine->Get(), resolved.c_str(), flags, nullptr, nullptr, &mSound) != MA_SUCCESS) {
        return false;
    }
    mSoundReady = true;
    ma_sound_set_volume(&mSound, mVolume);
    mState = State::Stopped;
    return true;
}

bool MaMusicPlayer::Play() {
    if (mState != State::Stopped && mState != State::Paused) {
        return false;
    }
    if (ma_sound_start(&mSound) != MA_SUCCESS) {
        return false;
    }
    mState = State::Playing;
    return true;
}

bool MaMusicPlayer::Stop() {
    if (mState != State::Playing && mState != State::Paused) {
        return false;
    }
    if (ma_sound_stop(&mSound) != MA_SUCCESS) {
        return false;
    }
    mState = State::Stopped;
    return true;
}

MusicPlayer::State MaMusicPlayer::GetState() {
    if (mState == State::Playing && ma_sound_at_end(&mSound)) {
        Stop();
    }
    return mState;
}

// Через целые сотые доли дБ в пределах -10000..0: шкала IBasicAudio.
bool MaMusicPlayer::SetVolume(double amplitude) {
    int32 cb = kCentibelsMin;
    if (amplitude > 1.0) {
        cb = 0;
    } else if (amplitude > 0.0) {
        cb = static_cast<int32>(std::log10(amplitude) * 2000.0);
    }
    mVolume = CentibelsToGain(cb);
    if (!mSoundReady) {
        return false;
    }
    ma_sound_set_volume(&mSound, mVolume);
    return true;
}

} // namespace platform
