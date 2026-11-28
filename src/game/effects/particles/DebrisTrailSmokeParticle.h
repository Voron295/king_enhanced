#pragma once
#include "game/effects/particles/SmokeParticle.h"

#include <stddef.h>

class NodePool;

// Звено дымового шлейфа обломка взрыва: живёт 0.75 с и сносится ветром
class DebrisTrailSmokeParticle : public SmokeParticle {
public:
    Vector3 mEmitPos;
    Vector3 mVelocity;
    float mDrag {}; // замедление, м/с^2

    // 0x5A1F80 - узел буфера пула (Preallocate)
    DebrisTrailSmokeParticle() = default;
    // 0x59BB20
    DebrisTrailSmokeParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float sizeStart, float sizeEnd, Material** frames, int32 frameCount);

    // 0x59BBE0
    void Update() override;
};

// 0x6F6AA4 - пул звеньев шлейфа (создаёт InitUnManager)
extern NodePool* gDebrisTrailPool;

// 0x4BA980 - звено шлейфа без гейта плотности
void EmitDebrisTrailSmoke(const Vector3* pos, const Vector3* velocity, float sizeStart, float sizeEnd);
