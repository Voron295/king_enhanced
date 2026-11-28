#pragma once
#include "NetSyncNode.h"

class SyncGame;

// Список записей синхронизации локально созданных объектов (пришедшие по сети
// регистрируются в NetSyncRegistry). Сам список - узел-голова плюс обратная
// ссылка на игру; вставка линейная, сразу за головой
class NetSyncSendList : public NetSyncNode {
public:
    SyncGame* mGame;

    // 0x5C3ED0
    explicit NetSyncSendList(SyncGame* game)
        : mGame(game) {}

    // 0x5C3210
    ~NetSyncSendList();

    SyncGame* GetGame() const { return mGame; }

    // 0x5C32A0 - запись рода 6, сырой блок size байт
    NetSyncNode* AddRecord(int32 id, void* data, uint32 size);

    // 0x5C3250 - запись с родом-параметром, без размера
    NetSyncNode* AddTyped(int32 id, int32 kind, void* data);

    // 0x5C32F0 - запись рода 5, данные пишет callback
    NetSyncNode* AddCallback(int32 id, void* data, NetSyncCallback callback, uint32 size);

    // 0x5C3350 - снять и удалить все узлы цепочки
    void Clear();

    // 0x5C3380 - пакет кадра SyncGame::mFramePacket из всех записей списка: рассылка,
    // запись в реплей, сброс пакета. Выполняется при SyncGame::mSendEnabled
    void Broadcast();
};
