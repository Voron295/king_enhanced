#include "WeatherEmitter.h"

#include "BlockParticleBatch.h"
#include "WeatherGlobals.h"
#include "core/KingRand.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/Room.h"
#include "math/Matrix.h"

#include <cmath>

// Масштаб rand - точное обратное к 2 * RAND_MAX, а не 1/65536.
static const float kRandScaleHalf = 1.0f / 65534.0f;

// 0x4BF580
WeatherEmitter::WeatherEmitter(TheGame* game) {
    mBasisA        = {0.0f, 0.0f, 0.0f};
    mBasisB        = {0.0f, 0.0f, 0.0f};
    mActiveCount   = 0;
    mTimeAccum     = 0.0f;
    mPool          = nullptr;
    mFreeHead      = nullptr;
    mActiveHead    = nullptr;
    mBehindCutoff  = 2.0f;
    mVisThreshold  = 2.0f;
    mLifeDecay     = 0.06f;
    mEmitInterval  = 0.0001f;
    mHalfSize      = 0.1f;
    mGravity       = 0.8f;
    mBaseFallSpeed = -30.0f;
    mCapacity      = 2000;
    mEmitting      = 1;
    mWindAmp       = 0.2f;
    mSpawnDist     = 10.0f;
    mColumnHeight  = 15.0f;
    mTheGame       = game;
    InitBasis();
}

// 0x4BF620 - базисы наклона столба осадков. Угол = 0.7 полного FOV камеры
void WeatherEmitter::InitBasis() {
    mTiltAngle = (float)(mTheGame->mCurrentRoom->GetFovX() * 0.69999999f);

    Matrix m = Matrix::RotationZ(mTiltAngle);
    mBasisA  = m.TransformPoint(gWorldFront);

    m       = Matrix::RotationZ(-mTiltAngle);
    mBasisB = m.TransformPoint(gWorldFront);

    // Масштабируются сами базисы
    float k = mColumnHeight / cosf(mTiltAngle);
    mBasisA = mBasisA * k;
    mBasisB = mBasisB * k;

    mVisRatio = mVisThreshold / mColumnHeight;
}

// 0x4BF7C0
int32 WeatherEmitter::AllocPool(uint32 argb) {
    int32 n = mCapacity;
    mColor  = argb;
    mBudget = n;

    mPool = new WeatherParticle[n];
    // Прошивка free-list: каждый узел ссылается на следующий, последний - на 0
    for (int32 i = 1; i < mCapacity; ++i) {
        mPool[i - 1].mNext = &mPool[i];
    }
    mPool[mCapacity - 1].mNext = nullptr;

    mFreeHead   = mPool;
    mActiveHead = nullptr;
    return 0;
}

// 0x4BF850
void WeatherEmitter::FreePool() {
    delete[] mPool;
    mPool       = nullptr;
    mFreeHead   = nullptr;
    mActiveHead = nullptr;
}

// 0x4BF870
void WeatherEmitter::SetEmitPos(const Vector3* pos) {
    mEmitPos   = *pos;
    mTargetPos = *pos;
}

// 0x4C0990
void WeatherEmitter::SetEmitting(int32 on) {
    mEmitting = on;
    if (!on) {
        mTimeAccum = 0.0f;
    }
}

// 0x4BF8B0 - главный тик
void WeatherEmitter::Tick(float dt) {
    // --- Фаза A: интегрирование и отсев ---
    mActiveCount = 0;

    Matrix camM      = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix();
    const float camZ = camM.pos.z;

    WeatherParticle* prev = nullptr;
    WeatherParticle* p    = mActiveHead;
    while (p) {
        p->mPos += p->mVelocity * dt;
        p->mLife = p->mLife - dt * mLifeDecay;

        bool alive = (camZ - mBehindCutoff) < p->mPos.z && !(p->mLife <= 0.0f);
        if (alive) {
            // Гравитация - только выжившим
            p->mVelocity.z = p->mVelocity.z - dt * mGravity;
            prev           = p;
            ++mActiveCount;
            p = p->mNext;
        } else {
            WeatherParticle* next = p->mNext;
            p->mNext              = mFreeHead;
            mFreeHead             = p;
            if (prev) {
                prev->mNext = next;
            }
            if (p == mActiveHead) {
                mActiveHead = next;
            }
            p = next;
        }
    }

    // --- Фаза B ---
    if (!mEmitting) {
        mEmitPos = mTargetPos;
        return;
    }

    // --- Фаза C: подготовка кадра ---
    const Vector3 d = mTargetPos - mEmitPos;

    const float windStrength = gWeatherTask->mWindStrength;
    const Vector3 wind       = gWorldFront * windStrength;

    const Vector3 kUp = {0.0f, 0.0f, 1.0f};

    const float yaw = (float)mTheGame->mYawCurrent;

    // Проекция экранной оси, векторное произведение с gWorldUp и две нормализации: результаты
    // не читаются, rand не дёргается.
    {
        Matrix m  = Matrix::RotationZ(yaw);
        Vector3 v = m.TransformPoint(gWorldFront);
        Vector3 c = v.Cross(gWorldUp);
        (void)v.Normalized();
        (void)c.Normalized();
    }

    // Базисы наклона в мировые координаты
    const Matrix mYaw = Matrix::RotationZ(yaw);
    const Vector3 tA  = mYaw.TransformPoint(mBasisA);
    const Vector3 tB  = mYaw.TransformPoint(mBasisB);

    float remaining = dt;
    if (dt <= 0.0f) {
        return;
    }

    // --- Фаза D: субцикл эмиссии ---
    while (remaining > mTimeAccum) {
        const float t = mTimeAccum;
        mEmitPos += d * t / dt;

        remaining -= mTimeAccum;

        WeatherParticle* node = mFreeHead;
        mTimeAccum            = mEmitInterval;

        if (node && mBudget > mActiveCount) {
            mFreeHead = node->mNext;

            node->mPos = kUp * mSpawnDist + mEmitPos;

            // Три вызова rand на частицу, строго в этом порядке. Если частица не родилась - rand не
            // дёргается вовсе
            const float s1 = ((float)VisualRand() * (1.0f - mVisRatio)) * kKingRandScale + mVisRatio;
            const float s2 = ((float)VisualRand() * (1.0f - mVisRatio)) * kKingRandScale + mVisRatio;

            Vector3 offB = tB * s2;
            Vector3 offA = tA * s1;
            node->mPos   = (node->mPos + offA) + offB;
            node->mLife  = 1.0f;

            const float speed = ((float)VisualRand() * kRandScaleHalf + 1.0f) * mBaseFallSpeed;
            node->mVelocity   = kUp * speed + wind * mWindAmp;

            node->mNext = mActiveHead;
            mActiveHead = node;
            ++mActiveCount;
        }

        if (remaining <= 0.0f) {
            return;
        }
    }

    mTimeAccum = mTimeAccum - remaining;
    mEmitPos   = mTargetPos;
}

// Общая подготовка обоих построителей: экранная ось в мировых координатах,
// боковая ось = cross(gWorldUp, forward) и свободный член глубины
void WeatherEmitter::SetupFrameAxes(Vector3& outForward, Vector3& outRight, float& outDotC) {
    Matrix m   = Matrix::RotationZ((float)mTheGame->mYawCurrent);
    outForward = m.TransformPoint(gWorldFront);

    outRight = gWorldUp.Cross(outForward);
    outDotC  = -mTheGame->mViewPos.ToVector3().Dot(outForward);
}

// 0x4C00C0 - снежинка = равносторонний треугольник, растущий с расстоянием. Ветра в геометрии
// нет (он учтён только в скорости частицы при спавне)
void WeatherEmitter::BuildSnowGeometry(BlockParticleBatch* block) {
    Vector3 fwd, right;
    float dotC;
    SetupFrameAxes(fwd, right, dotC);

    Vector3 armBase   = right * mHalfSize;
    const Vector3 upP = {0.0f, 0.0f, mHalfSize};
    const Vector3 upM = {0.0f, 0.0f, -mHalfSize};

    block->ResetVertexCount();

    for (WeatherParticle* p = mActiveHead; p; p = p->mNext) {
        const float depth = p->mPos.Dot(fwd) + dotC;
        if (!(depth > mVisThreshold)) {
            continue;
        }

        // Один коэффициент и на высоту, и на полуширину - отсюда равносторонний вид
        const float s = depth * 0.1f + 0.2f;

        Vector3 tip = upP * s;
        Vector3 v0  = tip + p->mPos;
        block->PushVertex(&v0, &mColor, 0.5f, 0.0f);

        Vector3 arm = armBase * s;
        Vector3 v1  = (p->mPos + upM) + arm;
        block->PushVertex(&v1, &mColor, 1.0f, 1.0f);

        Vector3 arm2 = armBase * s;
        Vector3 v2   = (p->mPos + upM) - arm2;
        block->PushVertex(&v2, &mColor, 0.0f, 1.0f);
    }
}

// 0x4C04E0 - капля = длинный наклонённый штрих: длина и ширина считаются разными
// коэффициентами, а основание смещено по ветру (вершина - нет)
void WeatherEmitter::BuildRainGeometry(BlockParticleBatch* block) {
    Vector3 fwd, right;
    float dotC;
    SetupFrameAxes(fwd, right, dotC);

    const float windStrength = gWeatherTask->mWindStrength;
    const Vector3 streak     = gWorldFront * windStrength * 0.025f;

    Vector3 armBase   = right * mHalfSize;
    const Vector3 upP = {0.0f, 0.0f, mHalfSize};
    const Vector3 upM = {0.0f, 0.0f, -mHalfSize};
    Vector3 base1     = streak + upM;
    Vector3 base2     = upM + streak;

    block->ResetVertexCount();

    for (WeatherParticle* p = mActiveHead; p; p = p->mNext) {
        const float depth = p->mPos.Dot(fwd) + dotC;
        if (!(depth > mVisThreshold)) {
            continue;
        }

        const float width  = depth * 0.025f + 0.25f;
        const float length = depth * 0.5f + 8.0f;

        Vector3 tip = upP * length;
        Vector3 v0  = p->mPos + tip;
        block->PushVertex(&v0, &mColor, 0.5f, 0.0f);

        Vector3 arm = armBase * width;
        Vector3 v1  = (p->mPos + base1) + arm;
        block->PushVertex(&v1, &mColor, 1.0f, 1.0f);

        Vector3 arm2 = armBase * width;
        Vector3 v2   = (p->mPos + base2) - arm2;
        block->PushVertex(&v2, &mColor, 0.0f, 1.0f);
    }
}
