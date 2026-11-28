#include "game/road/dRoadVecPoly.h"

dRoadVecPoly dRoadVecPoly::Add(const dRoadVecPoly* rhs) const {
    if (mCount == 0) {
        return *rhs;
    }
    if (rhs->mCount == 0) {
        return *this;
    }
    dRoadVecPoly tmp;
    tmp.mCount = 0;
    int32 diff = rhs->mCount - mCount;
    if (diff >= 0) {
        for (int32 i = 0; i < diff; ++i) {
            tmp.mCoeffs[tmp.mCount] = rhs->mCoeffs[i];
            ++tmp.mCount;
        }
        for (int32 i = diff; i < rhs->mCount; ++i) {
            dVector3& o = tmp.mCoeffs[tmp.mCount];
            o.x         = rhs->mCoeffs[i].x + mCoeffs[i - diff].x;
            o.y         = rhs->mCoeffs[i].y + mCoeffs[i - diff].y;
            o.z         = mCoeffs[i - diff].z + rhs->mCoeffs[i].z;
            ++tmp.mCount;
        }
    } else {
        for (int32 i = 0; i < -diff; ++i) {
            tmp.mCoeffs[tmp.mCount] = mCoeffs[i];
            ++tmp.mCount;
        }
        for (int32 i = -diff; i < mCount; ++i) {
            dVector3& o = tmp.mCoeffs[tmp.mCount];
            o.x         = rhs->mCoeffs[i + diff].x + mCoeffs[i].x;
            o.y         = mCoeffs[i].y + rhs->mCoeffs[i + diff].y;
            o.z         = rhs->mCoeffs[i + diff].z + mCoeffs[i].z;
            ++tmp.mCount;
        }
    }
    return tmp;
}

// Результат строится только в локальном tmp: самоалиасинг rhs == this легален
// (BuildDistancePoly/RoadComputeSpeedSquaredPoly им пользуются).
dRoadVecPoly dRoadVecPoly::MulPerComponent(const dRoadVecPoly* rhs) const {
    dRoadVecPoly tmp;
    tmp.mCount = 0;
    if (mCount != 0 && rhs->mCount != 0) {
        for (uint32 n = 0; n < (uint32)(mCount + rhs->mCount - 1); ++n) {
            double accX  = 0.0;
            double accY  = 0.0;
            double accZ  = 0.0;
            int32 kStart = ((int32)n >= mCount) ? (int32)n - mCount + 1 : 0;
            int32 kEnd   = (rhs->mCount < (int32)n + 1) ? rhs->mCount : (int32)n + 1;
            for (int32 k = kStart; k < kEnd; ++k) {
                accX += mCoeffs[n - k].x * rhs->mCoeffs[k].x;
                accY += mCoeffs[n - k].y * rhs->mCoeffs[k].y;
                accZ += mCoeffs[n - k].z * rhs->mCoeffs[k].z;
            }
            tmp.mCoeffs[tmp.mCount].x = accX;
            tmp.mCoeffs[tmp.mCount].y = accY;
            tmp.mCoeffs[tmp.mCount].z = accZ;
            ++tmp.mCount;
        }
    }
    return tmp;
}

dRoadVecPoly dRoadVecPoly::Derivative() const {
    dRoadVecPoly tmp;
    tmp.mCount = 0;
    // При mCount == 0 беззнаковая граница разогнала бы цикл: пустых кривых
    // загрузчик не строит.
    for (uint32 i = 0; i < (uint32)(mCount - 1); ++i) {
        double f         = (double)(mCount - (int32)i - 1);
        tmp.mCoeffs[i].x = mCoeffs[i].x * f;
        tmp.mCoeffs[i].y = mCoeffs[i].y * f;
        tmp.mCoeffs[i].z = mCoeffs[i].z * f;
        ++tmp.mCount;
    }
    return tmp;
}

dVector3 dRoadVecPoly::Eval(const double* t) const {
    double x = mCoeffs[0].x;
    double y = mCoeffs[0].y;
    double z = mCoeffs[0].z;
    for (uint32 k = 1; k < (uint32)mCount; ++k) {
        x = x * *t + mCoeffs[k].x;
        y = y * *t + mCoeffs[k].y;
        z = z * *t + mCoeffs[k].z;
    }
    dVector3 out;
    out.x = x;
    out.y = y;
    out.z = z;
    return out;
}

dRoadVecPoly dRoadVecPoly::Compose(const dRoadVecPoly* subst) const {
    dRoadVecPoly acc;
    acc.mCoeffs[0] = mCoeffs[0]; // безусловно
    acc.mCount     = 1;
    for (uint32 i = 1; i < (uint32)mCount; ++i) {
        dRoadVecPoly coefPoly;
        coefPoly.mCoeffs[0] = mCoeffs[i];
        coefPoly.mCount     = 1;
        dRoadVecPoly mul    = acc.MulPerComponent(subst);
        acc                 = mul.Add(&coefPoly);
    }
    return acc;
}

dRoadVecPoly* dRoadVecPoly::AppendVec(const dVector3* v) {
    mCoeffs[mCount] = *v;
    ++mCount;
    return this;
}

dRoadVecPoly* dRoadVecPoly::InitLinear(const dVector3& delta,
    const dVector3& base) {
    mCount     = 0;
    mCoeffs[0] = delta;
    ++mCount;
    mCoeffs[1] = base;
    ++mCount;
    return this;
}

dRoadVecPoly dRoadVecPoly::MulByPoint(const dVector3* p) const {
    dRoadVecPoly tmp;
    tmp.mCount = 0;
    for (uint32 i = 0; i < (uint32)mCount; ++i) {
        tmp.mCoeffs[i].x = mCoeffs[i].x * p->x;
        tmp.mCoeffs[i].y = mCoeffs[i].y * p->y;
        tmp.mCoeffs[i].z = p->z * mCoeffs[i].z;
        ++tmp.mCount;
    }
    return tmp;
}

dRoadVecPoly dRoadVecPoly::DivByVec(const dVector3* d) const {
    double rx = 1.0 / d->x;
    double ry = 1.0 / d->y;
    double rz = 1.0 / d->z;
    dRoadVecPoly tmp;
    tmp.mCount = 0;
    for (uint32 i = 0; i < (uint32)mCount; ++i) {
        tmp.mCoeffs[i].x = mCoeffs[i].x * rx;
        tmp.mCoeffs[i].y = mCoeffs[i].y * ry;
        tmp.mCoeffs[i].z = mCoeffs[i].z * rz;
        ++tmp.mCount;
    }
    return tmp;
}
