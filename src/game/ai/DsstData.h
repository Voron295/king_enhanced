#pragma once

#include "core/common.h"    // int32
#include "game/road/Road.h" // PositionId по значению

#include <vector>

// Цель маршрута записи игрока, элемент AI_Player::mDests (тег под-блока "DSST"
// в потоке состояния). Вектор отсортирован по mFlag, не больше одной цели на
// флаг; маршрут строится к back().
struct DsstData {
    // Значения mFlag; погоня старше обычной цели
    enum : int32 {
        kDestTravel = 1,
        kDestChase  = 2
    };

    PositionId mPosition; // +0x00 - цель маршрута (32 байта)
    int32 mFlag {};       // +0x20 - вид цели, ключ сортировки

    // 0x471D80 - 36 байт в поток.
    void WriteInetData(std::vector<char>* out);

    // 0x471E80 - те же 36 байт в том же порядке.
    void ReadInetData(char** data);
};
