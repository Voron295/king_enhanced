#include "game/world/SceneView.h"

#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockRoom.h"
#include "game/world/GameModule.h"
#include "game/world/RoomRenderParams.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/scene3d/Scene3D.h"

#include <algorithm>
#include <cassert>

namespace {

// Маркер кадра видов вне кадра: не совпадает с маркерами видов кадра, защита
// портальной рекурсии главного вида не сбивается
int32 gSceneViewMarker = 0x40000000;

// Запас к сфере статики комнаты: машины и прочее, попавшее в комнату во время
// игры, выступают за её края, м
constexpr float kRoomContentMargin = 20.0f;

// Обход по комнатам модулей порталы не проходит
int32 ViewFlags(const SceneViewDesc& desc) {
    return desc.mModules ? desc.mFlags | BlockBase::kDrawNoPortals : desc.mFlags;
}

// Каждая комната загруженных модулей - один раз, без порталов: портал проходится только
// с лицевой стороны, и часть комнат, видных из точки вида, выпала бы
void CollectModuleRooms(const SceneViewDesc& desc, Renderer* renderer, SceneViewCapture* capture) {
    ViewVolume frustum;
    const ViewVolume* volume = desc.mVolume;
    if (!volume) {
        Plane planes[RenderCollector::kFrustumPlaneCount];
        renderer->GetFrustumPlanes(planes);
        for (const Plane& plane : planes) {
            frustum.mPlanes[frustum.mCount++] = plane;
        }
        volume = &frustum;
    }
    const int32 flags = ViewFlags(desc);
    uint32 passed     = 0;
    uint32 total      = 0;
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
    if (capture) {
        capture->mRooms      = passed;
        capture->mRoomsTotal = total;
    }
}

// Свойства вида, от которых зависит обход
void SetupViewState(const SceneViewDesc& desc) {
    const RoomRenderParams& params = *desc.mParams;
    RenderView& view               = desc.mRenderer->EditView();
    view.mPass                     = desc.mPass;
    view.SetLodEye(desc.mLodEye, desc.mLodProjScale);
    const scene3d::ViewBase& base = gScene3D.GetViewBase();
    view.mLodDepthSet             = base.mValid;
    view.mLodDepthAxis            = {base.mView._13, base.mView._23, base.mView._33};
    view.mLodDepthOffset          = base.mView._43;
    view.mFrameMarker             = ++gSceneViewMarker;
    view.mTimePassed              = desc.mTimePassed;
    view.mGlobalRate              = 0.0;
    view.mDetailPercent           = std::clamp(100 - params.mDetailLevel, 0, 100);
    view.mScreenScale             = params.mScreenScale;
    view.mOrthoHalfWidth          = desc.mOrthoHalfWidth;
    view.mOrthoHalfHeight         = desc.mOrthoHalfHeight;
}

Matrix ViewProjection(const SceneViewDesc& desc) {
    // Орто: полная матрица сводит рамку вида к |x|, |z| <= 1 (плоскости отсечения)
    const bool ortho = desc.mOrthoHalfWidth > 0.0f && desc.mOrthoHalfHeight > 0.0f;
    return ortho ? Matrix::Scale(1.0f / desc.mOrthoHalfWidth, 1.0f, 1.0f / desc.mOrthoHalfHeight) : Matrix::Scale(2.0f / desc.mViewScaleX, 1.0f, 2.0f / desc.mViewScaleY);
}

void SetViewPlanes(const SceneViewDesc& desc) {
    const RoomRenderParams& params        = *desc.mParams;
    desc.mRenderer->EditView().mFarPlane  = desc.mFarPlane > 0.0f ? desc.mFarPlane : params.mFarPlane;
    desc.mRenderer->EditView().mNearPlane = desc.mNearPlane > 0.0f ? desc.mNearPlane : params.mNearPlane;
}

} // namespace

void SetViewEnvironment(Renderer* renderer, const RoomRenderParams& params) {
    renderer->EditView().mFogOverride = params.mFogOverride;
    renderer->SetFog(params.mFogNear, params.mFogFar, params.mFogMode);
    renderer->SetAmbient(params.mAmbientR, params.mAmbientG, params.mAmbientB);
}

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

static bool IsSceneViewDrawable(const SceneViewDesc& desc) {
    return desc.mRenderer && (desc.mRoom || desc.mModules) && desc.mParams;
}

void CollectSceneView(const SceneViewDesc& desc) {
    if (!IsSceneViewDrawable(desc)) {
        return;
    }
    assert(!desc.mBackground && desc.mExtraBlockCount == 0);
    Renderer* const renderer       = desc.mRenderer;
    const RoomRenderParams& params = *desc.mParams;
    SetupViewState(desc);
    SetViewPlanes(desc);
    renderer->BeginList();
    SetViewEnvironment(renderer, params);
    renderer->SetCameraStacks(desc.mCamera.GetInverse(), ViewProjection(desc));
    if (desc.mModules) {
        CollectModuleRooms(desc, renderer, desc.mCapture);
    } else {
        renderer->SetupFromGameModule(desc.mRoom->mModule);
        renderer->CollectTree(desc.mRoom, ViewFlags(desc));
    }
    renderer->EndList();
}

void DrawSceneView(const SceneViewDesc& desc) {
    if (!IsSceneViewDrawable(desc)) {
        return;
    }
    Renderer* const renderer = desc.mRenderer;
    SetViewEnvironment(renderer, *desc.mParams);
    renderer->ApplyCameraToScene();
    if (desc.mCapture) {
        SceneViewCapture& capture = *desc.mCapture;
        capture.mViewportSet      = gScene3D.GetCurrentView(capture.mView, capture.mProjection, capture.mViewport);
    }
    gScene3D.SetCull(rhi::CullMode::Front);
    gScene3D.SetDepthOnly((desc.mFlags & BlockBase::kDrawDepthOnly) != 0);
    renderer->ReplayList(ViewFlags(desc));
    gScene3D.SetDepthOnly(false);
    renderer->EndRenderPass();
}

void RenderSceneView(const SceneViewDesc& desc) {
    if (!IsSceneViewDrawable(desc)) {
        return;
    }
    if (!desc.mBackground && desc.mExtraBlockCount == 0) {
        CollectSceneView(desc);
        DrawSceneView(desc);
        return;
    }
    Renderer* const renderer       = desc.mRenderer;
    BlockBase* const block         = desc.mRoom;
    const RoomRenderParams& params = *desc.mParams;
    SetupViewState(desc);

    Matrix view = desc.mCamera.GetInverse();
    Matrix proj = ViewProjection(desc);
    // Купол неба больше дальней плоскости вида: свои плоскости и глубина
    if (desc.mBackground) {
        renderer->EditView().mFarPlane  = params.mFarPlane;
        renderer->EditView().mNearPlane = params.mNearPlane;
        SetViewEnvironment(renderer, desc.mBackgroundParams ? *desc.mBackgroundParams : params);
        renderer->SetCameraTransform(&view, &proj);
        gScene3D.SetCull(rhi::CullMode::Front);
        renderer->SetupFromGameModule(desc.mBackground->mModule);
        renderer->RenderTree(desc.mBackground, desc.mBackgroundFlags);
        gFrameRenderer.ClearOffscreenDepth(1.0f);
    }
    SetViewPlanes(desc);
    SetViewEnvironment(renderer, params);
    renderer->SetCameraTransform(&view, &proj);
    if (desc.mCapture) {
        SceneViewCapture& capture = *desc.mCapture;
        capture.mViewportSet      = gScene3D.GetCurrentView(capture.mView, capture.mProjection, capture.mViewport);
    }
    gScene3D.SetCull(rhi::CullMode::Front);
    gScene3D.SetDepthOnly((desc.mFlags & BlockBase::kDrawDepthOnly) != 0);
    if (desc.mModules) {
        renderer->BeginList();
        CollectModuleRooms(desc, renderer, desc.mCapture);
        renderer->EndList();
        renderer->ReplayList(ViewFlags(desc));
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
