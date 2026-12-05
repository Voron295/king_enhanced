#include "game/effects/glow/TaskVehGlowManager.h"

#include "game/blocks/BlockSpace.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskManager.h"
#include "game/world/Room.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <cmath>

TaskVehGlowManager* gTaskVehGlowManager = nullptr; // 0x6F6A98

TaskVehGlowManager::TaskVehGlowManager(TheGame* game)
    : Task("VehGlowManager", TaskPhase::kPrepare) {
    // Объёмы прошлого кадра сжимаются до того, как отложенные эффекты заведут новые
    SetOrder(PrepareOrder::kFirst);
    game->mTaskManager.Add(this);
    Task::Start();
}

TaskVehGlowManager::~TaskVehGlowManager() {
    if (gTaskVehGlowManager == this) {
        gTaskVehGlowManager = nullptr;
    }
}

void TaskVehGlowManager::OnPrepareFrame() {
    uint32 live = 0;
    for (uint32 i = 0; i < mCount; ++i) {
        if (mVolumes[i].mTouched) {
            mLive[live++] = &mVolumes[i];
        }
    }
    // Источник всегда не левее приёмника, копия записи на себя допустима
    for (uint32 i = 0; i < live; ++i) {
        mVolumes[i]          = *mLive[i];
        mVolumes[i].mTouched = 0;
    }
    mCount = live;
}

// Та же матрица, что рендерер строит переднему плану: вид комнаты при единичной мировой матрице
bool TaskVehGlowManager::GetMainViewFront(TheGame* game, Vector3* front) const {
    BlockSpace* const space = game->mCurrentRoom ? game->mCurrentRoom->GetSpace() : nullptr;
    if (!space) {
        return false;
    }
    Matrix view = kIdentityMatrix;
    space->GetMatrix(view);
    view                 = view.GetInverse();
    const Matrix toWorld = (kIdentityMatrix * view).GetInverse();
    *front               = toWorld.TransformDir(gWorldFront).Normalized();
    return true;
}

VehLightVolume* TaskVehGlowManager::FindLive(const Vehicle* owner, int32 lightId) {
    for (uint32 i = 0; i < mCount; ++i) {
        VehLightVolume& volume = mVolumes[i];
        if (volume.mOwner == owner && volume.mLightId == lightId && volume.mTouched) {
            return &volume;
        }
    }
    return nullptr;
}

int32 TaskVehGlowManager::GetHitCount(const Vehicle* owner, int32 lightId) const {
    for (uint32 i = 0; i < mCount; ++i) {
        const VehLightVolume& volume = mVolumes[i];
        if (volume.mOwner == owner && volume.mLightId == lightId) {
            return volume.mHitCount;
        }
    }
    return 0;
}

void TaskVehGlowManager::Register(Vehicle* owner, const Vector3* pos, const Vector3* dir, int32 lightId, int32 kind) {
    if (mCount == kMaxVolumes) {
        return;
    }
    VehLightVolume* volume = FindLive(owner, lightId);
    if (!volume) {
        volume = &mVolumes[mCount++];
    }
    volume->Build(owner, pos, *dir, lightId, kind);
    volume->mHitCount = 0;
    volume->mTouched  = 1;
}

void ClearVehGlowManager() {
    gTaskVehGlowManager = nullptr;
}

TaskVehGlowManager* InitVehGlowManager() {
    if (!gTaskVehGlowManager) {
        gTaskVehGlowManager = new TaskVehGlowManager(gTheGamePtr);
    }
    return gTaskVehGlowManager;
}
