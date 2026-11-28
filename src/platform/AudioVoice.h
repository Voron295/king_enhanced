#pragma once

#include "core/IntTypes.h"

namespace platform {

// Один звук-клип, созданный AudioDevice::CreateVoice. PCM скопирован при
// создании: исходные данные можно освобождать, пока голос играет.
// Все изменения применяются сразу - игра каждый кадр обновляет петли и
// останавливает необновлённые.
class AudioVoice {
public:
    virtual ~AudioVoice() = default;

    // С начала клипа; loop - по кругу до Stop.
    virtual void Play(bool loop) = 0;
    virtual void Stop()          = 0;
    // false после естественного конца клипа или Stop.
    virtual bool IsPlaying() = 0;

    // Линейные усиления выходных каналов 0..1 (моно-клип раскладывается на оба).
    virtual void SetGains(float left, float right) = 0;
    // Частота воспроизведения в Гц; 0 - родная частота клипа.
    virtual void SetFrequency(uint32 hz) = 0;
    // false - бэкенд не смог сообщить частоту, *hz не трогается.
    virtual bool GetFrequency(uint32* hz) = 0;
};

} // namespace platform
