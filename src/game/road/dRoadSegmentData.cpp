#include "game/road/dRoadSegmentData.h"

#include "game/road/RoadSegmentB.h" // RoadComputeBoundingSphere

#include <algorithm>
#include <cmath>

// ----------------------------------------------------------------------------
// Математика полилинии сегмента
// ----------------------------------------------------------------------------

static double EdgeLength(const dVector3* pts, int i) {
    return Distance(pts[i + 1], pts[i]);
}

double dRoadSegmentData::TotalLength() {
    int edges  = (int)mVectors.size() - 1;
    double acc = 0.0;
    for (int i = 0; i < edges; ++i) {
        acc += EdgeLength(mVectors.data(), i);
    }
    return acc;
}

double dRoadSegmentData::PartialLength(double t0, int i0, double t1, int i1) {
    int count = (int)mVectors.size(); // число точек (без -1)
    // Позиция на последней точке нормализуется на предыдущее ребро.
    if (i0 + 1 == count) {
        t0 += 1.0;
        --i0;
    }
    if (i1 + 1 == count) {
        t1 += 1.0;
        --i1;
    }
    if (i0 == i1) {
        return EdgeLength(mVectors.data(), i0) * (t1 - t0);
    }
    double acc = EdgeLength(mVectors.data(), i0) * (1.0 - t0);
    for (int k = i0 + 1; k < i1; ++k) {
        acc += EdgeLength(mVectors.data(), k);
    }
    acc += EdgeLength(mVectors.data(), i1) * t1;
    return acc;
}

dRoadSegmentData::dRoadSegmentData(const std::vector<dVector3>& points)
    : mVectors(points) {
    dRoadSphere sphere;
    RoadComputeBoundingSphere(&sphere, &mVectors);
    mCenter = sphere.mCenter;
    mRadius = sphere.mRadius;
}

int dRoadSegmentData::FindNearestInRange(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId, double tLo, int vecLo, double tHi, int vecHi) {
    // Ранний отсев по bounding-сфере: линейное расстояние против mRadius +
    // *ioMinDist, хотя дальше ioMinDist - квадрат. NaN тоже отсекается.
    if (!(mRadius + *ioMinDist >= Distance(mCenter, *v))) {
        return 0;
    }
    // Перевёрнутый диапазон - рекурсия со свапом концов (NaN t - тоже сюда).
    if (vecHi < vecLo || (vecHi == vecLo && !(tHi >= tLo))) {
        return FindNearestInRange(v, ioMinDist, outT, outVectorId, tHi, vecHi, tLo, vecLo);
    }
    const dVector3* pts = mVectors.data();
    // "Задняя" точка первой итерации - лерп tLo на ребре vecLo.
    dVector3 d;
    {
        double ex = pts[vecLo + 1].x - pts[vecLo].x;
        double ey = pts[vecLo + 1].y - pts[vecLo].y;
        double ez = pts[vecLo + 1].z - pts[vecLo].z;
        d.x       = v->x - (pts[vecLo].x + ex * tLo);
        d.y       = v->y - (pts[vecLo].y + ey * tLo);
        d.z       = v->z - (pts[vecLo].z + ez * tLo);
    }
    double prevSq = d.LengthSq();
    int improved  = 0;
    for (int cur = vecLo; cur <= vecHi; ++cur) {
        // Конец текущего ребра (последнее ребро диапазона обрезано tHi).
        dVector3 endPt;
        if (cur == vecHi) {
            double ex = pts[vecHi + 1].x - pts[vecHi].x;
            double ey = pts[vecHi + 1].y - pts[vecHi].y;
            double ez = pts[vecHi + 1].z - pts[vecHi].z;
            endPt.x   = pts[vecHi].x + ex * tHi;
            endPt.y   = pts[vecHi].y + ey * tHi;
            endPt.z   = pts[vecHi].z + ez * tHi;
        } else {
            endPt = pts[cur + 1];
        }
        dVector3 dn;
        dn.x          = v->x - endPt.x;
        dn.y          = v->y - endPt.y;
        dn.z          = v->z - endPt.z;
        double nextSq = dn.LengthSq();
        // Начало ребра (первое ребро диапазона начинается с tLo).
        dVector3 startPt;
        if (cur == vecLo) {
            double ex = pts[vecLo + 1].x - pts[vecLo].x;
            double ey = pts[vecLo + 1].y - pts[vecLo].y;
            double ez = pts[vecLo + 1].z - pts[vecLo].z;
            startPt.x = pts[vecLo].x + ex * tLo;
            startPt.y = pts[vecLo].y + ey * tLo;
            startPt.z = pts[vecLo].z + ez * tLo;
        } else {
            startPt = pts[cur];
        }
        // Конец ребра для вектора ребра (у последнего - лерп tHi).
        dVector3 endEdge;
        if (cur == vecHi) {
            double ex = pts[vecHi + 1].x - pts[vecHi].x;
            double ey = pts[vecHi + 1].y - pts[vecHi].y;
            double ez = pts[vecHi + 1].z - pts[vecHi].z;
            endEdge.x = pts[vecHi].x + ex * tHi;
            endEdge.y = pts[vecHi].y + ey * tHi;
            endEdge.z = pts[vecHi].z + ez * tHi;
        } else {
            endEdge = pts[cur + 1];
        }
        double ex     = endEdge.x - startPt.x;
        double ey     = endEdge.y - startPt.y;
        double ez     = endEdge.z - startPt.z;
        double edgeSq = (endEdge - startPt).LengthSq();
        if (edgeSq + prevSq > nextSq) { // NaN - в ветку "за концом"
            if (edgeSq + nextSq > prevSq) {
                // Проекция v на ребро.
                double dot    = ez * d.z + ey * d.y + ex * d.x;
                double projSq = dot * dot / edgeSq;
                if (!(prevSq - projSq >= *ioMinDist)) { // NaN улучшает
                    *ioMinDist   = prevSq - projSq;
                    *outVectorId = cur;
                    improved     = 1;
                    *outT        = sqrt(projSq / edgeSq);
                }
            } else if (*ioMinDist > nextSq) {
                improved     = 1;
                *ioMinDist   = nextSq;
                *outVectorId = cur;
                *outT        = 1.0;
            }
        } else if (*ioMinDist > prevSq) {
            *ioMinDist   = prevSq;
            *outVectorId = cur;
            improved     = 1;
            *outT        = 0.0;
        }
        d      = dn;
        prevSq = nextSq;
    }
    // Ремап t из координат ребра в координаты диапазона.
    if (*outVectorId == vecLo) {
        if (*outVectorId == vecHi) {
            *outT = (tHi - tLo) * *outT + tLo;
        } else {
            *outT = (1.0 - tLo) * *outT + tLo;
        }
    } else if (*outVectorId == vecHi) {
        *outT = tHi * *outT;
    }
    return improved;
}

int dRoadSegmentData::FindNearest(const dVector3* v, double* ioMinDist, double* outT, int* outVectorId) {
    // Отсев по сфере.
    if (!(mRadius + *ioMinDist >= Distance(mCenter, *v))) {
        return 0;
    }
    const dVector3* pts = mVectors.data();
    dVector3 d;
    d.x           = v->x - pts[0].x;
    d.y           = v->y - pts[0].y;
    d.z           = v->z - pts[0].z;
    double prevSq = d.LengthSq();
    int improved  = 0;
    int count     = (int)mVectors.size();
    for (uint32 i = 0; i < (uint32)(count - 1); ++i) {
        dVector3 dn;
        dn.x          = v->x - pts[i + 1].x;
        dn.y          = v->y - pts[i + 1].y;
        dn.z          = v->z - pts[i + 1].z;
        double nextSq = dn.LengthSq();
        double ex     = pts[i + 1].x - pts[i].x;
        double ey     = pts[i + 1].y - pts[i].y;
        double ez     = pts[i + 1].z - pts[i].z;
        double edgeSq = (pts[i + 1] - pts[i]).LengthSq();
        if (!(nextSq >= edgeSq + prevSq)) { // NaN - сюда
            if (edgeSq + nextSq > prevSq) {
                double dot    = ez * d.z + ey * d.y + ex * d.x;
                double projSq = dot * dot / edgeSq;
                if (!(prevSq - projSq >= *ioMinDist)) { // NaN улучшает
                    *ioMinDist   = prevSq - projSq;
                    improved     = 1;
                    *outVectorId = (int)i;
                    *outT        = sqrt(projSq / edgeSq);
                }
            } else if (!(nextSq >= *ioMinDist)) { // NaN улучшает
                improved     = 1;
                *ioMinDist   = nextSq;
                *outVectorId = (int)i;
                *outT        = 1.0;
            }
        } else if (*ioMinDist > prevSq) {
            *ioMinDist   = prevSq;
            *outVectorId = (int)i;
            improved     = 1;
            *outT        = 0.0;
        }
        d      = dn;
        prevSq = nextSq;
    }
    return improved;
}

// Порядок сумм квадратов в ветках разный: вперёд (Y^2+Z^2)+X^2, назад
// (X^2+Y^2)+Z^2.
int dRoadSegmentData::GetNearestVector(double* t, double* offset, double* /*unused*/, int* vectorId) {
    const dVector3* pts;
    if (*offset > 0.0) { // NaN и <=0 - в ветку "назад"
        if ((uint32)*vectorId >= (uint32)((int)mVectors.size() - 1)) {
            return 1;
        }
        for (;;) {
            int i     = *vectorId;
            pts       = mVectors.data();
            double tt = *t;
            dVector3 p;
            p.x = pts[i].x * (1.0 - tt) + pts[i + 1].x * tt;
            p.y = pts[i].y * (1.0 - tt) + pts[i + 1].y * tt;
            p.z = pts[i].z * (1.0 - tt) + pts[i + 1].z * tt;
            dVector3 d;
            d.x         = pts[i + 1].x - p.x;
            d.y         = pts[i + 1].y - p.y;
            d.z         = pts[i + 1].z - p.z;
            double dist = sqrt(d.y * d.y + d.z * d.z + d.x * d.x);
            if (dist >= *offset) { // NaN продолжает поедание
                break;
            }
            *offset = *offset - dist;
            if ((uint32)*vectorId >= (uint32)((int)mVectors.size() - 2)) {
                *t = 1.0;
                return 1;
            }
            ++*vectorId;
            *t = 0.0;
            if ((uint32)*vectorId >= (uint32)((int)mVectors.size() - 1)) {
                return 1;
            }
        }
        // Остаток внутри текущего ребра.
        int i     = *vectorId;
        pts       = mVectors.data();
        double ex = pts[i + 1].x - pts[i].x;
        double ey = pts[i + 1].y - pts[i].y;
        double ez = pts[i + 1].z - pts[i].z;
        *t        = *offset / sqrt(ey * ey + ez * ez + ex * ex) + *t;
        *offset   = 0.0;
        if (*t > 1.0) { // NaN не клампится
            *t = 1.0;
        }
        return 0;
    }
    if (*offset >= 0.0) { // == 0.0; NaN проваливается в ветку "назад"
        return 1;
    }
    if (*vectorId < 0) {
        return 1;
    }
    for (;;) {
        int i     = *vectorId;
        pts       = mVectors.data();
        double tt = *t;
        dVector3 p;
        p.x = pts[i].x * (1.0 - tt) + pts[i + 1].x * tt;
        p.y = pts[i].y * (1.0 - tt) + pts[i + 1].y * tt;
        p.z = pts[i].z * (1.0 - tt) + pts[i + 1].z * tt;
        dVector3 d;
        d.x         = pts[i].x - p.x;
        d.y         = pts[i].y - p.y;
        d.z         = pts[i].z - p.z;
        double dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (dist >= -*offset) { // NaN продолжает поедание
            break;
        }
        *offset = dist + *offset;
        if (*vectorId == 0) {
            *t = 0.0;
            return 1;
        }
        --*vectorId;
        *t = 1.0;
        if (*vectorId < 0) {
            return 1;
        }
    }
    int i     = *vectorId;
    pts       = mVectors.data();
    double ex = pts[i + 1].x - pts[i].x;
    double ey = pts[i + 1].y - pts[i].y;
    double ez = pts[i + 1].z - pts[i].z;
    *t        = *offset / sqrt(ex * ex + ey * ey + ez * ez) + *t;
    *offset   = 0.0;
    if (!(*t >= 0.0)) { // NaN уходит в 0.0
        *t = 0.0;
    }
    return 0;
}

int dRoadSegmentData::StepVector(double* t, double dir, int* vectorId) {
    if (dir > 0.0) { // NaN и <=0 - в ветку "назад"
        uint32 i  = (uint32)*vectorId;
        int count = (int)mVectors.size();
        if (i >= (uint32)(count - 1)) {
            return 1;
        }
        if (i < (uint32)(count - 2)) {
            *vectorId = (int)(i + 1);
            *t        = 0.0;
            return 0;
        }
        // Последнее ребро: сперва кламп t в 1.0, только повторный вызов даёт 1.
        if (*t == 1.0) {
            return 1;
        }
        *t = 1.0;
        return 0;
    }
    if (*vectorId <= 0) {
        return 1;
    }
    --*vectorId;
    *t = 0.0;
    return 0;
}

// Зовётся из dRoadSegment::Reverse после свапа флагов.
void dRoadSegmentData::Reverse() {
    std::reverse(mVectors.begin(), mVectors.end());
}
