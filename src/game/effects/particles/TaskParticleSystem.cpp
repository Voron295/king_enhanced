#include "game/effects/particles/TaskParticleSystem.h"

#include "core/GameHeap.h"
#include "game/core/TheGame.h"
#include "game/effects/particles/ParticleSpray.h"
#include "game/tasks/TaskManager.h"
#include "game/world/GameModule.h"
#include "graphics/DisplayState.h"
#include "graphics/Renderer.h"
#include "ui/menu/MenuControls.h"

namespace {

const int32 kClodsPerSpray = 10;
const double kSpeedScale   = 1.0 / 7.0;

} // namespace

TaskParticleSystem::TaskParticleSystem(TheGame* game, const char* materialName, BlockContainer* parent)
    : Task("particlesystemtask", TaskPhase::kEffects), BlockEffectGroup(gPoolFreeListsText) {
    BlockContainer* const container = parent ? parent : game->mForegroundObject;
    if (container) {
        container->AddBlock(0, this);
    }
    mTheGame = game;
    game->mTaskManager.Add(this);
    mMaterial = GetMaterialByName(materialName, game->mGameModules);
    mSpray    = nullptr;
}

TaskParticleSystem::~TaskParticleSystem() {
    delete mSpray;
    BlockBase::Remove();
    Task::RemoveFromManager();
}

void TaskParticleSystem::OnEffects() {
    if (!mSpray) {
        Suspend();
        return;
    }
    mSpray->Update(mTheGame->mGlobalRate);
    // Залп жив только при mLife > 0, NaN - в снос
    if (!(mSpray->GetLife() > 0.0)) {
        delete mSpray;
        mSpray = nullptr;
        Destroy();
    }
}

int TaskParticleSystem::Render(int renderFlags, Renderer* renderer) {
    if (!mSpray || (renderFlags & (kDrawDepthOnly | kDrawNoEffects))) {
        return 0;
    }
    mPos.radius = 0.0f;
    if (!BlockEffectGroup::Render(renderFlags, renderer)) {
        return 0;
    }
    mRenderContext.mScene = &renderer->GetScene();
    if (renderer->DescribeMaterial(mMaterial, 0, &mRenderContext.mMaterial)) {
        RenderParticles();
    }
    return 1;
}

void TaskParticleSystem::RenderParticles() {
    if (mSpray) {
        mSpray->Render(&mRenderContext);
    }
}

void TaskParticleSystem::Create(Vector3 pos, Vector3 dir, double speed, int32 variant) {
    TaskParticleSystem* const task = new TaskParticleSystem(gMenuControls->GetTheGame(), "zero", nullptr);

    const uint32 greyPalette[2]  = {0xFF1E1E1E, 0xFF646464};
    const uint32 olivePalette[2] = {0xFF1E1E1E, 0xFF323C1E};
    task->mSpray                 = new ParticleSpray(kClodsPerSpray, pos, dir, speed * kSpeedScale, variant ? olivePalette : greyPalette, 2, 0);
    task->Start();
}
