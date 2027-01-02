#include "game/items/NetItem.h"

#include "core/Log.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/TheGame.h"
#include "net/NetSession.h"
// Формат записей общий с приёмником ItemSyncGame::ProcessNetMessage
#include "game/items/NetItemRecords.h"
// gCreatingVehicleVrId
#include "core/GameApp.h"
#include "game/vehicle/VehicleGlobals.h"
#include "net/InetMessage.h"
#include "net/NetSyncRegistry.h"
#include "net/NetSyncSendList.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace {

// Блок kNetMsgItemState несёт оба смысла: байт +0x04 != 0 - "предмет родился / жив",
// == 0 - "предмет уничтожен". RegisterOnNet шлёт сюда 1, ~NetItem - 0.

// 0x5C5E60 - payload хозяйского узла 0x14 байт: "<имя корня блока>\0<имя модуля
// корня>\0". Пара длиннее payload'а - фатальная ошибка.
void WriteNetItemNamePayload(void* target, const void* buffer, uint32 /*size*/) {
    NetItem* const item          = static_cast<NetItem*>(target);
    BlockBase* const root        = static_cast<BlockAnmObj*>(item)->GetRoot();
    const char* const roomName   = root->mName;
    const char* const moduleName = static_cast<BlockAnmObj*>(item)->GetRoot()->mModule->mModuleName;
    if (strlen(moduleName) + strlen(roomName) + 2 > kNetItemNamePayloadSize) {
        char text[160];
        snprintf(text, sizeof(text), "%s in module %s. Index %d", roomName, moduleName, item->mVrIndex);
        LogError("name of the room too long for inserting by net ", text);
    }
    // Буфер записи пишет генератор; const - от общего типа колбэка
    char* const dest = static_cast<char*>(const_cast<void*>(buffer));
    strncpy(dest, roomName, strlen(roomName) + 1);
    strncpy(dest + strlen(roomName) + 1, moduleName, strlen(moduleName) + 1);
}

// 0x5C60E0 - гостевое зеркало: найти блок по первой строке payload'а, снять его с
// места (блочный слот 9) и привязать предмет к нему с модулем из второй строки (слот 10)
void ApplyNetItemNamePayload(void* target, const void* buffer, uint32 size) {
    // Обе строки должны завершиться нулём внутри payload'а; size - ёмкость узла приёмника,
    // payload отправителя короче
    size                       = std::min<uint32>(size, kNetItemNamePayloadSize);
    const char* const roomName = static_cast<const char*>(buffer);
    const size_t roomLength    = strnlen(roomName, size);
    if (roomLength + 1 >= size) {
        return;
    }
    const char* const module = roomName + roomLength + 1;
    if (strnlen(module, size - roomLength - 1) >= size - roomLength - 1) {
        return;
    }
    BlockBase* const block = BlockContainer::FindBlockByName(nullptr, roomName);
    if (!block) {
        return;
    }
    NetItem* const item = static_cast<NetItem*>(target);
    static_cast<BlockAnmObj*>(item)->Remove();
    item->AttachToContainer(block, module);
    // Комната предмета - корень нового места: прежняя могла уйти вместе со своим модулем
    item->UpdateRootBlock();
}

} // namespace

// 0x5C5BF0. Зануление полей и потребление gCreatingVehicleVrId идут до гейта
// живости, то есть исполняются всегда, в том числе в одиночной игре без реплея.
void NetItem::RegisterOnNet(TheGame* game, BlockBase* container, BlockBase* anmObj, int32 taskId, float nodeRadius, int32 a7, Matrix pose, const char* name, int32 blockType) {
    mIsGuest       = 0;
    mNetId         = 0;
    mNextSyncId    = 0;
    mSpaceSyncNode = nullptr;
    mRoomSyncNode  = nullptr;
    mGuestItemNode = nullptr;

    // Потребить "отложенный" vr-id, выставленный CreateVehicle / Copter_load /
    // TrashBox_loadTB: значение переезжает в mVrIndex, а глобал сбрасывается.
    if (gCreatingVehicleVrId != -1) {
        mVrIndex             = gCreatingVehicleVrId;
        gCreatingVehicleVrId = -1;
    }

    // Гейт живости: слушать некому - ни сетевой игры, ни записи реплея.
    if (gNetSession.mIsOn == 0 &&
        game->mReplayFile == nullptr) {
        return;
    }

    // Идентификатор: свой из пула игры либо "серверный", выведенный из vr-id.
    mNetId = mVrIndex == -1 ? game->AllocNetItemId()
                            : (mVrIndex * 5 + 0x7A120) * 2;

    BlockAnmObj* const block = this;

    // mNextSyncId - бегущий счётчик номеров под-узлов: записывается до вызова, потому
    // что узел-колбэк уже держит this. На выходе = netId + 3, отсюда его забирает
    // Vehicle::SetupFromTechData.
    NetSyncSendList* const sendList = &game->mNetSyncSendList;
    {
        const int32 id = mNetId + 1;
        mNextSyncId    = id + 1;
        mSpaceSyncNode = sendList->AddTyped(id, NetSyncNode::kKindSpace, block->mSpace);
    }
    {
        const int32 id = mNextSyncId;
        mNextSyncId    = id + 1;
        mRoomSyncNode  = sendList->AddCallback(id, this, WriteNetItemNamePayload, kNetItemNamePayloadSize);
    }

    // Пакет #1 - немедленная рассылка.
    InetMessage msg;

    NetItemBirthRecord rec {};
    strncpy(rec.mModuleName, container->mModule->mModuleName, 24);
    strncpy(rec.mContainerName, container->mName, 24);
    // strncpy без гарантии NUL: имя длиной >= 24 приходит без терминатора, приёмник
    // ограничивает чтение размером поля
    strncpy(rec.mNodeName, blockType == kNetMsgItemBirth ? anmObj->mName : block->mName, 24);
    memcpy(rec.mPose, &pose, 48);
    rec.mVrIndex    = mVrIndex;
    rec.mTaskId     = taskId;
    rec.mNodeRadius = nodeRadius;
    rec.mNetId      = mNetId;

    msg.AddDataBlock(blockType, &rec, 250);
    game->SendMsgToAllPlayers(&msg);

    // Пакет #2 - в очередь отложенной отправки.
    InetMessage* const pending = new InetMessage();

    NetItemStateRecord alive;
    alive.mNetId = mNetId;
    alive.mAlive = 1;
    pending->AddDataBlock(kNetMsgItemState, &alive, kNetItemStateSize);
    game->AddInetMessage(pending);
}

// 0x5C6040. mNextSyncId взводится в netId + 1 до первого узла, каждый следующий
// узел забирает текущее значение и инкрементирует его. Узлы идут в
// SyncGame::mNetSyncRegistry - тот же список, что у гостевого ctor'а MovingItem.
void NetItem::RegisterAsGuest(TheGame* game, int32 netId) {
    BlockAnmObj* const block        = this;
    NetSyncRegistry* const registry = &game->mNetSyncRegistry;

    mNextSyncId = netId + 1;
    mNetId      = netId;

    // Узел #1 - род 2, данные = сам предмет. У хозяина этот слот остаётся нулём.
    mGuestItemNode = registry->AddTyped(netId, NetSyncNode::kKindItem, this);
    {
        const int32 id = mNextSyncId;
        mNextSyncId    = id + 1;
        mSpaceSyncNode = registry->AddTyped(id, NetSyncNode::kKindSpace, block->mSpace);
    }
    {
        const int32 id = mNextSyncId;
        mNextSyncId    = id + 1;
        mRoomSyncNode  = registry->AddCallback(id, this, ApplyNetItemNamePayload, 0x40);
    }

    // Состоянием гостя правит не локальная физика, а то, что приходит извне.
    mIsGuest = 1;
}

// 0x5C5F20. Подменённые container и pose - собственные копии аргументов: в базу
// ItemNode уходят исходные значения, в RegisterOnNet - подменённые. Своя vtable
// нужна уже здесь: RegisterOnNet передаёт this наружу, в узлы с колбэком.
NetItem::NetItem(TheGame* game, BlockBase* container, BlockBase* anmObj, uint32 phases, int32 taskId, float nodeRadius, int32 a7, Matrix pose, const char* name, int32 mode)
    : ItemNode(game, container, anmObj, phases, nodeRadius, a7, pose, mode) {
    BlockAnmObj* const block = this;
    if (mode == 1) {
        // Привязка "по объекту": контейнером становится корень дерева блока, а позой -
        // матрица его собственного BlockSpace. mSpace не проверяется на nullptr.
        container = block->GetRoot();
        block->mSpace->GetMatrix(pose);
    }

    RegisterOnNet(game, container, anmObj, taskId, nodeRadius, a7, pose, name, mode != 1 ? kNetMsgItemBirth : kNetMsgItemBirthById);
}

// 0x5C6130. Контейнер и позу гость себе не подменяет.
NetItem::NetItem(TheGame* game, BlockBase* container, BlockBase* anmObj, uint32 phases, int32 /*taskId*/, float nodeRadius, int32 a7, Matrix pose, int32 netId, int32 mode)
    : ItemNode(game, container, anmObj, phases, nodeRadius, a7, pose, mode) {
    RegisterAsGuest(game, netId);
}

// 0x5C61D0
NetItem::~NetItem() {
    // Три регистрационных узла: расцепить, перечитать слот, затем виртуальный deleting
    // dtor. Само поле после этого не зануляется.
    auto dropRegNode = [](DoubleLinkedNode*& slot) {
        DoubleLinkedNode* const node = slot;
        if (!node) {
            return;
        }
        node->Remove();
        DoubleLinkedNode* const alive = slot;
        if (alive) {
            delete alive;
        }
    };
    dropRegNode(mSpaceSyncNode);
    dropRegNode(mRoomSyncNode);
    dropRegNode(mGuestItemNode);

    // Объявление о смерти уходит только у локально ведомого предмета (mIsGuest == 0)
    // и только когда есть кому слушать: сетевая игра либо запись реплея.
    SyncGame* const game = static_cast<SyncGame*>(mGame);
    if (mIsGuest == 0 &&
        (gNetSession.mIsOn != 0 || game->mReplayFile != nullptr)) {
        // Пакет #1 - немедленная рассылка.
        InetMessage msg;
        msg.AddIntPairBlock(mNetId, 0);
        game->SendMsgToAllPlayers(&msg);

        // Вернуть локально выданный сетевой идентификатор в пул.
        static_cast<TheGame*>(mGame)->ReleaseNetItemId(mNetId);

        // Пакет #2 - в очередь отложенной отправки.
        InetMessage* const pending = new InetMessage();

        NetItemStateRecord rec;
        rec.mNetId = mNetId;
        rec.mAlive = 0;
        pending->AddDataBlock(kNetMsgItemState, &rec, kNetItemStateSize);
        game->AddInetMessage(pending);
    }
}
