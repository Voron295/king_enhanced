#include "game/effects/blasts/TaskBlow.h"

#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/SoundRef.h"
#include "game/effects/blasts/TaskFire.h"
#include "game/effects/particles/CrashDebrisParticle.h"
#include "game/tasks/TaskManager.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

namespace {

// Луч очага огня: направление (вбок и вверх) и сдвиг точки от центра взрыва
// до 0.5 м в случайную сторону
void PickFireRay(Vector3& dir, Vector3& offset) {
    const float reach  = static_cast<float>(VisualRand() * static_cast<double>(1.5259255e-05f));
    const float angle  = static_cast<float>(3.1415927f * (VisualRand() * static_cast<double>(kKingRandScale)) * 2.0);
    const Vector3 side = Matrix::RotationZ(angle).TransformPoint(gWorldRight);
    dir                = side + gWorldUp * 5.0f;
    offset             = side * reach;
}

float RandomFireLifetime() {
    return static_cast<float>(VisualRand() * static_cast<double>(1.5259255e-06f) + 0.1f);
}

} // namespace

TaskBlow::TaskBlow(TheGame* game, const Vector3* pos)
    : Task(0x69, "_Blow") {
    mPos  = *pos;
    mGame = game;
    for (int32 i = 10; i != 0; --i) {
        Vector3 dir;
        Vector3 offset;
        PickFireRay(dir, offset);
        const Vector3 firePos = offset + mPos;
        const float lifetime  = RandomFireLifetime();
        (new TaskFire(mGame, &firePos, &dir, lifetime))->Activate(1);
        if (VisualRand() * static_cast<double>(kKingRandScale) > 0.7f) {
            Vector3 debrisVelocity = (offset * 5.0f + gWorldUp) * 12.0f;
            Vector3 normal         = dir.Normalized();
            EmitCrashDebris(&mPos, &normal, &debrisVelocity, 3.0f, 2, 0.3f, 1);
        }
    }
    mElapsed             = 0.0f;
    const Matrix toWorld = mGame->GetViewMatrix().GetInverse();
    if (SoundRef* const sound = gAEffectsSounds[7]) {
        sound->PlayAt(toWorld.TransformPoint(mPos), 50.0, 1.0);
    }
    mGame->mTaskManager.Add(this);
}

void TaskBlow::Process() {
    mElapsed = static_cast<float>(mGame->mGlobalRate + mElapsed);
    Vector3 dir;
    Vector3 offset;
    PickFireRay(dir, offset);
    const Vector3 firePos = offset + mPos;
    const float lifetime  = RandomFireLifetime();
    (new TaskFire(mGame, &firePos, &dir, lifetime))->Activate(1);
    if (mElapsed > 0.3f) {
        CreateNode(1);
    } else {
        AddNodeToManager(1);
    }
}

void InitTaskBlow(Vector3* pos, int32 unused) {
    (void)unused;
    (new TaskBlow(gTheGamePtr, pos))->Activate(1);
}
