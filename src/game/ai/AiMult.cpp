#include "game/ai/AiMult.h"

#include "core/GameHeap.h"
#include "game/ai/AiWorldStart.h"
#include "game/ai/Player.h"
#include "game/config/GameCnfLoad.h"
#include "game/core/TheGame.h"
#include "game/world/WorldLoad.h"
#include "net/InetDataRead.h"
#include "net/InetDataWrite.h"
#include "net/InetMessage.h"
#include "net/NetTransport.h"
#include "ui/menu/MenuControls.h"

#include <algorithm>
#include <cstring>

// 0x66F62C
static const uint32 kMpProtocolVersion = 0x82345638;

static const int32 kTagPLYD = InetMakeTag('P', 'L', 'Y', 'D');
static const int32 kTagPLYX = InetMakeTag('P', 'L', 'Y', 'X');
static const int32 kTagNBLK = InetMakeTag('N', 'B', 'L', 'K');
static const int32 kTagSBLK = InetMakeTag('S', 'B', 'L', 'K');

// 0x46E2F0
int32 MpGetMyOrder() {
    return gIsMultiplayerRunning ? gMpMyOrderParam : 0;
}

// 0x46E310
int32 MpGetParticipantCount() {
    return gIsMultiplayerRunning ? static_cast<int32>(gMpParticipants.size()) : 1;
}

// 0x46D740
void InitMpParticipants() {
    gMpParticipants.clear();
    gMpParticipants.reserve(8);
    gMpServer = nullptr;
    gMpLocal  = nullptr;

    for (const uint32 id : gNetTransport.GetRemotePlayers()) {
        MpParticipant remote;
        remote.mNetId = id;
        gMpParticipants.push_back(remote);
    }
    MpParticipant self;
    self.mIsLocal = 1;
    self.mNetId   = gNetTransport.GetLocalPlayerId();
    gMpParticipants.push_back(self);

    std::stable_sort(gMpParticipants.begin(), gMpParticipants.end(), [](const MpParticipant& a, const MpParticipant& b) {
        return a.mNetId < b.mNetId;
    });

    size_t localIndex = 0;
    while (!gMpParticipants[localIndex].mIsLocal) {
        ++localIndex;
    }
    gMpLocal        = &gMpParticipants[localIndex];
    gMpMyOrderParam = static_cast<int32>(localIndex);

    // gMpRestoreFromSave здесь означает "эта станция - сервер"
    if (gMpRestoreFromSave) {
        gMpLocal->mIsServer = 1;
        gMpServer           = gMpLocal;

        const uint32 serverId = gMpLocal->mNetId;
        InetMessage message;
        message.AddDataBlock(kNetMsgServerId, &serverId, sizeof(serverId));
        SendMessageToAllPlayers(message.GetData(), message.GetDataLength());
    }
}

// 0x46DE20
void SendSomePosDataToMp(AI_Player* player) {
    if (!gIsMultiplayerRunning || !gMpLocal) {
        return;
    }

    if (player->mRole == kRoleHuman) {
        player->mOwnerStationId = static_cast<int32>(gMpLocal->mNetId);
    } else {
        // Запись AI достаётся наименее загруженной станции; при равенстве - первой
        MpParticipant* owner = &gMpParticipants.front();
        for (MpParticipant& station : gMpParticipants) {
            if (station.mOwnedPlayers < owner->mOwnedPlayers) {
                owner = &station;
            }
        }
        ++owner->mOwnedPlayers;
        player->mOwnerStationId = static_cast<int32>(owner->mNetId);
        if (owner->mNetId != gMpLocal->mNetId) {
            player->mFlags |= AI_Player::kFlagRemoteOwned;
        }
    }

    std::vector<char> state;
    InetWriteRaw(state, kMpProtocolVersion);
    player->WriteVehData(state);

    InetMessage message;
    message.AddDataBlock(kNetMsgNewPlayer, state.data(), static_cast<int32>(state.size()));
    SendMessageToAllPlayers(message.GetData(), message.GetDataLength());
}

// 0x46E0B0
void SyncMultiplayerData() {
    if (!gIsMultiplayerRunning || !gMpSyncEnabled) {
        return;
    }
    TheGame* const game = gMenuControls ? gMenuControls->GetTheGame() : nullptr;
    if (!game) {
        return;
    }

    if (!game->IsNetSendDue()) {
        return;
    }
    std::vector<char> state;
    for (PlayerId p = gPlayersPool.begin(); p != gPlayersPool.end(); ++p) {
        if ((p->mFlags & AI_Player::kFlagRemoteOwned) != 0) {
            continue;
        }
        state.clear();
        p->WriteMpState(state);
        game->mFramePacket.AddDataBlock(kNetMsgPlayerState, state.data(), static_cast<int32>(state.size()));
    }
}

static void MpRefreshRemoteFlag(AI_Player& ai) {
    if (static_cast<uint32>(ai.mOwnerStationId) == gMpLocal->mNetId) {
        ai.mFlags &= ~AI_Player::kFlagRemoteOwned;
    } else {
        ai.mFlags |= AI_Player::kFlagRemoteOwned;
    }
}

static PlayerId MpFindPlayer(const char* name) {
    return AiFindPlayerByName(gPlayersPool.begin(), gPlayersPool.end(), name);
}

// Заголовок под-блока {тег, размер тела}; false - под-блок выходит за end
static bool MpReadBlockHeader(const char* at, const char* end, int32* tag, const char** body, int32* size) {
    if (end - at < 8) {
        return false;
    }
    std::memcpy(tag, at, 4);
    std::memcpy(size, at + 4, 4);
    *body = at + 8;
    return *size >= 0 && *size <= end - *body;
}

// mFlags из блока состояния без разбора записи: в "PLYX" это первое поле, в
// "NBLK"/"SBLK" внутри "PLYD" - второе. Блок без флагов оставляет *flags нулём,
// как у только что созданной записи. false - блок не помещается в сообщение
static bool MpPeekStateFlags(const char* block, const char* end, uint32* flags) {
    *flags = 0;

    int32 tag        = 0;
    int32 size       = 0;
    const char* body = nullptr;
    if (!MpReadBlockHeader(block, end, &tag, &body, &size)) {
        return false;
    }
    if (tag == kTagPLYX) {
        if (size < 4) {
            return false;
        }
        std::memcpy(flags, body, 4);
        return true;
    }
    if (tag != kTagPLYD) {
        return true;
    }

    const char* const bodyEnd = body + size;
    const char* at            = body;
    while (at != bodyEnd) {
        int32 subTag        = 0;
        int32 subSize       = 0;
        const char* subBody = nullptr;
        if (!MpReadBlockHeader(at, bodyEnd, &subTag, &subBody, &subSize)) {
            return false;
        }
        if (subTag == kTagNBLK || subTag == kTagSBLK) {
            if (subSize < 8) {
                return false;
            }
            std::memcpy(flags, subBody + 4, 4);
            return true;
        }
        const int32 padded = (subSize + 3) & ~3;
        if (padded > bodyEnd - subBody) {
            return false;
        }
        at = subBody + padded;
    }
    return true;
}

static void MpOnServerId(const char* data, int32 size) {
    // Сервер сам такое сообщение не принимает
    if (gMpRestoreFromSave || size < 4) {
        return;
    }
    uint32 serverId = 0;
    std::memcpy(&serverId, data, 4);
    for (MpParticipant& station : gMpParticipants) {
        if (station.mNetId == serverId) {
            gMpServer         = &station;
            station.mIsServer = 1;
            return;
        }
    }
}

static void MpOnNewPlayer(char* data, int32 size) {
    if (size <= 4) {
        return;
    }
    uint32 version = 0;
    std::memcpy(&version, data, 4);
    if (version != kMpProtocolVersion) {
        return;
    }
    char* cursor = data + 4;
    if (!std::memchr(cursor, 0, static_cast<size_t>(size - 4))) {
        return;
    }
    // Проверка идёт до создания записи: созданная сразу попадает в пул
    if (MpFindPlayer(cursor) != gPlayersPool.end()) {
        return;
    }

    AI_Player* const player = InitNewPlayerByName(const_cast<char*>(gPoolFreeListsText));
    player->ProcessVehData(&cursor);
    MpRefreshRemoteFlag(*player);

    const PlayerId p = RegisterPlayer(player);
    BroadcastSpawn(p);
    if (gGameMode == kGameModeRaces || gGameMode == kGameModeTrial) {
        MarkPlayerAsRacer(p);
    }
}

static void MpOnPlayerState(char* data, int32 size) {
    if (size <= 0) {
        return;
    }
    const char* const end     = data + size;
    const char* const nameEnd = static_cast<const char*>(std::memchr(data, 0, static_cast<size_t>(size)));
    if (!nameEnd) {
        return;
    }
    const PlayerId p = MpFindPlayer(data);
    if (p == gPlayersPool.end()) {
        return;
    }
    uint32 newFlags = 0;
    if (!MpPeekStateFlags(nameEnd + 1, end, &newFlags)) {
        return;
    }

    // Станция-владелец сняла бит заезда: финиш отыгрывается до применения состояния
    if ((newFlags & AI_Player::kFlagRacing) == 0 && (p->mFlags & AI_Player::kFlagRacing) != 0) {
        FinishRacingPlayer(p);
    }

    char* cursor = data;
    p->ProcessVehData(&cursor);
    MpRefreshRemoteFlag(*p);
}

// 0x46D9C0
int32 ProcessMpPlayerMessage(int32 msgId, char* data, int32 size) {
    if (msgId < kNetMsgMpPlayerFirst || msgId > kNetMsgMpPlayerLast) {
        return 0;
    }
    // Сообщение вне готовой сетевой сессии пропускается
    if (!gIsMultiplayerRunning || !gMpLocal || !gAiSubsystemInitialized) {
        return 1;
    }

    switch (msgId) {
        case kNetMsgNewPlayer:
            MpOnNewPlayer(data, size);
            break;
        case kNetMsgPlayerState:
            MpOnPlayerState(data, size);
            break;
        case kNetMsgServerId:
            MpOnServerId(data, size);
            break;
        default:
            break;
    }
    return 1;
}
