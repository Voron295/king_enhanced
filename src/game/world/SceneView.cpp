#include "game/world/SceneView.h"

#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockRoom.h"
#include "game/world/GameModule.h"
#include "game/world/RoomRenderParams.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/scene3d/Scene3D.h"

namespace {

// Маркер кадра видов вне кадра: не совпадает с маркерами видов кадра, защита
// портальной рекурсии главного вида не сбивается
int32 gSceneViewMarker = 0x40000000;

// Запас к сфере статики комнаты: машины и прочее, попавшее в комнату во время
// игры, выступают за её края, м
constexpr float kRoomContentMargin = 20.0f;

// Каждая комната загруженных модулей - один раз, без порталов: портал проходится только
// с лицевой стороны, и часть комнат, видных из точки вида, выпала бы
void RenderModuleRooms(const SceneViewDesc& desc, Renderer* renderer, SceneViewCapture* capture) {
    ViewVolume frustum;
    const ViewVolume* volume = desc.mVolume;
    if (!volume) {
        Plane planes[Renderer::kFrustumPlaneCount];
        renderer->GetFrustumPlanes(planes);
        for (const Plane& plane : planes) {
            frustum.mPlanes[frustum.mCount++] = plane;
        }
        volume = &frustum;
    }
    const int32 flags = desc.mFlags | BlockBase::kDrawNoPortals;
    uint32 passed     = 0;
    uint32 total      = 0;
    renderer->BeginList();
    for (GameModule* module = desc.mModules; module; module = static_cast<GameModule*>(module->mNext)) {
        if (module->IsBackgroundLoading()) {
            continue;
        }
        for (BlockBase* block = module->mRoomBlocks; block; block = static_cast<BlockBase*>(block->mNext)) {
            if (block->mType != BlockType::Room) {
                continue;
            }
            ++total;
            const BoundSphere& bounds = static_cast<BlockRoom*>(block)->GetContentBounds();
            if (bounds.radius > 0.0f && !volume->Intersects(bounds, kRoomContentMargin)) {
                continue;
            }
            ++passed;
            renderer->SetupFromGameModule(block->mModule);
            renderer->CollectTree(block, flags);
        }
    }
    renderer->ReplayList(flags);
    if (capture) {
        capture->mRooms      = passed;
        capture->mRoomsTotal = total;
    }
}

} // namespace

bool ViewVolume::Intersects(const BoundSphere& sphere, float margin) const {
    const double reach = static_cast<double>(sphere.radius) + margin;
    for (uint32 i = 0; i < mCount; ++i) {
        const Plane& plane = mPlanes[i];
        if (plane.normal.DotD(sphere.center) + plane.dist < -reach) {
            return false;
        }
    }
    return true;
}

void RenderSceneView(const SceneViewDesc& desc) {
    Renderer* const renderer = desc.mRenderer;
    BlockBase* const block   = desc.mRoom;
    if (!renderer || (!block && !desc.mModules) || !desc.mParams) {
        return;
    }
    const RoomRenderParams& params = *desc.mParams;
    renderer->SetPassKind(desc.mPass);
    renderer->SetLodEye(desc.mLodEye, desc.mLodProjScale);
    renderer->mFrameMarker   = ++gSceneViewMarker;
    renderer->mTimePassed    = desc.mTimePassed;
    renderer->mGlobalRate    = 0.0;
    int32 detail             = 100 - params.mDetailLevel;
    renderer->mDetailPercent = detail > 100 ? 100 : (detail < 0 ? 0 : detail);
    renderer->mScreenScale   = params.mScreenScale;
    renderer->SetOrtho(desc.mOrthoHalfWidth, desc.mOrthoHalfHeight);

    Matrix view = desc.mCamera.GetInverse();
    // Орто: полная матрица сводит рамку вида к |x|, |z| <= 1 (плоскости отсечения)
    const bool ortho = desc.mOrthoHalfWidth > 0.0f && desc.mOrthoHalfHeight > 0.0f;
    Matrix proj      = ortho ? Matrix::Scale(1.0f / desc.mOrthoHalfWidth, 1.0f, 1.0f / desc.mOrthoHalfHeight) : Matrix::Scale(2.0f / desc.mViewScaleX, 1.0f, 2.0f / desc.mViewScaleY);
    // Купол неба больше дальней плоскости вида: свои плоскости и глубина
    if (desc.mBackground) {
        renderer->mFarPlane  = params.mFarPlane;
        renderer->mNearPlane = params.mNearPlane;
        renderer->SetFog(params.mFogNear, params.mFogFar, params.mFogMode);
        renderer->SetAmbient(params.mAmbientR, params.mAmbientG, params.mAmbientB);
        renderer->SetCameraTransform(&view, &proj);
        gScene3D.SetCull(rhi::CullMode::Front);
        renderer->SetupFromGameModule(desc.mBackground->mModule);
        renderer->RenderTree(desc.mBackground, desc.mBackgroundFlags);
        gFrameRenderer.ClearOffscreenDepth(1.0f);
    }
    renderer->mFarPlane  = desc.mFarPlane > 0.0f ? desc.mFarPlane : params.mFarPlane;
    renderer->mNearPlane = desc.mNearPlane > 0.0f ? desc.mNearPlane : params.mNearPlane;
    renderer->SetFog(params.mFogNear, params.mFogFar, params.mFogMode);
    renderer->SetAmbient(params.mAmbientR, params.mAmbientG, params.mAmbientB);
    renderer->SetCameraTransform(&view, &proj);
    if (desc.mCapture) {
        SceneViewCapture& capture = *desc.mCapture;
        capture.mViewportSet      = gScene3D.GetCurrentView(capture.mView, capture.mProjection, capture.mViewport);
    }
    gScene3D.SetCull(rhi::CullMode::Front);
    gScene3D.SetDepthOnly((desc.mFlags & BlockBase::kDrawDepthOnly) != 0);
    if (desc.mModules) {
        RenderModuleRooms(desc, renderer, desc.mCapture);
    } else {
        renderer->SetupFromGameModule(block->mModule);
        renderer->RenderTree(block, desc.mFlags);
    }
    if (desc.mExtraBlockCount > 0) {
        renderer->SetCameraTransform(&view, &proj);
        gScene3D.SetCull(rhi::CullMode::Front);
        for (uint32 i = 0; i < desc.mExtraBlockCount; ++i) {
            BlockBase* const extra = desc.mExtraBlocks[i];
            if (extra->mModule) {
                renderer->SetupFromGameModule(extra->mModule);
            }
            renderer->RenderTree(extra, desc.mFlags);
        }
    }
    gScene3D.SetDepthOnly(false);
    renderer->EndRenderPass();
}
