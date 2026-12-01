#include "game/items/ItemBenzo.h"

#include "game/blocks/BlockRef.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/items/VrItems.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/GameModule.h"
#include "math/Matrix.h"
#include "ui/menu/MenuControls.h"

#include <cstring>

ItemBenzo::ItemBenzo(TheGame* game, BlockBase* container, BlockBase* anmObj)
    : ItemNode(game, container, anmObj, 100, 2.0f, 0, gIdentityMatrix, 1) {
}

ItemBenzo* ItemBenzo::FromVrIndex(int32 vrIndex) {
    VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(vrIndex);
    return obj ? static_cast<ItemBenzo*>(obj->mSpawned) : nullptr;
}

// 0x573690
ItemBenzo::~ItemBenzo() {
    BlockAnmObj* const block = this;
    ItemSpawnRecord rec {};
    rec.mId    = mRecordId;
    rec.mState = mBlownMask;
    strncpy(rec.mBlockName, block->GetRoot()->mName, 31);
    strncpy(rec.mKeyName, mKeyName, 31);
    rec.mIsOutsidePlayback = gMenuControls->GetRecordPlayState() <= kRecordOn ? 1 : 0;
    mGame->mModuleRegistry.SetObjData(mRecordId, block->mModule->mModuleName, sizeof(rec), &rec);
}

// 0x573660
void ItemBenzo::Process() {
    AddNodeToManager(1);
}

void ItemBenzo::ApplyBlownMask() {
    BlockRef::SetActiveList(mKeyBlock, mBlownMask != 0 ? 1 : 0);
    BlockRef::SetActiveList(mKey0Block, (mBlownMask & kPump0Mask) ? 1 : 0);
    BlockRef::SetActiveList(mKey1Block, (mBlownMask & kPump1Mask) ? 1 : 0);
    BlockRef::SetActiveList(mKey2Block, (mBlownMask & kPump2Mask) ? 1 : 0);
}

// 0x5735C0
int ItemBenzo::TraverseTree(BlockVisitCallback callback, void* data) {
    ApplyBlownMask();
    return callback(static_cast<BlockAnmObj*>(this), data);
}

// 0x573520
int ItemBenzo::Render(int renderFlags, Renderer* renderer) {
    ApplyBlownMask();
    return BlockAnmObj::Render(renderFlags, renderer);
}
