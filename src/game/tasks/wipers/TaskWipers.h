#pragma once
#include "game/tasks/wipers/TaskWipersGlass.h"

class Sound;

// 0x64FE60 - задача дворников и дождя на лобовом стекле (vtable), верхний уровень иерархии
// TaskWipersBase -> TaskWipersGlass -> TaskWipers. Добавляет тумблер дворников и их звук;
// OnPrepareFrame решает видимость дворников и рефракции по виду камеры и погоде.
class TaskWipers : public TaskWipersGlass {
public:
    // 0x56D4F0. Блоки ищутся при вычислении аргументов базы - до конструирования Task, от
    // последнего аргумента к первому
    explicit TaskWipers(TheGame* game);
    ~TaskWipers() override;

    // 0x5767C0 - тумблер дворников (клавиша 38, реплей)
    void OnLate() override;
    // Видимость дворников и рефракции, звук взмаха, скорость машины, затем
    // TaskWipersGlass::OnPrepareFrame
    void OnPrepareFrame() override;

    void SetWipersOn(int32 on) { mWipersOn = on; }
    int32 GetWipersOn() const { return mWipersOn; }

private:
    Sound* mWipersSound; // 0xD0 - "wipersSound"
    int mWipersOn;       // 0xD4 - тумблер вкл/выкл (клавиша 38 + мультиплеер)
};

// 0x6F34B8 - живая задача дворников текущего заезда; обнуляет её TheGame::PreLoadGame.
inline TaskWipers* gTaskWipers = nullptr;

// 0x56D650 - тумблер дворников; без задачи - 0
inline int32 AreWipersOn() {
    return gTaskWipers ? gTaskWipers->GetWipersOn() : 0;
}

// 0x67B730 - тумблер дворников при проигрывании реплея; пишет приёмник пакета 0x3C0
inline int32 gReplayWipersOn = 1;
