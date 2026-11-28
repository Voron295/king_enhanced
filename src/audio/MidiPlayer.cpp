#include "audio/MidiPlayer.h"

#include "audio/MidiPlaylist.h"
#include "game/core/Ran3.h" // gMidiRan3
#include "platform/MusicPlayer.h"

#include <chrono>
#include <mutex>
#include <thread>

MidiPlayer* gMidiPlayer = nullptr; // 0x723D64

// 0x723B60 / 0x683C58 - мьютекс громкости и сама громкость
static std::mutex gMidiVolumeLock;
static double gMidiVolume = 1.0;

// 0x5FF210
int MidiPlayer::Run() {
    if (gMidiPlaylist.empty()) {
        return -1;
    }
    const std::unique_ptr<platform::MusicPlayer> music = platform::MusicPlayer::Create();
    if (!music) {
        return -5;
    }
    mMusic = music.get();
    while (!IsStopRequested()) {
        const platform::MusicPlayer::State state = mMusic->GetState();
        if (state == platform::MusicPlayer::State::Stopped || state == platform::MusicPlayer::State::None) {
            PickNextTrack();
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
        bool changed = false;
        {
            std::lock_guard<std::mutex> guard(gMidiVolumeLock);
            // При равенстве и NaN громкость не трогается
            if (mVolume < gMidiVolume || mVolume > gMidiVolume) {
                mVolume = gMidiVolume;
                changed = true;
            }
        }
        if (changed) {
            mMusic->SetVolume(mVolume);
        }
    }
    mMusic->Stop();
    mMusic = nullptr;
    return 0;
}

// 0x5FF370
int MidiPlayer::PickNextTrack() {
    double weightSum = 0.0;
    for (const MidiTrack& track : gMidiPlaylist) {
        weightSum += track.mWeight;
    }
    const uint32 roll   = gMidiRan3.Next() % 1000000u;
    const double target = static_cast<double>(roll) * weightSum * 1e-06;

    size_t chosen = 0;
    double acc    = 0.0;
    for (size_t i = 0; i < gMidiPlaylist.size(); ++i) {
        const MidiTrack& track = gMidiPlaylist[i];
        // NaN не попадает ни в один интервал
        if (target >= acc && acc + track.mWeight >= target) {
            chosen = i;
            break;
        }
        acc += track.mWeight;
    }

    for (size_t i = 0; i < gMidiPlaylist.size(); ++i) {
        MidiTrack& track = gMidiPlaylist[i];
        track.mScore     = track.AddSample(i == chosen ? 1.0 : 0.0);
    }
    for (MidiTrack& track : gMidiPlaylist) {
        track.mScore = track.mScore * track.mScore;
    }
    double maxScore = 0.0;
    for (const MidiTrack& track : gMidiPlaylist) {
        if (!(maxScore >= track.mScore)) { // NaN тоже становится максимумом
            maxScore = track.mScore;
        }
    }
    for (MidiTrack& track : gMidiPlaylist) {
        track.mWeight = (maxScore - track.mScore) / maxScore;
    }

    {
        std::lock_guard<std::mutex> guard(gMidiVolumeLock);
        mVolume = gMidiVolume;
    }
    mMusic->Open(gMidiPlaylist[chosen].mName.data());
    mMusic->SetVolume(mVolume);
    mMusic->Play();
    return 0;
}

// 0x5FFAE0
void MidiPlayerDestroy() {
    if (gMidiPlayer) {
        delete gMidiPlayer;
    }
    gMidiPlayer = nullptr;
}

// 0x5FFBF0
void SetMidiVolume(double vol) {
    std::lock_guard<std::mutex> guard(gMidiVolumeLock);
    gMidiVolume = vol;
}

// 0x5FF9F0
int MidiResume() {
    if (gMidiPlaylist.empty()) {
        return -1;
    }
    if (gMidiPlayer) {
        delete gMidiPlayer;
    }
    gMidiPlayer = new MidiPlayer();
    gMidiPlayer->Start();
    return 0;
}
