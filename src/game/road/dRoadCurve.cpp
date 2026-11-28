#include "game/road/dRoadCurve.h"

#include "game/road/RoadSegmentB.h" // алгебра билдера и bounding-сфера
#include "game/road/RoadSegmentBInternal.h"

#include <cmath>
#include <vector>

// Пер-кривые хелперы

double dRoadCurve::ArcLengthSigned(double t0, double t1) {
    // P(t1) считается первым, затем P(t0).
    double p1 = mArcLenPoly.mCoeffs[0];
    for (uint32 k = 1; k < (uint32)mArcLenPoly.mCount; ++k) {
        p1 = p1 * t1 + mArcLenPoly.mCoeffs[k];
    }
    double p0 = mArcLenPoly.mCoeffs[0];
    for (uint32 k = 1; k < (uint32)mArcLenPoly.mCount; ++k) {
        p0 = p0 * t0 + mArcLenPoly.mCoeffs[k];
    }
    return p1 - p0;
}

double dRoadCurve::ArcLength(double t0, double t1) {
    return fabs(ArcLengthSigned(t0, t1));
}

double dRoadCurve::FullLength() {
    return ArcLength(0.0, 1.0);
}

int dRoadCurve::AdvanceT(double* t, double* offset, double* step) {
    double t0 = *t;
    if (*offset > 0.0) {        // NaN и <=0 - в ветку "назад"
        double rem = ArcLengthSigned(t0, 1.0);
        if (!(rem > *offset)) { // дуги до конца не хватает (NaN rem - тоже сюда)
            *t          = 1.0;
            double left = *offset - rem;
            *offset     = left;
            if (!(left >= 0.0)) { // отрицательный остаток/NaN -> 0
                *offset = 0.0;
            }
            return 1;
        }
    } else if (!(*offset >= 0.0)) {            // < 0 или NaN; ровно 0.0 - сразу в подгонку
        double rem = ArcLengthSigned(t0, 0.0); // отрицательная дуга до начала
        if (rem >= *offset) {                  // начало кривой ближе |offset| (NaN rem - в подгонку)
            *t          = 0.0;
            double left = *offset - rem;
            *offset     = left;
            if (left > 0.0) { // положительный остаток -> 0
                *offset = 0.0;
            }
            return 1;
        }
    }
    // Внутри кривой: 6 итераций подгонки параметрического шага под дуговой
    // offset (step = offset / arc(t0, t0+step) * step).
    for (int32 k = 6; k != 0; --k) {
        double arc = ArcLengthSigned(t0, t0 + *step);
        *step      = *offset / arc * *step;
    }
    double tNew = *step + t0;
    *t          = tNew;
    if (tNew > 1.0) {
        *t = 1.0;
    } else if (!(tNew >= 0.0)) { // < 0 или NaN -> 0.0
        *t = 0.0;
    }
    *offset = 0.0;
    return 0;
}

// 0x48E870 - полином квадрата расстояния D(t) = |C(t) - v|^2:
// разность как vec-poly сумма позиции с deg-0 полиномом из -v (Add
// выравнивает по младшей степени - -v уходит в свободный член),
// покомпонентный квадрат свёрткой, затем по каждому коэффициенту скалярная
// сумма компонент (Z + Y) + X.
static void BuildDistancePoly(dRoadCurvePoly* out, const dRoadCurve* curve, const dVector3* v) {
    dVector3 neg;
    neg.z = -v->z;
    neg.y = -v->y;
    neg.x = -v->x;
    dRoadVecPoly negPoly;
    negPoly.mCoeffs[0]    = neg;
    negPoly.mCount        = 1;
    dRoadVecPoly diffPoly = curve->mPos.Add(&negPoly);
    // Самоалиасинг rhs == this: MulPerComponent считает в свой локал.
    dRoadVecPoly sq = diffPoly.MulPerComponent(&diffPoly);
    out->Erase(out->mCoeffs, out->mCoeffs + out->mCount); // clear (вызыватели дают mCount = 0)
    for (int32 i = 0; i < sq.mCount; ++i) {
        double c = (sq.mCoeffs[i].z + sq.mCoeffs[i].y) + sq.mCoeffs[i].x;
        out->Append(c);
    }
}

// 0x48EB00 - поиск минимума D(t) на [t0, t1]: сиды t0/середина/t1 (seedCount =
// 3 у обоих вызывателей), каждый оценивается без проверки диапазона и
// уточняется тремя итерациями Ньютона t -= D'(t)/D''(t); кандидат Ньютона
// принимается только в [t0, t1], но итерации продолжаются и с внешнего t.
// NaN-значение улучшает, NaN t проходит верх диапазона и отсекается низом.
// Возврат 1 = *ioMinDist/*outT обновлялись.
static int RoadPolyNewtonMinimize(const dRoadCurvePoly* poly, double* ioMinDist, double* outT, double t0, double t1, int32 seedCount) {
    dRoadCurvePoly deriv1 = poly->Derivative();  // D'
    dRoadCurvePoly deriv2 = deriv1.Derivative(); // D''
    int result            = 0;
    if (seedCount <= 0) {
        return 0;
    }
    double span    = t1 - t0;
    double seedDiv = (double)(seedCount - 1);
    for (int32 i = 0; i < seedCount; ++i) {
        double t   = (double)i * span / seedDiv + t0;
        double val = RoadPolyEval(*poly, t);
        if (!(val >= *ioMinDist)) {
            *ioMinDist = val;
            result     = 1;
            *outT      = t;
        }
        for (int32 k = 3; k != 0; --k) {
            t           = t - RoadPolyEval(deriv1, t) / RoadPolyEval(deriv2, t);
            double val2 = RoadPolyEval(*poly, t);
            if (!(val2 >= *ioMinDist) && !(t > t1) && t >= t0) {
                *ioMinDist = val2;
                result     = 1;
                *outT      = t;
            }
        }
    }
    return result;
}

int dRoadCurve::FindNearest(const dVector3* v, double* ioMinDist, double* outT) {
    // NaN идёт строить полином. Линейное расстояние сравнивается с mRadius +
    // квадратом *ioMinDist (как у класса A).
    if (Distance(mCenter, *v) > mRadius + *ioMinDist) {
        return 0;
    }
    dRoadCurvePoly dist;
    dist.mCount = 0;
    BuildDistancePoly(&dist, this, v);
    return RoadPolyNewtonMinimize(&dist, ioMinDist, outT, 0.0, 1.0, 3);
}

int dRoadCurve::FindNearestInRange(const dVector3* v, double* ioMinDist, double* outT, double tLo, double tHi) {
    if (Distance(mCenter, *v) > mRadius + *ioMinDist) {
        return 0;
    }
    if (tLo > tHi) { // NaN не рекурсит, идёт в Ньютона
        return FindNearestInRange(v, ioMinDist, outT, tHi, tLo);
    }
    dRoadCurvePoly dist;
    dist.mCount = 0;
    BuildDistancePoly(&dist, this, v);
    return RoadPolyNewtonMinimize(&dist, ioMinDist, outT, tLo, tHi, 3);
}

dRoadCurve* dRoadCurve::Build(const dRoadVecPoly* rec) {
    mPos                = *rec;
    mRadius             = 0.0;
    mDeriv.mCount       = 0;
    mSpeedSqPoly.mCount = 0;
    mArcLenPoly.mCount  = 0;
    mDeriv              = rec->Derivative();
    RoadComputeSpeedSquaredPoly(&mSpeedSqPoly, &mPos);
    dRoadCurvePoly speed;
    RoadPolyInterpolateSqrt(&speed, 0.0, 1.0, 8, &mSpeedSqPoly);
    mArcLenPoly = speed.Antiderivative();
    // Сфера по 100 сэмплам позиции; буфер живёт только внутри вызова.
    std::vector<dVector3> samples;
    for (int32 i = 0; i < 100; ++i) {
        double t    = (double)i * 0.01;
        dVector3 pt = mPos.Eval(&t);
        samples.push_back(pt);
    }
    dRoadSphere sphere;
    RoadComputeBoundingSphere(&sphere, &samples);
    mCenter = sphere.mCenter;
    mRadius = sphere.mRadius;
    return this;
}

void dRoadCurve::Reverse() {
    dRoadVecPoly subst; // линейный (1 - t) по убыванию степени
    subst.mCoeffs[0].x  = -1.0;
    subst.mCoeffs[0].y  = -1.0;
    subst.mCoeffs[0].z  = -1.0;
    subst.mCoeffs[1].x  = 1.0;
    subst.mCoeffs[1].y  = 1.0;
    subst.mCoeffs[1].z  = 1.0;
    subst.mCount        = 2;
    dRoadVecPoly record = mPos.Compose(&subst);
    dRoadCurve tmp;
    tmp.Build(&record);
    mPos         = tmp.mPos;
    mCenter      = tmp.mCenter;
    mRadius      = tmp.mRadius;
    mDeriv       = tmp.mDeriv;
    mSpeedSqPoly = tmp.mSpeedSqPoly;
    mArcLenPoly  = tmp.mArcLenPoly;
}
