#include "game/effects/drops/DropEmitterLand.h"

#include "game/core/TheGame.h"

DropEmitterLand::DropEmitterLand(TheGame* game)
    : DropEmitter(game) {
    mColor = 0xFF505050;
    AllocPool();
}

// 0x4C31F0 - возраст пишется до проверок; жива при "меньше", NaN тоже живёт
int DropEmitterLand::Advance(DropParticle* p, float dt) {
    p->mPhase = dt * mPhaseRate + p->mPhase;

    if (p->mSize >= mMaxSize) {
        return 0;
    }
    if (p->mPhase >= mPhaseLimit) {
        return 0;
    }
    return 1;
}

// 0x4C3BC0
int DropEmitterLand::Spawn(DropParticle* p) {
    Vector3 pos {};
    Vector3 normal {};

    if (!mZone.PickRandom(&pos, &normal)) {
        return 0;
    }

    p->mSize  = mSizeBase * 1.5f;
    p->mPhase = 0.0f;
    p->mPos   = pos;
    return 1;
}

// 0x4C3C70 - добавка яркости та же, что у морского (0.305)
void DropEmitterLand::PrepareFrame() {
    UpdateColorFromPalette(0.305f);
    mZone.Refill(mGame);
}

// 0x4C3DC0
void DropEmitterLand::SetEnabled(int on) {
    if (!on) {
        mZone.Clear();
    }
    mEnabled = on;
    if (!on) {
        mSpawnAccum = 0.0f;
    }
}
