#include "game/world/EnvProbeLights.h"

#include "game/blocks/BlockLamp.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "graphics/Material.h"
#include "graphics/SurfaceStore.h"
#include "graphics/Texture.h"
#include "graphics/frame/HeadlightSettings.h"
#include "graphics/frame/ReflectionSettings.h"
#include "graphics/frame/VehicleLight.h"
#include "graphics/rhi/ColorSpace.h"

#include <algorithm>
#include <cmath>

EnvProbeLights gEnvProbeLights;

namespace {

constexpr float kDegToRad = 0.017453292f;
// Источников одного вида не больше: дальше - мимо
constexpr size_t kMaxSources = 512;
// Повтор лампы: тот же блок в той же точке, м
constexpr float kSameLampDistance = 0.05f;
// Лампа ближе этого к свечению - тот же фонарь, м
constexpr float kGlowMergeDistance = 2.0f;
// Запас закрытия середины свечения, м и доля расстояния. Главный вид рисует
// свечение спрайтом с проверкой глубины, и свечение головы светофора, повёрнутой от
// смотрящего, закрыто её корпусом: запас - только на точность глубины грани
constexpr float kGlowOcclusionBias  = 0.1f;
constexpr float kGlowOcclusionShare = 0.005f;
// Лампа с наибольшим каналом цвета (линейным) от этого - полной яркости, тусклее -
// пропорционально: слабые лампы подсветки не светятся точками
constexpr float kLampFullColor = 0.5f;
// Прожектор вне своего конуса виден светильником: доля яркости
constexpr float kSpotBackShare = 0.3f;
// Огни машин: доля яркости по виду и окна направленности (полуугол от оси, градусы)
constexpr float kHeadlightShare     = 1.0f;
constexpr float kStopShare          = 0.5f;
constexpr float kReverseShare       = 0.6f;
constexpr float kHeadlightInner     = 20.0f;
constexpr float kHeadlightOuter     = 60.0f;
constexpr float kHeadlightBackShare = 0.03f;
constexpr float kTailInner          = 30.0f;
constexpr float kTailOuter          = 90.0f;
constexpr float kTailBackShare      = 0.05f;
// Свечение без текстуры или с пустой текстурой - белое
constexpr std::array<float, 3> kWhite = {1.0f, 1.0f, 1.0f};
// Кэш цветов текстур свечений сбрасывается, когда вырастет больше
constexpr size_t kMaxGlowColors = 256;
// Канал меньше этого - цвета нет
constexpr float kTinyColor = 0.0001f;

float SmoothStep(float edge0, float edge1, float x) {
    if (!(edge1 > edge0)) {
        return x >= edge1 ? 1.0f : 0.0f;
    }
    const float t = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// Оттенок с наибольшим каналом 1; false - цвета нет
bool NormalizeHue(float* color) {
    const float peak = std::max({color[0], color[1], color[2]});
    if (!(peak > kTinyColor)) {
        return false;
    }
    for (uint32 k = 0; k < 3; ++k) {
        color[k] = std::max(color[k], 0.0f) / peak;
    }
    return true;
}

} // namespace

void EnvProbeLights::BeginFrame() {
    mCollecting = gReflectionSettings.ProbeLightsActive() && gEnvProbe.IsAvailable();
    mLamps.clear();
    mFaceLamps.clear();
    mGlows.clear();
    mVehicles.clear();
}

bool EnvProbeLights::IsListed(const std::vector<Source>& list, const BlockLamp* lamp, const Vector3& position) const {
    for (const Source& s : list) {
        if (s.mLamp == lamp && (s.mPosition - position).LengthSq() < kSameLampDistance * kSameLampDistance) {
            return true;
        }
    }
    return false;
}

void EnvProbeLights::AddLamp(const BlockLamp* lamp, const Vector3& position, const Vector3& direction, bool face) {
    const LightData& light = lamp->mLight;
    if (!mCollecting || !gReflectionSettings.Active().probeLamps || lamp->mHidden || !lamp->mEmitsLight || lamp->mKeepScoped || lamp->mVehicleHeadlight) {
        return;
    }
    if (light.mType != LightData::kTypePoint && light.mType != LightData::kTypeSpot) {
        return;
    }
    std::vector<Source>& list = face ? mFaceLamps : mLamps;
    if (list.size() >= kMaxSources || IsListed(mLamps, lamp, position) || (face && IsListed(mFaceLamps, lamp, position))) {
        return;
    }
    Source s;
    s.mPosition      = position;
    const float in   = light.mIntensity;
    s.mColor[0]      = rhi::SrgbToLinear(light.mColorR * in);
    s.mColor[1]      = rhi::SrgbToLinear(light.mColorG * in);
    s.mColor[2]      = rhi::SrgbToLinear(light.mColorB * in);
    const float peak = std::max({s.mColor[0], s.mColor[1], s.mColor[2]});
    if (!NormalizeHue(s.mColor)) {
        return;
    }
    const float share = std::min(peak / kLampFullColor, 1.0f);
    for (float& c : s.mColor) {
        c *= share;
    }
    const float length = static_cast<float>(direction.Length());
    if (light.mType == LightData::kTypeSpot && length > 0.0f) {
        s.mAxis     = direction * (1.0f / length);
        s.mCosInner = std::cos(light.mInnerCone * 0.5f);
        s.mCosOuter = std::cos((light.mInnerCone + light.mOuterConeDelta) * 0.5f);
        s.mBack     = kSpotBackShare;
    }
    s.mLamp = lamp;
    list.push_back(s);
}

std::array<float, 3> EnvProbeLights::GlowColor(const Texture* texture) {
    if (!texture || !texture->mSurface) {
        return kWhite;
    }
    const auto found = mGlowColors.find(texture);
    if (found != mGlowColors.end()) {
        return found->second;
    }
    if (mGlowColors.size() >= kMaxGlowColors) {
        mGlowColors.clear();
    }
    std::array<float, 3> color = kWhite;
    uint32 width               = 0;
    uint32 height              = 0;
    if (gSurfaces.ReadPixels(texture->mSurface, mPixels, width, height)) {
        // Средний цвет по альфе в линейном: цвет самого свечения, без прозрачного поля вокруг
        double sum[3] = {};
        double weight = 0.0;
        for (const uint32 p : mPixels) {
            const double a = static_cast<double>(p >> 24) / 255.0;
            for (uint32 k = 0; k < 3; ++k) {
                sum[k] += rhi::SrgbToLinear(static_cast<float>((p >> (16 - 8 * k)) & 0xFF) / 255.0f) * a;
            }
            weight += a;
        }
        float average[3] = {};
        for (uint32 k = 0; k < 3; ++k) {
            average[k] = weight > 0.0 ? static_cast<float>(sum[k] / weight) : 0.0f;
        }
        if (NormalizeHue(average)) {
            color = {average[0], average[1], average[2]};
        }
    }
    mGlowColors[texture] = color;
    return color;
}

void EnvProbeLights::AddGlow(const Vector3& position, const Material* material) {
    if (!mCollecting || mGlows.size() >= kMaxSources) {
        return;
    }
    Source s;
    s.mPosition                      = position;
    s.mOcclusionBias                 = kGlowOcclusionBias;
    s.mOcclusionShare                = kGlowOcclusionShare;
    const std::array<float, 3> color = GlowColor(material->mTexture);
    for (uint32 k = 0; k < 3; ++k) {
        s.mColor[k] = color[k];
    }
    mGlows.push_back(s);
}

void EnvProbeLights::CollectVehicles(bool includeViewer) {
    mVehicles.clear();
    if (!mCollecting) {
        return;
    }
    const HeadlightSettings& setup = gHeadlightSettings;
    for (ListItem* link = gVehicleListHead; link; link = link->mNext) {
        Vehicle* const vehicle = VehicleFromLink(link);
        if (!includeViewer && vehicle->IsViewerVehicle()) {
            continue;
        }
        VehicleLight lights[Vehicle::kMaxLights];
        const int32 count = vehicle->GatherLights(vehicle->mHeadlightMode, lights);
        for (int32 i = 0; i < count && mVehicles.size() < kMaxSources; ++i) {
            const VehicleLight& light = lights[i];
            // При дальнем свете у фары два луча в одной точке: отражению фары хватает дальнего
            if (light.mKind == VehicleLight::Kind::LowBeam &&
                std::any_of(lights, lights + count, [&](const VehicleLight& other) { return other.mKind == VehicleLight::Kind::HighBeam && other.mSlot == light.mSlot; })) {
                continue;
            }
            const float* color = setup.stop.color.data();
            float share        = kStopShare;
            float inner        = kTailInner;
            float outer        = kTailOuter;
            float back         = kTailBackShare;
            if (light.mKind == VehicleLight::Kind::LowBeam || light.mKind == VehicleLight::Kind::HighBeam) {
                color = light.mKind == VehicleLight::Kind::HighBeam ? setup.highBeam.color.data() : setup.lowBeam.color.data();
                share = kHeadlightShare;
                inner = kHeadlightInner;
                outer = kHeadlightOuter;
                back  = kHeadlightBackShare;
            } else if (light.mKind == VehicleLight::Kind::Reverse) {
                color = setup.reverse.color.data();
                share = kReverseShare;
            }
            Source s;
            s.mPosition = light.mPosition;
            for (uint32 k = 0; k < 3; ++k) {
                s.mColor[k] = color[k];
            }
            if (!NormalizeHue(s.mColor)) {
                continue;
            }
            for (float& c : s.mColor) {
                c *= share;
            }
            const float length = static_cast<float>(light.mDirection.Length());
            if (length > 0.0f) {
                s.mAxis     = light.mDirection * (1.0f / length);
                s.mCosInner = std::cos(inner * kDegToRad);
                s.mCosOuter = std::cos(outer * kDegToRad);
                s.mBack     = back;
            }
            mVehicles.push_back(s);
        }
    }
}

void EnvProbeLights::BeginFace() {
    mGlows.clear();
    mFaceLamps.clear();
}

void EnvProbeLights::Emit(const Source& source, const Vector3& origin, const Vector3& mirror, float farPlane, float fogStart, float fogEnd) {
    const Vector3 toOrigin = origin - source.mPosition;
    const float distance   = static_cast<float>(toOrigin.Length());
    if (!(distance <= farPlane)) {
        return;
    }
    float facing = 1.0f;
    if (source.mAxis.LengthSq() > 0.0) {
        // Светит ли огонь на точку съёмки или на её отражение в земле: отражение
        // огня в мокром асфальте и воде - свет, ушедший к земле
        const auto window = [&](const Vector3& eye) {
            const Vector3 to   = eye - source.mPosition;
            const float length = static_cast<float>(to.Length());
            const float cosine = length > 0.0f ? source.mAxis.Dot(to) / length : 1.0f;
            return source.mBack + (1.0f - source.mBack) * SmoothStep(source.mCosOuter, source.mCosInner, cosine);
        };
        facing = std::max(window(origin), window(mirror));
    }
    float clear = 1.0f;
    if (fogEnd > fogStart) {
        clear = 1.0f - std::clamp((distance - fogStart) / (fogEnd - fogStart), 0.0f, 1.0f);
    }
    const float scale = gReflectionSettings.probeLightGain * facing * clear;
    if (!(scale > 0.0f)) {
        return;
    }
    EnvProbeLight& out  = mOut.emplace_back();
    out.mPosition       = source.mPosition;
    out.mRadius         = gReflectionSettings.probeLightSize;
    out.mOcclusionBias  = source.mOcclusionBias;
    out.mOcclusionShare = source.mOcclusionShare;
    for (uint32 k = 0; k < 3; ++k) {
        out.mColor[k] = source.mColor[k] * scale;
    }
}

EnvFaceLights EnvProbeLights::Gather(const Vector3& origin, float ground, float farPlane, float fogStart, float fogEnd) {
    mOut.clear();
    EnvFaceLights result;
    result.mOrigin   = origin;
    result.mFarPlane = farPlane;
    if (!mCollecting) {
        return result;
    }
    const Vector3 mirror {origin.x, origin.y, 2.0f * ground - origin.z};
    for (const Source& s : mGlows) {
        Emit(s, origin, mirror, farPlane, fogStart, fogEnd);
    }
    for (const std::vector<Source>* list : {&mLamps, &mFaceLamps}) {
        for (const Source& s : *list) {
            const bool merged = std::any_of(mGlows.begin(), mGlows.end(), [&](const Source& glow) { return (glow.mPosition - s.mPosition).LengthSq() < kGlowMergeDistance * kGlowMergeDistance; });
            if (!merged) {
                Emit(s, origin, mirror, farPlane, fogStart, fogEnd);
            }
        }
    }
    for (const Source& s : mVehicles) {
        Emit(s, origin, mirror, farPlane, fogStart, fogEnd);
    }
    result.mLights    = mOut.data();
    result.mCount     = static_cast<uint32>(mOut.size());
    result.mMaxLights = gReflectionSettings.Active().probeLightMax;
    return result;
}

void EnvProbeLights::Shutdown() {
    mCollecting = false;
    mLamps.clear();
    mFaceLamps.clear();
    mGlows.clear();
    mVehicles.clear();
    mOut.clear();
    mGlowColors.clear();
    mPixels.clear();
}
