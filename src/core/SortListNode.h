#pragma once
#include "core/common.h"

// Узел интрузивного кольцевого двусвязного списка SortList, общий для моря (MarineRoamTriangle,
// MarineRoamEdge) и террейна (Greed, TerrainLod). Конструктор замыкает узел в кольцо-одиночку
struct SortListNode {
    SortListNode* mNext; // сосед вперёд (кольцо)
    SortListNode* mPrev; // сосед назад
    SortListNode() {
        mPrev = this;
        mNext = this;
    }
};

// Кольцевые примитивы SortList

// Вставить node перед pos (в кольце вставка перед головой = в хвост)
inline void LinkBefore(SortListNode* node, SortListNode* pos) {
    node->mNext       = pos;
    node->mPrev       = pos->mPrev;
    pos->mPrev->mNext = node;
    pos->mPrev        = node;
}

// Перенести диапазон [first..last] перед pos одним куском. Из своего кольца диапазон не вырезается:
// звено за last остаётся с висячим mPrev, и вызыватель обязан перезаписать эти связи следующим
// сплайсом либо бросить остаток кольца целиком
inline void SpliceBefore(SortListNode* first, SortListNode* last, SortListNode* pos) {
    SortListNode* const posPrev = pos->mPrev;
    first->mPrev                = posPrev;
    last->mNext                 = pos;
    posPrev->mNext              = first;
    pos->mPrev                  = last;
}
