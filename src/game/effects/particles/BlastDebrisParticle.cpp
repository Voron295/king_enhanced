#include "game/effects/particles/BlastDebrisParticle.h"

#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/particles/DebrisTrailSmokeParticle.h"
#include "game/effects/particles/NodePool.h"
#include "graphics/EffectMaterialOverride.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "math/EngineAxes.h"

#include <cmath>
#include <new>

NodePool* gBlastDebrisPool = nullptr; // 0x6F6AD4

namespace {

// Покомпонентно (float)(v * s), s без округления до float
Vector3 ScaleD(const Vector3& v, double s) {
    return {static_cast<float>(v.x * s), static_cast<float>(v.y * s), static_cast<float>(v.z * s)};
}

double RandUnit() {
    return VisualRand() * static_cast<double>(kKingRandScale);
}

} // namespace

BlastDebrisParticle::BlastDebrisParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float size, Material** frames, int32 frameCount)
    : ScaledParticle(game, pos, size, size, frames, frameCount, 100.0f, 100.0f, 100) {
    mEmitPos       = *pos;
    mVelocity      = *velocity;
    mSize          = size;
    const float r1 = static_cast<float>(RandUnit());
    mUvSpin        = static_cast<float>((r1 - RandUnit()) * kParticleSpinPi * 2.0);
}

void BlastDebrisParticle::Update() {
    const Vector3 prevPos = mPosition;
    const float dt        = static_cast<float>(mGame->mGlobalRate);
    mVelocity -= gWorldUp * 1.81f * dt;
    mPosition = ScaleD(mVelocity, mGame->mGlobalRate) + mPosition;
    mUvAngle  = static_cast<float>(mUvSpin * mGame->mGlobalRate + mUvAngle);
    RotateQuadUv(mUvAngle, mUvRadiusU, mUvRadiusV);
    if (mSmokeTrail) {
        EmitTrail(prevPos);
    }
    mPos.center                    = mPosition;
    mElements[0].mMaterialOverride = mFrames[0];
    // NaN - гибель
    if (!(mPosition.z >= mEmitPos.z)) {
        Kill();
    }
}

void BlastDebrisParticle::EmitTrail(const Vector3& prevPos) {
    // Центр квада ещё стоит на позиции прошлого кадра
    const double length = (mPos.center - mPosition).Length();
    const float lengthF = static_cast<float>(length);
    const int32 count   = static_cast<int32>(std::floor(length / 0.1f));
    double headShare    = (0.75f - mGame->mGlobalRate) * 1.3333334f;
    // NaN - ноль
    if (headShare > 1.0f) {
        headShare = 1.0f;
    } else if (!(headShare >= 0.0f)) {
        headShare = 0.0f;
    }
    const float headSize = static_cast<float>((1.0f - headShare) * 2.0 + headShare * 0.25f);
    const Vector3 step   = (mPosition - prevPos) * 0.1f / lengthF;
    if (count <= 0) {
        return;
    }
    // При одном звене 0 / 0 - размер NaN
    const float last = static_cast<float>(count - 1);
    for (int32 i = 0; i < count; ++i) {
        const Vector3 lift = ScaleD(gWorldUp, RandUnit());
        const float front0 = static_cast<float>(RandUnit());
        const double front = RandUnit() - front0;
        const float side0  = static_cast<float>(RandUnit());
        // Сумма двух выборок: снос вправо в [0, 2)
        const double side      = RandUnit() + side0;
        const Vector3 velocity = (ScaleD(gWorldRight, side) + ScaleD(gWorldFront, front)) + lift;
        const float index      = static_cast<float>(i);
        const Vector3 pos      = prevPos + step * index;
        const float size       = static_cast<float>(static_cast<double>(count - 1 - i) * headSize / last + index * 0.25f / static_cast<double>(last));
        EmitDebrisTrailSmoke(&pos, &velocity, size, 2.0f);
    }
}

int BlastDebrisParticle::Render(int renderFlags, Renderer* renderer) {
    EffectMaterialOverride effect;
    effect.SetTransparency(0.0f);
    return RenderParticle(renderFlags, renderer, &effect);
}

void EmitBlastSmoke(const Vector3* pos, const Vector3* velocity) {
    // NaN-настройка обломки пропускает
    if (1.0 - gBlastSmokeDensity >= RandUnit() + 0.1f) {
        return;
    }
    const double roll = RandUnit();
    if (!(roll >= 0.4f)) {
        if (PoolNode* const node = PoolAlloc(0xC4, gBlastDebrisPool)) {
            new (node) BlastDebrisParticle(gTheGamePtr, pos, velocity, 0.25f, gBurnMaterials, 1);
        }
        if (PoolNode* const node = PoolAlloc(0xC4, gBlastDebrisPool)) {
            (new (node) BlastDebrisParticle(gTheGamePtr, pos, velocity, 0.25f, gMsmokeMaterials, 1))->mSmokeTrail = 0;
        }
    } else if (!(roll >= 0.8f)) {
        if (PoolNode* const node = PoolAlloc(0xC4, gBlastDebrisPool)) {
            new (node) BlastDebrisParticle(gTheGamePtr, pos, velocity, 0.25f, gMsmokeMaterials, 1);
        }
    } else {
        // Выборка кадра - только при удачной аллокации; пустая таблица даёт нулевой терминатор
        if (PoolNode* const node = PoolAlloc(0xC4, gBlastDebrisPool)) {
            const int32 index                                                                                             = static_cast<int32>(static_cast<double>(static_cast<uint32>(gCrPartMaterialsCount)) * RandUnit());
            (new (node) BlastDebrisParticle(gTheGamePtr, pos, velocity, 0.25f, &gCrPartMaterials[index], 1))->mSmokeTrail = 0;
        }
    }
}
