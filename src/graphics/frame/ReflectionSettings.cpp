#include "graphics/frame/ReflectionSettings.h"

#include "core/UserSettings.h"
#include "graphics/frame/QualityPresets.h"

#include <algorithm>
#include <cmath>
#include <iterator>

namespace {

static_assert(std::size(ReflectionUserSettings::kQualityNames) == static_cast<size_t>(ReflectionUserSettings::Quality::Count));
static_assert(std::size(ReflectionUserSettings::kQualitySsr) == static_cast<size_t>(ReflectionUserSettings::Quality::Count));
static_assert(std::size(ReflectionSettings::kProxyNames) == static_cast<size_t>(ReflectionSettings::Proxy::Count));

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

void ReflectionPreset::Sanitize() {
    const ReflectionPreset defaults {};
    probeSize      = PowerOfTwoAtMost(std::clamp(probeSize, kMinProbeSize, kMaxProbeSize));
    probeFaces     = FiniteClamp(probeFaces, 0.0f, kMaxProbeFaces, defaults.probeFaces);
    probeFar       = FiniteClamp(probeFar, kMinProbeFar, kMaxProbeFar, defaults.probeFar);
    probeDetail    = std::clamp(probeDetail, 0, kMaxProbeDetail);
    filterSamples  = std::clamp(filterSamples, kMinFilterSamples, kMaxFilterSamples);
    ssrSteps       = std::clamp(ssrSteps, kMinSsrSteps, kMaxSsrSteps);
    ssrMaxDistance = FiniteClamp(ssrMaxDistance, kMinSsrMaxDistance, kMaxSsrMaxDistance, defaults.ssrMaxDistance);
    ssrBlurMax     = FiniteClamp(ssrBlurMax, kMinSsrBlurMax, kMaxSsrBlurMax, defaults.ssrBlurMax);
    probeLightMax  = std::min(probeLightMax, kMaxProbeLightMax);
}

ReflectionPreset& ReflectionSettings::Preset(Quality quality) {
    return QualityPreset(*this, quality);
}

const ReflectionPreset& ReflectionSettings::Preset(Quality quality) const {
    return QualityPreset(*this, quality);
}

const char* ReflectionSettings::ProxyName(Proxy proxy) {
    return proxy < Proxy::Count ? kProxyNames[static_cast<size_t>(proxy)] : "depth";
}

const char* ReflectionSettings::TraverseName(Traverse traverse) {
    return kTraverseNames[traverse == Traverse::Rooms ? 1 : 0];
}

void ReflectionSettings::Sanitize() {
    const ReflectionSettings defaults {};
    for (ReflectionPreset* preset : QualityPresets(*this)) {
        preset->Sanitize();
    }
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
    waterBump          = FiniteClamp(waterBump, 0.0f, kMaxWaterBump, defaults.waterBump);
    waterFresnel       = FiniteClamp(waterFresnel, 0.0f, 1.0f, defaults.waterFresnel);
    waterF0            = FiniteClamp(waterF0, 0.0f, kMaxF0, defaults.waterF0);
    waterPower         = FiniteClamp(waterPower, kMinWetPower, kMaxWetPower, defaults.waterPower);
    ssrThickness       = FiniteClamp(ssrThickness, kMinSsrThickness, kMaxSsrThickness, defaults.ssrThickness);
    ssrRoughness       = FiniteClamp(ssrRoughness, 0.0f, 1.0f, defaults.ssrRoughness);
    ssrEdge            = FiniteClamp(ssrEdge, 0.0f, kMaxSsrEdge, defaults.ssrEdge);
    ssrBlur            = FiniteClamp(ssrBlur, 0.0f, kMaxSsrBlur, defaults.ssrBlur);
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
}
