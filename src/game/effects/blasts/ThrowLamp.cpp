#include "game/effects/blasts/ThrowLamp.h"

#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockLamp.h"
#include "game/core/GameBase.h"

namespace {

// 0x6F66D0 - голова списка живых вспышек
ThrowLamp* gThrowLampList = nullptr;

// Тёплый цвет лампы: R как есть, G и B - доли от него; литералы дают точные биты,
// дробь 190.0f/255.0f дала бы соседний float
const float kLampGreenFactor = 0.94117647f; // 0x3F70F0E9
const float kLampBlueFactor  = 0.74509799f; // 0x3F3EBEBE

const float kMinIntensity = 0.05f;
const float kMaxIntensity = 1.0f;

} // namespace

// 0x594990
ThrowLamp::ThrowLamp(GameBase* game, const Vector3* pos, float intensity, float lifetime, float attenuation2) {
    mPrev     = nullptr;
    mNext     = nullptr;
    mPosition = *pos;

    mLamp = new BlockLamp("ThrowLamp");

    mLamp->mEmitsLight = 1;
    mLamp->mHidden     = 1;

    mLamp->mLight.mType      = LightData::kTypePoint;
    mLamp->mLight.mPosition  = mPosition;
    mLamp->mLight.mIntensity = 1.0f;
    mLamp->mLight.mColorR    = intensity;
    // Промежуточное произведение не округляется до float
    mLamp->mLight.mColorG =
        static_cast<float>(static_cast<double>(intensity) * static_cast<double>(kLampGreenFactor));
    mLamp->mLight.mColorB =
        static_cast<float>(static_cast<double>(intensity) * static_cast<double>(kLampBlueFactor));
    mLamp->mLight.mAttenuation0 = 1.0f;
    mLamp->mLight.mAttenuation1 = 0.0f;
    mLamp->mLight.mAttenuation2 = attenuation2;
    mLamp->mLight.mPriority     = 70;

    // Светильник вешается в mBackgroundObject, список 0
    if (game->mBackgroundObject) {
        game->mBackgroundObject->AddBlock(0, mLamp);
    }

    mLifetime  = lifetime;
    mStartTime = static_cast<float>(game->mTimePassed);
}

// 0x594B00 - вставить узел перед head. Голова списка переезжает на нас, если
// head сам был головой (у него нет mPrev)
void ThrowLamp::LinkBefore(ThrowLamp* head) {
    if (!head) {
        gThrowLampList = this;
        return;
    }

    mNext = head;
    mPrev = head->mPrev;
    if (head->mPrev) {
        head->mPrev->mNext = this;
    } else {
        gThrowLampList = this;
    }
    head->mPrev = this;
}

// 0x594B40
void ThrowLamp::Unlink() {
    if (this == gThrowLampList) {
        gThrowLampList = mNext;
    }
    if (mNext) {
        mNext->mPrev = mPrev;
    }
    if (mPrev) {
        mPrev->mNext = mNext;
    }
    mPrev = nullptr;
    mNext = nullptr;
}

// 0x594B70
void ThrowLamp::DestroyLamp() {
    BlockLamp::Retire(mLamp);
    mLamp = nullptr;
}

// 0x594BA0 - продвинуть вспышку; 0 = отжила. Фаза считается в double, NaN - живая ветка.
// mLamp не проверяется на null
int ThrowLamp::Update(float time) {
    const double phase = (static_cast<double>(time) - static_cast<double>(mStartTime)) / static_cast<double>(mLifetime);
    if (phase > 1.0) {
        return 0;
    }
    mLamp->mLight.mIntensity = static_cast<float>(1.0 - phase);
    return 1;
}

// 0x594C30 - фабрика вспышки. NaN и intensity < 0.05 - выход; intensity <= 1.0 - как есть
void ThrowLamp::Spawn(GameBase* game, const Vector3* pos, float intensity, float lifetime, float attenuation2) {
    if (!(intensity >= kMinIntensity)) {
        return;
    }

    ThrowLamp* lamp;
    if (intensity > kMaxIntensity) {
        lamp = new ThrowLamp(game, pos, kMaxIntensity, lifetime, attenuation2);
    } else {
        lamp = new ThrowLamp(game, pos, intensity, lifetime, attenuation2);
    }

    lamp->LinkBefore(gThrowLampList);
}

// 0x594BE0 - прокрутить список. Следующий узел снимается до расцепления,
// иначе Unlink его обнулит
void ThrowLamp::UpdateAll(float time) {
    ThrowLamp* node = gThrowLampList;
    while (node) {
        if (node->Update(time)) {
            node = node->mNext;
            continue;
        }

        ThrowLamp* const next = node->mNext;
        node->Unlink();
        node->DestroyLamp();
        delete node;
        node = next;
    }
}

// 0x594D10 - снести весь список. Узлы не расцепляются поштучно, голова обнуляется в конце
void ThrowLamp::DestroyAll() {
    ThrowLamp* node = gThrowLampList;
    while (node) {
        ThrowLamp* const next = node->mNext;
        node->DestroyLamp();
        delete node;
        node = next;
    }
    gThrowLampList = nullptr;
}
