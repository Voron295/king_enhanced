#pragma once
#include "game/effects/particles/ScaledParticle.h"

struct RGB;

// Общий уровень двух классов мокрых брызг из-под колёс; у Render общая часть -
// цвет воды по записи 8 палитры
class WetSprayParticle : public ScaledParticle {
public:
    WetSprayParticle() = default;
    WetSprayParticle(TheGame* game, const Vector3* pos, float sizeStart, float sizeEnd, Material** frames, int32 frameCount, float frameDuration, float lifetime);

    // 0x59CB60 / 0x59D160 - на первом тике только ScaledParticle::Update, без движения и вращения UV
    void Update() override;

protected:
    // Цвет записи 8 палитры в HSL: насыщенность вдвое ниже, яркость +0.375 с двусторонним клампом
    static void GetWaterHsl(float& hue, float& lightness, float& saturation);
    static RGB HslToPaletteRgb(float hue, float lightness, float saturation);
    // AnimParticleNode::Render цветом воды (MATERIAL_USE_COL) и прозрачностью transparency
    int RenderWater(int renderFlags, Renderer* renderer, float transparency);

    Vector3 mEmitPos; // пишется, не читается
    Vector3 mVelocity;
    float mDrag {};   // замедление, м/с^2; 0 - стоит
    float mUvAngle {};
    float mUvSpin {}; // скорость вращения UV, [-2pi, 2pi]
    float mUvRadiusU {0.70710677f};
    float mUvRadiusV {0.70710677f};
};
