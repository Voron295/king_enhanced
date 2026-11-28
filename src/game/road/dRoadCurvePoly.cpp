#include "game/road/dRoadCurvePoly.h"

// Полиномиальная алгебра (ближайшая точка)

void dRoadCurvePoly::Append(const double& val) {
    mCoeffs[mCount] = val;
    ++mCount;
}

double* dRoadCurvePoly::Erase(double* first, double* last) {
    int32 tail = (int32)((mCoeffs + mCount) - last);
    for (int32 k = 0; k < tail; ++k) {
        first[k] = last[k];
    }
    mCount -= (int32)(last - first);
    return first;
}

dRoadCurvePoly dRoadCurvePoly::Derivative() const {
    dRoadCurvePoly tmp;
    tmp.mCount = 0;
    // При mCount == 0 беззнаковая граница цикла вышла бы за буфер: полином
    // расстояния всегда непуст.
    for (uint32 i = 0; i < (uint32)(mCount - 1); ++i) {
        tmp.mCoeffs[i] = (double)(mCount - 1 - (int32)i) * mCoeffs[i];
        ++tmp.mCount;
    }
    return tmp;
}

dRoadCurvePoly dRoadCurvePoly::Scale(const double* factor) const {
    dRoadCurvePoly tmp;
    tmp.mCount = 0;
    for (uint32 i = 0; i < (uint32)mCount; ++i) {
        tmp.mCoeffs[i] = *factor * mCoeffs[i];
        ++tmp.mCount;
    }
    return tmp;
}

// Порядок операндов сумм: this первым.
dRoadCurvePoly dRoadCurvePoly::Add(const dRoadCurvePoly* rhs) const {
    if (mCount == 0) {
        return *rhs;
    }
    if (rhs->mCount == 0) {
        return *this;
    }
    dRoadCurvePoly tmp;
    tmp.mCount = 0;
    int32 diff = rhs->mCount - mCount;
    if (diff < 0) {
        for (int32 i = 0; i < -diff; ++i) {
            tmp.mCoeffs[tmp.mCount] = mCoeffs[i];
            ++tmp.mCount;
        }
        for (int32 i = -diff; i < mCount; ++i) {
            tmp.mCoeffs[tmp.mCount] = mCoeffs[i] + rhs->mCoeffs[i + diff];
            ++tmp.mCount;
        }
    } else {
        for (int32 i = 0; i < diff; ++i) {
            tmp.mCoeffs[tmp.mCount] = rhs->mCoeffs[i];
            ++tmp.mCount;
        }
        for (int32 i = diff; i < rhs->mCount; ++i) {
            tmp.mCoeffs[tmp.mCount] = mCoeffs[i - diff] + rhs->mCoeffs[i];
            ++tmp.mCount;
        }
    }
    return tmp;
}

dRoadCurvePoly dRoadCurvePoly::Mul(const dRoadCurvePoly* rhs) const {
    dRoadCurvePoly tmp;
    tmp.mCount = 0;
    if (mCount != 0 && rhs->mCount != 0) {
        for (uint32 n = 0; n < (uint32)(mCount + rhs->mCount - 1); ++n) {
            double acc   = 0.0;
            int32 kStart = ((int32)n >= mCount) ? (int32)n - mCount + 1 : 0;
            int32 kEnd   = (rhs->mCount < (int32)n + 1) ? rhs->mCount : (int32)n + 1;
            for (int32 k = kStart; k < kEnd; ++k) {
                acc += mCoeffs[n - k] * rhs->mCoeffs[k];
            }
            tmp.mCoeffs[tmp.mCount] = acc;
            ++tmp.mCount;
        }
    }
    return tmp;
}

dRoadCurvePoly dRoadCurvePoly::Antiderivative() const {
    dRoadCurvePoly tmp;
    for (uint32 i = 0; i < (uint32)mCount; ++i) {
        tmp.mCoeffs[i] = mCoeffs[i] / (double)(mCount - (int32)i);
    }
    tmp.mCoeffs[mCount] = 0.0; // свободный член (константа интегрирования)
    tmp.mCount          = mCount + 1;
    return tmp;
}
