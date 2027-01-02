#include "game/effects/shadows/ContactShadowList.h"

// 0x579820
ContactShadowMesh& ContactShadowList::Add() {
    if (static_cast<size_t>(mCount) == mShadows.size()) {
        mShadows.emplace_back();
    }
    return mShadows[static_cast<size_t>(mCount++)];
}

// 0x579860
void ContactShadowList::RemoveLast() {
    if (mCount != 0) {
        --mCount;
    }
}
