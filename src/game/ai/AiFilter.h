#pragma once
#include "core/common.h"

// Двухполюсный БИХ-фильтр (резонатор). SetStep(dt) кладёт s-полюс
// dt * (-1.5 +- 0.866i) * 0.7353 и переводит его в z-плоскость; SetPole
// раскрывает знаменатель (1 - P z^-1)(1 - P* z^-1): mFeedback1 = 2*Re(pole),
// mFeedback2 = -|pole|^2, mGain = |1 - pole|^2 - нормировка на единичный отклик
// по постоянному току.
struct AiFilter {
    double mGain {1.0};   // +0x00
    double mFeedback1 {}; // +0x08
    double mFeedback2 {}; // +0x10
    double mStateA {};    // +0x18
    double mStateB {};    // +0x20

    // 0x488500
    AiFilter();
    // 0x488580 - полюс из шага дискретизации.
    void SetStep(double dt);
    // 0x4884B0 - коэффициенты из z-полюса (re, im), состояние не трогает.
    void SetPole(double re, double im);
    // 0x488540 - шаг фильтра: старое A уходит в B, новое A = (A*fb1 + B*fb2) + x*gain.
    double Step(double x);

    // 0x488530
    void Reset() {
        mStateB = 0.0;
        mStateA = 0.0;
    }

    // 0x488570 - засеять оба слота состояния одним значением.
    void SetState(double v) {
        mStateB = v;
        mStateA = v;
    }
};
