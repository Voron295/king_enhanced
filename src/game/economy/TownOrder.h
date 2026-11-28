#pragma once
#include "core/common.h"

// Сырой заказ на доске города. Живёт в слоте TownNode::mOrders, пока не
// истечёт mExpireTime - тогда его сносит formOrders обычным `delete`
// (деструктор обязан остаться тривиальным). Тот же тип - груз контейнера
// Present::mCargo (mExpireTime = 0, mBaseValue - длина маршрута * 0.1).
struct TownOrder {
    int32 mMerchId;     // индекс груза в gMerchandises
    int32 mMerch2Id;    // второй груз (-1 = нет)
    int32 mMerchSwapped;
    int32 mDestTownId;  // город назначения
    double mExpireTime; // срок жизни заказа на доске
    // Время/дистанция, не деньги: у заказа доски
    // `AI_Town::mRouteDistanceCache[mDestTownId] * 0.1` - кеш расстояний города,
    // не живая трассировка.
    double mBaseValue;
};
