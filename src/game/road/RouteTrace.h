#pragma once
#include "core/common.h"
#include "game/road/Road.h"

#include <vector>

// Маршрутизатор AI по графу дорог. Стоимость маршрута - сумма длин сегментов с
// весами категории дороги; кэши: стоимость проезда дороги - dRoad::mRouteCost,
// next-hop таблицы узлов - dNode::mRouteTables (байт dNode::kRouteCode*),
// рабочий массив gNodeRouteCosts. kRouteModeUnrestricted - без штрафа x10000 за
// сегменты с запретом проезда.

struct Hop;

// Режим маршрутизатора (аргумент mode)
enum : int32 {
    kRouteModeRestricted   = 0, // сегменты с запретом проезда штрафуются
    kRouteModeUnrestricted = 1
};

// 0x409AD0 - стоимость проезда дороги по направлению dir (0 - от
// mStartNode, 1 - от mEndNode), с кэшем в road->mRouteCost[dir + 2*mode].
double RoadRouteCost(int32 mode, dRoad* road, int32 dir);

// 0x402740 - a раньше b вдоль общей дороги.
uint8 PositionPrecedes(const PositionId& a, PositionId b);

// 0x409BF0 - взвешенная длина участка дороги между a и b (узловые
// позиции приводятся к концам дороги).
double RoadLengthBetweenPositions(int32 mode, dRoad* road, PositionId a, PositionId b);

// 0x485A20 - стоимость маршрута между узлами; *out = 0 для from == to.
void RouteCostBetweenNodes(int32 mode, int32 fromNodeId, int32 toNodeId, double* out);

// 0x486BA0 - стоимость маршрута между позициями.
void RouteCostBetweenPositions(int32 mode, PositionId from, PositionId to, double* out);

// 0x485C50 - рекурсивна: маршрут hop'ов от from до to, в *cost -
// его стоимость (DBL_MAX - недостижимо).
std::vector<Hop> TraceRouteBetweenPositions(int32 mode, PositionId from, PositionId to, double* cost);

// 0x484A30 - бит 0 Hop::mFlags = дорога
// hop'а проходится от mEndNode к mStartNode; нарушенная цепочка - дамп и
// фатальный ассерт.
void NormalizeRouteHopDirections(std::vector<Hop>* hops);

// 0x487690 - перестроить маршрут записи от её
// позиции до dest (режим 0) и заново спроецировать запись на маршрут.
void RetracePlayerToPosition(PlayerId player, PositionId dest);
