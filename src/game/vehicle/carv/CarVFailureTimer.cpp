#include "game/vehicle/carv/CarVFailureTimer.h"

#include "core/GameClock.h"
#include "core/KingRand.h"
#include "game/vehicle/carv/CarVBase.h"

#include <cmath>
#include <cstdlib>

// 0x4EB167 - нормальное распределение по Бокс-Мюллеру вокруг mean с разбросом sigma. u1/u2 округляются до float,
// аргумент sqrt и произведение sqrt*sigma - double. При rand() == 0 log(0) = -inf и nextTime = +inf: таймер больше
// никогда не сработает
static double GaussianRandom(float mean, float sigma) {
    float u1 = (float)((double)KingRand() / 32768.0f); // делитель - float-константа
    float u2 = (float)((double)KingRand() / 32768.0f);
    double m = mean;
    double s = sigma;
    double t = std::log((double)u1) * -2.0;
    double a = std::sqrt(t) * s;
    double c = std::cos((double)u2 * 6.2831852); // десятичный литерал, не 2*PI
    return c * a + m;
}

// 0x4EB300
CarVFailureTimer::CarVFailureTimer(ListItem** head, float period, CarVBase* owner, int kind)
    // Регистрация в хвост списка
    : SelfListItem(head, 1) {
    mPeriod = period;
    mOwner  = owner;
    mKind   = kind;
    Reschedule();
}

// 0x4EB380. half и гауссова величина считаются в double, до float округляются только mLastTime, sigma и mNextTime
void CarVFailureTimer::Reschedule() {
    mLastTime    = (float)GetGameTickCount();
    float period = mPeriod;
    float sigma  = (float)((double)period * 0.3); // sigma - float-аргумент
    double gauss = GaussianRandom(period, sigma);
    double half  = (double)mPeriod * 0.5;
    if (!(gauss >= half)) {            // NaN уходит в отражение
        gauss = (half - gauss) + half; // порядок важен, не 2*half - gauss
    }
    mNextTime = (float)(gauss + (double)mLastTime);
}

// 0x4EB3E0
void CarVFailureTimer::Tick(float now) {
    if (!(now >= mNextTime)) { // NaN тоже выходит
        return;
    }
    if (mFired) {
        return;
    }
    if (mOwner) {
        int r = mOwner->TriggerRandomFailure(mKind);
        if (r) {
            Reschedule();
            if (r == 1) {
                mOwner->mBreakdownEvent = r;
            }
            return;
        }
    }
    mFired = 1;
}
