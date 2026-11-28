#include "debug/LightCapture.h"

#include "game/ai/Player.h"
#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockLamp.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/weather/TaskWeatherAndTime.h"
#include "game/weather/WeatherGlobals.h"
#include "game/world/GameModule.h"
#include "graphics/Renderer.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

LightCapture gLightCapture;

namespace {

constexpr int32 kPathDepth = 5;

const char* NameOf(const BlockBase* block) {
    return block && block->mName ? block->mName : "?";
}

void BuildPath(const BlockLamp* lamp, char* out, size_t size) {
    const BlockBase* chain[kPathDepth] {};
    int32 count             = 0;
    const BlockBase* parent = lamp->mParentBlock;
    while (parent && count < kPathDepth) {
        chain[count++] = parent;
        parent         = parent->mParentBlock;
    }
    int32 length = std::snprintf(out, size, "%s", parent ? "../" : "");
    for (int32 i = count - 1; i >= 0 && length >= 0 && static_cast<size_t>(length) < size; --i) {
        length += std::snprintf(out + length, size - length, "%s/", NameOf(chain[i]));
    }
    if (length >= 0 && static_cast<size_t>(length) < size) {
        std::snprintf(out + length, size - length, "%s", NameOf(lamp));
    }
}

const char* FindIllumLevel(const BlockLamp* lamp) {
    for (const BlockBase* block = lamp; block; block = block->mParentBlock) {
        if (block->mName && !strncmp(block->mName, "ILLUM_LEVEL_", 12)) {
            return block->mName;
        }
    }
    return nullptr;
}

// Блок фар один на модель: хозяин - ближайшая к источнику машина этой модели
void DescribeHeadlightOwner(int32 techId, const Vector3& p, char* out, size_t size) {
    Vehicle* best   = nullptr;
    double bestDist = 0.0;
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const veh = VehicleFromLink(link);
        if (veh->mTechId != techId) {
            continue;
        }
        const double dist = (veh->GetTask()->mPosMatrixA.pos - p).Length();
        if (!best || dist < bestDist) {
            best     = veh;
            bestDist = dist;
        }
    }
    if (!best) {
        std::snprintf(out, size, "машина не найдена");
        return;
    }
    DescribeVehicle(best, out, size);
}

// Модель техники, под фарами которой лежит лампа: ближайший предок "<префикс>FFaraL"
int32 FindHeadlightTech(const BlockLamp* lamp) {
    char name[64];
    for (const BlockBase* block = lamp; block; block = block->mParentBlock) {
        if (!block->mName) {
            continue;
        }
        for (int32 tech = 0; tech < gTechDataCount && tech < kVehicleNodesCapacity; ++tech) {
            std::snprintf(name, sizeof(name), "%sFFaraL", gTechData[tech].mResourcePrefix);
            if (!strcmp(block->mName, name)) {
                return tech;
            }
        }
    }
    return -1;
}

} // namespace

void DescribeVehicle(const Vehicle* vehicle, char* out, size_t size) {
    const char* driver = "";
    if (vehicle->mPlayerId != gPlayersPool.end()) {
        driver = vehicle->mPlayerId->mName.data();
    }
    const bool player = gViewerInstance && gViewerInstance->mAttachedVehicle == vehicle;
    std::snprintf(out, size, "%s %s%s", NameOf(static_cast<const BlockAnmObj*>(vehicle)->mModel), driver, player ? " (игрок)" : "");
}

LightRecord* LightCapture::Record(const LightData& light, const BlockLamp* lamp, const Vector3& p, const Vector3& d, const LightOutcome& outcome, uint8 pass) {
    if (mFrame != rhi::gCounterFrame) {
        mFrame = rhi::gCounterFrame;
        mRecords.clear();
    }
    uint32 occurrence = 0;
    for (const LightRecord& other : mRecords) {
        occurrence += other.mKey == &light ? 1 : 0;
    }
    LightRecord& record    = mRecords.emplace_back();
    record.mKey            = &light;
    record.mOccurrence     = occurrence;
    record.mOutcome        = outcome;
    record.mView           = static_cast<uint8>(gFrameRenderer.GetView());
    record.mPass           = pass;
    record.mType           = light.mType;
    record.mColor[0]       = light.mColorR;
    record.mColor[1]       = light.mColorG;
    record.mColor[2]       = light.mColorB;
    record.mIntensity      = light.mIntensity;
    record.mFadeLevel      = light.mFadeLevel;
    record.mFlickerMode    = light.mFlickerMode;
    record.mPriority       = light.mPriority;
    record.mAttenuation[0] = light.mAttenuation0;
    record.mAttenuation[1] = light.mAttenuation1;
    record.mAttenuation[2] = light.mAttenuation2;
    record.mInnerCone      = light.mInnerCone;
    record.mOuterCone      = light.mInnerCone + light.mOuterConeDelta;
    record.mPosition       = p;
    record.mDirection      = d;
    Describe(record, lamp, p);
    return &record;
}

void LightCapture::RecordVehicleLight(const Vehicle* vehicle, LightOrigin origin, const char* name, int32 index, const Vector3& p, const Vector3& d) {
    if (mFrame != rhi::gCounterFrame) {
        mFrame = rhi::gCounterFrame;
        mRecords.clear();
    }
    uint32 occurrence = 0;
    for (const LightRecord& other : mRecords) {
        occurrence += other.mKey == vehicle ? 1 : 0;
    }
    LightRecord& record       = mRecords.emplace_back();
    record.mKey               = vehicle;
    record.mOccurrence        = occurrence;
    record.mOrigin            = origin;
    record.mView              = static_cast<uint8>(gFrameRenderer.GetView());
    record.mPass              = static_cast<uint8>(Renderer::PassKind::Main);
    record.mType              = LightData::kTypeSpot;
    record.mIntensity         = 1.0f;
    record.mFadeLevel         = 1.0f;
    record.mFlickerMode       = LightData::kFlickerOn;
    record.mEmits             = true;
    record.mPosition          = p;
    record.mDirection         = d;
    record.mOutcome.mMainView = true;
    record.mOutcome.mFate     = index >= 0 ? LightFate::Deferred : LightFate::DeferredDropped;
    std::snprintf(record.mName, sizeof(record.mName), "%s", name);
    DescribeVehicle(vehicle, record.mOwner, sizeof(record.mOwner));
    if (index < 0) {
        return;
    }
    const rhi::DeferredLightConstants& light = gDeferredRenderer.GetLight(static_cast<uint32>(index));
    for (uint32 i = 0; i < 3; ++i) {
        record.mColor[i]       = light.color[i];
        record.mAttenuation[i] = light.attenuation[i];
    }
    record.mPosition              = {light.position[0], light.position[1], light.position[2]};
    record.mOutcome.mRange        = light.position[3];
    record.mOutcome.mLimitedRange = light.position[3];
    if (static_cast<uint32>(light.color[3]) == rhi::kDeferredLightBeam) {
        record.mInnerCone = 2.0f * std::atan(light.shape[0]);
        record.mOuterCone = 2.0f * std::atan(light.beam[0]);
    } else {
        record.mInnerCone = 2.0f * std::acos(std::clamp(light.spot[0], -1.0f, 1.0f));
        record.mOuterCone = 2.0f * std::acos(std::clamp(light.spot[1], -1.0f, 1.0f));
    }
}

void LightCapture::Describe(LightRecord& record, const BlockLamp* lamp, const Vector3& p) const {
    if (!lamp) {
        std::snprintf(record.mName, sizeof(record.mName), "(без блока)");
        return;
    }
    record.mHidden = lamp->mHidden != 0;
    record.mEmits  = lamp->mEmitsLight != 0;
    std::snprintf(record.mName, sizeof(record.mName), "%s", NameOf(lamp));
    BuildPath(lamp, record.mPath, sizeof(record.mPath));
    if (lamp->mModule && lamp->mModule->mModuleName) {
        std::snprintf(record.mModule, sizeof(record.mModule), "%s", lamp->mModule->mModuleName);
    }

    if (const TaskWeatherAndTime* weather = gWeatherTask) {
        if (lamp == weather->mSunLampKey) {
            record.mOrigin = LightOrigin::Sun;
            return;
        }
        if (lamp == weather->mMoonLampKey) {
            record.mOrigin = LightOrigin::Moon;
            return;
        }
        if (lamp == weather->mSkyLampKey || lamp == weather->mSkyLamp1Key) {
            record.mOrigin = LightOrigin::Sky;
            return;
        }
    }
    for (int32 tech = 0; tech < kVehicleNodesCapacity; ++tech) {
        if (lamp == gVehicleNodes[tech].mFaraLamp || lamp == gVehicleNodes[tech].mFaraLamp1) {
            record.mOrigin = LightOrigin::Headlight;
            DescribeHeadlightOwner(tech, p, record.mOwner, sizeof(record.mOwner));
            return;
        }
    }
    if (lamp->mVehicleHeadlight) {
        record.mOrigin   = LightOrigin::Headlight;
        const int32 tech = FindHeadlightTech(lamp);
        if (tech >= 0) {
            DescribeHeadlightOwner(tech, p, record.mOwner, sizeof(record.mOwner));
        }
        return;
    }
    if (const char* level = FindIllumLevel(lamp)) {
        record.mOrigin = LightOrigin::IllumLevel;
        std::snprintf(record.mOwner, sizeof(record.mOwner), "%s", level);
        return;
    }
    if (lamp->mName && (!strcmp(lamp->mName, "ThrowLamp") || !strcmp(lamp->mName, "_FlameLamp"))) {
        record.mOrigin = LightOrigin::Effect;
        return;
    }
    record.mOrigin = LightOrigin::Lamp;
}

void LightCapture::MarkLit(const LightData* data, int32 slot) {
    if (mFrame != rhi::gCounterFrame) {
        return;
    }
    for (auto it = mRecords.rbegin(); it != mRecords.rend(); ++it) {
        if (it->mKey == data) {
            if (it->mForwardSlot < 0) {
                it->mForwardSlot = slot;
            }
            return;
        }
    }
}

const std::vector<LightRecord>& LightCapture::GetFrame() const {
    static const std::vector<LightRecord> sEmpty;
    return mFrame == rhi::gCounterFrame ? mRecords : sEmpty;
}
