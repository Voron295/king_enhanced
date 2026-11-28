#pragma once
#include "game/effects/particles/ScaledParticle.h"

#include <stddef.h>

class NodePool;

// Язык пламени: летит как клуб дыма пожара и закручивается спиралью вокруг своей скорости
class FlameParticle : public ScaledParticle {
public:
    Vector3 mEmitPos;
    Vector3 mVelocity;
    float mDrag {3.0f}; // замедление, м/с^2; 0 - торможение закончилось
    float mUvAngle {};
    float mUvSpin {};   // скорость вращения UV, [-2pi, 2pi]
    float mUvRadiusU {0.70710677f};
    float mUvRadiusV {0.70710677f};
    Vector3 mSwirlOffset; // смещение витка спирали, поперёк скорости
    float mSwirlSpin {};  // угловая скорость спирали, [-3.5pi, 3.5pi]
    float mSwirlGrow {};  // рост радиуса спирали в секунду, [0, 0.005]

    // 0x5A2160 - узел буфера пула (Preallocate)
    FlameParticle() = default;
    // 0x59B380 - размер от size до size * 5
    FlameParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, Material** frames, int32 frameCount, float size, float lifetime);

    // 0x59B600
    void Update() override;

    // 0x59BAC0 - прозрачность от 0.2 к 0.5 за жизнь, затем AnimParticleNode::Render
    // в обход ScaledParticle::Render
    int Render(int renderFlags, Renderer* renderer) override;
};

// 0x6F6AA8 - пул языков пламени (создаёт InitUnManager)
extern NodePool* gFlamePool;
