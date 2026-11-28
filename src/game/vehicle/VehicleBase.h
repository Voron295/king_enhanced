#pragma once
#include "core/SelfListItem.h"

// Пустой наследник SelfListItem под глобальный список машин gVehicleListHead
// (vtable 0x64F4BC). Собственных полей и деструктора нет.
class VehicleBase : public SelfListItem {
public:
    // 0x5418F0
    explicit VehicleBase(ListItem** head);
};
