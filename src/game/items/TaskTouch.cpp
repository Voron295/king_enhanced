#include "game/items/TaskTouch.h"

#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockEffectGroup.h"
#include "game/blocks/BlockStaticContainer.h"
#include "game/blocks/model/BlockModel6.h"
#include "game/blocks/model/BlockModel7.h"
#include "game/core/GameBase.h"
#include "game/tasks/TaskManager.h"

#include <stddef.h>

// 0x5A3E60
TaskTouch::TaskTouch(GameBase* game, uint32 phases, BlockBase* block)
    : Task("touch", phases) {
    AttachBlock(block);
    mGame = game;
    game->mTaskManager.Add(this);
}

// 0x5A3ED0. mAttachBlock записывается до switch'а, и ветка default тут же затирает
// его нулём: у блока неизвестного типа привязки не остаётся.
void TaskTouch::AttachBlock(BlockBase* block) {
    if (!block) {
        return;
    }
    mAttachBlock = block;
    switch (block->mType) {
        case BlockType::Model6: // 2  -> +0x74
            static_cast<BlockModel6*>(block)->mCollisionOwner = this;
            return;
        case BlockType::Model7: // 3  -> +0x70
            static_cast<BlockModel7*>(block)->mCollisionOwner = this;
            return;
        case BlockType::ContainerStatic: // 4 -> +0x40
            static_cast<BlockStaticContainer*>(block)->mCollisionOwner = this;
            return;
        case BlockType::Container5: // 5 -> +0x3C
            static_cast<BlockEffectGroup*>(block)->mCollisionOwner = this;
            return;
        case BlockType::AnmObj: // 17 -> +0x48
            static_cast<BlockAnmObj*>(block)->mCollisionOwner = this;
            return;
        default:
            mAttachBlock = nullptr;
            return;
    }
}

// Слот 8, 0x5DD230
void TaskTouch::OnSurfaceContact(ColPoint*) {}
