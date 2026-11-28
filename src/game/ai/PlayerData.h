#pragma once
#include "core/common.h"

// Снимок данных игрока, заполняет GetPlayerData 0x43FEB0.
struct PlayerData {
    uint32 mFlags;              // +0x04 <- AI_Player::mFlags (после RefreshPlayerFlags)
    int32 mRole;                // +0x08 <- AI_Player::mRole
    int32 mTractorTechIndex;    // +0x0C <- gEVehicles[PVEH->mId]->mTechIndex; нет PVEH -> -1
    int32 mTractorColorId;      // +0x10 <- EVehicle::mColorId;                нет PVEH -> 0
    const char* mTractorName;   // +0x14 <- EVehicle::mDisplayName;            нет PVEH -> 0
    int32 mTrailerTechIndex;    // +0x18 <- то же по SVEH;                     нет SVEH -> -1
    int32 mTrailerColorId;      // +0x1C - без SVEH не пишется и остаётся мусором
    const char* mTrailerName;   // +0x20 <- EVehicle::mDisplayName;            нет SVEH -> 0
    int32 mVrId;                // +0x24 <- AI_Player::mVrId
    double mMoney;              // +0x28 <- AI_Player::mMoney
    const char* mVrName;        // +0x30 <- AI_Player::mDisplayName (имя VR-личности)
    int32 mDeadlineCount;       // +0x34 <- AI_Player::mLicenceExpiries.size() (страйд 8)
    int32 mSlotIndex;           // +0x38 <- AI_Player::mSlotIndex; читатели берут его как индекс иконки I_icon[]
    double mTimeToLastDeadline; // +0x40 <- GetTimeToLastDeadline (клампится к 0.0)
    int32 mCompetitionSize;     // +0x48 <- AI_Player::mCompetitionSize
    int32 mCompetitionPlace;    // +0x4C <- AI_Player::mCompetitionPlace
    int32 mCrewCount;           // +0x50 <- AI_Player::mCrew.size() (страйд 0x10)
    int32 mNavSign;             // +0x54 <- AI_Player::mNavSign
    double mGauge;              // +0x58 - шкала 0..1: mAdvanceBalance / (mPayRate * 10.0),
                                //         кламп к 1.0; по умолчанию 0.0
    double mEmployeeProfit;     // +0x60 <- AI_Player::mEmployeeProfit
    double mRatingShare;        // +0x68 <- AI_Player::mRatingShare
    double mRating;             // +0x70 <- AI_Player::mRating
    double mTimeLeft;           // +0x78 - остаток времени по заказу либо
                                //         1800.0 - mRaceElapsedTime; иначе 0.0
    double mStateTime;          // +0x80 <- AI_Player::mRaceElapsedTime после пересчёта
    uint8 mBusy;                // +0x88 - идёт гонка, род 5, есть заказы или IsCompetitor
    double mCapital;            // +0x90 <- GetPlayerCapital
    double mVirtualCapital;     // +0x98 <- GetPlayerVirtualCapital
    double mSpeed;              // +0xA0 <- AI_Player::mSpeed; при бите 4 mFlags -> 0.0
    double mVolume;             // +0xA8 - заполняет GetPlayerLoadAndVolume
    double mLoad;               // +0xB0 - она же
    int32 mSex;                 // +0xB8 <- VrIdentityEntry::mSex; нет личности -> 1
};
