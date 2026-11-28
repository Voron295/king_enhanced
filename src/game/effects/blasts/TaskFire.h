#pragma once
#include "game/tasks/Task.h"
#include "math/Vector3.h"

#include <stddef.h>

class TheGame;

// 0x64D424 - очаг огня взрыва: дымит с покачиванием, пока не выгорит,
// и мерцает общей лампой "ThrowLamp"
class TaskFire : public Task {
public:
    TheGame* mGame;
    Vector3 mPos;
    Vector3 mVelocity; // базовая скорость дыма
    float mLifetime;
    float mAge;
    float mFlickerPeriod; // 0.25f
    float mFlickerTime;
    float mWobbleX;       // цель покачивания дыма
    float mWobbleY;
    float mWobbleScale;
    float mPrevWobbleX; // прошлая цель
    float mPrevWobbleY;
    float mPrevWobbleScale;
    // != 0 - густой дым с пламенем; бензоколонка ставит 1 после ctor
    int32 mHeavy;
    float mSmokeShare; // 0.5f

    // 0x4D9B70
    TaskFire(TheGame* game, const Vector3* pos, const Vector3* velocity, float lifetime);
    // 0x4D9F40
    ~TaskFire() override;

    // 0x4D9FC0
    void Process() override;

private:
    // 0x4D9D50 - создать общую лампу, если её нет и дым пожара включён
    void EnsureLamp();
};
