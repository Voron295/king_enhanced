#pragma once
#include "audio/Sound.h"
#include "core/common.h"

#include <memory>

// Таблица хэндлов звуков игрового вида: 45 ресурсов, служебные поля в хвосте и второй голос extcar.
// Заполняет её TheGame::OnSessionStart, читают Viewer и звуковой слой машины.
struct ViewerSounds {
    Sound* mBreak {};         // 0x00 "breakSound"
    Sound* mHit {};           // 0x04 "hitSound"
    Sound* mCrash2 {};        // 0x08 "crash2Sound"
    Sound* mCrash4a {};       // 0x0C "crash4aSound"
    Sound* mCrash9 {};        // 0x10 "crash9Sound"
    Sound* mHitMe {};         // 0x14 "hitmeSound"
    Sound* mHitGrnd {};       // 0x18 "hitgrndSound"
    Sound* mShake {};         // 0x1C "shakeSound"
    Sound* mStart {};         // 0x20 "startSound"
    Sound* mStart0 {};        // 0x24 "start0Sound"
    Sound* mStopEng {};       // 0x28 "stop_engSound"
    Sound* mExplos {};        // 0x2C "explosSound" - подрыв седла (читает Viewer)
    Sound* mIdle {};          // 0x30 "idleSound"
    Sound* mFull {};          // 0x34 "fullSound"
    Sound* mJIdle {};         // 0x38 "jidleSound"
    Sound* mJFull {};         // 0x3C "jfullSound"
    Sound* mGear {};          // 0x40 "gearSound"
    Sound* mHorn {};          // 0x44 "hornSound"
    Sound* mBigHorn {};       // 0x48 "bighornSound"
    Sound* mExtCar {};        // 0x4C "extcarSound"
    Sound* mStones {};        // 0x50 "stonesSound"
    Sound* mWater {};         // 0x54 "waterSound"
    Sound* mHelicopter {};    // 0x58 "helicopterSound" (фолбэк - mExtCar)
    Sound* mRepair {};        // 0x5C "repairSound" - ремонт (читает Viewer)
    Sound* mApplause {};      // 0x60 "applauseSound"
    Sound* mCarHorn {};       // 0x64 "carhornSound"
    Sound* mOvation {};       // 0x68 "ovationSound"
    Sound* mPss {};           // 0x6C "pssSound"
    Sound* mPss2 {};          // 0x70 "pss2Sound"
    Sound* mAntiRadar {};     // 0x74 "antiradarSound" (фолбэк - mHorn)
    Sound* mStartGloch {};    // 0x78 "startglochSound" (фолбэк - mApplause)
    Sound* mPss1 {};          // 0x7C "pssSound" - фолбэк перевёрнут
    Sound* mKriak {};         // 0x80 "kriakSound" (фолбэк - mRepair)
    Sound* mHitGluhF {};      // 0x84 "hit_gluh_fSound"
    Sound* mHitGluhM {};      // 0x88 "hit_gluh_mSound"
    Sound* mHitGluhR {};      // 0x8C "hit_gluh_rSound"
    Sound* mHitGluhSqueak {}; // 0x90 "hit_gluh_squeakSound"
    Sound* mHitDef1 {};       // 0x94 "hit_def1Sound"
    Sound* mHitDef2 {};       // 0x98 "hit_def2Sound"
    Sound* mHitDefFara {};    // 0x9C "hit_def_faraSound"
    Sound* mHitSuspension {}; // 0xA0 "hit_suspensionSound"
    Sound* mHitSign {};       // 0xA4 "hit_signSound"
    Sound* mHitIronPillar {}; // 0xA8 "hit_ironpillarSound"
    Sound* mHitBullet {};     // 0xAC "hit_bulletSound"
    Sound* mSqueak {};        // 0xB0 "squeakSound"
    // 0xB4 - радиусы слышимости звуков ударов по слотам mHitGluhF..mHitBullet (кольцо ударов
    // Vehicle)
    float mHitRadius[11] {4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f};
    // 0xE0 - счётчик кадров затухания stop_eng; знаковый, на 128-м кадре переполняется в -128.
    // Init и TheGame::OnSessionEnd ставят 1, запуск двигателя - 0
    int8 mStopFadeFrames {};
    // 0xE4 - таймер звуков камеры
    float mCameraSoundTime {};
    // Второй голос extcar: тот же файл и петля, своя точка
    std::unique_ptr<Sound> mExtCarSecond;

    // 0x4E0280
    ViewerSounds() = default;

    // 0x4E0300 - разложить хэндлы по именам ресурсов.
    void Init();
};

inline ViewerSounds gViewerSounds; // 0x6D1CF0
