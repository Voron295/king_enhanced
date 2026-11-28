#pragma once
#include "game/effects/particles/SmokeParticle.h"

#include <stddef.h>

class NodePool;

// Клуб выхлопного дыма: вылетает по направлению трубы, тормозится mDrag до остановки,
// затем всплывает со скоростью 0.5
class ExhaustSmokeParticle : public SmokeParticle {
public:
    Vector3 mEmitPos;
    Vector3 mVelocity;
    float mDrag {3.0f}; // замедление, м/с^2; 0 - торможение закончилось

    // 0x5A23B0 - узел буфера пула (Preallocate)
    ExhaustSmokeParticle() = default;
    // 0x59C3E0 - размер от scale * 0.5 до scale * 4, жизнь 0.75 c
    ExhaustSmokeParticle(TheGame* game, const Vector3* pos, const Vector3* dir, float scale, Material** frames, int32 frameCount);

    // 0x59C4D0
    void Update() override;
};

// 0x6F6AAC - пул частиц выхлопа (создаёт InitUnManager)
extern NodePool* gExhaustSmokePool;

// 0x4BADF0 - клуб выхлопного дыма из pos по направлению dir; два последних аргумента не читаются
void EmitExhaustSmoke(Vector3* pos, Vector3* dir, int32 unused1, int32 unused2);
