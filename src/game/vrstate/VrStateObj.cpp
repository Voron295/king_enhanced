#include "game/vrstate/VrStateObj.h"

#include "core/Log.h"
#include "game/ai/Player.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateMod.h"
#include "graphics/DisplayState.h"
#include "io/CfbStream.h"

static int32 gLastTexSize = 0; // 0x720950

// 0x5E45E0 - имя не сохраняется, только id и обнуление полей
VrStateObj::VrStateObj(int32 id) {
    mState       = kStateUnloaded;
    mId          = id;
    mFlags       = 0;
    mModule      = nullptr;
    mMemSize     = 0;
    mPayloadSize = 0;
    mPayload     = nullptr;
    mSpawned     = nullptr;
}

// 0x5E46C0
VrStateObj::~VrStateObj() {
    operator delete(mPayload);
}

// 0x5E4880 - подгрузить экземпляр, если модуль активен и хватает бюджета
void VrStateObj::StreamByBudget(ModuleRegistry* reg) {
    if (mModule->mLoadState != VrStateMod::kLoadStateInactive && mState == kStateDeferred) {
        if (reg->mLoadCb) {
            if (reg->mMemBudget < mMemSize) {
                reg->mLoadCb(this, 0); // не хватает бюджета
            } else {
                if (mSpawned) {
                    WriteDebugWarning("index=", mId);
                    LogError("in load : objct!=NULL", nullptr);
                }
                mState = kStateLoaded;
                reg->mMemBudget -= mMemSize;
                gLastTexSize = gD3DTexSize;
                reg->mLoadCb(this, 1); // загрузка
                if (mMemSize) {
                    ++gTexOpCounter;
                }
            }
        }
    }
}

// 0x5E4950 - выгрузить экземпляр: вернуть память в бюджет, дёрнуть callback
void VrStateObj::Unload(ModuleRegistry* reg) {
    if (mState == kStateLoaded && reg->mUnloadCb) {
        mState = kStateDeferred;
        reg->mMemBudget += mMemSize;
        gLastTexSize = gD3DTexSize;
        reg->mUnloadCb(this, 0);
        if (mMemSize) {
            --gTexOpCounter;
        }
    }
}

// 0x5E4610 - прочитать дескриптор из потока (4-байтовый размер + данные)
void VrStateObj::ReadPayload(CfbStream* stream) {
    int size;
    stream->Read(&size, 4);
    operator delete(mPayload);
    if (size == VehicleStateRecord::kSavedSize && VehicleStateRecord::IsRecordOfObject(mId)) {
        // Запись машины в памяти шире сохранённой на размер указателя владельца
        mPayloadSize = sizeof(VehicleStateRecord);
        mPayload     = operator new(sizeof(VehicleStateRecord));
        uint32 ownerSlot;
        stream->Read(mPayload, VehicleStateRecord::kSavedFieldSize);
        stream->Read(&ownerSlot, sizeof(ownerSlot));
        static_cast<VehicleStateRecord*>(mPayload)->mPlayerId = gPlayersPool.end();
        mState                                                = kStateDeferred;
        return;
    }
    mPayloadSize = size;
    if (size == 0) {
        mPayload = nullptr;
    } else {
        mPayload = operator new(size);
        stream->Read(mPayload, size);
    }
    mState = kStateDeferred;
}

// 0x5E4680 - записать дескриптор в поток (4-байтовый размер + данные)
void VrStateObj::WritePayload(CfbStream* stream) {
    if (mPayloadSize == sizeof(VehicleStateRecord) && VehicleStateRecord::IsRecordOfObject(mId)) {
        const int32 savedSize  = VehicleStateRecord::kSavedSize;
        const uint32 ownerSlot = 0;
        stream->Write(&savedSize, 4);
        stream->Write(mPayload, VehicleStateRecord::kSavedFieldSize);
        stream->Write(&ownerSlot, sizeof(ownerSlot));
        return;
    }
    int size = mPayloadSize;
    stream->Write(&size, 4);
    stream->Write(mPayload, size);
}
