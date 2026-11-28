#pragma once
#include "core/SortListNode.h"
#include "core/common.h"

// Контейнер сортированного списка адаптивной сетки: два кольцевых подсписка
// (cold - накопленный, hot - входной буфер) и счётчик вставок, по которому hot
// сливается в cold. Элементы - наследники SortListNode; головы хранятся узлами,
// типизированные списки моря и террейна приводят их к своим элементам.
struct SortList {
    using KeyFn = float (*)(const SortListNode*);

    SortListNode* mCold = nullptr;
    SortListNode* mHot  = nullptr;
    uint32 mChurn       = 0;

    // Слить hot в cold; оба подсписка отсортированы по убыванию key
    void MergeHot(KeyFn key);
    // Отвязать узел от его подсписка и замкнуть в кольцо-одиночку
    SortListNode* Unlink(SortListNode* node);
    int IsEmpty();
};
