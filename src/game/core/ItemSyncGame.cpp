#include "game/core/ItemSyncGame.h"

#include "game/blocks/BlockAnmObj.h"
#include "game/items/NetItem.h"
#include "net/NetSession.h"

#include <stddef.h>
#include <string.h>
// NetItemBirthRecord / NetItemStateRecord - записи, которые разбирает
// ItemSyncGame::ProcessNetMessage; общий формат с отправителем (NetItem)
#include "core/GameApp.h"
#include "game/items/NetItemRecords.h"
#include "net/NetSyncNode.h"

// 0x5C5340 (слот 35)
void ItemSyncGame::OnSessionEnd() {
    ResetNetItemIdBase();
    memset(mNetItemIdUsed, 0, sizeof(mNetItemIdUsed));
    SyncGame::OnSessionEnd();
}

// 0x5C5370
void ItemSyncGame::ResetNetItemIdBase() {
    mNetItemIdBase = 10000 * gNetSession.mLocalPlayerIndex + 1000;
}

// 0x5C58D0 (слот 53)
int ItemSyncGame::ProcessNetMessage(int msgId, char* data, int size) {
    // Усечённая запись не разбирается: поля читались бы из хвоста прошлого сообщения
    if ((msgId == kNetMsgItemBirth || msgId == kNetMsgItemBirthById) && size < static_cast<int>(sizeof(NetItemBirthRecord))) {
        return 1;
    }
    if (msgId == kNetMsgItemState && size < kNetItemStateSize) {
        return 1;
    }

    // Гейт воспроизведения реплея: mReplayPlaying взводит TheGame::PreLoadGame при GetRecordPlayState() > kRecordOn.
    // Предмет уже существует гостевой записью реестра SyncGame, поэтому сообщение не спавнит его заново, а правит
    // бит Hidden его блока
    if (mReplayPlaying) {
        if (msgId == kNetMsgItemBirth || msgId == kNetMsgItemBirthById) {
            const NetItemBirthRecord* const rec =
                reinterpret_cast<const NetItemBirthRecord*>(data);
            NetSyncNode* const node = mNetSyncRegistry.Find(rec->mNetId);
            if (node && node->GetKind() == NetSyncNode::kKindItem) {
                NetItem* const item = static_cast<NetItem*>(node->GetTarget());
                if (item) {
                    BlockAnmObj* const block = item;
                    block->SetFlag(BlockFlag::Hidden);
                }
                return 1;
            }
            // Записи нет либо род не тот - падаем в общую ветку ниже
        } else if (msgId == kNetMsgItemState) {
            const NetItemStateRecord* const rec =
                reinterpret_cast<const NetItemStateRecord*>(data);
            NetSyncNode* const node = mNetSyncRegistry.Find(rec->mNetId);
            // Здесь, в отличие от ветки 900/903, промах выходит с нулём, а не падает в общую ветку
            if (!node || node->GetKind() != NetSyncNode::kKindItem) {
                return 0;
            }
            NetItem* const item = static_cast<NetItem*>(node->GetTarget());
            if (item) {
                BlockAnmObj* const block = item;
                if (rec->mAlive) {
                    block->ClearFlag(BlockFlag::Hidden);
                } else {
                    block->SetFlag(BlockFlag::Hidden);
                }
            }
            return 1;
        }
        // 904 обрабатывается только под этим гейтом: вне реплея он уходит прямиком в return 0
    }

    // Общая ветка: "предмет родился" - развернуть запись в аргументы спавнера (слот 56 для 900, слот 57 для 903)
    if (msgId == kNetMsgItemBirth || msgId == kNetMsgItemBirthById) {
        const NetItemBirthRecord* const rec =
            reinterpret_cast<const NetItemBirthRecord*>(data);

        const float nodeRadius = rec->mNodeRadius;

        // Отправитель пишет поля через strncpy(..., 24): имя длиной 24 приходит без терминатора
        char moduleName[32];
        char containerName[32];
        char nodeName[32];
        CopyNetName(moduleName, rec->mModuleName);
        CopyNetName(containerName, rec->mContainerName);
        CopyNetName(nodeName, rec->mNodeName);

        Matrix pose;
        memcpy(&pose, rec->mPose, sizeof(pose));

        const int32 netId   = rec->mNetId;
        const int32 taskId  = rec->mTaskId;
        const int32 vrIndex = rec->mVrIndex;

        // Диспетчеризация виртуальная: на живом объекте это TheGame::SpawnWorldObject/SpawnWorldObjectById.
        // Результат отбрасывается, возврат - 1
        if (msgId == kNetMsgItemBirth) {
            SpawnWorldObject(moduleName, containerName, nodeName, taskId, nodeRadius, vrIndex, pose, netId);
        } else {
            SpawnWorldObjectById(moduleName, containerName, nodeName, taskId, nodeRadius, vrIndex, pose, netId);
        }
        return 1;
    }

    return 0;
}
