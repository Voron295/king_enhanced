#include "NetSyncRegistry.h"

// 0x5C2F30
NetSyncRegistry::~NetSyncRegistry() {
    Clear();
}

// 0x5C3020 - узел рода 6 в бакет
NetSyncNode* NetSyncRegistry::AddRecord(int32 id, void* data, uint32 size) {
    NetSyncNode* const node = new NetSyncNode(id, data, size);
    if (!node) {
        return nullptr;
    }
    Insert(node);
    return node;
}

// 0x5C2FD0 - узел с родом-параметром в бакет
NetSyncNode* NetSyncRegistry::AddTyped(int32 id, int32 kind, void* data) {
    NetSyncNode* const node = new NetSyncNode(id, kind, data);
    if (!node) {
        return nullptr;
    }
    Insert(node);
    return node;
}

// 0x5C3080 - узел рода 5 в бакет
NetSyncNode* NetSyncRegistry::AddCallback(int32 id, void* data, NetSyncCallback callback, uint32 size) {
    NetSyncNode* const node = new NetSyncNode(id, data, callback, size);
    if (!node) {
        return nullptr;
    }
    Insert(node);
    return node;
}

// 0x5C30E0. Бакет считается беззнаково, а в поисках - со знаком: узел с отрицательным
// id кладётся в другой бакет и не находится
void NetSyncRegistry::Insert(NetSyncNode* node) {
    const uint32 bucket = static_cast<uint32>(node->GetId()) % 10u;
    node->InsertAfter(&mBuckets[bucket]);
}

// 0x5C3110. При отрицательном id индекс бакета отрицателен и чтение уходит перед массивом
NetSyncNode* NetSyncRegistry::Find(int32 id) {
    const int32 bucket = id % 10;
    for (DoubleLinkedNode* n = mBuckets[bucket].mNext; n; n = n->mNext) {
        NetSyncNode* const node = static_cast<NetSyncNode*>(n);
        if (node->GetId() == id) {
            return node;
        }
    }
    return nullptr;
}

// 0x5C31D0
void* NetSyncRegistry::FindTarget(int32 id) {
    const int32 bucket = id % 10;
    for (DoubleLinkedNode* n = mBuckets[bucket].mNext; n; n = n->mNext) {
        NetSyncNode* const node = static_cast<NetSyncNode*>(n);
        if (node->GetId() == id) {
            return node->GetTarget();
        }
    }
    return nullptr;
}

// 0x5C3150 - совместимость родов: принимается совпавший род, пришедший род 3
// накрывает записи родов 0 и 2, пришедший 6 - запись рода 5. Результат Deliver
// не читается
int NetSyncRegistry::Apply(int32 id, int32 kind, const void* src, uint32 size) {
    NetSyncNode* const node = Find(id);
    if (!node) {
        return 0;
    }

    const int32 have = node->GetKind();
    if (have != kind) {
        if (kind == NetSyncNode::kKindInt) {
            if (have != NetSyncNode::kKindSwitch && have != NetSyncNode::kKindItem) {
                return 0;
            }
        } else if (kind == NetSyncNode::kKindData) {
            if (have != NetSyncNode::kKindCallback) {
                return 0;
            }
        } else {
            return 0;
        }
    }

    node->Deliver(src, size);
    return 1;
}

// 0x5C2F90. mNext запоминается до Remove
void NetSyncRegistry::Clear() {
    for (int32 b = 0; b < 10; ++b) {
        DoubleLinkedNode* node = mBuckets[b].mNext;
        while (node) {
            DoubleLinkedNode* const next = node->mNext;
            node->Remove();
            delete node;
            node = next;
        }
    }
}
