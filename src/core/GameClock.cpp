#include "core/GameClock.h"

#include "game/core/TheGame.h"

double GetGameTickCount() {
    if (gFixedStepMs != 0) {
        return gFixedStepTime;
    }
    return gTheGameInstance->mTimePassed;
}

double GetClampedFrameDt() {
    if (gFixedStepMs != 0) {
        return (double)gFixedStepMs / 1000.0;
    }
    const double dt = gTheGameInstance->mGlobalRate;
    return dt > 0.25 ? 0.25 : dt;
}
