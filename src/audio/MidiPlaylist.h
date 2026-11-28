#pragma once
#include "core/common.h"

#include <vector>

// Плейлист MIDI-плеера. Выбор следующего трека: случайное число в [0, сумма mWeight),
// каждому треку в скользящее среднее подаётся 0.0, выбранному 1.0; mScore - квадрат
// среднего, mWeight = (max(mScore) - mScore) / max(mScore). Чем чаще трек играл
// недавно, тем меньше шанс выбрать его снова.
struct MidiTrack {
    std::vector<char> mName; // имя файла трека

    // Скользящее среднее "как часто трек играл" - те же поля, что у AiAverager
    // (game/ai/Player.h); audio от game не зависит, поэтому поля продублированы.
    double mAvgWeightNew {}; // 0x10
    double mAvgWeightOld {}; // 0x18
    double mAvgValue {};     // 0x20

    double mWeight {};       // вес в случайном выборе
    double mScore {};        // квадрат среднего (свежесть проигрывания)

    // Свежая запись: окно усреднителя 4, начальный вес 0.1.
    void InitDefaults() {
        mAvgWeightNew  = 1.0;
        mAvgWeightOld  = 0.0;
        mAvgValue      = 0.0;
        mWeight        = 0.1;
        mScore         = 0.0;
        const double w = 1.0 / 4.0;
        mAvgWeightNew  = w;
        mAvgWeightOld  = 1.0 - w;
    }

    // Новое скользящее среднее и его же возврат.
    double AddSample(double x) {
        mAvgValue = mAvgWeightOld * mAvgValue + x * mAvgWeightNew;
        return mAvgValue;
    }
};

// 0x723D48 - плейлист. Пишет MidiScanMask, читает поток плеера, чистит MidiPlaylistClear.
extern std::vector<MidiTrack> gMidiPlaylist;

// 0x5FF850 - поднять MIDI-плеер и построить плейлист из каталога dir.
int MidiInitPlaylist(const char* dir);

// 0x5FFB00 - снести плеер и очистить плейлист (ёмкость сохраняется). Возврат всегда 0.
int MidiPlaylistClear();
