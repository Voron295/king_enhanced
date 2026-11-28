#pragma once
#include "core/common.h"
#include "game/ai/PlayerId.h"

// Отчёт о финише, который finishPlayer шлёт кодом 11.
struct RaceFinishReport {
    // Биты mFlags; те же пишет RaceResultMessage
    enum : int32 {
        kFlagWin       = 0x1, // зачётный финиш с призом
        kFlagWinStreak = 0x2  // вторая и дальше победа подряд
    };

    int32 mFlags;            // +0x00
    int32 mWinCount;         // +0x04 счётчик побед игрока
    int32 mStars;            // +0x08 min(sqrt(побед + 1), 3)
    double mLicenceDuration; // случайное 360..719 с
    double mRaceTime;
    double mPrize;
    // Экран итогов незачётного финиша показывает число (100 - mResultFraction * 100);
    // всегда 1.0, так что там выходит 0.
    double mResultFraction;
    double mResultIncome;   // взводится только на зачётном финише, читается только на незачётном
    double mResultExpenses; // никем не пишется
};

// 0x4D7730 - колбэк событий AI-игрока (gRacePlayerEventHandler): коды kVrMsg*.
int RacePlayerEventHandler(PlayerIdNode* node, int32 code, void* arg);
