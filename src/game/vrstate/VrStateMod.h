#pragma once
#include "core/DoubleLinkedNode.h"
#include "core/common.h"

class ModuleRegistry;
class VrStateObj;

// Узел-модуль ("vrStateMod"): группирует до 1000 экземпляров одного 2-символьного модуля
class VrStateMod : public DoubleLinkedNode {
public:
    // Значения mLoadState
    enum : int32 {
        kLoadStateActive   = 1,
        kLoadStateInactive = 2
    };

    VrStateObj* mRecords[1000] {};       // экземпляры по obj-индексу
    int32 mLoadState {kLoadStateInactive};
    char* mName;                         // 2-символьный код модуля

    VrStateMod(const char* name);        // 0x5E46D0
    ~VrStateMod() override;              // 0x5E4790
    void ClearRecords();                 // 0x5E4860 обнулить mRecords
    int AttachObj(VrStateObj* rec);      // 0x5E47E0 в первый пустой слот
    int DetachObj(VrStateObj* rec);      // 0x5E4820 убрать из mRecords
    void LoadAll(ModuleRegistry* reg);   // 0x5E49D0 активировать модуль
    void UnloadAll(ModuleRegistry* reg); // 0x5E4A20 деактивировать модуль
};
