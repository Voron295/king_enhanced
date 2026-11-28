#include "game/vehicle/carv/CarVFailureTimerList.h"

#include "core/GameClock.h"
#include "game/vehicle/carv/CarVFailureTimer.h"

// 0x4EB440
CarVFailureTimerList* CarVFailureTimerList::Reset() {
    mOwner = nullptr;
    mHead  = nullptr;
    return this;
}

// 0x4EB450
CarVFailureTimer* CarVFailureTimerList::AddTimer(float period, int kind) {
    return new CarVFailureTimer(&mHead, period, mOwner, kind);
}

// Узел по его звену; вырожденный хэндл (звено == 4) даёт нулевой узел - его ловит проверка
// у вызывателя.
static CarVFailureTimer* NodeFromLink(ListItem* link) {
    return static_cast<CarVFailureTimer*>(link);
}

// 0x4EB4B0
void CarVFailureTimerList::Tick() {
    float tick = (float)GetGameTickCount();
    if (!mHead) {
        return;
    }
    CarVFailureTimer* node = NodeFromLink(mHead);
    if (!node) { // link == 4 - вырожденный хэндл
        return;
    }
    while (true) {
        node->Tick(tick);
        ListItem* next = node->mNext;
        if (!next) {
            break;
        }
        node = NodeFromLink(next);
        if (!node) {
            break;
        }
    }
}
