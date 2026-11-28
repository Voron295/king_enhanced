#pragma once
#include "game/effects/particles/WindLeafParticle.h"

class NodePool;

// Клуб пыли на ветру: движение листа, цвет одного из трёх слотов пыли палитры, полупрозрачный
class WindDustParticle : public WindLeafParticle {
public:
    // 0x5A36F0 - узел буфера пула (Preallocate)
    WindDustParticle() = default;
    // 0x59E930
    WindDustParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float size, Material** frames, int32 frameCount, int32 kind);

    // 0x59E9D0
    int Render(int renderFlags, Renderer* renderer) override;

private:
    int32 mColorSlot {}; // kDustColorSlot*, красит TaskDustColor
    int32 mKind {};      // не читается
};

// 0x6F6AD0 - пул пыли на ветру (создаёт InitUnManager)
extern NodePool* gWindDustPool;
