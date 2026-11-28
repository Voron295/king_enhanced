#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"

#include <vector>

// Наёмный работник в AI_Player::mCrew. При найме имя пустое, его пишет только
// загрузка сохранения.
struct CompanyMember {
    PlayerId mPlayer;             // +0x00 - хендл водителя
    std::vector<char> mSavedName; // +0x04 - имя работника из сохранения

    // 0x448B30
    CompanyMember();

    explicit CompanyMember(PlayerId player)
        : mPlayer(player) {
    }
};
