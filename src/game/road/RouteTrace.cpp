#include "game/road/RouteTrace.h"

#include "core/GameHeap.h"
#include "core/LoadTimer.h"
#include "game/ai/Player.h"
#include "game/road/RoadGlobals.h"

#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

static const char* const kAiTrceFile = "C:\\Nek\\Vrappl\\Gi\\Htai\\ai_trce.cpp";
static const char* const kAiTrceId   = "$Id: ai_trce.cpp 2001/5/23 19:48:54";

static void AimsTrce(int severity, int line, const char* msg) {
    PrintAimsLog(0, severity, kAiTrceFile, kAiTrceId, line, msg, gPoolFreeListsText, gPoolFreeListsText);
}

[[noreturn]] static void AimsMain(int line, const char* msg) {
    AimsFatal(0, 100, kAiMainFile, kAiMainId, line, msg, gPoolFreeListsText, gPoolFreeListsText);
}

// 0x40A060 - вес сегмента в стоимости маршрута.
static double RouteSegmentWeight(int32 mode, int32 dir, const dRoadSegmentBase* seg) {
    double w = 1.0;
    if (seg->mTrafficClass == kTrafficClassHalf) {
        w = 1.5;
    }
    if (seg->mTrafficClass == kTrafficClassQuarter) {
        w = 2.0;
    }
    if (mode != kRouteModeUnrestricted) {
        const int32 flags = seg->mFlags;
        const bool closed = (flags & dRoadSegmentBase::kFlagClosed) != 0 || (dir == 1 ? (flags & dRoadSegmentBase::kFlagOneWayForward) != 0 : (flags & dRoadSegmentBase::kFlagOneWayBackward) != 0);
        if (closed) {
            w = w * 10000.0;
        }
    }
    return w;
}

double RoadRouteCost(int32 mode, dRoad* road, int32 dir) {
    dRoadRouteCostSlot& slot = road->mRouteCost[dir + 2 * mode];
    if (slot.mCached) {
        return slot.mCost;
    }
    double sum = 0.0;
    for (uint32 i = 0; i < road->mSegments.size(); ++i) {
        dRoadSegmentBase* seg = road->mSegments[i];
        const double w        = RouteSegmentWeight(mode, dir, seg);
        sum                   = seg->TotalLength() * w + sum;
    }
    slot.mCached = 1;
    slot.mCost   = sum;
    return sum;
}

uint8 PositionPrecedes(const PositionId& a, PositionId b) {
    // NaN в mT считается равным
    const bool tEqual = !(a.mT < b.mT) && !(a.mT > b.mT);
    if (a.mRoadId == b.mRoadId && a.mNodeId == b.mNodeId && tEqual &&
        a.mVectorId == b.mVectorId && a.mSegmentId == b.mSegmentId &&
        a.mDirFlags == b.mDirFlags) {
        return 0;
    }
    int32 roadA = a.mRoadId;
    int32 roadB = b.mRoadId;
    if (roadA == -1) {
        roadA = roadB;
    }
    if (roadB == -1) {
        roadB = roadA;
    }
    if (roadA == -1 || roadA != roadB) {
        AimsMain(403, "Internal error 05491");
    }
    dRoad* road = gRoads[roadA];
    // У позиции без узла mNodeId == -1
    dNode* nodeB = b.mNodeId >= 0 ? gNodes[b.mNodeId] : nullptr;
    if (nodeB == road->mEndNode) {
        return 1;
    }
    if (nodeB == road->mStartNode) {
        return 0;
    }
    dNode* nodeA = a.mNodeId >= 0 ? gNodes[a.mNodeId] : nullptr;
    if (nodeA == road->mStartNode) {
        return 1;
    }
    if (nodeA == road->mEndNode) {
        return 0;
    }
    if (a.mSegmentId < b.mSegmentId) {
        return 1;
    }
    if (a.mSegmentId > b.mSegmentId) {
        return 0;
    }
    if (a.mVectorId < b.mVectorId) {
        return 1;
    }
    if (a.mVectorId > b.mVectorId) {
        return 0;
    }
    // NaN -> 1
    return !(a.mT >= b.mT) ? 1 : 0;
}

double RoadLengthBetweenPositions(int32 mode, dRoad* road, PositionId a, PositionId b) {
    if (a.mRoadId == -1) {
        dNode* node = gNodes[a.mNodeId];
        if (node == road->mStartNode) {
            a = GetRoadStartPositionFromRoad(road);
        } else if (node == road->mEndNode) {
            a = GetRoadEndPositionFromRoad(road);
        } else {
            AimsMain(2127, "Internal error 7644");
        }
    }
    if (b.mRoadId == -1) {
        dNode* node = gNodes[b.mNodeId];
        if (node == road->mStartNode) {
            b = GetRoadStartPositionFromRoad(road);
        } else if (node == road->mEndNode) {
            b = GetRoadEndPositionFromRoad(road);
        } else {
            AimsMain(2138, "Internal error 7645");
        }
    }

    const bool forward      = PositionPrecedes(a, b) != 0;
    const int32 dir         = forward ? 0 : 1;
    const PositionId& start = forward ? a : b;
    const PositionId& end   = forward ? b : a;

    double tEnd  = end.mT;
    int32 vecEnd = end.mVectorId;
    int32 segEnd = end.mSegmentId;
    if (segEnd == road->SegmentCount()) {
        dRoadSegmentBase* last = road->mSegments[segEnd - 1];
        --segEnd;
        vecEnd = last->VectorCount() - 1;
        tEnd   = 0.0;
    }

    if (start.mSegmentId == segEnd) {
        dRoadSegmentBase* seg = road->mSegments[segEnd];
        const double len      = seg->PartialLength(start.mT, start.mVectorId, tEnd, vecEnd);
        return RouteSegmentWeight(mode, dir, seg) * len;
    }

    int32 i                 = start.mSegmentId;
    dRoadSegmentBase* first = road->mSegments[i];
    const int32 firstLast   = first->VectorCount() - 1;
    const double firstLen   = first->PartialLength(start.mT, start.mVectorId, 1.0, firstLast);
    double acc              = RouteSegmentWeight(mode, dir, first) * firstLen;
    for (++i; i < segEnd; ++i) {
        dRoadSegmentBase* seg = road->mSegments[i];
        const double w        = RouteSegmentWeight(mode, dir, seg);
        acc                   = seg->TotalLength() * w + acc;
    }
    dRoadSegmentBase* lastSeg = road->mSegments[segEnd];
    const double lastLen      = lastSeg->PartialLength(0.0, 0, tEnd, vecEnd);
    return RouteSegmentWeight(mode, dir, lastSeg) * lastLen + acc;
}

// 0x484FF0
static void MarkRouteUnreachable(int32 mode, int32 fromNodeId, int32 toNodeId) {
    gNodes[fromNodeId]->mRouteTables[mode][toNodeId] = dNode::kRouteCodeUnreachable;
}

namespace {
// Ребро дерева кратчайших путей поиска: из какого узла и по какой дороге пришли
struct RouteTreeLink {
    int32 mPrevNodeId = -1;
    dRoad* mRoad      = nullptr;
    uint8 mLinkCode   = dNode::kRouteCodeUnknown;
};
} // namespace

// 0x484F80 - next-hop записи поиска. Цель y получает запись от каждого своего
// предка в дереве (код его hop'а в сторону y), если y - предок закреплённого
// узла либо конец найденного пути. Внутри поиска значение записи для пары
// узлов одно и то же, поэтому каждая цель проходится один раз; у помеченной
// цели помечены и все предки.
static void CacheRouteTargets(int32 mode, int32 sourceId, int32 targetId, const std::vector<RouteTreeLink>& links, std::vector<uint8>& cached) {
    for (int32 y = targetId; y != sourceId && !cached[y]; y = links[y].mPrevNodeId) {
        cached[y] = 1;
        for (int32 child = y; child != sourceId; child = links[child].mPrevNodeId) {
            const RouteTreeLink& link                       = links[child];
            gNodes[link.mPrevNodeId]->mRouteTables[mode][y] = link.mLinkCode;
        }
    }
}

static std::vector<Hop> BuildRoutePath(int32 sourceId, int32 targetId, const std::vector<RouteTreeLink>& links) {
    std::vector<Hop> path;
    for (int32 node = targetId; node != sourceId; node = links[node].mPrevNodeId) {
        const RouteTreeLink& link = links[node];
        Hop hop;
        hop.mNodeId   = link.mPrevNodeId;
        hop.mRoad     = link.mRoad;
        hop.mFlags    = 0;
        hop.mLinkCode = link.mLinkCode;
        path.push_back(hop);
    }
    std::reverse(path.begin(), path.end());
    Hop last;
    last.mNodeId   = targetId;
    last.mRoad     = nullptr;
    last.mFlags    = 0;
    last.mLinkCode = dNode::kRouteCodeUnknown;
    path.push_back(last);
    return path;
}

// 0x484E80 - стоимость по готовым next-hop таблицам.
static double RouteCostFromTables(int32 mode, int32 fromNodeId, int32 toNodeId) {
    double sum = 0.0;
    int32 cur  = fromNodeId;
    uint8 code = gNodes[cur]->mRouteTables[mode][toNodeId];
    if (code == dNode::kRouteCodeUnreachable) {
        return DBL_MAX;
    }
    for (;;) {
        if (code == dNode::kRouteCodeUnknown) {
            AimsTrce(1, 408, "Internal error 7893");
        }
        const int32 list  = code >> dNode::kRouteCodeListShift;
        const int32 index = code & dNode::kRouteCodeIndexMask;
        dNode* node       = gNodes[cur];
        dRoad* road       = (list ? node->mList20 : node->mList14).data()[index];
        sum               = RoadRouteCost(mode, road, list) + sum;
        dNode* next       = list ? road->mStartNode : road->mEndNode;
        if (next->mId == toNodeId) {
            return sum;
        }
        cur  = next->mId;
        code = gNodes[cur]->mRouteTables[mode][toNodeId];
        if (code == dNode::kRouteCodeUnreachable) {
            return DBL_MAX;
        }
    }
}

// 0x484BB0 - путь hop'ов по готовым next-hop таблицам; недостижимо -
// пустой путь и DBL_MAX.
static std::vector<Hop> RoutePathFromTables(int32 mode, int32 fromNodeId, int32 toNodeId, double* cost) {
    std::vector<Hop> path;
    *cost      = 0.0;
    int32 cur  = fromNodeId;
    uint8 code = gNodes[cur]->mRouteTables[mode][toNodeId];
    if (code == dNode::kRouteCodeUnreachable) {
        *cost = DBL_MAX;
        return std::vector<Hop>();
    }
    for (;;) {
        if (code == dNode::kRouteCodeUnknown) {
            AimsTrce(1, 374, "Internal error 7892");
        }
        const int32 list  = code >> dNode::kRouteCodeListShift;
        const int32 index = code & dNode::kRouteCodeIndexMask;
        dNode* node       = gNodes[cur];
        Hop hop(cur, (list ? node->mList20 : node->mList14).data()[index]);
        hop.mLinkCode = code;
        path.push_back(hop);
        dRoad* road = path.back().mRoad;
        *cost       = RoadRouteCost(mode, road, list) + *cost;
        cur         = (list ? road->mStartNode : road->mEndNode)->mId;
        if (cur == toNodeId) {
            break;
        }
        code = gNodes[cur]->mRouteTables[mode][toNodeId];
        if (code == dNode::kRouteCodeUnreachable) {
            *cost = DBL_MAX;
            return std::vector<Hop>();
        }
    }
    path.push_back(Hop(cur, nullptr));
    return path;
}

// 0x485020 - Дейкстра: путь hop'ов между узлами;
// попутно заполняет next-hop таблицы и gNodeRouteCosts.
// Узлы закрепляются по возрастанию (стоимость, id): от этого порядка зависят
// путь при равных стоимостях и набор записей таблиц. Стоимость дороги - сумма
// длин сегментов с положительными весами, NaN и отрицательных значений нет,
// поэтому куча с ленивым удалением даёт тот же порядок, что и полный перебор.
static std::vector<Hop> SearchRouteDijkstra(int32 mode, int32 fromNodeId, int32 toNodeId, double* cost) {
    const LoadTickAccumulator searchTime(gLoadCounters.mRouteTicks);
    if (fromNodeId == -1) {
        AimsTrce(1, 457, "Internal error 435");
    }
    if (toNodeId == -1) {
        AimsTrce(1, 461, "Internal error 436");
    }
    *cost = 0.0;
    if (fromNodeId == toNodeId) {
        ++gLoadCounters.mRouteTrivial;
        std::vector<Hop> path;
        path.push_back(Hop(fromNodeId, nullptr));
        return path;
    }
    if (gNodes[fromNodeId]->mRouteTables[mode][toNodeId] != dNode::kRouteCodeUnknown) {
        ++gLoadCounters.mRouteCacheHits;
        return RoutePathFromTables(mode, fromNodeId, toNodeId, cost);
    }
    ++gLoadCounters.mRouteSearches;

    const uint32 nodeCount = (uint32)gNodes.size();
    gNodeRouteCosts.assign(nodeCount, DBL_MAX);
    std::vector<RouteTreeLink> links(nodeCount);
    std::vector<uint8> settled(nodeCount, 0);
    std::vector<uint8> cached(nodeCount, 0);

    typedef std::pair<double, int32> QueueEntry;
    std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<QueueEntry>> open;
    gNodeRouteCosts[fromNodeId] = 0.0;
    open.push(QueueEntry(0.0, fromNodeId));

    // В очередь попадают только стоимости меньше DBL_MAX: c >= DBL_MAX не
    // проходит сравнение с исходной DBL_MAX
    while (!open.empty()) {
        const int32 cur = open.top().second;
        open.pop();
        if (settled[cur]) {
            continue;
        }
        if (cur == toNodeId) {
            *cost = gNodeRouteCosts[cur];
            CacheRouteTargets(mode, fromNodeId, toNodeId, links, cached);
            return BuildRoutePath(fromNodeId, toNodeId, links);
        }
        settled[cur] = 1;
        if (cur != fromNodeId) {
            CacheRouteTargets(mode, fromNodeId, links[cur].mPrevNodeId, links, cached);
        }

        for (int32 list = 0; list < 2; ++list) {
            dNode* node                = gNodes[cur];
            std::vector<dRoad*>& roads = list ? node->mList20 : node->mList14;
            for (size_t index = 0; index < roads.size(); ++index) {
                dRoad* road         = roads[index];
                dNode* other        = list ? road->mStartNode : road->mEndNode;
                const int32 otherId = other->mId;
                if (settled[otherId]) {
                    continue;
                }
                const double c = RoadRouteCost(mode, road, list) + gNodeRouteCosts[cur];
                if (!(c >= gNodeRouteCosts[otherId])) {
                    gNodeRouteCosts[otherId] = c;
                    RouteTreeLink& link      = links[otherId];
                    link.mPrevNodeId         = cur;
                    link.mRoad               = road;
                    link.mLinkCode           = (uint8)((list << dNode::kRouteCodeListShift) | (int32)index);
                    open.push(QueueEntry(c, otherId));
                }
            }
        }
    }
    MarkRouteUnreachable(mode, fromNodeId, toNodeId);
    *cost = DBL_MAX;
    return std::vector<Hop>();
}

void RouteCostBetweenNodes(int32 mode, int32 fromNodeId, int32 toNodeId, double* out) {
    if (fromNodeId == -1) {
        AimsTrce(1, 568, "Internal error 437");
    }
    if (toNodeId == -1) {
        AimsTrce(1, 572, "Internal error 438");
    }
    *out = 0.0;
    if (fromNodeId == toNodeId) {
        return;
    }
    if (gNodes[fromNodeId]->mRouteTables[mode][toNodeId] != dNode::kRouteCodeUnknown) {
        *out = RouteCostFromTables(mode, fromNodeId, toNodeId);
        return;
    }
    SearchRouteDijkstra(mode, fromNodeId, toNodeId, out);
}

// У позиции есть узел либо дорога из реестра
static bool IsOnRoadNetwork(const PositionId& pos) {
    return pos.mNodeId != -1 || (pos.mRoadId >= 0 && static_cast<size_t>(pos.mRoadId) < gRoads.size());
}

void RouteCostBetweenPositions(int32 mode, PositionId from, PositionId to, double* out) {
    if (from.mRoadId == -1 && from.mNodeId == -1) {
        // NaN считается нулём
        if (!(from.mT < 0.0 || from.mT > 0.0) && from.mVectorId == 0 &&
            from.mSegmentId == 0 && from.mDirFlags == 0) {
            AimsTrce(0x200, 744, "Internal error 435");
        }
    } else if (from.mNodeId != -1 && to.mNodeId != -1) {
        RouteCostBetweenNodes(mode, from.mNodeId, to.mNodeId, out);
        return;
    }
    if (!IsOnRoadNetwork(from) || !IsOnRoadNetwork(to)) {
        *out = DBL_MAX;
        return;
    }

    *out = 0.0;
    if (from.mNodeId != -1 && from.mNodeId == to.mNodeId) {
        return;
    }
    const bool tEqual = !(from.mT < to.mT) && !(from.mT > to.mT);
    if (from.mRoadId == to.mRoadId && from.mNodeId == to.mNodeId && tEqual &&
        from.mVectorId == to.mVectorId && from.mSegmentId == to.mSegmentId) {
        return;
    }

    int32 fromNodes[2];
    double fromCosts[2];
    uint32 fromCount = 0;
    int32 toNodes[2];
    double toCosts[2];
    uint32 toCount = 0;

    // На "< 0.1" NaN тоже уводит в рекурсию от узла
    if (from.mNodeId != -1) {
        fromNodes[fromCount] = from.mNodeId;
        fromCosts[fromCount] = 0.0;
        ++fromCount;
    } else {
        dRoad* road          = gRoads[from.mRoadId];
        const int32 startId  = road->mStartNode->mId;
        const int32 endId    = road->mEndNode->mId;
        fromNodes[fromCount] = startId;
        fromCosts[fromCount] = RoadLengthBetweenPositions(mode, road, from, PositionId(startId));
        ++fromCount;
        if (!(fromCosts[fromCount - 1] >= 0.1)) {
            RouteCostBetweenPositions(mode, PositionId(startId), to, out);
            return;
        }
        fromNodes[fromCount] = endId;
        fromCosts[fromCount] = RoadLengthBetweenPositions(mode, road, from, PositionId(endId));
        ++fromCount;
        if (!(fromCosts[fromCount - 1] >= 0.1)) {
            RouteCostBetweenPositions(mode, PositionId(endId), to, out);
            return;
        }
    }

    if (to.mNodeId != -1) {
        toNodes[toCount] = to.mNodeId;
        toCosts[toCount] = 0.0;
        ++toCount;
    } else {
        dRoad* road         = gRoads[to.mRoadId];
        const int32 startId = road->mStartNode->mId;
        const int32 endId   = road->mEndNode->mId;
        toNodes[toCount]    = startId;
        toCosts[toCount]    = RoadLengthBetweenPositions(mode, road, PositionId(startId), to);
        ++toCount;
        if (!(toCosts[toCount - 1] >= 0.1)) {
            RouteCostBetweenPositions(mode, from, PositionId(startId), out);
            return;
        }
        toNodes[toCount] = endId;
        toCosts[toCount] = RoadLengthBetweenPositions(mode, road, PositionId(endId), to);
        ++toCount;
        if (!(toCosts[toCount - 1] >= 0.1)) {
            RouteCostBetweenPositions(mode, from, PositionId(endId), out);
            return;
        }
    }

    *out = DBL_MAX;
    if (from.mRoadId == to.mRoadId) {
        *out = RoadLengthBetweenPositions(mode, gRoads[from.mRoadId], from, to);
    }
    for (uint32 i = 0; i < fromCount; ++i) {
        for (uint32 j = 0; j < toCount; ++j) {
            double len = 0.0;
            RouteCostBetweenNodes(mode, fromNodes[i], toNodes[j], &len);
            const double total = (len + fromCosts[i]) + toCosts[j];
            // NaN перезаписывает
            if (!(total >= *out)) {
                *out = total;
            }
        }
    }
}

// 0x4097B0 - длина участка дороги между a и b без весов категории
// (узловые позиции приводятся к концам дороги).
static double RoadDistanceBetweenPositions(dRoad* road, PositionId a, PositionId b) {
    if (a.mRoadId == -1) {
        dNode* node = gNodes[a.mNodeId];
        if (node == road->mStartNode) {
            a = GetRoadStartPositionFromRoad(road);
        } else if (node == road->mEndNode) {
            a = GetRoadEndPositionFromRoad(road);
        } else {
            AimsMain(2075, "Internal error 7644");
        }
    }
    if (b.mRoadId == -1) {
        dNode* node = gNodes[b.mNodeId];
        if (node == road->mStartNode) {
            b = GetRoadStartPositionFromRoad(road);
        } else if (node == road->mEndNode) {
            b = GetRoadEndPositionFromRoad(road);
        } else {
            AimsMain(2086, "Internal error 7645");
        }
    }

    const bool forward      = PositionPrecedes(a, b) != 0;
    const PositionId& start = forward ? a : b;
    const PositionId& end   = forward ? b : a;

    double tEnd  = end.mT;
    int32 vecEnd = end.mVectorId;
    int32 segEnd = end.mSegmentId;
    if (segEnd == road->SegmentCount()) {
        dRoadSegmentBase* last = road->mSegments[segEnd - 1];
        --segEnd;
        vecEnd = last->VectorCount() - 1;
        tEnd   = 0.0;
    }

    if (start.mSegmentId == segEnd) {
        return road->mSegments[segEnd]->PartialLength(start.mT, start.mVectorId, tEnd, vecEnd);
    }

    dRoadSegmentBase* first = road->mSegments[start.mSegmentId];
    const int32 firstLast   = first->VectorCount() - 1;
    double acc              = first->PartialLength(start.mT, start.mVectorId, 1.0, firstLast);
    for (int32 i = start.mSegmentId + 1; i < segEnd; ++i) {
        acc = road->mSegments[i]->TotalLength() + acc;
    }
    return road->mSegments[segEnd]->PartialLength(0.0, 0, tEnd, vecEnd) + acc;
}

std::vector<Hop> TraceRouteBetweenPositions(int32 mode, PositionId from, PositionId to, double* cost) {
    if (from.mRoadId == -1 && from.mNodeId == -1) {
        // NaN считается нулём
        if (!(from.mT < 0.0 || from.mT > 0.0) && from.mVectorId == 0 && from.mSegmentId == 0 &&
            from.mDirFlags == 0) {
            AimsTrce(0x200, 597, "Internal error 435");
        }
    }
    if (!IsOnRoadNetwork(from) || !IsOnRoadNetwork(to)) {
        *cost = DBL_MAX;
        return std::vector<Hop>();
    }
    if (from.mNodeId != -1 && to.mNodeId != -1) {
        return SearchRouteDijkstra(mode, from.mNodeId, to.mNodeId, cost);
    }

    *cost = 0.0;
    if (from.mNodeId != -1 && from.mNodeId == to.mNodeId) {
        std::vector<Hop> single;
        single.push_back(Hop(from.mNodeId, nullptr));
        return single;
    }
    // NaN в mT считается равным
    const bool tEqual = !(from.mT < to.mT) && !(from.mT > to.mT);
    if (from.mRoadId == to.mRoadId && from.mNodeId == to.mNodeId && tEqual &&
        from.mVectorId == to.mVectorId && from.mSegmentId == to.mSegmentId) {
        return std::vector<Hop>();
    }

    int32 fromNodes[2];
    double fromCosts[2];
    uint32 fromCount = 0;
    int32 toNodes[2];
    double toCosts[2];
    uint32 toCount = 0;
    // Крайние hop'ы маршрута при позиции на дороге: fromHops[i] ведёт к узлу
    // fromNodes[i], toHops[j] - от узла toNodes[j]; mNodeId у них - противоположный
    // конец дороги.
    std::vector<Hop> fromHops;
    std::vector<Hop> toHops;

    // На "< 0.1" NaN тоже уводит в рекурсию от узла
    if (from.mNodeId != -1) {
        fromNodes[fromCount] = from.mNodeId;
        fromCosts[fromCount] = 0.0;
        ++fromCount;
    } else {
        dRoad* road          = gRoads[from.mRoadId];
        const int32 startId  = road->mStartNode->mId;
        const int32 endId    = road->mEndNode->mId;
        fromNodes[fromCount] = startId;
        fromCosts[fromCount] = RoadLengthBetweenPositions(mode, road, from, PositionId(startId));
        ++fromCount;
        if (!(fromCosts[fromCount - 1] >= 0.1)) {
            return TraceRouteBetweenPositions(mode, PositionId(startId), to, cost);
        }
        fromHops.push_back(Hop(endId, gRoads[from.mRoadId]));
        fromNodes[fromCount] = endId;
        fromCosts[fromCount] = RoadLengthBetweenPositions(mode, gRoads[from.mRoadId], from, PositionId(endId));
        ++fromCount;
        if (!(fromCosts[fromCount - 1] >= 0.1)) {
            return TraceRouteBetweenPositions(mode, PositionId(endId), to, cost);
        }
        fromHops.push_back(Hop(startId, gRoads[from.mRoadId]));
    }

    if (to.mNodeId != -1) {
        toNodes[toCount] = to.mNodeId;
        toCosts[toCount] = 0.0;
        ++toCount;
    } else {
        dRoad* road         = gRoads[to.mRoadId];
        const int32 startId = road->mStartNode->mId;
        const int32 endId   = road->mEndNode->mId;
        toNodes[toCount]    = startId;
        toCosts[toCount]    = RoadLengthBetweenPositions(mode, road, PositionId(startId), to);
        ++toCount;
        if (!(toCosts[toCount - 1] >= 0.1)) {
            return TraceRouteBetweenPositions(mode, from, PositionId(startId), cost);
        }
        toHops.push_back(Hop(endId, nullptr));
        toNodes[toCount] = endId;
        toCosts[toCount] = RoadLengthBetweenPositions(mode, gRoads[to.mRoadId], PositionId(endId), to);
        ++toCount;
        if (!(toCosts[toCount - 1] >= 0.1)) {
            return TraceRouteBetweenPositions(mode, from, PositionId(endId), cost);
        }
        toHops.push_back(Hop(startId, nullptr));
    }

    *cost = DBL_MAX;
    std::vector<Hop> route;
    if (from.mRoadId == to.mRoadId) {
        dRoad* road            = gRoads[from.mRoadId];
        const int32 startId    = road->mStartNode->mId;
        const int32 endId      = road->mEndNode->mId;
        *cost                  = RoadLengthBetweenPositions(mode, road, from, to);
        const double fromToEnd = RoadDistanceBetweenPositions(gRoads[from.mRoadId], from, PositionId(endId));
        const double toToEnd   = RoadDistanceBetweenPositions(gRoads[from.mRoadId], to, PositionId(endId));
        // NaN - проезд от mStartNode к mEndNode
        if (!(toToEnd >= fromToEnd)) {
            route.push_back(Hop(startId, gRoads[from.mRoadId]));
            route.push_back(Hop(endId, nullptr));
        } else {
            route.push_back(Hop(endId, gRoads[from.mRoadId]));
            route.push_back(Hop(startId, nullptr));
        }
    }

    for (uint32 i = 0; i < fromCount; ++i) {
        for (uint32 j = 0; j < toCount; ++j) {
            double len                  = 0.0;
            const std::vector<Hop> path = SearchRouteDijkstra(mode, fromNodes[i], toNodes[j], &len);
            const double total          = (len + fromCosts[i]) + toCosts[j];
            // NaN перезаписывает
            if (!(total >= *cost)) {
                route.clear();
                *cost = total;
                if (!fromHops.empty()) {
                    route.push_back(fromHops[i]);
                }
                if (path.empty()) {
                    route.push_back(Hop(fromNodes[i], nullptr));
                } else {
                    route.insert(route.end(), path.begin(), path.end());
                }
                if (!toHops.empty()) {
                    route.back().mRoad = gRoads[to.mRoadId];
                    route.push_back(toHops[j]);
                }
            }
        }
    }
    return route;
}

void AI_Player::SetHops(const std::vector<Hop>* hops) {
    if (hops != &mHops) {
        mHops = *hops;
    }
    NormalizeRouteHopDirections(&mHops);
    mNeedsFullMpState = 1;
}

void RetracePlayerToPosition(PlayerId player, PositionId dest) {
    PositionId check = dest;
    if (!check.IsValid()) {
        sprintf(gAimsPositionIdScratch, "(%d %g %d %d %x)", dest.mRoadId, dest.mT, dest.mVectorId, dest.mSegmentId, dest.mDirFlags);
        PrintAimsLog(33, 100, kAiTrceFile, kAiTrceId, 876, "Invalid id", "PositionId", gAimsPositionIdScratch);
    }
    if (dest.mRoadId >= 0 && static_cast<uint32>(dest.mRoadId) < gRoads.size()) {
        dRoad* road = gRoads[dest.mRoadId];
        if (dest.mSegmentId >= road->SegmentCount() ||
            dest.mVectorId >= road->mSegments[dest.mSegmentId]->VectorCount()) {
            PrintAimsLog(33, 100, kAiTrceFile, kAiTrceId, 876, "Invalid Position Id", gPoolFreeListsText, gPoolFreeListsText);
        }
    }

    AI_Player& ai = *player;
    {
        double cost                  = 0.0;
        const std::vector<Hop> route = TraceRouteBetweenPositions(kRouteModeRestricted, ai.mPosition, dest, &cost);
        ai.SetHops(&route);
    }
    const dVector3 coords = GetCoordinatesByPosIdD(ai.mPosition);
    SetPlayerPositionFree(player, &coords);
}

void NormalizeRouteHopDirections(std::vector<Hop>* hops) {
    // Пометка дорог маршрута битом kFlagRouteMark и её снятие - два прохода подряд.
    for (Hop& hop : *hops) {
        if (hop.mRoad) {
            hop.mRoad->mFlags |= dRoad::kFlagRouteMark;
        }
    }
    for (Hop& hop : *hops) {
        if (hop.mRoad) {
            hop.mRoad->mFlags &= ~dRoad::kFlagRouteMark;
        }
    }
    if (hops->empty()) {
        return;
    }
    Hop* h          = hops->data();
    Hop* const last = hops->data() + hops->size();
    for (;;) {
        dRoad* road = h->mRoad;
        if (!road) {
            break;
        }
        if (h + 1 == last) {
            break;
        }
        const int32 nodeId     = h[0].mNodeId;
        const int32 nextNodeId = h[1].mNodeId;
        if (road == h[1].mRoad) {
            DumpHops(hops, "succroads.txt");
        }
        dNode* node = gNodes[nodeId];
        if (road->mStartNode == node) {
            if (road->mEndNode != gNodes[nextNodeId]) {
                DumpHops(hops, "ilhops.txt");
                PrintAimsLog(0, 100, kAiTrceFile, kAiTrceId, 272, "Incorrect hops sequence 10", gPoolFreeListsText, gPoolFreeListsText);
            }
            h->mFlags = (uint16)(h->mFlags & ~1u);
        } else if (road->mStartNode == gNodes[nextNodeId]) {
            if (road->mEndNode != node) {
                DumpHops(hops, "ilhops.txt");
                PrintAimsLog(0, 100, kAiTrceFile, kAiTrceId, 282, "Incorrect hops sequence 11", gPoolFreeListsText, gPoolFreeListsText);
            }
            h->mFlags = (uint16)(h->mFlags | 1u);
        } else {
            DumpHops(hops, "ilhops.txt");
            PrintAimsLog(0, 100, kAiTrceFile, kAiTrceId, 289, "Incorrect hops sequence 12", gPoolFreeListsText, gPoolFreeListsText);
        }
        ++h;
        if (h == last) {
            break;
        }
    }
}
