#include "net/DpMessage.h"

#include "core/GameClock.h"
#include "net/NetLog.h"
#include "net/NetTransport.h"

#include <cstring>

void DpMessage::Reset() {
    delete[] mMessage;
    mMessage     = nullptr;
    mMessageSize = 0;
}

void DpMessage::Assign(int32 type, int32 playerFrom, const char* data, int32 size) {
    Reset();
    mMsgType    = type;
    mPlayerFrom = playerFrom;
    if (size > 0) {
        mMessage = new char[size];
        std::memcpy(mMessage, data, size);
        mMessageSize = size;
    }
}

int32 ReceiveMessageFromAny(DpMessage* msg) {
    if (!gNetTransport.Receive(*msg)) {
        return -1;
    }
    msg->SetSendTime(GameTimeMs());
    if (msg->GetMsgType() == DpMessage::kMsgGamePacket) {
        NetLogPacket("recv from", msg->GetPlayerFrom(), msg->GetData(), msg->GetDataSize());
    } else {
        NetLog("player %d %s", msg->GetPlayerFrom(), msg->GetMsgType() == DpMessage::kMsgPlayerJoined ? "joined" : "left");
    }
    return 0;
}
