#include "game/items/ItemMine.h"

#include "game/blocks/BlockRef.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/items/VrItems.h"
#include "math/Matrix.h"

ItemMine::ItemMine(TheGame* game, BlockBase* container, BlockBase* anmObj)
    : ItemTrap(game, container, anmObj) {
}

// 0x573B00. Тик продолжается только при mTriggerTime + 1.0 > mTimePassed,
// иначе (и при NaN) - состояние 3.
void ItemMine::Process() {
    if (mRunCount == 0) {
        mTriggerTime = gTheGame->mTimePassed;
    }
    if (mTriggerTime + 1.0 > gTheGame->mTimePassed) {
        AddNodeToManager(1);
    } else {
        mState = kTrapSpent;
    }
    RecordMineState(mVrIndex, kTrapTriggered);
    RecordMineState(mVrIndex, mState);
}

// 0x573AC0
int ItemMine::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    BlockRef::SetActiveList(mKeyBlock, mState);
    return BlockAnmObj::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer);
}
