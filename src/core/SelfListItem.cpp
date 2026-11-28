#include "core/SelfListItem.h"

#include "core/ListItemInternal.h"
#include "io/GameFile.h"

// 0x592C90 - снять звено с головы, если голова указывает именно на него (замена - mPrev, при пустом -
// mNext), затем Unlink(). Голову чинить до расцепления: после Unlink mPrev/mNext уже обнулены
SelfListItem::~SelfListItem() {
    ListItem* const link = this;
    ListItem** head      = link->mHeadPtr;
    if (*head == link) {
        ListItem* replacement = link->mPrev;
        if (!replacement) {
            replacement = link->mNext;
        }
        *head = replacement;
    }
    link->Unlink();
}

// 0x592BE0
SelfListItem::SelfListItem(ListItem** head, int onTail) {
    ListItem* link = this;
    link->Reset();
    if (!head) {
        ListFatal("SelfListItem() : begin==NULL");
    }
    if (*head) {
        if (onTail) {
            link->PutOnTail(*head);
        } else {
            *head = link->PutOnHead(*head);
        }
    } else {
        *head = link;
    }
    link->mHeadPtr = head;
}

// 0x592CC0
void SelfListItem::LinkBefore(ListItem** head) {
    if (!head) {
        return;
    }
    ListItem* link = this;
    link->Unlink();
    if (*head) {
        ListItem* oldPrev = (*head)->mPrev;
        if (oldPrev) {
            oldPrev->mNext = link;
        }
        link->mPrev    = (*head)->mPrev;
        (*head)->mPrev = link;
        link->mNext    = *head;
    }
    *head          = link;
    link->mHeadPtr = head;
}

// 0x592B90
SelfListItem::SelfListItem(ListItem** head) {
    ListItem::Reset();
    LinkBefore(head);
}
