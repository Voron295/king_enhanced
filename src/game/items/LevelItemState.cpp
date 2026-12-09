#include "game/items/LevelItemState.h"

#include "game/core/TheGame.h"
#include "game/items/VrItems.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "net/InetMessage.h"
#include "ui/menu/MenuControls.h"

namespace {

// 0x5691E0 (блок 0x3C1) / 0x568F90 (блок 0x3C3) - записать пару {vrId, value} в
// реплей блоком msgType.
void RecordItemState(int32 msgType, int32 vrId, int32 value) {
    if (gMenuControls->GetRecordPlayState() == kRecordOn) {
        InetMessage msg;
        int32 payload[2];
        payload[0] = vrId;
        payload[1] = value;
        msg.AddDataBlock(msgType, payload, static_cast<int32>(sizeof(payload)));
        gTheGame->SendMsgToAllPlayers(&msg);
    }
}

} // namespace

void SetPoliceAmbushObject(uint32 objId, int32 value) {
    VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(static_cast<int32>(objId + 2000));
    if (!obj) {
        return;
    }
    if (obj->mPayload) {
        static_cast<ItemSpawnRecord*>(obj->mPayload)->mState = value;
    }
    ItemPin* const pin = static_cast<ItemPin*>(obj->mSpawned);
    if (pin) {
        pin->SetState(value);
        RecordItemState(kNetMsgPinState, pin->mVrIndex, value ^ 1);
        RecordItemState(kNetMsgPinState, pin->mVrIndex, value);
    }
}

void SetMafiaAmbushObject(uint32 objId, int32 value) {
    VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(static_cast<int32>(objId + 1000));
    if (obj && obj->mPayload) {
        static_cast<ItemSpawnRecord*>(obj->mPayload)->mState = value;
        ItemMine* const mine                                 = static_cast<ItemMine*>(obj->mSpawned);
        if (mine) {
            mine->SetState(value);
        }
    }
}

void RecoverLevelObject(uint32 objectId) {
    VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(static_cast<int32>(objectId + 4000));
    if (!obj) {
        return;
    }
    if (obj->mPayload) {
        static_cast<ItemSpawnRecord*>(obj->mPayload)->mState = 0;
    }
    ItemBenzo* const benzo = static_cast<ItemBenzo*>(obj->mSpawned);
    if (benzo) {
        RecordItemState(kNetMsgBenzoState, benzo->mVrIndex, benzo->GetBlownMask());
        benzo->SetBlownMask(0);
        RecordItemState(kNetMsgBenzoState, benzo->mVrIndex, 0);
    }
}
