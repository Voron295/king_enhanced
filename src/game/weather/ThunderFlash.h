#pragma once
#include "game/effects/TaskMotion.h"

class Sound;

// Разовая вспышка молнии, которую спавнит TaskThunders (задачная vtable 0x6514B4). Поверх
// TaskMotion добавляет раскат грома в конце жизни вспышки и подмену цвета палитры (индекс 8)
// на два кадра.
class ThunderFlash : public TaskMotion {
public:
    Sound* mSound;       // 0xB0 - образец грома из NamedResourceStorage
    int32 mSoundPlayed;  // 0xB4 - гром уже сыгран (одноразовый)
    double mSoundVolume; // 0xB8 - громкость; конструктор кладёт 0.8, TaskThunders сразу перебивает своей

    // 0x5A5090. Предпоследний аргумент - имя материала, последний - имя звукового ресурса.
    ThunderFlash(TheGame* game, BlockBase* host, Vector3 pos, double lifeTime, const char* materialName, const char* soundName);

    // 0x5A5590
    void OnPrepareFrame() override;

    void SetSoundVolume(double volume) { mSoundVolume = volume; }
};
