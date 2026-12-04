#pragma once
#include "game/tasks/Task.h"

class TheGame;
class GfxSurface;
class Mask;

// Капля дождя на лобовом стекле: падает и дрейфует вбок по скорости машины, рисует трек из
// 3 splat'ов; при выходе за поверхность деактивируется.
class TaskDrop : public Task {
public:
    TheGame* mTheGame;    // 0x20 - игра (mGlobalRate/mTaskManager)
    int* mCounterPtr;     // 0x24 - &owner.mActiveDropCount
    GfxSurface* mSurface; // 0x28 - offscreen-поверхность капель (owner.mDropSurface)
    Mask* mGlass2Mask;    // 0x2C - маска капли
    int mX;               // 0x30 - позиция X, пиксели
    int mY;               // 0x34 - позиция Y, пиксели
    double mStepTime {};  // игровое время с прошлого шага капли, с
    double mFallCarry {}; // падение, ещё не ушедшее в целые пиксели

    // Регистрация в менеджере задач и Start - в конструкторе.
    TaskDrop(TheGame* game, int* counter, GfxSurface* surface, Mask* glass2Mask, int x, int y);

    // 0x5A5ED0
    void OnPreForeground() override;
};
