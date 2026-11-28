#include "graphics/frame/ShadowMaps.h"

#include "core/Log.h"
#include "graphics/scene3d/Scene3D.h"

#include <algorithm>
#include <cmath>
#include <cstring>

ShadowMaps gShadowMaps;

namespace {

using Matrix4 = double[4][4];

void ToDouble(const RenderMatrix& m, Matrix4& out) {
    const float* const src = &m._11;
    for (uint32 i = 0; i < 16; ++i) {
        out[i / 4][i % 4] = src[i];
    }
}

void Multiply(const Matrix4& a, const Matrix4& b, Matrix4& out) {
    for (uint32 r = 0; r < 4; ++r) {
        for (uint32 c = 0; c < 4; ++c) {
            out[r][c] = a[r][0] * b[0][c] + a[r][1] * b[1][c] + a[r][2] * b[2][c] + a[r][3] * b[3][c];
        }
    }
}

// Гаусс - Жордан с выбором главного элемента; false - матрица вырождена
bool Invert(const Matrix4& in, Matrix4& out) {
    double work[4][8];
    for (uint32 r = 0; r < 4; ++r) {
        for (uint32 c = 0; c < 4; ++c) {
            work[r][c]     = in[r][c];
            work[r][c + 4] = r == c ? 1.0 : 0.0;
        }
    }
    for (uint32 c = 0; c < 4; ++c) {
        uint32 pivot = c;
        for (uint32 r = c + 1; r < 4; ++r) {
            if (std::fabs(work[r][c]) > std::fabs(work[pivot][c])) {
                pivot = r;
            }
        }
        if (std::fabs(work[pivot][c]) < 1.0e-12) {
            return false;
        }
        if (pivot != c) {
            for (uint32 k = 0; k < 8; ++k) {
                std::swap(work[c][k], work[pivot][k]);
            }
        }
        const double scale = 1.0 / work[c][c];
        for (uint32 k = 0; k < 8; ++k) {
            work[c][k] *= scale;
        }
        for (uint32 r = 0; r < 4; ++r) {
            if (r == c || work[r][c] == 0.0) {
                continue;
            }
            const double factor = work[r][c];
            for (uint32 k = 0; k < 8; ++k) {
                work[r][k] -= factor * work[c][k];
            }
        }
    }
    for (uint32 r = 0; r < 4; ++r) {
        for (uint32 c = 0; c < 4; ++c) {
            out[r][c] = work[r][c + 4];
        }
    }
    return true;
}

} // namespace

bool ShadowMaps::Init(rhi::Device* device) {
    mDevice = device;
    rhi::SamplerDesc sampler;
    sampler.mMin         = rhi::Filter::Linear;
    sampler.mMag         = rhi::Filter::Linear;
    sampler.mMip         = rhi::Filter::Point;
    sampler.mMipmaps     = false;
    sampler.mCompare     = true;
    sampler.mCompareFunc = rhi::CompareFunc::LessEqual;
    mCompareSampler      = device->CreateSampler(sampler);
    rhi::BufferDesc buffer;
    buffer.mSize  = sizeof(rhi::ShadowConstants);
    buffer.mBind  = rhi::BufferBind::Constant;
    buffer.mUsage = rhi::BufferUsage::Dynamic;
    mConstants    = device->CreateBuffer(buffer, nullptr);
    rhi::TextureDesc empty;
    empty.mWidth   = 4;
    empty.mHeight  = 4;
    empty.mFormat  = rhi::Format::D32F;
    empty.mFlags   = rhi::kTextureSampled | rhi::kTextureDepth;
    mEmptyAtlas    = device->CreateTexture(empty);
    empty.mType    = rhi::TextureType::Tex2DArray;
    mEmptyCascades = device->CreateTexture(empty);
    mViewCount     = 0;
    return mCompareSampler.IsValid() && mConstants.IsValid() && mEmptyAtlas.IsValid() && mEmptyCascades.IsValid();
}

void ShadowMaps::Shutdown() {
    ReleaseAtlas();
    ReleaseCascades();
    if (mDevice) {
        if (mConstants.IsValid()) {
            mDevice->DestroyBuffer(mConstants);
        }
        for (rhi::Texture* texture : {&mEmptyAtlas, &mEmptyCascades}) {
            if (texture->IsValid()) {
                mDevice->DestroyTexture(*texture);
            }
        }
    }
    mDevice         = nullptr;
    mConstants      = {};
    mEmptyAtlas     = {};
    mEmptyCascades  = {};
    mCascadeFrame   = {};
    mCompareSampler = {};
    mViewCount      = 0;
}

void ShadowMaps::ReleaseAtlas() {
    if (mDevice) {
        if (mAtlasTarget.IsValid()) {
            mDevice->DestroyRenderTarget(mAtlasTarget);
        }
        if (mAtlas.IsValid()) {
            mDevice->DestroyTexture(mAtlas);
        }
    }
    mAtlasTarget = {};
    mAtlas       = {};
    mAtlasSize   = 0;
}

bool ShadowMaps::PrepareAtlas() {
    if (!mDevice) {
        return false;
    }
    const uint32 size = gShadowSettings.Active().atlasSize;
    if (mAtlasTarget.IsValid() && mAtlasSize == size) {
        return true;
    }
    ReleaseAtlas();
    rhi::TextureDesc desc;
    desc.mWidth  = size;
    desc.mHeight = size;
    desc.mFormat = rhi::Format::D32F;
    desc.mFlags  = rhi::kTextureSampled | rhi::kTextureDepth;
    mAtlas       = mDevice->CreateTexture(desc);
    if (mAtlas.IsValid()) {
        rhi::RenderTargetDesc target;
        target.mDepth = mAtlas;
        mAtlasTarget  = mDevice->CreateRenderTarget(target);
    }
    if (!mAtlasTarget.IsValid()) {
        DebugLog("Shadows: atlas %ux%u was not created", size, size);
        ReleaseAtlas();
        return false;
    }
    mAtlasSize = size;
    ++mGeneration;
    return true;
}

void ShadowMaps::ReleaseCascades() {
    if (mDevice) {
        for (rhi::RenderTarget& target : mCascadeTargets) {
            if (target.IsValid()) {
                mDevice->DestroyRenderTarget(target);
            }
        }
        if (mCascades.IsValid()) {
            mDevice->DestroyTexture(mCascades);
        }
    }
    for (rhi::RenderTarget& target : mCascadeTargets) {
        target = {};
    }
    mCascades            = {};
    mCascadeLayers       = 0;
    mCascadeSize         = 0;
    mCascadeFrame.mCount = 0;
}

bool ShadowMaps::PrepareCascades(uint32 count, uint32 size) {
    if (!mDevice || count == 0 || count > rhi::kShadowMaxCascades) {
        return false;
    }
    if (mCascades.IsValid() && mCascadeLayers == count && mCascadeSize == size) {
        return true;
    }
    ReleaseCascades();
    rhi::TextureDesc desc;
    desc.mWidth  = size;
    desc.mHeight = size;
    desc.mFormat = rhi::Format::D32F;
    desc.mFlags  = rhi::kTextureSampled | rhi::kTextureDepth;
    desc.mType   = rhi::TextureType::Tex2DArray;
    desc.mLayers = count;
    mCascades    = mDevice->CreateTexture(desc);
    bool ok      = mCascades.IsValid();
    for (uint32 layer = 0; ok && layer < count; ++layer) {
        rhi::RenderTargetDesc target;
        target.mDepth          = rhi::TargetAttachment(mCascades, static_cast<uint16>(layer));
        mCascadeTargets[layer] = mDevice->CreateRenderTarget(target);
        ok                     = mCascadeTargets[layer].IsValid();
    }
    if (!ok) {
        DebugLog("Shadows: cascades %u x %ux%u were not created", count, size, size);
        ReleaseCascades();
        return false;
    }
    mCascadeLayers = count;
    mCascadeSize   = size;
    ++mCascadeGeneration;
    return true;
}

Rect ShadowMaps::PlayerBeamRegion(uint32 side) const {
    const int32 cell = static_cast<int32>(mAtlasSize / kGridCells);
    const int32 left = static_cast<int32>(side) * 2 * cell;
    return {left, 0, left + 2 * cell, cell};
}

int32 ShadowMaps::AllocateShared(bool fullCell) {
    const auto cellBits = [this](uint32 cell) { return (mSharedMask >> (cell * 2)) & 3u; };
    if (!fullCell) {
        for (uint32 cell = 0; cell < kSharedCells; ++cell) {
            const uint32 bits = cellBits(cell);
            if (bits == 1u || bits == 2u) {
                const uint32 strip = cell * 2 + (bits == 1u ? 1u : 0u);
                mSharedMask |= 1u << strip;
                return static_cast<int32>(strip);
            }
        }
    }
    for (uint32 cell = 0; cell < kSharedCells; ++cell) {
        if (cellBits(cell) == 0u) {
            mSharedMask |= (fullCell ? 3u : 1u) << (cell * 2);
            return static_cast<int32>(cell * 2);
        }
    }
    return -1;
}

void ShadowMaps::FreeShared(int32 strip, bool fullCell) {
    if (strip < 0 || strip >= static_cast<int32>(kStrips)) {
        return;
    }
    mSharedMask &= ~((fullCell ? 3u : 1u) << static_cast<uint32>(fullCell ? strip & ~1 : strip));
}

Rect ShadowMaps::SharedRegion(int32 strip, bool fullCell) const {
    if (strip < 0 || strip >= static_cast<int32>(kStrips)) {
        return {};
    }
    const int32 size = static_cast<int32>(mAtlasSize / kGridCells);
    const int32 cell = strip / 2;
    const int32 left = (cell % static_cast<int32>(kGridCells)) * size;
    const int32 top  = (1 + cell / static_cast<int32>(kGridCells)) * size;
    if (fullCell) {
        return {left, top, left + size, top + size};
    }
    const int32 half     = size / 2;
    const int32 stripTop = top + (strip % 2) * half;
    return {left, stripTop, left + size, stripTop + half};
}

void ShadowMaps::BeginFrame() {
    mViewCount           = 0;
    mCascadeFrame.mCount = 0;
}

int32 ShadowMaps::AddView(const ShadowMapView& view) {
    if (mViewCount >= rhi::kShadowMaxViews || mAtlasSize == 0) {
        return -1;
    }
    mViews[mViewCount] = view;
    return static_cast<int32>(mViewCount++);
}

// Точка мира -> клип вида -> пиксель кадра во вьюпорте -> участок цели -> uv
void ShadowMaps::WorldToTarget(const RenderMatrix& view, const RenderMatrix& projection, const Rect& viewport, uint32 frameWidth, uint32 frameHeight, const Rect& region, uint32 targetSize, double (&out)[4][4]) {
    Matrix4 viewMatrix;
    Matrix4 projMatrix;
    ToDouble(view, viewMatrix);
    ToDouble(projection, projMatrix);
    const double target = static_cast<double>(std::max(targetSize, 1u));
    const double scaleX = static_cast<double>(region.right - region.left) / static_cast<double>(std::max(frameWidth, 1u));
    const double scaleY = static_cast<double>(region.bottom - region.top) / static_cast<double>(std::max(frameHeight, 1u));
    const double vpX    = viewport.left;
    const double vpY    = viewport.top;
    const double vpW    = viewport.right - viewport.left;
    const double vpH    = viewport.bottom - viewport.top;
    Matrix4 toTarget    = {};
    toTarget[0][0]      = 0.5 * vpW * scaleX / target;
    toTarget[1][1]      = -0.5 * vpH * scaleY / target;
    toTarget[2][2]      = 1.0;
    toTarget[3][0]      = (region.left + (vpX + 0.5 * vpW) * scaleX) / target;
    toTarget[3][1]      = (region.top + (vpY + 0.5 * vpH) * scaleY) / target;
    toTarget[3][3]      = 1.0;
    Matrix4 viewProj;
    Multiply(viewMatrix, projMatrix, viewProj);
    Multiply(viewProj, toTarget, out);
}

int32 ShadowMaps::AddView(const RenderMatrix& view, const RenderMatrix& projection, const Rect& viewport, uint32 frameWidth, uint32 frameHeight, const Rect& region, float nearPlane, float farPlane) {
    if (mViewCount >= rhi::kShadowMaxViews || mAtlasSize == 0 || frameWidth == 0 || frameHeight == 0) {
        return -1;
    }
    ShadowMapView& entry = mViews[mViewCount];
    WorldToTarget(view, projection, viewport, frameWidth, frameHeight, region, mAtlasSize, entry.mWorldToAtlas);
    entry.mRegion = region;
    entry.mNear   = nearPlane;
    entry.mFar    = farPlane;
    return static_cast<int32>(mViewCount++);
}

void ShadowMaps::Upload(const RenderMatrix& mainView, bool valid) {
    if (!mDevice || !mConstants.IsValid()) {
        return;
    }
    rhi::ShadowConstants c {};
    const ShadowPreset& preset = gShadowSettings.Active();
    Matrix4 viewMatrix;
    Matrix4 viewToWorld;
    ToDouble(mainView, viewMatrix);
    const bool inverted = valid && Invert(viewMatrix, viewToWorld);
    const uint32 count  = inverted ? mViewCount : 0;
    const double atlas  = mAtlasSize ? static_cast<double>(mAtlasSize) : 1.0;
    for (uint32 i = 0; i < count; ++i) {
        const ShadowMapView& view = mViews[i];
        Matrix4 final;
        Multiply(viewToWorld, view.mWorldToAtlas, final);
        for (uint32 r = 0; r < 4; ++r) {
            for (uint32 k = 0; k < 4; ++k) {
                c.matrix[i][r][k] = static_cast<float>(final[r][k]);
            }
        }
        c.rect[i][0] = static_cast<float>(view.mRegion.left / atlas);
        c.rect[i][1] = static_cast<float>(view.mRegion.top / atlas);
        c.rect[i][2] = static_cast<float>(view.mRegion.right / atlas);
        c.rect[i][3] = static_cast<float>(view.mRegion.bottom / atlas);
    }
    c.params[0]           = static_cast<float>(1.0 / atlas);
    c.params[1]           = static_cast<float>(preset.filter);
    c.params[2]           = preset.pcfRadius;
    const CascadeFrame& f = mCascadeFrame;
    const uint32 cascades = inverted && mCascades.IsValid() ? std::min(f.mCount, mCascadeLayers) : 0;
    for (uint32 i = 0; i < cascades; ++i) {
        Matrix4 final;
        Multiply(viewToWorld, f.mViews[i].mWorldToLayer, final);
        for (uint32 r = 0; r < 4; ++r) {
            for (uint32 k = 0; k < 4; ++k) {
                c.cascadeMatrix[i][r][k] = static_cast<float>(final[r][k]);
            }
        }
        c.cascadeSplit[i] = f.mViews[i].mSplit;
        c.cascadeTexel[i] = f.mViews[i].mTexel;
        const double* p   = f.mViews[i].mCenter;
        for (uint32 k = 0; k < 3; ++k) {
            c.cascadeCenter[i][k] = static_cast<float>(p[0] * viewMatrix[0][k] + p[1] * viewMatrix[1][k] + p[2] * viewMatrix[2][k] + viewMatrix[3][k]);
        }
    }
    c.cascadeParams[0] = static_cast<float>(cascades);
    c.cascadeParams[1] = f.mBlend;
    c.cascadeParams[2] = mCascadeSize ? 1.0f / static_cast<float>(mCascadeSize) : 1.0f;
    c.cascadeParams[3] = f.mSpheres ? 1.0f : 0.0f;
    c.cascadePcf[0]    = static_cast<float>(f.mFilter);
    c.cascadePcf[1]    = f.mPcfRadius;
    c.cascadePcf[2]    = f.mDebugColors ? 1.0f : 0.0f;
    c.cascadePcf[3]    = f.mStart;
    c.filter[0]        = static_cast<float>(preset.diskSamples);
    c.filter[1]        = gShadowSettings.kernelNormalBias ? 1.0f : 0.0f;
    c.filter[2]        = gShadowSettings.cascadeKernelMeters ? 1.0f : 0.0f;
    void* const mapped = mDevice->MapBuffer(mConstants, 0, sizeof(c), rhi::MapMode::Discard);
    if (!mapped) {
        return;
    }
    memcpy(mapped, &c, sizeof(c));
    mDevice->UnmapBuffer(mConstants);
}

void ShadowMaps::FillDebug(rhi::DeferredDebugConstants& c) const {
    const double atlas = mAtlasSize ? static_cast<double>(mAtlasSize) : 1.0;
    c.shadow[0]        = mAtlas.IsValid() ? 1.0f : 0.0f;
    c.shadow[1]        = static_cast<float>(mViewCount);
    c.shadow[2]        = static_cast<float>(mAtlasSize);
    c.shadow[3]        = static_cast<float>(mCascades.IsValid() ? mCascadeLayers : 0);
    for (uint32 i = 0; i < mViewCount; ++i) {
        const ShadowMapView& view = mViews[i];
        c.shadowRect[i][0]        = static_cast<float>(view.mRegion.left / atlas);
        c.shadowRect[i][1]        = static_cast<float>(view.mRegion.top / atlas);
        c.shadowRect[i][2]        = static_cast<float>(view.mRegion.right / atlas);
        c.shadowRect[i][3]        = static_cast<float>(view.mRegion.bottom / atlas);
        c.shadowRange[i][0]       = view.mNear;
        c.shadowRange[i][1]       = view.mFar;
    }
}
