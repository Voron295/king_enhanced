#pragma once
#include "BlockParticleBatch.h"

// 0x64C530 - блок дождя (vtable), создаётся и живёт только внутри TaskRain.
class BlockRain : public BlockParticleBatch {
public:
    // Блок-гейт "rain_key" (или "afterthis", если ключа в модуле нет): пока список гейта пуст,
    // дождь не идёт.
    BlockBase* mGateBlock {};

    // 0x4C0A40
    BlockRain();
    // 0x4C0AB0 - освобождает буфер вершин
    ~BlockRain() override;

    // 0x4C0BA0 - запомнить гейт, выделить буфер вершин и прицепиться к родителю. При отказе
    // выделения возвращает E_OUTOFMEMORY
    int32 Init(BlockBase* parent, Material* material, int32 particles, int32 listId);

    // 0x4C0CB0
    int Render(int renderFlags, Renderer* renderer) override;
};
