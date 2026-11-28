#include "game/ai/CompanyMember.h"

#include "game/ai/Player.h" // gPlayersPool

// 0x448B30
CompanyMember::CompanyMember()
    : mPlayer(gPlayersPool.end()) {
}
