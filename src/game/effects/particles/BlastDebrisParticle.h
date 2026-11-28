#pragma once
#include "game/effects/particles/ScaledParticle.h"

#include <stddef.h>

class NodePool;

// Обломок взрыва: горящий или дымящий кусок летит с гравитацией 1.81, крутит текстуру
// и гибнет, опустившись ниже точки выброса; горящий тянет дымовой шлейф
class BlastDebrisParticle : public ScaledParticle {
public:
    Vector3 mVelocity;
    Vector3 mEmitPos;
    float mUvSpin {}; // скорость вращения UV, [-2pi, 2pi]
    float mUvAngle {};
    float mUvRadiusU {0.70710677f};
    float mUvRadiusV {0.70710677f};
    float mSize {};        // не читается
    int32 mSmokeTrail {1}; // != 0 - тянет шлейф

    // 0x5A1980 - узел буфера пула (Preallocate)
    BlastDebrisParticle() = default;
    // 0x59EFF0 - квад size x size
    BlastDebrisParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float size, Material** frames, int32 frameCount);

    // 0x59F100 - базовые Update не зовёт: кадр и возраст стоят, жизнь 100 с не наступает
    void Update() override;

    // 0x59F6E0 - кадр непрозрачен, затем AnimParticleNode::Render
    int Render(int renderFlags, Renderer* renderer) override;

private:
    // Звенья шлейфа через 0.1 м от прошлой позиции до текущей
    void EmitTrail(const Vector3& prevPos);
};

// 0x6F6AD4 - пул обломков взрыва (создаёт InitUnManager)
extern NodePool* gBlastDebrisPool;

// 0x4BA470 - обломки взрыва по gBlastSmokeDensity: горящий со шлейфом и дымящий,
// дымящий со шлейфом или осколок без шлейфа
void EmitBlastSmoke(const Vector3* pos, const Vector3* velocity);
