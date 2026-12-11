#include "Renderer.h"

#include "core/GameClock.h"
#include "core/Log.h"
#include "debug/LightCapture.h"
#include "game/blocks/BlockLamp.h"
#include "game/core/TheGame.h"
#include "game/ovl/Cluster.h"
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
// вершины стека проекций. Проекция строится покомпонентно: ось глубины - Y
// (строка 2 несёт w-проекцию с 1.0, Y уходит в Z). При mView.mNearPlane <= 0.0001 - identity
void Renderer::ApplyViewportAndProjection() {
    const ViewportOut out = BuildViewportOut();
    mViewportOutX         = out.mX;
    mViewportOutY         = out.mY;
    mViewportOutHalfW     = out.mHalfW;
    mViewportOutHalfH     = out.mHalfH;
    gScene3D.SetViewport(&out.mRect);
    gScene3D.SetProjection(BuildProjection(mCollector.GetProjMatrix(), mView.mNearPlane, mView.mFarPlane));
}

Renderer::ViewportOut Renderer::BuildViewportOut() const {
    const Rect wr = mSurface->GetWindowRect();
    ViewportOut out;
    out.mX              = (mCollector.GetViewportX() >> 20) + wr.left;
    out.mY              = (mCollector.GetViewportY() >> 20) + wr.top;
    out.mHalfW          = (mCollector.GetViewportHalfW() >> 20) + 1;
    out.mHalfH          = (mCollector.GetViewportHalfH() >> 20) + 1;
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
    } else if (mView.IsOrtho()) {
        // Глубина линейна от ближней до дальней плоскости, w = 1
        double range = farPlane - nearPlane;
        proj._11     = 1.0f / mView.mOrthoHalfWidth;
        proj._22     = 1.0f / mView.mOrthoHalfHeight;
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
// (обратную view, полные матрицы уровня 1 и их инверсии), кэширует
// вьюпорт. В VIEW уходит view * RotationX(-pi/2) * Scale(1, 1, -1), мир - верх сброшенного
// стека.
void Renderer::SetCameraTransform(Matrix* view, Matrix* proj) {
    SetCameraStacks(*view, *proj);
    ApplyCameraToScene();
}

void Renderer::SetCameraStacks(const Matrix& view, const Matrix& proj) {
    mView.mViewMatrix    = view;
    mView.mCameraToWorld = view.Inverse();
    mView.mProjection    = proj;
    mView.mDetailFactor  = std::clamp(mView.mDetailPercent * 0.01, 0.0, 1.0);
    mCollector.SetCamera(view, proj);
}

void Renderer::ApplyCameraToScene() {
    ApplyViewportAndProjection();
    gScene3D.SetView(SceneView(mView.mViewMatrix));
    gScene3D.SetWorld(mCollector.GetWorldMatrix());
}

// 0x5AE510 - сбор список только копит: мировую матрицу в сцену ставит рисование
bool Renderer::SetupWorldTransform(Matrix* localMat, bool relative) {
    if (!mCollector.PushWorld(*localMat, relative)) {
        return false;
    }
    if (!mCollector.IsCollecting()) {
        gScene3D.SetWorld(mCollector.GetWorldMatrix());
    }
    return true;
}

// 0x5AE830
void Renderer::ResetWorldTransform() {
    if (mCollector.PopWorld() && !mCollector.IsCollecting()) {
        gScene3D.SetWorld(mCollector.GetWorldMatrix());
    }
}

// 0x5AE4E0 - позиция камеры в мировых координатах (pos обратной view-матрицы)
Vector3* Renderer::GetWorldCameraPos() {
    return &mView.mCameraToWorld.pos;
}

float Renderer::GetLodDepth(const Vector3& local) {
    const Vector3 world           = mCollector.GetWorldMatrix().TransformPoint(local);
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
    const Matrix& wm = mCollector.GetWorldMatrix();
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
        gLightCapture.Record(light, source, p, d, outcome, static_cast<uint8>(RenderPass::Main));
    }
    return deferredId;
}

void Renderer::CollectLight(LightData* light, const BoundSphere* subtree, const BlockLamp* source) {
    const Matrix& wm = mCollector.GetWorldMatrix();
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
            gLightCapture.Record(*global.mData, global.mSource, global.mPosition, global.mDirection, outcome, static_cast<uint8>(RenderPass::Main));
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
    if (mCollector.IsCollecting()) {
        RenderList::Entry& entry = mCollector.AddEntry(RenderList::Kind::LightPush, CurrentContext());
        entry.mLight             = light;
        entry.mSubtree           = subtree;
        entry.mSource            = source;
        return;
    }
    rhi::LightCounters& stats = rhi::gFrameCounters.mLights;
    const bool mainView       = gFrameRenderer.InPrimaryView();
    const bool deferred       = gFrameRenderer.IsDeferredLighting() && mainView;

    const Matrix& wm = mCollector.GetWorldMatrix();
    const Vector3 p  = wm.TransformPoint(light->mPosition);
    const Vector3 d  = wm.TransformDir(light->mDirection);
    if (source && gEnvProbeLights.IsCollecting() && mView.mPass == RenderPass::EnvFace) {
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
        captured              = gLightCapture.Record(*light, source, p, d, outcome, static_cast<uint8>(mView.mPass));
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
        gLightCapture.Record(light, &lamp, p, d, outcome, static_cast<uint8>(RenderPass::Main));
    }
}

// 0x5ADBB0 - снимает верхнюю запись стека света; узел менеджера света снимается, только если
// он был добавлен этой записью
void Renderer::PopLight() {
    if (mCollector.IsCollecting()) {
        mCollector.AddEntry(RenderList::Kind::LightPop, CurrentContext());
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
    mCollector.ResetBlockVisits();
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
// mView.mNearPlane, mFogColorIndex) и при kRenderFog задаёт цвет (палитра mColors[colorIdx] в
// ARGB) и сырые границы. Включение тумана задаёт описание материала по kRenderFog
void Renderer::SetFog(double fogStart, double fogEnd, int colorIdx) {
    mFogColorIndex = colorIdx;
    mFogStart      = fogStart;
    mFogEnd        = fogEnd;
    mFogEndNorm    = (float)(fogEnd / mView.mNearPlane);
    mFogStartNorm  = (float)(fogStart / mView.mNearPlane);
    // Сбор списка только запоминает туман: в сцену его ставит контекст при рисовании
    if (mCollector.IsCollecting() || !(GetRegionFlags() & kRenderFog)) {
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
    if (mCollector.IsCollecting()) {
        return;
    }
    uint32 amb = (uint32)(uint8)(int)(r * 255.0) | 0xFFFFFF00u;
    amb        = (amb << 8) | (uint32)(int)(g * 255.0);
    amb        = (amb << 8) | (uint32)(int)(bb * 255.0);
    gScene3D.SetAmbient(amb);
}

// 0x5B56A0 - сбор окно только копит: мировую матрицу в сцену ставит рисование
int Renderer::PushPortalWindow(Vector3* corners, int mirrorFlag) {
    const int pushed = mCollector.PushPortalWindow(corners, mirrorFlag);
    if (pushed && !mCollector.IsCollecting()) {
        gScene3D.SetWorld(mCollector.GetWorldMatrix());
    }
    return pushed;
}

// 0x5B60B0
void Renderer::PopPortalWindow() {
    if (mCollector.PopPortalWindow() && !mCollector.IsCollecting()) {
        gScene3D.SetWorld(mCollector.GetWorldMatrix());
    }
}

// 0x5B4970. kClipNear клипается безусловно, остальные плоскости - по биту маски, перечитываемой
// перед каждой плоскостью. Проекция в double с усечением; ось глубины - Y.
void Renderer::DrawLine3D(Vector3 from, Vector3 to, int32 color) {
    const Matrix& full = mCollector.GetFullMatrix();
    full.OffsetPoint(from);
    full.OffsetPoint(to);
    PolyClipper& clip            = mLineClipper;
    clip.mVertices[0]            = from;
    clip.mVertices[1]            = to;
    clip.mIndices[0][0]          = 0;
    clip.mIndices[0][1]          = 1;
    clip.mVertexCount            = 2;
    int32 count                  = clip.ClipPolyByFrustumPlane(2, clip.mIndices[1], clip.mIndices[0], kClipNear);
    int32 cur                    = 1;
    static const int32 kPlanes[] = {kClipTop, kClipRight, kClipBottom, kClipLeft};
    for (int32 plane : kPlanes) {
        count = clip.ClipPolyByFrustumPlane(count, clip.mIndices[cur ^ 1], clip.mIndices[cur], plane);
        cur ^= 1;
    }
    if (!count) {
        return;
    }

    const double width  = mSurface->mWidth;
    const double height = mSurface->mHeight;
    for (int32 i = 0; i < count; ++i) {
        const Vector3& v      = clip.mVertices[clip.mIndices[cur][i]];
        const double invDepth = 1.0 / v.y;
        mScreenPoints[i].mX   = static_cast<int32>((invDepth * v.x + 1.0f) * width * 0.5f);
        mScreenPoints[i].mY   = static_cast<int32>((1.0f - invDepth * v.z) * height * 0.5f);
    }
    for (int32 i = 1; i < count; ++i) {
        DrawLine(mSurface, mScreenPoints[i - 1].mX, mScreenPoints[i - 1].mY, mScreenPoints[i].mX, mScreenPoints[i].mY, SurfaceColor::Index(static_cast<uint8>(color)));
    }
}

// 0x5B4CD0 - блит маски по id блиттером DrawMask2. projectByCamera == 1 - точка проецируется
// полной матрицей (глубина - ось Y, отсев ближе 1.0 и дальше mView.mFarPlane; flags блиттера =
// (int)(1/depth * 0xFFFFFF)), иначе x/y - готовые экранные координаты (flags = 0). alignType
// kAlign* - привязка относительно ширины и высоты маски; вне вьюпорта не рисуется
void Renderer::BlitMask(int32 projectByCamera, int32 alignType, float x, float y, float z, int32 maskId) {
    // Блит идёт в 2D кадра, мимо цели вида: виды вне кадра его не рисуют
    if (!mSurface || mView.IsSideEffectFree()) {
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
        mCollector.GetFullMatrix().OffsetPoint(p);
        if (p.y <= 1.0f || p.y > mView.mFarPlane) {
            return;
        }
        depthFlags = (uint32)(1.0f / p.y * 16777215.0f);
        float px   = p.x / p.y;
        float pz   = p.z / p.y;
        sx         = ((int32)((double)mCollector.GetViewportHalfW() * (px + 1.0f)) + mCollector.GetViewportX() + 0x80) >> 20;
        sy         = ((int32)((double)mCollector.GetViewportHalfH() * (1.0f - pz)) + mCollector.GetViewportY() + 0x80) >> 20;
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

    const int32 viewportX     = mCollector.GetViewportX();
    const int32 viewportY     = mCollector.GetViewportY();
    const int32 viewportHalfW = mCollector.GetViewportHalfW();
    const int32 viewportHalfH = mCollector.GetViewportHalfH();
    if (sx >= (viewportX + 2 * viewportHalfW) >> 20) {
        return;
    }
    if (sy >= (viewportY + 2 * viewportHalfH) >> 20) {
        return;
    }
    if (sx + w <= viewportX >> 20 || sy + h <= viewportY >> 20) {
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

// 0x5ED910
Renderer::Renderer(GfxSurface* surface)
    : RendererBase(surface) {
    mCollector.SetBaseViewport(surface->mWidth, surface->mHeight);
}
