#include "game/vrstate/VrStateMod.h"

#include "core/Log.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"

#include <cstring>

// 0x5E46D0 - копия имени, пустой список экземпляров
VrStateMod::VrStateMod(const char* name) {
    mName = new char[strlen(name) + 1];
    strcpy(mName, name);
}

// 0x5E4790 - освобождает только копию имени: mRecords - лишь ссылки, владелец - mClassBlocks
VrStateMod::~VrStateMod() {
    delete[] mName;
}

// 0x5E4860
void VrStateMod::ClearRecords() {
    memset(mRecords, 0, sizeof(mRecords));
}

// 0x5E47E0 - положить запись в первый свободный слот, вернуть mLoadState
int VrStateMod::AttachObj(VrStateObj* rec) {
    int idx = 0;
    for (VrStateObj** i = mRecords; *i; ++i) {
        if (++idx >= 1000) {
            LogError("Objects attached to regclass too match", nullptr);
        }
    }
    mRecords[idx] = rec;
    rec->mModule  = this;
    return mLoadState;
}

// 0x5E4820 - убрать запись из списка (найти по указателю)
int VrStateMod::DetachObj(VrStateObj* rec) {
    int idx = 0;
    for (VrStateObj** i = mRecords; *i != rec; ++i) {
        if (++idx >= 1000) {
            return 0;
        }
    }
    mRecords[idx] = nullptr;
    rec->mModule  = nullptr;
    return 1;
}

// 0x5E49D0 - активировать модуль (2->1) и подгрузить незакреплённые экземпляры
void VrStateMod::LoadAll(ModuleRegistry* reg) {
    if (mLoadState == kLoadStateInactive) {
        mLoadState = kLoadStateActive;
        if (reg->mLoadCb) {
            for (int i = 0; i < 1000; ++i) {
                VrStateObj* rec = mRecords[i];
                if (rec && (rec->mFlags & VrStateObj::kFlagPinned) == 0) {
                    rec->StreamByBudget(reg);
                }
            }
        }
    }
}

// 0x5E4A20 - деактивировать модуль: выгрузить все экземпляры, 1->2
void VrStateMod::UnloadAll(ModuleRegistry* reg) {
    if (mLoadState == kLoadStateActive) {
        if (reg->mUnloadCb) {
            for (int i = 0; i < 1000; ++i) {
                if (mRecords[i]) {
                    mRecords[i]->Unload(reg);
                }
            }
        }
        mLoadState = kLoadStateInactive;
    }
}
