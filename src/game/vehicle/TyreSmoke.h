#pragma once
#include "core/common.h"

class CarVBase;

// Дым из-под шин по скорости проскальзывания колеса (EffectsUserSettings::tyreSmoke): занос,
// буксование, блокировка. Состояние - выдержка и накопитель клубов по колёсам
class TyreSmoke {
public:
    static bool IsOn();
    // Клубы за кадр частиц машины car; у не нарисованной машины (drawn = false) дым не идёт и
    // выдержка скольжения сбрасывается
    void Emit(const CarVBase& car, bool drawn);

private:
    struct WheelState {
        double mSlipFrom {-1.0};
        double mSlipSeen {-1.0};
        double mLastTime {-1.0};
        float mPending {};
    };
    WheelState mWheels[8];
};
