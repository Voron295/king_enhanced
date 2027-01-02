#pragma once
#include "core/common.h"
#include "game/effects/shadows/ContactShadowMesh.h"

#include <deque>

// Тени кадра - член блока BlockShadowObj; элементы переиспользуются между кадрами
class ContactShadowList {
public:
    // 0x579820 - занять элемент под новую тень
    ContactShadowMesh& Add();
    // 0x579860 - снять последний
    void RemoveLast();

    int32 GetCount() const { return mCount; }
    ContactShadowMesh& Get(int32 index) { return mShadows[static_cast<size_t>(index)]; }
    void Clear() { mCount = 0; }

private:
    std::deque<ContactShadowMesh> mShadows;
    int32 mCount {};
};
