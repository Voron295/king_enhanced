#include "Renderer.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "debug/LightCapture.h"
#include "game/blocks/BlockLamp.h"
#include "game/core/TheGame.h"
#include "game/ovl/Cluster.h"
#include "game/ovl/OvlRoom.h"
#include "game/world/CascadeShadows.h"
#include "game/world/EnvProbeLights.h"
#include "game/world/GameModule.h"
#include "game/world/OffscreenLamps.h"
#include "game/world/OverlayModule.h"
#include "game/world/ShadowViews.h"
#include "graphics/DisplayState.h"
#include "graphics/ErrorName.h"
#include "graphics/FrameLights.h"
#include "graphics/GfxSurface.h"
#include "graphics/LightManager.h"
#include "graphics/Material.h"
#include "graphics/RenderStats.h"
#include "graphics/RendererInternal.h"
#include "graphics/Texture.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/EngineAxes.h"
#include "math/Matrix.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

// ============================================================================
//  Кластер трансформ-стеков (view/proj/world + вьюпорт).
// ============================================================================

// 0x5ADE30 - SetViewport (из fixed-point полей >> 20, с обрезкой окном) и проекция из
// mProjMatrixStack[mProjMatrixTop]. Проекция строится покомпонентно: ось глубины - Y
// (строка 2 несёт w-проекцию с 1.0, Y уходит в Z). При mNearPlane <= 0.0001 - identity
void Renderer::ApplyViewportAndProjection() {
    const ViewportOut out = BuildViewportOut();
    mViewportOutX         = out.mX;
    mViewportOutY         = out.mY;
    mViewportOutHalfW     = out.mHalfW;
    mViewportOutHalfH     = out.mHalfH;
    gScene3D.SetViewport(&out.mRect);
    gScene3D.SetProjection(BuildProjection(mProjMatrixStack[mProjMatrixTop], mNearPlane, mFarPlane));
}

Renderer::ViewportOut Renderer::BuildViewportOut() const {
    const Rect wr = mSurface->GetWindowRect();
    ViewportOut out;
    out.mX              = (mViewportX >> 20) + wr.left;
    out.mY              = (mViewportY >> 20) + wr.top;
    out.mHalfW          = (mViewportHalfW >> 20) + 1;
    out.mHalfH          = (mViewportHalfH >> 20) + 1;
    const uint32 maxW   = (uint32)(wr.right - wr.left);
    const uint32 maxH   = (uint32)(wr.bottom - wr.top);
    const uint32 width  = (uint32)(2 * out.mHalfW) > maxW ? maxW : 2 * out.mHalfW;
    const uint32 height = (uint32)(2 * out.mHalfH) > maxH ? maxH : 2 * out.mHalfH;
    out.mRect           = {out.mX, out.mY, static_cast<int32>(out.mX + width), static_cast<int32>(out.mY + height)};
    return out;
}

RenderMatrix Renderer::BuildProjection(const Matrix& p, double nearPlane, double farPlane) const {
    RenderMatrix proj;
    memset(&proj, 0, sizeof(proj));
    if (nearPlane <= 0.0001) {
        proj._11 = 1.0f;
        proj._22 = 1.0f;
        proj._33 = 1.0f;
        proj._44 = 1.0f;
    } else if (IsOrtho()) {
        // Глубина линейна от ближней до дальней плоскости, w = 1
        double range = farPlane - nearPlane;
        proj._11     = 1.0f / mOrthoHalfWidth;
        proj._22     = 1.0f / mOrthoHalfHeight;
        proj._33     = (float)(1.0 / range);
        proj._43     = (float)(-nearPlane / range);
        proj._44     = 1.0f;
    } else {
        double range = farPlane - nearPlane;
        proj._11     = p.right.x;
        proj._22     = p.up.z;
        proj._31     = p.front.x;
        proj._32     = p.front.z;
        proj._33     = (float)(farPlane / range);
        proj._34     = 1.0f;
        proj._43     = (float)-(nearPlane * farPlane / range);
    }
    return proj;
}

Matrix Renderer::SceneView(const Matrix& view) {
    return view * Matrix::RotationX(-1.5707963f) * Matrix::Scale(1.0f, 1.0f, -1.0f);
}

scene3d::ViewBase Renderer::BuildSceneCamera(const Matrix& view, const Matrix& proj, double nearPlane, double farPlane) const {
    return Scene3D::MakeViewBase(SceneView(view), BuildProjection(proj, nearPlane, farPlane), BuildViewportOut().mRect);
}

// 0x5AE070 - задаёт view+proj, сбрасывает все стеки на уровень 1, строит производные
// (обратную view -> mProjMatrixStack[0], полные матрицы уровня 1 и их инверсии), кэширует
// вьюпорт. В VIEW уходит view * RotationX(-pi/2) * Scale(1, 1, -1), мир - верх сброшенного
// стека.
void Renderer::SetCameraTransform(Matrix* view, Matrix* proj) {
    mViewMatrix         = *view;
    mProjMatrixStack[0] = mViewMatrix.Inverse();
    mFullMatrixTop      = 0;
    mProjMatrixTop      = 0;
    mViewportStackDepth = 0;
    mWorldMatrixTop     = 0;
    mWorldOverflowDepth = 0;

    Matrix fullLvl1                         = *view * *proj;
    mFullMatrixStack[mFullMatrixTop + 1]    = fullLvl1;
    mFullMatrixInvStack[mFullMatrixTop + 1] = fullLvl1.Inverse();
    ++mFullMatrixTop;
    mProjMatrixStack[mProjMatrixTop + 1] = *proj;
    ++mProjMatrixTop;
    mWorldMatrixStack[mWorldMatrixTop + 1] = kIdentityMatrix;
    ++mWorldMatrixTop;

    mViewportStackX[mViewportStackDepth]     = mViewportX;
    mViewportStackY[mViewportStackDepth]     = mViewportY;
    mViewportStackHalfW[mViewportStackDepth] = mViewportHalfW;
    mViewportStackHalfH[mViewportStackDepth] = mViewportHalfH;
    double df                                = mDetailPercent * 0.01;
    mDetailFactor                            = df;
    if (df > 1.0) {
        mDetailFactor = 1.0;
    }
    if (mDetailFactor < 0.0) {
        mDetailFactor = 0.0;
    }
    ++mViewportStackDepth;
    mTransformStamp = ++gTransformGeneration;

    ApplyViewportAndProjection();

    gScene3D.SetView(SceneView(*view));
    gScene3D.SetWorld(mWorldMatrixStack[mWorldMatrixTop]);
}

// 0x5AE510 - push мировой матрицы. relative - localMat домножается на текущую
// вершину world-стека, иначе кладётся абсолютной. Строит полную матрицу уровня и её инверсию. Стек на пределе - матрица не
// кладётся, поддерево рисуется в пространстве родителя
bool Renderer::SetupWorldTransform(Matrix* localMat, bool relative) {
    const int32 top = mWorldMatrixTop;
    if (top >= kMatrixStackLimit || mFullMatrixTop >= kMatrixStackLimit) {
        ++mWorldOverflowDepth;
        return false;
    }

    Matrix tmp;
    if (relative) {
        mWorldMatrixStack[top + 1] = *localMat * mWorldMatrixStack[top];
        ++mWorldMatrixTop;
        tmp = mWorldMatrixStack[mWorldMatrixTop] * mViewMatrix;
    } else {
        mWorldMatrixStack[top + 1] = *localMat;
        ++mWorldMatrixTop;
        tmp = *localMat * mViewMatrix;
    }
    Matrix worldViewProj                 = tmp * mProjMatrixStack[mProjMatrixTop];
    mFullMatrixStack[mFullMatrixTop + 1] = worldViewProj;
    if (mPortalWindowsIgnored > 0) {
        mUnclippedMatrixStack[mFullMatrixTop + 1] = tmp * mProjMatrixStack[1];
    }

    if (!mCollecting) {
        gScene3D.SetWorld(mWorldMatrixStack[mWorldMatrixTop]);
    }

    mFullMatrixInvStack[mFullMatrixTop + 1] = worldViewProj.Inverse();
    ++mFullMatrixTop;
    mTransformStamp = ++gTransformGeneration;
    return true;
}

// 0x5AE830 - pop мировой матрицы (уровень 1 не выталкивается: гейты > 1). Вершины не меняются,
// пока стек на пределе, поэтому неудачные push вложены друг в друга и снимаются первыми
void Renderer::ResetWorldTransform() {
    if (mWorldOverflowDepth > 0) {
        --mWorldOverflowDepth;
        return;
    }
    if (mFullMatrixTop > 1 && mWorldMatrixTop > 1) {
        --mFullMatrixTop;
        --mWorldMatrixTop;
        mTransformStamp = ++gTransformGeneration;
        if (!mCollecting) {
            gScene3D.SetWorld(mWorldMatrixStack[mWorldMatrixTop]);
        }
    }
}

// 0x5AE4E0 - позиция камеры в мировых координатах (pos обратной view-матрицы)
Vector3* Renderer::GetWorldCameraPos() {
    return &mProjMatrixStack[0].pos;
}

// 0x5AE4F0 - позиция камеры в текущем локальном пространстве
Vector3* Renderer::GetCameraPos() {
    return &mFullMatrixInvStack[mFullMatrixTop].pos;
}

Vector3 Renderer::GetLodWorldPos() {
    return HasLodEye() ? GetLodEye() : *GetWorldCameraPos();
}

float Renderer::GetLodDistance(const Vector3& local) {
    const Vector3 world = mWorldMatrixStack[mWorldMatrixTop].TransformPoint(local);
    return static_cast<float>((world - GetLodWorldPos()).Length());
}

float Renderer::GetLodDepth(const Vector3& local) {
    const Vector3 world           = mWorldMatrixStack[mWorldMatrixTop].TransformPoint(local);
    const scene3d::ViewBase& base = gScene3D.GetViewBase();
    if (base.mValid) {
        const RenderMatrix& m = base.mView;
        const float depth     = world.x * m._13 + world.y * m._23 + world.z * m._33 + m._43;
        if (depth > 0.0f) {
            return depth;
        }
    }
    return static_cast<float>((world - GetLodWorldPos()).Length());
}

Vector3 Renderer::GetLodLocalPos() {
    if (!HasLodEye()) {
        return *GetCameraPos();
    }
    return mWorldMatrixStack[mWorldMatrixTop].GetInverse().TransformPoint(GetLodEye());
}

// 0x50BD70 - отдать собранный RenderLight менеджеру света, если он есть; true - узел добавлен
static bool SubmitLight(const RenderLight& light, Renderer* renderer, LightData* src, bool vehicleHeadlight) {
    return gLightManager && gLightManager->AddLight(&light, renderer, src, vehicleHeadlight);
}

// 0x50BD90 - снять верхний свет
static void RemoveTopLight(Renderer* renderer) {
    if (gLightManager) {
        gLightManager->RemoveTopLight(renderer);
    }
}

namespace {

// Источник для менеджера света и списка вида: позиция p и направление d в мире
void FillRenderLight(const LightData& light, const Vector3& p, const Vector3& d, RenderLight& d3d) {
    memset(&d3d, 0, sizeof(d3d));
    float diffR       = light.mColorR * light.mIntensity;
    float diffG       = light.mColorG * light.mIntensity;
    float diffB       = light.mColorB * light.mIntensity;
    d3d.mDiffuse.mR   = diffR;
    d3d.mDiffuse.mG   = diffG;
    d3d.mDiffuse.mB   = diffB;
    d3d.mDiffuse.mA   = 1.0f;
    d3d.mSpecular     = d3d.mDiffuse;
    d3d.mAmbient.mA   = 1.0f;
    d3d.mPosition.x   = p.x;
    d3d.mPosition.y   = p.y;
    d3d.mPosition.z   = p.z;
    d3d.mDirection.x  = d.x;
    d3d.mDirection.y  = d.y;
    d3d.mDirection.z  = d.z;
    d3d.mFalloff      = 1.0f;
    d3d.mAttenuation0 = light.mAttenuation0;
    d3d.mAttenuation1 = light.mAttenuation1;
    d3d.mAttenuation2 = light.mAttenuation2;
    d3d.mTheta        = light.mInnerCone;
    d3d.mPhi          = light.mInnerCone + light.mOuterConeDelta;
    if (light.mType == LightData::kTypeDirectional) {
        d3d.mType  = LIGHT_DIRECTIONAL;
        d3d.mRange = 10000.0f;
    } else if (light.mType == LightData::kTypePoint) {
        d3d.mType  = LIGHT_POINT;
        d3d.mRange = (float)(4.0 / sqrt(light.mAttenuation2));
    } else if (light.mType == LightData::kTypeSpot) {
        d3d.mType  = LIGHT_SPOT;
        d3d.mRange = (float)(4.0 / sqrt(light.mAttenuation2));
    }
}

// Лампа поддерева при отложенном освещении светит не дальше сферы поддерева с запасом
float LimitBySubtree(const Matrix& wm, const Vector3& p, const BoundSphere& subtree, float range, LightOutcome& outcome) {
    const Vector3 center   = wm.TransformPoint(subtree.center);
    const float scale      = static_cast<float>(wm.right.Length());
    const float reach      = static_cast<float>((p - center).Length()) + subtree.radius * scale * 1.25f + 2.0f;
    outcome.mSubtreeCenter = center;
    outcome.mSubtreeRadius = subtree.radius * scale;
    if (reach < range) {
        outcome.mLimited = true;
        return reach;
    }
    return range;
}

} // namespace

// Лампа под ключом фар модели техники при gDeferredHeadlightCones в список вида не идёт:
// её заменяют лучи Vehicle::SubmitDeferredLights
int32 Renderer::ListDeferredLight(const LightData& light, const BoundSphere* subtree, const BlockLamp* source, const Vector3& p, const Vector3& d, const RenderLight& d3d) {
    const Matrix& wm = mWorldMatrixStack[mWorldMatrixTop];
    if (source && gEnvProbeLights.IsCollecting()) {
        gEnvProbeLights.AddLamp(source, p, d, false);
    }
    LightOutcome outcome;
    outcome.mMainView     = true;
    outcome.mSubtree      = subtree != nullptr;
    const float range     = subtree ? LimitBySubtree(wm, p, *subtree, d3d.mRange, outcome) : d3d.mRange;
    outcome.mRange        = d3d.mRange;
    outcome.mLimitedRange = range;
    if (source) {
        gOffscreenLamps.NoteVisited(source, p);
    }

    int32 deferredId = -1;
    if (source && source->mVehicleHeadlight && gDeferredHeadlightCones) {
        outcome.mFate = LightFate::DeferredReplaced;
    } else {
        const size_t listed = gDeferredRenderer.GetLightCount();
        deferredId          = gDeferredRenderer.AddLight(d3d, range, subtree != nullptr, outcome.mLimited, source && source->mKeepScoped);
        outcome.mFate       = gDeferredRenderer.GetLightCount() > listed ? LightFate::Deferred : LightFate::DeferredDropped;
        if (outcome.mFate == LightFate::Deferred && source && light.mType == LightData::kTypeSpot) {
            gShadowViews.OfferLamp(source, static_cast<int32>(listed));
        }
        if (outcome.mFate == LightFate::Deferred && light.mType == LightData::kTypeDirectional && !subtree) {
            gCascadeShadows.OfferLight(source, static_cast<int32>(listed));
        }
        outcome.mDeferredId = deferredId;
    }
    if (gLightCapture.IsCapturing()) {
        gLightCapture.Record(light, source, p, d, outcome, static_cast<uint8>(PassKind::Main));
    }
    return deferredId;
}

void Renderer::CollectLight(LightData* light, const BoundSphere* subtree, const BlockLamp* source) {
    const Matrix& wm = mWorldMatrixStack[mWorldMatrixTop];
    const Vector3 p  = wm.TransformPoint(light->mPosition);
    const Vector3 d  = wm.TransformDir(light->mDirection);
    RenderLight d3d;
    FillRenderLight(*light, p, d, d3d);
    if (!subtree) {
        gFrameLights.AddGlobal(light, d3d, source, p, d);
    }
    if (gFrameRenderer.IsDeferredLighting()) {
        const int32 scopedId = ListDeferredLight(*light, subtree, source, p, d, d3d);
        if (source) {
            gFrameLights.AddListed(source, p, scopedId);
        }
    }
}

void Renderer::CountLight(LightData* light, bool subtree) {
    rhi::LightCounters& stats = rhi::gFrameCounters.mLights;
    if (light->mStatFrame != rhi::gCounterFrame) {
        light->mStatFrame = rhi::gCounterFrame;
        ++stats.mApplied;
        stats.mDirectional += light->mType == LightData::kTypeDirectional ? 1 : 0;
        stats.mHeadlights += light->mPriority >= 140 && light->mPriority <= 150 ? 1 : 0;
        stats.mSubtree += subtree ? 1 : 0;
    }
}

// Запись стека кладётся всегда, как после ApplyLight: её снимает конец прохода
void Renderer::ReplayLights(FrameLights::Stage stage) {
    rhi::LightCounters& stats = rhi::gFrameCounters.mLights;
    const bool capture        = gLightCapture.IsCapturing() && !gFrameRenderer.IsDeferredLighting();
    for (const FrameLights::Global& global : gFrameLights.GetGlobals(stage)) {
        CountLight(global.mData, false);
        const bool headlight = global.mSource && global.mSource->mVehicleHeadlight;
        const bool submitted = SubmitLight(global.mLight, this, global.mData, headlight);
        if (!submitted && gLightManager) {
            ++stats.mManagerDropped;
        }
        if (capture) {
            LightOutcome outcome;
            outcome.mFate         = submitted || !gLightManager ? LightFate::Forward : LightFate::ManagerDropped;
            outcome.mMainView     = true;
            outcome.mRange        = global.mLight.mRange;
            outcome.mLimitedRange = global.mLight.mRange;
            gLightCapture.Record(*global.mData, global.mSource, global.mPosition, global.mDirection, outcome, static_cast<uint8>(PassKind::Main));
        }
        mLightStack.push_back({-1, submitted});
    }
    stats.mPeakStack = std::max<uint32>(stats.mPeakStack, static_cast<uint32>(mLightStack.size()));
}

// 0x5AD110 - регистрирует источник света. mPosition переводится полной мировой матрицей,
// mDirection - только поворотной частью; собирается RenderLight (diffuse = specular =
// color * intensity, ambient = 0; тип по mType 1/2/3 -> DIRECTIONAL/POINT/SPOT; range =
// 10000 у направленного, иначе 4/sqrt(att2)) и отдаётся менеджеру света. Запись стека света
// кладётся всегда, даже если менеджер или список вида источник не приняли. В главном виде
// при отложенном освещении лампа уже стоит в списке вида после прохода света; экземпляр,
// до которого дошёл только обход отрисовки, дописывается в список здесь
void Renderer::ApplyLight(LightData* light, const BoundSphere* subtree, const BlockLamp* source) {
    if (mCollecting) {
        RenderList::Entry& entry = mRenderList.mEntries.emplace_back();
        entry.mKind              = RenderList::Kind::LightPush;
        entry.mContext           = CurrentContext();
        entry.mLight             = light;
        entry.mSubtree           = subtree;
        entry.mSource            = source;
        return;
    }
    rhi::LightCounters& stats = rhi::gFrameCounters.mLights;
    const bool mainView       = gFrameRenderer.InPrimaryView();
    const bool deferred       = gFrameRenderer.IsDeferredLighting() && mainView;

    const Matrix& wm = mWorldMatrixStack[mWorldMatrixTop];
    const Vector3 p  = wm.TransformPoint(light->mPosition);
    const Vector3 d  = wm.TransformDir(light->mDirection);
    if (source && gEnvProbeLights.IsCollecting() && GetPassKind() == PassKind::EnvFace) {
        gEnvProbeLights.AddLamp(source, p, d, true);
    }
    CountLight(light, subtree != nullptr);

    RenderLight d3d;
    FillRenderLight(*light, p, d, d3d);

    int32 deferredId = -1;
    if (deferred && !(source && gFrameLights.FindListed(source, p, deferredId))) {
        deferredId = ListDeferredLight(*light, subtree, source, p, d, d3d);
        ++rhi::gFrameCounters.mDeferred.mLateLamps;
    }
    LightRecord* captured = nullptr;
    if (!deferred && gLightCapture.IsCapturing()) {
        LightOutcome outcome;
        outcome.mFate         = LightFate::Forward;
        outcome.mMainView     = mainView;
        outcome.mSubtree      = subtree != nullptr;
        outcome.mRange        = d3d.mRange;
        outcome.mLimitedRange = subtree ? LimitBySubtree(wm, p, *subtree, d3d.mRange, outcome) : d3d.mRange;
        captured              = gLightCapture.Record(*light, source, p, d, outcome, static_cast<uint8>(GetPassKind()));
    }
    const bool submitted = SubmitLight(d3d, this, light, source && source->mVehicleHeadlight);
    if (!submitted && gLightManager) {
        ++stats.mManagerDropped;
        if (captured) {
            captured->mOutcome.mFate = LightFate::ManagerDropped;
        }
    }

    mLightStack.push_back({deferredId, submitted});
    if (deferredId >= 0) {
        UpdateLightSet();
    }
    stats.mPeakStack = std::max<uint32>(stats.mPeakStack, static_cast<uint32>(mLightStack.size()));
}

float Renderer::GetDeferredLampRange(const BlockLamp& lamp, const Matrix& world) {
    const Vector3 p = world.TransformPoint(lamp.mLight.mPosition);
    RenderLight d3d;
    FillRenderLight(lamp.mLight, p, world.TransformDir(lamp.mLight.mDirection), d3d);
    LightOutcome outcome;
    return LimitBySubtree(world, p, lamp.mPos, d3d.mRange, outcome);
}

void Renderer::AddOffscreenLamp(const BlockLamp& lamp, const Matrix& world) {
    const LightData& light = lamp.mLight;
    const Vector3 p        = world.TransformPoint(light.mPosition);
    const Vector3 d        = world.TransformDir(light.mDirection);
    RenderLight d3d;
    FillRenderLight(light, p, d, d3d);
    LightOutcome outcome;
    outcome.mMainView     = true;
    outcome.mSubtree      = true;
    outcome.mOffscreen    = true;
    const float range     = LimitBySubtree(world, p, lamp.mPos, d3d.mRange, outcome);
    outcome.mRange        = d3d.mRange;
    outcome.mLimitedRange = range;

    if (gEnvProbeLights.IsCollecting()) {
        gEnvProbeLights.AddLamp(&lamp, p, d, false);
    }
    const size_t listed = gDeferredRenderer.GetLightCount();
    gDeferredRenderer.AddLight(d3d, range, true, outcome.mLimited, false);
    const bool added = gDeferredRenderer.GetLightCount() > listed;
    outcome.mFate    = added ? LightFate::Deferred : LightFate::DeferredDropped;
    gFrameLights.AddListed(&lamp, p, -1);
    if (added) {
        ++rhi::gFrameCounters.mDeferred.mOffscreenLamps;
        if (light.mType == LightData::kTypeSpot) {
            gShadowViews.OfferLamp(&lamp, static_cast<int32>(listed));
        }
    }
    if (gLightCapture.IsCapturing()) {
        gLightCapture.Record(light, &lamp, p, d, outcome, static_cast<uint8>(PassKind::Main));
    }
}

// 0x5ADBB0 - снимает верхнюю запись стека света; узел менеджера света снимается, только если
// он был добавлен этой записью
void Renderer::PopLight() {
    if (mCollecting) {
        RenderList::Entry& entry = mRenderList.mEntries.emplace_back();
        entry.mKind              = RenderList::Kind::LightPop;
        entry.mContext           = CurrentContext();
        return;
    }
    if (mLightStack.empty()) {
        return;
    }
    const LightStackEntry top = mLightStack.back();
    mLightStack.pop_back();
    if (top.mSubmitted) {
        RemoveTopLight(this);
    }
    if (top.mDeferredId >= 0) {
        UpdateLightSet();
    }
}

// Лампы поддерева на стеке - набор, которому они светят при отложенном освещении
uint32 Renderer::UpdateLightSet() {
    uint32 mask[rhi::kDeferredLightWords] {};
    for (const LightStackEntry& entry : mLightStack) {
        const int32 id = entry.mDeferredId;
        if (id >= 0) {
            mask[id >> 5] |= 1u << (id & 31);
        }
    }
    const uint32 set = gDeferredRenderer.FindLightSet(mask);
    gScene3D.SetLightSet(set);
    return set;
}

// 0x5AE940 - начало кадра/прохода: сброс всей per-frame статистики, света и кэша материала,
// опциональный clear устройства. clearArg < 0 - без clear
void Renderer::BeginRenderPass(int clearArg) {
    mBlockVisits    = 0;
    gRastrCount     = 0;
    gFacesCount     = 0;
    gTextureCount   = 0;
    gGouraudCount   = 0;
    gMasksCount     = 0;
    mColFacesTested = 0;
    memset(&mStatSwFaces, 0, kFrameStatsSize);
    mLightStack.clear();
    ResetMaterialCache();
    if (clearArg >= 0) {
        mSurface->ClearDevice(SurfaceColor::Index(static_cast<uint8>(clearArg)));
    }
}

// 0x5AE9E0 - конец кадра/прохода: снимок стат-аккумулятора в поля, поп всего стека света.
void Renderer::EndRenderPass() {
    mColFacesTested = gColFacesTested;
    while (!mLightStack.empty()) {
        if (mLightStack.back().mSubmitted) {
            RemoveTopLight(this);
        }
        mLightStack.pop_back();
    }
}

// 0x5ADC10 - кэширует нормированные границы тумана (mFogStartNorm/EndNorm = значение /
// mNearPlane, mFogColorIndex) и при kRenderFog задаёт цвет (палитра mColors[colorIdx] в
// ARGB) и сырые границы. Включение тумана задаёт описание материала по kRenderFog
void Renderer::SetFog(double fogStart, double fogEnd, int colorIdx) {
    mFogColorIndex = colorIdx;
    mFogStart      = fogStart;
    mFogEnd        = fogEnd;
    mFogEndNorm    = (float)(fogEnd / mNearPlane);
    mFogStartNorm  = (float)(fogStart / mNearPlane);
    // Сбор списка только запоминает туман: в сцену его ставит контекст при рисовании
    if (mCollecting || !(GetRegionFlags() & kRenderFog)) {
        return;
    }

    GraphicsPalette* pal = mSurface->GetPalette();
    if (pal) {
        const RGB& c    = pal->mColors[colorIdx];
        uint32 fogColor = (uint32)(int)((double)c.r * 0.00392156862745098 * 255.0) | 0xFFFFFF00u;
        fogColor        = (fogColor << 8) | (uint32)(int)((double)c.g * 0.00392156862745098 * 255.0);
        fogColor        = (fogColor << 8) | (uint32)(int)((double)c.b * 0.00392156862745098 * 255.0);
        gScene3D.SetFogColor(fogColor);
    }
    gScene3D.SetFogRange((float)fogStart, (float)fogEnd);
}

// 0x5ADD80 - ambient-подсветка: кэш R в mAmbientR, g/b < 0 означает "как r"; в сцену - ARGB
// (компоненты * 255)
void Renderer::SetAmbient(double r, double g, double b) {
    mAmbientR = r;
    if (g < 0.0) {
        g = r;
    }
    double bb = b;
    if (b < 0.0) {
        bb = r;
    }
    mAmbientG = g;
    mAmbientB = bb;
    if (mCollecting) {
        return;
    }
    uint32 amb = (uint32)(uint8)(int)(r * 255.0) | 0xFFFFFF00u;
    amb        = (amb << 8) | (uint32)(int)(g * 255.0);
    amb        = (amb << 8) | (uint32)(int)(bb * 255.0);
    gScene3D.SetAmbient(amb);
}

// 0x5B4F00 - камера с лицевой стороны плоскости: плоскость в локальных координатах,
// dot(camPosLocal, normal) + d > 0.001. Возврат 0/1
int Renderer::IsCameraFrontOfPlane(Plane* plane) {
    const Vector3& cam = mFullMatrixInvStack[mFullMatrixTop].pos;
    double side        = cam.Dot(plane->normal) + plane->dist;
    return side > 0.001 ? 1 : 0;
}

// 6 плоскостей frustum из транспонированной полной матрицы уровня (боковые - через cos45):
// FAR (-front), NEAR (front), лево/право (cos45 * (+-right + front)), низ
// (cos45 * (up + front)), верх (направление (0, cos45, -cos45), повёрнутое матрицей). Каждая
// плоскость нормируется по |n|.
void Renderer::BuildFrustumPlanes(const Matrix& full, double farRange, double nearVal) {
    mFrustumMatrix = full;
    mFrustumFar    = farRange;
    mFrustumNear   = nearVal;
    mFrustumValid  = true;
    FillFrustumPlanes(mFrustumPlanes, full, farRange, nearVal);
}

void Renderer::FillFrustumPlanes(FrustumPlane* planes, const Matrix& full, double farRange, double nearVal) const {
    const float gCos45 = 0.70710677f; // sqrt(2) * 0.5

    const Matrix m = full.Transposed();
    auto make      = [](FrustumPlane& plane, Vector3 n, float d, int32 bit) {
        const float len = (float)n.Length();
        n /= len;
        d /= len;
        plane.mNormal = n;
        plane.mDist   = d;
        plane.mBit    = bit;
    };

    // Орто: полная матрица приводит рамку вида к |x|, |z| <= 1, глубина в мировых
    // единицах. Ближняя плоскость - предел досягаемости отбрасывающих: что её
    // пересекает, рисуется с зажатой глубиной (каскады теней)
    if (IsOrtho()) {
        make(planes[0], -m.front, (float)(farRange - m.pos.y), kClipFar);
        make(planes[1], m.front, (float)(m.pos.y - nearVal), kClipNear);
        make(planes[2], m.right, m.pos.x + 1.0f, kClipLeft);
        make(planes[3], -m.right, 1.0f - m.pos.x, kClipRight);
        make(planes[4], m.up, m.pos.z + 1.0f, kClipBottom);
        make(planes[5], -m.up, 1.0f - m.pos.z, kClipTop);
        return;
    }

    // FAR: -front, d = farRange - pos.y
    make(planes[0], -m.front, (float)(farRange - m.pos.y), kClipFar);
    // NEAR: front, d = pos.y - nearVal
    make(planes[1], m.front, (float)(m.pos.y - nearVal), kClipNear);
    // Лево: cos45*(right + front), d = cos45*(pos.x + pos.y)
    make(planes[2], (m.right + m.front) * gCos45, gCos45 * (m.pos.x + m.pos.y), kClipLeft);
    // Право: cos45*(front - right), d = cos45*(pos.y - pos.x)
    make(planes[3], (m.front - m.right) * gCos45, gCos45 * (m.pos.y - m.pos.x), kClipRight);
    // Низ: cos45*(up + front), d = cos45*(pos.z + pos.y)
    make(planes[4], (m.up + m.front) * gCos45, gCos45 * (m.pos.z + m.pos.y), kClipBottom);
    // Верх: нормаль = направление (0, cos45, -cos45), повёрнутое матрицей m;
    // d = dot((0, cos45, -cos45), pos)
    const Vector3 axis {0.0f, gCos45, -gCos45};
    make(planes[5], m.TransformDir(axis), axis.Dot(m.pos), kClipTop);
}

namespace {

// Во сколько раз матрица растягивает сферу: по наибольшей оси
float MaxScale(const Matrix& m) {
    return static_cast<float>(std::sqrt(std::max({m.right.LengthSq(), m.front.LengthSq(), m.up.LengthSq()})));
}

} // namespace

// Плоскости вида в мире зависят от камеры, окна портала и границ глубины, но не от
// пространства объекта: сфера переводится в мир одной точкой
void Renderer::UpdateWorldPlanes() {
    // Базовая проекция - уровень 1 стека, выше лежат окна порталов
    const bool unclipped = mPortalWindowsIgnored > 0 && mMirrorRoomDepth == 0 && mProjMatrixTop > 1;
    const Matrix& proj   = mProjMatrixStack[unclipped ? 1 : mProjMatrixTop];
    const bool ortho     = IsOrtho();
    if (mWorldPlanesValid && ortho == mWorldPlanesOrtho && memcmp(&proj, &mWorldPlanesProj, sizeof(Matrix)) == 0 && memcmp(&mViewMatrix, &mWorldPlanesView, sizeof(Matrix)) == 0 &&
        memcmp(&mFarPlane, &mWorldPlanesFar, sizeof(double)) == 0 && memcmp(&mNearPlane, &mWorldPlanesNear, sizeof(double)) == 0) {
        return;
    }
    mWorldPlanesProj  = proj;
    mWorldPlanesView  = mViewMatrix;
    mWorldPlanesFar   = mFarPlane;
    mWorldPlanesNear  = mNearPlane;
    mWorldPlanesOrtho = ortho;
    mWorldPlanesValid = true;
    FillFrustumPlanes(mWorldPlanes, mViewMatrix * proj, mFarPlane, mNearPlane);
}

int Renderer::TestWorldSphere(const Vector3& center, float radius) {
    UpdateWorldPlanes();
    int mask = 0;
    // Знаковая дистанция до сферы против +-radius: сфера целиком за плоскостью -
    // невидима, пересекает - бит плоскости в маску
    for (const FrustumPlane& plane : mWorldPlanes) {
        const double sd = plane.mNormal.DotD(center) + plane.mDist;
        if (sd < -radius) {
            return 0;
        }
        if (sd < radius) {
            mask |= plane.mBit;
        }
    }
    return mask ? mask : kClipInside;
}

float Renderer::GetWorldScale() {
    if (mWorldScaleStamp != mTransformStamp) {
        mWorldScaleStamp = mTransformStamp;
        mWorldScale      = MaxScale(mWorldMatrixStack[mWorldMatrixTop]);
    }
    return mWorldScale;
}

// 0x5B4F50 - frustum-тест bounding-сферы в текущем пространстве. Радиус 0 ->
// kClipFrustumMask. Возврат: 0 - вне (сфера целиком за какой-то плоскостью), kClipInside -
// целиком внутри, иначе маска пересекаемых плоскостей kClip* -> mClipPlaneMask
int Renderer::IsPointVisible(BoundSphere* sphere) {
    if (sphere->radius == 0.0f) {
        mClipPlaneMask = kClipFrustumMask;
        return kClipFrustumMask;
    }
    const int result = TestWorldSphere(mWorldMatrixStack[mWorldMatrixTop].TransformPoint(sphere->center), sphere->radius * GetWorldScale());
    mClipPlaneMask   = result == kClipInside ? 0 : result;
    return result;
}

bool Renderer::IsSphereVisible(const BoundSphere& sphere, const Matrix& space, bool relative) {
    if (sphere.radius == 0.0f) {
        return true;
    }
    Vector3 center = space.TransformPoint(sphere.center);
    float radius   = sphere.radius * MaxScale(space);
    if (relative) {
        center = mWorldMatrixStack[mWorldMatrixTop].TransformPoint(center);
        radius *= GetWorldScale();
    }
    return TestWorldSphere(center, radius) != 0;
}

void Renderer::UpdateUnclippedMatrix() {
    mUnclippedMatrixStack[mFullMatrixTop] = mWorldMatrixStack[mWorldMatrixTop] * mViewMatrix * mProjMatrixStack[1];
}

// Плоскости зависят только от матрицы вида (полной или без окон порталов) и границ: подряд
// идущие сферы одного объекта проверяются без пересчёта. Сравнение побитовое
void Renderer::UpdateFrustumPlanes() {
    // Базовая проекция - уровень 1 стека, выше лежат окна порталов
    const bool unclipped = mPortalWindowsIgnored > 0 && mMirrorRoomDepth == 0 && mProjMatrixTop > 1;
    const Matrix& full   = unclipped ? mUnclippedMatrixStack[mFullMatrixTop] : mFullMatrixStack[mFullMatrixTop];
    if (!mFrustumValid || memcmp(&full, &mFrustumMatrix, sizeof(Matrix)) != 0 || memcmp(&mFarPlane, &mFrustumFar, sizeof(double)) != 0 ||
        memcmp(&mNearPlane, &mFrustumNear, sizeof(double)) != 0) {
        BuildFrustumPlanes(full, mFarPlane, mNearPlane);
    }
}

void Renderer::GetFrustumPlanes(Plane (&planes)[kFrustumPlaneCount]) {
    UpdateFrustumPlanes();
    for (uint32 i = 0; i < kFrustumPlaneCount; ++i) {
        planes[i].normal = mFrustumPlanes[i].mNormal;
        planes[i].dist   = mFrustumPlanes[i].mDist;
    }
}

const Vector3& Renderer::GetInverseOrigin(const Matrix& m) {
    if (!mInverseOriginValid || memcmp(&m, &mInverseOriginMatrix, sizeof(Matrix)) != 0) {
        mInverseOriginMatrix = m;
        mInverseOrigin       = m.GetInverse().pos;
        mInverseOriginValid  = true;
    }
    return mInverseOrigin;
}

// 0x5B56A0 - push портального окна. Проецирует 4 угла портала полной матрицей уровня в
// mClipVertices, клипает квад 4 плоскостями frustum, считает NDC-bbox. Вершина ближе near
// (y < 0.1) -> вырожденный путь (identity-проекция и полный вьюпорт). Иначе bbox клампится к
// [-1,1], отсекается вне экрана, строится суб-проекция (сдвиг центра + масштаб 2/размер) и
// суб-вьюпорт (fixed-point). mirrorFlag добавляет матрицу отражения в world-стек. Возврат
// 1 - окно запушено, 0 - портал не виден или стеки на пределе
int Renderer::PushPortalWindow(Vector3* corners, int mirrorFlag) {
    if (mProjMatrixTop >= kMatrixStackLimit || mFullMatrixTop >= kMatrixStackLimit || mWorldMatrixTop >= kMatrixStackLimit) {
        return 0;
    }
    Matrix mirrorBase; // базовый ориентир зеркала (identity, если не mirror)

    // Проекция 4 углов + инициализация клип-workspace
    const Matrix& fm = mFullMatrixStack[mFullMatrixTop];
    for (int i = 0; i < 4; ++i) {
        mClipVertices[i]   = fm.TransformPoint(corners[i]);
        mClipIndices[0][i] = i;
    }

    // Зеркало: ориентир плоскости портала (RotationX(-pitch) применяется последним)
    if (mirrorFlag) {
        const Vector3 e1 = corners[2] - corners[1];
        const Vector3 e0 = corners[0] - corners[1];
        Vector3 n        = e0.Cross(e1);
        float yaw;
        float pitch;
        ExtractYawPitch(n, &yaw, &pitch);
        Matrix pos; // SetMatrixPos: identity + трансляция
        pos.pos    = -corners[0];
        mirrorBase = pos * Matrix::RotationZ(-yaw) * Matrix::RotationX(-pitch);
    }

    // Клип квада 4 фрустум-плоскостями (финальные индексы -> mClipIndices[0])
    mClipVertexCount = 4;
    int cnt          = 4;
    cnt              = ClipPolyByFrustumPlane(cnt, mClipIndices[1], mClipIndices[0], kClipTop);
    cnt              = ClipPolyByFrustumPlane(cnt, mClipIndices[0], mClipIndices[1], kClipRight);
    cnt              = ClipPolyByFrustumPlane(cnt, mClipIndices[1], mClipIndices[0], kClipBottom);
    cnt              = ClipPolyByFrustumPlane(cnt, mClipIndices[0], mClipIndices[1], kClipLeft);
    if (!cnt) {
        return 0;
    }
    mClipVertexCount = cnt;

    // NDC-bbox; вырождение при вершине ближе near (y < 0.1)
    float minX = 1.0f;
    float maxX = -1.0f;
    float minY = 1.0f;
    float maxY = -1.0f;
    int32* idx = mClipIndices[0];
    for (int i = 0; i < cnt; ++i) {
        const Vector3& v = mClipVertices[idx[i]];
        if (v.y < 0.1f) {
            // Вырожденный путь: копия текущей проекции + полный вьюпорт
            mProjMatrixStack[mProjMatrixTop + 1] = mProjMatrixStack[mProjMatrixTop];
            ++mProjMatrixTop;
            Matrix identity;
            SetupWorldTransform(&identity, true);
            mViewportStackX[mViewportStackDepth]     = mViewportX;
            mViewportStackY[mViewportStackDepth]     = mViewportY;
            mViewportStackHalfW[mViewportStackDepth] = mViewportHalfW;
            mViewportStackHalfH[mViewportStackDepth] = mViewportHalfH;
            ++mViewportStackDepth;
            return 1;
        }
        float px = v.x / v.y;
        float py = v.z / v.y;
        if (minX > px) {
            minX = px;
        }
        if (maxX < px) {
            maxX = px;
        }
        if (minY > py) {
            minY = py;
        }
        if (maxY < py) {
            maxY = py;
        }
    }

    // Отсев вне экрана + кламп bbox к [-1, 1]
    if (minX > 1.0f) {
        return 0;
    }
    if (minY > 1.0f) {
        return 0;
    }
    if (maxX < -1.0f) {
        return 0;
    }
    if (maxY < -1.0f) {
        return 0;
    }
    if (minX < -1.0f) {
        minX = -1.0f;
    }
    if (maxX > 1.0f) {
        maxX = 1.0f;
    }
    if (minY < -1.0f) {
        minY = -1.0f;
    }
    if (maxY > 1.0f) {
        maxY = 1.0f;
    }
    if (!(minX < maxX)) {
        return 0;
    }
    if (minY >= maxY) {
        return 0;
    }

    // Суб-проекция: сдвиг центра bbox в 0 + масштаб 2/размер
    float centerY = (maxY + minY) * 0.5f;
    Matrix shift(1.0f, 0.0f, 0.0f, -((maxX + minX) * 0.5f), 1.0f, -centerY, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    float scaleX = (float)(2.0 / (maxX - minX));
    float scaleY = (float)(2.0 / (maxY - minY));
    shift.MultiplyInPlace(Matrix::Scale(scaleX, 1.0f, scaleY));

    Matrix subProj                       = mProjMatrixStack[mProjMatrixTop] * shift;
    mProjMatrixStack[mProjMatrixTop + 1] = subProj;
    ++mProjMatrixTop;

    // World-трансформ: зеркало отражает мировую матрицу относительно портала
    Matrix worldMat;
    if (mirrorFlag) {
        Matrix reflect(-1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
        // Именно GetInverse, а не Inverse: у него строка pos считается по уже округлённым элементам
        // поворота.
        Matrix invMirror = mirrorBase.GetInverse();
        mirrorBase       = mirrorBase * reflect * invMirror;
        worldMat         = mWorldMatrixStack[mWorldMatrixTop] * mirrorBase;
        SetupWorldTransform(&worldMat, false);
    } else {
        SetupWorldTransform(&mWorldMatrixStack[mWorldMatrixTop], false);
    }

    // Суб-вьюпорт (fixed-point): смещение к NDC-bbox + сужение размеров
    int32 halfW    = mViewportHalfW;
    int32 offX     = (int32)(int64)((minX + 1.0) * (double)halfW);
    int32 halfH    = mViewportHalfH;
    int32 offY     = (int32)(int64)((1.0 - maxY) * (float)halfH);
    int32 newHalfW = 0x8000 - (int32)(int64)((double)halfW * (maxX - minX) * -0.5);
    int32 newHalfH = 0x8000 - (int32)(int64)((float)halfH * (maxY - minY) * -0.5);
    if (offX + 2 * newHalfW > 2 * halfW) {
        newHalfW = halfW - (offX >> 1);
    }
    if (offY + 2 * newHalfH > 2 * halfH) {
        newHalfH = halfH - (offY >> 1);
    }
    mViewportHalfH                           = newHalfH;
    mViewportX                               = offX + mViewportX;
    mViewportHalfW                           = newHalfW;
    mViewportY                               = offY + mViewportY;
    mViewportStackX[mViewportStackDepth]     = mViewportX;
    mViewportStackY[mViewportStackDepth]     = mViewportY;
    mViewportStackHalfW[mViewportStackDepth] = mViewportHalfW;
    mViewportStackHalfH[mViewportStackDepth] = mViewportHalfH;
    ++mViewportStackDepth;
    return 1;
}

// 0x5B60B0 - pop портального окна: pop world-трансформа, декремент проекции и вьюпорт-стека,
// восстановление вьюпорта из стека
int Renderer::PopPortalWindow() {
    ResetWorldTransform();
    --mProjMatrixTop;
    --mViewportStackDepth;
    int d          = mViewportStackDepth;
    mViewportX     = mViewportStackX[d - 1];
    mViewportY     = mViewportStackY[d - 1];
    mViewportHalfW = mViewportStackHalfW[d - 1];
    mViewportHalfH = mViewportStackHalfH[d - 1];
    return d;
}

// 0x5B4970. kClipNear клипается безусловно, остальные плоскости - по биту маски, перечитываемой
// перед каждой плоскостью. Проекция в double с усечением; ось глубины - Y.
void Renderer::DrawLine3D(Vector3 from, Vector3 to, int32 color) {
    mFullMatrixStack[mFullMatrixTop].OffsetPoint(from);
    mClipVertices[0]   = from;
    mClipIndices[0][0] = 0;
    mFullMatrixStack[mFullMatrixTop].OffsetPoint(to);
    mClipIndices[0][1] = 1;
    mClipVertices[1]   = to;
    mClipVertexCount   = 2;
    mClipPlaneMask |= kClipFrustumMask;

    int32 count                  = ClipPolyByFrustumPlane(2, mClipIndices[1], mClipIndices[0], kClipNear);
    int32 cur                    = 1;
    static const int32 kPlanes[] = {kClipTop, kClipRight, kClipBottom, kClipLeft};
    for (int32 plane : kPlanes) {
        if (mClipPlaneMask & plane) {
            count = ClipPolyByFrustumPlane(count, mClipIndices[cur ^ 1], mClipIndices[cur], plane);
            cur ^= 1;
        }
    }
    if (!count) {
        return;
    }

    const double width  = mSurface->mWidth;
    const double height = mSurface->mHeight;
    for (int32 i = 0; i < count; ++i) {
        const Vector3& v      = mClipVertices[mClipIndices[cur][i]];
        const double invDepth = 1.0 / v.y;
        mScreenPoints[i].mX   = static_cast<int32>((invDepth * v.x + 1.0f) * width * 0.5f);
        mScreenPoints[i].mY   = static_cast<int32>((1.0f - invDepth * v.z) * height * 0.5f);
    }
    for (int32 i = 1; i < count; ++i) {
        DrawLine(mSurface, mScreenPoints[i - 1].mX, mScreenPoints[i - 1].mY, mScreenPoints[i].mX, mScreenPoints[i].mY, SurfaceColor::Index(static_cast<uint8>(color)));
    }
}

// 0x5B4CD0 - блит маски по id блиттером DrawMask2. projectByCamera == 1 - точка проецируется
// полной матрицей (глубина - ось Y, отсев ближе 1.0 и дальше mFarPlane; flags блиттера =
// (int)(1/depth * 0xFFFFFF)), иначе x/y - готовые экранные координаты (flags = 0). alignType
// kAlign* - привязка относительно ширины и высоты маски; вне вьюпорта не рисуется
void Renderer::BlitMask(int32 projectByCamera, int32 alignType, float x, float y, float z, int32 maskId) {
    // Блит идёт в 2D кадра, мимо цели вида: виды вне кадра его не рисуют
    if (!mSurface || IsSideEffectFree()) {
        return;
    }
    if (maskId < 0 || maskId >= mMasksCount) {
        LogError("Sprite have illegal maskindex.");
    }
    // Маска разыменовывается сразу после LogError
    Mask* mask = mMasks[maskId];
    int32 w    = (uint16)mask->mWidth;
    int32 h    = (uint16)mask->mHeight;

    int32 sx;
    int32 sy;
    uint32 depthFlags;
    if (projectByCamera == 1) {
        Vector3 p {x, y, z};
        mFullMatrixStack[mFullMatrixTop].OffsetPoint(p);
        if (p.y <= 1.0f || p.y > mFarPlane) {
            return;
        }
        depthFlags = (uint32)(1.0f / p.y * 16777215.0f);
        float px   = p.x / p.y;
        float pz   = p.z / p.y;
        sx         = ((int32)((double)mViewportHalfW * (px + 1.0f)) + mViewportX + 0x80) >> 20;
        sy         = ((int32)((double)mViewportHalfH * (1.0f - pz)) + mViewportY + 0x80) >> 20;
    } else {
        depthFlags = 0;
        sx         = (int32)x;
        sy         = (int32)y;
    }

    switch (alignType) {
        case kAlignCenterTop:
            sx -= w / 2;
            break;
        case kAlignRightTop:
            sx -= w;
            break;
        case kAlignLeftMiddle:
            sy -= h / 2;
            break;
        case kAlignCenter:
            sx -= w / 2;
            sy -= h / 2;
            break;
        case kAlignRightMiddle:
            sx -= w;
            sy -= h / 2;
            break;
        case kAlignLeftBottom:
            sy -= h;
            break;
        case kAlignCenterBottom:
            sx -= w / 2;
            sy -= h;
            break;
        case kAlignRightBottom:
            sx -= w;
            sy -= h;
            break;
        default:
            break;
    }

    if (sx >= (mViewportX + 2 * mViewportHalfW) >> 20) {
        return;
    }
    if (sy >= (mViewportY + 2 * mViewportHalfH) >> 20) {
        return;
    }
    if (sx + w <= mViewportX >> 20 || sy + h <= mViewportY >> 20) {
        return;
    }
    DrawMask2(mSurface, sx, sy, mask, static_cast<int>(depthFlags));
    ++gMasksCount;
}

// 0x5B4C60 - блит маски материала: materialId -> mMaskId. Граница проверяется как
// > mMaterialsCount (не >=)
void Renderer::BlitMaterialMask(int32 projectByCamera, int32 alignType, float x, float y, float z, int32 materialId) {
    if (materialId < 0 || materialId > mMaterialsCount) {
        LogError("Sprite have illegal material.");
    }
    Material* mat = &mMaterials[materialId];
    if (mat->mFlags & MATERIAL_HAS_MASK) {
        BlitMask(projectByCamera, alignType, x, y, z, mat->mMaskId);
    }
}

// --- Виртуальные методы ---

// 0x5ED950 - отрисовать ovl-узел комнаты через оверлей текущего модуля: сузить активную
// палитровую маску модуля маской комнаты, затем реинициализировать кластер комнаты между
// OnRenderBegin/End.
void Renderer::RenderOvlNode(void* ovlNode) {
    if (!ovlNode || !mCurrentGameModule) {
        return;
    }
    if (mCollecting) {
        RenderList::Entry& entry = mRenderList.mEntries.emplace_back();
        entry.mKind              = RenderList::Kind::OvlNode;
        entry.mContext           = CurrentContext();
        entry.mOvlNode           = ovlNode;
        return;
    }
    OverlayModule* ovl = mCurrentGameModule->mOvlFile;
    if (!ovl) {
        return;
    }
    OvlRoom* room = static_cast<OvlRoom*>(ovlNode);
    ovl->ApplyPaletteMask(room->mPaletteMask);
    OnRenderBegin();
    room->mCluster->Reinit();
    OnRenderEnd();
}
// 0x5ED940 - заполняет mTextureFiles/mMaterials/mMasks, счётчики и mCurrentGameModule
// ресурсными массивами модуля
void Renderer::SetupFromGameModule(GameModule* module) {
    mTextureFiles      = module->mTextureFiles;
    mTextureFilesCount = module->mTextureFilesCount;
    mMaterials         = module->mMaterials;
    mMaterialsCount    = module->mMaterialCount;
    mMasks             = module->mMasks;
    mMasksCount        = module->mMaskCount;
    mCurrentGameModule = module;
}

void Renderer::OnRenderBegin() {
    // 0x5E2E30 - пусто; тело у GameRenderer
}

void Renderer::OnRenderEnd() {
    // 0x5E2E30 - пусто; тело у GameRenderer
}

// 0x5ED910
Renderer::Renderer(GfxSurface* surface)
    : RendererBase(surface) {}
