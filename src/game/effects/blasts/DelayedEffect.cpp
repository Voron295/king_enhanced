#include "game/effects/blasts/DelayedEffect.h"

#include "game/effects/AEffects.h"

void DelayedEffect::Push(DelayedEffect* effect) {
    TaskDelayEff* const task = gTaskDelayEff;
    if ((uint32)task->mCount < 0xFF) {
        task->mQueue[task->mCount] = effect;
        ++task->mCount;
    } else {
        delete effect;
    }
}
