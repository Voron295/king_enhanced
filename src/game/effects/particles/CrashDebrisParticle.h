#pragma once
#include "game/effects/particles/ScaledParticle.h"

#include <stddef.h>

class NodePool;

// Осколок удара: летит по баллистике с удвоенной гравитацией в позиции и крутит текстуру;
// кадр атласа выбирается случайно при рождении
class CrashDebrisParticle : public ScaledParticle {
public:
    Vector3 mVelocity;
    float mSpin {}; // скорость вращения UV, [pi, 2pi]
    float mSpinAngle {};
    float mUvRadiusU {0.70710677f};
    float mUvRadiusV {0.70710677f};
    float mGravity {-9.81f};

    // 0x5A2ED0 - узел буфера пула (Preallocate)
    CrashDebrisParticle() = default;
    // 0x59DE90 - квад size x size, жизнь 3 c
    CrashDebrisParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float size, Material** frames, int32 frameCount);

    // 0x59DFE0 - размер квада не меняется
    void Update() override;

    // 0x59E260 - AnimParticleNode::Render без прозрачности по возрасту
    int Render(int renderFlags, Renderer* renderer) override;
};

// 0x6F6AC0 - пул осколков (создаёт InitUnManager)
extern NodePool* gCrashDebrisPool;

// 0x4BB620 - осколки удара: count частиц размера size из точки pos, разлёт по четверти
// плоскости поперёк normal со скоростью speed плюс velocity. broadcast != 0 - событие своё:
// пакет 3 уходит в запись и в сеть, даже при выключенных осколках
void EmitCrashDebris(Vector3* pos, Vector3* normal, Vector3* velocity, float speed, int32 count, float size, int32 broadcast);
