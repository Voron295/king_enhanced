#include "game/world/RoomRoad.h"

#include "math/EngineAxes.h"

#include <cmath>

// 0x5BCE70 - сначала mPointParams, затем mPointMatrices
RoomRoadBase::~RoomRoadBase() {
    delete[] mPointParams;
    delete[] mPointMatrices;
}

// 0x5BCEF0 - дороги не удаляются: ~BlockRoom освобождает только голову списка
RoomRoad::~RoomRoad() {
    delete[] mCumulativeLengths;
}

// 0x5BCBF0 - дорога из данных way-блока (объект выделен вызывающим). Три массива:
// mPointMatrices (identity со сдвигом в точку осевой линии), mPointParams (индекс точки как float)
// и mCumulativeLengths (нарастающая длина дуги от начала); связи концов обнуляются.
// mWidth усекается к нулю
RoomRoad* RoomRoad::InitFromWayBlock(int32 pointCount, Vector3* points, int32 flags, double width) {
    mPointCount  = pointCount;
    mPointParams = new float[pointCount];

    mPointMatrices = new Matrix[pointCount];

    mFlags             = flags;
    mWidth             = (int32)width;
    mStartLinkCount    = 0;
    mEndLinkCount      = 0;
    mCumulativeLengths = new double[mPointCount > 0 ? mPointCount - 1 : 0];

    for (int32 i = 0; i < mPointCount; ++i) {
        Matrix m;
        m.pos = {points[i].x, points[i].y, points[i].z};
        SetPointMatrix(i, m);
        SetPointParam(i, (double)i);
        if (i != 0) {
            // Длина сегмента (i-1 -> i) в 3D, накопительно от начала дороги
            Vector3 d {
                mPointMatrices[i].pos.x - mPointMatrices[i - 1].pos.x,
                mPointMatrices[i].pos.y - mPointMatrices[i - 1].pos.y,
                mPointMatrices[i].pos.z - mPointMatrices[i - 1].pos.z};
            mCumulativeLengths[i - 1] = d.Length();
            if (i > 1) {
                mCumulativeLengths[i - 1] += mCumulativeLengths[i - 2];
            }
        }
    }

    for (int32 i = 0; i < 10; ++i) {
        mStartLinks[i] = nullptr;
        mEndLinks[i]   = nullptr;
    }
    return this;
}

// 0x5BCF70
RoomRoad* RoomRoad::GetNext() {
    if (!mNext) {
        return nullptr;
    }
    return static_cast<RoomRoad*>(mNext);
}

// 0x5BC2B0
void RoomRoad::SetPointMatrix(int32 index, const Matrix& src) {
    if (index >= 0 && index < mPointCount) {
        mPointMatrices[index] = src;
    }
}

// 0x5BC2E0
void RoomRoad::SetPointParam(int32 index, double value) {
    if (index >= 0 && index < mPointCount) {
        mPointParams[index] = (float)value;
    }
}

// 0x5BC3C0
double RoomRoad::DistanceToSegment(const Matrix& query, int32& segIndex, Vector3* outPoint) {
    int32 i = segIndex;
    if (i >= mPointCount - 1 || i < 0) {
        segIndex = -1;
        return 0.0;
    }

    Vector3 queryPos = query.pos;
    Vector3 start    = mPointMatrices[i].pos;
    Vector3 end      = mPointMatrices[i + 1].pos;

    Vector3 seg {end.x - start.x, end.y - start.y, end.z - start.z};
    double segLen = seg.Length();
    Vector3 dir {
        (float)(seg.x / segLen),
        (float)(seg.y / segLen),
        (float)(seg.z / segLen)};

    Vector3 toQuery {queryPos.x - start.x, queryPos.y - start.y, queryPos.z - start.z};
    // Проекция запроса на направление сегмента - в 3D
    double t = dir.z * toQuery.z + dir.y * toQuery.y + toQuery.x * dir.x;

    double dist;
    if (t >= 0.0) {
        if (t <= segLen) {
            // Внутри сегмента: ближайшая точка - проекция, segIndex не меняется
            Vector3 proj {
                (float)(dir.x * t + start.x),
                (float)(dir.y * t + start.y),
                (float)(t * dir.z + start.z)};
            if (outPoint) {
                *outPoint = proj;
            }
            Vector3 d {queryPos.x - proj.x, queryPos.y - proj.y, 0.0f}; // дистанция в плоскости XY
            dist = d.Length();
        } else {
            // За концом сегмента: ближайшая точка - end
            if (outPoint) {
                *outPoint = end;
            }
            Vector3 d {queryPos.x - end.x, queryPos.y - end.y, 0.0f};
            dist     = d.Length();
            segIndex = -1 - i;
        }
    } else {
        // Перед началом сегмента: ближайшая точка - start
        if (outPoint) {
            *outPoint = start;
        }
        Vector3 d {queryPos.x - start.x, queryPos.y - start.y, 0.0f};
        dist     = d.Length();
        segIndex = -1 - i;
    }

    // Знак - сторона точки относительно оси: dot(cross(seg, toQuery), saddleCoeff); z первого
    // аргумента креста - query.z, слагаемое cross.z * saddleCoeff.z опущено
    float staleZ = queryPos.z;
    float crossX = toQuery.z * seg.y - staleZ * toQuery.y;
    float crossY = staleZ * toQuery.x - toQuery.z * seg.x;
    double side  = crossX * gWorldUp.x + crossY * gWorldUp.y;
    if (side < 0.0) {
        return -dist;
    }
    return dist;
}

// 0x5BC300
int32 RoomRoad::GetNearestSegment(const Matrix& query, double& outDist, Vector3* outPoint) {
    outDist = 1000000.0;
    if (outPoint) {
        *outPoint = query.pos;
    }

    int32 best = 0;
    if (mPointCount < 2) {
        return 0;
    }

    for (int32 i = 0; i < mPointCount - 1; ++i) {
        int32 segIndex = i;
        Vector3 pt;
        double d = DistanceToSegment(query, segIndex, &pt);
        if (fabs(outDist) > fabs(d)) {
            outDist = d;
            best    = segIndex; // уже со знаковой кодировкой
            if (outPoint) {
                *outPoint = pt;
            }
        }
    }
    return best;
}

// 0x5BC7F0
Vector3* RoomRoad::GetDirection(Vector3& outDir, const Matrix& query, int32 segIndex) {
    if (segIndex + 2 > mPointCount || segIndex < 0) {
        outDir = {};
        return &outDir;
    }

    Vector3 p0 = mPointMatrices[segIndex].pos;
    Vector3 p1 = mPointMatrices[segIndex + 1].pos;
    Vector3 dir1 {p1.x - p0.x, p1.y - p0.y, p1.z - p0.z};

    Vector3 dir2;
    if (segIndex + 3 <= mPointCount) {
        // Есть следующий сегмент внутри этой дороги
        Vector3 p2 = mPointMatrices[segIndex + 2].pos;
        dir2       = {p2.x - p1.x, p2.y - p1.y, p2.z - p1.z};
    } else {
        // Последний сегмент - продолжаем в стыкующуюся дорогу с теми же mFlags
        int32 i = 0;
        for (; i < mEndLinkCount; ++i) {
            if (mEndLinks[i]->mFlags == mFlags) {
                break;
            }
        }
        if (i == mEndLinkCount || !mEndLinks[i]) {
            outDir = dir1.Normalized();
            return &outDir;
        }

        RoomRoad* linked = mEndLinks[i];
        Vector3 lp0      = linked->mPointMatrices[0].pos;
        Vector3 lp1      = linked->mPointMatrices[1].pos;
        dir2             = {lp1.x - lp0.x, lp1.y - lp0.y, lp1.z - lp0.z};
    }

    // Доля пути вдоль текущего сегмента, clamp [0, 1]
    Vector3 toQuery {query.pos.x - p0.x, query.pos.y - p0.y, query.pos.z - p0.z};
    Vector3 dir1n = dir1.Normalized();
    double proj   = dir1n.z * toQuery.z + dir1n.y * toQuery.y + toQuery.x * dir1n.x;
    double t      = proj / dir1.Length();
    if (t >= 0.0) {
        if (t > 1.0) {
            t = 1.0;
        }
    } else {
        t = 0.0;
    }

    // Линейная интерполяция направлений соседних сегментов
    Vector3 dir2n = dir2.Normalized();
    Vector3 blended {
        (float)(t * dir2n.x + (1.0 - t) * dir1n.x),
        (float)((1.0 - t) * dir1n.y + t * dir2n.y),
        (float)((1.0 - t) * dir1n.z + t * dir2n.z)};
    outDir = blended.Normalized();
    return &outDir;
}

// 0x5BCF80
void RoomRoad::LinkEndpoints(RoomRoad* other) {
    Vector3 thisFirst  = mPointMatrices[0].pos;
    Vector3 thisLast   = mPointMatrices[mPointCount - 1].pos;
    Vector3 otherFirst = other->mPointMatrices[0].pos;
    Vector3 otherLast  = other->mPointMatrices[other->mPointCount - 1].pos;

    Vector3 d {thisFirst.x - otherFirst.x, thisFirst.y - otherFirst.y, thisFirst.z - otherFirst.z};
    if (d.Length() < 1.0f) {
        mStartLinks[mStartLinkCount++]               = other;
        other->mStartLinks[other->mStartLinkCount++] = this;
        return;
    }

    d = {thisFirst.x - otherLast.x, thisFirst.y - otherLast.y, thisFirst.z - otherLast.z};
    if (d.Length() < 1.0f) {
        mStartLinks[mStartLinkCount++]           = other;
        other->mEndLinks[other->mEndLinkCount++] = this;
        return;
    }

    d = {thisLast.x - otherLast.x, thisLast.y - otherLast.y, thisLast.z - otherLast.z};
    if (d.Length() < 1.0f) {
        mEndLinks[mEndLinkCount++]               = other;
        other->mEndLinks[other->mEndLinkCount++] = this;
        return;
    }

    d = {thisLast.x - otherFirst.x, thisLast.y - otherFirst.y, thisLast.z - otherFirst.z};
    if (d.Length() < 1.0f) {
        mEndLinks[mEndLinkCount++]                   = other;
        other->mStartLinks[other->mStartLinkCount++] = this;
    }
}

// 0x5BD1F0
void RoadList::AddRoad(RoomRoad* road) {
    RoomRoad* cur = mFirst;
    if (!cur) {
        mFirst = road;
        return;
    }

    // Стыкуем новую дорогу с каждой существующей, попутно идём к хвосту списка
    while (cur->GetNext()) {
        cur->LinkEndpoints(road);
        cur = cur->GetNext();
    }
    cur->LinkEndpoints(road);

    // Вставка узла новой дороги после узла хвоста
    road->InsertAfter(cur);
}

// 0x5BD260
RoomRoad* RoadList::FindNearestRoad(const Matrix& query, double& outDist, int32& outSegIndex, Vector3* outPoint, int32 mask, RoadFilterCallback filter) {
    outSegIndex = 0;
    outDist     = 100000.0;
    if (outPoint) {
        *outPoint = query.pos;
    }
    if (filter && mFirst) {
        // Callback заменяет маску поиска
        mask = filter(mFirst);
    }

    RoomRoad* best = nullptr;

    // Проход 1: дороги с (mFlags & mask) != 0
    for (RoomRoad* road = mFirst; road; road = road->GetNext()) {
        if (!(road->mFlags & mask)) {
            continue;
        }

        double d = 0.0;
        Vector3 pt;
        int32 seg = road->GetNearestSegment(query, d, &pt);
        if (fabs(outDist) > fabs(d)) {
            outDist     = d;
            best        = road;
            outSegIndex = seg;
            if (outPoint) {
                *outPoint = pt;
            }
        }
    }

    // Проход 2: дороги без флагов
    if (!best) {
        for (RoomRoad* road = mFirst; road; road = road->GetNext()) {
            if (road->mFlags != 0) {
                continue;
            }

            double d = 0.0;
            Vector3 pt;
            int32 seg = road->GetNearestSegment(query, d, &pt);
            if (fabs(outDist) > fabs(d)) {
                outDist     = d;
                best        = road;
                outSegIndex = seg;
                if (outPoint) {
                    *outPoint = pt;
                }
            }
        }
    }

    // Фолбэк: первая дорога безусловно; пустой список здесь падает
    if (!best) {
        best     = mFirst;
        double d = 0.0;
        Vector3 pt;
        outSegIndex = best->GetNearestSegment(query, d, &pt);
        outDist     = d;
        if (outPoint) {
            *outPoint = pt;
        }
    }

    // Проекция внутри сегмента - готово
    if (outSegIndex >= 0) {
        return best;
    }

    // Точка за концом дороги - идём по цепочке стыковок (outPoint дальше не обновляется)
    while (true) {
        RoomRoad* candidate = nullptr;
        if (outSegIndex == -1) {
            // Сошли со старта: первый подходящий по маске (или без флагов) стартовый сосед,
            // иначе последний перебранный
            if (best->mStartLinkCount <= 0) {
                return best;
            }
            for (int32 i = 0; i < best->mStartLinkCount; ++i) {
                candidate = best->mStartLinks[i];
                if (candidate->mFlags == 0 || (candidate->mFlags & mask) != 0) {
                    break;
                }
            }
        } else {
            // Кодировка конца даёт -1 - (mPointCount - 2), а проверяется -1 - mPointCount:
            // для дорог из 3+ точек эта ветка не срабатывает
            if (outSegIndex != -1 - best->mPointCount) {
                return best;
            }
            if (best->mEndLinkCount <= 0) {
                return best;
            }
            candidate = best->mEndLinks[best->mEndLinkCount - 1];
        }

        if (!candidate) {
            return best;
        }

        double d  = 0.0;
        int32 seg = candidate->GetNearestSegment(query, d, nullptr);
        if (fabs(outDist) <= fabs(d)) {
            return best;
        }

        best        = candidate;
        outDist     = d;
        outSegIndex = seg;
        if (seg >= 0) {
            return best;
        }
    }
}
