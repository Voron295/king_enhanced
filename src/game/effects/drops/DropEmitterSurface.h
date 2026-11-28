#pragma once
#include "game/effects/drops/DropEmitter.h"
#include "game/effects/drops/DropZoneTraceRay.h"
#include "game/effects/drops/DropZoneTraceStatic.h"

// Главный узел брызг: работает всегда, пока идёт дождь. Держит две зоны спавна,
// но наполняется только mZoneRay: Refill у mZoneStatic пустой, и спавн из неё (~5% случаев)
// всегда даёт отказ, который гасит весь остаток спавна за кадр
class DropEmitterSurface final : public DropEmitter {
public:
    explicit DropEmitterSurface(TheGame* game);

    // 0x4C31F0
    int Advance(DropParticle* p, float dt) override;

    // 0x4C3230
    int Spawn(DropParticle* p) override;

    // 0x4C3300
    void PrepareFrame() override;

    // 0x4C3450 - чистит обе зоны
    void SetEnabled(int on) override;

    DropZoneTraceStatic mZoneStatic; // никогда не наполняется
    DropZoneTraceRay mZoneRay;
};
