#pragma once
#include "core/common.h"

// Скалярный полином кривой: коэффициенты по убыванию степени (Горнер
// начинает с mCoeffs[0]), значимых - mCount. По сути fixed-capacity vector
// (Append/Erase - его push_back/erase).
struct dRoadCurvePoly {
    double mCoeffs[24];
    int32 mCount;

    // 0x48ED90 - производная: out[i] = (mCount-1-i) * mCoeffs[i], счётчик на 1
    // меньше (константа -> пустой полином).
    dRoadCurvePoly Derivative() const;
    // 0x48EFF0 - push_back коэффициента.
    void Append(const double& val);
    // 0x48F030 - vector::erase [first, last): сдвиг хвоста
    // вниз + mCount -= (last-first). Возврат first. В кластере используется
    // только как clear (BuildDistancePoly).
    double* Erase(double* first, double* last);
    // 0x490520 - результат = this * (*factor).
    dRoadCurvePoly Scale(const double* factor) const;
    // 0x4905B0 - сумма полиномов с выравниванием по младшей степени: старшие
    // коэффициенты более длинного копируются как есть; пустой операнд ->
    // результат = копия другого.
    dRoadCurvePoly Add(const dRoadCurvePoly* rhs) const;
    // 0x48EEE0 - произведение полиномов (свёртка):
    // out[n] = sum this[n-k]*rhs[k], счётчик this+rhs-1; пустой операнд ->
    // пустой результат.
    dRoadCurvePoly Mul(const dRoadCurvePoly* rhs) const;
    // 0x48EE30 - аналитическая первообразная: out[i] =
    // mCoeffs[i] / (mCount - i), свободный член 0.0, счётчик +1.
    dRoadCurvePoly Antiderivative() const;
};
