#include "game/effects/drops/DropEmitterSurface.h"

#include "core/KingRand.h"
#include "game/core/TheGame.h"

DropEmitterSurface::DropEmitterSurface(TheGame* game)
    : DropEmitter(game) {
    mColor = 0xFF505050;
    AllocPool();
}

// 0x4C31F0 - возраст пишется до проверок; жива при "меньше", NaN тоже живёт
int DropEmitterSurface::Advance(DropParticle* p, float dt) {
    p->mPhase = dt * mPhaseRate + p->mPhase;

    // Проверка размера всегда истинна: mSize = mSizeBase (0.25), а mMaxSize = 5.5
    if (p->mSize >= mMaxSize) {
        return 0;
    }
    if (p->mPhase >= mPhaseLimit) {
        return 0;
    }
    return 1;
}

// 0x4C3230
int DropEmitterSurface::Spawn(DropParticle* p) {
    Vector3 pos {};
    Vector3 normal {};

    // Рабочая зона берётся при roll строго больше 0.05, пустая mZoneStatic - иначе и при NaN
    const float roll   = static_cast<float>(static_cast<double>(VisualRand()) * kKingRandScale);
    DropZoneList* zone = &mZoneRay;
    if (!(roll > 0.05f)) {
        zone = &mZoneStatic;
    }

    if (!zone->PickRandom(&pos, &normal)) {
        return 0;
    }

    // Размер без множителя 1.5 (у морского и наземного узлов он есть)
    p->mSize  = mSizeBase;
    p->mPhase = 0.0f;
    p->mPos   = pos;
    // Нормаль вычисляется зоной и отбрасывается
    return 1;
}

// 0x4C3300 - Refill только у mZoneRay
void DropEmitterSurface::PrepareFrame() {
    UpdateColorFromPalette(0.17f);
    mZoneRay.Refill(mGame);
}

// 0x4C3450
void DropEmitterSurface::SetEnabled(int on) {
    if (!on) {
        mZoneStatic.Clear();
        mZoneRay.Clear();
    }
    mEnabled = on;
    if (!on) {
        mSpawnAccum = 0.0f;
    }
}
