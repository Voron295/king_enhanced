#include "game/effects/blasts/TaskMnBlow3.h"

#include "core/KingRand.h"
#include "game/core/TheGame.h"
#include "game/effects/blasts/TaskBenzoNotify.h"
#include "game/effects/blasts/TaskFire.h"
#include "game/effects/particles/BlastDebrisParticle.h"
#include "game/effects/particles/SmokePuffParticle.h"
#include "game/tasks/TaskManager.h"
#include "math/EngineAxes.h"
#include "ui/menu/MenuControls.h"

namespace {

constexpr float kLifetime     = 2.0f;
constexpr float kFireStart    = 0.0f;
constexpr float kSmokeStart   = 0.0f;
constexpr float kFireDuration = kLifetime - kFireStart;
constexpr float kRandAngle    = 1.9165625e-04f; // 2pi / 32767
constexpr float kRoofHeight   = 4.0f;

// Покомпонентно (float)(v * s), s без округления до float
Vector3 ScaleD(const Vector3& v, double s) {
    return {static_cast<float>(v.x * s), static_cast<float>(v.y * s), static_cast<float>(v.z * s)};
}

double RandUnit() {
    return VisualRand() * static_cast<double>(kKingRandScale);
}

// 0x4DC940 - точка над крышей навеса заправки (оси заправки)
bool InCanopyFootprint(const Vector3& p) {
    // NaN - мимо навеса
    return p.y >= 0.0f && !(p.y > 12.0f) && p.x >= -10.0f && !(p.x > 10.0f);
}

// 0x4DC990 - частица, которая на следующем шаге уйдёт выше крыши навеса,
// ложится на крышу без вертикальной скорости
void ClampToCanopy(const Vector3& pos, const Vector3& velocity, Vector3& outPos, Vector3& outVelocity) {
    // NaN проходит насквозь
    if (velocity.z * 0.75 + pos.z >= kRoofHeight) {
        const Vector3 next = pos + velocity * 0.75f;
        if (InCanopyFootprint(next)) {
            outPos      = {pos.x, pos.y, kRoofHeight};
            outVelocity = {velocity.x, velocity.y, 0.0f};
            return;
        }
    }
    outPos      = pos;
    outVelocity = velocity;
}

} // namespace

TaskMnBlow3::TaskMnBlow3(TheGame* game, const Matrix* pose, const Vector3* offset)
    : Task(0, "mnBlow3") {
    mGame     = game;
    mLifetime = kLifetime;
    mPos      = *offset;
    mOrigin   = *offset;
    mVelocity = gWorldUp * 2.0f;
    mPose     = *pose;
    for (int32 k = 5; k != 0; --k) {
        const float front0    = static_cast<float>(RandUnit());
        const Vector3 forward = ScaleD(gWorldFront, RandUnit() - front0) * 4.0f;
        const float side0     = static_cast<float>(RandUnit());
        const Vector3 side    = ScaleD(gWorldRight, RandUnit() - side0) * 4.0f;
        const double lift     = VisualRand() * static_cast<double>(6.1037019e-05f) + 2.0f;
        const Vector3 dir     = mPose.TransformDir((side + ScaleD(gWorldUp, lift)) + forward);
        const Vector3 pos     = mPose.TransformPoint(mOrigin);
        EmitBlastSmoke(&pos, &dir);
    }
    mGame->mTaskManager.Add(this);
}

TaskMnBlow3::~TaskMnBlow3() {
    // 2 - проигрывание реплея
    if (gMenuControls->GetRecordPlayState() == kReplayPlayback) {
        return;
    }
    const Vector3 fireVelocity = mPose.TransformDir(gWorldUp * 4.0f);
    const Vector3 firePos      = mPose.TransformPoint(mOrigin - gWorldUp);
    // 60..90 c
    const float heavyLifetime = static_cast<float>(KingRand() * static_cast<double>(9.1555528e-04f) + 60.0f);
    TaskFire* const heavyFire = new TaskFire(mGame, &firePos, &fireVelocity, heavyLifetime);
    heavyFire->mHeavy         = 1;
    heavyFire->mSmokeShare    = 0.7f;
    heavyFire->Activate(1);
    // 30..45 c
    const float lightLifetime = static_cast<float>(KingRand() * static_cast<double>(4.5777764e-04f) + 30.0f);
    TaskFire* const lightFire = new TaskFire(mGame, &firePos, &fireVelocity, lightLifetime);
    lightFire->Activate(1);
    lightFire->mSmokeShare = 0.7f;
    // NaN - второй срок
    const float delay = !(heavyLifetime >= lightLifetime) ? lightLifetime : heavyLifetime;
    new TaskBenzoNotify(mGame, mPumpId, mCallback, mBenzoVrIndex, delay);
}

void TaskMnBlow3::Process() {
    const double rate = mGame->mGlobalRate;
    mAge              = static_cast<float>(rate + mAge);
    mPos              = ScaleD(mVelocity, rate) + mPos;
    mGrowth           = static_cast<float>(rate * mGrowthRate + mGrowth);

    if (mAge > kFireStart) {
        // При NaN берётся mPuffSize
        const float ringRadius = (mRadius > mPuffSize ? mRadius : mPuffSize) * 0.5f;
        const float jitter     = (mRadius > mPuffSize ? mRadius : mPuffSize) * 0.375f;
        for (int32 k = 5; k != 0; --k) {
            const float front0       = static_cast<float>(RandUnit());
            const Vector3 forward    = ScaleD(gWorldFront, RandUnit() - front0) * jitter;
            const float side0        = static_cast<float>(RandUnit());
            const Vector3 side       = ScaleD(gWorldRight, RandUnit() - side0) * jitter;
            const Vector3 velocity   = (side + mVelocity) + forward;
            const float angle        = static_cast<float>(VisualRand() * static_cast<double>(kRandAngle));
            const Vector3 ringOffset = Matrix::RotationZ(angle).TransformPoint(gWorldRight) * ringRadius;
            Vector3 puffPos;
            Vector3 puffVelocity;
            ClampToCanopy(ringOffset + mPos, velocity, puffPos, puffVelocity);
            puffPos              = mPose.TransformPoint(puffPos);
            puffVelocity         = mPose.TransformDir(puffVelocity);
            const int32 kind     = RandUnit() > 0.5f ? kSmokeVapor : kSmokePuff;
            Vector3 fastVelocity = puffVelocity * 1.5f;
            EmitExplosionSmoke(&puffPos, &fastVelocity, mPuffSize * 6.0f, mPuffSize * 12.0f, 3.0f, 0.75f, kind);
            const double fireRoll = RandUnit();
            // Огонь всё реже к концу жизни шара; NaN - выброс
            if (!(mAge / (kFireDuration + kFireStart) >= fireRoll)) {
                EmitExplosionSmoke(&puffPos, &puffVelocity, mPuffSize * 6.0f, mPuffSize * 9.0f, 3.0f, 0.5f, kSmokeBurn);
            }
        }
    }

    if (mAge > kSmokeStart) {
        for (int32 k = 15; k != 0; --k) {
            const float angle  = static_cast<float>(VisualRand() * static_cast<double>(kRandAngle));
            const Vector3 side = Matrix::RotationZ(angle).TransformPoint(gWorldRight) * 0.5f;
            const Vector3 pos  = mPose.TransformPoint(mOrigin);
            const Vector3 dir  = mPose.TransformDir(gWorldUp * 1.3333334f + side);
            const int32 kind   = RandUnit() > 0.5f ? kSmokeVapor : kSmokePuff;
            EmitExplosionSmoke(&pos, &dir, 1.0f, mPuffSize * 6.0f, 0.0f, 3.0f, kind);
        }
    }

    if (mAge > mLifetime) {
        CreateNode(1);
    } else {
        AddNodeToManager(1);
    }
}
