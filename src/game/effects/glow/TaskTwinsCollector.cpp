#include "game/effects/glow/TaskTwinsCollector.h"

#include "game/core/TheGame.h"
#include "game/effects/ThatSortNode.h"
#include "game/effects/glow/GlowNode.h"
#include "game/effects/glow/TwinNode.h"
#include "game/tasks/TaskManager.h"
#include "graphics/Renderer.h"

TaskTwinsCollector* gTaskTwinsCollector = nullptr; // 0x696260
TheGame* gAEffectsGame                  = nullptr; // 0x696264

namespace {

const int32 kTwinCapacity = 100;

} // namespace

TaskTwinsCollector::TaskTwinsCollector(TheGame* game, ThatSortNode* sortNode)
    : Task(1, "TwinsCollector0") {
    mSortNode       = sortNode;
    mItems          = new TwinNode[kTwinCapacity];
    mCount          = 0;
    gGlowPoolCursor = 0;
    game->mTaskManager.Add(this);
    Task::Activate(1);
}

// 0x4C4DB0
TaskTwinsCollector::~TaskTwinsCollector() {
    if (gTaskTwinsCollector == this) {
        gTaskTwinsCollector = nullptr;
    }
    mSortNode->ClearViewBlocks();
    delete[] mItems;
}

void TaskTwinsCollector::Clear() {
    mSortNode->ClearViewBlocks();
    mCount          = 0;
    gGlowPoolCursor = 0;
}

// 0x4C4D40 - конец тика: освободить узлы двойников, обнулить счётчики и перевзвести задачу
void TaskTwinsCollector::Process() {
    Clear();
    AddNodeToManager(1);
}

// 0x4C4AB0
void TaskTwinsCollector::Create(TheGame* game) {
    // game на null не проверяется
    gAEffectsGame = game;

    ThatSortNode* sortNode = BlockContainer::FindBlockByName<ThatSortNode>(
        game->mForegroundObject, "__ThatSortNode");
    if (!sortNode) {
        gTaskTwinsCollector = nullptr;
        return;
    }
    gTaskTwinsCollector = new TaskTwinsCollector(game, sortNode);
}

// 0x4C4E10
void TaskTwinsCollector::Recreate() {
    TheGame* game = gAEffectsGame;
    if (!game) {
        gTaskTwinsCollector = nullptr;
        return;
    }

    ThatSortNode* sortNode = BlockContainer::FindBlockByName<ThatSortNode>(
        game->mForegroundObject, "__ThatSortNode");
    if (!sortNode) {
        gTaskTwinsCollector = nullptr;
        return;
    }

    // Прежнюю задачу к этому моменту удалил менеджер задач
    gTaskTwinsCollector = new TaskTwinsCollector(game, sortNode);
}

// 0x4C4F50
void AEffectsGame_Clear() {
    gAEffectsGame = nullptr;
}

// 0x4C49D0 - callback ресурса "$$StaticGlow": свечение не рисует и mParams не читает,
// а заводит для родителя блока двойника со снимком текущей мировой матрицы
int StaticGlowResourceCallback(int renderFlags, Renderer* renderer, BlockGenerator* block) {
    (void)renderFlags;

    TaskTwinsCollector* collector = gTaskTwinsCollector;
    if (!collector || renderer->IsSideEffectFree()) {
        return 1;
    }

    BlockContainer* parent = block->mParentBlock;

    // 101-й двойник за тик молча теряется
    const uint32 index = collector->mCount;
    if (index == kTwinCapacity) {
        return 1;
    }

    TwinNode* twin    = &collector->mItems[index];
    twin->mModel      = parent;
    twin->mAnimSource = parent;
    twin->mTransform  = renderer->mWorldMatrixStack[renderer->mWorldMatrixTop];
    twin->mPos        = parent->mPos;

    collector->mSortNode->AddViewBlock(twin);
    ++collector->mCount;
    return 1;
}
