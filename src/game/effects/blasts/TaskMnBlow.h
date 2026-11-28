#pragma once
#include "game/tasks/Task.h"
#include "math/Vector3.h"

#include <stddef.h>

class TheGame;

// 0x64D49C - мини-взрыв точки цистерны: огненный шар 2 с поднимается и дымит
class TaskMnBlow : public Task {
public:
    float mLifetime; // 2.0f
    float mAge;
    TheGame* mGame;
    Vector3 mPos;      // центр шара
    Vector3 mVelocity;
    Vector3 mOrigin;   // точка взрыва
    float mGrowthRate; // 0.8f
    float mGrowth;     // не читается
    float mRadius;     // 4.0f
    float mPuffSize;   // 0.5f

    // 0x4DA560
    TaskMnBlow(TheGame* game, const Vector3* pos);

    // 0x4DA860
    void Process() override;
};
