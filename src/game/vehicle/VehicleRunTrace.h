#pragma once
#include "core/GameApp.h"
#include "core/common.h"
#include "game/ai/Player.h"

// Трейс-запись per-frame логики машины в state-dump

inline void RunTrace(const char* s) {
    if (gConsoleEnabled != 0) {
        gStateDumpFile.WriteString(s);
    }
}
