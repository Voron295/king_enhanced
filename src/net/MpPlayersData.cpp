#include "net/MpPlayersData.h"

#include "net/NetSession.h"

#include <cstring>

MpPlayersData gPlayersMpData {}; // 0x6CEA10

int MpPlayersData::GetPlayerIdByName(const char* name) const {
    int id = 0;
    while (id < mCount && std::strcmp(name, mNicknames[id]) != 0) {
        ++id;
    }
    return id < mCount ? id : -1;
}

int MpPlayersData::AddNewPlayer(const char* name) {
    if (GetPlayerIdByName(name) != -1) {
        return NetSession::kNoLobbySlot;
    }
    std::strcpy(mNicknames[mCount], name);
    mLoadedFlags[mCount] = 0;
    return mCount++;
}

int TryToAddPlayerMp(const char* name) {
    if (gPlayersMpData.mCount >= 8) {
        return NetSession::kNoLobbySlot;
    }
    return gPlayersMpData.AddNewPlayer(name);
}
