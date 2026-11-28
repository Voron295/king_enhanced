#pragma once
#include "core/common.h"

struct VertexRec;

// Grid-узел сетки, хранится по значению в mNodeArray; параллельно в
// mVertexDataArray[i] лежит VertexData вершины. На узел ссылаются не указателем,
// а через mIndexPtr - отдельный uint16 с индексом узла в mNodeArray: при компакции
// массива (RemoveNode) узел переезжает, index-ptr правится, и все ссылки остаются живы.
// Координаты беззнаковые
struct TerrainRoamNode {
    uint16* mIndexPtr;     // собственный индекс в mNodeArray
    VertexRec* mVertexRec; // активная геоморф-запись (0 - нет анимации)
    uint32 mGridX;
    uint32 mGridY;

    // 0x61B830 - mIndexPtr = новый uint16 с index, grid из пары, mVertexRec = 0.
    // Возвращает index-ptr
    uint16* Init(const uint32* gridPair, uint16 index);
};
