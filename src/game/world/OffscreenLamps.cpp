#include "game/world/OffscreenLamps.h"

#include "game/blocks/BlockAnmObj.h"
#include "game/blocks/BlockLamp.h"
#include "game/blocks/BlockLod.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/blocks/BlockStaticContainer.h"
#include "game/blocks/model/BlockModel6.h"
#include "game/world/GameModule.h"
#include "graphics/Renderer.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "math/Plane.h"

#include <algorithm>
#include <cstring>
#include <functional>

OffscreenLamps gOffscreenLamps;

namespace {

// Защита от циклов ссылок на модели
constexpr uint32 kMaxDepth = 64;
// Кадров без сдвига, после которых лампа на пространстве снова подаётся
constexpr uint32 kSettleFrames = 8;
// Тот же экземпляр лампы: расхождение позиций из обхода и из списка, м
constexpr float kSameLampDistance = 0.05f;

// Мировая матрица после пространства: пространство с родителем домножается на мир
// слева, абсолютное заменяет его
void ApplySpace(BlockSpace* space, Matrix& world) {
    Matrix local;
    if (space->GetMatrix(local)) {
        world = local * world;
    } else {
        world = local;
    }
}

bool LessLamp(const void* a, const void* b) {
    return std::less<const void*>()(a, b);
}

} // namespace

void OffscreenLamps::NoteVisited(const BlockLamp* lamp, const Vector3& position) {
    if (!gDeferredOffscreenLamps || !gDeferredGlobalLamps || !lamp->mFromFile) {
        return;
    }
    const uint32 serial = gDeferredRenderer.GetViewSerial();
    if (serial != mVisitSerial) {
        mVisitSerial = serial;
        mVisits.clear();
    }
    mVisits.push_back({lamp, position});
}

void OffscreenLamps::Submit(GameModule* modules, Renderer* renderer) {
    if (!gDeferredOffscreenLamps || !gDeferredGlobalLamps || !renderer || !gFrameRenderer.IsDeferredLighting() || !gFrameRenderer.InGBufferPhase() ||
        gFrameRenderer.GetView() != FrameView::Main || gFrameRenderer.InOffscreenView()) {
        return;
    }
    const uint32 generation = mGeneration.load(std::memory_order_acquire);
    if (generation != mBuiltGeneration) {
        mBuiltGeneration = generation;
        Rebuild(modules);
    }
    ++mFrame;
    if (mEntries.empty()) {
        return;
    }

    const uint32 serial = gDeferredRenderer.GetViewSerial();
    if (serial != mVisitSerial) {
        mVisitSerial = serial;
        mVisits.clear();
    }
    std::sort(mVisits.begin(), mVisits.end(), [](const Visit& a, const Visit& b) { return LessLamp(a.mLamp, b.mLamp); });

    Plane planes[Renderer::kFrustumPlaneCount];
    renderer->GetFrustumPlanes(planes);
    const Vector3 camera = *renderer->GetWorldCameraPos();

    for (Entry& entry : mEntries) {
        const BlockLamp& lamp = *entry.mLamp;
        const int32 type      = lamp.mLight.mType;
        // Свет скрытых ламп (mHidden) подаёт BlockLamp::PreRender
        if (!lamp.mEmitsLight || lamp.mHidden || lamp.mKeepScoped || !lamp.IsRenderable() || (type != LightData::kTypePoint && type != LightData::kTypeSpot)) {
            continue;
        }
        if (lamp.mVehicleHeadlight && gDeferredHeadlightCones) {
            continue;
        }
        Matrix world;
        if (!EvaluatePath(entry, renderer, camera, world)) {
            continue;
        }
        if (memcmp(&world, &entry.mWorld, sizeof(Matrix)) != 0) {
            entry.mWorld      = world;
            entry.mMovedFrame = mFrame;
        }
        if (mFrame - entry.mMovedFrame < kSettleFrames) {
            continue;
        }
        const Vector3 position = world.TransformPoint(lamp.mLight.mPosition);
        if (WasVisited(&lamp, position)) {
            continue;
        }
        const double range = Renderer::GetDeferredLampRange(lamp, world);
        bool inside        = true;
        for (const Plane& plane : planes) {
            if (plane.normal.DotD(position) + plane.dist < -range) {
                inside = false;
                break;
            }
        }
        if (inside) {
            renderer->AddOffscreenLamp(lamp, world);
        }
    }
}

bool OffscreenLamps::WasVisited(const BlockLamp* lamp, const Vector3& position) const {
    auto it = std::lower_bound(mVisits.begin(), mVisits.end(), lamp, [](const Visit& visit, const BlockLamp* key) { return LessLamp(visit.mLamp, key); });
    for (; it != mVisits.end() && it->mLamp == lamp; ++it) {
        if ((it->mPosition - position).LengthSq() < kSameLampDistance * kSameLampDistance) {
            return true;
        }
    }
    return false;
}

bool OffscreenLamps::EvaluatePath(const Entry& entry, Renderer* renderer, const Vector3& camera, Matrix& world) const {
    world          = kIdentityMatrix;
    uint32 applied = 0;
    for (uint32 i = 0; i < entry.mStepCount; ++i) {
        const Step& step = mSteps[entry.mStepBegin + i];
        while (applied < step.mSpaces) {
            ApplySpace(mSpaces[entry.mSpaceBegin + applied++], world);
        }
        if (!step.mBlock->IsRenderable()) {
            return false;
        }
        switch (step.mKind) {
            case StepKind::Visible:
                break;
            case StepKind::Lamp:
                if (static_cast<BlockLamp*>(step.mBlock)->mHidden) {
                    return false;
                }
                break;
            case StepKind::RefList:
                if (static_cast<BlockRef*>(step.mBlock)->GetRenderList(renderer) != step.mList) {
                    return false;
                }
                break;
            case StepKind::LodList: {
                const int32 list = static_cast<BlockLod*>(step.mBlock)->SelectList(world.GetInverse().TransformPoint(camera));
                if (list != step.mList) {
                    return false;
                }
                break;
            }
        }
    }
    while (applied < entry.mSpaceCount) {
        ApplySpace(mSpaces[entry.mSpaceBegin + applied++], world);
    }
    return true;
}

// Комнаты загруженных модулей, как их обходит главный вид без отсечения; через
// порталы не идём - каждая комната и так корень обхода
void OffscreenLamps::Rebuild(GameModule* modules) {
    mEntries.clear();
    mSteps.clear();
    mSpaces.clear();
    mWalkSteps.clear();
    mWalkSpaces.clear();
    mBaseModule = modules;
    for (GameModule* module = modules; module; module = static_cast<GameModule*>(module->mNext)) {
        if (module->IsBackgroundLoading()) {
            continue;
        }
        mWalkModule = module;
        for (BlockBase* block = module->mRoomBlocks; block; block = static_cast<BlockBase*>(block->mNext)) {
            if (block->mType == BlockType::Room) {
                Walk(block, 0);
            }
        }
    }
    mWalkModule = nullptr;
    mBaseModule = nullptr;
}

void OffscreenLamps::Walk(BlockBase* block, uint32 depth) {
    if (!block || depth >= kMaxDepth) {
        return;
    }
    switch (block->mType) {
        case BlockType::Lamp: {
            BlockLamp* const lamp = static_cast<BlockLamp*>(block);
            if (lamp->mFromFile) {
                AddEntry(lamp);
            }
            WalkList(block, 0, StepKind::Lamp, depth);
            break;
        }
        case BlockType::Room:
        case BlockType::CullGroup:
        case BlockType::Container5:
        case BlockType::Container3:
        case BlockType::Env:
            WalkList(block, 0, StepKind::Visible, depth);
            break;
        case BlockType::Container2:
            for (int32 list = 0; list < block->GetSubBlocksCount(); ++list) {
                WalkList(block, list, StepKind::Visible, depth);
            }
            break;
        case BlockType::Ref:
            for (int32 list = 0; list < block->GetSubBlocksCount(); ++list) {
                WalkList(block, list, StepKind::RefList, depth);
            }
            break;
        case BlockType::Lod:
            WalkList(block, 0, StepKind::LodList, depth);
            WalkList(block, 1, StepKind::LodList, depth);
            break;
        case BlockType::ContainerStatic:
        case BlockType::Model6: {
            BlockSpace* const space = block->mType == BlockType::Model6 ? static_cast<BlockModel6*>(block)->mSpace : static_cast<BlockStaticContainer*>(block)->mAttachSpace;
            if (!space || !IsKeptModule(space)) {
                break;
            }
            mWalkSpaces.push_back(space);
            WalkList(block, 0, StepKind::Visible, depth);
            mWalkSpaces.pop_back();
            break;
        }
        case BlockType::AnmObj: {
            BlockAnmObj* const anmObj = static_cast<BlockAnmObj*>(block);
            if (!anmObj->mFromFile || !anmObj->mModel || !IsKeptModule(anmObj->mModel) || (anmObj->mSpace && !IsKeptModule(anmObj->mSpace))) {
                break;
            }
            mWalkSteps.push_back({block, StepKind::Visible, 0, static_cast<uint16>(mWalkSpaces.size())});
            if (anmObj->mSpace) {
                mWalkSpaces.push_back(anmObj->mSpace);
            }
            Walk(anmObj->mModel, depth + 1);
            if (anmObj->mSpace) {
                mWalkSpaces.pop_back();
            }
            mWalkSteps.pop_back();
            break;
        }
        default:
            break;
    }
}

// Чужой модуль может выгрузиться в потоке загрузки, пока список жив: в путь идут
// только блоки модуля комнаты и базового, который не выгружается
bool OffscreenLamps::IsKeptModule(const BlockBase* block) const {
    return block->mModule == mWalkModule || block->mModule == mBaseModule;
}

void OffscreenLamps::WalkList(BlockBase* block, int32 list, StepKind kind, uint32 depth) {
    mWalkSteps.push_back({block, kind, static_cast<int16>(list), static_cast<uint16>(mWalkSpaces.size())});
    for (BlockBase* child = block->GetSubBlockAt(list); child; child = static_cast<BlockBase*>(child->mNext)) {
        Walk(child, depth + 1);
    }
    mWalkSteps.pop_back();
}

void OffscreenLamps::AddEntry(BlockLamp* lamp) {
    Entry& entry      = mEntries.emplace_back();
    entry.mLamp       = lamp;
    entry.mStepBegin  = static_cast<uint32>(mSteps.size());
    entry.mStepCount  = static_cast<uint32>(mWalkSteps.size());
    entry.mSpaceBegin = static_cast<uint32>(mSpaces.size());
    entry.mSpaceCount = static_cast<uint32>(mWalkSpaces.size());
    mSteps.insert(mSteps.end(), mWalkSteps.begin(), mWalkSteps.end());
    mSpaces.insert(mSpaces.end(), mWalkSpaces.begin(), mWalkSpaces.end());
    // Поза при построении считается устоявшейся: лампа светит с первого кадра
    entry.mWorld = kIdentityMatrix;
    for (BlockSpace* space : mWalkSpaces) {
        ApplySpace(space, entry.mWorld);
    }
    entry.mMovedFrame = mFrame - kSettleFrames;
}
