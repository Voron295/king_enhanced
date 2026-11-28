#pragma once
#include "game/tasks/Task.h"

class BlockRain;
class Material;
class TheGame;
class WeatherEmitter;

// Задача дождя; создаётся под гейтом gRainEnabled > 0.5, указатель на неё не сохраняется.
// Отличия от TaskSnow, помимо тюнинга эмиттера: рабочий гейт mEnabled, блок-гейт по имени
// "rain_key", полноцветная покраска через HSL, один AddNodeToManager за тик и отсутствие
// проверки материала.
class TaskRain : public Task {
public:
    BlockRain* mBlock;        // 0x20
    WeatherEmitter* mEmitter; // 0x24
    TheGame* mTheGame;        // 0x2C
    // 0x30 - гейт в начале Process. Пишется только конструктором (= 1), выключателя нет
    int32 mEnabled; // 0x30

    // 0x4BEF40
    TaskRain(TheGame* game, Material* material);
    // 0x4BF500
    ~TaskRain() override;

    // 0x4BF0B0
    void Process() override;
};
