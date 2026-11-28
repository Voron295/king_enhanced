#pragma once
#include "core/common.h"

class FfbEffect;

// Узел списка gFfbEffectList (new 0xC)
struct FfbEffectNode {
    FfbEffectNode* mPrev;
    FfbEffectNode* mNext;
    FfbEffect* mEffect;
};

// Список указателей с головой и хвостом. Первое поле - vptr таблицы оригинала
// 0x650328, виртуальных вызовов по нему нет
class FfbEffectList {
public:
    // 0x592F30 - дописать эффект в хвост
    void PushBack(FfbEffect* effect);
    // 0x577F10 - Release интерфейса и delete каждого эффекта, затем Clear
    void DeleteAll();
    // 0x592E80 - удалить узлы, обнулить голову и хвост
    void Clear();

private:
    const void* mVtable {};  // 0x00
    FfbEffectNode* mHead {}; // 0x04
    FfbEffectNode* mTail {}; // 0x08
};

// 0x6F3530 - созданные эффекты
extern FfbEffectList gFfbEffectList;
