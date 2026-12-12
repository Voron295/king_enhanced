#include "game/world/DebugSceneView.h"

#include "game/blocks/BlockRoom.h"
#include "game/core/TheGame.h"
#include "game/items/MovingBox.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/world/Room.h"
#include "game/world/SceneView.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/scene3d/Scene3D.h"

DebugSceneView gDebugSceneView;

namespace {

constexpr uint32 kSize = 512;

} // namespace

bool DebugSceneView::Prepare() {
    if (mTarget.IsValid()) {
        return true;
    }
    rhi::Device* const device = gScene3D.GetDevice();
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

void DebugSceneView::Render() {
    mDrawn              = false;
    TheGame* const game = gTheGame;
    if (!gDebugSceneViewEnabled || !game || !game->mCurrentRoom || !game->mIniParams || !game->mRenderer || !gViewerInstance) {
        return;
    }
    Vehicle* const vehicle = gViewerInstance->mAttachedVehicle;
    if (!vehicle || !vehicle->GetTask() || !Prepare()) {
        return;
    }
    if (mRenderer && mRenderer->mSurface != game->pGraphicsData) {
        delete mRenderer;
        mRenderer = nullptr;
    }
    if (!mRenderer) {
        mRenderer = new Renderer(game->pGraphicsData);
    }
    const Matrix pose = vehicle->GetTask()->GetPosMatrix();
    SceneViewDesc desc;
    desc.mCollected  = &mView;
    desc.mRoom       = game->mCurrentRoom->GetRoom();
    desc.mParams     = game->mIniParams;
    desc.mPass       = RenderPass::Shadow;
    desc.mFlags      = BlockBase::kDrawSkipShapes | BlockBase::kDrawSkipSound | BlockBase::kDrawNoPortals;
    desc.mCamera     = pose;
    desc.mCamera.pos = pose.pos + pose.up * 2.0f + pose.front * 3.0f;
    // Конус фар около 60 град
    desc.mViewScaleX     = 1.1547f;
    desc.mViewScaleY     = 1.1547f;
    const Vector3 lodEye = *game->mRenderer->GetWorldCameraPos();
    desc.mLodEye         = &lodEye;
    desc.mTimePassed     = game->mRenderer->GetView().mTimePassed;
    mView.SetBaseViewport(game->pGraphicsData->mWidth, game->pGraphicsData->mHeight);
    CollectSceneView(desc);
    gFrameRenderer.BeginOffscreenView(mTarget, kSize, kSize);
    DrawSceneView(desc, mRenderer);
    gFrameRenderer.EndOffscreenView();
    mDrawn = true;
}

void DebugSceneView::Shutdown() {
    if (rhi::Device* const device = gScene3D.GetDevice()) {
        device->DestroyRenderTarget(mTarget);
        device->DestroyTexture(mColor);
        device->DestroyTexture(mDepth);
    }
    mTarget = {};
    mColor  = {};
    mDepth  = {};
    delete mRenderer;
    mRenderer = nullptr;
    mDrawn    = false;
}

void DebugSceneView::Present() {
    if (mDrawn) {
        gFrameRenderer.DrawImage(mColor, Rect {8, 58, 8 + static_cast<int32>(kSize / 2), 58 + static_cast<int32>(kSize / 2)});
        mDrawn = false;
    }
}
