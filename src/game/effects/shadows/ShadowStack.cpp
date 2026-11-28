#include "game/effects/shadows/ShadowStack.h"

#include "core/Log.h"

// --- ShadowStack ---

// 0x579760
ShadowStack::ShadowStack() {
    mShadows = new ShadowStackItem[kCapacity];
    mCount   = 0;
}

// 0x5797E0
ShadowStack::~ShadowStack() {
    mCount = 0;
    delete[] mShadows;
}

// 0x579810
int ShadowStack::IsEmpty() const {
    return mCount == 0;
}

// 0x579820 - при переполнении тень теряется с варнингом в лог
ShadowStackItem* ShadowStack::AddShadow() {
    if (mCount >= kCapacity) {
        WriteDebugWarning("Shadow stack overflow", 0);
        return nullptr;
    }
    return &mShadows[mCount++];
}

// 0x579860
ShadowStackItem* ShadowStack::RemoveShadow() {
    if (mCount == 0) {
        return nullptr;
    }
    return &mShadows[--mCount];
}
