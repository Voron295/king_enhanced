#pragma once
#include "game/weather/BlockParticleBatch.h"

// 0x64C6E0 - блок-батч брызг с материалом "drop": в него сливают геометрию три
// дождевых узла TaskDrops. Альфа из текстуры
class BlockDropSplash : public BlockParticleBatch {
public:
    // 0x4C29B0
    BlockDropSplash() = default;
    // 0x4C2980
    ~BlockDropSplash() override;

    // 0x4C2A30
    int Render(int renderFlags, Renderer* renderer) override;
};
