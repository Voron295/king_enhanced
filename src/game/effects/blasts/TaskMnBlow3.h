#pragma once
#include "game/effects/blasts/TaskBlowBenzo.h"
#include "game/tasks/Task.h"
#include "math/Matrix.h"
#include "math/Vector3.h"

#include <stddef.h>

class ItemBenzo;
class TheGame;

// 0x64D50C - огненный шар взорванной колонки: 2 с поднимается и дымит, частицы
// не пробивают крышу навеса; при сносе задачи на месте колонки загораются два очага огня
class TaskMnBlow3 : public Task {
public:
    float mLifetime;
    float mAge {};
    TheGame* mGame;
    Vector3 mPos;     // центр шара в осях заправки
    Vector3 mVelocity;
    Vector3 mOrigin;  // колонка в осях заправки
    Matrix mPose;     // поза заправки
    float mGrowthRate {0.8f};
    float mGrowth {}; // не читается
    float mRadius {4.0f};
    float mPuffSize {0.5f};
    // Ставит создатель
    BenzoPumpCallback mCallback {};
    ItemBenzo* mBenzo {};
    int32 mPumpId {};

    // 0x4DC0F0
    TaskMnBlow3(TheGame* game, const Matrix* pose, const Vector3* offset);
    // 0x4DC490
    ~TaskMnBlow3() override;

    // 0x4DCAB0
    void Process() override;
};
