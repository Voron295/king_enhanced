#include "graphics/frame/LightClusters.h"

#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/Scene3D.h"

#include <algorithm>
#include <cmath>

namespace {

// Ближняя граница второго среза: всё ближе 1 м - первый срез
constexpr float kClusterNear   = 1.0f;
constexpr float kClusterMaxFar = 5000.0f;
// Дальность источника без конечной дальности
constexpr float kClusterMaxRange     = 2.0f * kClusterMaxFar;
constexpr float kClusterMinRange     = 4.0f;
constexpr uint32 kClusterHeaderWidth = rhi::kClusterTilesX * rhi::kClusterTilesY;
constexpr uint32 kHitClusterShift    = 16;
constexpr uint32 kHitLightMask       = (1u << kHitClusterShift) - 1u;
constexpr float kHalfPi              = 1.5707963f;
constexpr float kQuarterPi           = 0.7853982f;

float Dot(const float* a, const float* b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

} // namespace

bool LightClusters::Init(rhi::Device* device) {
    mDevice = device;
    rhi::TextureDesc desc;
    desc.mFlags    = rhi::kTextureSampled;
    desc.mWidth    = kClusterHeaderWidth;
    desc.mHeight   = rhi::kClusterSlices;
    desc.mFormat   = rhi::Format::R32UI;
    mHeaderTexture = device->CreateTexture(desc);
    desc.mWidth    = rhi::kClusterIndexWidth;
    desc.mHeight   = rhi::kClusterIndexRows;
    desc.mFormat   = rhi::Format::R16UI;
    mIndexTexture  = device->CreateTexture(desc);
    mBoxes.resize(rhi::kClusterCount);
    mHeaders.assign(rhi::kClusterCount, 0);
    mIndices.assign(rhi::kClusterMaxIndices, 0);
    mCounts.assign(rhi::kClusterCount, 0);
    return mHeaderTexture.IsValid() && mIndexTexture.IsValid();
}

void LightClusters::Shutdown() {
    if (mDevice) {
        for (rhi::Texture* texture : {&mHeaderTexture, &mIndexTexture}) {
            if (texture->IsValid()) {
                mDevice->DestroyTexture(*texture);
            }
            *texture = {};
        }
    }
    mDevice = nullptr;
}

uint32 LightClusters::SliceOf(float z) const {
    if (!(z > mNear)) {
        return 0;
    }
    const float slice = std::floor(std::log(z / mNear) * mSliceScale);
    return static_cast<uint32>(std::clamp(slice, 0.0f, static_cast<float>(rhi::kClusterSlices - 1)));
}

// Рамка кластера в пространстве вида: тайл - пирамида от камеры, срез - слой по z
void LightClusters::BuildBoxes(const RenderMatrix& projection) {
    mProjection[0]  = projection._11;
    mProjection[1]  = projection._22;
    mProjection[2]  = projection._31;
    mProjection[3]  = projection._32;
    mProjectionNear = std::fabs(projection._33) > 0.000001f ? std::max(-projection._43 / projection._33, 0.0f) : 0.0f;
    float far       = kClusterMaxFar;
    if (std::fabs(1.0f - projection._33) > 0.000001f) {
        far = std::clamp(projection._43 / (1.0f - projection._33), kClusterNear * kClusterMinRange, kClusterMaxFar);
    }
    mNear       = kClusterNear;
    mSliceScale = static_cast<float>(rhi::kClusterSlices) / std::log(far / mNear);

    float slopeX[rhi::kClusterTilesX + 1];
    float slopeY[rhi::kClusterTilesY + 1];
    for (uint32 i = 0; i <= rhi::kClusterTilesX; ++i) {
        const float ndc = static_cast<float>(i) * 2.0f / static_cast<float>(rhi::kClusterTilesX) - 1.0f;
        slopeX[i]       = (ndc - mProjection[2]) / mProjection[0];
    }
    // Тайлы идут сверху вниз
    for (uint32 i = 0; i <= rhi::kClusterTilesY; ++i) {
        const float ndc = 1.0f - static_cast<float>(i) * 2.0f / static_cast<float>(rhi::kClusterTilesY);
        slopeY[i]       = (ndc - mProjection[3]) / mProjection[1];
    }
    for (uint32 slice = 0; slice < rhi::kClusterSlices; ++slice) {
        const float z0 = slice == 0 ? 0.0f : mNear * std::exp(static_cast<float>(slice) / mSliceScale);
        const float z1 = slice + 1 == rhi::kClusterSlices ? far : mNear * std::exp(static_cast<float>(slice + 1) / mSliceScale);
        for (uint32 ty = 0; ty < rhi::kClusterTilesY; ++ty) {
            const float ya = std::min(slopeY[ty], slopeY[ty + 1]);
            const float yb = std::max(slopeY[ty], slopeY[ty + 1]);
            for (uint32 tx = 0; tx < rhi::kClusterTilesX; ++tx) {
                const float xa = std::min(slopeX[tx], slopeX[tx + 1]);
                const float xb = std::max(slopeX[tx], slopeX[tx + 1]);
                Box& box       = mBoxes[slice * kClusterHeaderWidth + ty * rhi::kClusterTilesX + tx];
                box.mMin[0]    = std::min(xa * z0, xa * z1);
                box.mMax[0]    = std::max(xb * z0, xb * z1);
                box.mMin[1]    = std::min(ya * z0, ya * z1);
                box.mMax[1]    = std::max(yb * z0, yb * z1);
                box.mMin[2]    = z0;
                box.mMax[2]    = z1;
            }
        }
    }
}

// Сфера, описанная около сектора конуса (вершина, ось, дальность, половина угла)
LightClusters::Bounds LightClusters::BoundsOf(const rhi::DeferredLightConstants& light) {
    Bounds bounds;
    const float range = std::isfinite(light.position[3]) ? std::min(light.position[3], kClusterMaxRange) : kClusterMaxRange;
    const uint32 type = static_cast<uint32>(light.color[3]);
    bool cone         = false;
    float halfAngle   = 0.0f;
    if (type == rhi::kDeferredLightSpot) {
        halfAngle = std::acos(std::clamp(light.spot[1], -1.0f, 1.0f));
        cone      = halfAngle < kHalfPi;
    } else if (type == rhi::kDeferredLightBeam) {
        const float vertical = std::max(light.beam[2], std::fabs(light.beam[1]) + std::fabs(light.beam[3]) + light.spot[3]);
        halfAngle            = std::atan(std::sqrt(light.beam[0] * light.beam[0] + vertical * vertical));
        cone                 = halfAngle < kHalfPi;
    }
    for (uint32 i = 0; i < 3; ++i) {
        bounds.mCenter[i] = light.position[i];
        bounds.mApex[i]   = light.position[i];
        bounds.mAxis[i]   = light.direction[i];
    }
    bounds.mRadius = range;
    bounds.mRange  = range;
    if (!cone) {
        return bounds;
    }
    bounds.mCone         = true;
    bounds.mCos          = std::cos(halfAngle);
    bounds.mSin          = std::sin(halfAngle);
    const float distance = halfAngle <= kQuarterPi ? range / (2.0f * bounds.mCos) : range * bounds.mCos;
    bounds.mRadius       = halfAngle <= kQuarterPi ? distance : range * bounds.mSin;
    for (uint32 i = 0; i < 3; ++i) {
        bounds.mCenter[i] = light.position[i] + light.direction[i] * distance;
    }
    return bounds;
}

bool LightClusters::Touches(const Bounds& bounds, const Box& box) const {
    if (!bounds.mCone) {
        float distance = 0.0f;
        for (uint32 i = 0; i < 3; ++i) {
            const float c = std::clamp(bounds.mApex[i], box.mMin[i], box.mMax[i]) - bounds.mApex[i];
            distance += c * c;
        }
        return distance <= bounds.mRange * bounds.mRange;
    }
    // Конус против сферы рамки
    float center[3];
    float radius = 0.0f;
    for (uint32 i = 0; i < 3; ++i) {
        center[i]          = (box.mMin[i] + box.mMax[i]) * 0.5f;
        const float extent = (box.mMax[i] - box.mMin[i]) * 0.5f;
        radius += extent * extent;
    }
    return TouchesSphere(bounds, center, std::sqrt(radius));
}

bool LightClusters::TouchesSphere(const Bounds& bounds, const float* center, float radius) {
    const float v[3]     = {center[0] - bounds.mApex[0], center[1] - bounds.mApex[1], center[2] - bounds.mApex[2]};
    const float lengthSq = Dot(v, v);
    const float along    = Dot(v, bounds.mAxis);
    const float across   = std::sqrt(std::max(lengthSq - along * along, 0.0f));
    const float reach    = bounds.mRange + radius;
    if (!bounds.mCone) {
        return lengthSq <= reach * reach;
    }
    const float closest = bounds.mCos * across - along * bounds.mSin;
    return closest <= radius && along <= reach && along >= -radius && lengthSq <= reach * reach;
}

bool LightClusters::TileRange(const Bounds& bounds, int32* tiles) const {
    const float* c = bounds.mCenter;
    const float r  = bounds.mRadius;
    tiles[0]       = 0;
    tiles[1]       = 0;
    tiles[2]       = static_cast<int32>(rhi::kClusterTilesX) - 1;
    tiles[3]       = static_cast<int32>(rhi::kClusterTilesY) - 1;
    const float z0 = c[2] - r;
    const float z1 = c[2] + r;
    // Сфера задевает ближнюю плоскость (или не конечна) - весь экран
    if (!(z0 > std::max(mProjectionNear, 0.000001f)) || !std::isfinite(z1) || !std::isfinite(c[0]) || !std::isfinite(c[1])) {
        return true;
    }
    // Наклоны x / z и y / z рамки сферы: наименьший и наибольший
    const auto slopes = [&](float lo, float hi, float& minSlope, float& maxSlope) {
        minSlope = lo / (lo < 0.0f ? z0 : z1);
        maxSlope = hi / (hi > 0.0f ? z0 : z1);
    };
    float sx[2];
    float sy[2];
    slopes(c[0] - r, c[0] + r, sx[0], sx[1]);
    slopes(c[1] - r, c[1] + r, sy[0], sy[1]);
    float ndcX[2] = {sx[0] * mProjection[0] + mProjection[2], sx[1] * mProjection[0] + mProjection[2]};
    float ndcY[2] = {sy[0] * mProjection[1] + mProjection[3], sy[1] * mProjection[1] + mProjection[3]};
    if (ndcX[0] > ndcX[1]) {
        std::swap(ndcX[0], ndcX[1]);
    }
    if (ndcY[0] > ndcY[1]) {
        std::swap(ndcY[0], ndcY[1]);
    }
    if (ndcX[1] < -1.0f || ndcX[0] > 1.0f || ndcY[1] < -1.0f || ndcY[0] > 1.0f) {
        return false;
    }
    const auto tile = [](float fraction, uint32 count) {
        return std::clamp(static_cast<int32>(std::floor(fraction * static_cast<float>(count))), 0, static_cast<int32>(count) - 1);
    };
    tiles[0] = tile((ndcX[0] + 1.0f) * 0.5f, rhi::kClusterTilesX);
    tiles[2] = tile((ndcX[1] + 1.0f) * 0.5f, rhi::kClusterTilesX);
    tiles[1] = tile((1.0f - ndcY[1]) * 0.5f, rhi::kClusterTilesY);
    tiles[3] = tile((1.0f - ndcY[0]) * 0.5f, rhi::kClusterTilesY);
    return true;
}

void LightClusters::Build(const rhi::DeferredLightConstants* lights, uint32 count, const RenderMatrix& projection) {
    BuildBoxes(projection);
    mStats = {};
    mHits.clear();
    mOrder.clear();
    for (uint32 k = 0; k < count; ++k) {
        const rhi::DeferredLightConstants& light = lights[k];
        if (static_cast<uint32>(light.color[3]) == rhi::kDeferredLightDirectional) {
            continue;
        }
        const float distance = std::sqrt(Dot(light.position, light.position)) - light.position[3];
        mOrder.emplace_back(distance, k);
    }
    std::sort(mOrder.begin(), mOrder.end());
    for (const auto& [distance, k] : mOrder) {
        const Bounds bounds = BoundsOf(lights[k]);
        if (bounds.mCenter[2] + bounds.mRadius <= mProjectionNear) {
            continue;
        }
        int32 tiles[4];
        if (!TileRange(bounds, tiles)) {
            continue;
        }
        const uint32 firstSlice = SliceOf(bounds.mCenter[2] - bounds.mRadius);
        const uint32 lastSlice  = SliceOf(bounds.mCenter[2] + bounds.mRadius);
        for (uint32 slice = firstSlice; slice <= lastSlice; ++slice) {
            for (int32 ty = tiles[1]; ty <= tiles[3]; ++ty) {
                for (int32 tx = tiles[0]; tx <= tiles[2]; ++tx) {
                    const uint32 cluster = slice * kClusterHeaderWidth + static_cast<uint32>(ty) * rhi::kClusterTilesX + static_cast<uint32>(tx);
                    if (Touches(bounds, mBoxes[cluster])) {
                        mHits.push_back(cluster << kHitClusterShift | k);
                    }
                }
            }
        }
    }

    // Счёт с пределами, начала списков, заполнение в порядке отбора
    std::fill(mCounts.begin(), mCounts.end(), 0u);
    uint32 total = 0;
    for (uint32 hit : mHits) {
        uint32& cell = mCounts[hit >> kHitClusterShift];
        if (cell >= rhi::kClusterMaxLights || total >= rhi::kClusterMaxIndices) {
            ++mStats.mDropped;
            // Счёт max + 1 - в кластере потерян источник
            if (cell == rhi::kClusterMaxLights) {
                ++cell;
            }
            continue;
        }
        ++cell;
        ++total;
    }
    uint32 offset = 0;
    for (uint32 cluster = 0; cluster < rhi::kClusterCount; ++cluster) {
        const uint32 cell = std::min(mCounts[cluster], rhi::kClusterMaxLights);
        mHeaders[cluster] = offset << rhi::kClusterCountBits | cell;
        mStats.mCells += cell != 0 ? 1 : 0;
        mStats.mPeak = std::max(mStats.mPeak, cell);
        mStats.mOverflowCells += mCounts[cluster] > rhi::kClusterMaxLights ? 1 : 0;
        offset += cell;
        mCounts[cluster] = 0;
    }
    mStats.mIndices = total;
    for (uint32 hit : mHits) {
        const uint32 cluster = hit >> kHitClusterShift;
        const uint32 header  = mHeaders[cluster];
        uint32& filled       = mCounts[cluster];
        if (filled >= (header & ((1u << rhi::kClusterCountBits) - 1u))) {
            continue;
        }
        mIndices[(header >> rhi::kClusterCountBits) + filled] = static_cast<uint16>(hit & kHitLightMask);
        ++filled;
    }

    rhi::DeferredCounters& counters = rhi::gFrameCounters.mDeferred;
    counters.mClusterCells += mStats.mCells;
    counters.mClusterIndices += mStats.mIndices;
    counters.mClusterOverflow += mStats.mOverflowCells;
    counters.mClusterDropped += mStats.mDropped;
    counters.mClusterPeak = std::max(counters.mClusterPeak, mStats.mPeak);
}

void LightClusters::Upload() {
    mDevice->UpdateTexture(mHeaderTexture, mHeaders.data(), kClusterHeaderWidth * sizeof(uint32));
    const uint32 rows = (mStats.mIndices + rhi::kClusterIndexWidth - 1) / rhi::kClusterIndexWidth;
    if (rows > 0) {
        mDevice->UpdateTextureRegion(mIndexTexture, 0, 0, rhi::kClusterIndexWidth, rows, mIndices.data(), rhi::kClusterIndexWidth * sizeof(uint16));
    }
}
