#pragma once
#include "game/items/ItemTrap.h"

class TheGame;

// Класс записи 2 - шипы. Таблицы 0x650068 / 0x65001C.
class ItemPin : public ItemTrap {
public:
    ItemPin(TheGame* game, BlockBase* container, BlockBase* anmObj);
};
