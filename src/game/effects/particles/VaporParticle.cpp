#include "game/effects/particles/VaporParticle.h"

#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/particles/NodePool.h"
#include "math/EngineAxes.h"

#include <new>

NodePool* gVaporPool = nullptr; // 0x6F6AB8

VaporParticle::VaporParticle(TheGame* game, const Vector3* pos, float scale, Material** frames, int32 frameCount)
    : SmokeParticle(game, pos, 0.0f, scale * 4.0f, frames, frameCount, static_cast<float>(1.28f / static_cast<double>(static_cast<uint32>(frameCount))), 1.28f, 100) {
    mFlags |= 1;
    mEmitPos = *pos;
}

void VaporParticle::Update() {
    if (mFrameIndex >= 14) {
        mVelocity.z = 1.0f;
    }
    if (mFrameIndex > 10 && !mDrifting) {
        const float rx = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        mVelocity.x    = static_cast<float>((VisualRand() * static_cast<double>(kKingRandScale) - rx) * 0.25f);
        const float ry = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
        mDrifting      = 1;
        mVelocity.y    = static_cast<float>((VisualRand() * static_cast<double>(kKingRandScale) - ry) * 0.25f);
    }
    mPosition += mVelocity * static_cast<float>(mGame->mGlobalRate);
    mPos.center = mPosition;

    double t = (static_cast<double>(mLifetime) - mAge) / mLifetime;
    // Отрицательная и NaN-доля - 0
    if (!(t >= 0.0)) {
        t = 0.0;
    } else if (t > 1.0) {
        t = 1.0;
    }
    t *= t;
    const double size        = mWidthEnd * (1.0 - t) + mWidthStart * t;
    const float lo           = static_cast<float>(size * -0.5);
    const float hi           = static_cast<float>(size * 0.5);
    mElements[0].mPointsX[0] = lo;
    mElements[0].mPointsX[1] = hi;
    mElements[0].mPointsX[2] = hi;
    mElements[0].mPointsX[3] = lo;
    mElements[0].mPointsY[0] = lo;
    mElements[0].mPointsY[1] = lo;
    mElements[0].mPointsY[2] = hi;
    mElements[0].mPointsY[3] = hi;
    AnimParticleNode::Update();
}

void EmitVapor(Vector3* pos, float scale, int32 unused) {
    (void)unused;
    // NaN-настройка пара не даёт
    if (!(gExhaustVaporEnabled > 0.5f)) {
        return;
    }
    if (PoolNode* const node = PoolAlloc(0xB4, gVaporPool)) {
        new (node) VaporParticle(gTheGamePtr, pos, scale, gMvaporMaterials, gMvaporMaterialsCount);
    }
}
