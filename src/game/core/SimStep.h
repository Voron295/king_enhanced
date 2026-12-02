#pragma once
#include "core/common.h"

// Часы фиксированного шага расчёта: время кадров копится и раздаётся проходами
// планировщика по одному шагу; остаток - доля шага, на которую отрисовка
// отстаёт от последнего прохода
class SimStep {
public:
    // Пределы кадра - в SimulationTuning (maxCatchUp, stallLimit, passTolerance). За кадр
    // догоняется не больше maxCatchUp: при долгих кадрах игра замедляется, а не догоняет время
    // лавиной проходов. Число проходов считается от шага, поэтому при любой частоте шага игра
    // не идёт медленнее, пока кадр короче этого времени
    void Reset() { mAccumulator = 0.0; }
    // Начало кадра: elapsed - секунды с прошлого кадра без пауз; возврат - число проходов
    int32 BeginFrame(double elapsed, double step);
    // Проходы, которые кадр не выполнил, возвращаются в долг
    void Defer(int32 passes) { mAccumulator += passes * mStep; }
    // Доля шага после последнего прохода, 0..1
    double GetAlpha() const;
    double GetStep() const { return mStep; }

private:
    double mAccumulator {};
    double mStep {1.0 / 60.0};
};
