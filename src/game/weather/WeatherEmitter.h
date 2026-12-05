#pragma once
#include "core/common.h"
#include "math/Vector3.h"

class BlockParticleBatch;
class TheGame;

// Узел частицы (0x20). Пул выделяется одним куском (mCapacity * 0x20) и
// прошивается в free-list; узлы кочуют между free- и active-списком
struct WeatherParticle {
    WeatherParticle* mNext; // 0x00
    Vector3 mPos;           // 0x04
    Vector3 mVelocity;      // 0x10
    // 0x1C - время жизни: 1.0 при спавне, убывает на dt * mLifeDecay. Читает только условие
    // смерти в Tick: фейда нет, частица просто исчезает
    float mLife; // 0x1C
};

// Симуляция осадков, общая для дождя и снега; различаются только тюнинг полей в
// конструкторах задач и построитель геометрии. Частицы живут в мировых координатах;
// вертикаль - Z (гравитация правит mVelocity.z, смерть частицы считается по mPos.z
// относительно камеры).
class WeatherEmitter {
public:
    int32 mCapacity;              // 0x00 - размер пула (2000)
    float mHalfSize;              // 0x08 - полуразмер спрайта (снег перебивает на 0.05)
    float mEmitInterval;          // 0x0C - шаг субцикла эмиссии (OnPrepareFrame задачи осадков переписывает каждый тик)
    float mLifeDecay;             // 0x10 - life -= dt * this (0.06 -> жизнь ~16.7 с)
    float mTimeAccum;             // 0x14 - остаток времени до следующего спавна
    float mBaseFallSpeed;         // 0x18 - базовая Z-скорость (снег перебивает на -7)
    float mGravity;               // 0x1C - vel.z -= dt * this, только для выживших
    float mWindAmp;               // 0x20 - множитель ветра при спавне
    int32 mEmitting;              // 0x24 - эмиссия включена
    int32 mActiveCount;           // 0x28 - живых частиц
    int32 mBudget {};             // 0x2C - бюджет живых (OnPrepareFrame задачи осадков клампит в 50..2000)
    float mTiltAngle {};          // 0x30 - угол наклона = FOV * 0.7
    float mSpawnDist;             // 0x34 - вынос точки спавна вверх (снег: 7)
    float mBehindCutoff;          // 0x38 - смерть при pos.z <= camZ - this
    float mColumnHeight;          // 0x3C - высота столба осадков (снег: 30)
    float mVisThreshold;          // 0x40 - порог глубины в построителях геометрии
    Vector3 mBasisA;              // 0x44 - базис наклона "+угол"
    Vector3 mBasisB;              // 0x50 - базис наклона "-угол"
    float mVisRatio {};           // 0x5C - mVisThreshold / mColumnHeight
    uint32 mColor {};             // 0x60 - ARGB частиц, OnPrepareFrame задачи осадков переписывает каждый тик
    Vector3 mEmitPos;             // 0x64 - "бегущая" точка эмиссии
    Vector3 mTargetPos;           // 0x70 - целевая точка эмиссии (её задаёт OnPrepareFrame задачи осадков)
    WeatherParticle* mFreeHead;   // 0x7C
    WeatherParticle* mActiveHead; // 0x80
    WeatherParticle* mPool;       // 0x84 - база выделенного массива
    TheGame* mTheGame;            // 0x88

    // 0x4BF580
    WeatherEmitter(TheGame* game);

    // 0x4BF620 - пересчитать базисы наклона от FOV камеры.
    void InitBasis();

    // 0x4BF7C0 - выделить пул и прошить free-list. argb - лишь начальное значение mColor: OnPrepareFrame
    // перезаписывает его на первом же тике. Всегда возвращает 0
    int32 AllocPool(uint32 argb);

    // 0x4BF850 - освободить пул и обнулить оба списка
    void FreePool();

    // 0x4BF870 - задать и текущую, и целевую точку эмиссии
    void SetEmitPos(const Vector3* pos);

    // 0x4BF8B0 - главный тик: интегрирование, отсев, спавн
    void Tick(float dt);

    // 0x4C0990
    void SetEmitting(int32 on);

    // 0x4C00C0 / 0x4C04E0 - построители геометрии. Обходят активный список и набивают в блок по 3
    // вершины на частицу
    void BuildSnowGeometry(BlockParticleBatch* block);
    void BuildRainGeometry(BlockParticleBatch* block);

private:
    // Общая для обоих построителей подготовка кадра: экранная ось, боковая ось
    // и свободный член глубины
    void SetupFrameAxes(Vector3& outForward, Vector3& outRight, float& outDotC);
};
