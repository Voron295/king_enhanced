#pragma once
#include "game/effects/particles/SmokeParticle.h"

#include <stddef.h>

class NodePool;

// Клуб пара: растёт из точки, после 10-го кадра атласа сносится в случайную сторону,
// с 14-го поднимается вверх
class VaporParticle : public SmokeParticle {
public:
    Vector3 mEmitPos;
    Vector3 mVelocity;
    int32 mDrifting {}; // снос уже выбран

    // 0x5A2A10 - узел буфера пула (Preallocate)
    VaporParticle() = default;
    // 0x59D460 - размер от 0 до scale * 4, жизнь 1.28 c
    VaporParticle(TheGame* game, const Vector3* pos, float scale, Material** frames, int32 frameCount);

    // 0x59D550 - размер растёт по квадрату доли жизни, ScaledParticle::Update пропускается
    void Update() override;
};

// 0x6F6AB8 - пул частиц пара (создаёт InitUnManager)
extern NodePool* gVaporPool;

// 0x4BB0F0 - клуб пара размером scale, если включён gExhaustVaporEnabled;
// последний аргумент не читается
void EmitVapor(Vector3* pos, float scale, int32 unused);
