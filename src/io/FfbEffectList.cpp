#include "io/FfbEffectList.h"

#include "io/FfbEffect.h"

FfbEffectList gFfbEffectList; // 0x6F3530

void FfbEffectList::PushBack(FfbEffect* effect) {
    FfbEffectNode* const node = new FfbEffectNode;
    node->mPrev               = nullptr;
    node->mNext               = nullptr;
    node->mEffect             = effect;
    if (!mHead) {
        mTail = node;
        mHead = node;
        return;
    }
    if (mTail) {
        node->mPrev = mTail;
        node->mNext = mTail->mNext;
        if (mTail->mNext) {
            mTail->mNext->mPrev = node;
        }
        mTail->mNext = node;
    }
    mTail = node;
}

void FfbEffectList::DeleteAll() {
    for (FfbEffectNode* node = mHead; node;) {
        FfbEffectNode* const next = node->mNext;
        platform::FfbReleaseEffect(node->mEffect->GetEffect());
        delete node->mEffect;
        node = next;
    }
    Clear();
}

void FfbEffectList::Clear() {
    for (FfbEffectNode* node = mHead; node;) {
        FfbEffectNode* const next = node->mNext;
        delete node;
        node = next;
    }
    mTail = nullptr;
    mHead = nullptr;
}
