#pragma once
#include "game/weather/BlockParticleBatch.h"

// 0x64C694 - блок-батч штрихов со вторым материалом TaskDrops ("snow" при создании
// из AEffectsInit, "rain" из AEffectsRestart); геометрию сливает только снежный узел
class BlockDropStreak : public BlockParticleBatch {
public:
    // 0x4C2820
    BlockDropStreak() = default;
    // 0x4C2980
    ~BlockDropStreak() override;

    // 0x4C2840
    int Render(int renderFlags, Renderer* renderer) override;
};
