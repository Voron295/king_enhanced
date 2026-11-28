#include "game/items/ItemRadar.h"

#include "game/ai/GameplayEvent.h"
#include "game/blocks/BlockRef.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/items/VrItems.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/world/GameModule.h"
#include "math/Matrix.h"
#include "ui/menu/MenuControls.h"

#include <cstring>

ItemRadar::ItemRadar(TheGame* game, BlockBase* container, BlockBase* anmObj)
    : ItemNode(game, container, anmObj, 100, 2.0f, 0, gIdentityMatrix, 1) {
}

// 0x573820
ItemRadar::~ItemRadar() {
    BlockAnmObj* const block = this;
    RadarSpawnRecord rec {};
    rec.mId = mRecordId;
    strncpy(rec.mBlockName, block->GetRoot()->mName, 31);
    strncpy(rec.mKeyName, mKeyName, 31);
    rec.mIsOutsidePlayback = gMenuControls->GetRecordPlayState() <= kRecordOn ? 1 : 0;
    mGame->mModuleRegistry.SetObjData(mRecordId, block->mModule->mModuleName, sizeof(rec), &rec);
}

// 0x5737A0. Сброс при !(mAlarmTime + 3.0 >= mTimePassed), то есть и при NaN.
void ItemRadar::Process() {
    if (!(mAlarmTime + 3.0 >= gTheGame->mTimePassed)) {
        mState = kRadarIdle;
        if (mSentState != kRadarIdle) {
            mSentState = kRadarIdle;
            SendItemStateMessage(mVrIndex, kRadarAlarm);
            SendItemStateMessage(mVrIndex, mState);
        }
    }
    AddNodeToManager(1);
}

// 0x573770
int ItemRadar::Render(int renderFlags, Renderer* renderer) {
    BlockRef::SetActiveList(mKeyBlock, mState);
    return BlockAnmObj::Render(renderFlags, renderer);
}
