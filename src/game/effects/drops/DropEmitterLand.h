#pragma once
#include "game/effects/drops/DropEmitter.h"
#include "game/effects/drops/DropZoneLand.h"

// Брызги по земле: драйвер выбирает его вместо DropEmitterSea, когда "мастер-море"
// выключено. Высота точки берётся один раз при спавне из геометрии сцены
class DropEmitterLand final : public DropEmitter {
public:
    explicit DropEmitterLand(TheGame* game);

    // 0x4C31F0
    int Advance(DropParticle* p, float dt) override;
    // 0x4C3BC0
    int Spawn(DropParticle* p) override;
    // 0x4C3C70
    void PrepareFrame() override;
    // 0x4C3DC0
    void SetEnabled(int on) override;

    DropZoneLand mZone;
};
