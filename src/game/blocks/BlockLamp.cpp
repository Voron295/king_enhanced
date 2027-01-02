#include "BlockLamp.h"

#include "game/blocks/ModelInstanceState.h"
#include "graphics/LightManager.h"
#include "graphics/Renderer.h"
#include "io/GameFile.h"
#include "math/EngineAxes.h"

#include <cstring>
#include <vector>

static std::vector<BlockLamp*> sRetiredLamps;

// 0x5AD450; направление по умолчанию - из рантайм-глобала
LightData::LightData() {
    mDirection = gWorldRight;
}

BlockLamp::BlockLamp(const char* name)
    : BlockContainer(name, BlockType::Lamp, 1) {
    mEmitsLight = 1;
    mHidden     = 0;
}

void BlockLamp::Retire(BlockLamp* lamp) {
    if (!lamp) {
        return;
    }
    lamp->Remove();
    sRetiredLamps.push_back(lamp);
}

void BlockLamp::DeleteRetired() {
    if (gLightManager && gLightManager->mLightCount != 0) {
        return;
    }
    for (BlockLamp* lamp : sRetiredLamps) {
        delete lamp;
    }
    sRetiredLamps.clear();
}

// 0x5F3980 - гейт по mHidden
int BlockLamp::PushBlock(BlockBase* block) {
    if (mHidden == 1) {
        return 0;
    }

    for (BlockBase* child = BlockContainer::GetSubBlockAt(0); child;
         child            = static_cast<BlockBase*>(child->mNext)) {
        if (child->PushBlock(block)) {
            return 1;
        }
    }

    AddBlock(0, block);
    return 1;
}

// 0x5F39D0 (файловый тип 33)
// Формат: bounding-сфера, mEmitsLight, mHidden, тип света, позиция, направление,
// затухания x3, яркость, конус и дельта (с клампами до pi), RGB, бюджет детей
int BlockLamp::ReadFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    mEmitsLight = ReadIntFromFile(f);
    mHidden     = ReadIntFromFile(f) ? 1 : 0;

    switch (ReadIntFromFile(f)) {
        case LightData::kTypeNone:
            mLight.mType = LightData::kTypeNone;
            break;
        case LightData::kTypeDirectional:
            mLight.mType     = LightData::kTypeDirectional;
            mLight.mPriority = 210;
            break;
        case LightData::kTypePoint:
            mLight.mType = LightData::kTypePoint;
            break;
        case LightData::kTypeSpot:
            mLight.mType     = LightData::kTypeSpot;
            mLight.mPriority = 130;
            break;
        default:
            break;
    }

    ReadVectorFromFile(mLight.mPosition, f);
    ReadVectorFromFile(mLight.mDirection, f);
    mLight.mAttenuation0 = ReadFloatFromFile(f);
    mLight.mAttenuation1 = ReadFloatFromFile(f);
    mLight.mAttenuation2 = ReadFloatFromFile(f);
    mLight.mIntensity    = ReadFloatFromFile(f);

    mLight.mInnerCone = ReadFloatFromFile(f);
    if (mLight.mInnerCone > 3.1415926) {
        mLight.mInnerCone = 3.1415925f;
    }
    mLight.mOuterConeDelta = ReadFloatFromFile(f);
    if (mLight.mOuterConeDelta + mLight.mInnerCone > 3.1415926) {
        mLight.mOuterConeDelta = (float)(3.1415926 - mLight.mInnerCone);
    }

    mLight.mColorR = ReadFloatFromFile(f);
    mLight.mColorG = ReadFloatFromFile(f);
    mLight.mColorB = ReadFloatFromFile(f);

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}

const ModelInstanceState::LampState* BlockLamp::FindInstanceLamp(const RenderCollector& collector) const {
    const ModelInstanceState* const state = collector.GetInstanceState();
    return state ? state->FindLamp(this) : nullptr;
}

// 0x5F3890 - если mHidden, поддерево не рисуется вовсе; если mEmitsLight,
// вокруг отрисовки детей ставится ApplyLight / PopLight
int BlockLamp::Render(int renderFlags, Renderer* renderer) {
    // Лампа экземпляра светит из обхода света, своего поддерева не рисует
    if (mHidden || FindInstanceLamp(renderer->GetCollector())) {
        return 0;
    }
    if (!BlockBase::Render(renderFlags, renderer)) {
        return 0;
    }

    // Проход теней света не ставит
    const bool emits = mEmitsLight && renderer->GetView().mPass != RenderPass::Shadow;
    if (emits) {
        renderer->ApplyLight(&mLight, &mPos, this);
    }
    RenderChildList(0, renderFlags, renderer);
    if (emits) {
        renderer->PopLight();
    }
    return 1;
}

void BlockLamp::Collect(int renderFlags, RenderCollector& collector) {
    if (mHidden || FindInstanceLamp(collector) || !BeginCollect(collector)) {
        return;
    }
    const bool emits = mEmitsLight && collector.GetView().mPass != RenderPass::Shadow;
    if (emits) {
        collector.AddLightPush(&mLight, &mPos, this);
    }
    CollectChildList(0, renderFlags, collector);
    if (emits) {
        collector.AddLightPop();
    }
}

// 0x5F3D10
int BlockLamp::ProcessColPoint(int colFlags, ColPoint& point) {
    if (IsFlagSet(BlockFlag::Hidden)) {
        return 0;
    }
    return ProcessColPointChildList(0, colFlags, point);
}

// 0x5F3910 - обход детей; при mHidden == 1 и mEmitsLight свет применяется после обхода: поддерево
// скрытой лампы не рисуется в Render, но свет в кадр попадает. В проходе света кадра лампа
// отдаётся в лампы кадра, видимая - со сферой своего поддерева
int BlockLamp::PreRender(int renderFlags, Matrix* nodeMatrix, Matrix* viewMatrix, Renderer* renderer) {
    if (const ModelInstanceState::LampState* const own = FindInstanceLamp(renderer->GetCollector())) {
        if (!own->mLit) {
            return 0;
        }
        if (renderer->GetView().mPass == RenderPass::Shadow) {
            return 1;
        }
        if (renderer->InLightPass()) {
            renderer->CollectLight(&own->mLight, nullptr, this);
        } else {
            renderer->ApplyLight(&own->mLight, nullptr, this);
        }
        return 1;
    }
    if (!BlockBase::PreRender(renderFlags, nodeMatrix, viewMatrix, renderer)) {
        return 0;
    }
    PreRenderChildList(0, renderFlags, nodeMatrix, viewMatrix, renderer);

    if (!mEmitsLight || renderer->GetView().mPass == RenderPass::Shadow) {
        return 1;
    }
    if (renderer->InLightPass()) {
        renderer->CollectLight(&mLight, mHidden == 1 ? nullptr : &mPos, this);
    } else if (mHidden == 1) {
        renderer->ApplyLight(&mLight, nullptr, this);
    }
    return 1;
}

// 0x5F3B30 (файловый тип 5 с именем "lamp*", "освещение неба")
// Из файла только ключевое слово типа; параметры выводятся: позиция из
// bounding-сферы, направление = -saddleCoeff, затухание из радиуса сферы
int BlockLamp::CreateFromFile(FILE* f, void* data1, void* data2) {
    ReadVector4FromFile(mPos, f);

    char keyword[64];
    ReadNameFromFile(keyword, f);
    if (!strcmp(keyword, "direction") || !strcmp(keyword, "direct")) {
        mLight.mType = LightData::kTypeDirectional;
    } else if (!strcmp(keyword, "position")) {
        mLight.mType = LightData::kTypePoint;
    } else if (!strcmp(keyword, "spot")) {
        mLight.mType = LightData::kTypeSpot;
    } else {
        mLight.mType = LightData::kTypeNone;
    }

    mLight.mPosition     = mPos.center;
    mLight.mDirection.x  = -gWorldUp.x;
    mLight.mDirection.y  = -gWorldUp.y;
    mLight.mDirection.z  = -gWorldUp.z;
    mLight.mInnerCone    = 0.78539813f;
    mLight.mAttenuation0 = 1.0f;
    mLight.mAttenuation1 = 0.0f;
    if (mLight.mType == LightData::kTypeDirectional) {
        mLight.mAttenuation2 = 0.0f;
    } else {
        mLight.mAttenuation2 = (float)(1.0 / (mPos.radius * (double)mPos.radius));
    }

    int32 count = ReadIntFromFile(f);
    return LoadChildren(f, count, 1, data1, data2);
}
