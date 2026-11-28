#pragma once
#include "core/common.h"

// Хендл города - позиция в реестре gTowns (имя типа - из строк самой игры).
// Default-ctor не объявлен: сентинела нет, все -1 на сайтах - явные.
struct TownId {
    int mId;

    explicit TownId(int id) { mId = id; }

    // Свободный выход в int: индексирование gTowns.
    operator int() const { return mId; }
};
