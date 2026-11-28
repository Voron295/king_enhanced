#include "SpriteScrollElement.h"

#include "platform/Events.h"

// 0x5BFBE0
int SpriteScrollElement::ProcessEvent(int eventId, int x, int y) {
    if (eventId == platform::kEvLButtonDown) {
        if (mIsDisabled) {
            return platform::kEvLButtonDown;
        }

        // Сбросить биты активности и нажатия у всех соседних элементов
        for (Sprite* i = static_cast<Sprite*>(mPrev); i; i = static_cast<Sprite*>(i->mPrev)) {
            i->mStateFlags &= ~(kStateActive | kStateMouseDown);
        }
        for (Sprite* i = static_cast<Sprite*>(mNext); i; i = static_cast<Sprite*>(i->mNext)) {
            i->mStateFlags &= ~(kStateActive | kStateMouseDown);
        }

        mStateFlags |= kStateActive | kStateMouseDown;
        return mSpriteId | kEventHandled;
    }

    if (eventId == platform::kEvLButtonUp) {
        mStateFlags &= ~kStateMouseDown;
        return kEventHandled;
    }

    return eventId;
}
