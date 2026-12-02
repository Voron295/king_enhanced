#include "game/effects/shadows/BlockShadowObj.h"

#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/core/TheGame.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"
#include "graphics/frame/FrameRenderer.h"

// --- BlockShadowObj ---

// 0x57C220
BlockShadowObj::BlockShadowObj(TheGame* game)
    : BlockGenerator("Shadow") {
    if (game->mForegroundObject) {
        game->mForegroundObject->AddBlock(0, this);
    }
}

// 0x57C2F0
BlockShadowObj::~BlockShadowObj() {
    BlockBase::Remove();
}

// 0x57C360 - тени рисуются от последней поставленной к первой; возврат всегда 1
int BlockShadowObj::Render(int renderFlags, Renderer* renderer) {
    if (renderFlags & (kDrawDepthOnly | kDrawNoEffects)) {
        return 1;
    }
    const bool mainView = gFrameRenderer.GetView() == FrameView::Main;
    ShadowStack& stack  = mainView ? mFrameShadows : mViewShadows;
    // Материал тени разрешается в своём модуле, после - модуль вида обратно
    GameModule* const viewModule = renderer->mCurrentGameModule;
    for (int32 i = stack.GetCount() - 1; i >= 0; --i) {
        ShadowStackItem& shadow = stack.GetShadow(i);
        if (viewModule && shadow.mModule && renderer->mCurrentGameModule != shadow.mModule) {
            renderer->SetupFromGameModule(shadow.mModule);
        }
        shadow.Draw(renderer);
    }
    if (viewModule && renderer->mCurrentGameModule != viewModule) {
        renderer->SetupFromGameModule(viewModule);
    }
    if (!mainView) {
        mViewShadows.Clear();
    }
    return 1;
}

void BlockShadowObj::BeginFrame() {
    mFrameShadows.Clear();
    mViewShadows.Clear();
}

ShadowStack& BlockShadowObj::CurrentStack() {
    return gFrameRenderer.GetView() == FrameView::Main ? mFrameShadows : mViewShadows;
}

// 0x57C420 - NaN-дальность и дальность меньше порога дают более подробную сетку.
// Дальше 150 сетка снова kShadowCoarse
void BlockShadowObj::RenderShadow(ColPoint* contacts, uint32 count, const Vector3* corners, uint32 minQuality, float extentZ, Material* material, GameModule* module, const Vector3& cameraPos, const PoseInterpolation::Anchor& anchor) {
    ShadowStack& stack          = CurrentStack();
    ShadowStackItem* const item = stack.AddShadow();
    if (!item) {
        return;
    }
    item->mModule = module;
    item->mAnchor = anchor;

    const Vector3 toCorner = corners[0] - cameraPos;
    const float distance   = (float)toCorner.Length();
    uint32 quality;
    if (!(distance >= 20.0f)) {
        quality = kShadowFine;
    } else if (!(distance >= 50.0f)) {
        quality = kShadowMedium;
    } else if (!(distance >= 90.0f)) {
        quality = kShadowCoarse;
    } else if (!(distance >= 150.0f)) {
        quality = kShadowCoarsest;
    } else {
        quality = kShadowCoarse;
    }
    if (quality < minQuality) {
        quality = minQuality;
    }

    uint32 rows;
    switch (quality) {
        case kShadowFine:
            rows = 32;
            break;
        case kShadowMedium:
            rows = 16;
            break;
        case kShadowCoarse:
        case kShadowCoarsest:
            rows = 4;
            break;
        default:
            rows = 3;
            break;
    }

    if (!item->BuildHeightGrid(contacts, count, corners, rows, extentZ, material)) {
        stack.RemoveShadow();
    }
}

// 0x57C3E0
void BlockShadowObj::RenderMeshShadow(ColPoint* contacts, uint32 count, const Vector3* corners, float extentZ, Material* material, GameModule* module) {
    ShadowStack& stack          = CurrentStack();
    ShadowStackItem* const item = stack.AddShadow();
    if (!item) {
        return;
    }
    item->mModule = module;
    if (!item->BuildShadowMesh(contacts, count, corners, 16, extentZ, material)) {
        stack.RemoveShadow();
    }
}
