#include "game/ai/AiFilter.h"

namespace {
// 0.866 набран в исходнике руками: от sqrt(3)/2 отличается на 2.5e-05.
const double kAiFilterPoleRe = -1.5;               // 0x64BEA0
const double kAiFilterPoleIm = 0.866;              // 0x64BE98
const double kAiFilterWarp   = 0.7353265585246408; // 0x64BE90
const double kAiFilterOne    = 1.0;                // 0x64B670
} // namespace

// 0x488500
AiFilter::AiFilter() = default;

// 0x4884B0 - коэффициенты из z-полюса.
void AiFilter::SetPole(double re, double im) {
    const double twoRe = re + re;
    mFeedback1         = twoRe;

    const double negNormSq = re * -re - im * im;
    mFeedback2             = negNormSq;

    mGain = (kAiFilterOne - twoRe) - negNormSq;
}

// 0x488580 - полюс из шага дискретизации dt билинейным преобразованием
// (1+s)/(1-s). Числители выписаны отдельными произведениями: от порядка
// округлений зависит результат.
void AiFilter::SetStep(double dt) {
    const double u = (dt * kAiFilterPoleRe) * kAiFilterWarp;
    const double v = (dt * kAiFilterPoleIm) * kAiFilterWarp;

    const double den = v * v + (kAiFilterOne - u) * (kAiFilterOne - u);

    const double numRe = v * -v + (kAiFilterOne + u) * (kAiFilterOne - u);
    const double numIm = (kAiFilterOne - u) * v - -v * (kAiFilterOne + u);

    SetPole(numRe / den, numIm / den);
}

double AiFilter::Step(double x) {
    const double a = mStateA;
    const double b = mStateB;
    mStateB        = a;
    const double y = (a * mFeedback1 + b * mFeedback2) + x * mGain;
    mStateA        = y;
    return y;
}
