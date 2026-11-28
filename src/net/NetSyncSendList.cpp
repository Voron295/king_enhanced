#include "NetSyncSendList.h"

#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/SyncGame.h"
#include "math/Matrix.h"
#include "net/InetMessage.h"

// 0x5C3450 - блок записи в пакет кадра по роду узла.
// Поза рода 1 уходит как {x, y, z, третий, второй, первый угол GetPosAndRot}.
// Род 5: callback пишет данные в стековый буфер 0x80 байт, размер не проверяется
static void AppendNodeToPacket(NetSyncNode* node, InetMessage* packet) {
    void* const target = node->mTarget;
    if (!target) {
        return;
    }
    switch (node->mKind) {
        case NetSyncNode::kKindSpace: {
            Matrix m;
            static_cast<BlockSpace*>(target)->GetMatrix(m);
            double x, y, z, r0, r1, r2;
            m.GetPosAndRot(&x, &y, &z, &r0, &r1, &r2);
            const float pose[6] = {(float)x, (float)y, (float)z, (float)r2, (float)r1, (float)r0};
            packet->AddPoseBlock(node->mId, pose, 0);
            break;
        }
        case NetSyncNode::kKindSwitch:
            packet->AddIntPairBlock(node->mId, BlockRef::GetActiveList(static_cast<BlockBase*>(target)));
            break;
        case NetSyncNode::kKindInt:
            packet->AddIntPairBlock(node->mId, *static_cast<int32*>(target));
            break;
        case NetSyncNode::kKindDouble:
            packet->AddIntFloatBlock(node->mId, *static_cast<double*>(target));
            break;
        case NetSyncNode::kKindCallback: {
            uint8 buf[0x80];
            node->mCallback(target, buf, node->mSize);
            packet->AddDataBlock(node->mId, buf, node->mSize);
            break;
        }
        case NetSyncNode::kKindData:
            packet->AddDataBlock(node->mId, target, node->mSize);
            break;
    }
}

// 0x5C3210
NetSyncSendList::~NetSyncSendList() {
    Clear();
}

// 0x5C32A0 - узел рода 6 сразу за головой.
NetSyncNode* NetSyncSendList::AddRecord(int32 id, void* data, uint32 size) {
    NetSyncNode* const node = new NetSyncNode(id, data, size);
    node->InsertAfter(this);
    return node;
}

// 0x5C3250 - род задаёт вызывающий, размера у записи нет
NetSyncNode* NetSyncSendList::AddTyped(int32 id, int32 kind, void* data) {
    NetSyncNode* const node = new NetSyncNode(id, kind, data);
    node->InsertAfter(this);
    return node;
}

// 0x5C32F0 - узел рода 5.
NetSyncNode* NetSyncSendList::AddCallback(int32 id, void* data, NetSyncCallback callback, uint32 size) {
    NetSyncNode* const node = new NetSyncNode(id, data, callback, size);
    node->InsertAfter(this);
    return node;
}

// 0x5C3350. Голова перечитывается на каждой итерации после удаления узла
void NetSyncSendList::Clear() {
    while (DoubleLinkedNode* const node = mNext) {
        node->Remove();
        delete node;
    }
}

// 0x5C3380 - собрать пакет кадра из всех записей списка, разослать, записать в
// реплей и сбросить
void NetSyncSendList::Broadcast() {
    if (!mGame->mSendEnabled) {
        return;
    }
    InetMessage* const packet = &mGame->mFramePacket;
    // Между шагами рассылки уходят только события, уже лежащие в пакете кадра
    const bool sendState = mGame->IsNetSendDue();
    if (sendState) {
        for (DoubleLinkedNode* node = mNext; node; node = node->mNext) {
            AppendNodeToPacket(static_cast<NetSyncNode*>(node), packet);
        }
    }
    if (sendState || packet->GetBlocksCount() > 0) {
        mGame->SendMsgToAllPlayers(packet);
    }
    packet->Reset();
}
