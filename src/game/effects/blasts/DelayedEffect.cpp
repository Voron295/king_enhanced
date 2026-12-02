#include "game/effects/blasts/DelayedEffect.h"

#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"

void DelayedEffect::Push(DelayedEffect* effect) {
    TaskDelayEff* const task = gTaskDelayEff;
    if ((uint32)task->mCount < 0xFF) {
        effect->mTick              = static_cast<uint32>(gTheGamePtr->mTaskManager.mTickCount);
        task->mQueue[task->mCount] = effect;
        ++task->mCount;
    } else {
        delete effect;
    }
}
