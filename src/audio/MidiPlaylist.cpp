#include "MidiPlaylist.h"

#include "audio/MidiPlayer.h" // MidiPlayerDestroy
#include "core/GameClock.h"
#include "game/core/Ran3.h"   // Ran3State::SeedCommon
#include "io/FilePath.h"

#include <filesystem>
#include <string.h>
#include <system_error>

// Сборка плейлиста MIDI-плеера.

std::vector<MidiTrack> gMidiPlaylist; // 0x723D48

// 0x723D58 - каталог музыки с завершающим разделителем, без терминирующего нуля
static std::vector<char> gMidiPath; // 0x723D58

// 0x5FF5A0 - добавить в плейлист все файлы каталога gMidiPath, подходящие под маску.
static void MidiScanMask(const char* mask) {
    const std::string dir(gMidiPath.begin(), gMidiPath.end());
    for (const FileEntry& file : FilePath::ListFiles(dir.c_str(), mask)) {
        // Полный путь = каталог + имя файла вместе с нулём
        std::vector<char> fullPath = gMidiPath;
        fullPath.insert(fullPath.end(), file.mName.c_str(), file.mName.c_str() + file.mName.size() + 1);

        MidiTrack track;
        track.mName = fullPath;
        track.InitDefaults();
        gMidiPlaylist.push_back(track);
    }
}

// 0x5FF850 - посеять ГСЧ плеера, запомнить каталог музыки и построить плейлист.
// dir - значение ключа [INSTALL] music из truck.ini (по умолчанию "."). Возврат всегда 0.
int MidiInitPlaylist(const char* dir) {
    // Каталог сканируется на каждой сессии; поток плеера читает плейлист без блокировки
    MidiPlaylistClear();

    Ran3State state;
    memset(state.mTable, 0, sizeof(state.mTable));
    state.SeedCommon(static_cast<int32>(MmTimeGetTime() ^ 0x9A4EC86u));
    gMidiRan3 = state;

    // Полный путь каталога с завершающим разделителем: к нему дописываются имена файлов
    std::error_code error;
    std::string fullPath = std::filesystem::absolute(dir, error).string();
    if (!fullPath.empty() && fullPath.back() != '\\' && fullPath.back() != '/') {
        fullPath += static_cast<char>(std::filesystem::path::preferred_separator);
    }

    // Каталог хранится без терминирующего нуля
    gMidiPath.assign(fullPath.begin(), fullPath.end());

    MidiScanMask("*.wav");
    MidiScanMask("*.mid");
    MidiScanMask("*.mp3");
    return 0;
}

// 0x5FFB00 - разрушает элементы, буфер остаётся.
int MidiPlaylistClear() {
    MidiPlayerDestroy();
    gMidiPlaylist.clear();
    return 0;
}
