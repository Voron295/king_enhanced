#include "graphics/frame/ReflectionSettings.h"

#include "core/UserSettings.h"

#include <algorithm>
#include <cmath>
#include <iterator>

namespace {

static_assert(std::size(ReflectionUserSettings::kQualityNames) == static_cast<size_t>(ReflectionUserSettings::Quality::Count));
static_assert(std::size(ReflectionUserSettings::kQualitySsr) == static_cast<size_t>(ReflectionUserSettings::Quality::Count));
static_assert(std::size(ReflectionSettings::kProxyNames) == static_cast<size_t>(ReflectionSettings::Proxy::Count));

// Умолчания уровня качества: сторона грани, граней за кадр, дальность, префильтр
// и его выборок на тексель, шагов отражения по экрану, SSR на воде, резкий
// проход SSR в половинном разрешении, огни в кубе и их число на грань
struct QualityPreset {
    uint32 probeSize;
    float probeFaces;
    float probeFar;
    bool prefilter;
    uint32 filterSamples;
    uint32 ssrSteps;
    bool ssrWater;
    bool ssrHalfRes;
    bool probeLights;
    uint32 probeLightMax;
};

const QualityPreset kQualityPresets[] = {
    {64, 0.5f, 150.0f, false, 16, 12, false, true, false, 16},
    {128, 1.0f, 250.0f, false, 16, 16, false, true, true, 16},
    {128, 1.0f, 300.0f, false, 32, 24, true, false, true, 32},
    {256, 2.0f, 400.0f, false, 64, 40, true, false, true, 64},
};
static_assert(std::size(kQualityPresets) == static_cast<size_t>(ReflectionUserSettings::Quality::Count));

uint32 PowerOfTwoAtMost(uint32 value) {
    uint32 result = 1;
    while (result * 2 <= value) {
        result *= 2;
    }
    return result;
}

float FiniteClamp(float value, float low, float high, float fallback) {
    return std::isfinite(value) ? std::clamp(value, low, high) : fallback;
}

} // namespace

uint32 ReflectionSettings::PresetIndex() const {
    const Quality quality = gReflectionUserSettings.quality;
    return static_cast<uint32>(quality < Quality::Count ? quality : Quality::High);
}

void ReflectionSettings::ApplyPreset(uint32 index) {
    const QualityPreset& preset = kQualityPresets[index < std::size(kQualityPresets) ? index : static_cast<uint32>(Quality::High)];
    probeSize                   = preset.probeSize;
    probeFaces                  = preset.probeFaces;
    probeFar                    = preset.probeFar;
    prefilter                   = preset.prefilter;
    filterSamples               = preset.filterSamples;
    ssrSteps                    = preset.ssrSteps;
    ssrWater                    = preset.ssrWater;
    ssrHalfRes                  = preset.ssrHalfRes;
    probeLights                 = preset.probeLights;
    probeLightMax               = preset.probeLightMax;
}

const char* ReflectionSettings::ProxyName(Proxy proxy) {
    return proxy < Proxy::Count ? kProxyNames[static_cast<size_t>(proxy)] : "depth";
}

const char* ReflectionSettings::TraverseName(Traverse traverse) {
    return kTraverseNames[traverse == Traverse::Rooms ? 1 : 0];
}

void ReflectionSettings::Sanitize() {
    const ReflectionSettings defaults {};
    probeSize          = PowerOfTwoAtMost(std::clamp(probeSize, kMinProbeSize, kMaxProbeSize));
    probeFaces         = FiniteClamp(probeFaces, 0.0f, kMaxProbeFaces, defaults.probeFaces);
    probeFar           = FiniteClamp(probeFar, kMinProbeFar, kMaxProbeFar, defaults.probeFar);
    probeDetail        = std::clamp(probeDetail, 0, kMaxProbeDetail);
    traverse           = traverse == Traverse::Rooms ? Traverse::Rooms : Traverse::Portals;
    proxy              = proxy < Proxy::Count ? proxy : defaults.proxy;
    proxySize          = FiniteClamp(proxySize, kMinProxySize, kMaxProxySize, defaults.proxySize);
    proxyHeight        = FiniteClamp(proxyHeight, kMinProxyHeight, kMaxProxyHeight, defaults.proxyHeight);
    farStart           = FiniteClamp(farStart, 0.0f, kMaxFarStart, defaults.farStart);
    paintF0            = FiniteClamp(paintF0, 0.0f, kMaxF0, defaults.paintF0);
    paintRoughness     = FiniteClamp(paintRoughness, 0.0f, 1.0f, defaults.paintRoughness);
    wetGain            = FiniteClamp(wetGain, 0.0f, kMaxWetGain, defaults.wetGain);
    wetF0              = FiniteClamp(wetF0, 0.0f, kMaxF0, defaults.wetF0);
    wetPower           = FiniteClamp(wetPower, kMinWetPower, kMaxWetPower, defaults.wetPower);
    wetSpecGain        = FiniteClamp(wetSpecGain, 0.0f, kMaxWetSpecGain, defaults.wetSpecGain);
    filterSamples      = std::clamp(filterSamples, kMinFilterSamples, kMaxFilterSamples);
    waterBump          = FiniteClamp(waterBump, 0.0f, kMaxWaterBump, defaults.waterBump);
    waterFresnel       = FiniteClamp(waterFresnel, 0.0f, 1.0f, defaults.waterFresnel);
    waterF0            = FiniteClamp(waterF0, 0.0f, kMaxF0, defaults.waterF0);
    waterPower         = FiniteClamp(waterPower, kMinWetPower, kMaxWetPower, defaults.waterPower);
    ssrSteps           = std::clamp(ssrSteps, kMinSsrSteps, kMaxSsrSteps);
    ssrThickness       = FiniteClamp(ssrThickness, kMinSsrThickness, kMaxSsrThickness, defaults.ssrThickness);
    ssrMaxDistance     = FiniteClamp(ssrMaxDistance, kMinSsrMaxDistance, kMaxSsrMaxDistance, defaults.ssrMaxDistance);
    ssrRoughness       = FiniteClamp(ssrRoughness, 0.0f, 1.0f, defaults.ssrRoughness);
    ssrEdge            = FiniteClamp(ssrEdge, 0.0f, kMaxSsrEdge, defaults.ssrEdge);
    ssrBlur            = FiniteClamp(ssrBlur, 0.0f, kMaxSsrBlur, defaults.ssrBlur);
    ssrBlurMax         = FiniteClamp(ssrBlurMax, kMinSsrBlurMax, kMaxSsrBlurMax, defaults.ssrBlurMax);
    puddleAmount       = FiniteClamp(puddleAmount, 0.0f, 1.0f, defaults.puddleAmount);
    puddleScale        = FiniteClamp(puddleScale, kMinPuddleScale, kMaxPuddleScale, defaults.puddleScale);
    puddleDarken       = FiniteClamp(puddleDarken, 0.0f, 1.0f, defaults.puddleDarken);
    puddleRipple       = FiniteClamp(puddleRipple, 0.0f, kMaxPuddleRipple, defaults.puddleRipple);
    puddleDry          = FiniteClamp(puddleDry, kMinPuddleDry, kMaxPuddleDry, defaults.puddleDry);
    wetRoughness       = FiniteClamp(wetRoughness, 0.0f, 1.0f, defaults.wetRoughness);
    wetStretch         = FiniteClamp(wetStretch, 1.0f, kMaxWetStretch, defaults.wetStretch);
    puddleForceWetness = FiniteClamp(puddleForceWetness, 0.0f, 1.0f, defaults.puddleForceWetness);
    probeLightGain     = FiniteClamp(probeLightGain, 0.0f, kMaxProbeLightGain, defaults.probeLightGain);
    probeLightSize     = FiniteClamp(probeLightSize, kMinProbeLightSize, kMaxProbeLightSize, defaults.probeLightSize);
    probeLightMax      = std::min(probeLightMax, kMaxProbeLightMax);
}
