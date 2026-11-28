#pragma once
#include "game/effects/particles/ParticleSystemElement.h"
#include "graphics/scene3d/ColorVertex.h"
#include "math/Vector3.h"

// 0x651DCC - облако точек: mCount точек вокруг mOrigin одной отрисовкой, цвет у каждой свой
class ParticleCloud : public ParticleSystemElement {
public:
    // 0x5CE650 - точка i = (xs[i], ys[i], zs[i]) * scale + origin
    ParticleCloud(double life, Vector3 origin, int32 count, const uint32* colors, const float* xs, const float* ys, const float* zs, double scale);
    // 0x5CE8A0
    ~ParticleCloud() override;

    // 0x5CE7B0
    void Update(double dt) override;
    // 0x5CE900
    void Render(ParticleRenderContext* ctx) override;
    // 0x5CE7E0 - цвета точек из палитры по кругу, RGB умножен на brightness, альфа палитры как есть
    virtual void ApplyPalette(int32 paletteCount, const uint32* palette, double brightness);

protected:
    Vector3 mOrigin;
    int32 mCount;
    double mScale;
    scene3d::ColorVertex* mPoints;
};
