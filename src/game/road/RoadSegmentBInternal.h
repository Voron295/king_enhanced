#pragma once
#include "core/common.h"
#include "game/road/dRoadCurvePoly.h"

// Горнер скалярного полинома. mCoeffs[0] читается без проверки mCount.
inline double RoadPolyEval(const dRoadCurvePoly& p, double t) {
    double acc = p.mCoeffs[0];
    for (uint32 k = 1; k < (uint32)p.mCount; ++k) {
        acc = acc * t + p.mCoeffs[k];
    }
    return acc;
}
