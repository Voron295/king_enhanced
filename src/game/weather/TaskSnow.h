#pragma once
#include "game/tasks/Task.h"

class BlockSnow;
class Material;
class TheGame;
class WeatherEmitter;

// Задача снегопада; создаётся под гейтом gSnowEnabled > 0.5, указатель на неё не сохраняется.
class TaskSnow : public Task {
public:
    BlockSnow* mBlock;        // 0x20
    WeatherEmitter* mEmitter; // 0x24
    TheGame* mTheGame;        // 0x28
    // 0x2C - пишется конструктором (= 1) и не читается: выключатель не работает.
    int32 mEnabled; // 0x2C

    // 0x4BE9E0
    TaskSnow(TheGame* game, Material* material);
    // 0x4BEEC0
    ~TaskSnow() override;

    // 0x4BEB70
    void OnPrepareFrame() override;
};
