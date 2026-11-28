#include "game/items/ItemNode.h"

#include "core/Log.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/GameModule.h"

#include <cstring>

// 0x5A4440. container и pose приходят по значению: в режиме mode == 1 тело их
// перезаписывает.
ItemNode::ItemNode(TheGame* game, BlockBase* container, BlockBase* anmObj, int32 taskId, float nodeRadius, int32 a7, Matrix pose, int32 mode)
    // Задача-предмет строится без привязанного блока: AttachBlock и Init внутри
    // ItemBase ничего не делают, привязка делается ниже, к собственному блоку.
    : ItemBase(game, taskId, nullptr, nodeRadius, a7)
      // Модель второй базы при mode == 0 - переданный узел, иначе - модель этого узла.
      ,
      BlockAnmObj("", mode == 0 ? anmObj : static_cast<BlockAnmObj*>(anmObj)->mModel) {
    BlockAnmObj* const block = this;

    // Модуль блок наследует у своей модели. mModel не проверяется на nullptr.
    block->mModule = block->mModel->mModule;

    mVrIndex = -1;

    if (mode == 1) {
        // Привязка "по объекту": поза берётся у BlockSpace узла, контейнером
        // становится корень его дерева, а сам узел прячется.
        if (anmObj->mType != BlockType::AnmObj) {
            LogError("Node is  not call(AO_BY_OBJECT)");
        }
        // mSpace не проверяется на nullptr.
        static_cast<BlockAnmObj*>(anmObj)->mSpace->GetMatrix(pose);
        container = anmObj->GetRoot();
        anmObj->SetFlag(BlockFlag::Hidden);
    }

    // Собственное пространство блока: BlockContainer("", 6, 1) + единичная матрица.
    BlockSpace* const space = new BlockSpace();
    block->mSpace           = space;
    space->MultiplyMatrix(&pose, BlockSpace::kMatrixSet);

    // Вписать блок в дерево сцены виртуальными AddBlock (слот 5) и PushBlock (слот 7).
    if (mode == 0) {
        if (container == static_cast<BlockBase*>(game->mForegroundObject)) {
            container->AddBlock(0, block);
        } else {
            container->PushBlock(block);
        }
    } else {
        anmObj->mParentBlock->AddBlock(0, block);
    }

    // Bounding-сфера блока копируется с узла целиком (четыре dword'а).
    block->mPos = anmObj->mPos;

    Init(block);
}

// Слот 10, 0x5A4680. Запись VR-реестра переводится в модуль контейнера, блок
// предмета вписывается в контейнер. Без контейнера запись уходит в moduleName, а
// задача встаёт на деактивацию - только если запись нашлась.
void ItemNode::AttachToContainer(void* a1, const char* moduleName) {
    BlockBase* const container = static_cast<BlockBase*>(a1);
    ModuleRegistry& registry   = mGame->mModuleRegistry;
    VrStateObj* rec            = nullptr;
    if (mVrIndex >= 0) {
        rec = registry.GetById(mVrIndex);
    }
    if (rec) {
        if (!container) {
            registry.BindAndSyncObj(const_cast<char*>(moduleName), rec, 0);
            CreateNode(0);
            return;
        }
        char* const containerModule = container->mModule->mModuleName;
        if (strcmp(containerModule, rec->mModule->mName) != 0) {
            registry.BindAndSyncObj(containerModule, rec, 0);
        }
    }
    if (container) {
        container->PushBlock(static_cast<BlockAnmObj*>(this));
    }
}

// Слот 11, 0x5C0670
int ItemNode::Ret0Stub11() {
    return 0;
}

// 0x5A4770
ItemNode::~ItemNode() {
    // Слот 9 привязанного блока = BlockBase::Remove. mAttachBlock не проверяется на nullptr.
    mAttachBlock->Remove();

    // Собственное пространство блока сносится виртуальным deleting dtor'ом.
    if (mSpace) {
        delete mSpace;
    }

    // ~Task в хвосте цепочки снимет задачу ещё раз - операция идемпотентна.
    RemoveFromManager();
}
