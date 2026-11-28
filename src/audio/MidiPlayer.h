#pragma once
#include "core/WorkerThread.h"
#include "core/common.h"

namespace platform {
class MusicPlayer;
}

// 0x652DC0 - MIDI-плеер: поток, который крутит треки gMidiPlaylist через
// platform::MusicPlayer и подхватывает громкость из SetMidiVolume.
class MidiPlayer : public WorkerThread {
public:
    MidiPlayer() = default;

    // 0x5FF210 - цикл потока до запроса остановки.
    int Run() override;

private:
    // 0x5FF370 - выбрать трек по весам, обновить "свежесть" и запустить его.
    // Возврат всегда 0.
    int PickNextTrack();

    // Владеет сам Run: деструктор плеера отрабатывает раньше, чем база дождётся потока
    platform::MusicPlayer* mMusic {};
    double mVolume {1.0}; // применённая громкость
};

// 0x723D64 - живой плеер (или nullptr).
extern MidiPlayer* gMidiPlayer;

// 0x5FFAE0 - разрушить плеер и занулить gMidiPlayer.
void MidiPlayerDestroy();

// 0x5FFBF0 - громкость музыки; поток применит её на следующем витке.
void SetMidiVolume(double vol);

// 0x5FF9F0 - пересоздать плеер и запустить его поток; -1 при пустом плейлисте, иначе 0.
int MidiResume();
