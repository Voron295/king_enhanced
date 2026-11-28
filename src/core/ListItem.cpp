#include "core/ListItem.h"

#include "core/ListItemInternal.h"

ListItem* ListItem::Reset() {
    mPrev = nullptr;
    mNext = nullptr; // mHeadPtr не трогается
    return this;
}

ListItem* ListItem::Unlink() {
    if (mNext) {
        mNext->mPrev = mPrev;
    }
    ListItem* oldPrev = mPrev;
    if (mPrev) {
        mPrev->mNext = mNext;
    }
    mPrev = nullptr;
    mNext = nullptr;
    return oldPrev;
}

// 0x592D20
ListItem* ListItem::PutOnHead(ListItem* other) {
    if (!other) {
        return this;
    }
    if (mNext || mPrev) {
        ListFatal("ListItem::put_on_head():this==NULL||next!=NULL||prev!=NULL");
    }
    ListItem* tail = other;
    while (tail->mPrev) {
        tail = tail->mPrev;
    }
    tail->mPrev = this;
    mNext       = tail;
    return this;
}

// 0x592D70
ListItem* ListItem::PutOnTail(ListItem* other) {
    if (!other) {
        return this;
    }
    if (mNext || mPrev) {
        ListFatal("ListItem::put_on_tail():this==NULL||next!=NULL||prev!=NULL");
    }
    ListItem* tail = other;
    while (tail->mNext) {
        tail = tail->mNext;
    }
    tail->mNext = this;
    mPrev       = tail;
    return this;
}
