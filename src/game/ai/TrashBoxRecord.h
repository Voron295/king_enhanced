#pragma once
#include "core/common.h"
#include "game/scheme/SchemeValue.h"

#include <stddef.h>
#include <vector>

// etrashboxes.sch - реестр неуправляемых объектов на дороге: припаркованные
// машины, цистерны, контейнеры и дорожная техника. Запись связывает
// scheme-имя с gTechDataAdd по имени узла:
//     ( vehicle <scheme-имя> "<имя узла>" <вариант> <род> )
// Файл необязателен: без него реестр остаётся пустым без диагностики.
class TrashBoxRecord {
public:
    // Род объекта (mKind).
    enum Kind {
        kParked    = 1, // parked    - припаркованная машина
        kFuel      = 2, // fuel      - цистерна
        kContainer = 3, // container - контейнер
        kRoadwork  = 4, // roadwork  - дорожная техника
    };

    TrashBoxRecord() = default;

    SchemeValue mSchemeName;     // 0x04  символ-идентификатор (PARKED_X, KATOK, ...)
    std::vector<char> mTechName; // 0x10  имя узла - ключ поиска в gTechDataAdd
    int32 mKind {-1};            // 0x1C  Kind
    int32 mTechIndex {-1};       // 0x20  индекс записи gTechDataAdd
    int32 mColorId {-1};         // 0x24  номер варианта окраски
    // Сколько экземпляров объекта живо в мире; вес случайного выбора -
    // 0.75^mLiveCount.
    int32 mLiveCount {}; // 0x28
};

inline std::vector<TrashBoxRecord*> gTrashBoxes; // 0x68D0D8

// 0x42F720 - прочитать etrashboxes.sch каталога уровня.
void LoadTrashBoxesFromScheme();
