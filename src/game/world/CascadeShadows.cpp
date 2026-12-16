#include "game/world/CascadeShadows.h"

#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockLamp.h"
#include "game/core/SceneElement.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/world/PlayerVehicleFocus.h"
#include "game/world/RoomRenderParams.h"
#include "game/world/SceneView.h"
#include "graphics/Renderer.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/rhi/ColorSpace.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/Angles.h"
#include "math/EngineAxes.h"
#include "platform/Platform.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

CascadeShadows gCascadeShadows;

namespace {

// Дальше этого шага кадра смена источника не торопится (пауза, загрузка), с
constexpr float kMaxFadeStep = 0.1f;
// Другой источник забирает каскады, когда его сила тени больше силы текущего в столько раз
constexpr float kSwitchRatio = 1.5f;
// Радиус сферы каскада округляется вверх до этого шага, м: от поворота камеры он
// не зависит и меняется только со сменой угла обзора или границ
constexpr float kRadiusStep = 0.5f;
// Ближняя плоскость орто-вида, м; за ней до рамки - досягаемость отбрасывающих
constexpr float kOrthoNear = 1.0f;
// Запас рамки за сферой в текселях сверх радиуса PCF
constexpr float kFrameMarginTexels = 2.0f;
// Дальность по туману округляется вниз до этого шага, м: смена погоды не двигает
// границы каскадов каждый кадр
constexpr float kFogDistanceStep = 10.0f;
// Дальность каскадов не меньше, м
constexpr float kMinDistance = 20.0f;
// Наименьшая ширина каскада по глубине вида, м
constexpr float kMinSliceDepth = 0.5f;
// Каскад, чья сфера ушла от сферы его карты дальше этой доли радиуса, рисуется вне очереди
constexpr float kRedrawShift = 0.1f;
// Направление света карты другое: разница единичных векторов больше этой
constexpr float kDirectionEpsilon = 1.0e-5f;
// Ось света ближе к вертикали - "вверх" рамки берётся вдоль мира вперёд
constexpr float kVerticalLimit = 0.99f;
// Переход центра каскадов между машиной игрока и камерой, с
constexpr float kCenterBlendTime = 0.3f;
// Центр возвращается с камеры на машину, когда камера ближе предела на столько, м:
// камера у самого предела не гоняет центр туда и обратно
constexpr float kPlayerRangeHysteresis = 5.0f;
// Скачок камеры за кадр дальше этого, м - смена вида (телевизионная камера повтора,
// свободная камера): центр ставится сразу, без перехода
constexpr float kCameraCutDistance = 25.0f;
// Сила тени солнца, от которой пятна-тени начинают уступать каскадам, и сила, при
// которой они уступили целиком (пасмурно - около 0.02, ясно - около 1)
constexpr float kBlobWeightLow  = 0.3f;
constexpr float kBlobWeightHigh = 0.7f;

float SmoothStep(float edge0, float edge1, float x) {
    const float t = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// Яркость источника в гамме: цвет записи линейный
float Brightness(const rhi::DeferredLightConstants& light) {
    const float r = rhi::LinearToSrgb(std::max(light.color[0], 0.0f));
    const float g = rhi::LinearToSrgb(std::max(light.color[1], 0.0f));
    const float b = rhi::LinearToSrgb(std::max(light.color[2], 0.0f));
    return 0.3f * r + 0.59f * g + 0.11f * b;
}

// Лампа луны в данных (COMMON.B3D) - moon_lamp, солнца - sun_lamp
bool IsMoonLamp(const BlockLamp* lamp) {
    return lamp && lamp->mName && std::strstr(lamp->mName, "moon") != nullptr;
}

// Ближний каскад - каждый кадр, второй - через кадр, третий и четвёртый - в
// остальные кадры (при четырёх - по очереди)
bool IsDue(uint32 index, uint32 count, uint32 frame) {
    if (index == 0) {
        return true;
    }
    if (index == 1) {
        return frame % 2 == 0;
    }
    if (count <= 3) {
        return frame % 2 == 1;
    }
    return frame % 4 == (index == 2 ? 1u : 3u);
}

// Направление с азимутом и высотой, округлёнными до шага step (рад): день идёт
// непрерывно, и без шага карта каждый кадр смещалась бы на доли текселя
Vector3 Quantize(const Vector3& dir, float step) {
    if (step <= 0.0f) {
        return dir;
    }
    const double s       = step;
    const double height  = std::round(std::asin(std::clamp(static_cast<double>(dir.Dot(gWorldUp)), -1.0, 1.0)) / s) * s;
    const double azimuth = std::round(std::atan2(static_cast<double>(dir.Dot(gWorldFront)), static_cast<double>(dir.Dot(gWorldRight))) / s) * s;
    const double flat    = std::cos(height);
    return gWorldRight * static_cast<float>(flat * std::cos(azimuth)) + gWorldFront * static_cast<float>(flat * std::sin(azimuth)) + gWorldUp * static_cast<float>(std::sin(height));
}

// Оси орто-вида: front - направление света
Matrix LightBasis(const Vector3& dir) {
    const Vector3& reference = std::fabs(dir.Dot(gWorldUp)) > kVerticalLimit ? gWorldFront : gWorldUp;
    const Vector3 up         = (reference - dir * reference.Dot(dir)).Normalized();
    return Matrix(dir.Cross(up), dir, up, Vector3 {});
}

// Камера главного вида из матрицы вида D3D (строки, точка слева, поворот без
// масштаба): позиция и направление взгляда (ось глубины вида)
void ViewCamera(const RenderMatrix& m, Vector3& position, Vector3& forward) {
    forward  = Vector3 {m._13, m._23, m._33}.Normalized();
    position = Vector3 {-(m._41 * m._11 + m._42 * m._12 + m._43 * m._13), -(m._41 * m._21 + m._42 * m._22 + m._43 * m._23), -(m._41 * m._31 + m._42 * m._32 + m._43 * m._33)};
}

} // namespace

void CascadeShadows::OfferLight(const BlockLamp* lamp, int32 index) {
    const uint32 serial = gDeferredRenderer.GetViewSerial();
    if (serial != mOfferSerial) {
        mOffers.clear();
        mOfferSerial = serial;
    }
    if (index >= 0) {
        mOffers.push_back({lamp, index});
    }
}

void CascadeShadows::Invalidate() {
    for (ShadowCascade& cascade : mCascades) {
        cascade.mValid = false;
    }
}

// Центр на машине игрока, пока камера не дальше mCascadePlayerRange, иначе - на
// камере. Смена точки - плавным смещением центра за kCenterBlendTime: каждый
// каскад сравнивает точку со своей сферой, сдвинутые каскады перерисовываются вне
// очереди, поэтому переход идёт без мигания; при скачке камеры - сразу
Vector3 CascadeShadows::UpdateCenter(const Vector3& eye, float step) {
    Vehicle* const vehicle = FocusedPlayerVehicle();
    Vector3 player {};
    mPlayerDistance = -1.0f;
    if (vehicle) {
        player          = VehicleBoxCenter(vehicle);
        mPlayerDistance = static_cast<float>((player - eye).Length());
    }
    const float range    = gShadowSettings.cascadePlayerRange - (mCenterOnPlayer ? 0.0f : kPlayerRangeHysteresis);
    const bool onPlayer  = vehicle && mPlayerDistance <= range;
    const Vector3 target = onPlayer ? player : eye;
    if (!mHasCenter || (eye - mLastEye).Length() > kCameraCutDistance) {
        mCenterBlend = 1.0f;
    } else if (onPlayer != mCenterOnPlayer) {
        mCenterFrom  = mCenter;
        mCenterBlend = 0.0f;
    }
    mHasCenter      = true;
    mCenterOnPlayer = onPlayer;
    mLastEye        = eye;
    mCenterSource   = onPlayer ? CenterSource::Player : CenterSource::Camera;
    mCenterBlend    = std::min(mCenterBlend + step / kCenterBlendTime, 1.0f);
    mCenter         = mCenterBlend >= 1.0f ? target : mCenterFrom + (target - mCenterFrom) * SmoothStep(0.0f, 1.0f, mCenterBlend);
    return mCenter;
}

// Рамка вокруг сферы: радиус округлён вверх до kRadiusStep, центр привязан к
// сетке текселя в осях света
ShadowCascade CascadeShadows::FitSphere(const Vector3& center, double radius, const Matrix& basis, float margin) const {
    const double size = static_cast<double>(std::max(gShadowMaps.GetCascadeSize(), 1u));
    radius            = std::ceil(radius / kRadiusStep) * kRadiusStep;
    const double half = radius * size / std::max(size - 2.0 * margin, 1.0);
    const double step = 2.0 * half / size;
    const double cx   = center.x;
    const double cy   = center.y;
    const double cz   = center.z;
    const auto onAxis = [&](const Vector3& axis) { return cx * axis.x + cy * axis.y + cz * axis.z; };
    const double x    = std::floor(onAxis(basis.right) / step + 0.5) * step;
    const double y    = std::floor(onAxis(basis.up) / step + 0.5) * step;
    const double z    = onAxis(basis.front);
    const double back = radius + gShadowSettings.Active().cascadeCasterReach + kOrthoNear;

    ShadowCascade fit;
    fit.mCamera         = basis;
    fit.mCamera.pos     = Vector3 {static_cast<float>(basis.right.x * x + basis.up.x * y + basis.front.x * (z - back)), static_cast<float>(basis.right.y * x + basis.up.y * y + basis.front.y * (z - back)), static_cast<float>(basis.right.z * x + basis.up.z * y + basis.front.z * (z - back))};
    fit.mHalfSize       = static_cast<float>(half);
    fit.mNear           = kOrthoNear;
    fit.mFar            = static_cast<float>(back + radius);
    fit.mCenter         = fit.mCamera.pos + basis.front * static_cast<float>(back);
    fit.mRadius         = static_cast<float>(radius);
    fit.mMap.mCenter[0] = cx;
    fit.mMap.mCenter[1] = cy;
    fit.mMap.mCenter[2] = cz;
    fit.mMap.mTexel     = static_cast<float>(step);
    return fit;
}

// Сфера вокруг среза [start, end] пирамиды главной камеры: радиус зависит только
// от границ и угла обзора, центр - на оси взгляда
ShadowCascade CascadeShadows::FitSlice(float start, float end, const Matrix& basis, float tanSq, const Vector3& eye, const Vector3& forward, float margin) const {
    double along        = 0.5 * (static_cast<double>(start) + end) * (1.0 + tanSq);
    along               = std::min(along, static_cast<double>(end));
    const double radius = std::sqrt((end - along) * (end - along) + static_cast<double>(end) * end * tanSq);
    ShadowCascade fit   = FitSphere(eye + forward * static_cast<float>(along), radius, basis, margin);
    fit.mStart          = start;
    fit.mMap.mSplit     = end;
    return fit;
}

void CascadeShadows::CollectCascade(SceneElement* game, uint32 index, const ShadowCascade& fit) {
    const RenderView& main                     = game->mView;
    const Matrix& mainProj                     = main.mProjection;
    CascadeView& view                          = mViews[index];
    view.mFit                                  = fit;
    view.mLodEye                               = main.GetWorldCameraPos();
    view.mCapture                              = {};
    view.mDesc                                 = {};
    SceneViewDesc& desc                        = view.mDesc;
    desc.mModules                              = game->mGameModules;
    desc.mCollected                            = &view.mCollected;
    desc.mParams                               = game->mIniParams;
    desc.mPass                                 = RenderPass::Shadow;
    desc.mFlags                                = BlockBase::kDrawSkipShapes | BlockBase::kDrawSkipSound | BlockBase::kDrawDepthOnly;
    desc.mCamera                               = fit.mCamera;
    desc.mOrthoHalfWidth                       = fit.mHalfSize;
    desc.mOrthoHalfHeight                      = fit.mHalfSize;
    desc.mNearPlane                            = fit.mNear;
    desc.mFarPlane                             = fit.mFar;
    desc.mLodEye                               = &view.mLodEye;
    desc.mLodProjScale                         = std::max(mainProj.right.x, mainProj.front.y);
    desc.mTimePassed                           = main.mTimePassed;
    desc.mCapture                              = &view.mCapture;
    view.mCollected.EditView().mTerrainSkipped = !gShadowSettings.terrainShadows;
    view.mCollected.EditView().SetTarget(game->pGraphicsData);
    CollectSceneView(desc);
}

void CascadeShadows::DrawCascade(uint32 index) {
    const ShadowSettings& s         = gShadowSettings;
    const uint32 size               = gShadowMaps.GetCascadeSize();
    const CascadeView& view         = mViews[index];
    const ShadowCascade& fit        = view.mFit;
    const SceneViewCapture& capture = view.mCapture;

    OffscreenView offscreen;
    offscreen.mTarget   = gShadowMaps.GetCascadeTarget(index);
    offscreen.mWidth    = size;
    offscreen.mHeight   = size;
    offscreen.mClear    = OffscreenView::Clear::Region;
    const uint32 draws0 = rhi::gFrameCounters.mDraws3D;
    gFrameRenderer.BeginOffscreenView(offscreen);
    // Отбрасывающие между ближней плоскостью и рамкой и пересекающие ближнюю плоскость - с зажатой глубиной
    gScene3D.SetShadowRaster(s.cascadeDepthBias, s.cascadeSlopeBias, false, s.twoSided);
    DrawSceneView(view.mDesc, &gRenderer);
    gScene3D.ResetShadowRaster();
    gFrameRenderer.EndOffscreenView();

    ShadowCascade& cascade        = mCascades[index];
    cascade                       = fit;
    cascade.mDraws                = rhi::gFrameCounters.mDraws3D - draws0;
    cascade.mRooms                = capture.mRooms;
    cascade.mRoomsTotal           = capture.mRoomsTotal;
    rhi::ShadowCounters& counters = rhi::gFrameCounters.mShadows;
    ++counters.mCascadeViews;
    counters.mCascadeDraws += cascade.mDraws;

    const uint32 frameWidth  = gFrameRenderer.GetWidth();
    const uint32 frameHeight = gFrameRenderer.GetHeight();
    const Rect viewport      = capture.mViewportSet ? capture.mViewport : Rect {0, 0, static_cast<int32>(frameWidth), static_cast<int32>(frameHeight)};
    const Rect layer         = {0, 0, static_cast<int32>(size), static_cast<int32>(size)};
    ShadowMaps::WorldToTarget(capture.mView, capture.mProjection, viewport, frameWidth, frameHeight, layer, size, cascade.mMap.mWorldToLayer);
    cascade.mValid      = frameWidth != 0 && frameHeight != 0;
    cascade.mGeneration = gShadowMaps.GetCascadeGeneration();
    cascade.mAge        = 0;
    cascade.mDrawn      = true;
}

void CascadeShadows::Prepare(SceneElement* game) {
    mDrawPending               = false;
    const ShadowSettings& s    = gShadowSettings;
    const ShadowPreset& preset = s.Active();
    // Переход идёт по времени кадра игры; кадр без расчёта завершает его сразу
    const float step = game ? std::min(static_cast<float>(game->mView.mGlobalRate), kMaxFadeStep) : 0.0f;
    ++mFrame;
    for (ShadowCascade& cascade : mCascades) {
        cascade.mDrawn = false;
        cascade.mDraws = 0;
        cascade.mRooms = 0;
        if (cascade.mValid) {
            ++cascade.mAge;
        }
    }
    mBlobWeight        = 0.0f;
    const bool usable  = game && game->mIniParams && game->mGameModules && gFrameRenderer.WillLightScene();
    const bool enabled = usable && gShadowUserSettings.enabled && preset.cascadeCount > 0;

    // Кандидаты: направленные записи списка этого вида, лампа - один раз
    mCandidates.clear();
    if (enabled && mOfferSerial == gDeferredRenderer.GetViewSerial()) {
        const float low  = sinf(s.horizonFadeLow * kDegToRad);
        const float high = sinf(s.horizonFadeHigh * kDegToRad);
        for (const Offer& offer : mOffers) {
            if (static_cast<size_t>(offer.mIndex) >= gDeferredRenderer.GetLightCount()) {
                continue;
            }
            const auto known = std::find_if(mCandidates.begin(), mCandidates.end(), [&](const Candidate& c) { return c.mLamp == offer.mLamp; });
            if (known != mCandidates.end()) {
                continue;
            }
            const rhi::DeferredLightConstants& light = gDeferredRenderer.GetLight(static_cast<uint32>(offer.mIndex));
            const Vector3 direction {light.direction[0], light.direction[1], light.direction[2]};
            if (static_cast<uint32>(light.color[3]) != rhi::kDeferredLightDirectional || direction.LengthSq() < 0.000001) {
                continue;
            }
            Candidate candidate;
            candidate.mLamp       = offer.mLamp;
            candidate.mIndex      = offer.mIndex;
            candidate.mMoon       = IsMoonLamp(offer.mLamp);
            candidate.mDirection  = direction.Normalized();
            candidate.mBrightness = Brightness(light);
            candidate.mElevation  = -candidate.mDirection.Dot(gWorldUp);
            candidate.mStrength   = SmoothStep(s.sunMinBrightness, s.sunFullBrightness, candidate.mBrightness) * SmoothStep(low, high, candidate.mElevation);
            if (!candidate.mMoon || s.moonShadows) {
                mCandidates.push_back(candidate);
            }
        }
    }

    // Источник: сильнейший; текущий уступает, когда другой сильнее в kSwitchRatio
    // раз. Смена - через гашение тени текущего
    const auto find = [this](const BlockLamp* lamp) -> const Candidate* {
        for (const Candidate& candidate : mCandidates) {
            if (candidate.mLamp == lamp) {
                return &candidate;
            }
        }
        return nullptr;
    };
    const Candidate* current = mHasSource ? find(mLamp) : nullptr;
    const Candidate* best    = nullptr;
    for (const Candidate& candidate : mCandidates) {
        if (!best || candidate.mStrength > best->mStrength) {
            best = &candidate;
        }
    }
    const Candidate* desired = current;
    if (best && best != current && best->mStrength > 0.0f && (!current || best->mStrength > kSwitchRatio * current->mStrength)) {
        desired = best;
    }
    const float fade = s.cascadeFadeTime > 0.0f && step > 0.0f ? step / s.cascadeFadeTime : 1.0f;
    if (desired && desired == current) {
        mFade = std::min(mFade + fade, 1.0f);
    } else if (current && mFade > 0.0f) {
        mFade = std::max(mFade - fade, 0.0f);
    } else {
        mLamp      = desired ? desired->mLamp : nullptr;
        mHasSource = desired != nullptr;
        mFade      = 0.0f;
        current    = desired;
        Invalidate();
        if (desired) {
            std::snprintf(mSourceName, sizeof(mSourceName), "%s", desired->mLamp && desired->mLamp->mName ? desired->mLamp->mName : "направленный");
        } else {
            mSourceName[0] = '\0';
        }
    }
    mStrength = current ? current->mStrength * mFade : 0.0f;
    mCount    = 0;
    if (current) {
        mMoon             = current->mMoon;
        mBrightness       = current->mBrightness;
        mElevation        = asinf(std::clamp(current->mElevation, -1.0f, 1.0f)) * kRadToDeg;
        const Vector3 sun = -current->mDirection;
        mAzimuth          = atan2f(sun.Dot(gWorldRight), sun.Dot(gWorldFront)) * kRadToDeg;
        mAzimuth          = mAzimuth < 0.0f ? mAzimuth + 360.0f : mAzimuth;
    }
    if (!current || mStrength <= 0.0f || !enabled) {
        if (!mFrozen) {
            Invalidate();
        }
        mHasCenter    = false;
        mCenterSource = CenterSource::None;
        return;
    }
    const scene3d::ViewBase& base = gScene3D.GetViewBase();
    const RenderMatrix& proj      = base.mProjection;
    if (!base.mValid || proj._34 == 0.0f || proj._11 == 0.0f || proj._22 == 0.0f || proj._33 == 0.0f || proj._33 == 1.0f) {
        return;
    }
    const uint32 count = std::min(preset.cascadeCount, kMaxCascades);
    if (!gShadowMaps.PrepareCascades(count, preset.cascadeSize) || !game->pGraphicsData) {
        return;
    }

    // Границы каскадов (по глубине вида или радиусы сфер): дальность режется туманом
    // и дальней плоскостью; ручные границы идут первыми, остальные делят дальность
    // за последней ручной смесью логарифмического и равномерного разбиения
    Vector3 eye;
    Vector3 forward;
    ViewCamera(base.mView, eye, forward);
    const float tanX      = (1.0f + std::fabs(proj._31)) / std::fabs(proj._11);
    const float tanY      = (1.0f + std::fabs(proj._32)) / std::fabs(proj._22);
    const float nearPlane = std::max(-proj._43 / proj._33, 0.01f);
    const float farPlane  = proj._43 / (1.0f - proj._33);
    float distance        = preset.cascadeDistance;
    if (s.cascadeFogLimit) {
        distance = std::min({distance, static_cast<float>(game->mIniParams->mFogFar), farPlane});
        distance = std::floor(distance / kFogDistanceStep) * kFogDistanceStep;
    }
    distance            = std::max(distance, std::max(kMinDistance, nearPlane + kMinSliceDepth * static_cast<float>(count)));
    mDistance           = distance;
    const uint32 manual = preset.cascadeManualSplits ? std::min(preset.cascadeSplitCount, count - 1) : 0;
    float splits[kMaxCascades] {};
    float previous = nearPlane;
    float logBase  = nearPlane;
    for (uint32 i = 0; i < count; ++i) {
        float split = distance;
        if (i + 1 < count) {
            if (i < manual) {
                split = preset.cascadeSplits[i];
            } else {
                const float share = static_cast<float>(i + 1 - manual) / static_cast<float>(count - manual);
                split             = preset.cascadeLambda * logBase * powf(distance / logBase, share) + (1.0f - preset.cascadeLambda) * (logBase + (distance - logBase) * share);
            }
            split = std::clamp(split, previous + kMinSliceDepth, distance - kMinSliceDepth * static_cast<float>(count - 1 - i));
        }
        splits[i] = split;
        previous  = split;
        if (i + 1 == manual) {
            logBase = split;
        }
    }

    // Сферы вокруг машины игрока или камеры: каскад i - сфера радиусом своей границы;
    // карты прежнего способа выбора недействительны
    const bool spheres = s.cascadeCenter == ShadowSettings::CascadeCenter::Player;
    Vector3 center {};
    if (spheres) {
        center = UpdateCenter(eye, step);
    } else {
        mHasCenter      = false;
        mCenterSource   = CenterSource::CameraSlices;
        mCenterBlend    = 1.0f;
        mPlayerDistance = -1.0f;
    }
    if (spheres != mSpheres && !mFrozen) {
        Invalidate();
        mSpheres = spheres;
    }

    const Vector3 light       = Quantize(current->mDirection, s.cascadeAngleStep * kDegToRad);
    const Matrix basis        = LightBasis(light);
    const ShadowFilter filter = current->mMoon ? preset.moonFilter : preset.cascadeFilter;
    const float radius        = current->mMoon ? preset.moonPcfRadius : preset.cascadePcfRadius;
    const float margin        = ShadowSettings::FilterReach(filter, radius) + kFrameMarginTexels;
    const uint64 start        = platform::PerfCounter();
    // Каскады кадра сначала собираются все, затем рисуются по порядку
    for (uint32 i = 0; i < count; ++i) {
        mDue[i] = false;
        ShadowCascade fit;
        if (spheres) {
            fit             = FitSphere(center, splits[i], basis, margin);
            fit.mStart      = i == 0 ? 0.0f : splits[i - 1];
            fit.mMap.mSplit = splits[i];
        } else {
            fit = FitSlice(i == 0 ? nearPlane : splits[i - 1], splits[i], basis, tanX * tanX + tanY * tanY, eye, forward, margin);
        }
        const ShadowCascade& map = mCascades[i];
        bool redraw              = !map.mValid || map.mGeneration != gShadowMaps.GetCascadeGeneration() || !preset.cascadeStagger || IsDue(i, count, mFrame);
        redraw                   = redraw || std::fabs(fit.mRadius - map.mRadius) > 0.001f || std::fabs(fit.mMap.mSplit - map.mMap.mSplit) > 0.001f;
        redraw                   = redraw || (fit.mCenter - map.mCenter).Length() > kRedrawShift * fit.mRadius;
        // Шаг квантованного направления света - все каскады в этом же кадре: при
        // разнесённой перерисовке на стыках каскадов несколько кадров видна ступенька.
        // Без квантования направление ползёт непрерывно, и разница кадров незаметна
        redraw = redraw || (s.cascadeAngleStep > 0.0f && (fit.mCamera.front - map.mCamera.front).LengthSq() > kDirectionEpsilon * kDirectionEpsilon);
        if (redraw && !mFrozen) {
            CollectCascade(game, i, fit);
            mDue[i] = true;
        }
    }
    mDrawCount     = count;
    mDrawNearPlane = nearPlane;
    mDrawFilter    = filter;
    mDrawPcfRadius = radius;
    mPrepareTicks  = platform::PerfCounter() - start;
    mDrawPending   = true;
}

void CascadeShadows::Draw() {
    if (!mDrawPending) {
        return;
    }
    mDrawPending               = false;
    const ShadowSettings& s    = gShadowSettings;
    const ShadowPreset& preset = s.Active();
    const uint32 count         = mDrawCount;
    const uint64 start         = platform::PerfCounter();
    bool drawn                 = false;
    for (uint32 i = 0; i < count; ++i) {
        if (mDue[i]) {
            DrawCascade(i);
            drawn = true;
        }
    }
    if (drawn) {
        rhi::ShadowCounters& counters = rhi::gFrameCounters.mShadows;
        counters.mCascadeTicks += mPrepareTicks + platform::PerfCounter() - start;
        ++counters.mFrames;
    }

    CascadeFrame frame;
    for (uint32 i = 0; i < count; ++i) {
        const ShadowCascade& map = mCascades[i];
        if (!map.mValid || map.mGeneration != gShadowMaps.GetCascadeGeneration()) {
            break;
        }
        frame.mViews[frame.mCount++] = map.mMap;
    }
    if (frame.mCount == 0) {
        return;
    }
    frame.mBlend       = preset.cascadeBlend;
    frame.mSpheres     = mSpheres;
    frame.mStart       = mSpheres ? 0.0f : mDrawNearPlane;
    frame.mFilter      = mDrawFilter;
    frame.mPcfRadius   = mDrawPcfRadius;
    frame.mDebugColors = mDebugColors;
    gShadowMaps.SetCascades(frame);
    mCount = frame.mCount;
    // Луна гасит слабый свет: её тень пятна не заменяет
    mBlobWeight = mMoon ? 0.0f : SmoothStep(kBlobWeightLow, kBlobWeightHigh, mStrength);
    // Лампа, подключённая ссылками дважды, даёт две записи: тень у обеих
    for (const Offer& offer : mOffers) {
        if (offer.mLamp == mLamp && static_cast<size_t>(offer.mIndex) < gDeferredRenderer.GetLightCount()) {
            gDeferredRenderer.SetLightShadow(offer.mIndex, static_cast<int32>(rhi::kShadowCascadeView), mStrength, s.cascadeNormalBias, 0.0f);
        }
    }
}

float CascadeShadows::BlobAlpha(BlobKind kind) const {
    if (!gFrameRenderer.InGBufferPhase()) {
        return 1.0f;
    }
    const ShadowSettings& s = gShadowSettings;
    switch (s.blobShadows) {
        case ShadowSettings::BlobShadows::On:
            return 1.0f;
        case ShadowSettings::BlobShadows::Off:
            return 0.0f;
        case ShadowSettings::BlobShadows::Auto:
            break;
    }
    if (kind == BlobKind::Tree) {
        return 1.0f - mBlobWeight;
    }
    return 1.0f + (s.blobVehicleAlpha - 1.0f) * mBlobWeight;
}

void CascadeShadows::Shutdown() {
    mOffers.clear();
    mCandidates.clear();
    Invalidate();
    mLamp          = nullptr;
    mHasSource     = false;
    mFade          = 0.0f;
    mBlobWeight    = 0.0f;
    mSourceName[0] = '\0';
    mCount         = 0;
    mHasCenter     = false;
    mCenterSource  = CenterSource::None;
    mDrawPending   = false;
}
