#include "game/ai/AiCheatCode.h"

#include "game/ai/AiWorldStart.h" // AddPlayerLicences
#include "game/ai/Player.h"       // GetMainPlayer, StateDumpMark
#include "game/economy/Obstacle.h"

// 0x445D90
void aiCheatCode(int32 code) {
    static const char* const kName = "aiCheatCode(int code)";
    StateDumpMark("\r\nSTART:");
    gStateDumpFile.WriteString(kName);
    if (code == kAiCheatClearObstacles) {
        DeactivateAllObstacles();
    } else if (code == kAiCheatLottery) {
        PlayerId player = GetMainPlayer();
        if (player != gPlayersPool.end()) {
            player->mMoney += 50000.0;
            AddPlayerLicences(player, 720.0, 1);
        }
    }
    StateDumpMark("\r\nCOMPL:");
    gStateDumpFile.WriteString(kName);
}
