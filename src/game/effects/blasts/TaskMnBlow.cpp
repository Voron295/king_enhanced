#include "game/effects/blasts/TaskMnBlow.h"

#include "core/KingRand.h"
#include "game/core/TheGame.h"
#include "game/effects/particles/BlastDebrisParticle.h"
#include "game/effects/particles/SmokePuffParticle.h"
#include "game/tasks/TaskManager.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

namespace {

constexpr float kLifetime     = 2.0f;
constexpr float kFireStart    = 0.0f;
constexpr float kSmokeStart   = 0.0f;
constexpr float kFireDuration = kLifetime - kFireStart;

// Покомпонентно (float)(v * s), s без округления до float
Vector3 ScaleD(const Vector3& v, double s) {
    return {static_cast<float>(v.x * s), static_cast<float>(v.y * s), static_cast<float>(v.z * s)};
}

double RandUnit() {
    return VisualRand() * static_cast<double>(kKingRandScale);
}

float RandAngle() {
    return static_cast<float>(VisualRand() * static_cast<double>(3.14159274f) * static_cast<double>(6.1037019e-05f));
}

} // namespace

TaskMnBlow::TaskMnBlow(TheGame* game, const Vector3* pos)
    : Task(0, "mnBlow2") {
    mGame       = game;
    mAge        = 0.0f;
    mLifetime   = kLifetime;
    mPos        = *pos;
    mOrigin     = *pos;
    mRadius     = 4.0f;
    mPuffSize   = 0.5f;
    mGrowth     = 0.0f;
    mVelocity   = gWorldUp * 2.0f;
    mGrowthRate = 0.8f;
    for (int32 k = 20; k != 0; --k) {
        const float front0    = static_cast<float>(RandUnit());
        const Vector3 forward = ScaleD(gWorldFront, RandUnit() - front0) * 4.0f;
        const float side0     = static_cast<float>(RandUnit());
        const Vector3 side    = ScaleD(gWorldRight, RandUnit() - side0) * 4.0f;
        const double lift     = VisualRand() * static_cast<double>(6.1037019e-05f) + 2.0f;
        const Vector3 dir     = (side + ScaleD(gWorldUp, lift)) + forward;
        EmitBlastSmoke(&mOrigin, &dir);
    }
    mGame->mTaskManager.Add(this);
}

void TaskMnBlow::Process() {
    const double rate = mGame->mGlobalRate;
    mAge              = static_cast<float>(rate + mAge);
    mPos              = ScaleD(mVelocity, rate) + mPos;
    mGrowth           = static_cast<float>(rate * mGrowthRate + mGrowth);

    if (mAge > kFireStart) {
        // При NaN берётся mPuffSize
        const float ringRadius = (mRadius > mPuffSize ? mRadius : mPuffSize) * 0.5f;
        const float jitter     = (mRadius > mPuffSize ? mRadius : mPuffSize) * 0.375f;
        for (int32 k = 15; k != 0; --k) {
            const float front0       = static_cast<float>(RandUnit());
            const Vector3 forward    = ScaleD(gWorldFront, RandUnit() - front0) * jitter;
            const float side0        = static_cast<float>(RandUnit());
            const Vector3 side       = ScaleD(gWorldRight, RandUnit() - side0) * jitter;
            const Vector3 velocity   = (side + mVelocity) + forward;
            const Vector3 ringOffset = Matrix::RotationZ(RandAngle()).TransformPoint(gWorldRight) * ringRadius;
            const Vector3 puffPos    = (mPos - gWorldUp * mPuffSize) + ringOffset;
            const int32 kind         = RandUnit() > 0.5f ? kSmokeVapor : kSmokePuff;
            Vector3 fastVelocity     = velocity * 1.5f;
            EmitExplosionSmoke(&puffPos, &fastVelocity, mPuffSize * 6.0f, mPuffSize * 12.0f, 3.0f, 0.75f, kind);
            const double fireRoll = RandUnit();
            // Огонь всё реже к концу жизни шара; NaN - выброс
            if (!(mAge / (kFireDuration + kFireStart) >= fireRoll)) {
                EmitExplosionSmoke(&puffPos, &velocity, mPuffSize * 6.0f, mPuffSize * 9.0f, 3.0f, 0.5f, kSmokeBurn);
            }
        }
    }

    if (mAge > kSmokeStart) {
        for (int32 k = 15; k != 0; --k) {
            const Vector3 side     = Matrix::RotationZ(RandAngle()).TransformPoint(gWorldRight) * 0.5f;
            const Vector3 velocity = mVelocity + side;
            const int32 kind       = RandUnit() > 0.5f ? kSmokeVapor : kSmokePuff;
            EmitExplosionSmoke(&mOrigin, &velocity, 1.0f, mPuffSize * 6.0f, 0.0f, 3.0f, kind);
        }
    }

    if (mAge > mLifetime) {
        CreateNode(1);
    } else {
        AddNodeToManager(1);
    }
}
