#pragma once
#include "game/effects/particles/ParticleCloud.h"

// 0x651DEC - ком грязи из-под колеса: облако точек из общих таблиц формы, летит по
// баллистике и каждый кадр перекрашивается запомненной палитрой с текущей яркостью
class FlyingParticleCloud : public ParticleCloud {
public:
    // 0x5CE930 - точек не больше 100, центр сдвинут вдоль velocity на случайную долю
    FlyingParticleCloud(int32 count, Vector3 pos, Vector3 velocity, double life);
    // 0x5CEA50
    ~FlyingParticleCloud() override;

    // 0x5CEB10
    void Update(double dt) override;
    // 0x5CEAB0 - перекрасить и запомнить палитру для покадровой перекраски
    void ApplyPalette(int32 paletteCount, const uint32* palette, double brightness) override;

    // 0x5CEFE0 - заново разыгрывает таблицы формы облака; ctor ParticleSpray зовёт её
    // перед каждым залпом
    static void InitShapeTables();

private:
    Vector3 mVelocity;
    uint32* mPalette;
    int32 mPaletteCount;
};
