#pragma once
#include "core/common.h"

// 0x6CEA10 - таблица игроков сетевой сессии. Флаг готовности ставит в 1
// MenuNode::RenderMenu, счётчик сбрасывает ResetPlayersMpData
struct MpPlayersData {
    int mCount;
    char mNicknames[8][16];
    int mLoadedFlags[8];

    // 0x50C790 - номер игрока с этим ником либо -1
    int GetPlayerIdByName(const char* name) const;
    // 0x50C7F0 - добавить игрока; ник уже есть - 0xFF. Предел в 8 игроков не
    // проверяется: его проверяет вызывающий TryToAddPlayerMp
    int AddNewPlayer(const char* name);
};

extern MpPlayersData gPlayersMpData;

// 0x5131B0 - callback сетевого слоя: новый игрок лобби, при полном списке 0xFF
int TryToAddPlayerMp(const char* name);
