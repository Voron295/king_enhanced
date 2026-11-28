#pragma once
#include "NetSyncNode.h"

class SyncGame;

// Реестр записей синхронизации объектов, пришедших по сети: десять интрузивных
// цепочек NetSyncNode с бакетом по id; каждый бакет - узел-голова.
// Бакет при вставке считается беззнаково, а при поиске - со знаком: узел с
// отрицательным id кладётся в один бакет, а ищется в другом, по отрицательному
// индексу перед массивом. Проверок id нет
class NetSyncRegistry {
public:
    NetSyncNode mBuckets[10];
    SyncGame* mGame;

    // 0x5C2EE0
    explicit NetSyncRegistry(SyncGame* game)
        : mGame(game) {}

    // 0x5C2F30
    ~NetSyncRegistry();

    SyncGame* GetGame() const { return mGame; }

    // 0x5C3020 - запись рода 6, сырой блок size байт
    NetSyncNode* AddRecord(int32 id, void* data, uint32 size);

    // 0x5C2FD0 - запись с родом-параметром, без размера
    NetSyncNode* AddTyped(int32 id, int32 kind, void* data);

    // 0x5C3080 - запись рода 5, данные пишет callback
    NetSyncNode* AddCallback(int32 id, void* data, NetSyncCallback callback, uint32 size);

    // 0x5C30E0 - вставить готовый узел в бакет по беззнаковому id % 10
    void Insert(NetSyncNode* node);

    // 0x5C3110
    NetSyncNode* Find(int32 id);

    // 0x5C31D0 - цель записи по id либо nullptr
    void* FindTarget(int32 id);

    // 0x5C3150 - принять пришедшие байты в запись id. 0 - записи нет либо роды
    // несовместимы; иначе 1, результат Deliver не учитывается
    int Apply(int32 id, int32 kind, const void* src, uint32 size);

    // 0x5C2F90
    void Clear();
};
