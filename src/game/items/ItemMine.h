#pragma once
#include "game/items/ItemTrap.h"

class TheGame;

// Класс записи 1 - мина. Таблицы 0x6500E4 / 0x650098.
class ItemMine : public ItemTrap {
public:
    ItemMine(TheGame* game, BlockBase* container, BlockBase* anmObj);

    // Слот 5, 0x573B00 - сработавшая мина тикает секунду, затем состояние 3.
    void OnWorld() override;
};
