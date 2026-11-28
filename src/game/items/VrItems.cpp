#include "game/items/VrItems.h"

#include "game/ai/GameplayEvent.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/world/GameModule.h"
#include "math/Matrix.h"
#include "net/InetMessage.h"
#include "ui/menu/MenuControls.h"

#include <cstring>

int32 gMinesOff = 0; // 0x6F3410

// 0x569310
void RecordMineState(int32 vrId, int32 state) {
    if (gMenuControls->GetRecordPlayState() == kRecordOn) {
        InetMessage msg;
        int32 payload[2];
        payload[0] = vrId;
        payload[1] = state;
        msg.AddDataBlock(kNetMsgMineState, payload, static_cast<int32>(sizeof(payload)));
        gTheGame->SendMsgToAllPlayers(&msg);
    }
}
