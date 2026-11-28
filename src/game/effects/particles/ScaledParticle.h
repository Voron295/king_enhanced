#pragma once
#include "game/effects/particles/AnimParticleNode.h"

#include <stddef.h>

// Частица, у которой билборд линейно меняет размер за время жизни
class ScaledParticle : public AnimParticleNode {
public:
    float mWidthStart {}; // при рождении
    float mWidthEnd {};   // к концу жизни
    float mHeightStart {};
    float mHeightEnd {};

    ScaledParticle() = default;
    // 0x59AB40 - unused не читается (единственный вызыватель шлёт 100). sortNode базе -
    // gThatSortNodeAlias; квад базы берётся из стартовой пары размеров
    ScaledParticle(TheGame* game, const Vector3* position, float widthStart, float widthEnd, float heightStart, float heightEnd, Material** frames, int32 frameCount, float frameDuration, float lifetime, int32 unused);
    // 0x59AAA0 - квадратная частица: ширина и высота растут одинаково от sizeStart до sizeEnd
    ScaledParticle(TheGame* game, const Vector3* position, float sizeStart, float sizeEnd, Material** frames, int32 frameCount, float frameDuration, float lifetime, int32 unused);

    // 0x59AC20 - квад по доле оставшейся жизни, затем AnimParticleNode::Update
    void Update() override;

    // 0x59ABD0 - прозрачность материала кадра, затем AnimParticleNode::Render
    int Render(int renderFlags, Renderer* renderer) override;

protected:
    // Тело Render: прозрачность по возрасту поверх параметров base
    int RenderScaled(int renderFlags, Renderer* renderer, const EffectMaterialOverride& base);
    // Вращение UV квада: angle растёт на spin * t^2 * dt (t - доля оставшейся жизни)
    void SpinQuadUv(float spin, float& angle, float radiusU, float radiusV);
    // UV квада на угле angle: вершины на фазах 5pi/4, 7pi/4, pi/4, 3pi/4 вокруг
    // центра текстуры
    void RotateQuadUv(float angle, float radiusU, float radiusV);
};

// На ULP ниже float(pi): литерал автора у вращающихся частиц
const float kParticleSpinPi = 3.1415926f;
