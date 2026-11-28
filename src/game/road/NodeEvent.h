#pragma once
#include "core/common.h"
#include "math/dVector3.h"

#include <stddef.h>
#include <vector>

// Событие узла дорожной сети - запись `nodeevent` файлов ENV/mod_*.sch.
// Отдельного разборщика нет: запись собирает диспетчер LoadAiWorldSchemeFile и
// вешает готовый объект на dNode::mNodeEvent узла, найденного по имени.
//
// Форма записи (оракул - расшифрованные ENV/mod_*.sch, tools/sch_tool):
//   ( nodeevent  BORDERAB    STATEBORDER    "border_ab"      ALL   "" )
//   ( nodeevent  BASE06LEFT  UNCONDITIONAL  "store_06_left"  WEST  "<текст>" )
// Элемент [1] (ключ записи) загрузчик не читает вовсе - берутся Nth 2..5.
class NodeEvent {
public:
    // Тип события - маска: STATEBORDER взводит бит 4, UNCONDITIONAL
    // не ставит ничего (остаётся ноль конструктора). Неизвестное слово -
    // фатальный лог "Unknown node event type" (Ai_main.cpp:3518).
    enum Type {
        kStateBorder = 0x10, // пересечение границы региона
    };

    // Направление проезда, при котором событие срабатывает.
    enum Direction {
        kAll   = 0,
        kNorth = 1,
        kSouth = 2,
        kEast  = 3,
        kWest  = 4,
    };

    int32 mType {}; // маска Type
    // Значение ставит каждая ветка разбора направления, неизвестное направление
    // фатально.
    int32 mDirection {}; // Direction
    // Единичный вектор направления (NORTH {0,1,0} / SOUTH {0,-1,0} /
    // EAST {1,0,0} / WEST {-1,0,0}); у ALL разбор его не пишет - остаётся нулевым.
    dVector3 mDir {};
    // Время последнего показа подсказки (onNodePass показывает её не
    // чаще раза в 8 с).
    double mLastShownTime {};
    std::vector<char> mMessage; // текст подсказки (5-й элемент записи)

    // 0x414280
    NodeEvent() = default;
};
