#include "game/effects/particles/SmokePuffParticle.h"

#include "core/GameClock.h"
#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/EffectMaterials.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/particles/FlameParticle.h"
#include "game/effects/particles/NodePool.h"
#include "game/effects/particles/SteamPuffParticle.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "math/EngineAxes.h"

#include <algorithm>
#include <new>

NodePool* gSmokePuffPool = nullptr; // 0x6F6AA0

SmokePuffParticle::SmokePuffParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, Material** frames, int32 frameCount, float lifetime)
    : SmokePuffParticle(game, pos, velocity, 1.0f, 5.0f, frames, frameCount, lifetime, 3.0f) {
}

SmokePuffParticle::SmokePuffParticle(TheGame* game, const Vector3* pos, const Vector3* velocity, float sizeStart, float sizeEnd, Material** frames, int32 frameCount, float lifetime, float drag)
    : SmokeParticle(game, pos, sizeStart, sizeEnd, frames, frameCount, static_cast<float>(lifetime / static_cast<double>(static_cast<uint32>(frameCount))), lifetime, 100) {
    mFlags |= 1;
    mEmitPos       = *pos;
    mVelocity      = *velocity;
    mDrag          = drag;
    const float r1 = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    mUvSpin        = static_cast<float>((r1 - VisualRand() * static_cast<double>(kKingRandScale)) * kParticleSpinPi * 2.0);
}

void SmokePuffParticle::Update() {
    Drift(0.21f);
}

void SmokePuffParticle::Drift(float windScale) {
    // NaN-дистанция тормоз не взводит
    if ((mEmitPos - mPosition).Length() > 15.0f) {
        mDrag = 20.0f;
    }
    // NaN-замедление не тормозит
    if (mDrag < 0.0f || mDrag > 0.0f) {
        const float dt     = static_cast<float>(mGame->mGlobalRate);
        const Vector3 step = -mVelocity.Normalized() * mDrag * dt;
        mVelocity += step;
        // Скорость развернулась - клуб встаёт
        if (mVelocity.DotD(step) > 0.0) {
            mDrag     = 0.0f;
            mVelocity = gZeroVector;
        }
    }
    const float rate = static_cast<float>(mGame->mGlobalRate);
    if (TaskWeatherAndTime* const weather = gWeatherTask) {
        mPosition += (mVelocity + gWorldFront * weather->mWindStrength * windScale) * rate;
    } else {
        mPosition += mVelocity * rate;
    }
    mPos.center = mPosition;
    ScaledParticle::Update();
    SpinQuadUv(mUvSpin, mUvAngle, mUvRadiusU, mUvRadiusV);
}

void EmitDamageSmoke(Vector3* pos, Vector3* velocity, float density, int32 unused) {
    (void)unused;
    const double roll = VisualRand() * static_cast<double>(kKingRandScale) + 0.2f;
    // NaN-настройка дым пропускает
    if (1.0 - gDamageSmokeDensity >= roll) {
        return;
    }
    // NaN-плотность дыма не даёт
    if (!(density >= 0.4f)) {
        return;
    }
    const float smokeShare = static_cast<float>((static_cast<double>(density) - 0.4f) * 1.6666666f);
    // При NaN-доле идёт дым
    if (VisualRand() * static_cast<double>(kKingRandScale) > smokeShare) {
        if (PoolNode* const node = PoolAlloc(0xC0, gSteamPuffPool)) {
            new (node) SteamPuffParticle(gTheGamePtr, pos, velocity, gMvaporMaterials, gMvaporMaterialsCount, 1.5f);
        }
    } else {
        if (PoolNode* const node = PoolAlloc(0xC0, gSmokePuffPool)) {
            new (node) SmokePuffParticle(gTheGamePtr, pos, velocity, gMsmokeMaterials, gMsmokeMaterialsCount, 1.5f);
        }
    }
    if (!(density > 0.7f)) {
        return;
    }
    const Vector3 flameVelocity = {velocity->x, velocity->y, velocity->z * 0.8f};
    if (PoolNode* const node = PoolAlloc(0xD4, gFlamePool)) {
        new (node) FlameParticle(gTheGamePtr, pos, &flameVelocity, gBurnMaterials, gBurnMaterialsCount, 0.5f, 0.75f);
    }
}

namespace {

void SpawnSteamPuff(Vector3* pos, Vector3* velocity) {
    if (PoolNode* const node = PoolAlloc(0xC0, gSteamPuffPool)) {
        new (node) SteamPuffParticle(gTheGamePtr, pos, velocity, gMvaporMaterials, gMvaporMaterialsCount, 1.5f);
    }
}

void SpawnSmokePuff(Vector3* pos, Vector3* velocity) {
    if (PoolNode* const node = PoolAlloc(0xC0, gSmokePuffPool)) {
        new (node) SmokePuffParticle(gTheGamePtr, pos, velocity, gMsmokeMaterials, gMsmokeMaterialsCount, 1.5f);
    }
}

} // namespace

void EmitFireSmoke(Vector3* pos, Vector3* velocity, float intensity) {
    const double roll      = VisualRand() * static_cast<double>(kKingRandScale);
    const float rollStored = static_cast<float>(roll);
    // NaN-настройка дым пропускает
    if (1.0 - gFireSmokeDensity >= roll + 0.1f) {
        return;
    }
    // NaN-сила дыма не даёт
    if (!(intensity >= 0.4f)) {
        return;
    }
    const double smokeShare = (static_cast<double>(intensity) - 0.4f) * 1.6666666f;
    if (!(intensity >= 0.7f)) {
        // При NaN-доле - пар
        if (!(smokeShare >= rollStored)) {
            SpawnSteamPuff(pos, velocity);
        } else {
            SpawnSmokePuff(pos, velocity);
        }
        return;
    }
    const Vector3 flameVelocity = {velocity->x, velocity->y, velocity->z * 0.8f};
    if (!(0.5f >= rollStored)) {
        if (PoolNode* const node = PoolAlloc(0xD4, gFlamePool)) {
            new (node) FlameParticle(gTheGamePtr, pos, &flameVelocity, gBurnMaterials, gBurnMaterialsCount, 0.5f, 0.75f);
        }
    } else {
        SpawnSmokePuff(pos, velocity);
    }
}

namespace {

// Период шанса выброса дыма и пламени пожара
constexpr double kFireEmitPeriod = 0.05;

} // namespace

bool FireEmitChance() {
    const double dt = std::min(GetClampedFrameDt(), kFireEmitPeriod);
    return VisualRand() * static_cast<double>(kKingRandScale) * kFireEmitPeriod <= dt;
}

void EmitFireSmokeLite(Vector3* pos, Vector3* velocity, float smokeShare) {
    // NaN-настройка дым пропускает
    if (1.0 - gFireSmokeDensity >= VisualRand() * static_cast<double>(kKingRandScale) + 0.1f) {
        return;
    }
    if (VisualRand() * static_cast<double>(kKingRandScale) > smokeShare) {
        SpawnSteamPuff(pos, velocity);
    } else {
        SpawnSmokePuff(pos, velocity);
    }
}

void EmitExplosionSmoke(const Vector3* pos, const Vector3* velocity, float sizeStart, float sizeEnd, float drag, float lifetime, int32 kind) {
    // NaN-настройка дым пропускает
    if (1.0 - gExplosionSmokeDensity >= VisualRand() * static_cast<double>(kKingRandScale) + 0.1f) {
        return;
    }
    Material** frames;
    int32 frameCount;
    if (kind == kSmokePuff) {
        frames     = gMsmokeMaterials;
        frameCount = gMsmokeMaterialsCount;
    } else if (kind == kSmokeVapor) {
        frames     = gMvaporMaterials;
        frameCount = gMvaporMaterialsCount;
    } else if (kind == kSmokeBurn) {
        frames     = gBurnMaterials;
        frameCount = gBurnMaterialsCount;
    } else {
        return;
    }
    if (PoolNode* const node = PoolAlloc(0xC0, gSmokePuffPool)) {
        new (node) SmokePuffParticle(gTheGamePtr, pos, velocity, sizeStart, sizeEnd, frames, frameCount, lifetime, drag);
    }
}
