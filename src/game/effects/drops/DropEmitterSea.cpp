#include "game/effects/drops/DropEmitterSea.h"

#include "game/core/TheGame.h"
#include "game/effects/drops/DropZoneSea.h"
#include "game/marine/MarineGlobals.h"
#include "game/marine/MarineNode.h"

// Сперва снимок gMarineNode, потом зона с этим же указателем
DropEmitterSea::DropEmitterSea(TheGame* game)
    : DropEmitter(game) {
    mMarine = gMarineNode;
    mZone   = new DropZoneSea(mMarine);
    mColor  = 0xFF505050;
    AllocPool();
}

DropEmitterSea::~DropEmitterSea() {
    delete mZone;
}

// 0x4C3940 - высота волны пишется до проверок жизни: даже умирающая капля встаёт на волну
int DropEmitterSea::Advance(DropParticle* p, float dt) {
    p->mPhase = dt * mPhaseRate + p->mPhase;

    // Позиция частицы: callee читает x/y, мы пишем z
    p->mPos.z = static_cast<float>(mMarine->SampleWaveHeight(&p->mPos));

    // Жива при "меньше", NaN тоже живёт
    if (p->mSize >= mMaxSize) {
        return 0;
    }
    if (p->mPhase >= mPhaseLimit) {
        return 0;
    }
    return 1;
}

// 0x4C3990
int DropEmitterSea::Spawn(DropParticle* p) {
    Vector3 pos {};
    Vector3 normal {};

    if (!mZone->PickRandom(&pos, &normal)) {
        return 0;
    }

    // Множитель 1.5 есть (у DropEmitterSurface его нет)
    p->mSize  = mSizeBase * 1.5f;
    p->mPhase = 0.0f;
    p->mPos   = pos;
    return 1;
}

// 0x4C3A70
void DropEmitterSea::PrepareFrame() {
    UpdateColorFromPalette(0.305f);
    mZone->Refill(mGame);
}

// 0x4C3A40
void DropEmitterSea::SetEnabled(int on) {
    if (!on) {
        mZone->Clear();
    }
    mEnabled = on;
    if (!on) {
        mSpawnAccum = 0.0f;
    }
}
