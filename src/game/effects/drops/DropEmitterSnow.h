#pragma once
#include "game/effects/drops/DropEmitter.h"
#include "game/effects/drops/DropZoneTraceRayAlt.h"

// Штрихи осадков у поверхности: публикуется своим Publish во второй блок-батч,
// гейтится gSnowAltitudeOk. mPhaseRate = -1, mPhaseLimit = 0, фаза стартует с 1.0:
// убывает и живёт ровно 1 секунду. У Publish своя семантика: цвет от фазы суток,
// альфа из фазы частицы, без LOD, другие UV, верхушка строго по мировому Z
class DropEmitterSnow final : public DropEmitter {
public:
    explicit DropEmitterSnow(TheGame* game);

    // 0x4C3490 - одна проверка (фаза), без размера
    int Advance(DropParticle* p, float dt) override;
    // 0x4C34C0
    int Spawn(DropParticle* p) override;
    // 0x4C3570 - только подкачка зоны; цвет считается внутри Publish
    void PrepareFrame() override;
    // 0x4C3DC0
    void SetEnabled(int on) override;

    // 0x4C3580 - три вершины на частицу
    virtual int Publish(BlockParticleBatch* batch);

    DropZoneTraceRayAlt mZone;
};
