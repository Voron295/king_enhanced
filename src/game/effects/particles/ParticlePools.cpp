#include "game/effects/particles/ParticlePools.h"

#include "core/Log.h"
#include "game/effects/particles/BlastDebrisParticle.h"
#include "game/effects/particles/CrashDebrisParticle.h"
#include "game/effects/particles/DebrisTrailSmokeParticle.h"
#include "game/effects/particles/ExhaustSmokeParticle.h"
#include "game/effects/particles/FlameParticle.h"
#include "game/effects/particles/LightGlowParticle.h"
#include "game/effects/particles/LightNoiseParticle.h"
#include "game/effects/particles/SmokePuffParticle.h"
#include "game/effects/particles/SteamPuffParticle.h"
#include "game/effects/particles/TaskUnManager.h"
#include "game/effects/particles/VaporParticle.h"
#include "game/effects/particles/WheelDustParticle.h"
#include "game/effects/particles/WheelSplashParticle.h"
#include "game/effects/particles/WheelSprayParticle.h"
#include "game/effects/particles/WindDustParticle.h"
#include "game/effects/particles/WindLeafParticle.h"

#include <new>

namespace {

const char* const kSrcFile = "C:\\Nek\\VRAPPLVS\\TRUCK\\wasm.cpp";
const char* const kSrcDate = "Dec  4 2007";
const int32 kAssertCode    = 0x88762713;

// Узлы пулов 0x6F6AC8 / 0x6F6ACC: из этих пулов никто не выделяет, их Update недостижимы
class WindDriftParticle : public ScaledParticle {
public:
    // 0x5A32E0
    WindDriftParticle() = default;
};

class LinearDriftParticle : public ScaledParticle {
public:
    // 0x5A34C0
    LinearDriftParticle() = default;

private:
    Vector3 mVelocity;
    // Отсюда Update берёт mGlobalRate
    TheGame* mOwnGame {};
};

NodePool* gWindDriftPool   = nullptr; // 0x6F6AC8
NodePool* gLinearDriftPool = nullptr; // 0x6F6ACC

// Тип узла, ёмкость, строка ассерта; в комментарии - ctor пула / Preallocate / vtable пула
using SteamPuffPool    = ParticlePool<SteamPuffParticle, 500, 0x716>;        // 0x5A1A60 / 0x5A1A80 / 0x651260
using SmokePuffPool    = ParticlePool<SmokePuffParticle, 500, 0x742>;        // 0x5A1C40 / 0x5A1C60 / 0x651264
using DebrisTrailPool  = ParticlePool<DebrisTrailSmokeParticle, 500, 0x76E>; // 0x5A1E20 / 0x5A1E40 / 0x651268
using FlamePool        = ParticlePool<FlameParticle, 500, 0x799>;            // 0x5A2000 / 0x5A2020 / 0x65126C
using ExhaustSmokePool = ParticlePool<ExhaustSmokeParticle, 500, 0x7C5>;     // 0x5A2250 / 0x5A2270 / 0x651270
using WheelSplashPool  = ParticlePool<WheelSplashParticle, 500, 0x7F1>;      // 0x5A2490 / 0x5A24B0 / 0x651274
using WheelSprayPool   = ParticlePool<WheelSprayParticle, 500, 0x81E>;       // 0x5A26D0 / 0x5A26F0 / 0x651278
using VaporPool        = ParticlePool<VaporParticle, 500, 0x84A>;            // 0x5A28B0 / 0x5A28D0 / 0x65127C
using WheelDustPool    = ParticlePool<WheelDustParticle, 500, 0x875>;        // 0x5A2AF0 / 0x5A2B10 / 0x651280
using CrashDebrisPool  = ParticlePool<CrashDebrisParticle, 500, 0x8A1>;      // 0x5A2D70 / 0x5A2D90 / 0x651284
using WindLeafPool     = ParticlePool<WindLeafParticle, 500, 0x8CD>;         // 0x5A2F40 / 0x5A2F60 / 0x651288
using WindDriftPool    = ParticlePool<WindDriftParticle, 500, 0x8F8>;        // 0x5A3180 / 0x5A31A0 / 0x65128C
using LinearDriftPool  = ParticlePool<LinearDriftParticle, 500, 0x923>;      // 0x5A3360 / 0x5A3380 / 0x651290
using WindDustPool     = ParticlePool<WindDustParticle, 500, 0x94E>;         // 0x5A3590 / 0x5A35B0 / 0x651294
using BlastDebrisPool  = ParticlePool<BlastDebrisParticle, 500, 0x6E9>;      // 0x5A1820 / 0x5A1840 / 0x65125C
// Буфер на 1000 узлов при ёмкости 500: вторая половина в свободный список не попадает
using LightNoisePool = ParticlePool<LightNoiseParticle, 1000, 0x6BC>; // 0x5A15F0 / 0x5A1610 / 0x651258
using LightGlowPool  = ParticlePool<LightGlowParticle, 500, 0x690>;   // 0x5A1400 / 0x5A1420 / 0x651254

} // namespace

// Буфер - сырая память с узлами, созданными на месте: при сносе пула деструкторы
// по всему буферу звать нельзя (живые узлы уже разрушены, свободные свели бы
// счётчики частиц вроде gDustParticleCount в минус).
template <class T, uint32 kCount, int32 kAssertLine>
ParticlePool<T, kCount, kAssertLine>::~ParticlePool() {
    DestroyUsedNodes();
    ::operator delete(mNodes);
}

template <class T, uint32 kCount, int32 kAssertLine>
void ParticlePool<T, kCount, kAssertLine>::Preallocate() {
    mNodes = static_cast<T*>(::operator new(sizeof(T) * kCount));
    if (!mNodes) {
        // Сообщение об ошибке не прерывает выполнение: цепочки ниже идут по NULL
        KingReportError(kAssertCode, " File = %s, Line = #%ld, Date = %s ", kSrcFile, kAssertLine, kSrcDate);
    }
    for (uint32 i = 0; i < kCount; ++i) {
        new (&mNodes[i]) T;
    }

    // Связи PoolNode: у узла есть одноимённые mNext/mPrev блочной базы
    auto node = [this](uint32 i) -> PoolNode* { return &mNodes[i]; };

    // Счётчики беззнаковые, граница цепочек - mCapacity
    for (uint32 i = 0; i < static_cast<uint32>(mCapacity) - 1; ++i) {
        node(i)->mNext = node(i + 1);
    }
    node(mCapacity - 1)->mNext = nullptr;
    for (uint32 i = 1; i < static_cast<uint32>(mCapacity); ++i) {
        node(i)->mPrev = node(i - 1);
    }
    node(0)->mPrev = nullptr;
    for (uint32 i = 0; i < static_cast<uint32>(mCapacity); ++i) {
        node(i)->mPool = this;
    }

    mUsed = nullptr;
    mFree = mNodes;
    NodePool::Preallocate();
}

// 0x5A3770 - Preallocate идёт в порядке создания, AddPool - нет: пул обломков взрыва первым,
// чтобы звенья шлейфа, рождённые в его Update, обновились тем же кадром
void InitUnManager(TheGame* game) {
    gTaskUnManager = new TaskUnManager(game, 15);
    gTaskUnManager->Activate(1);

    gSteamPuffPool    = new SteamPuffPool;
    gSmokePuffPool    = new SmokePuffPool;
    gDebrisTrailPool  = new DebrisTrailPool;
    gFlamePool        = new FlamePool;
    gExhaustSmokePool = new ExhaustSmokePool;
    gWheelSplashPool  = new WheelSplashPool;
    gWheelSprayPool   = new WheelSprayPool;
    gVaporPool        = new VaporPool;
    gWheelDustPool    = new WheelDustPool;
    gCrashDebrisPool  = new CrashDebrisPool;
    gWindLeafPool     = new WindLeafPool;
    gWindDriftPool    = new WindDriftPool;
    gLinearDriftPool  = new LinearDriftPool;
    gWindDustPool     = new WindDustPool;
    gBlastDebrisPool  = new BlastDebrisPool;
    gLightNoisePool   = new LightNoisePool;
    gLightGlowPool    = new LightGlowPool;

    gSteamPuffPool->Preallocate();
    gSmokePuffPool->Preallocate();
    gDebrisTrailPool->Preallocate();
    gFlamePool->Preallocate();
    gExhaustSmokePool->Preallocate();
    gWheelSplashPool->Preallocate();
    gWheelSprayPool->Preallocate();
    gVaporPool->Preallocate();
    gWheelDustPool->Preallocate();
    gCrashDebrisPool->Preallocate();
    gWindLeafPool->Preallocate();
    gWindDriftPool->Preallocate();
    gLinearDriftPool->Preallocate();
    gWindDustPool->Preallocate();
    gBlastDebrisPool->Preallocate();
    gLightNoisePool->Preallocate();
    gLightGlowPool->Preallocate();

    gTaskUnManager->AddPool(gBlastDebrisPool);
    gTaskUnManager->AddPool(gSteamPuffPool);
    gTaskUnManager->AddPool(gSmokePuffPool);
    gTaskUnManager->AddPool(gDebrisTrailPool);
    gTaskUnManager->AddPool(gFlamePool);
    gTaskUnManager->AddPool(gExhaustSmokePool);
    gTaskUnManager->AddPool(gWheelSplashPool);
    gTaskUnManager->AddPool(gWheelSprayPool);
    gTaskUnManager->AddPool(gVaporPool);
    gTaskUnManager->AddPool(gWheelDustPool);
    gTaskUnManager->AddPool(gCrashDebrisPool);
    gTaskUnManager->AddPool(gWindLeafPool);
    gTaskUnManager->AddPool(gWindDriftPool);
    gTaskUnManager->AddPool(gLinearDriftPool);
    gTaskUnManager->AddPool(gWindDustPool);
    gTaskUnManager->AddPool(gLightNoisePool);
    gTaskUnManager->AddPool(gLightGlowPool);
}
