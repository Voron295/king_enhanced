#include "game/tasks/TaskDrop.h"

#include "core/KingRand.h"
#include "game/core/TheGame.h"
#include "game/tasks/wipers/TaskWipersBase.h"
#include "graphics/GfxSurface.h"

#include <cstdlib>

TaskDrop::TaskDrop(TheGame* game, int* counter, GfxSurface* surface, Mask* glass2Mask, int x, int y)
    : Task(11, "drop") {
    mSurface    = surface;
    mY          = y;
    mTheGame    = game;
    mCounterPtr = counter;
    mX          = x;
    game->mTaskManager.Add(this);
    mGlass2Mask = glass2Mask;
    Task::Activate(1);
}

// Капля падает (vy = dt*50) и дрейфует вбок (vx = (mX/width - 0.5)*speed*0.9 +
// (rand%8 - 4)); рисует трек из 3 splat'ов на 1/3, 2/3, 3/3 движения этого кадра.
void TaskDrop::Process() {
    int vy           = static_cast<int>(mTheGame->mGlobalRate * 50.0);
    int r            = VisualRand() % 8;
    GfxSurface* surf = mSurface;
    int vx           = static_cast<int>(
        (static_cast<double>(mX) / static_cast<double>(surf->mWidth) - 0.5) * gWiperSpeed * 0.9 + static_cast<double>(r - 4));

    if (gRainDetailMode) {
        DrawWiperDropAlpha(surf, mX + vx / 3, mY + vy / 3, mGlass2Mask);
        DrawWiperDropAlpha(surf, mX + 2 * vx / 3, mY + 2 * vy / 3, mGlass2Mask);
        DrawWiperDropAlpha(surf, mX + vx, mY + vy, mGlass2Mask);
    } else {
        DrawWiperDropPixel(surf, mX + vx / 3, mY + vy / 3, mGlass2Mask);
        DrawWiperDropPixel(surf, mX + 2 * vx / 3, mY + 2 * vy / 3, mGlass2Mask);
        DrawWiperDropPixel(surf, mX + vx, mY + vy, mGlass2Mask);
    }

    mY += vy;
    mX += vx;
    if (surf->mHeight <= mY || mX <= 0 || mX >= surf->mWidth) {
        // Декрементируется указатель, а не счётчик: owner.mActiveDropCount при смерти капли не убывает.
        --mCounterPtr;
        Task::CreateNode(1); // деактивация -> деструктор
    } else {
        Task::AddNodeToManager(1);
    }
}
