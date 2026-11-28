#pragma once
#include "BlockParticleBatch.h"

// 0x64C4E4 - блок снега (vtable), создаётся и живёт только внутри TaskSnow.
class BlockSnow : public BlockParticleBatch {
public:
    // 0x4C0A00
    BlockSnow();
    // 0x4C0A80 - освобождает буфер вершин
    ~BlockSnow() override;

    // 0x4C0B40 - BlockRain::Init без запоминания родителя (у снега нет гейта)
    int32 Init(BlockBase* parent, Material* material, int32 particles, int32 listId);

    // 0x4C0DA0
    int Render(int renderFlags, Renderer* renderer) override;
};
