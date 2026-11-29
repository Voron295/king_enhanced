#include "game/tasks/viewer/ViewerSounds.h"

#include "game/world/NamedResourceStorage.h"

// 0x4E0300. Порядок вызовов GetByName важен: четыре поля берут фолбэк с уже заполненного соседа.
void ViewerSounds::Init() {
    mExplos  = NamedResourceStorage::GetByName<Sound>("explosSound");
    mStart   = NamedResourceStorage::GetByName<Sound>("startSound");
    mStart0  = NamedResourceStorage::GetByName<Sound>("start0Sound");
    mStopEng = NamedResourceStorage::GetByName<Sound>("stop_engSound");
    mShake   = NamedResourceStorage::GetByName<Sound>("shakeSound");
    mBreak   = NamedResourceStorage::GetByName<Sound>("breakSound");
    mHit     = NamedResourceStorage::GetByName<Sound>("hitSound");
    mCrash2  = NamedResourceStorage::GetByName<Sound>("crash2Sound");
    mCrash4a = NamedResourceStorage::GetByName<Sound>("crash4aSound");
    mCrash9  = NamedResourceStorage::GetByName<Sound>("crash9Sound");
    mHitMe   = NamedResourceStorage::GetByName<Sound>("hitmeSound");
    mHitGrnd = NamedResourceStorage::GetByName<Sound>("hitgrndSound");
    mHorn    = NamedResourceStorage::GetByName<Sound>("hornSound");
    mBigHorn = NamedResourceStorage::GetByName<Sound>("bighornSound");
    mExtCar  = NamedResourceStorage::GetByName<Sound>("extcarSound");
    if (mExtCarSecond) {
        mExtCarSecond->StopVoice();
    }
    mExtCarSecond.reset(mExtCar ? new Sound(mExtCar->mName, mExtCar->m_dFileId, mExtCar->mFlags) : nullptr);

    mHelicopter = NamedResourceStorage::GetByName<Sound>("helicopterSound");
    if (!mHelicopter) {
        mHelicopter = mExtCar;
    }

    mStones   = NamedResourceStorage::GetByName<Sound>("stonesSound");
    mWater    = NamedResourceStorage::GetByName<Sound>("waterSound");
    mIdle     = NamedResourceStorage::GetByName<Sound>("idleSound");
    mFull     = NamedResourceStorage::GetByName<Sound>("fullSound");
    mJIdle    = NamedResourceStorage::GetByName<Sound>("jidleSound");
    mJFull    = NamedResourceStorage::GetByName<Sound>("jfullSound");
    mGear     = NamedResourceStorage::GetByName<Sound>("gearSound");
    mRepair   = NamedResourceStorage::GetByName<Sound>("repairSound");
    mApplause = NamedResourceStorage::GetByName<Sound>("applauseSound");
    mCarHorn  = NamedResourceStorage::GetByName<Sound>("carhornSound");
    mOvation  = NamedResourceStorage::GetByName<Sound>("ovationSound");
    mPss2     = NamedResourceStorage::GetByName<Sound>("pss2Sound");
    mPss      = NamedResourceStorage::GetByName<Sound>("pssSound");

    mAntiRadar = NamedResourceStorage::GetByName<Sound>("antiradarSound");
    if (!mAntiRadar) {
        mAntiRadar = mHorn;
    }

    mStartGloch = NamedResourceStorage::GetByName<Sound>("startglochSound");
    if (!mStartGloch) {
        mStartGloch = mApplause;
    }

    // Фолбэк перевёрнут: подмена происходит при удачном поиске, поэтому mPss1 - "pss2Sound", когда
    // "pssSound" нашёлся, и ноль, когда не нашёлся.
    mPss1 = NamedResourceStorage::GetByName<Sound>("pssSound");
    if (mPss1) {
        mPss1 = mPss2;
    }

    mStopFadeFrames  = 1;
    mCameraSoundTime = 0.0f;

    mKriak = NamedResourceStorage::GetByName<Sound>("kriakSound");
    if (!mKriak) {
        mKriak = mRepair;
    }

    mSqueak        = NamedResourceStorage::GetByName<Sound>("squeakSound");
    mHitGluhF      = NamedResourceStorage::GetByName<Sound>("hit_gluh_fSound");
    mHitGluhM      = NamedResourceStorage::GetByName<Sound>("hit_gluh_mSound");
    mHitGluhR      = NamedResourceStorage::GetByName<Sound>("hit_gluh_rSound");
    mHitGluhSqueak = NamedResourceStorage::GetByName<Sound>("hit_gluh_squeakSound");
    mHitDef1       = NamedResourceStorage::GetByName<Sound>("hit_def1Sound");
    mHitDef2       = NamedResourceStorage::GetByName<Sound>("hit_def2Sound");
    mHitDefFara    = NamedResourceStorage::GetByName<Sound>("hit_def_faraSound");
    mHitSuspension = NamedResourceStorage::GetByName<Sound>("hit_suspensionSound");
    mHitSign       = NamedResourceStorage::GetByName<Sound>("hit_signSound");
    mHitIronPillar = NamedResourceStorage::GetByName<Sound>("hit_ironpillarSound");
    mHitBullet     = NamedResourceStorage::GetByName<Sound>("hit_bulletSound");
}
