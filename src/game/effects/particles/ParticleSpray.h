#pragma once
#include "game/effects/particles/ParticleSystemElement.h"
#include "math/Vector3.h"

// 0x651E18 - залп частиц: владеет списком летящих облаков, тикает и рисует их, мёртвые удаляет.
// Когда список пуст, mLife становится -1.0 и задача-владелец сносит залп
class ParticleSpray : public ParticleSystemElement {
public:
    // 0x5CEC00 - count облаков веером вокруг dir по курсу (+-22.5 градуса, при wide +-45
    // и боковой снос), скорость растёт с speed
    ParticleSpray(int32 count, Vector3 pos, Vector3 dir, double speed, const uint32* palette, int32 paletteCount, int32 wide);
    // 0x5CE530
    ~ParticleSpray() override;

    // 0x5CE5B0
    void Update(double dt) override;
    // 0x5CE620
    void Render(ParticleRenderContext* ctx) override;

private:
    ParticleSystemElement* mChildren;
};
