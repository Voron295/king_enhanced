#include "game/scheme/SchemeItem.h"

#include "core/Log.h"
#include "game/scheme/SchemeInterpreter.h"

#include <new>

// Выделение value-объектов Scheme: обычная куча

void* SchemeCollectablePool_Alloc(uint32 size) {
    return ::operator new(size);
}

void SchemeCollectablePool_Free(void* block) {
    ::operator delete(block);
}

void* SchemeNumberPool_Alloc(uint32 size) {
    return ::operator new(size);
}

void SchemeNumberPool_Free(void* block) {
    ::operator delete(block);
}

// 0x4A7910 - общий default у всех value-классов и портов ("значение не применимо",
// ошибка эвалуатора 0x1D). Зовёт его только эвалуатор, который в игре не исполняется.
void SchemeItem::Apply(SchemeInterpreter* interp) {
    (void)interp;
    LogError("SchemeItem::Apply", "unreachable slot 2");
}

// Вставка в интрузивный GC-список перед часовым interp->mGcTail.
SchemeCollectable::SchemeCollectable(SchemeInterpreter* interp) {
    SchemeCollectable* tail = &interp->mGcTail;
    mGcPrev                 = tail->mGcPrev;
    mGcNext                 = tail;
    mGcPrev->mGcNext        = this;
    tail->mGcPrev           = this;
}

// Отцепление от GC-списка. Оба конца проверяются на null: у часовых один из них нулевой.
SchemeCollectable::~SchemeCollectable() {
    if (mGcPrev) {
        mGcPrev->mGcNext = mGcNext;
    }
    if (mGcNext) {
        mGcNext->mGcPrev = mGcPrev;
    }
}
