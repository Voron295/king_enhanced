#pragma once
#include "core/common.h"
#include "math/Vector3.h"

class Sound;

// Хэндл именованного звука-образца из NamedResourceStorage. Своего деструктора нет:
// хэндлы из gAEffectsSounds освобождаются delete без разрушения ресурса
class SoundRef {
public:
    Sound* mSound; // ресурс-образец из NamedResourceStorage

    // 0x4DD980
    explicit SoundRef(const char* name);

    // 0x4DD9A0 - при непустом mSound копия образца, запущенная в точке pos
    // с дальностью range и громкостью volume
    void PlayAt(Vector3 pos, double range, double volume);
};
