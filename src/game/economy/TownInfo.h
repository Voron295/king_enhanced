#pragma once

#include "core/common.h" // int32
#include "game/ai/PlayerId.h"
#include "game/economy/OrderInfo.h"
#include "math/Vector3.h"

#include <stddef.h>
#include <vector>

// Снимок города для правой панели HUD: собственные заказы города и до четырёх
// встречных. Вызыватель заводит снимок локалью и зануляет всё, кроме
// mName/mTownId, наполнитель их переписывает.
struct TownInfo {
    const char* mName {}; // AI_Town::mDisplayName
    int32 mTownId {};     // AI_Town::mTownId
    Vector3 mPos;         // координаты города
    std::vector<OrderInfo> mOrders;
    // Наполнитель кладёт сюда mOrders.size() и mOrders.begin() - вызыватель
    // перебирает заказы по этой паре, а не по вектору
    int32 mOrderCount {};
    OrderInfo* mOrderData {};
    int32 mFlags {}; // AI_Town::mFlags

    TownInfo() = default;
};

// 0x4411E0 - снимок города с VR-индексом townVrIndex.
void GetTownInfo(PlayerId player, int32 townVrIndex, TownInfo* out);
