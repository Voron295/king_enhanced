#include "net/NetSession.h"

#include "core/GameClock.h"
#include "net/DpMessage.h"
#include "net/InetMessage.h"
#include "net/NetDevSettings.h"
#include "net/NetLog.h"
#include "net/NetSettings.h"
#include "net/NetTransport.h"

#include <cstring>

namespace {

constexpr int32 kMaxPlayers     = 8;
constexpr size_t kMaxNickLength = 15;

// Первый блок данных типа type из сообщения; false - такого нет либо он не
// помещается в buffer
bool FindDataBlock(const DpMessage& dp, int32 type, char* buffer, int32 capacity, int32* size) {
    InetMessage msg;
    msg.Init(dp.GetData(), dp.GetDataSize());
    if (msg.SeekToStart() != 0) {
        return false;
    }
    do {
        int blockTag;
        if (msg.GetBlockType(&blockTag) != 0) {
            break;
        }
        int blockType;
        if (blockTag == InetMessage::kDataBlock && msg.ReadDataBlock(&blockType, buffer, capacity, size) == 0 && blockType == type) {
            return true;
        }
    } while (msg.SeekNext() == 0);
    return false;
}

} // namespace

const char* NetSession::GetConnectionName(int32 index) {
    return index == kConnectionLan ? "Local network" : "IP address";
}

void NetSession::Init(const char* address) {
    if (mIsOn) {
        return;
    }
    mLocalPlayerIndex = 0;
    mLobbySlot        = 0;
    mPlayersCount     = 1;
    mHostPlayer       = 0;
    mLastRequestTime  = 0.0;
    mApplicants.clear();
    const uint32 port = gNetSettings.port;
    gNetTransport.Configure(static_cast<uint16>(port), address);
    const uint32 sendRate = gNetDevSettings.sendRate;
    mSendIntervalMs       = sendRate ? 1000.0 / sendRate : 0.0;
    mIsOn                 = 1;
    NetLog("session init, address \"%s\"", address ? address : "");
}

void NetSession::Destroy() {
    if (!mIsOn) {
        return;
    }
    gNetTransport.Close();
    NetLog("session closed, role %d", mRole);
    mIsOn = 0;
    mRole = kRoleNone;
}

int NetSession::InitAsHost() {
    if (!mIsOn || mRole != kRoleNone) {
        return 0;
    }
    if (gNetTransport.Host(kMaxPlayers) != NetTransport::JoinResult::Ready) {
        return 0;
    }
    mRole = kRoleHost;
    NetLog("hosting, local player %u", gNetTransport.GetLocalPlayerId());
    return 1;
}

void NetSession::InitAsClient(const char* nickname, char* hostName) {
    if (!mIsOn || mRole != kRoleNone) {
        return;
    }
    const NetTransport::JoinResult joined = gNetTransport.Join();
    if (joined == NetTransport::JoinResult::Failed) {
        Destroy();
        return;
    }
    if (joined != NetTransport::JoinResult::Ready) {
        return;
    }

    const double now = GameTimeMs();
    if (mLastRequestTime == 0.0 || now > mLastRequestTime + 1000.0) {
        mLastRequestTime = now;
        InetMessage request;
        request.AddDataBlock(kNetMsgJoinRequest, nickname, static_cast<int32>(std::strlen(nickname) + 1));
        SendMessageToAllPlayers(request.GetData(), request.GetDataLength());
    }

    DpMessage dp;
    while (ReceiveMessageFromAny(&dp) == 0) {
        if (dp.GetMsgType() != DpMessage::kMsgGamePacket) {
            continue;
        }
        char answer[256];
        int32 size;
        if (!FindDataBlock(dp, kNetMsgJoinAnswer, answer, sizeof(answer) - 1, &size) || size < 3) {
            continue;
        }
        if (static_cast<uint8>(answer[1]) == kNoLobbySlot) {
            Destroy();
            return;
        }
        answer[size]      = 0;
        mLocalPlayerIndex = static_cast<uint8>(answer[0]);
        mLobbySlot        = static_cast<uint8>(answer[1]);
        mHostPlayer       = dp.GetPlayerFrom();
        mRole             = kRoleClient;
        NetLog("accepted by host %d: index %d, slot %d, local player %u", mHostPlayer, mLocalPlayerIndex, mLobbySlot, gNetTransport.GetLocalPlayerId());
        std::strncpy(hostName, answer + 2, 63);
        hostName[63] = 0;
        return;
    }
}

void NetSession::AnswerJoinRequest(const char* clientNick, const char* hostNick) {
    if (mRole != kRoleHost || std::strlen(hostNick) > 0x40) {
        return;
    }
    const Applicant* applicant = nullptr;
    for (const Applicant& known : mApplicants) {
        if (known.mPlayer == mCurrentPlayer) {
            applicant = &known;
        }
    }
    if (!applicant) {
        Applicant added = {mCurrentPlayer, static_cast<uint8>(mPlayersCount), kNoLobbySlot};
        if (mTryToAddPlayer) {
            added.mSlot = static_cast<uint8>(mTryToAddPlayer(clientNick));
        }
        if (added.mSlot != kNoLobbySlot) {
            ++mPlayersCount;
        }
        mApplicants.push_back(added);
        NetLog("join request from player %d \"%s\": index %d, slot %d", mCurrentPlayer, clientNick, added.mIndex, added.mSlot);
        applicant = &mApplicants.back();
    }

    char answer[0x48] {};
    answer[0] = static_cast<char>(applicant->mIndex);
    answer[1] = static_cast<char>(applicant->mSlot);
    std::strcpy(answer + 2, hostNick);
    InetMessage msg;
    msg.AddDataBlock(kNetMsgJoinAnswer, answer, static_cast<int32>(std::strlen(hostNick) + 3));
    SendMessageToPlayer(mCurrentPlayer, msg.GetData(), msg.GetDataLength());
}

int NetSession::ReceiveHostSettings(char* buffer, int capacity, int* size) {
    DpMessage dp;
    if (ReceiveMessageFromAny(&dp) != 0 || dp.GetPlayerFrom() != mHostPlayer) {
        return 0;
    }
    if (dp.GetMsgType() == DpMessage::kMsgPlayerLeft) {
        return 2;
    }
    if (dp.GetMsgType() != DpMessage::kMsgGamePacket) {
        return 0;
    }
    return FindDataBlock(dp, kNetMsgRaceSetup, buffer, capacity, size) ? 1 : 0;
}

void NetSession::AwaitForPlayers(const char* nickname) {
    DpMessage dp;
    while (mIsOn && ReceiveMessageFromAny(&dp) == 0) {
        if (dp.GetMsgType() != DpMessage::kMsgGamePacket) {
            continue;
        }
        mCurrentPlayer = dp.GetPlayerFrom();
        char clientNick[256];
        int32 size;
        if (FindDataBlock(dp, kNetMsgJoinRequest, clientNick, sizeof(clientNick), &size) && size > 0) {
            // Таблица ников отводит на имя 16 байт
            clientNick[size < static_cast<int32>(kMaxNickLength) ? size : kMaxNickLength] = 0;
            AnswerJoinRequest(clientNick, nickname);
        }
    }
}
