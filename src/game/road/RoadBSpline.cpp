#include "game/road/RoadBSpline.h"

dRoadBSpline RoadBSplineFromPoints(const dVector3* points) {
    dRoadBSpline out;
    out.mOrder            = 3;
    const double knots[8] = {0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0};
    out.mKnots.assign(knots, knots + 8);
    out.mCtrl.assign(points, points + 4);
    return out;
}

std::vector<dRoadVecPoly>* dRoadBSpline::BuildCurveRecords(
    std::vector<dRoadVecPoly>* out) {
    RoadBSplineSpansToRecords(out, mKnots.data(), mCtrl.data(), (int32)mKnots.size(), mOrder);
    return out;
}

dRoadVecPoly RoadBSplineBasis(const double* knots, int32 idx, int32 k, int32 span) {
    if (k == 1) {
        dRoadVecPoly leaf;
        leaf.mCount = 0;
        if (idx == span) {
            dVector3 one;
            one.x = 1.0;
            one.y = 1.0;
            one.z = 1.0;
            leaf.AppendVec(&one);
        }
        return leaf;
    }
    dRoadVecPoly left  = RoadBSplineBasis(knots, idx, k - 1, span);
    dRoadVecPoly right = RoadBSplineBasis(knots, idx + 1, k - 1, span);
    // Правое слагаемое: (u[idx+k] - t) / (u[idx+k] - u[idx+1]) * right.
    // При пустом right остаётся пустым (count 0): Add смотрит только на счётчик.
    dRoadVecPoly rightTerm;
    rightTerm.mCount = 0;
    if (right.mCount != 0) {
        double db = knots[idx + k] - knots[idx + 1];
        dVector3 denomB;
        denomB.x = db;
        denomB.y = db;
        denomB.z = db;
        dVector3 baseB;
        baseB.x = knots[idx + k];
        baseB.y = knots[idx + k];
        baseB.z = knots[idx + k];
        dVector3 deltaB;
        deltaB.x = -1.0;
        deltaB.y = -1.0;
        deltaB.z = -1.0;
        dRoadVecPoly lin;
        lin.InitLinear(deltaB, baseB); // u[idx+k] - t
        dRoadVecPoly scaled = lin.DivByVec(&denomB);
        rightTerm           = scaled.MulPerComponent(&right);
    }
    if (left.mCount != 0) {
        // Левое слагаемое: (t - u[idx]) / (u[idx+k-1] - u[idx]) * left.
        double da = knots[idx + k - 1] - knots[idx];
        dVector3 denomA;
        denomA.x = da;
        denomA.y = da;
        denomA.z = da;
        dVector3 baseA;
        baseA.x = -knots[idx];
        baseA.y = -knots[idx];
        baseA.z = -knots[idx];
        dVector3 deltaA;
        deltaA.x = 1.0;
        deltaA.y = 1.0;
        deltaA.z = 1.0;
        dRoadVecPoly lin;
        lin.InitLinear(deltaA, baseA); // t - u[idx]
        dRoadVecPoly scaled   = lin.DivByVec(&denomA);
        dRoadVecPoly leftTerm = scaled.MulPerComponent(&left);
        return leftTerm.Add(&rightTerm);
    }
    dRoadVecPoly empty;
    empty.mCount = 0;
    return empty.Add(&rightTerm);
}

std::vector<dRoadVecPoly>* RoadBSplineSpansToRecords(
    std::vector<dRoadVecPoly>* out, const double* knots, const dVector3* ctrl, int32 knotCount, int32 order) {
    // Локальное накопление записей; в out уходит буфер точной ёмкости.
    std::vector<dRoadVecPoly> records;
    int32 numCtrl = knotCount - order - 1;
    for (int32 i = order; i < knotCount - order - 1; ++i) {
        // Спан обрабатывается только при упорядоченном неравенстве узлов (равные и
        // NaN-узлы пропускают).
        if (!(knots[i] < knots[i + 1]) && !(knots[i] > knots[i + 1])) {
            continue;
        }
        dRoadVecPoly acc;
        acc.mCount = 0;
        for (int32 j = 0; j < order + 1; ++j) {
            int32 idx          = j - order + i;
            dVector3 p         = ctrl[(idx + numCtrl) % numCtrl];
            dRoadVecPoly basis = RoadBSplineBasis(knots, idx, order + 1, i);
            dRoadVecPoly term  = basis.MulByPoint(&p);
            dRoadVecPoly sum   = acc.Add(&term);
            acc                = sum;
        }
        // Композиция с u = (u[i+1]-u[i])*t + u[i]: ремап спана в t in [0,1].
        double base = knots[i];
        dVector3 baseVec;
        baseVec.x    = base;
        baseVec.y    = base;
        baseVec.z    = base;
        double delta = knots[i + 1] - knots[i];
        dVector3 deltaVec;
        deltaVec.x = delta;
        deltaVec.y = delta;
        deltaVec.z = delta;
        dRoadVecPoly subst;
        subst.InitLinear(deltaVec, baseVec);
        dRoadVecPoly composed = acc.Compose(&subst);
        acc                   = composed;
        records.push_back(acc);
    }
    *out = records;
    return out;
}
