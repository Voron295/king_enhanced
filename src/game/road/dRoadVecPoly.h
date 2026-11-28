#pragma once
#include "core/common.h"
#include "math/dVector3.h"

// Векторный полином: dVector3-коэффициенты по убыванию степени. Позиция и
// производная dRoadCurve.
struct dRoadVecPoly {
    dVector3 mCoeffs[24];
    int32 mCount;

    // 0x48F6C0 - сумма полиномов с выравниванием по младшей степени (хвосту):
    // старшие коэффициенты более длинного копируются как есть; пустой операнд
    // -> результат = копия другого.
    dRoadVecPoly Add(const dRoadVecPoly* rhs) const;
    // 0x48F400 - покомпонентная свёртка (произведение полиномов отдельно по
    // x/y/z): out[n] = sum lhs[n-k]*rhs[k], счётчик lhs+rhs-1; пустой операнд
    // -> пустой результат. Результат строится в локальном буфере -
    // самоалиасинг rhs == this легален.
    dRoadVecPoly MulPerComponent(const dRoadVecPoly* rhs) const;
    // 0x48F300 - производная: out[i] = mCoeffs[i] * (mCount - 1 - i)
    // покомпонентно, счётчик -1.
    dRoadVecPoly Derivative() const;
    // 0x48F0F0 - значение Горнером в *t. mCoeffs[0] копируется в аккумулятор
    // без проверки mCount.
    dVector3 Eval(const double* t) const;
    // 0x48F1A0 - композиция this(subst(t)) Горнером по субституции: Q = c0;
    // Q = Q*subst + c_i. Аккумулятор стартует с mCoeffs[0] безусловно, пустой
    // this недостижим.
    dRoadVecPoly Compose(const dRoadVecPoly* subst) const;
    // 0x490230 - push_back коэффициента без проверки ёмкости. Возврат this.
    dRoadVecPoly* AppendVec(const dVector3* v);
    // 0x48F090 - переинициализация this линейным полиномом delta*t + base:
    // mCoeffs = {delta, base}, mCount = 2. Возврат this.
    dRoadVecPoly* InitLinear(const dVector3& delta, const dVector3& base);
    // 0x48F5C0 - покомпонентное умножение полинома на константный вектор:
    // out[i] = {c.x*p.x, c.y*p.y, p.z*c.z}.
    dRoadVecPoly MulByPoint(const dVector3* p) const;
    // 0x4907A0 - покомпонентное деление полинома на вектор через обратные:
    // 1/d.x|y|z считаются один раз, далее умножение.
    dRoadVecPoly DivByVec(const dVector3* d) const;
};
