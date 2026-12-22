#include "game/world/DebugSceneView.h"

#include "game/blocks/BlockRoom.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/Room.h"
#include "game/world/SceneView.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/ViewRecorder.h"
#include "graphics/scene3d/SceneResources.h"

DebugSceneView gDebugSceneView;

namespace {

constexpr uint32 kSize = 512;

} // namespace

bool DebugSceneView::CreateTarget() {
    if (mTarget.IsValid()) {
        return true;
    }
    rhi::Device* const device = gSceneResources.GetDevice();
    if (!device) {
        return false;
    }
    rhi::TextureDesc desc;
    desc.mWidth  = kSize;
    desc.mHeight = kSize;
    desc.mFormat = rhi::Format::BGRA8;
    desc.mFlags  = rhi::kTextureSampled | rhi::kTextureRenderTarget;
    mColor       = device->CreateTexture(desc);
    desc.mFormat = rhi::Format::D24S8;
    desc.mFlags  = rhi::kTextureDepth;
    mDepth       = device->CreateTexture(desc);
    rhi::RenderTargetDesc target;
    target.mColor[0] = mColor;
    target.mDepth    = mDepth;
    mTarget          = device->CreateRenderTarget(target);
    return mTarget.IsValid();
}

void DebugSceneView::Collect() {
    mCollected          = false;
    TheGame* const game = gTheGame;
    if (!gDebugSceneViewEnabled || !game || !game->mCurrentRoom || !game->mIniParams || !gViewerInstance) {
        return;
    }
    Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
    if (!vehicle || !vehicle->GetTask() || !CreateTarget()) {
        return;
    }
    const Matrix pose   = vehicle->GetTask()->GetPosMatrix();
    mDesc               = {};
    SceneViewDesc& desc = mDesc;
    desc.mCollected     = &mView;
    desc.mRoom          = game->mCurrentRoom->GetRoom();
    desc.mParams        = game->mIniParams;
    desc.mPass          = RenderPass::Shadow;
    desc.mFlags         = BlockBase::kDrawSkipShapes | BlockBase::kDrawSkipSound | BlockBase::kDrawNoPortals;
    desc.mCamera        = pose;
    desc.mCamera.pos    = pose.pos + pose.up * 2.0f + pose.front * 3.0f;
    // Конус фар около 60 град
    desc.mViewScaleX = 1.1547f;
    desc.mViewScaleY = 1.1547f;
    mLodEye          = game->mView.GetWorldCameraPos();
    desc.mLodEye     = &mLodEye;
    desc.mTimePassed = game->mView.mTimePassed;
    mView.EditView().SetTarget(game->pGraphicsData);
    CollectSceneView(desc);
    mCollected = true;
}

void DebugSceneView::Render() {
    mDrawn = false;
    if (!mCollected) {
        return;
    }
    mCollected = false;
    DrawSceneView(mDesc, &gViewRecorder.Begin(OffscreenView::Whole(mTarget, kSize, kSize)));
    gViewRecorder.End();
    mDrawn = true;
}

void DebugSceneView::Shutdown() {
    if (rhi::Device* const device = gSceneResources.GetDevice()) {
        device->DestroyRenderTarget(mTarget);
        device->DestroyTexture(mColor);
        device->DestroyTexture(mDepth);
    }
    mTarget    = {};
    mColor     = {};
    mDepth     = {};
    mDrawn     = false;
    mCollected = false;
}

void DebugSceneView::Present() {
    if (mDrawn) {
        gFrameRenderer.DrawImage(mColor, Rect {8, 58, 8 + static_cast<int32>(kSize / 2), 58 + static_cast<int32>(kSize / 2)});
        mDrawn = false;
    }
}
