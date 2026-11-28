#pragma once
#include "core/common.h"

// Grid-узел сетки, хранится в mNodeArray[i]. Координаты - целые с шагом 128
// (row << 7 / col << 7), беззнаковые; index присваивается при создании (mNodeCount++)
struct MarineRoamNode {
    uint32 mGridX {};       // row << 7
    uint32 mGridY {};       // col << 7
    uint16 mIndex {0xFFFF}; // порядковый индекс узла в VB/IB

    // 0xFFFF - узел ещё не в массиве
    MarineRoamNode() = default;
};
