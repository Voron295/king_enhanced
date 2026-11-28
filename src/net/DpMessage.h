#pragma once
#include "core/common.h"

// Принятое сообщение транспорта
class DpMessage {
public:
    // У входа и выхода игрока буфер пуст
    enum : int32 {
        kMsgPlayerJoined = 1,
        kMsgPlayerLeft   = 2,
        kMsgGamePacket   = 4, // игровой пакет InetMessage
    };

private:
    int32 mMsgType {};     // 0x00
    char* mMessage {};     // 0x04
    int32 mMessageSize {}; // 0x08
    int32 mPlayerFrom {};  // 0x0C
    double mSendTime {};   // 0x10

public:
    // 0x602C00 - зануляет только тип, буфер и размер
    DpMessage() = default;
    ~DpMessage() { Reset(); }

    DpMessage(const DpMessage&)            = delete;
    DpMessage& operator=(const DpMessage&) = delete;

    // 0x602C10 - освободить буфер сообщения
    void Reset();
    // Заполнить сообщение копией data
    void Assign(int32 type, int32 playerFrom, const char* data, int32 size);

    int32 GetMsgType() const { return mMsgType; }
    const char* GetData() const { return mMessage; }
    int32 GetDataSize() const { return mMessageSize; }
    int32 GetPlayerFrom() const { return mPlayerFrom; }
    void SetPlayerFrom(int32 player) { mPlayerFrom = player; }
    void SetSendTime(double time) { mSendTime = time; }
};

// 0x601030 - забрать следующее сообщение транспорта в msg.
// 0 - сообщение принято, -1 - очередь пуста либо сессии нет
int32 ReceiveMessageFromAny(DpMessage* msg);
