#include "game/world/ShadowViews.h"

#include "debug/LightCapture.h"
#include "game/blocks/BlockBase.h"
#include "game/blocks/BlockLamp.h"
#include "game/core/SceneElement.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/world/SceneView.h"
#include "graphics/Renderer.h"
#include "graphics/frame/BeamAxes.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/HeadlightSettings.h"
#include "graphics/frame/LightClusters.h"
#include "graphics/frame/ViewRecorder.h"
#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"
#include "math/EngineAxes.h"
#include "platform/Platform.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

ShadowViews gShadowViews;

namespace {

// Дальше этого шага кадра плавное включение не торопится (пауза, загрузка), с
constexpr float kMaxFadeStep = 0.1f;
// Запас рамки карты за краем луча в текселях сверх радиуса PCF
constexpr float kFrustumMarginTexels = 2.0f;
// Источник держит место не меньше этого времени, с, и пока его вклад не ниже этой
// доли вклада лучшего претендента
constexpr float kMinHoldTime = 0.5f;
constexpr float kKeepShare   = 0.8f;
// Карта луча чужой машины дальше этого расстояния от камеры рисуется через кадр, м
constexpr float kAlternateFrameDistance = 40.0f;
// Карта прожектора без движения в конусе перерисовывается раз в столько кадров
constexpr uint32 kLampRedrawFrames = 30;
// Сфера машины для проверки "движется ли что-то в конусе прожектора", м
constexpr float kVehicleRadius = 12.0f;
// Прожектор шире этой половины угла одной картой не покрыть, рад (75 град)
constexpr float kMaxSpotHalfAngle = 1.3089969f;
// Дальняя плоскость карты прожектора, м: у ламп без квадратичного затухания дальность 10 км
constexpr float kMaxSpotRange = 300.0f;
// Ось прожектора ближе к вертикали - "вверх" камеры берётся вдоль мира вперёд
constexpr float kSpotUpLimit = 0.9f;
// Та же лампа в другом месте мира (блок, подключённый ссылками несколько раз), м;
// повтор лампы в одной точке за кадр
constexpr float kLampMatchDistance = 2.0f;
constexpr float kLampSameDistance  = 0.1f;
// Поза прожектора, с которой карта остаётся годной
constexpr float kLampPoseEpsilon = 0.001f;
constexpr float kPi              = 3.1415927f;

bool IsBeam(ShadowSourceKind kind) {
    return kind != ShadowSourceKind::Lamp;
}

Vector3 LightPosition(const rhi::DeferredLightConstants& light) {
    return {light.position[0], light.position[1], light.position[2]};
}

Vector3 LightDirection(const rhi::DeferredLightConstants& light) {
    return Vector3 {light.direction[0], light.direction[1], light.direction[2]}.Normalized();
}

// Камера карты луча из профиля: ось наклонена в середину вертикального диапазона
// луча, рамка охватывает профиль с запасом на выборки PCF
ShadowFrustum BeamFrustum(const VehicleLight& light, const BeamShape& s, const Rect& region) {
    const BeamAxes axes = BeamAxes::From(light, s.mTilt);
    const float top     = atanf(s.mCutoff + s.mRightRaise + s.mCutoffSoftness);
    const float bottom  = -atanf(s.mBottomOuter);
    const float mid     = 0.5f * (top + bottom);
    const float half    = 0.5f * (top - bottom);
    const float cosMid  = cosf(mid);
    const float sinMid  = sinf(mid);
    const Vector3 axis  = axes.mAxis * cosMid + axes.mUp * sinMid;
    const Vector3 up    = axes.mUp * cosMid - axes.mAxis * sinMid;
    // Ширина в тангенсах повёрнутой оси растёт у краёв по высоте, где точка ближе к камере вдоль оси
    const float nearTop    = cosMid + tanf(top) * sinMid;
    const float nearBottom = cosMid + tanf(bottom) * sinMid;
    const float stretch    = 1.0f / std::max(std::min(nearTop, nearBottom), 0.1f);
    const float width      = static_cast<float>(std::max(region.Width(), 1));
    const float height     = static_cast<float>(std::max(region.bottom - region.top, 1));
    const float margin     = ShadowSettings::FilterReach(gShadowSettings.Active().filter, gShadowSettings.Active().pcfRadius) + kFrustumMarginTexels;
    ShadowFrustum frustum;
    frustum.mCamera.right = axes.mRight;
    frustum.mCamera.front = axis;
    frustum.mCamera.up    = up;
    frustum.mCamera.pos   = light.mPosition;
    frustum.mTanX         = s.mOuterWidth * stretch * (1.0f + 2.0f * margin / width);
    frustum.mTanY         = tanf(half) * (1.0f + 2.0f * margin / height);
    frustum.mNear         = gShadowSettings.nearPlane;
    frustum.mFar          = std::max(s.mRange, frustum.mNear + 1.0f);
    return frustum;
}

// Прожектор, который покрывается одной картой
bool IsShadowSpot(const rhi::DeferredLightConstants& light) {
    return static_cast<uint32>(light.color[3]) == rhi::kDeferredLightSpot && light.spot[1] >= cosf(kMaxSpotHalfAngle) && LightDirection(light).LengthSq() > 0.5;
}

// Камера карты прожектора: ось лампы, квадратная рамка по внешнему углу конуса
ShadowFrustum SpotFrustum(const rhi::DeferredLightConstants& light, const Rect& region) {
    const Vector3 dir        = LightDirection(light);
    const Vector3& reference = std::fabs(dir.Dot(gWorldUp)) > kSpotUpLimit ? gWorldFront : gWorldUp;
    const Vector3 up         = (reference - dir * reference.Dot(dir)).Normalized();
    const float half         = acosf(std::clamp(light.spot[1], -1.0f, 1.0f));
    const float size         = static_cast<float>(std::max(region.Width(), 1));
    const float margin       = ShadowSettings::FilterReach(gShadowSettings.Active().filter, gShadowSettings.Active().pcfRadius) + kFrustumMarginTexels;
    ShadowFrustum frustum;
    frustum.mCamera.right = dir.Cross(up);
    frustum.mCamera.front = dir;
    frustum.mCamera.up    = up;
    frustum.mCamera.pos   = LightPosition(light);
    frustum.mTanX         = tanf(half) * (1.0f + 2.0f * margin / size);
    frustum.mTanY         = frustum.mTanX;
    frustum.mNear         = gShadowSettings.spotNearPlane;
    frustum.mFar          = std::clamp(light.position[3], frustum.mNear + 1.0f, kMaxSpotRange);
    return frustum;
}

// Строки матрицы вида: точка умножается слева
void TransformRow(const RenderMatrix& m, const float* in, float w, float* out) {
    out[0] = in[0] * m._11 + in[1] * m._21 + in[2] * m._31 + w * m._41;
    out[1] = in[0] * m._12 + in[1] * m._22 + in[2] * m._32 + w * m._42;
    out[2] = in[0] * m._13 + in[1] * m._23 + in[2] * m._33 + w * m._43;
}

// Вклад источника в кадр: яркость * (дальность / расстояние до камеры)^2 * доля
// экрана под сферой-оболочкой его конуса (оболочка - как у кластеров); 0 -
// оболочка вне пирамиды главной камеры
float Contribution(const rhi::DeferredLightConstants& world, const scene3d::ViewBase& base) {
    if (!base.mValid) {
        return 0.0f;
    }
    rhi::DeferredLightConstants view = world;
    TransformRow(base.mView, world.position, 1.0f, view.position);
    TransformRow(base.mView, world.direction, 0.0f, view.direction);
    const LightClusters::Bounds bounds = LightClusters::BoundsOf(view);
    const RenderMatrix& p              = base.mProjection;
    const float* const c               = bounds.mCenter;
    const float r                      = bounds.mRadius;
    const float nearPlane              = std::fabs(p._33) > 0.000001f ? std::max(-p._43 / p._33, 0.0f) : 0.0f;
    if (c[2] + r <= nearPlane) {
        return 0.0f;
    }
    // Боковые плоскости пирамиды: внутри при dot(n, точка) >= 0
    const float planes[4][3] = {{p._11, 0.0f, 1.0f + p._31}, {-p._11, 0.0f, 1.0f - p._31}, {0.0f, p._22, 1.0f + p._32}, {0.0f, -p._22, 1.0f - p._32}};
    for (const auto& n : planes) {
        const float size = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        if (size > 0.000001f && (n[0] * c[0] + n[1] * c[1] + n[2] * c[2]) / size < -r) {
            return 0.0f;
        }
    }
    const float lengthSq = c[0] * c[0] + c[1] * c[1] + c[2] * c[2];
    float screen         = 1.0f;
    if (lengthSq > r * r) {
        const float tangent = r / sqrtf(lengthSq - r * r);
        screen              = std::min(kPi * tangent * tangent * std::fabs(p._11 * p._22) * 0.25f, 1.0f);
    }
    const float luminance = 0.2126f * world.color[0] + 0.7152f * world.color[1] + 0.0722f * world.color[2];
    const float distance  = std::max(sqrtf(view.position[0] * view.position[0] + view.position[1] * view.position[1] + view.position[2] * view.position[2]), 1.0f);
    const float range     = std::min(world.position[3], kMaxSpotRange) / distance;
    return luminance * range * range * screen;
}

// Машина, чья сфера в пирамиде карты: тень от неё в карте прожектора устаревает
bool VehicleInFrustum(const ShadowFrustum& f) {
    const float spreadX = kVehicleRadius * sqrtf(1.0f + f.mTanX * f.mTanX);
    const float spreadY = kVehicleRadius * sqrtf(1.0f + f.mTanY * f.mTanY);
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        const Vector3 d    = VehicleFromLink(link)->GetTask()->mPosMatrixA.pos - f.mCamera.pos;
        const float depth  = d.Dot(f.mCamera.front);
        const float inside = std::max(depth, 0.0f);
        if (depth + kVehicleRadius < f.mNear || depth - kVehicleRadius > f.mFar) {
            continue;
        }
        if (std::fabs(d.Dot(f.mCamera.right)) > f.mTanX * inside + spreadX || std::fabs(d.Dot(f.mCamera.up)) > f.mTanY * inside + spreadY) {
            continue;
        }
        return true;
    }
    return false;
}

} // namespace

void ShadowViews::BeginFrame() {
    mOffers.clear();
    gShadowMaps.BeginFrame();
}

void ShadowViews::OfferBeam(const Vehicle* vehicle, const VehicleLight& light, int32 index, bool player) {
    if (!vehicle || light.mSlot >= kPlayerBeams || index < 0) {
        return;
    }
    for (const Offer& other : mOffers) {
        if (other.mOwner == vehicle && other.mSlot == light.mSlot && IsBeam(other.mKind)) {
            return;
        }
    }
    Offer& offer    = mOffers.emplace_back();
    offer.mOwner    = vehicle;
    offer.mSlot     = light.mSlot;
    offer.mKind     = player ? ShadowSourceKind::PlayerBeam : ShadowSourceKind::Beam;
    offer.mIndex    = index;
    offer.mLight    = light;
    offer.mVehicle  = vehicle;
    offer.mPosition = light.mPosition;
}

void ShadowViews::OfferLamp(const BlockLamp* lamp, int32 index) {
    if (!lamp || index < 0 || static_cast<size_t>(index) >= gDeferredRenderer.GetLightCount()) {
        return;
    }
    const rhi::DeferredLightConstants& light = gDeferredRenderer.GetLight(static_cast<uint32>(index));
    if (!IsShadowSpot(light)) {
        return;
    }
    const Vector3 position = LightPosition(light);
    for (const Offer& other : mOffers) {
        if (other.mOwner == lamp && (other.mPosition - position).LengthSq() < kLampSameDistance * kLampSameDistance) {
            return;
        }
    }
    Offer& offer    = mOffers.emplace_back();
    offer.mOwner    = lamp;
    offer.mKind     = ShadowSourceKind::Lamp;
    offer.mIndex    = index;
    offer.mPosition = position;
}

ShadowSource* ShadowViews::Find(const Offer& offer) {
    ShadowSource* best = nullptr;
    double bestDist    = kLampMatchDistance * kLampMatchDistance;
    for (ShadowSource& source : mSources) {
        // Вид тоже часть ключа: луч прежней машины игрока не переходит в чужой и наоборот
        if (!source.mActive || source.mOwner != offer.mOwner || source.mKind != offer.mKind) {
            continue;
        }
        if (IsBeam(offer.mKind)) {
            if (source.mSlot == offer.mSlot) {
                return &source;
            }
            continue;
        }
        // Экземпляры одной лампы различаются местом: ближайший в пределах шага кадра
        const double dist = (source.mPosition - offer.mPosition).LengthSq();
        if (!source.mOffered && dist < bestDist) {
            best     = &source;
            bestDist = dist;
        }
    }
    return best;
}

ShadowSource* ShadowViews::Take(Offer& offer) {
    if (ShadowSource* const existing = offer.mSource) {
        if (!existing->mHeld) {
            existing->mHeld     = true;
            existing->mHeldTime = 0.0f;
        }
        return existing;
    }
    ShadowSource* source = nullptr;
    for (ShadowSource& candidate : mSources) {
        if (!candidate.mActive) {
            source = &candidate;
            break;
        }
    }
    if (!source) {
        return nullptr;
    }
    int32 strip = -1;
    if (offer.mKind != ShadowSourceKind::PlayerBeam) {
        strip = gShadowMaps.AllocateShared(offer.mKind == ShadowSourceKind::Lamp);
        if (strip < 0) {
            return nullptr;
        }
    }
    *source               = {};
    source->mActive       = true;
    source->mOwner        = offer.mOwner;
    source->mSlot         = offer.mSlot;
    source->mKind         = offer.mKind;
    source->mStrip        = strip;
    source->mHeld         = true;
    source->mOffered      = true;
    source->mLightIndex   = offer.mIndex;
    source->mLight        = offer.mLight;
    source->mPosition     = offer.mPosition;
    source->mContribution = offer.mContribution;
    if (offer.mKind == ShadowSourceKind::Lamp) {
        const BlockLamp* const lamp = static_cast<const BlockLamp*>(offer.mOwner);
        std::snprintf(source->mName, sizeof(source->mName), "%s", lamp->mName ? lamp->mName : "лампа");
    } else {
        char owner[48];
        DescribeVehicle(offer.mVehicle, owner, sizeof(owner));
        std::snprintf(source->mName, sizeof(source->mName), "%s, %s", owner, offer.mLight.mName ? offer.mLight.mName : "фара");
    }
    offer.mSource = source;
    return source;
}

void ShadowViews::Release(ShadowSource& source) {
    if (source.mKind != ShadowSourceKind::PlayerBeam) {
        gShadowMaps.FreeShared(source.mStrip, source.mKind == ShadowSourceKind::Lamp);
    }
    source = {};
}

// Фары игрока - первые места по номеру огня; остальные места по вкладу: держатель
// уступает место, когда его вклад ниже kKeepShare вклада лучшего претендента и он
// продержался kMinHoldTime; источник вне кадра отдаёт место сам
void ShadowViews::Select(bool enabled) {
    const ShadowSettings& s = gShadowSettings;
    const uint32 limit      = enabled ? s.Active().spotShadows : 0;
    uint32 playerHeld       = 0;
    for (uint32 slot = 0; slot < kPlayerBeams; ++slot) {
        for (Offer& offer : mOffers) {
            if (offer.mKind != ShadowSourceKind::PlayerBeam || offer.mSlot != slot) {
                continue;
            }
            if (enabled && s.playerHeadlights && playerHeld < limit) {
                playerHeld += Take(offer) ? 1 : 0;
            } else if (offer.mSource) {
                offer.mSource->mHeld = false;
            }
            break;
        }
    }
    const uint32 places = enabled && s.Active().remoteShadows ? limit - std::min(limit, playerHeld) : 0;
    uint32 held         = 0;
    for (const ShadowSource& source : mSources) {
        held += source.mActive && source.mHeld && source.mKind != ShadowSourceKind::PlayerBeam ? 1 : 0;
    }
    const auto weakest = [this](bool settled) {
        ShadowSource* result = nullptr;
        for (ShadowSource& source : mSources) {
            if (!source.mActive || !source.mHeld || source.mKind == ShadowSourceKind::PlayerBeam || (settled && source.mHeldTime < kMinHoldTime)) {
                continue;
            }
            if (!result || source.mContribution < result->mContribution) {
                result = &source;
            }
        }
        return result;
    };
    while (held > places) {
        weakest(false)->mHeld = false;
        --held;
    }
    for (ShadowSource& source : mSources) {
        if (source.mActive && source.mHeld && source.mKind != ShadowSourceKind::PlayerBeam && source.mContribution <= 0.0f && source.mHeldTime >= kMinHoldTime) {
            source.mHeld = false;
            --held;
        }
    }
    if (places == 0) {
        return;
    }
    mCandidates.clear();
    for (uint32 i = 0; i < mOffers.size(); ++i) {
        const Offer& offer = mOffers[i];
        if (offer.mKind == ShadowSourceKind::PlayerBeam || offer.mContribution <= 0.0f) {
            continue;
        }
        if (!offer.mSource || !offer.mSource->mHeld) {
            mCandidates.emplace_back(offer.mContribution, i);
        }
    }
    std::sort(mCandidates.begin(), mCandidates.end(), [](const auto& a, const auto& b) { return a.first > b.first || (a.first == b.first && a.second < b.second); });
    size_t next = 0;
    for (; next < mCandidates.size() && held < places; ++next) {
        held += Take(mOffers[mCandidates[next].second]) ? 1 : 0;
    }
    for (; next < mCandidates.size(); ++next) {
        ShadowSource* const holder = weakest(true);
        Offer& challenger          = mOffers[mCandidates[next].second];
        if (!holder || holder->mContribution >= kKeepShare * challenger.mContribution) {
            break;
        }
        holder->mHeld = false;
        if (!Take(challenger)) {
            holder->mHeld = true;
            break;
        }
    }
}

void ShadowViews::Prepare(SceneElement* game) {
    mDrawPending = false;
    mViewCount   = 0;
    // Переход идёт по времени кадра игры; кадр без расчёта завершает его сразу
    const float step   = game ? std::min(static_cast<float>(game->mView.mGlobalRate), kMaxFadeStep) : 0.0f;
    const float fade   = gShadowSettings.fadeTime > 0.0f && step > 0.0f ? step / gShadowSettings.fadeTime : 1.0f;
    const bool usable  = game && game->mIniParams && game->mGameModules && gFrameRenderer.WillLightScene();
    const bool enabled = usable && gShadowUserSettings.enabled;
    if (usable) {
        mCameraPos = game->mView.GetWorldCameraPos();
    }

    const scene3d::ViewBase& base = gScene3D.GetViewBase();
    for (Offer& offer : mOffers) {
        const rhi::DeferredLightConstants& light = gDeferredRenderer.GetLight(static_cast<uint32>(offer.mIndex));
        offer.mContribution                      = Contribution(light, base);
    }
    for (ShadowSource& source : mSources) {
        source.mOffered = false;
        source.mView    = -1;
        source.mDrawn   = false;
        source.mDraws   = 0;
        source.mRooms   = 0;
        if (source.mMapValid) {
            ++source.mMapAge;
        }
    }
    for (Offer& offer : mOffers) {
        ShadowSource* const source = Find(offer);
        if (!source || source->mOffered) {
            continue;
        }
        offer.mSource         = source;
        source->mOffered      = true;
        source->mLightIndex   = offer.mIndex;
        source->mLight        = offer.mLight;
        source->mPosition     = offer.mPosition;
        source->mContribution = offer.mContribution;
    }
    // Источник пропал (фары выключены, машина уехала, лампа вне обхода): без него карте нечего освещать
    for (ShadowSource& source : mSources) {
        if (source.mActive && !source.mOffered) {
            Release(source);
        }
    }
    Select(enabled);
    bool any = false;
    for (ShadowSource& source : mSources) {
        if (!source.mActive) {
            continue;
        }
        if (source.mHeld) {
            source.mHeldTime += step;
            source.mStrength = std::min(source.mStrength + fade, 1.0f);
        } else {
            source.mStrength = std::max(source.mStrength - fade, 0.0f);
            if (source.mStrength <= 0.0f) {
                Release(source);
                continue;
            }
        }
        any = any || source.mStrength > 0.0f;
    }
    if (!any || !usable || !gShadowMaps.PrepareAtlas() || !game->pGraphicsData) {
        return;
    }
    const uint64 start = platform::PerfCounter();
    // Номера видов: фары игрока, держатели мест, гаснущие - при нехватке видов теряются последние
    for (uint32 pass = 0; pass < 3; ++pass) {
        for (ShadowSource& source : mSources) {
            if (!source.mActive || source.mStrength <= 0.0f) {
                continue;
            }
            const uint32 order = source.mKind == ShadowSourceKind::PlayerBeam ? 0 : (source.mHeld ? 1 : 2);
            if (order == pass) {
                AddSourceView(game, source);
            }
        }
    }
    mPrepareTicks = platform::PerfCounter() - start;
    mDrawPending  = true;
}

void ShadowViews::Draw() {
    if (!mDrawPending) {
        return;
    }
    mDrawPending                  = false;
    const uint64 start            = platform::PerfCounter();
    rhi::ShadowCounters& counters = rhi::gFrameCounters.mShadows;
    for (uint32 i = 0; i < mViewCount; ++i) {
        DrawView(mViews[i]);
    }
    // Виды источников идут в атлас одним проходом
    gFrameRenderer.ClosePass(gShadowMaps.GetAtlasTarget());
    counters.mTicks += mPrepareTicks + platform::PerfCounter() - start;
    counters.mSlots = std::max(counters.mSlots, gShadowMaps.GetViewCount());
    ++counters.mFrames;
}

bool ShadowViews::CanReuse(const ShadowSource& source, const rhi::DeferredLightConstants& light) const {
    if (!source.mMapValid || source.mMapGeneration != gShadowMaps.GetGeneration()) {
        return false;
    }
    if (source.mKind == ShadowSourceKind::Beam) {
        return source.mMapAge == 1 && (source.mLight.mPosition - mCameraPos).LengthSq() > kAlternateFrameDistance * kAlternateFrameDistance;
    }
    if (source.mKind != ShadowSourceKind::Lamp || source.mMapAge >= kLampRedrawFrames) {
        return false;
    }
    const bool samePose = (LightPosition(light) - source.mMapPosition).Length() < kLampPoseEpsilon && (LightDirection(light) - source.mMapDirection).Length() < kLampPoseEpsilon && std::fabs(light.position[3] - source.mMapRange) < kLampPoseEpsilon && std::fabs(light.spot[1] - source.mMapCos) < kLampPoseEpsilon;
    return samePose && !VehicleInFrustum(source.mFrustum);
}

void ShadowViews::AddSourceView(SceneElement* game, ShadowSource& source) {
    // Видов кадра больше нет: обход сцены пропал бы впустую
    if (gShadowMaps.GetViewCount() + mViewCount >= rhi::kShadowMaxViews) {
        return;
    }
    SourceView& view = mViews[mViewCount++];
    view.mSource     = &source;
    if (source.mKind == ShadowSourceKind::PlayerBeam) {
        view.mRegion = gShadowMaps.PlayerBeamRegion(source.mSlot);
    } else {
        view.mRegion = gShadowMaps.SharedRegion(source.mStrip, !IsBeam(source.mKind));
    }
    const rhi::DeferredLightConstants& light = gDeferredRenderer.GetLight(static_cast<uint32>(source.mLightIndex));
    view.mReuse                              = CanReuse(source, light);
    if (view.mReuse) {
        return;
    }
    view.mCollected.EditView().SetTarget(game->pGraphicsData);
    const BeamShape shape  = gHeadlightSettings.Shape(source.mLight.mKind == VehicleLight::Kind::HighBeam);
    view.mFrustum          = IsBeam(source.mKind) ? BeamFrustum(source.mLight, shape, view.mRegion) : SpotFrustum(light, view.mRegion);
    const RenderView& main = game->mView;
    const Matrix& mainProj = main.mProjection;
    view.mLodEye           = main.GetWorldCameraPos();
    view.mCapture          = {};
    view.mDesc             = {};
    SceneViewDesc& desc    = view.mDesc;
    desc.mModules          = game->mGameModules;
    desc.mCollected        = &view.mCollected;
    desc.mParams           = game->mIniParams;
    desc.mPass             = RenderPass::Shadow;
    desc.mFlags            = BlockBase::kDrawSkipShapes | BlockBase::kDrawSkipSound | BlockBase::kDrawDepthOnly;
    desc.mCamera           = view.mFrustum.mCamera;
    desc.mViewScaleX       = 2.0f * view.mFrustum.mTanX;
    desc.mViewScaleY       = 2.0f * view.mFrustum.mTanY;
    desc.mNearPlane        = view.mFrustum.mNear;
    desc.mFarPlane         = view.mFrustum.mFar;
    desc.mLodEye           = &view.mLodEye;
    desc.mLodProjScale     = std::max(mainProj.right.x, mainProj.front.y);
    desc.mTimePassed       = main.mTimePassed;
    desc.mCapture          = &view.mCapture;
    gSceneViewCollection.Add(desc);
}

void ShadowViews::DrawView(SourceView& sourceView) {
    ShadowSource& source                     = *sourceView.mSource;
    const Rect& region                       = sourceView.mRegion;
    const rhi::DeferredLightConstants& light = gDeferredRenderer.GetLight(static_cast<uint32>(source.mLightIndex));
    const bool beam                          = IsBeam(source.mKind);
    const BeamShape shape                    = gHeadlightSettings.Shape(source.mLight.mKind == VehicleLight::Kind::HighBeam);
    rhi::ShadowCounters& counters            = rhi::gFrameCounters.mShadows;
    int32 view                               = -1;
    if (sourceView.mReuse) {
        view = gShadowMaps.AddView(source.mMap);
        ++counters.mReused;
    } else {
        const ShadowFrustum& frustum    = sourceView.mFrustum;
        const SceneViewCapture& capture = sourceView.mCapture;

        OffscreenView offscreen;
        offscreen.mTarget   = gShadowMaps.GetAtlasTarget();
        offscreen.mWidth    = gShadowMaps.GetAtlasSize();
        offscreen.mHeight   = gShadowMaps.GetAtlasSize();
        offscreen.mRegion   = region;
        offscreen.mClear    = OffscreenView::Clear::Region;
        offscreen.mKeepPass = true;
        const uint32 draws0 = rhi::gFrameCounters.mDraws3D;
        Renderer& renderer  = gViewRecorder.Begin(offscreen);
        renderer.GetScene().SetShadowRaster(gShadowSettings.depthBias, gShadowSettings.slopeBias, true, gShadowSettings.twoSided);
        DrawSceneView(sourceView.mDesc, &renderer);
        renderer.GetScene().ResetShadowRaster();
        gViewRecorder.End();
        source.mDraws      = rhi::gFrameCounters.mDraws3D - draws0;
        source.mRooms      = capture.mRooms;
        source.mRoomsTotal = capture.mRoomsTotal;
        ++counters.mViews;
        counters.mDraws += source.mDraws;

        const uint32 frameWidth  = gFrameRenderer.GetWidth();
        const uint32 frameHeight = gFrameRenderer.GetHeight();
        const Rect viewport      = capture.mViewportSet ? capture.mViewport : Rect {0, 0, static_cast<int32>(frameWidth), static_cast<int32>(frameHeight)};
        view                     = gShadowMaps.AddView(capture.mView, capture.mProjection, viewport, frameWidth, frameHeight, region, frustum.mNear, frustum.mFar);
        source.mMapValid         = view >= 0;
        if (source.mMapValid) {
            source.mMap           = gShadowMaps.GetView(static_cast<uint32>(view));
            source.mMapGeneration = gShadowMaps.GetGeneration();
            source.mMapAge        = 0;
            source.mFrustum       = frustum;
            source.mMapPosition   = LightPosition(light);
            source.mMapDirection  = LightDirection(light);
            source.mMapRange      = light.position[3];
            source.mMapCos        = light.spot[1];
            source.mDrawn         = true;
        }
    }
    source.mView = view;
    if (view < 0) {
        return;
    }
    // Тексель карты в тангенсах на метр расстояния: сдвиг по нормали растёт с удалением от источника
    const ShadowFrustum& f = source.mFrustum;
    const float texel      = std::max(2.0f * f.mTanX / static_cast<float>(std::max(region.Width(), 1)), 2.0f * f.mTanY / static_cast<float>(std::max(region.bottom - region.top, 1)));
    float beamStart        = 0.0f;
    if (beam) {
        // Защита своего капота (kBeamDefaultStart) с картой не нужна: свет начинается у ближней плоскости
        const float shadowStart = shape.mStart > kBeamDefaultStart ? std::max(shape.mStart, f.mNear) : f.mNear;
        beamStart               = shape.mStart + (shadowStart - shape.mStart) * source.mStrength;
    }
    gDeferredRenderer.SetLightShadow(source.mLightIndex, view, source.mStrength, gShadowSettings.normalBias * texel, beamStart);
}

void ShadowViews::Shutdown() {
    for (SourceView& view : mViews) {
        view.mSource = nullptr;
    }
    mViewCount   = 0;
    mDrawPending = false;
    for (ShadowSource& source : mSources) {
        if (source.mActive) {
            Release(source);
        }
    }
    mOffers.clear();
}
