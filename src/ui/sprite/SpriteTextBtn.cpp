#include "SpriteTextBtn.h"

#include "platform/Events.h"

// 0x5BFBE0 - выбор кликом: снять kStateActive и kStateMouseDown со всех соседей по цепочке
// (назад по mPrev и вперёд по mNext), затем выставить их себе
int SpriteTextBtn::ProcessEvent(int eventId, int x, int y) {
    if (eventId == platform::kEvLButtonDown) {
        if (mIsDisabled) {
            return platform::kEvLButtonDown;
        }
        for (Sprite* i = static_cast<Sprite*>(mPrev); i; i = static_cast<Sprite*>(i->mPrev)) {
            i->mStateFlags &= ~(kStateActive | kStateMouseDown);
        }
        for (Sprite* j = static_cast<Sprite*>(mNext); j; j = static_cast<Sprite*>(j->mNext)) {
            j->mStateFlags &= ~(kStateActive | kStateMouseDown);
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

// 0x5BFB50 - выбор по Enter: снять kStateActive у соседей по цепочке, выставить себе
int SpriteTextBtn::KeyPressed(int keyId, int flags) {
    if (!flags && keyId == 13) {
        if (mIsDisabled) {
            return 13;
        }
        for (Sprite* i = static_cast<Sprite*>(mPrev); i; i = static_cast<Sprite*>(i->mPrev)) {
            i->mStateFlags &= ~kStateActive;
        }
        for (Sprite* j = static_cast<Sprite*>(mNext); j; j = static_cast<Sprite*>(j->mNext)) {
            j->mStateFlags &= ~kStateActive;
        }
        mStateFlags |= kStateActive;
        return mSpriteId | kEventHandled;
    }
    return keyId;
}
