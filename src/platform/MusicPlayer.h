#pragma once
#include <memory>

namespace platform {

// Проигрыватель одного музыкального файла (mp3/wav/mid). Выбор треков и
// громкость из меню живут в игре. Создаётся, используется и разрушается на
// одном потоке.
class MusicPlayer {
public:
    enum class State {
        None, // файл не открыт
        Stopped,
        Paused,
        Playing,
    };

    static std::unique_ptr<MusicPlayer> Create();
    virtual ~MusicPlayer() = default;

    virtual bool Open(const char* path) = 0;
    virtual bool Play()                 = 0;
    virtual bool Stop()                 = 0;
    // Playing переходит в Stopped по концу файла; опрашивать периодически.
    virtual State GetState() = 0;
    // Амплитуда 0..1.
    virtual bool SetVolume(double amplitude) = 0;
};

} // namespace platform
