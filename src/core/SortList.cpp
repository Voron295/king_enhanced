#include "core/SortList.h"

#include <initializer_list>

// 0x60F330 - слить hot в cold; обе стороны отсортированы по убыванию ключа,
// результат - одно кольцо в cold. Переносит не по одному элементу, а пробегами:
// идём по cold, пока его ключ выше ключа текущего hot-элемента i; как только cold
// "просел" - собираем подряд идущие hot-элементы, которые должны встать перед
// cold, и вставляем одним куском.
// Позиция вставки у двух выходов разная. Исчерпался cold - остаток hot идёт
// перед головой, то есть в хвост кольца, голова не меняется. Исчерпался hot -
// остаток идёт перед текущим cold, и если cold был головой, головой становится
// пробег.
// NaN-ключ уходит в ветку "cold <= i"
void SortList::MergeHot(KeyFn key) {
    SortListNode* const hot = mHot;
    mChurn                  = 0;
    if (!hot) {
        return;
    }
    SortListNode* cold = mCold;
    if (!cold) {
        mHot  = nullptr;
        mCold = hot;
        return;
    }

    SortListNode* const coldLast = cold->mPrev;
    SortListNode* const hotLast  = hot->mPrev;

    SortListNode* i = hot;
    for (;;) {
        while (key(cold) > static_cast<double>(key(i))) {
            if (cold == coldLast) {
                SpliceBefore(i, hotLast, mCold);
                mHot = nullptr;
                return;
            }
            cold = cold->mNext;
        }
        // Первый hot-элемент после пробега; nullptr - hot исчерпан
        SortListNode* next = nullptr;
        for (SortListNode* e = i; e != hotLast;) {
            SortListNode* const n = e->mNext;
            if (key(cold) > static_cast<double>(key(n))) {
                next = n;
                break;
            }
            e = n;
        }
        if (cold == mCold) {
            mCold = i;
        }
        if (!next) {
            SpliceBefore(i, hotLast, cold);
            mHot = nullptr;
            return;
        }
        SpliceBefore(i, next->mPrev, cold);
        i = next;
    }
}

// 0x60F630 (узел треугольника) и 0x6136A0 (узел ребра) - отвязать элемент от
// того подсписка, где он лежит, и замкнуть его в кольцо-одиночку: это признак
// "элемент не в списке".
SortListNode* SortList::Unlink(SortListNode* node) {
    SortListNode* const cold = mCold;
    SortListNode* const hot  = mHot;

    // Кольцо подсписка вырождено: {голова, node} либо {node}
    for (SortListNode** const head : {&mCold, &mHot}) {
        SortListNode* const first = *head;
        if (first && first->mNext == node && first->mPrev == node) {
            if (first == node) {
                *head = nullptr;
            } else {
                first->mPrev = first;
                first->mNext = first;
            }
            node->mPrev = node;
            node->mNext = node;
            return node;
        }
    }

    // Кольцо из трёх и более элементов; голова сдвигается на следующий
    if (cold == node) {
        mCold = node->mNext;
    }
    if (hot == node) {
        mHot = node->mNext;
    }
    SortListNode* const next = node->mNext;
    SortListNode* const prev = node->mPrev;
    next->mPrev              = prev;
    prev->mNext              = next;
    node->mPrev              = node;
    node->mNext              = node;
    return node;
}

// 0x60F9B0
int SortList::IsEmpty() {
    return !mCold && !mHot;
}
