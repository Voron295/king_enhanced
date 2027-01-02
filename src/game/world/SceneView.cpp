#include "game/world/SceneView.h"

#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockRoom.h"
#include "game/world/GameModule.h"
#include "game/world/RoomRenderParams.h"
#include "graphics/CollectedView.h"
#include "graphics/scene3d/Scene3D.h"

#include <algorithm>
#include <atomic>

namespace {

// Маркер кадра видов вне кадра: не совпадает с маркерами видов кадра, защита
// портальной рекурсии главного вида не сбивается. Счётчик атомарный: виды вне кадра могут собираться из разных потоков
std::atomic<int32> gSceneViewMarker {0x40000000};

// Запас к сфере статики комнаты: машины и прочее, попавшее в комнату во время
// игры, выступают за её края, м
constexpr float kRoomContentMargin = 20.0f;

// Обход по комнатам модулей порталы не проходит
int32 ViewFlags(const SceneViewDesc& desc) {
    return desc.mModules ? desc.mFlags | BlockBase::kDrawNoPortals : desc.mFlags;
}

// Каждая комната загруженных модулей - один раз, без порталов: портал проходится только
// с лицевой стороны, и часть комнат, видных из точки вида, выпала бы
void CollectModuleRooms(const SceneViewDesc& desc, RenderCollector& collector, SceneViewCapture* capture) {
    ViewVolume frustum;
    const ViewVolume* volume = desc.mVolume;
    if (!volume) {
        Plane planes[RenderCollector::kFrustumPlaneCount];
        collector.GetFrustumPlanes(planes);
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
            block->Collect(flags, collector);
        }
    }
    if (capture) {
        capture->mRooms      = passed;
        capture->mRoomsTotal = total;
    }
}

// Свойства вида, от которых зависит обход
void SetupViewState(const SceneViewDesc& desc, RenderView& view) {
    const RoomRenderParams& params = *desc.mParams;
    view.mPass                     = desc.mPass;
    view.mCaps                     = desc.mCaps;
    view.SetLodEye(desc.mLodEye, desc.mLodProjScale);
    const scene3d::ViewBase& base = gScene3D.GetViewBase();
    view.mLodDepthSet             = base.mValid;
    view.mLodDepthAxis            = {base.mView._13, base.mView._23, base.mView._33};
    view.mLodDepthOffset          = base.mView._43;
    view.mFrameMarker             = gSceneViewMarker.fetch_add(1, std::memory_order_relaxed) + 1;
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

void SetViewPlanes(const SceneViewDesc& desc, RenderView& view) {
    const RoomRenderParams& params = *desc.mParams;
    view.mFarPlane                 = desc.mFarPlane > 0.0f ? desc.mFarPlane : params.mFarPlane;
    view.mNearPlane                = desc.mNearPlane > 0.0f ? desc.mNearPlane : params.mNearPlane;
}

} // namespace

void SetViewEnvironment(RenderView& view, const RoomRenderParams& params) {
    view.mFogOverride = params.mFogOverride;
    view.SetFog(params.mFogNear, params.mFogFar, params.mFogMode);
    view.SetAmbient(params.mAmbientR, params.mAmbientG, params.mAmbientB);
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

SceneViewCollection gSceneViewCollection;

void SceneViewCollection::Start() {
    for (const SceneViewDesc* const desc : mViews) {
        gJobs.Run(mJobs, [desc] { CollectSceneView(*desc); });
    }
    mViews.clear();
}

void SceneViewCollection::Finish(CollectedView& view) {
    gJobs.Run(mJobs, [&view] { view.GetCollector().FinishList(); });
}

static bool HasSceneViewSource(const SceneViewDesc& desc) {
    return desc.mCollected && (desc.mRoom || desc.mModules) && desc.mParams;
}

static bool HasBackground(const SceneViewDesc& desc) {
    return desc.mBackground && desc.mBackgroundCollected;
}

void CollectSceneView(const SceneViewDesc& desc) {
    if (!HasSceneViewSource(desc)) {
        return;
    }
    const RoomRenderParams& params = *desc.mParams;
    RenderView& view               = desc.mCollected->EditView();
    RenderCollector& collector     = desc.mCollected->GetCollector();
    SetupViewState(desc, view);
    const Matrix camera = desc.mCamera.GetInverse();
    const Matrix proj   = ViewProjection(desc);
    if (HasBackground(desc)) {
        CollectedView& background  = *desc.mBackgroundCollected;
        RenderView& backgroundView = background.EditView();
        backgroundView             = view;
        // Купол неба больше дальней плоскости вида: свои плоскости
        backgroundView.mFarPlane  = params.mFarPlane;
        backgroundView.mNearPlane = params.mNearPlane;
        SetViewEnvironment(backgroundView, desc.mBackgroundParams ? *desc.mBackgroundParams : params);
        background.SetCamera(camera, proj);
        RenderCollector& backgroundCollector = background.GetCollector();
        backgroundCollector.BeginList();
        backgroundCollector.SetInstanceState(desc.mBackgroundState);
        desc.mBackground->Collect(desc.mBackgroundFlags, backgroundCollector);
        backgroundCollector.SetInstanceState(nullptr);
        backgroundCollector.EndList();
        backgroundCollector.FinishList();
    }
    SetViewPlanes(desc, view);
    collector.BeginList();
    SetViewEnvironment(view, params);
    desc.mCollected->SetCamera(camera, proj);
    if (desc.mModules) {
        CollectModuleRooms(desc, collector, desc.mCapture);
    } else {
        desc.mRoom->Collect(ViewFlags(desc), collector);
    }
    // Блоки вне обхода комнат - после комнат
    for (uint32 i = 0; i < desc.mExtraBlockCount; ++i) {
        desc.mExtraBlocks[i]->Collect(desc.mFlags, collector);
    }
    collector.EndList();
    collector.FinishList();
}

void DrawSceneView(const SceneViewDesc& desc, Renderer* renderer) {
    if (!renderer || !HasSceneViewSource(desc)) {
        return;
    }
    Scene3D& scene      = renderer->GetScene();
    const uint32 lights = renderer->BeginViewLights();
    if (HasBackground(desc)) {
        renderer->SetupFromGameModule(desc.mBackground->mModule);
        renderer->BeginView(*desc.mBackgroundCollected);
        scene.SetCull(rhi::CullMode::Front);
        renderer->ReplayView(*desc.mBackgroundCollected, desc.mBackgroundFlags);
        scene.ClearDepth(1.0f);
    }
    // Корни без своего модуля рисуются материалами комнаты начала обхода
    if (desc.mRoom) {
        renderer->SetupFromGameModule(desc.mRoom->mModule);
    }
    renderer->BeginView(*desc.mCollected);
    if (desc.mCapture) {
        SceneViewCapture& capture = *desc.mCapture;
        capture.mViewportSet      = scene.GetCurrentView(capture.mView, capture.mProjection, capture.mViewport);
    }
    scene.SetCull(rhi::CullMode::Front);
    scene.SetDepthOnly((desc.mFlags & BlockBase::kDrawDepthOnly) != 0);
    renderer->ReplayView(*desc.mCollected, ViewFlags(desc));
    scene.SetDepthOnly(false);
    renderer->EndViewLights(lights);
}
