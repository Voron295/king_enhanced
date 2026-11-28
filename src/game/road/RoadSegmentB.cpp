#include "game/road/RoadSegmentB.h"

#include "game/road/RoadSegmentBInternal.h"

#include <cmath>
#include <cstring>

int RoadCurveStepT(double* t, double dir) {
    if (dir > 0.0) {     // NaN и <=0 - в ветку "назад"
        if (*t >= 1.0) { // NaN t делает шаг
            return 1;
        }
        double tNew = dir + *t;
        *t          = tNew;
        if (tNew >= 1.0) { // NaN не клампится
            *t = 1.0;
        }
        return 0;
    }
    if (!(*t > 0.0)) { // <= 0 или NaN t
        return 1;
    }
    double tNew = dir + *t;
    *t          = tNew;
    if (!(tNew > 0.0)) { // <= 0 или NaN -> кламп 0.0
        *t = 0.0;
    }
    return 0;
}

// Математика билдера кривой + реверс

void RoadComputeSpeedSquaredPoly(dRoadCurvePoly* out,
    const dRoadVecPoly* pos) {
    dRoadVecPoly deriv = pos->Derivative();
    // Самоалиасинг rhs == this: MulPerComponent считает в свой локал.
    dRoadVecPoly sq = deriv.MulPerComponent(&deriv);
    // clear
    out->mCount = 0;
    for (int32 i = 0; i < sq.mCount; ++i) {
        double c = (sq.mCoeffs[i].z + sq.mCoeffs[i].x) + sq.mCoeffs[i].y;
        out->Append(c);
    }
}

void RoadPolyInterpolateSqrt(dRoadCurvePoly* out, double a, double b, int32 n, const dRoadCurvePoly* poly) {
    double nodes[128];
    if (n >= 0) {
        double nPlus1 = (double)n + 1.0;
        double denom  = nPlus1 + nPlus1;
        double range  = b - a;
        double mid    = a + b;
        for (int32 i = 0; i <= n; ++i) {
            double num = (double)i + (double)i + 1.0;
            nodes[i]   = (cos(num * 3.141592653589793 / denom) * range + mid) * 0.5;
        }
    }
    dRoadCurvePoly accum;
    accum.mCount = 0;
    for (int32 i = 0; i <= n; ++i) {
        double w = sqrt(RoadPolyEval(*poly, nodes[i]));
        dRoadCurvePoly basis;
        basis.mCoeffs[0] = 1.0;
        basis.mCount     = 1;
        for (int32 j = 0; j <= n; ++j) {
            if (j == i) {
                continue;
            }
            w = w / (nodes[i] - nodes[j]);
            dRoadCurvePoly lin; // (t - x_j) по убыванию степени
            lin.mCoeffs[0] = 1.0;
            lin.mCount     = 1;
            double negNode = -nodes[j];
            lin.Append(negNode);
            dRoadCurvePoly mul = basis.Mul(&lin);
            basis              = mul;
        }
        dRoadCurvePoly scaled = basis.Scale(&w);
        basis                 = scaled;
        dRoadCurvePoly sum    = accum.Add(&basis);
        accum                 = sum;
    }
    *out = accum;
}

// Инициализация AABB по двум первым точкам (свап покомпонентный, NaN свапает),
// merge с индекса 2: min - NaN пишет, max - NaN не расширяет.
void RoadComputeBoundingSphere(dRoadSphere* out,
    const std::vector<dVector3>* pts) {
    const dVector3* p = pts->data();
    int32 count       = (int32)pts->size();
    // min = p[0], max = p[1] со свапом покомпонентно (p[1] читается
    // безусловно - меньше двух точек вызыватели не дают).
    dVector3 mn = p[0];
    dVector3 mx = p[1];
    if (!(p[1].x >= p[0].x)) {
        mn.x = p[1].x;
        mx.x = p[0].x;
    }
    if (!(p[1].y >= p[0].y)) {
        mn.y = p[1].y;
        mx.y = p[0].y;
    }
    if (!(p[1].z >= p[0].z)) {
        mn.z = p[1].z;
        mx.z = p[0].z;
    }
    for (uint32 i = 2; i < (uint32)count; ++i) {
        if (!(p[i].x >= mn.x)) {
            mn.x = p[i].x;
        }
        if (!(p[i].y >= mn.y)) {
            mn.y = p[i].y;
        }
        if (!(p[i].z >= mn.z)) {
            mn.z = p[i].z;
        }
        if (p[i].x > mx.x) {
            mx.x = p[i].x;
        }
        if (p[i].y > mx.y) {
            mx.y = p[i].y;
        }
        if (p[i].z > mx.z) {
            mx.z = p[i].z;
        }
    }
    out->mCenter.x = (mx.x + mn.x) * 0.5;
    out->mCenter.y = (mx.y + mn.y) * 0.5;
    out->mCenter.z = (mx.z + mn.z) * 0.5;
    double radius  = 0.0;
    for (int32 i = 0; i < count; ++i) {
        double dist = Distance(out->mCenter, p[i]);
        if (!(radius >= dist)) { // NaN улучшает
            radius = dist;
        }
    }
    out->mRadius = radius;
}

void dRoadCurveSwap(dRoadCurve* a, dRoadCurve* b) {
    dRoadCurve tmp;
    memcpy(&tmp, a, sizeof(dRoadCurve));
    a->mPos         = b->mPos;
    a->mCenter      = b->mCenter;
    a->mRadius      = b->mRadius;
    a->mDeriv       = b->mDeriv;
    a->mSpeedSqPoly = b->mSpeedSqPoly;
    a->mArcLenPoly  = b->mArcLenPoly;
    b->mPos         = tmp.mPos;
    b->mCenter      = tmp.mCenter;
    b->mRadius      = tmp.mRadius;
    b->mDeriv       = tmp.mDeriv;
    b->mSpeedSqPoly = tmp.mSpeedSqPoly;
    b->mArcLenPoly  = tmp.mArcLenPoly;
}

// vtable

dVector3 dRoadSegmentB::GetPointAt(double t, int id) {
    const dRoadCurve& c = mCurves[id];
    // Горнер покомпонентно
    double x = c.mPos.mCoeffs[0].x;
    double y = c.mPos.mCoeffs[0].y;
    double z = c.mPos.mCoeffs[0].z;
    for (uint32 k = 1; k < (uint32)c.mPos.mCount; ++k) {
        x = x * t + c.mPos.mCoeffs[k].x;
        y = y * t + c.mPos.mCoeffs[k].y;
        z = z * t + c.mPos.mCoeffs[k].z;
    }
    dVector3 out;
    out.x = x;
    out.y = y;
    out.z = z;
    return out;
}

dVector3 dRoadSegmentB::GetTangentAt(double t, int id) {
    const dRoadCurve& c = mCurves[id];
    double x            = c.mDeriv.mCoeffs[0].x;
    double y            = c.mDeriv.mCoeffs[0].y;
    double z            = c.mDeriv.mCoeffs[0].z;
    for (uint32 k = 1; k < (uint32)c.mDeriv.mCount; ++k) {
        x = x * t + c.mDeriv.mCoeffs[k].x;
        y = y * t + c.mDeriv.mCoeffs[k].y;
        z = z * t + c.mDeriv.mCoeffs[k].z;
    }
    dVector3 out;
    out.x = x;
    out.y = y;
    out.z = z;
    return out;
}

int dRoadSegmentB::FindNearestInRange(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId, double tLo, int vecLo, double tHi, int vecHi) {
    int result = 0;
    if (vecHi < vecLo) {
        return FindNearestInRange(v, ioMinDist, outT, outVectorId, tHi, vecHi, tLo, vecLo);
    }
    if (vecHi == vecLo) {
        if (!(tHi >= tLo)) { // NaN тоже рекурсит
            return FindNearestInRange(v, ioMinDist, outT, outVectorId, tHi, vecHi, tLo, vecLo);
        }
        if (mCurves[vecLo].FindNearestInRange(v, ioMinDist, outT, tLo, tHi)) {
            result       = 1;
            *outVectorId = vecLo;
        }
        return result;
    }
    if (mCurves[vecLo].FindNearestInRange(v, ioMinDist, outT, tLo, 1.0)) {
        result       = 1;
        *outVectorId = vecLo;
    }
    for (int32 i = vecLo + 1; i < vecHi; ++i) {
        if (mCurves[i].FindNearest(v, ioMinDist, outT)) {
            result       = 1;
            *outVectorId = i;
        }
    }
    if (mCurves[vecHi].FindNearestInRange(v, ioMinDist, outT, 0.0, tHi)) {
        result       = 1;
        *outVectorId = vecHi;
    }
    return result;
}

int dRoadSegmentB::FindNearest(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId) {
    int result = 0;
    if (VectorCount() == 0) {
        return 0;
    }
    int32 i = 0;
    do {
        if (mCurves[i].FindNearest(v, ioMinDist, outT)) {
            result       = 1;
            *outVectorId = i;
        }
        ++i;
    } while ((uint32)i < (uint32)VectorCount());
    return result;
}

int dRoadSegmentB::GetNearestVector(double* t, double* offset, double* step, int* vectorId) {
    int result = 0;
    if (*offset > 0.0) { // NaN - в ветку "назад"
        if ((uint32)*vectorId >= (uint32)VectorCount()) {
            return 0;
        }
        for (;;) {
            result = mCurves[*vectorId].AdvanceT(t, offset, step);
            if (!result) {
                return result;
            }
            if ((uint32)*vectorId >= (uint32)(VectorCount() - 1)) {
                return result;
            }
            ++*vectorId;
            *t = 0.0;
            if ((uint32)*vectorId >= (uint32)VectorCount()) {
                return result;
            }
        }
    }
    if (*offset >= 0.0) { // ровно 0.0 (NaN проходит в ветку "назад")
        return 0;
    }
    if (*vectorId < 0) {
        return 0;
    }
    for (;;) {
        result = mCurves[*vectorId].AdvanceT(t, offset, step);
        if (!result) {
            return result;
        }
        if (*vectorId == 0) {
            return result;
        }
        --*vectorId;
        *t = 1.0;
        if (*vectorId < 0) {
            return result;
        }
    }
}

// Шаг чисто параметрический: кривая не читается.
int dRoadSegmentB::StepVector(double* t, double dir, int* vectorId) {
    int result = 0;
    if (dir > 0.0) { // NaN - в ветку "назад"
        if ((uint32)*vectorId >= (uint32)VectorCount()) {
            return 0;
        }
        for (;;) {
            result = RoadCurveStepT(t, dir);
            if (!result) {
                return result;
            }
            if ((uint32)*vectorId >= (uint32)(VectorCount() - 1)) {
                return result;
            }
            ++*vectorId;
            *t = 0.0;
            if ((uint32)*vectorId >= (uint32)VectorCount()) {
                return result;
            }
        }
    }
    if (dir >= 0.0) { // ровно 0.0 (NaN проходит в ветку "назад")
        return 0;
    }
    if (*vectorId < 0) {
        return 0;
    }
    for (;;) {
        result = RoadCurveStepT(t, dir);
        if (!result) {
            return result;
        }
        if (*vectorId == 0) {
            return result;
        }
        --*vectorId;
        *t = 1.0;
        if (*vectorId < 0) {
            return result;
        }
    }
}

int dRoadSegmentB::VectorCount() {
    return (int)mCurves.size();
}

void dRoadSegmentB::Reverse() {
    int32 flags = mFlags;
    int32 bit4  = flags & kFlagOneWayForward;
    int32 bit8  = flags & kFlagOneWayBackward;
    mFlags      = flags & ~kFlagOneWayMask;
    if (bit4) {
        mFlags |= kFlagOneWayBackward;
    }
    if (bit8) {
        mFlags |= kFlagOneWayForward;
    }
    // Разворот вектора кривых встречной петлёй (средняя кривая свапается сама
    // с собой).
    dRoadCurve* lo = mCurves.data();
    dRoadCurve* hi = mCurves.data() + mCurves.size();
    while (lo < hi) {
        --hi;
        dRoadCurveSwap(lo, hi);
        ++lo;
    }
    for (uint32 i = 0; i < mCurves.size(); ++i) {
        mCurves[i].Reverse();
    }
}

double dRoadSegmentB::PartialLength(double t0, int i0, double t1, int i1) {
    // Позиция "на конце последней кривой" нормализуется на предыдущую
    // (у A порог был i+1 == числу точек, здесь i == числу кривых).
    if (i0 == (int)mCurves.size()) {
        t0 += 1.0;
        --i0;
    }
    if (i1 == (int)mCurves.size()) {
        t1 += 1.0;
        --i1;
    }
    if (i0 == i1) {
        return mCurves[i0].ArcLength(t0, t1);
    }
    double acc = mCurves[i0].ArcLength(t0, 1.0);
    for (int k = i0 + 1; k < i1; ++k) {
        acc = mCurves[k].FullLength() + acc;
    }
    return mCurves[i1].ArcLength(0.0, t1) + acc;
}

double dRoadSegmentB::TotalLength() {
    double acc = 0.0;
    int count  = (int)mCurves.size();
    for (uint32 i = 0; i < (uint32)count; ++i) {
        acc = mCurves[i].FullLength() + acc;
    }
    return acc;
}
