#pragma once
#include "core/common.h"

struct TownOrder;

// Точка города на дорожной сети.
struct TownNode {
    // Флаги точки, как их составляет разборщик по символам записи.
    enum Flags {
        kUnload = 0x01, // unload - точка разгрузки (иначе точка погрузки)
        kHidden = 0x02, // hidden
        kFuel   = 0x04, // fuel
        kDummy  = 0x08, // dummy  - точка ни на что не влияет
    };

    int32 mNodeId {-1}; // индекс узла в gNodes (-1 = имя не нашлось)
    int32 mFlags {};    // маска Flags
    // Два слота заказов. Разборщик их только зануляет, владеет ими job
    // formOrders: истёкший заказ он удаляет и обнуляет слот, а пустой заполняет
    // через fillTownOrder. kUnload и kDummy запрещают генерацию.
    TownOrder* mOrders[2] {};

    // 0x40F980
    TownNode() = default;
};
