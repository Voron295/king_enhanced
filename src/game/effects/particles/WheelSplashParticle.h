#pragma once
#include "game/effects/particles/WetSprayParticle.h"

class NodePool;

// Капли брызг из-под колеса: постоянный размер, живут 0.3 с, летят со скоростью машины
// без торможения, текстура повёрнута и крутится случайно
class WheelSplashParticle : public WetSprayParticle {
public:
    // 0x5A25F0 - узел буфера пула (Preallocate)
    WheelSplashParticle() = default;
    // 0x59CE60 - normal не читается
    WheelSplashParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, const Vector3* normal, float size, Material** frames, int32 frameCount);

    // 0x59CFD0
    int Render(int renderFlags, Renderer* renderer) override;
};

// 0x6F6AB0 - пул капель (создаёт InitUnManager)
extern NodePool* gWheelSplashPool;
