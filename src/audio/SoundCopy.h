#pragma once
#include "audio/Sound.h"

// 0x64D574 - одноразовая копия звука-образца: тот же sound-файл, имя
// "Copy Sound". Живёт, пока играет голос: когда движок сбрасывает голос
// (ResetVoice), копия удаляет себя сама.
class SoundCopy final : public Sound {
public:
    // 0x4DDA40
    explicit SoundCopy(const Sound* source);

    // 0x4DDA90 - базовый сброс голоса, затем `delete this`.
    void ResetVoice() override;
};
