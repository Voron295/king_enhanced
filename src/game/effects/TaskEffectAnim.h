#pragma once
#include "game/effects/TaskMotion.h"

class Sound;

// Разовая анимация эффекта по квадратному атласу (пыль от пули "bulletDust",
// взрыв мины "mineExplose") с позиционным звуком на первом прогоне
class TaskEffectAnim : public TaskMotion {
public:
    // 0x5A4E80 - атлас gridSize x gridSize, кадров gridSize^2, жизнь = gridSize^2 * frameDuration;
    // элементов свечения 1 при глубине экрана 1, иначе 4
    TaskEffectAnim(TheGame* game, BlockBase* host, Vector3 pos, double size, const char* materialName, const char* soundName, int32 gridSize, double frameDuration);

    // 0x5A4FA0
    void OnPrepareFrame() override;

private:
    Sound* mSound;  // звук эффекта из NamedResourceStorage (может быть 0)
    double mVolume; // громкость, ctor кладёт 1.0

    friend struct TaskEffectAnimLayout;
};

struct TaskEffectAnimLayout {
};
