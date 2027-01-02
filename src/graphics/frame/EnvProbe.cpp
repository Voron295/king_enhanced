#include "graphics/frame/EnvProbe.h"

#include "core/Log.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/rhi/FrameCounters.h"
#include "platform/Platform.h"

#include <algorithm>
#include <cmath>
#include <cstring>

EnvProbe gEnvProbe;

namespace {

constexpr float kPi = 3.14159265f;
// Огонь ближе к точке съёмки не берётся, м
constexpr float kMinLightDistance = 0.5f;
// Ближе этого угол огня для энергии не растёт: проезжающая рядом фара иначе
// вытеснила бы остальные огни, м (kEnvLightNearDistance шейдера)
constexpr float kNearLightDistance = 5.0f;
// Огонь тусклее этого не берётся
constexpr float kMinLightRadiance = 0.001f;
// Огни круга ближе друг к другу - один огонь, попавший в несколько граней, м
constexpr float kSameLightDistance = 0.05f;
// Мягкая граница перед началом дальнего слоя - эта его доля
constexpr float kFarSoftShare = 0.1f;

uint32 MipCount(uint32 size) {
    uint32 levels = 1;
    while ((size >> levels) > 0) {
        ++levels;
    }
    return levels;
}

uint32 FilteredLevels(uint32 size) {
    uint32 levels = 1;
    while ((size >> levels) >= EnvProbe::kMinFilteredSize && levels < EnvProbe::kMaxFilteredLevels) {
        ++levels;
    }
    return levels;
}

// Шероховатость уровня куба чтения: EnvMipRoughness шейдера
float LevelRoughness(uint32 level, uint32 maxLevel) {
    const float t = maxLevel > 0 ? static_cast<float>(level) / static_cast<float>(maxLevel) : 0.0f;
    return t * t;
}

} // namespace

bool EnvProbe::Init(rhi::Device* device) {
    mDevice = device;
    rhi::PipelineDesc desc;
    desc.mProgram = device->CreateProgram(rhi::ProgramId::EnvProbeTransfer);
    if (desc.mProgram.IsValid()) {
        mTransferPipeline = device->CreatePipeline(desc);
    }
    desc.mProgram = device->CreateProgram(rhi::ProgramId::EnvProbeFilter);
    if (desc.mProgram.IsValid()) {
        mFilterPipeline = device->CreatePipeline(desc);
    }
    desc.mProgram = device->CreateProgram(rhi::ProgramId::EnvProbeFarSplit);
    if (desc.mProgram.IsValid()) {
        mFarSplitPipeline = device->CreatePipeline(desc);
    }
    desc.mProgram = device->CreateProgram(rhi::ProgramId::EnvProbeFarFill);
    if (desc.mProgram.IsValid()) {
        mFarFillPipeline = device->CreatePipeline(desc);
    }
    if (!mFarSplitPipeline.IsValid() || !mFarFillPipeline.IsValid()) {
        DebugLog("Reflections: far cube programs are unavailable, misses take the cube along the ray");
    }
    rhi::BufferDesc buffer;
    buffer.mSize           = sizeof(rhi::EnvFilterConstants);
    buffer.mBind           = rhi::BufferBind::Constant;
    buffer.mUsage          = rhi::BufferUsage::Dynamic;
    mFilterConstants       = device->CreateBuffer(buffer, nullptr);
    buffer.mSize           = sizeof(rhi::EnvReflectLightConstants);
    mReflectLightConstants = device->CreateBuffer(buffer, nullptr);
    rhi::SamplerDesc point;
    point.mMin     = rhi::Filter::Point;
    point.mMag     = rhi::Filter::Point;
    point.mMip     = rhi::Filter::Point;
    point.mMipmaps = false;
    mPointSampler  = device->CreateSampler(point);
    rhi::SamplerDesc linear;
    mCubeSampler = device->CreateSampler(linear);
    if (!mTransferPipeline.IsValid() || !mFilterPipeline.IsValid() || !mFilterConstants.IsValid() || !mReflectLightConstants.IsValid() || !mPointSampler.IsValid() || !mCubeSampler.IsValid()) {
        DebugLog("Reflections: environment probe programs are unavailable, reflections are off");
        Shutdown();
        return false;
    }
    return true;
}

void EnvProbe::Shutdown() {
    Release();
    if (mDevice && mFilterConstants.IsValid()) {
        mDevice->DestroyBuffer(mFilterConstants);
    }
    if (mDevice && mReflectLightConstants.IsValid()) {
        mDevice->DestroyBuffer(mReflectLightConstants);
    }
    mDevice                = nullptr;
    mFailedSize            = 0;
    mTransferPipeline      = {};
    mFilterPipeline        = {};
    mFarSplitPipeline      = {};
    mFarFillPipeline       = {};
    mFilterConstants       = {};
    mReflectLightConstants = {};
    mPointSampler          = {};
    mCubeSampler           = {};
}

bool EnvProbe::Prepare(uint32 size) {
    if (!mDevice || !IsAvailable() || size == 0 || size == mFailedSize) {
        return false;
    }
    if (mFaceTarget.IsValid() && mSize == size) {
        return true;
    }
    Release();
    mCaptureLevels = MipCount(size);
    mLevels        = FilteredLevels(size);
    rhi::TextureDesc desc;
    desc.mWidth     = size;
    desc.mHeight    = size;
    desc.mFormat    = rhi::Format::RGBA16F;
    desc.mFlags     = rhi::kTextureSampled | rhi::kTextureRenderTarget | rhi::kTextureGenerateMips;
    desc.mType      = rhi::TextureType::Cube;
    desc.mMipLevels = mCaptureLevels;
    mCaptureCube    = mDevice->CreateTexture(desc);
    desc.mMipLevels = mLevels;
    mCube           = mDevice->CreateTexture(desc);
    bool ok         = mCaptureCube.IsValid() && mCube.IsValid();
    for (uint32 face = 0; face < kFaces && ok; ++face) {
        rhi::RenderTargetDesc target;
        target.mColor[0]    = rhi::TargetAttachment(mCaptureCube, static_cast<uint16>(face));
        mCaptureFaces[face] = mDevice->CreateRenderTarget(target);
        ok                  = mCaptureFaces[face].IsValid();
        for (uint32 level = 0; level < mLevels && ok; ++level) {
            target.mColor[0]          = rhi::TargetAttachment(mCube, static_cast<uint16>(face), static_cast<uint8>(level));
            mCubeTargets[level][face] = mDevice->CreateRenderTarget(target);
            ok                        = mCubeTargets[level][face].IsValid();
        }
    }
    rhi::TextureDesc face;
    face.mWidth  = size;
    face.mHeight = size;
    face.mFormat = rhi::Format::RGBA8;
    face.mFlags  = rhi::kTextureSampled | rhi::kTextureRenderTarget;
    mFaceColor   = mDevice->CreateTexture(face);
    face.mFormat = rhi::Format::D32F;
    face.mFlags  = rhi::kTextureSampled | rhi::kTextureDepth;
    mFaceDepth   = mDevice->CreateTexture(face);
    if (ok && mFaceColor.IsValid() && mFaceDepth.IsValid()) {
        rhi::RenderTargetDesc target;
        target.mColor[0] = mFaceColor;
        target.mDepth    = mFaceDepth;
        mFaceTarget      = mDevice->CreateRenderTarget(target);
    }
    if (!mFaceTarget.IsValid()) {
        DebugLog("Reflections: environment cube %ux%u was not created", size, size);
        Release();
        mFailedSize = size;
        return false;
    }
    mSize       = size;
    mFailedSize = 0;
    return true;
}

void EnvProbe::Release() {
    if (mDevice) {
        auto destroyTarget = [this](rhi::RenderTarget& target) {
            if (target.IsValid()) {
                mDevice->DestroyRenderTarget(target);
            }
            target = {};
        };
        for (rhi::RenderTarget& target : mCaptureFaces) {
            destroyTarget(target);
        }
        for (auto& level : mCubeTargets) {
            for (rhi::RenderTarget& target : level) {
                destroyTarget(target);
            }
        }
        destroyTarget(mFaceTarget);
        for (rhi::Texture* texture : {&mCaptureCube, &mCube, &mFaceColor, &mFaceDepth}) {
            if (texture->IsValid()) {
                mDevice->DestroyTexture(*texture);
            }
            *texture = {};
        }
    }
    ReleaseFar();
    mFarFailed     = false;
    mFaceTarget    = {};
    mSize          = 0;
    mCaptureLevels = 0;
    mLevels        = 0;
    mCapture       = {};
    mCycleLights.clear();
    mReflectLights = {};
}

bool EnvProbe::PrepareFar() {
    if (mFarCube.IsValid()) {
        return true;
    }
    if (mFarFailed || !mFarSplitPipeline.IsValid() || !mFarFillPipeline.IsValid() || mSize == 0) {
        return false;
    }
    rhi::TextureDesc desc;
    desc.mWidth     = mSize;
    desc.mHeight    = mSize;
    desc.mFormat    = rhi::Format::RGBA16F;
    desc.mFlags     = rhi::kTextureSampled | rhi::kTextureRenderTarget | rhi::kTextureGenerateMips;
    desc.mType      = rhi::TextureType::Cube;
    desc.mMipLevels = mCaptureLevels;
    mFarMask        = mDevice->CreateTexture(desc);
    mFarSource      = mDevice->CreateTexture(desc);
    desc.mMipLevels = mLevels;
    mFarCube        = mDevice->CreateTexture(desc);
    bool ok         = mFarMask.IsValid() && mFarSource.IsValid() && mFarCube.IsValid();
    for (uint32 face = 0; face < kFaces && ok; ++face) {
        rhi::RenderTargetDesc target;
        target.mColor[0]      = rhi::TargetAttachment(mFarMask, static_cast<uint16>(face));
        mFarMaskFaces[face]   = mDevice->CreateRenderTarget(target);
        target.mColor[0]      = rhi::TargetAttachment(mFarSource, static_cast<uint16>(face));
        mFarSourceFaces[face] = mDevice->CreateRenderTarget(target);
        ok                    = mFarMaskFaces[face].IsValid() && mFarSourceFaces[face].IsValid();
        for (uint32 level = 0; level < mLevels && ok; ++level) {
            target.mColor[0]         = rhi::TargetAttachment(mFarCube, static_cast<uint16>(face), static_cast<uint8>(level));
            mFarTargets[level][face] = mDevice->CreateRenderTarget(target);
            ok                       = mFarTargets[level][face].IsValid();
        }
    }
    if (!ok) {
        DebugLog("Reflections: far cube %ux%u was not created", mSize, mSize);
        ReleaseFar();
        mFarFailed = true;
        return false;
    }
    return true;
}

void EnvProbe::ReleaseFar() {
    if (mDevice) {
        auto destroyTarget = [this](rhi::RenderTarget& target) {
            if (target.IsValid()) {
                mDevice->DestroyRenderTarget(target);
            }
            target = {};
        };
        for (uint32 face = 0; face < kFaces; ++face) {
            destroyTarget(mFarMaskFaces[face]);
            destroyTarget(mFarSourceFaces[face]);
        }
        for (auto& level : mFarTargets) {
            for (rhi::RenderTarget& target : level) {
                destroyTarget(target);
            }
        }
        for (rhi::Texture* texture : {&mFarMask, &mFarSource, &mFarCube}) {
            if (texture->IsValid()) {
                mDevice->DestroyTexture(*texture);
            }
            *texture = {};
        }
    }
    mFarPending        = false;
    mFarPendingSamples = 0;
    mFarPendingCapture = {};
    mFarCapture        = {};
}

uint32 EnvProbe::GatherLights(const EnvFaceLights& lights) {
    mFaceLights.clear();
    for (uint32 i = 0; i < lights.mCount; ++i) {
        const EnvProbeLight& light = lights.mLights[i];
        const float distance       = static_cast<float>((light.mPosition - lights.mOrigin).Length());
        if (!(distance >= kMinLightDistance && distance <= lights.mFarPlane)) {
            continue;
        }
        const float peak = std::max({light.mColor[0], light.mColor[1], light.mColor[2]});
        if (!(peak > kMinLightRadiance)) {
            continue;
        }
        const float angle = std::atan(light.mRadius / std::max(distance, kNearLightDistance));
        PlacedLight placed;
        placed.mPosition = light.mPosition;
        placed.mRadius   = light.mRadius;
        for (uint32 k = 0; k < 3; ++k) {
            placed.mColor[k] = light.mColor[k];
        }
        placed.mOcclusion = light.mOcclusionBias + light.mOcclusionShare * distance;
        placed.mEnergy    = peak * angle * angle;
        mFaceLights.push_back(placed);
    }
    const uint32 count = std::min(static_cast<uint32>(mFaceLights.size()), lights.mMaxLights);
    std::partial_sort(mFaceLights.begin(), mFaceLights.begin() + count, mFaceLights.end(), [](const PlacedLight& a, const PlacedLight& b) { return a.mEnergy > b.mEnergy; });
    mCycleLights.insert(mCycleLights.end(), mFaceLights.begin(), mFaceLights.begin() + count);
    return count;
}

uint32 EnvProbe::StoreFace(uint32 face, float depthScale, float depthBias, const EnvFaceLights& lights) {
    if (!mFaceTarget.IsValid() || face >= kFaces) {
        return 0;
    }
    if (face == 0) {
        mCycleLights.clear();
    }
    uint32 lightCount = 0;
    if (lights.mCount > 0 && lights.mMaxLights > 0) {
        const uint64 start = platform::PerfCounter();
        lightCount         = GatherLights(lights);
        rhi::gFrameCounters.mEnv.mLightTicks += platform::PerfCounter() - start;
    }
    rhi::EnvFilterConstants c {};
    c.face[0]  = static_cast<int32>(face);
    c.depth[0] = depthScale;
    c.depth[1] = depthBias;
    if (!UploadFilterConstants(c)) {
        return 0;
    }
    DrawFace(mTransferPipeline, mCaptureFaces[face], mSize, {mFaceColor, rhi::Texture {}, mFaceDepth, rhi::Texture {}});
    return lightCount;
}

bool EnvProbe::UploadFilterConstants(const rhi::EnvFilterConstants& constants) {
    void* const mapped = mDevice->MapBuffer(mFilterConstants, 0, sizeof(rhi::EnvFilterConstants), rhi::MapMode::Discard);
    if (!mapped) {
        return false;
    }
    memcpy(mapped, &constants, sizeof(constants));
    mDevice->UnmapBuffer(mFilterConstants);
    return true;
}

void EnvProbe::DrawFace(rhi::Pipeline pipeline, rhi::RenderTarget target, uint32 extent, const rhi::Texture (&textures)[4]) {
    OffscreenView view;
    view.mTarget = target;
    view.mWidth  = extent;
    view.mHeight = extent;
    view.mClear  = OffscreenView::Clear::Overwrite;
    gFrameRenderer.BeginOffscreenView(view);
    mDevice->SetPipeline(pipeline);
    mDevice->SetConstantBuffer(rhi::kStagePixel, 0, mFilterConstants, 0, 0);
    // Плоские цели грани - по текселю, кубы - линейно с мипами
    const rhi::Sampler samplers[4] = {mPointSampler, mCubeSampler, mPointSampler, mCubeSampler};
    mDevice->SetTextures(0, 4, textures);
    mDevice->SetSamplers(0, 4, samplers);
    ++rhi::gFrameCounters.mDraws2D;
    mDevice->Draw(3, 0);
    const rhi::Texture none[4];
    mDevice->SetTextures(0, 4, none);
    gFrameRenderer.EndOffscreenView();
}

void EnvProbe::FilterFace(rhi::Texture source, rhi::RenderTarget (&targets)[kMaxFilteredLevels][kFaces], uint32 level, uint32 face, uint32 samples) {
    const float side = static_cast<float>(mSize);
    rhi::EnvFilterConstants c {};
    c.face[0]   = static_cast<int32>(face);
    c.face[1]   = level == 0 ? 0 : static_cast<int32>(samples);
    c.params[0] = static_cast<float>(level);
    c.params[1] = LevelRoughness(level, mLevels - 1);
    c.params[2] = 4.0f * kPi / (static_cast<float>(kFaces) * side * side);
    c.params[3] = static_cast<float>(mCaptureLevels - 1);
    if (UploadFilterConstants(c)) {
        DrawFace(mFilterPipeline, targets[level][face], std::max(mSize >> level, 1u), {rhi::Texture {}, source, rhi::Texture {}, rhi::Texture {}});
    }
}

void EnvProbe::Complete(const EnvProbeCapture& capture, uint32 samples) {
    if (!mFaceTarget.IsValid()) {
        return;
    }
    const uint32 clamped = std::min(samples, kMaxFilterSamples);
    // Без префильтра уровни куба чтения - усреднение 2x2 его же уровня 0
    if (clamped == 0) {
        mDevice->CopyTexture(mCube, mCaptureCube);
        mDevice->GenerateMips(mCube);
    } else {
        mDevice->GenerateMips(mCaptureCube);
        for (uint32 level = 0; level < mLevels; ++level) {
            for (uint32 face = 0; face < kFaces; ++face) {
                FilterFace(mCaptureCube, mCubeTargets, level, face, clamped);
            }
        }
    }
    mCapture        = capture;
    mCapture.mValid = true;
    StoreReflectLights();

    // До своего префильтра читается дальний куб прошлого круга
    mFarPending = false;
    if (!(capture.mFarStart > 0.0f) || !PrepareFar()) {
        mFarCapture = {};
        return;
    }
    BuildFarSource(capture.mFarStart);
    if (clamped == 0) {
        mDevice->CopyTexture(mFarCube, mFarSource);
        mDevice->GenerateMips(mFarCube);
        mFarCapture = mCapture;
        return;
    }
    mFarPending        = true;
    mFarPendingSamples = clamped;
    mFarPendingCapture = mCapture;
}

void EnvProbe::BuildFarSource(float farStart) {
    rhi::EnvFilterConstants c {};
    c.farSplit[0] = farStart;
    c.farSplit[1] = 1.0f / (farStart * kFarSoftShare);
    for (uint32 face = 0; face < kFaces; ++face) {
        c.face[0] = static_cast<int32>(face);
        if (UploadFilterConstants(c)) {
            DrawFace(mFarSplitPipeline, mFarMaskFaces[face], mSize, {rhi::Texture {}, mCaptureCube, rhi::Texture {}, rhi::Texture {}});
        }
    }
    mDevice->GenerateMips(mFarMask);
    c           = {};
    c.params[3] = static_cast<float>(mCaptureLevels - 1);
    for (uint32 face = 0; face < kFaces; ++face) {
        c.face[0] = static_cast<int32>(face);
        if (UploadFilterConstants(c)) {
            DrawFace(mFarFillPipeline, mFarSourceFaces[face], mSize, {rhi::Texture {}, mFarMask, rhi::Texture {}, mCaptureCube});
        }
    }
}

bool EnvProbe::FilterPendingFar() {
    if (!mFarPending) {
        return false;
    }
    mFarPending = false;
    if (!mFarCube.IsValid()) {
        return false;
    }
    mDevice->GenerateMips(mFarSource);
    for (uint32 level = 0; level < mLevels; ++level) {
        for (uint32 face = 0; face < kFaces; ++face) {
            FilterFace(mFarSource, mFarTargets, level, face, mFarPendingSamples);
        }
    }
    mFarCapture = mFarPendingCapture;
    return true;
}

void EnvProbe::StoreReflectLights() {
    std::sort(mCycleLights.begin(), mCycleLights.end(), [](const PlacedLight& a, const PlacedLight& b) { return a.mEnergy > b.mEnergy; });
    rhi::EnvReflectLightConstants& c = mReflectLights;
    c                                = {};
    uint32 count                     = 0;
    for (const PlacedLight& light : mCycleLights) {
        if (count == rhi::kEnvMaxReflectLights) {
            break;
        }
        const bool repeated = std::any_of(c.position, c.position + count, [&](const float* p) {
            const Vector3 placed {p[0], p[1], p[2]};
            return (placed - light.mPosition).LengthSq() < kSameLightDistance * kSameLightDistance;
        });
        if (repeated) {
            continue;
        }
        c.position[count][0] = light.mPosition.x;
        c.position[count][1] = light.mPosition.y;
        c.position[count][2] = light.mPosition.z;
        c.position[count][3] = light.mRadius;
        c.color[count][0]    = light.mColor[0];
        c.color[count][1]    = light.mColor[1];
        c.color[count][2]    = light.mColor[2];
        c.color[count][3]    = light.mOcclusion;
        ++count;
    }
    c.count[0] = static_cast<int32>(count);
    mCycleLights.clear();
    void* const mapped = mDevice->MapBuffer(mReflectLightConstants, 0, sizeof(rhi::EnvReflectLightConstants), rhi::MapMode::Discard);
    if (!mapped) {
        c = {};
        return;
    }
    memcpy(mapped, &c, sizeof(c));
    mDevice->UnmapBuffer(mReflectLightConstants);
}
