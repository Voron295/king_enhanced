#include "graphics/frame/ShadowSettings.h"

#include "core/UserSettings.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iterator>

namespace {

static_assert(std::size(ShadowSettings::kFilterNames) == static_cast<size_t>(ShadowFilter::Count));
static_assert(std::size(ShadowUserSettings::kQualityNames) == static_cast<size_t>(ShadowUserSettings::Quality::Count));

// Умолчания уровня качества: атлас, теневые источники, тени чужих фар, каскады
// (число, слой, дальность, очередь), фильтры фар, солнца и луны
struct QualityPreset {
    uint32 atlasSize;
    uint32 spotShadows;
    bool remoteShadows;
    uint32 cascadeCount;
    uint32 cascadeSize;
    float cascadeDistance;
    bool cascadeStagger;
    ShadowFilter filter;
    ShadowFilter cascadeFilter;
    ShadowFilter moonFilter;
};

const QualityPreset kQualityPresets[] = {
    {2048, 2, false, 2, 1024, 200.0f, true, ShadowFilter::Pcf3, ShadowFilter::Pcf3, ShadowFilter::Pcf5},
    {2048, 4, true, 3, 2048, 300.0f, true, ShadowFilter::Pcf5, ShadowFilter::Pcf5, ShadowFilter::Pcf7},
    {4096, 6, true, 3, 2048, 500.0f, true, ShadowFilter::Pcf5, ShadowFilter::Pcf5, ShadowFilter::Pcf7},
    {4096, 8, true, 4, 4096, 800.0f, false, ShadowFilter::Pcf7, ShadowFilter::Pcf7, ShadowFilter::Pcf7},
};
static_assert(std::size(kQualityPresets) == static_cast<size_t>(ShadowUserSettings::Quality::Count));

ShadowFilter SanitizeFilter(ShadowFilter filter) {
    return filter < ShadowFilter::Count ? filter : ShadowFilter::Pcf5;
}

} // namespace

void ShadowSettings::Sanitize() {
    atlasSize     = atlasSize <= 2048 ? 2048 : 4096;
    spotShadows   = std::min<uint32>(spotShadows, 8);
    depthBias     = std::clamp(depthBias, 0, kMaxDepthBias);
    slopeBias     = std::clamp(slopeBias, 0.0f, kMaxSlopeBias);
    normalBias    = std::clamp(normalBias, 0.0f, kMaxNormalBias);
    filter        = SanitizeFilter(filter);
    pcfRadius     = std::clamp(pcfRadius, kMinPcfRadius, kMaxPcfRadius);
    nearPlane     = std::clamp(nearPlane, 0.02f, 2.0f);
    spotNearPlane = std::clamp(spotNearPlane, 0.05f, 5.0f);
    fadeTime      = std::clamp(fadeTime, 0.0f, kMaxFadeTime);

    cascadeCount      = std::min(cascadeCount, kMaxCascades);
    cascadeSize       = cascadeSize <= 1024 ? 1024 : (cascadeSize <= 2048 ? 2048 : 4096);
    cascadeDistance   = std::clamp(cascadeDistance, kMinCascadeDistance, kMaxCascadeDistance);
    cascadeLambda     = std::clamp(cascadeLambda, 0.0f, 1.0f);
    cascadeSplitCount = std::min(cascadeSplitCount, kMaxSplits);
    float previous    = 0.0f;
    for (float& split : cascadeSplits) {
        const float low = previous + kMinSplitGap;
        split           = std::isfinite(split) ? std::clamp(split, low, std::max(kMaxSplit, low)) : low;
        previous        = split;
    }
    cascadeBlend       = std::clamp(cascadeBlend, 0.0f, 0.5f);
    cascadeCasterReach = std::clamp(cascadeCasterReach, 10.0f, 5000.0f);
    cascadeDepthBias   = std::clamp(cascadeDepthBias, 0, kMaxDepthBias);
    cascadeSlopeBias   = std::clamp(cascadeSlopeBias, 0.0f, kMaxSlopeBias);
    cascadeNormalBias  = std::clamp(cascadeNormalBias, 0.0f, kMaxNormalBias);
    cascadeFilter      = SanitizeFilter(cascadeFilter);
    cascadePcfRadius   = std::clamp(cascadePcfRadius, kMinPcfRadius, kMaxPcfRadius);
    moonFilter         = SanitizeFilter(moonFilter);
    moonPcfRadius      = std::clamp(moonPcfRadius, kMinPcfRadius, kMaxPcfRadius);
    diskSamples        = std::clamp(diskSamples, kMinDiskSamples, kMaxDiskSamples);
    sunMinBrightness   = std::clamp(sunMinBrightness, 0.0f, 1.0f);
    sunFullBrightness  = std::clamp(sunFullBrightness, sunMinBrightness + 0.001f, 2.0f);
    horizonFadeLow     = std::clamp(horizonFadeLow, kMinHorizonFade, kMaxHorizonFadeLow);
    horizonFadeHigh    = std::clamp(horizonFadeHigh, horizonFadeLow + 0.1f, kMaxHorizonFadeHigh);
    cascadeAngleStep   = std::clamp(cascadeAngleStep, 0.0f, kMaxCascadeAngleStep);
    cascadeFadeTime    = std::clamp(cascadeFadeTime, 0.0f, kMaxCascadeFadeTime);
    cascadePlayerRange = std::clamp(cascadePlayerRange, 5.0f, 1000.0f);
    blobShadows        = blobShadows <= BlobShadows::Off ? blobShadows : BlobShadows::Auto;
    blobVehicleAlpha   = std::clamp(blobVehicleAlpha, 0.0f, 1.0f);
    waterSkyShadow     = std::clamp(waterSkyShadow, 0.0f, 1.0f);
}

uint32 ShadowSettings::PresetIndex() const {
    const Quality quality = gShadowUserSettings.quality;
    return static_cast<uint32>(quality < Quality::Count ? quality : Quality::High);
}

void ShadowSettings::ApplyPreset(uint32 index) {
    const QualityPreset& preset = kQualityPresets[index < std::size(kQualityPresets) ? index : static_cast<uint32>(Quality::High)];
    atlasSize                   = preset.atlasSize;
    spotShadows                 = preset.spotShadows;
    remoteShadows               = preset.remoteShadows;
    cascadeCount                = preset.cascadeCount;
    cascadeSize                 = preset.cascadeSize;
    cascadeDistance             = preset.cascadeDistance;
    cascadeStagger              = preset.cascadeStagger;
    filter                      = preset.filter;
    cascadeFilter               = preset.cascadeFilter;
    moonFilter                  = preset.moonFilter;
}

const char* ShadowSettings::BlobShadowsName(BlobShadows mode) {
    return mode <= BlobShadows::Off ? kBlobShadowsNames[static_cast<size_t>(mode)] : "auto";
}

float ShadowSettings::FilterReach(ShadowFilter filter, float radius) {
    switch (filter) {
        case ShadowFilter::Grid4:
            return radius * 0.5f;
        case ShadowFilter::Grid9:
        case ShadowFilter::Disk:
            return radius;
        case ShadowFilter::Pcf3:
            return 1.5f;
        case ShadowFilter::Pcf5:
            return 2.5f;
        case ShadowFilter::Pcf7:
            return 3.5f;
        default:
            return 0.0f;
    }
}

const char* ShadowSettings::FilterName(ShadowFilter filter) {
    return kFilterNames[static_cast<size_t>(SanitizeFilter(filter))];
}
