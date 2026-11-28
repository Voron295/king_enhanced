#pragma once
#include "core/common.h"

enum : int32 {
    kAiCheatClearObstacles = 2, // SLROADS: снять все выставленные завалы
    kAiCheatLottery        = 3  // SLLOTTERY: главному игроку +50000 наличными и лицензия на 720 с
};

// 0x445D90 - чит-код AI-слоя kAiCheat*. Прочие коды только отмечаются в
// state-dump.
void aiCheatCode(int32 code);
