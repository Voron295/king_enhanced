#pragma once
#include "game/effects/particles/ScaledParticle.h"

#include <stddef.h>

class NodePool;

// Клуб пыли из-под колеса тягача. Узел из пула: эмиттер делает PoolAlloc и размещающий ctor,
// TaskUnManager зовёт Update и сносит, рисует дерево "__ThatSortNode"
class WheelDustParticle : public ScaledParticle {
public:
    Vector3 mBasePos;   // неподвижная точка эмиссии (пол и потолок по z)
    Vector3 mVelocity;  // стартовая скорость (ось вращения клуба)
    Vector3 mOffsetVec; // радиальное смещение от оси вращения клуба
    float mSpin {};     // угловая скорость, рад/с, в [-pi, pi]
    float mGrow {};     // скорость роста радиуса, 1/с
    // Слот "цвета пыли" палитры (252/253/254), который красит TaskDustColor;
    // эмиттер шлёт вариант 0, поэтому слот всегда 252
    int32 mColorSlot {};

    // 0x5A2C50 - узел буфера пула (Preallocate)
    WheelDustParticle() = default;
    // 0x59D720
    WheelDustParticle(TheGame* game, const Vector3* pos, const Vector3* vel, float sizeStart, float sizeEnd, Material** frames, int32 frameCount, int32 colorVariant, float lifetime);
    // 0x5A2CE0
    ~WheelDustParticle() override;

    // 0x59DB50
    void Update() override;
    // 0x59DE50
    int Render(int renderFlags, Renderer* renderer) override;
};

// 0x6F6ABC - пул этого класса (500 узлов), создаёт InitUnManager
extern NodePool* gWheelDustPool;
// 0x6F6A8C - счётчик живых пылинок: ++ в ctor, -- в деструкторе, гейт лимита в эмиттере
extern int32 gDustParticleCount;

// 0x4BB1B0 - четвёртый аргумент не читается
void EmitWheelDust(Vector3* pos, const Vector3* wheelVel, float amount, int32 unused);
