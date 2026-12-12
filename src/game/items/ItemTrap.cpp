#include "game/items/ItemTrap.h"

#include "game/blocks/BlockRef.h"
#include "game/blocks/collision/BlockCollisionShape.h"
#include "game/blocks/collision/ColPoint.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/items/VrItems.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/world/GameModule.h"
#include "math/Matrix.h"
#include "ui/menu/MenuControls.h"

#include <cstring>

ItemTrap::ItemTrap(TheGame* game, BlockBase* container, BlockBase* anmObj)
    : ItemNode(game, container, anmObj, TaskPhase::kWorld, 2.0f, 0, gIdentityMatrix, 1) {
}

// 0x573BA0 (мина), 0x5739E0 (шипы)
ItemTrap::~ItemTrap() {
    BlockAnmObj* const block = this;
    ItemSpawnRecord rec {};
    rec.mId    = mRecordId;
    rec.mState = mState;
    strncpy(rec.mBlockName, block->GetRoot()->mName, 31);
    strncpy(rec.mKeyName, mKeyName, 31);
    rec.mIsOutsidePlayback = gMenuControls->GetRecordPlayState() <= kRecordOn ? 1 : 0;
    mGame->mModuleRegistry.SetObjData(mRecordId, block->mModule->mModuleName, sizeof(rec), &rec);
}

// 0x5738F0
int ItemTrap::Render(int renderFlags, Renderer* renderer) {
    if (gMinesOff) {
        return 0;
    }
    return BlockAnmObj::Render(renderFlags, renderer);
}

void ItemTrap::Collect(int renderFlags, RenderCollector& collector) {
    if (!gMinesOff) {
        BlockAnmObj::Collect(renderFlags, collector);
    }
}

// 0x573940
int ItemTrap::ProcessColPoint(int flags, ColPoint& point) {
    if (gMinesOff) {
        return 0;
    }
    const int hit = BlockAnmObj::ProcessColPoint(flags, point);
    if (hit) {
        ShapeParams* const params = point.mHitShapeParams;
        if (params) {
            if (!params->mValues) {
                params->mValues     = new int32[1];
                params->mValueCount = 1;
            }
            params->mValues[0] = mRecordId;
        }
    }
    return hit;
}
