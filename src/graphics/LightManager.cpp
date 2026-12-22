#include "LightManager.h"

#include "debug/LightCapture.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/TheGame.h"
#include "game/world/Room.h"
#include "graphics/Renderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/rhi/Programs.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/Matrix.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

// gTheGamePtr - отдельный глобал от gTheGame; движок света читает именно его.

LightManager* gLightManager = nullptr; // 0x6CE540
// 0x69627C - счётчик реально включённых источников
static int32 gLightEnabledCount = 0;

// --- Flicker/fade-машина источника света ---
// Продвигает mFlickerMode(0-5)/mFadeLevel[0,1] по кадрам, edge-детект по счётчику кадров
// GameBase::mPreparedFrame (снимок в mLastFrameStamp). Счётчик растёт до первого вида кадра:
// главный вид, кабина и зеркала делят один шаг.

// 0x4CCCD0 - фаза относительно текущего кадра (kEdge*)
int LightData::FlickerFrameEdge() {
    const int32 frame = static_cast<int32>(gTheGamePtr->mPreparedFrame);
    if (mLastFrameStamp == frame) {
        return kEdgeSameFrame;
    }
    if (!frame) {
        return kEdgeStale;
    }
    if (frame - 1 == mLastFrameStamp) {
        return kEdgePrevFrame;
    }
    return kEdgeStale;
}

// 0x4CCD00 - штамп текущего кадра
void LightData::StampFrame() {
    mLastFrameStamp = static_cast<int32>(gTheGamePtr->mPreparedFrame);
}

// 0x4CCC50 - плавный fade: kFlickerFadeOut гаснет (-mGlobalRate/2 -> 0/выкл), kFlickerFadeIn
// разгорается (+mGlobalRate/2 -> 1/вкл). Сравнение по double-результату, а не по округлённому
// mFadeLevel. Возврат "источник включён"
int LightData::FlickerFade() {
    if (mFlickerMode == kFlickerFadeOut) {
        double v   = mFadeLevel - gTheGamePtr->mGlobalRate * 0.5;
        mFadeLevel = (float)v;
        if (v > 0.0) {
            return 1;
        }
        mFlickerMode = kFlickerOff;
        mFadeLevel   = 0.0f;
        return 0;
    }
    if (mFlickerMode != kFlickerFadeIn) {
        return 0;
    }
    double v   = gTheGamePtr->mGlobalRate * 0.5 + mFadeLevel;
    mFadeLevel = (float)v;
    if (v >= 1.0) {
        mFlickerMode = kFlickerOn;
        mFadeLevel   = 1.0f;
    }
    return 1;
}

// 0x4CCD20 - переход, когда источник уже обрабатывался в этом кадре
int LightData::FlickerStepSameFrame(int on) {
    switch (mFlickerMode) {
        case kFlickerOn:
            mFlickerMode = on ? kFlickerOn : kFlickerFadeOut;
            mFadeLevel   = 1.0f;
            return 1;
        case kFlickerDelayedOn:
            if (!on) {
                mFlickerMode = kFlickerOff;
                mFadeLevel   = 0.0f;
                return 0;
            }
            mFadeLevel   = 0.0f;
            mFlickerMode = kFlickerDelayedOn;
            return 0;
        case kFlickerFadeOut:
            mFlickerMode = kFlickerFadeOut;
            return 1;
        case kFlickerFadeIn:
            mFlickerMode = on ? kFlickerFadeIn : kFlickerFadeOut;
            return 1;
        case kFlickerInitial:
            mFlickerMode = on ? kFlickerOn : kFlickerFadeOut;
            mFadeLevel   = 1.0f;
            return 1;
        case kFlickerOff:
            mFlickerMode = kFlickerOff;
            mFadeLevel   = 0.0f;
            return 0;
        default:
            return 1;
    }
}

// 0x4CCDD0 - переход, когда источник обрабатывался в прошлом кадре
int LightData::FlickerStepPrevFrame(int on) {
    switch (mFlickerMode) {
        case kFlickerOn:
            mFlickerMode = on ? kFlickerOn : kFlickerFadeOut;
            mFadeLevel   = 1.0f;
            return 1;
        case kFlickerDelayedOn:
            if (on) {
                mFadeLevel   = 0.0f;
                mFlickerMode = kFlickerFadeIn;
                return 1;
            }
            mFlickerMode = kFlickerOff;
            mFadeLevel   = 0.0f;
            return 0;
        case kFlickerFadeIn:
            if (on) {
                mFlickerMode = kFlickerFadeIn;
                return FlickerFade();
            }
            mFlickerMode = kFlickerFadeOut;
            return FlickerFade();
        case kFlickerFadeOut:
            mFlickerMode = kFlickerFadeOut;
            return FlickerFade();
        case kFlickerInitial:
            if (on) {
                mFlickerMode = kFlickerOn;
                mFadeLevel   = 1.0f;
                return 1;
            }
            mFlickerMode = kFlickerOff;
            mFadeLevel   = 0.0f;
            return 0;
        case kFlickerOff:
            if (on) {
                mFadeLevel   = 0.0f;
                mFlickerMode = kFlickerFadeIn;
                return FlickerFade();
            }
            mFadeLevel = 0.0f;
            return 0;
        default:
            return 1;
    }
}

// 0x4CCE80 - переход при устаревшем/первом кадре (сброс к вкл/выкл)
int LightData::FlickerStepStale(int on) {
    if (on) {
        mFlickerMode = kFlickerOn;
        mFadeLevel   = 1.0f;
        return 1;
    }
    mFlickerMode = kFlickerOff;
    mFadeLevel   = 0.0f;
    return 0;
}

// 0x4CCEB0 - продвинуть flicker на кадр по фазе edge; turnOn - желаемое
// состояние. Возврат: "источник включён в этом кадре"
int LightData::TickFlicker(int turnOn) {
    int edge = FlickerFrameEdge();
    if (edge == kEdgeSameFrame) {
        return FlickerStepSameFrame(turnOn);
    }
    if (edge == kEdgePrevFrame) {
        return FlickerStepPrevFrame(turnOn);
    }
    if (edge == kEdgeStale) {
        return FlickerStepStale(turnOn);
    }
    return 0;
}

// --- Менеджер и слоты света ---

// 0x4CCF90 - qsort-компаратор по mSortKey (убыв.)
static int LightNodeCompare(const void* pa, const void* pb) {
    const LightNode* a = (const LightNode*)pa;
    const LightNode* b = (const LightNode*)pb;
    if ((double)b->mSortKey > (double)a->mSortKey) {
        return 1;
    }
    if ((double)b->mSortKey >= (double)a->mSortKey) {
        return 0;
    }
    return -1;
}

// 0x4CCF00 - если источник ещё не обработан в этом кадре: штампует кадр и для fade-режимов
// масштабирует RGB узла на mFadeLevel. Возврат: применён ли скейл
static int ScaleNodeByFade(LightData* data, LightNode* node) {
    if (!data->FlickerFrameEdge()) {
        return 0;
    }
    data->StampFrame();
    if (data->mFlickerMode != LightData::kFlickerFadeOut && data->mFlickerMode != LightData::kFlickerFadeIn) {
        return 0;
    }
    float f                   = data->mFadeLevel;
    node->mLight.mDiffuse.mR  = node->mLight.mDiffuse.mR * f;
    node->mLight.mDiffuse.mG  = f * node->mLight.mDiffuse.mG;
    node->mLight.mDiffuse.mB  = f * node->mLight.mDiffuse.mB;
    node->mLight.mSpecular.mR = f * node->mLight.mSpecular.mR;
    node->mLight.mSpecular.mG = f * node->mLight.mSpecular.mG;
    node->mLight.mSpecular.mB = f * node->mLight.mSpecular.mB;
    node->mLight.mAmbient.mR  = f * node->mLight.mAmbient.mR;
    node->mLight.mAmbient.mG  = f * node->mLight.mAmbient.mG;
    node->mLight.mAmbient.mB  = f * node->mLight.mAmbient.mB;
    return 1;
}

// 0x4CD3B0 - запрограммировать узел на девайсе. Приоритет <= 130: включение
// гейтится flicker-машиной (TickFlicker) + fade-скейлом; > 130: всегда по enable
void LightNode::Program(LightManager& owner, int enable, int arg3) {
    if (mPriority <= 130) {
        if (enable || !arg3) {
            int on = mLightData->TickFlicker(enable);
            if (on) {
                ScaleNodeByFade(mLightData, this);
                owner.SetSlotLight(mLightIndex, mLight);
            } else {
                mLightData->StampFrame();
            }
            if (on == mEnabled) {
                return;
            }
            if (on) {
                mEnabled = 1;
                ++gLightEnabledCount;
                owner.EnableSlot(mLightIndex, true);
                return;
            }
            mEnabled = 0;
        } else if (mEnabled != 1) {
            return;
        } else {
            // Свободных слотов нет: источник гаснет сразу, без fade
            mEnabled                 = 0;
            mLightData->mFlickerMode = LightData::kFlickerOff;
            mLightData->mFadeLevel   = 0.0f;
            mLightData->StampFrame();
        }
        --gLightEnabledCount;
        owner.EnableSlot(mLightIndex, false);
        return;
    }

    // Приоритет > 130: всегда по enable, без flicker. Данные уходят в слот при
    // каждом программировании: после пересортировки узел мог сменить слот
    if (!enable) {
        if (!mEnabled) {
            return;
        }
        mEnabled = 0;
        owner.EnableSlot(mLightIndex, false);
        return;
    }
    owner.SetSlotLight(mLightIndex, mLight);
    if (!mEnabled) {
        owner.EnableSlot(mLightIndex, true);
        mEnabled = 1;
    }
}

// 0x4CD070 - пересчитать приоритеты всех узлов, отсортировать по убыванию,
// запрограммировать топ mCapacity, остальные погасить
void LightManager::ResortAndReprogram(Renderer* renderer) {
    if (!mLightCount) {
        mActiveCount = 0;
        return;
    }

    // Приоритет узла: база по типу (point 0 / spot 5 / directional 115) +
    // люминанс diffuse/specular/ambient * 10 + для НЕ-направленных дистанц-спад
    // до пространства текущей комнаты
    for (int i = 0; i < mLightCount; ++i) {
        LightNode* node = &mLightNodes[i];
        double base     = 0.0;
        if (node->mLight.mType == LIGHT_SPOT) {
            base = 5.0;
        } else if (node->mLight.mType == LIGHT_DIRECTIONAL) {
            base = 115.0;
        }
        double key = base + (node->mLight.mDiffuse.mB * 0.11 + node->mLight.mDiffuse.mG * 0.58999997 + node->mLight.mDiffuse.mR * 0.30000001) * 10.0 + (node->mLight.mSpecular.mB * 0.11 + node->mLight.mSpecular.mG * 0.58999997 + node->mLight.mSpecular.mR * 0.30000001) * 10.0 + (node->mLight.mAmbient.mB * 0.11 + node->mLight.mAmbient.mG * 0.58999997 + node->mLight.mAmbient.mR * 0.30000001) * 10.0;
        if (node->mLight.mType != LIGHT_DIRECTIONAL) {
            Matrix m; // identity; GetMatrix перезаписывает
            gTheGamePtr->mCurrentRoom->GetSpace()->GetMatrix(m);
            Vector3 d {m.pos.x - node->mLight.mPosition.x, m.pos.y - node->mLight.mPosition.y, 0.0f};
            key = (1.0 - d.Length() / renderer->GetView().mFarPlane) * 75.0 + key;
        }
        node->mSortKey = (float)((double)node->mPriority * 0.39215687 + key);
    }

    qsort(mLightNodes, mLightCount, sizeof(LightNode), LightNodeCompare);

    mActiveCount = mCapacity >= mLightCount ? mLightCount : mCapacity;

    for (int i = 0; i < mActiveCount; ++i) {
        mLightNodes[i].Program(*this, 1, 0);
    }
    // Источники за пределом mCapacity догорают fade'ом, только пока включённых
    // слотов меньше mCapacity: шейдер получает первые mCapacity включённых
    // слотов по номеру, и лишние вытесняли бы верх рейтинга
    int32 enabled = 0;
    for (int i = 0; i < mActiveCount; ++i) {
        enabled += mLightNodes[i].mEnabled;
    }
    for (int i = mActiveCount; i < mLightCount; ++i) {
        mLightNodes[i].Program(*this, 0, enabled >= mCapacity ? 1 : 0);
        enabled += mLightNodes[i].mEnabled;
    }
}

// 0x4CD5B0 - добавить источник. Копирует RenderLight в узел [mLightCount].
// Если активные слоты полны - ресорт/перепрограмма; иначе инкрементальная
// программа этого узла + инкремент счётчиков. false - узел не добавлен
bool LightManager::AddLight(const RenderLight* light, Renderer* renderer, LightData* data, bool vehicleHeadlight) {
    if (mLightCount >= kLightSlots || !data || !gTheGamePtr) {
        return false;
    }

    if (mLightCount == 0) {
        mNextSequence = 0;
    }
    LightNode* node         = &mLightNodes[mLightCount];
    node->mLightIndex       = FindFreeSlot();
    node->mEnabled          = 0;
    node->mLight            = *light;
    node->mLightData        = data;
    node->mPriority         = data->mPriority;
    node->mSequence         = mNextSequence++;
    node->mVehicleHeadlight = vehicleHeadlight;

    if (mActiveCount >= mCapacity || CountEnabled() >= mCapacity) {
        ++mLightCount;
        ResortAndReprogram(renderer);
        PublishLights(renderer->GetScene());
        return true;
    }

    node->Program(*this, 1, 0);
    ++mActiveCount;
    ++mLightCount;
    PublishLights(renderer->GetScene());
    return true;
}

// 0x4CD500 - снять последний добавленный источник (верх стека света Renderer):
// погасить его слот (если был включён), затем ресорт/перепрограмма. После
// пересортировки он может стоять в массиве где угодно
void LightManager::RemoveTopLight(Renderer* renderer) {
    if (!mLightCount || !gTheGamePtr) {
        return;
    }

    int32 top = 0;
    for (int32 i = 1; i < mLightCount; ++i) {
        if (mLightNodes[i].mSequence > mLightNodes[top].mSequence) {
            top = i;
        }
    }
    LightNode& node = mLightNodes[top];
    if (node.mEnabled) {
        if (node.mPriority <= 130) {
            --gLightEnabledCount;
        }
        EnableSlot(node.mLightIndex, false);
    }
    node = mLightNodes[mLightCount - 1];
    --mLightCount;
    ResortAndReprogram(renderer);
    PublishLights(renderer->GetScene());
}

int32 LightManager::CountEnabled() const {
    int32 count = 0;
    for (int32 i = 0; i < mLightCount; ++i) {
        count += mLightNodes[i].mEnabled;
    }
    return count;
}

int32 LightManager::FindFreeSlot() const {
    bool used[kLightSlots] {};
    for (int32 i = 0; i < mLightCount; ++i) {
        used[mLightNodes[i].mLightIndex] = true;
    }
    int32 slot = 0;
    while (used[slot]) {
        ++slot;
    }
    return slot;
}

void LightManager::SetSlotLight(int32 slot, const RenderLight& light) {
    if (slot >= 0 && slot < kLightSlots) {
        mSlotLights[slot] = light;
    }
}

void LightManager::EnableSlot(int32 slot, bool enable) {
    if (slot >= 0 && slot < kLightSlots) {
        mSlotEnabled[slot] = enable;
    }
}

void LightManager::PublishLights(Scene3D& scene) const {
    rhi::LightConstants lights[rhi::kSceneMaxLights] {};
    bool published[kLightSlots] {};
    bool hidden[kLightSlots] {};
    if (mHideHeadlights) {
        for (int32 i = 0; i < mLightCount; ++i) {
            if (mLightNodes[i].mVehicleHeadlight && mLightNodes[i].mLightIndex >= 0) {
                hidden[mLightNodes[i].mLightIndex] = true;
            }
        }
    }
    uint32 count = 0;
    for (int32 slot = 0; slot < kLightSlots && count < rhi::kSceneMaxLights; ++slot) {
        if (!mSlotEnabled[slot] || hidden[slot]) {
            continue;
        }
        published[slot]                   = true;
        const RenderLight& src            = mSlotLights[slot];
        rhi::LightConstants& dst          = lights[count++];
        const RenderColor* const colors[] = {&src.mDiffuse, &src.mSpecular, &src.mAmbient};
        float* const out[]                = {dst.diffuse, dst.specular, dst.ambient};
        for (uint32 i = 0; i < 3; ++i) {
            out[i][0] = colors[i]->mR;
            out[i][1] = colors[i]->mG;
            out[i][2] = colors[i]->mB;
            out[i][3] = colors[i]->mA;
        }
        dst.position[0]    = src.mPosition.x;
        dst.position[1]    = src.mPosition.y;
        dst.position[2]    = src.mPosition.z;
        dst.position[3]    = src.mRange;
        dst.direction[0]   = src.mDirection.x;
        dst.direction[1]   = src.mDirection.y;
        dst.direction[2]   = src.mDirection.z;
        dst.direction[3]   = src.mFalloff;
        dst.attenuation[0] = src.mAttenuation0;
        dst.attenuation[1] = src.mAttenuation1;
        dst.attenuation[2] = src.mAttenuation2;
        dst.attenuation[3] = static_cast<float>(src.mType);
        dst.spot[0]        = cosf(src.mTheta * 0.5f);
        dst.spot[1]        = cosf(src.mPhi * 0.5f);
    }
    scene.SetLights(lights, count);

    rhi::LightCounters& stats = rhi::gFrameCounters.mLights;
    stats.mPeakSources        = std::max<uint32>(stats.mPeakSources, static_cast<uint32>(mLightCount));
    stats.mPeakEnabled        = std::max<uint32>(stats.mPeakEnabled, static_cast<uint32>(CountEnabled()));
    const bool capture        = gLightCapture.IsCapturing();
    for (int32 i = 0; i < mLightCount; ++i) {
        LightData* const data = mLightNodes[i].mLightData;
        if (!mLightNodes[i].mEnabled || !published[mLightNodes[i].mLightIndex] || !data) {
            continue;
        }
        if (data->mStatLitFrame != rhi::gCounterFrame) {
            data->mStatLitFrame = rhi::gCounterFrame;
            ++stats.mLit;
        }
        if (capture) {
            gLightCapture.MarkLit(data, mLightNodes[i].mLightIndex);
        }
    }
}

void LightManager::SetHideHeadlights(bool hide) {
    mHideHeadlights = hide;
    PublishLights(gScene3D);
}

// 0x4CCFD0 - 255 узлов.
LightManager::LightManager(uint32 capacity) {
    mCapacity   = capacity > 8 ? 8 : capacity;
    mLightNodes = new LightNode[kLightSlots];
    PublishLights(gScene3D);
}

// 0x60D310
LightManager::~LightManager() {
    delete[] mLightNodes;
    mLightNodes = nullptr;
}
