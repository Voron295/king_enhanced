#pragma once
#include "core/DoubleLinkedNode.h"
#include "core/common.h"

// Запись реестра сетевой синхронизации: по id из потока принять столько-то байт
// в такую-то цель способом mKind. Узлы хранят NetSyncSendList и NetSyncRegistry
typedef void (*NetSyncCallback)(void* target, const void* src, uint32 size);

class NetSyncNode : public DoubleLinkedNode {
public:
    // Род записи: как принять и отправить значение цели
    enum : int32 {
        kKindSwitch   = 0, // активный список BlockRef ("SWITCH" таблицы синхронизации)
        kKindSpace    = 1, // поза BlockSpace ("SPACE")
        kKindItem     = 2, // гостевой NetItem
        kKindInt      = 3,
        kKindDouble   = 4,
        kKindCallback = 5, // payload применяет mCallback
        kKindData     = 6, // сырой блок mSize байт
    };

    int32 mId;                    // ключ записи (id из потока); у головы -1
    int32 mKind;                  // kKind*; у головы -1
    void* mTarget;                // цель приёма
    uint32 mSize {};              // kKindCallback и kKindData
    NetSyncCallback mCallback {}; // kKindCallback

    // 0x5C2F10 - голова-часовой: id = kind = -1, цель нулевая
    NetSyncNode();

    // Род задаётся параметром; размера у записи нет
    NetSyncNode(int32 id, int32 kind, void* target);

    // kKindData - сырой блок данных
    NetSyncNode(int32 id, void* target, uint32 size);

    // kKindCallback - данные применяет callback
    NetSyncNode(int32 id, void* target, NetSyncCallback callback, uint32 size);

    int32 GetId() const { return mId; }
    int32 GetKind() const { return mKind; }
    void* GetTarget() const { return mTarget; }

    // 0x5C3690 - применить пришедшие байты к цели
    int Deliver(const void* src, uint32 srcSize);
};
