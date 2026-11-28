#pragma once
#include "game/tasks/Task.h"

class TheGame;

// 0x6514D4 - грозовой таймер (vtable): раз в mInterval секунд рождает разовую вспышку
// ThunderFlash перед камерой. Создаётся в конструкторе TaskWeatherAndTime с аргументами
// (game, "flash", "thunderSound", 10.0, 0.3) и сразу получает kFlagDisabled (грозы выключены,
// пока профиль погоды их не разрешит).
class TaskThunders : public Task {
public:
    TheGame* mTheGame;     // 0x20
    char* mThunderSound;   // 0x24 - имя звукового ресурса грома (копия в куче)
    char* mFlashMaterial;  // 0x28 - имя материала вспышки (копия в куче)

    double mLastFlashTime; // 0x30 - mTimePassed последней вспышки
    double mInterval;      // 0x38 - период между вспышками, сек
    double mSoundVolume;   // 0x40 - громкость, которую получает ThunderFlash

    // Биты mFlags
    enum : int32 {
        kFlagDisabled    = 0x1, // грозы запрещены (ставит/снимает владелец, TaskWeatherAndTime)
        kFlagFlashActive = 0x2  // вспышка живёт прямо сейчас (секунду после спавна); признак для владельца
    };

    int32 mFlags; // 0x48

    // 0x5A51F0
    TaskThunders(TheGame* game, const char* flashMaterial, const char* thunderSound, double interval, double soundVolume);
    // 0x5A5320
    ~TaskThunders() override;

    // 0x5A5380
    void Process() override;
};
