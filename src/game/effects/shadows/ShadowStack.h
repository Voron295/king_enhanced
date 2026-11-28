#pragma once
#include "core/common.h"
#include "game/effects/shadows/ShadowStackItem.h"

// Стек теней - член блока BlockShadowObj; ёмкость фиксированная, элементы переиспользуются
// между кадрами
class ShadowStack {
public:
    static const int32 kCapacity = 50;

    ShadowStackItem* mShadows; // массив kCapacity элементов
    int32 mCount;

    ShadowStack();  // 0x579760
    ~ShadowStack(); // 0x5797E0

    // 0x579810
    int IsEmpty() const;
    // 0x579820 - занять элемент под новую тень; при переполнении варнинг и nullptr
    ShadowStackItem* AddShadow();
    // 0x579860 - снять последний; пустой стек -> nullptr
    ShadowStackItem* RemoveShadow();

    int32 GetCount() const { return mCount; }
    ShadowStackItem& GetShadow(int32 index) { return mShadows[index]; }
    void Clear() { mCount = 0; }
};
