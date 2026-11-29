#include "game/core/SimStep.h"

#include "game/core/SimulationTuning.h"

#include <algorithm>
#include <cmath>

int32 SimStep::BeginFrame(double elapsed, double step) {
    mStep = step;
    // NaN и обратный ход часов времени не дают
    if (!(elapsed > 0.0)) {
        elapsed = 0.0;
    }
    if (elapsed > gSimulationTuning.stallLimit) {
        mAccumulator = step;
    } else {
        mAccumulator += elapsed;
    }
    const int32 maxPasses = std::max(1, static_cast<int32>(gSimulationTuning.maxCatchUp / step + 0.5));
    int32 passes          = 0;
    while (mAccumulator + gSimulationTuning.passTolerance >= step && passes < maxPasses) {
        mAccumulator -= step;
        ++passes;
    }
    // Долг сверх предела проходов сгорает
    if (mAccumulator >= step) {
        mAccumulator = std::fmod(mAccumulator, step);
    }
    return passes;
}

double SimStep::GetAlpha() const {
    const double alpha = mAccumulator / mStep;
    return alpha < 0.0 ? 0.0 : (alpha > 1.0 ? 1.0 : alpha);
}
