#pragma once
#include "core/common.h"

// Интрузивное звено авто-линкующегося списка, база SelfListItem. Список хранит указатели на звено
// (подобъект ListItem), а не на объект: и голова, и mPrev/mNext соседей. Известные головы:
// gVehicleListHead (машины), gMovingBoxRegistry (движущиеся боксы), Car_V (таймеры отказов)
struct ListItem {
    ListItem* mPrev {};
    ListItem* mNext {};
    ListItem** mHeadPtr {}; // адрес головы, куда вписано звено

    // 0x592D10 - обнулить mPrev/mNext; mHeadPtr не трогает
    ListItem* Reset();
    // 0x592DE0 - расцепить звено (сшить соседей mPrev<->mNext), обнулить mPrev/mNext.
    // Возврат - прежний mPrev.
    ListItem* Unlink();

    // 0x592D20 - дописать себя в начало цепочки: пройти mPrev от other до конца и подцепиться туда.
    // Возврат this
    ListItem* PutOnHead(ListItem* other);
    // 0x592D70 - то же в конец цепочки по mNext. Оба требуют расцепленное звено, иначе
    // фатальная диагностика
    ListItem* PutOnTail(ListItem* other);
};
