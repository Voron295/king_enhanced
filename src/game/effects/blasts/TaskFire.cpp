#include "game/effects/blasts/TaskFire.h"

#include "core/KingRand.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockLamp.h"
#include "game/core/GameBase.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/EffectSettings.h"
#include "game/effects/particles/SmokePuffParticle.h"
#include "game/tasks/TaskManager.h"
#include "math/EngineAxes.h"

#include <cmath>

namespace {

// 0x696754 - одна лампа на все огни
BlockLamp* gFireLamp = nullptr;

// Случайное в [-2, 2): первая выборка - вычитаемое
float RandomSpread() {
    const float first = static_cast<float>(VisualRand() * static_cast<double>(kKingRandScale));
    return static_cast<float>((VisualRand() * static_cast<double>(kKingRandScale) - first) * 2.0);
}

float RandomScale() {
    return static_cast<float>(VisualRand() * static_cast<double>(1.5259255e-05f) + 1.0f);
}

} // namespace

TaskFire::TaskFire(TheGame* game, const Vector3* pos, const Vector3* velocity, float lifetime)
    : Task(0, "mnFire") {
    mHeavy           = 0;
    mGame            = game;
    mPos             = *pos;
    mVelocity        = *velocity;
    mLifetime        = lifetime;
    mSmokeShare      = 0.5f;
    mAge             = 0.0f;
    mFlickerTime     = 0.0f;
    mFlickerPeriod   = 0.25f;
    mWobbleX         = RandomSpread();
    mWobbleY         = RandomSpread();
    mWobbleScale     = RandomScale();
    mPrevWobbleX     = RandomSpread();
    mPrevWobbleY     = RandomSpread();
    mPrevWobbleScale = RandomScale();
    EnsureLamp();
    mGame->mTaskManager.Add(this);
}

// Лампа общая: гаснет со смертью любого огня, следующий огонь создаёт её заново
TaskFire::~TaskFire() {
    BlockLamp::Retire(gFireLamp);
    gFireLamp = nullptr;
}

void TaskFire::EnsureLamp() {
    if (gFireLamp || !(gFireSmokeDensity > 0.5f)) {
        return;
    }
    gFireLamp              = new BlockLamp("ThrowLamp");
    gFireLamp->mEmitsLight = 1;
    gFireLamp->mHidden     = 1;
    LightData& light       = gFireLamp->mLight;
    light.mType            = LightData::kTypePoint;
    light.mPosition        = mPos;
    light.mIntensity       = 1.0f;
    light.mColorR          = gFireLightColorR[0];
    light.mColorG          = gFireLightColorG[0];
    light.mColorB          = gFireLightColorB[0];
    light.mAttenuation0    = 1.0f;
    light.mAttenuation1    = 0.0f;
    light.mAttenuation2    = 0.01f;
    light.mPriority        = 70;
    if (mGame->mBackgroundObject) {
        mGame->mBackgroundObject->AddBlock(0, gFireLamp);
    }
}

void TaskFire::Process() {
    // Ниже 7 кадров/с огонь у самой камеры гаснет без дыма
    if (!(1.0 / mGame->mGlobalRate >= 7.0f)) {
        const Vector3 toCamera = mGame->mViewPos.ToVector3() - mPos;
        if (!(toCamera.Length() >= 2.0f)) {
            CreateNode(1);
            return;
        }
    }

    mAge            = static_cast<float>(mGame->mGlobalRate + mAge);
    float remaining = static_cast<float>((mLifetime - mAge) / mLifetime);
    // NaN - ноль
    if (!(remaining >= 0.0f)) {
        remaining = 0.0f;
    } else if (remaining > 1.0f) {
        remaining = 1.0f;
    }

    mFlickerTime = static_cast<float>(mGame->mGlobalRate + mFlickerTime);
    if (mFlickerTime > mFlickerPeriod) {
        mFlickerTime     = 0.0f;
        mPrevWobbleX     = mWobbleX;
        mPrevWobbleY     = mWobbleY;
        mPrevWobbleScale = mWobbleScale;
        mWobbleX         = RandomSpread();
        mWobbleY         = RandomSpread();
        mWobbleScale     = RandomScale();
    }
    // Вес новой цели падает от 1 к 0 за период
    double blend = (static_cast<double>(mFlickerPeriod) - mFlickerTime) / mFlickerPeriod;
    if (!(blend >= 0.0)) {
        blend = 0.0;
    } else if (blend > 1.0) {
        blend = 1.0;
    }
    const float swayX   = static_cast<float>((1.0 - blend) * mPrevWobbleX + blend * mWobbleX);
    const float swayY   = static_cast<float>((1.0 - blend) * mPrevWobbleY + blend * mWobbleY);
    const float sway    = static_cast<float>((1.0 - blend) * mPrevWobbleScale + blend * mWobbleScale);
    const float fade    = remaining > 0.75f ? remaining : 0.75f;
    const Vector3 drift = mVelocity + gWorldRight * swayX + gWorldFront * swayY;
    if (FireEmitChance()) {
        if (mHeavy) {
            Vector3 velocity = drift * (fade + 0.1f) * sway;
            EmitFireSmoke(&mPos, &velocity, 1.0f);
        } else {
            Vector3 velocity = drift * (fade + 0.15f) * sway;
            EmitFireSmokeLite(&mPos, &velocity, mSmokeShare);
        }
    }

    if (!gFireLamp) {
        EnsureLamp();
    }
    if (gFireLamp) {
        // Кадр мерцания 10 раз в секунду по таблице из 31 цвета
        const uint32 frame = static_cast<uint32>(static_cast<int32>(std::floor(static_cast<double>(mAge) / 0.1f))) % 31u;
        float brightness;
        if (remaining > 0.5f) {
            brightness = remaining;
        } else if (remaining > 0.25f) {
            brightness = 0.5f;
        } else {
            brightness = remaining + 0.25f;
        }
        gFireLamp->mLight.mColorR = brightness * gFireLightColorR[frame];
        gFireLamp->mLight.mColorG = brightness * gFireLightColorG[frame];
        gFireLamp->mLight.mColorB = brightness * gFireLightColorB[frame];
    }

    if (mAge > mLifetime) {
        CreateNode(1);
    } else {
        AddNodeToManager(1);
    }
}
