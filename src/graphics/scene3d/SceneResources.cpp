#include "graphics/scene3d/SceneResources.h"

#include "graphics/rhi/FrameCounters.h"
#include "graphics/scene3d/StaticMeshArena.h"
#include "platform/Platform.h"

#include <algorithm>
#include <cstring>
#include <iterator>

SceneResources gSceneResources;

using scene3d::BlendMode;

namespace {

constexpr uint32 kMaterialStoreBytes = 1024 * 1024;
// Номер варианта смещения глубины - старшие 6 бит состояния в ключе конвейера
constexpr uint32 kRasterVariantShift = 26;
constexpr uint32 kMaxRasterVariants  = 63;

constexpr uint32 kShadowGridColumns = 6;
constexpr uint32 kShadowGridRows    = 36;

std::vector<uint16> QuadIndices() {
    std::vector<uint16> indices(scene3d::kPatternQuads * 6);
    for (uint32 quad = 0; quad < scene3d::kPatternQuads; ++quad) {
        const uint16 base = static_cast<uint16>(4 * quad);
        uint16* const out = &indices[6 * quad];
        out[0]            = base;
        out[1]            = static_cast<uint16>(base + 1);
        out[2]            = static_cast<uint16>(base + 2);
        out[3]            = base;
        out[4]            = static_cast<uint16>(base + 2);
        out[5]            = static_cast<uint16>(base + 3);
    }
    return indices;
}

// Клетка задаётся правым нижним углом: левый верхний - на строку выше и столбец левее
std::vector<uint16> ShadowGridIndices() {
    std::vector<uint16> indices;
    for (uint32 row = 1; row < kShadowGridRows; ++row) {
        for (uint32 column = 1; column < kShadowGridColumns; ++column) {
            const uint16 corner = static_cast<uint16>(kShadowGridColumns * row + column);
            const uint16 above  = static_cast<uint16>(corner - kShadowGridColumns);
            indices.insert(indices.end(), {static_cast<uint16>(above - 1), corner, above, static_cast<uint16>(above - 1), static_cast<uint16>(corner - 1), corner});
        }
    }
    return indices;
}

rhi::BlendState AlphaBlend() {
    rhi::BlendState blend;
    blend.mEnable   = true;
    blend.mSrcColor = rhi::BlendFactor::SrcAlpha;
    blend.mDstColor = rhi::BlendFactor::InvSrcAlpha;
    blend.mSrcAlpha = rhi::BlendFactor::One;
    blend.mDstAlpha = rhi::BlendFactor::One;
    return blend;
}

rhi::BlendState AdditiveBlend() {
    rhi::BlendState blend;
    blend.mEnable   = true;
    blend.mSrcColor = rhi::BlendFactor::SrcAlpha;
    blend.mDstColor = rhi::BlendFactor::One;
    blend.mSrcAlpha = rhi::BlendFactor::Zero;
    blend.mDstAlpha = rhi::BlendFactor::One;
    return blend;
}

} // namespace

bool SceneResources::Init(rhi::Device* device, CanvasImageSource* images) {
    mDevice = device;
    mImages = images;
    mPipelines.clear();
    for (rhi::Sampler& sampler : mSamplers) {
        sampler = {};
    }
    const std::vector<uint16> patterns[] = {QuadIndices(), ShadowGridIndices()};
    static_assert(std::size(patterns) == static_cast<uint32>(scene3d::IndexPattern::Count));
    for (uint32 i = 0; i < std::size(patterns); ++i) {
        rhi::BufferDesc desc;
        desc.mSize   = static_cast<uint32>(patterns[i].size() * sizeof(uint16));
        desc.mBind   = rhi::BufferBind::Index;
        desc.mUsage  = rhi::BufferUsage::Static;
        mPatterns[i] = device->CreateBuffer(desc, patterns[i].data());
        if (!mPatterns[i].IsValid()) {
            return false;
        }
    }
    mDeviceThread = platform::CurrentThreadId();
    mStoreLap     = 0;
    return mMaterialStore.Init(device, device, kMaterialStoreBytes);
}

void SceneResources::Shutdown() {
    {
        const std::lock_guard<std::mutex> lock(mArenaMutex);
        for (StaticMeshArena* arena : mArenas) {
            for (uint32 chunk = 0; arena->IsUploaded() && mDevice && chunk < arena->GetChunkCount(); ++chunk) {
                mDevice->DestroyBuffer(arena->GetVertexBuffer(chunk));
                mDevice->DestroyBuffer(arena->GetIndexBuffer(chunk));
            }
            arena->DropBuffers();
        }
    }
    ReleaseDeferred();
    mMaterialStore.Shutdown();
    for (rhi::Buffer& pattern : mPatterns) {
        if (mDevice && pattern.IsValid()) {
            mDevice->DestroyBuffer(pattern);
        }
        pattern = {};
    }
    mPipelines.clear();
    for (rhi::Sampler& sampler : mSamplers) {
        sampler = {};
    }
    mDevice = nullptr;
    mImages = nullptr;
}

bool SceneResources::IsDeviceThread() const {
    return platform::CurrentThreadId() == mDeviceThread;
}

rhi::Sampler SceneResources::GetSampler(const scene3d::SamplerKey& key) {
    const uint32 index    = (key.mClampU ? 1u : 0u) | (key.mMagLinear ? 2u : 0u) | (key.mMinLinear ? 4u : 0u) | (key.mMipLinear ? 8u : 0u) | (key.mMipNone ? 16u : 0u) | (key.mClampV ? 32u : 0u);
    rhi::Sampler& sampler = mSamplers[index];
    if (!sampler.IsValid()) {
        rhi::SamplerDesc desc;
        desc.mMin      = key.mMinLinear ? rhi::Filter::Linear : rhi::Filter::Point;
        desc.mMag      = key.mMagLinear ? rhi::Filter::Linear : rhi::Filter::Point;
        desc.mMip      = key.mMipLinear ? rhi::Filter::Linear : rhi::Filter::Point;
        desc.mMipmaps  = !key.mMipNone;
        desc.mAddressU = key.mClampU ? rhi::Address::Clamp : rhi::Address::Wrap;
        desc.mAddressV = key.mClampV ? rhi::Address::Clamp : rhi::Address::Wrap;
        if (key.mMagLinear && key.mMinLinear && !key.mMipNone) {
            desc.mMaxAnisotropy = 16;
        }
        sampler = mDevice->CreateSampler(desc);
    }
    return sampler;
}

rhi::Pipeline SceneResources::GetPipeline(const scene3d::PipelineState& state) {
    // Прибавляемое светящееся не закрывает глубиной то, что рисуется после него
    const bool depthWrite = state.mDepthWrite && state.mBlend != BlendMode::Add;
    const uint32 bits     = (state.mBlend == BlendMode::Alpha ? 1u << 3 : 0u) | (state.mDepthTest ? 1u << 4 : 0u) | (depthWrite ? 1u << 5 : 0u) | (static_cast<uint32>(state.mDepthFunc) << 6) | (static_cast<uint32>(state.mCull) << 9) |
                        (static_cast<uint32>(state.mTopology) << 11) | (state.mLayoutId << 14) | (state.mDepthOnly ? 1u << 24 : 0u) | (state.mBlend == BlendMode::Add ? 1u << 25 : 0u) | (state.mRasterVariant << kRasterVariantShift);
    const uint64 key = bits | (static_cast<uint64>(state.mProgram.mId) << 32);
    const auto found = mPipelines.find(key);
    if (found != mPipelines.end()) {
        return found->second;
    }
    rhi::PipelineDesc desc;
    desc.mProgram = state.mProgram;
    desc.mLayout  = *state.mLayout;
    if (state.mBlend == BlendMode::Alpha) {
        desc.mBlend = AlphaBlend();
    } else if (state.mBlend == BlendMode::Add) {
        desc.mBlend = AdditiveBlend();
    }
    if (state.mDepthOnly) {
        desc.mBlend.mWriteMask = 0;
    }
    if (state.mRasterVariant != 0) {
        desc.mRaster = mRasterVariants[state.mRasterVariant];
    }
    desc.mDepth.mTest            = state.mDepthTest;
    desc.mDepth.mWrite           = depthWrite;
    desc.mDepth.mFunc            = state.mDepthFunc;
    desc.mRaster.mCull           = state.mCull;
    desc.mTopology               = state.mTopology;
    const rhi::Pipeline pipeline = mDevice->CreatePipeline(desc);
    mPipelines[key]              = pipeline;
    return pipeline;
}

// Варианты копятся, пока ползунки смещений двигаются; переполненная таблица
// сбрасывается вместе с кэшем конвейеров: устройство отдаёт прежние объекты по
// тем же описаниям
uint32 SceneResources::GetRasterVariant(const rhi::RasterState& raster) {
    if (raster.mDepthBias == 0 && raster.mSlopeBias == 0.0f && raster.mDepthClip) {
        return 0;
    }
    if (mRasterVariants.empty()) {
        mRasterVariants.emplace_back();
    }
    for (uint32 i = 1; i < mRasterVariants.size(); ++i) {
        const rhi::RasterState& known = mRasterVariants[i];
        if (known.mDepthBias == raster.mDepthBias && known.mSlopeBias == raster.mSlopeBias && known.mDepthClip == raster.mDepthClip) {
            return i;
        }
    }
    if (mRasterVariants.size() > kMaxRasterVariants) {
        mRasterVariants.resize(1);
        mPipelines.clear();
    }
    mRasterVariants.push_back(raster);
    return static_cast<uint32>(mRasterVariants.size() - 1);
}

bool SceneResources::StoreMaterial(const rhi::SceneMaterialConstants& block, scene3d::MaterialSlot& slot) {
    if (mStoreLap != 0 && mMaterialStore.WillRestart(sizeof(block))) {
        // Прежний буфер читают и отрисовки списков, ещё не вставленных в кадр
        DeferRelease(mMaterialStore.Detach());
        if (!mMaterialStore.Init(mDevice, mDevice, kMaterialStoreBytes)) {
            return false;
        }
    }
    if (mMaterialStore.WillRestart(sizeof(block))) {
        ++mStoreLap;
    }
    uint32 offset     = 0;
    uint8* const data = mMaterialStore.Map(sizeof(block), &offset);
    if (!data) {
        return false;
    }
    memcpy(data, &block, sizeof(block));
    mMaterialStore.Unmap();
    ++rhi::gFrameCounters.mConstantUploads;
    rhi::gFrameCounters.mConstantBytes += sizeof(block);
    slot.mOffset = offset;
    slot.mLap    = mStoreLap;
    return true;
}

void SceneResources::RegisterArena(StaticMeshArena* arena) {
    const std::lock_guard<std::mutex> lock(mArenaMutex);
    mArenas.push_back(arena);
}

void SceneResources::UnregisterArena(StaticMeshArena* arena) {
    const std::lock_guard<std::mutex> lock(mArenaMutex);
    mArenas.erase(std::remove(mArenas.begin(), mArenas.end(), arena), mArenas.end());
}

void SceneResources::ReleaseBuffer(rhi::Buffer buffer) {
    if (!buffer.IsValid()) {
        return;
    }
    if (IsDeviceThread()) {
        if (mDevice) {
            mDevice->DestroyBuffer(buffer);
        }
        return;
    }
    DeferRelease(buffer);
}

void SceneResources::DeferRelease(rhi::Buffer buffer) {
    const std::lock_guard<std::mutex> lock(mArenaMutex);
    mDeferredBuffers.push_back(buffer);
}

void SceneResources::VisitArenasWithPendingCopies(void (*visit)(StaticMeshArena& arena)) {
    const std::lock_guard<std::mutex> lock(mArenaMutex);
    for (StaticMeshArena* arena : mArenas) {
        if (arena->TakeCopiesPending()) {
            visit(*arena);
        }
    }
}

void SceneResources::ReleaseDeferred() {
    std::vector<rhi::Buffer> buffers;
    {
        const std::lock_guard<std::mutex> lock(mArenaMutex);
        buffers.swap(mDeferredBuffers);
    }
    for (const rhi::Buffer buffer : buffers) {
        if (mDevice) {
            mDevice->DestroyBuffer(buffer);
        }
    }
}
