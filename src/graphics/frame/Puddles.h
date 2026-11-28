#pragma once
#include "core/common.h"

// Мокрость луж deferred-рендера: тянется к мокрости дороги, которую ведёт погода
// (TaskWeatherAndTime::mRainIntensity - сила дождя со сдвигом назад по циклу
// погоды, от неё же вес отражения мокрой дороги), растёт за kFillSeconds и
// высыхает за [REFLECTIONS] puddledry секунд игрового времени. Сила дождя сейчас
// (облачность выше порога дождя) - для ряби. Состояние живёт только в рендере, в
// сохранения не попадает; скачок времени (загрузка, рестарт) ставит мокрость сразу
class Puddles {
public:
    // Раз в кадр главного вида
    void Update();
    // 0..1: доля [REFLECTIONS] puddleamount, которую занимают лужи
    float GetWetness() const { return mWetness; }
    // 0..1: сила ряби от капель
    float GetRain() const { return mRain; }

private:
    float mWetness {};
    float mRain {};
    double mLastTime {};
    bool mHasTime {};
};

extern Puddles gPuddles;
